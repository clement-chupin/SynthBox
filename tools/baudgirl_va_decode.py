#!/usr/bin/env python3
"""Decode Baud Girl's FM-1+VA preset pack (a .syx of preset messages) into JSON lines.

The pack is the one the Device Manager offers (https://baudgirl.com/fm1/presets/fm1-va-presets.syx). Each preset
is one SysEx message of 231 bytes, `F0 43 00 7D 04 <slot> <155-byte DX7 edit buffer> <the 59-byte record, packed
8 into 7: 68 bytes> <checksum> F7` (the layout fm1preset.js documents; this decoder is GrvEP's own, written from
that description). The 10-character name is at the edit buffer's bytes 145..154.

    python3 tools/baudgirl_va_decode.py fm1-va-presets.syx > va.jsonl

Used to write src/baud_presets.h (MODE_BAUD's Virtual Analog presets).
"""
import json
import sys


def unpack87(b, n):
    out = []
    for i in range(n):
        g, k = (i // 7) * 8, i % 7
        out.append(b[g + 1 + k] | (((b[g] >> k) & 1) << 7))
    return out


def main(path):
    d = open(path, "rb").read()
    for o in range(0, len(d) - 230, 231):
        m = d[o:o + 231]
        if m[0] != 0xF0 or m[4] != 0x04 or m[230] != 0xF7:
            raise SystemExit(f"not a preset message at byte {o}")
        p = m[6:229]
        edit, rec = list(p[:155]), unpack87(p[155:], 59)
        print(json.dumps({"slot": m[5], "name": bytes(edit[145:155]).decode("ascii"), "edit": edit, "rec": rec}))


if __name__ == "__main__":
    main(sys.argv[1])
