"""Set PlatformIO PROGNAME from independent hardware and software flags."""

import re

try:
    Import("env")
except NameError:
    env = None

_DEFINE = re.compile(r"(?:^|\s)-D\s*([A-Za-z_][A-Za-z0-9_]*)(?:=(\S+))?")


def defines_from_flags(flags):
    if isinstance(flags, (list, tuple)):
        text = "\n".join(str(item) for item in flags)
    else:
        text = str(flags or "")
    found = {}
    for name, value in _DEFINE.findall(text):
        found[name] = value.strip("\"'") if value else None
    return found


def parse_version(text, count):
    parts = text.split(".")
    if len(parts) != count or any(not re.fullmatch(r"0|[1-9][0-9]{0,2}", p) for p in parts):
        raise ValueError(f"Expected {count} decimal version components, got {text!r}")
    values = tuple(map(int, parts))
    if max(values) > 255:
        raise ValueError(f"Version component exceeds one byte: {text}")
    return values


def firmware_config(flags, hardware, software):
    module = defines_from_flags(flags)["MODULE"]
    short = module.removesuffix("_MODULE")
    major, minor = parse_version(hardware, 2)
    if minor > 9 or major * 10 + minor > 255:
        raise ValueError("Hardware must fit the EEPROM board code")
    x, y, z = parse_version(software, 3)
    defines = [
        (short + "_HARDWARE_VERSION", (major << 16) | (minor << 8)),
        (short + "_SOFTWARE_VERSION", (x << 16) | (y << 8) | z),
    ]
    return f"{short.lower()}_hw{major}_{minor}_v{x}_{y}_{z}", defines


if env is not None:
    name, defines = firmware_config(
        env.GetProjectOption("build_flags"),
        env.GetProjectOption("custom_hardware_version"),
        env.GetProjectOption("custom_software_version"),
    )
    env.Append(CPPDEFINES=defines)
    env.Replace(PROGNAME=name)
    print("Firmware image:", name)
