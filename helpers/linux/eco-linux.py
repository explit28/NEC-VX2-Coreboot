#!/usr/bin/python3
"""Handle the NEC ECO key on the built-in keyboard only; never grab the device."""
from contextlib import closing
import os
from pathlib import Path
import subprocess
import sys

PROFILES = {"balanced", "performance", "power-saver"}
KEYBOARD = "/dev/input/by-path/platform-i8042-serio-0-event-kbd"
STATE = Path("/run/nec-vx2-eco/previous")
CTL = "/usr/bin/powerprofilesctl"


def toggle():
    eco = os.environ.get("ECO_PROFILE", "power-saver")
    default = os.environ.get("RETURN_PROFILE", "balanced")
    if eco not in PROFILES or default not in PROFILES or eco == default:
        raise ValueError("Configure two distinct supported profiles")
    current = subprocess.check_output([CTL, "get"], text=True, timeout=5).strip()
    if current not in PROFILES:
        raise ValueError(f"Unrecognized current profile: {current}")
    if current == eco:
        saved = STATE.read_text().strip() if STATE.exists() else default
        target = saved if saved in PROFILES - {eco} else default
    else:
        target = eco
    subprocess.run([CTL, "set", target], check=True, timeout=5)
    if target == eco:
        STATE.write_text(current + "\n")
    else:
        STATE.unlink(missing_ok=True)
    print(f"ECO: {current} -> {target}", flush=True)


def observe(device, codes, action):
    # Never toggle on repeat (2), release (0), stale events after reconnect,
    # or events replayed while resynchronizing after a dropped input frame.
    down = codes.KEY_PROG4 in device.active_keys()
    dropped = False
    for e in device.read_loop():
        if e.type == codes.EV_SYN and e.code == codes.SYN_DROPPED:
            dropped = True
        elif dropped:
            if e.type == codes.EV_SYN and e.code == codes.SYN_REPORT:
                down = codes.KEY_PROG4 in device.active_keys()
                dropped = False
        elif e.type == codes.EV_KEY and e.code == codes.KEY_PROG4:
            if e.value == 0:
                down = False
            elif e.value == 1 and not down:
                down = True
                try:
                    action()
                except (OSError, ValueError, subprocess.SubprocessError) as exc:
                    print(f"ECO: {exc}", file=sys.stderr, flush=True)


def main():
    from evdev import InputDevice, ecodes
    dmi = Path("/sys/class/dmi/id")
    model = (dmi / "product_name").read_text().strip()
    if ((dmi / "sys_vendor").read_text().strip() != "NEC" or
            model not in {"VersaPro VX-2", "PC-VKT16XZG2"}):
        raise SystemExit("Not the NEC VX-2")
    with closing(InputDevice(KEYBOARD)) as keyboard:
        if (keyboard.info.bustype != ecodes.BUS_I8042 or
                ecodes.KEY_PROG4 not in keyboard.capabilities().get(ecodes.EV_KEY, ())):
            raise SystemExit("Expected the internal i8042 keyboard with the ECO hwdb mapping")
        observe(keyboard, ecodes, toggle)


if __name__ == "__main__":
    main()
