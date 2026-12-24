# The transfer firmware in app1, part 1 (2026-12-23; part 2: xfer_image.py). env:hwv2 builds env:hwv2-xfer (xfer/xfer_main.cpp) first, from
# a "pre:" script: the platform's Arduino script, which runs after it, takes the include paths of env:hwv2's lib_ignore (WiFi) out of the
# framework's shared pioarduino-build.py until its build ends, and the transfer firmware needs them.
import os
import subprocess
import sys

Import("env")  # noqa: F821

if not env.GetOption("clean") and os.environ.get("GRV_XFER_SKIP") != "1":  # noqa: F821
    # An interrupted build leaves that file stripped (its backup beside it): put it back first, or the transfer firmware misses
    # esp_wifi_types.h. (Here, before this env's own pruning: the platform's script runs after the pre: scripts.)
    import glob
    import shutil
    for bak in glob.glob(os.path.expanduser("~/.platformio/packages/framework-arduinoespressif32-libs/*/pioarduino-build.py.*")):
        orig = os.path.join(os.path.dirname(bak), "pioarduino-build.py")
        print("xfer_build: restoring %s from its backup (a build was interrupted)" % orig)
        shutil.copyfile(bak, orig)
        os.remove(bak)
    print("xfer_build: building env:hwv2-xfer (the transfer firmware, app1)")
    r = subprocess.run([sys.executable, "-m", "platformio", "run", "-e", "hwv2-xfer", "-d", env.subst("$PROJECT_DIR")],  # noqa: F821
                       env=dict(os.environ, GRV_XFER_SKIP="1"))
    if r.returncode != 0:
        sys.stderr.write("xfer_build: env:hwv2-xfer FAILED\n")
        env.Exit(1)  # noqa: F821
