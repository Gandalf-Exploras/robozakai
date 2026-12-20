"""Pair over USB once, then update the ESP32 via its temporary WPA2 network."""
import argparse
import ctypes
import hashlib
import os
from pathlib import Path
import secrets
import socket
import struct
import time

import serial
from check_wifi_direct import SSID, TARGET, connect_temporary, interface, restore_wifi

KEYFILE = Path(os.environ["LOCALAPPDATA"]) / "RoboZakAI" / "bench-key.dpapi"


class Blob(ctypes.Structure):
    _fields_ = [("size", ctypes.c_uint32), ("data", ctypes.c_void_p)]


def dpapi(data, protect):
    buf = ctypes.create_string_buffer(data)
    source = Blob(len(data), ctypes.addressof(buf))
    result = Blob()
    lib = ctypes.windll.crypt32
    fn = lib.CryptProtectData if protect else lib.CryptUnprotectData
    if not fn(ctypes.byref(source), None, None, None, None, 1, ctypes.byref(result)):
        raise ctypes.WinError()
    try:
        return ctypes.string_at(result.data, result.size)
    finally:
        ctypes.windll.kernel32.LocalFree(ctypes.c_void_p(result.data))


def credentials(port):
    if port and not KEYFILE.exists():
        KEYFILE.parent.mkdir(parents=True, exist_ok=True)
        with KEYFILE.open("xb") as file:
            file.write(dpapi(secrets.token_hex(32).encode(), True))
    key = dpapi(KEYFILE.read_bytes(), False)
    if len(key) != 64:
        raise RuntimeError("Invalid pairing record")
    if port:
        with serial.Serial(port, 115200, timeout=0.5, write_timeout=3) as board:
            time.sleep(2)
            board.reset_input_buffer()
            board.write(b"PAIR " + key + b"\n")
            deadline = time.monotonic() + 10
            while time.monotonic() < deadline:
                if board.readline().strip() == b"AP_READY":
                    print("USB pairing complete", flush=True)
                    break
            else:
                raise RuntimeError("No pairing confirmation. Already paired? Reset and omit --pair.")
    return key[:32], key[32:]


def connect():
    deadline = time.monotonic() + 35
    while time.monotonic() < deadline:
        if interface()[2] == SSID:
            try:
                return socket.create_connection(TARGET, timeout=3)
            except OSError:
                pass
        time.sleep(1)
    raise RuntimeError("No OTA connection. Reset the ESP32 and retry.")


def exchange(token, image, expected, sg90=False):
    with connect() as sock, sock.makefile("rb") as reader:
        sock.settimeout(45 if sg90 == "fast" else 20)
        sock.sendall(token)
        reply = reader.readline(160).strip()
        if expected is None:
            if reply != b"DENIED":
                raise RuntimeError("Invalid token was not rejected")
            print("Wrong token rejected", flush=True)
            return
        print(reply.decode("ascii", "replace"), flush=True)
        if not reply.startswith(b"ROBOZAK " + expected.encode() + b" "):
            raise RuntimeError("Unexpected device version or credentials")
        if sg90:
            command = {True: b"ONCE", "five": b"FIVE", "fast": b"FAST"}[sg90]
            sock.sendall(struct.pack(">I64s", 0, b"SG90 SINGLE 0x40 CH0 " + command))
            result = reader.readline(100).strip()
            if result != b"DONE PWM OFF":
                raise RuntimeError(f"Check servo power, no retry: {result!r}")
            print("DONE PWM OFF")
            return
        sock.sendall(struct.pack(">I", len(image)) + hashlib.sha256(image).hexdigest().encode())
        if not image:
            return
        if reader.readline(32).strip() != b"READY":
            raise RuntimeError("Device did not accept the image header")
        sock.settimeout(110)
        sock.sendall(image)
        if reader.readline(32).strip() != b"OK":
            raise RuntimeError("Missing update confirmation. Check the active version.")
        print("Image accepted, rebooting", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pair", metavar="COM_PORT")
    parser.add_argument("--current", required=True)
    parser.add_argument("--image", type=Path)
    parser.add_argument("--new")
    motion = parser.add_mutually_exclusive_group()
    motion.add_argument("--sg90-fast", dest="sg90_once", action="store_const", const="fast", help="25 faster oscillations on isolated CH0")
    motion.add_argument("--sg90-five", dest="sg90_once", action="store_const", const="five", help="Five slow oscillations on isolated CH0")
    motion.add_argument("--sg90-once", action="store_true", help="Move isolated SG90 CH0 once per boot over Wi-Fi.")
    args = parser.parse_args()
    if args.sg90_once and (args.current != "sg90-single-v5" or args.image or args.pair):
        parser.error("Use motion only with --current sg90-single-v5, without pairing or update")
    if bool(args.image) != bool(args.new):
        parser.error("Provide --image and --new together")
    image = args.image.read_bytes() if args.image else b""
    if args.image and (args.image.name != "robozak_ota.ino.bin" or image[:1] != b"\xe9"):
        parser.error("Expected the ESP32 OTA application binary")
    name, guid, previous, profile = interface()
    if not previous or not profile or previous == SSID:
        raise RuntimeError("Start on a saved Windows Wi-Fi network")
    password, token = credentials(args.pair)
    try:
        for attempt in range(2 if image else 1):
            wlan, handle = connect_temporary(guid, password)
            try:
                if not attempt:
                    exchange(b"!" * 32, b"", None)
                    exchange(token, image, args.current, args.sg90_once)
                else:
                    exchange(token, b"", args.new)
            finally:
                wlan.WlanCloseHandle(handle, None)
            if image and not attempt:
                time.sleep(7)
    finally:
        restore_wifi(name, previous, profile)


if __name__ == "__main__":
    main()
