"""PlatformIO pre-build step: add the CMSIS core headers (core_cm0plus.h, used by
the HDSC device pack header) as a system include directory.

The ststm32 platform is used without a framework, so the CMSIS package is not
selected automatically; it is only needed for its headers. Done in a script
because a Windows package path with backslashes does not survive build_flags.
"""
import os

Import("env")  # noqa: F821  (provided by PlatformIO/SCons)

from platformio.project.config import ProjectConfig  # noqa: E402

pkg_dir = ProjectConfig.get_instance().get("platformio", "packages_dir")
cmsis = os.path.join(pkg_dir, "framework-cmsis", "CMSIS", "Core", "Include")
if not os.path.isfile(os.path.join(cmsis, "core_cm0plus.h")):
    raise SystemExit("cmsis_include.py: core_cm0plus.h not found in %s "
                     "(package framework-cmsis is needed for its headers)" % cmsis)
env.Append(CCFLAGS=["-isystem", cmsis.replace("\\", "/")])  # noqa: F821
