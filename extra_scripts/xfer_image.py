# The transfer firmware in app1, part 2 (2026-12-23, the owner: "fais le firmware de transfert sur app1, un seul .bin à flasher").
# env:hwv2-xfer's image (built by xfer_build.py) added at app1's offset to env:hwv2's upload (`pio run -e hwv2 -t upload` writes both) and
# to its firmware.factory.bin (one file flashed at 0x0: bootloader, partitions, otadata, the synth, the transfer firmware). A "post:"
# script: the platform's own script has set the upload's flags by then.
import os

Import("env")  # noqa: F821

APP1_OFFSET = "0x310000"   # GrvEP_16MB.csv's app1
image = os.path.join(env.subst("$PROJECT_BUILD_DIR"), "hwv2-xfer", "firmware.bin")  # noqa: F821
if os.path.isfile(image):
    env.Append(FLASH_EXTRA_IMAGES=[(APP1_OFFSET, image)])  # noqa: F821
    env.Append(UPLOADERFLAGS=[APP1_OFFSET, image])  # noqa: F821
    print("xfer_image: the transfer firmware (%d KB) at %s" % (os.path.getsize(image) // 1024, APP1_OFFSET))
else:
    print("xfer_image: no transfer firmware (%s): app1 left as it is" % image)
