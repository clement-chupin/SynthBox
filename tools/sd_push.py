#!/usr/bin/env python3
"""Copies files or folders to the board's SD card over its test bridge (the CH343 serial port, src/hw_test.cpp's sdput / sdmkdir / sdsize).

    ~/.platformio/penv/bin/python tools/sd_push.py build/themes/NEON /THEMES/NEON        a folder (its files, recursively)
    ~/.platformio/penv/bin/python tools/sd_push.py fond.bin /THEMES/NEON/fond.bin         a file

Each file is sent in 96-byte chunks (an 8 KB file takes a few seconds), then its size on the card is read back and checked. A
file already there with the same size is skipped unless --force. The board stays playable; the session ends (unmuted) at the end.
Writes the owner's card: only run it when they asked for files on it (2026-12-01: "c'est à toi de te débrouiller pour accéder à la carte SD").
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from hw_test import Board, find_port   # noqa: E402

CHUNK = 96    # (a longer line overflows the board's serial receive buffer between two loop() passes)


def push_file(b, local, remote, force):
    data = open(local, "rb").read()
    have = int(b.cmd(f"sdsize {remote}"))
    if have == len(data) and not force:
        print(f"  = {remote} ({len(data)} bytes, already there)")
        return
    if not data:
        raise RuntimeError(f"{local}: empty (not sent)")
    for off in range(0, len(data), CHUNK):
        b.cmd(f"sdput {remote} {off} {data[off:off + CHUNK].hex()}", timeout=5.0)
    size = int(b.cmd(f"sdsize {remote}"))
    if size != len(data):
        raise RuntimeError(f"{remote}: {size} bytes on the card, {len(data)} sent")
    print(f"  + {remote} ({len(data)} bytes)")


def mkdirs(b, remote_dir, made):
    parts = [p for p in remote_dir.split("/") if p]
    path = ""
    for p in parts:
        path += "/" + p
        if path not in made:
            b.cmd(f"sdmkdir {path}")
            made.add(path)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("dst", help="the path on the card, from / (no spaces)")
    ap.add_argument("--port")
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args()
    if " " in a.dst:
        sys.exit("no spaces in the card's path")
    b = Board(a.port or find_port(), a.verbose)
    b.hello()
    made = set()
    try:
        if os.path.isdir(a.src):
            for dp, _, fns in os.walk(a.src):
                for fn in sorted(fns):
                    rel = os.path.relpath(os.path.join(dp, fn), a.src).replace(os.sep, "/")
                    remote = a.dst.rstrip("/") + "/" + rel
                    mkdirs(b, os.path.dirname(remote), made)
                    push_file(b, os.path.join(dp, fn), remote, a.force)
        else:
            mkdirs(b, os.path.dirname(a.dst), made)
            push_file(b, a.src, a.dst, a.force)
    finally:
        b.cmd("end")


if __name__ == "__main__":
    main()
