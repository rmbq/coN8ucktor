"""PlatformIO extra script: "Upload" through pyOCD from pip, for any SWD probe
pyOCD drives (ST-Link V2, CMSIS-DAP, J-Link).

Used by the builds for chips without the vendor bootloader (screen_fw env
screen_nobl, power_fw env power_nobl): they are written from address 0 with
sector erase.

The pyOCD of PlatformIO (tool-pyocd) is not used: the one from pip is the one
tested on these boards, and it knows both chips (hc32f460xe, hc32f030).
Install it once with "pip install pyocd". It is looked up as follows:
  1. the PYOCD environment variable: a full path to pyocd(.exe);
  2. "pyocd" on the PATH.

Options in platformio.ini (env section):
  upload_protocol      = custom              (required)
  custom_pyocd_target  = hc32f460xe          pyOCD target name (required)
  custom_upload_base   = 0x0                 flash address of the image
  custom_upload_image  = firmware.bin        file in the build directory;
                                             default: the build's .bin
  upload_port          = <probe unique ID>   optional, when more than one
                                             probe is connected
  custom_pyocd_options = -O connect_mode=under-reset
                                             optional, added as they are

pyOCD resets the chip after the write, so the new firmware starts.
"""
import os
import shutil

Import("env")  # noqa: F821  (provided by PlatformIO/SCons)


def opt(name, default=""):
    return env.GetProjectOption(name, default).strip()  # noqa: F821


def find_pyocd():
    path = os.environ.get("PYOCD", "").strip()
    if path:
        return path
    return shutil.which("pyocd") or ""


def quote(arg):
    return '"%s"' % arg if " " in arg else arg


target = opt("custom_pyocd_target")
if not target:
    raise SystemExit("pio_pyocd_upload.py: custom_pyocd_target is not set")

base = opt("custom_upload_base", "0x0")
image = opt("custom_upload_image")
image = os.path.join("$BUILD_DIR", image) if image else "$SOURCE"

pyocd = find_pyocd()
if pyocd:
    cmd = [quote(pyocd), "flash", "-t", target, "--base-address", base]
    port = opt("upload_port")
    if port:
        cmd += ["-u", port]
    extra = opt("custom_pyocd_options")
    if extra:
        cmd.append(extra)
    cmd.append('"%s"' % image)
    env.Replace(UPLOADCMD=" ".join(cmd))  # noqa: F821
else:
    # Fails only when an upload is asked for; builds are not affected.
    env.Replace(UPLOADCMD=(  # noqa: F821
        "$PYTHONEXE -c \"import sys; sys.exit('pio_pyocd_upload.py: pyOCD not "
        "found. Run pip install pyocd, or set PYOCD to the full path of "
        "pyocd.exe')\""))
