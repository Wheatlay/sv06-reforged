<p align="center"><img src="assets/logo.svg" width="140" alt="SV06 Reforged logo"></p>

<h1 align="center">SV06 Reforged</h1>

<p align="center">New firmware for the <b>original Sovol SV06</b>: it knows how much filament is left, prints quietly at night,<br>starts when you tell it to, and shows what matters on the screen. Built on Marlin 2.1.2.9 and Sovol's stock settings.</p>

<p align="center"><a href="https://wheatlay.github.io/sv06-reforged/"><b>Project page</b></a> · <a href="../../releases/latest"><b>Download</b></a> · <a href="https://wheatlay.github.io/sv06-reforged/spools.html">Spool page</a> · <a href="docs/FLASHING.md">Flashing guide</a></p>

| Status screen | Night mode | Spools | Main menu |
|---|---|---|---|
| <img src="docs/shots/status-screen.png" alt="Status screen during a print"> | <img src="docs/shots/night-mode.png" alt="Status screen with night mode on"> | <img src="docs/shots/spools.png" alt="Spool list with grams left"> | <img src="docs/shots/main-menu.png" alt="Main menu"> |

Only for the original SV06 (board V131, 128x64 screen with a knob). Not for the SV06 Plus or the SV06 ACE. Not affiliated with Sovol.

## Features

- **Spool tracker.** Grams left on up to 8 spools, counted from what the extruder actually pushed. The printer picks
  the spool from the file's material, asks only when several match, and warns you before a print that needs more
  than is left.
- **Night mode.** One switch in the menu makes printing slow and quiet for overnight prints, whatever the file asks
  for, and mutes the beeper.
- **Delayed start.** Pick a file, choose "Start later" (30 minutes to 24 hours), and the screen counts down. At the
  chosen time the printer heats and prints on its own, so only use it for prints you'd leave unattended anyway.
- **Keep warm.** One switch in the menu: when a print ends, the bed stays at its print temperature and the nozzle
  drops to 150°C, so the next print starts sooner. Both turn off after 30 minutes with no new print. A wave icon
  on the status screen shows it's on.
- **One file? Straight to print.** With a single file on the card, Print from media opens its start screen
  directly. Print now comes first, Start later second.
- **Printed marks.** Files you printed to the end get a check mark, or a count, in the file list.
- **Redesigned status screen.** Large time left and elapsed time, a progress bar with the percentage inside, and
  heater icons that fill with the power they get.
- **Menus for everyday use.** Print, Level Bed, Change Filament, Spools and Night Mode sit at the top of the main
  menu. During a print it shows Pause, Night Mode, Stop and Tune.
- **Input shaping and linear advance** for cleaner corners at speed.
- **Bed mesh always on.** Applied after every homing, with no extra start G-code needed.
- **Filament runout sensor support** for Sovol's optional sensor. Off by default, so printers without one work as
  before. To turn it on: Configuration > Runout Sensor, then Configuration > Store Settings.
- **Printing from the PC over USB.** Larger serial buffer and an emergency parser, so OctoPrint and
  slicers that upload to it (OrcaSlicer, PrusaSlicer) work well. Pause and cancel from the host react at once.
  A setup example is in [docs/PC_PRINTING.md](docs/PC_PRINTING.md).
- **Safety check on every build.** Nothing hotter, faster or stronger than Sovol's stock firmware, the watchdog on,
  and the bootloader untouched (see [Building](#building)).

## Managing spools from your PC

Open the **[spool page](https://wheatlay.github.io/sv06-reforged/spools.html)** in Chrome or Edge. It connects to the
printer over the USB cable, or makes a small file to print from the SD card. Nothing to install.

For terminal users, the page sends `M1100` commands. Slots are 0 to 7; PLA and PETG are set up by default.

```gcode
M1100                              ; list spools (* = loaded)
M1100 S2 N"PLA Red" TPLA G1000     ; slot 2: name, material, grams left
M1100 A2                           ; load slot 2
M1100 S2 G640                      ; set grams left
M1100 S2 X                         ; delete slot 2
```

Optional: to always use one exact spool with a slicer filament profile (for example when you have two PLA spools),
put `M1100 A2` (with that spool's slot) in the profile's start G-code.

## FAQ

### Which printers does this work on?
Only the original Sovol SV06: board V131 with a GD32F103RET6 chip, a 128x64 monochrome screen and a knob.

### Can it brick my printer?
Very unlikely. Flashing from the SD card replaces only the firmware; the bootloader that reads the card is not
touched, so you can go back by flashing Sovol's file the same way. In rare cases (bad card, loose display cable) it
takes some troubleshooting, see [docs/FLASHING.md](docs/FLASHING.md). You flash at your own risk.

### Do I need to change my slicer profile?
No. Sovol's OrcaSlicer profiles work as they are.

### After flashing I get an EEPROM alert. Is something broken?
No. The settings saved by the previous firmware have a different layout. Choose Reset, wait about 10 seconds,
then enter your Z offset again and run Level Bed.

### The printer stays on a blue screen at power-on.
A blank or blue screen for about 30 seconds while flashing is normal. If it stays blue for more than a minute, the
card isn't being read: power off, push the card fully into the slot until it clicks, and power on. Always eject
the card in your operating system before pulling it out.

## Install

1. Before flashing, do section 0 of [docs/FIRST_BOOT.md](docs/FIRST_BOOT.md): write down your Z offset, and check
   that Sovol's stock file flashes from your card. Switching firmware resets the stored settings (Z offset, bed
   mesh, heater tuning).
2. Download the `.bin` from [Releases](../../releases).
3. Follow [docs/FLASHING.md](docs/FLASHING.md): copy it to the root of a FAT32 microSD card (16 GB or smaller)
   under a **name the printer has never seen**, insert it, power on, and wait about 30 seconds.
4. If the screen shows an EEPROM alert, choose Reset. Then set your Z offset again and run Level Bed.
5. Go through [docs/FIRST_BOOT.md](docs/FIRST_BOOT.md) before the first print.

Going back to stock firmware works the same way, with Sovol's file from the
[Sovol wiki](https://wiki.sovol3d.com/en/SV06).

## Building

```sh
uv tool install platformio
pio run -d firmware                      # env GD32F103RET6_sovol_maple
git clone https://github.com/Sovol3d/Sv06-Source-Code sovol-stock   # reference for the safety check
uv run --no-project tools/safety_check.py --bin
```

The safety check must pass before a build goes on a printer. It checks three things:
- no value is hotter, faster or stronger than in Sovol's stock firmware
  (the filament-change purge runs at 4 mm/s instead of 2, still well under the E-axis limit, which the check covers);
- the watchdog is on;
- the firmware is at most 233,472 bytes (the GD32 runs the upper flash too slowly) and starts at 0x08007000,
  above the bootloader.

## License

GPL-3.0, like Marlin. See [LICENSE](LICENSE). Marlin is © the Marlin Firmware contributors; the SV06 base
configuration comes from Sovol's published source and `MarlinFirmware/Configurations`.

Use at your own risk: you flash this to your own printer, and you stay near it on the first prints.
