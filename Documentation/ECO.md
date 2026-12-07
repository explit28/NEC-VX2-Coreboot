# ECO button and operating-system support

On 26.09-969 the owner confirmed that pressing the physical ECO button produces extended PS/2 scan **E0 17**. The internal keyboard uses NEC's ACPI ID **NCT0011**. Selecting a power profile is an OS action. The firmware does not impose a CPU frequency limit.

On Linux, atkbd reports the translated scan as **0x97**. The [local hwdb mapping](../helpers/linux/90-nec-vx2-eco.hwdb) maps it to KEY_PROG4 on the VX-2 internal keyboard. The optional [profile helper](../helpers/linux/eco-linux.py) uses powerprofilesctl to enter power-saver and then restore the previous profile. It ignores release and autorepeat for switching. Do not bind the same key twice. The physical event was verified; no separate per-desktop or profile-manager test result is implied.

From the root of this package, on a system with systemd, evtest, python3-evdev and power-profiles-daemon:

```sh
powerprofilesctl list
powerprofilesctl get
sudo install -Dm644 helpers/linux/90-nec-vx2-eco.hwdb /etc/udev/hwdb.d/90-nec-vx2-eco.hwdb
sudo systemd-hwdb update
```

Reboot to reload the keyboard map. Verify a press and release with `sudo evtest /dev/input/by-path/platform-i8042-serio-0-event-kbd`. To enable the optional profile action:

```sh
sudo install -Dm755 helpers/linux/eco-linux.py /usr/local/libexec/nec-vx2-eco.py
sudo install -Dm644 helpers/linux/nec-vx2-eco.service /etc/systemd/system/nec-vx2-eco.service
sudo systemctl daemon-reload
sudo systemctl enable --now nec-vx2-eco.service
```

Check `powerprofilesctl get` before and after two distinct presses. To remove the integration, disable and stop the unit, delete those three installed files, run `sudo systemctl daemon-reload` and `sudo systemd-hwdb update`, then reboot and restore your preferred profile.

Under Windows, NCT0011 matches NEC's keyboard driver identifier. The original Windows 10 ECO Mode Setting Tool was physically tested on **Windows 11 and does not work there**. Windows 11 ECO power-plan switching is not supported by this release. The original NEC battery diagnostic application also does not work under Windows 11; standard Windows ACPI battery reporting, charging status and AC adapter detection continue to work. No NEC applications or drivers are redistributed.
