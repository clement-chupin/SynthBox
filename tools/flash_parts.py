#!/usr/bin/env python3
"""Cut the release's merged image (GRV-mini-firmware.bin = PlatformIO's firmware.factory.bin, flashed at 0x0) into the parts the
site's flasher writes (docs/flasher/, ESP Web Tools), and write its manifest.json.

Why parts, not the merged image: the merged image fills the gaps with 0xFF, so written at 0x0 it erases the NVS (0x9000..0xE000:
the settings, the mixer, the speaker's EQ). The parts skip it: bootloader 0x0, partition table 0x8000, otadata 0xE000 (app0 boots),
the synth (app0) 0x10000, the transfer firmware (app1) 0x310000 (GrvEP_16MB.csv). Each part's trailing 0xFF is dropped (the flasher
erases the sectors it writes: they read 0xFF anyway).

  python3 tools/flash_parts.py GRV-mini-firmware.bin OUT_DIR VERSION
"""
import json
import os
import sys

PARTS = [  # name, start, end (exclusive) in the merged image
    ("bootloader.bin", 0x0, 0x8000),
    ("partitions.bin", 0x8000, 0x9000),
    ("otadata.bin", 0xE000, 0x10000),
    ("synthe.bin", 0x10000, 0x310000),
    ("transfert.bin", 0x310000, 0x610000),
]


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    src, out, version = sys.argv[1:]
    img = open(src, "rb").read()
    if img[0] != 0xE9 or img[0x10000] != 0xE9:
        sys.exit("flash_parts: %s is not a merged ESP32 image (no app at 0x10000)" % src)
    os.makedirs(out, exist_ok=True)
    parts = []
    for name, a, b in PARTS:
        data = img[a:b].rstrip(b"\xff")
        if not data:
            print("flash_parts: %s empty, skipped" % name)
            continue
        data += b"\xff" * (-len(data) % 16)
        open(os.path.join(out, name), "wb").write(data)
        parts.append({"path": "firmware/" + name, "offset": a})
        print("flash_parts: %-15s 0x%06x  %7d bytes" % (name, a, len(data)))
    manifest = {
        "name": "GRV-mini",
        "version": version,
        # A board without our firmware's Improv answer counts as a "new install", which ESP Web Tools erases whole by default
        # (the settings, the speaker's EQ): ask instead (the box unticked keeps them).
        "new_install_prompt_erase": True,
        "builds": [{"chipFamily": "ESP32-S3", "parts": parts}],
    }
    with open(os.path.join(os.path.dirname(os.path.abspath(out)), "manifest.json"), "w") as f:
        json.dump(manifest, f, indent=2)
        f.write("\n")


if __name__ == "__main__":
    main()
