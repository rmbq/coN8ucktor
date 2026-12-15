# PlatformIO extra script for the SDL3 simulator (env:sim). Copied from the conDUCKtor project.
#
# Finds the SDL3 development files, adds include/library paths, and on Windows
# copies SDL3.dll next to the built program.
#
# Search order for the SDL3 directory:
#   1. SDL3_DIR environment variable
#   2. custom_sdl3_dir option in platformio.ini
# Supported layouts: the official MinGW package (SDL3-devel-x.y.z-mingw.zip, with
# x86_64-w64-mingw32/ inside) or a plain prefix with include/, lib/ and bin/.
# When neither is set, the system compiler paths are used (Linux/macOS packages).
import os
import shutil

Import("env")


def find_prefix(root):
    for sub in ("x86_64-w64-mingw32", ""):
        prefix = os.path.join(root, sub) if sub else root
        if os.path.isfile(os.path.join(prefix, "include", "SDL3", "SDL.h")):
            return prefix
    return None


root = os.environ.get("SDL3_DIR") or env.GetProjectOption("custom_sdl3_dir", "")
prefix = find_prefix(root) if root else None

if root and not prefix:
    print("sdl3.py: no SDL3 headers found under '%s'" % root)
    env.Exit(1)

if prefix:
    env.Append(CPPPATH=[os.path.join(prefix, "include")],
               LIBPATH=[os.path.join(prefix, "lib")])
env.Append(LIBS=["SDL3"])

if prefix and os.name == "nt":
    dll = os.path.join(prefix, "bin", "SDL3.dll")

    def copy_dll(target, source, env):
        dest = os.path.dirname(target[0].get_abspath())
        shutil.copy2(dll, dest)
        print("Copied SDL3.dll to %s" % dest)

    env.AddPostAction("$PROGPATH", copy_dll)
