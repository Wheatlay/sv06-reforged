# Printing from the PC (OrcaSlicer → OctoPrint → USB)

The printer stays connected to the PC with a USB cable. OrcaSlicer sends the sliced file to OctoPrint
running on the same PC, and OctoPrint streams it to the printer.

## What is installed outside this repo

| What | Where | Remove |
|---|---|---|
| OctoPrint 2.0.3 (Python 3.12, `uv tool install octoprint --python 3.12`) | `~/.local/bin/octoprint.exe`, uv tool env | `uv tool uninstall octoprint` |
| OctoPrint settings, users, uploads, logs | `%APPDATA%\OctoPrint` | delete the folder |
| Task Scheduler task "OctoPrint": starts it hidden at logon (`pythonw -m octoprint serve --host 127.0.0.1 --port 5000`, restarts on crash) | Task Scheduler | `Unregister-ScheduledTask OctoPrint` |
| Plugin "SV06 Autoconnect" (single file, written by hand on 15.12.2026): every 5 s looks for a CH340 port (VID 1A86) and connects at 115200 when one appears and OctoPrint is offline, so the printer can be switched on after the PC. PortLister was not used because it only works on Linux | `%APPDATA%\OctoPrint\plugins\sv06_autoconnect.py` | delete the file, restart the task |

## USB cable: 5 V pin taped

The PC used to power the board over USB, so the screen stayed lit with the printer off. Pin 1 (+5 V) of the
USB-A plug on the PC end is covered with a thin strip of tape. The CH340 on the SV06 board runs from the
printer's own supply, so data still works when the printer is on. Do not cover the other outer pin (GND):
Windows then reports "Unknown USB device (set address failed)".

## Setup (done 14.12.2026)

- OctoPrint: no wizard; admin user `wheatlay` (password in the Windows user variable `OCTOPRINT_PASSWORD`),
  serial port AUTO at 115200, auto-connect on start (`printerConnection` in `%APPDATA%\OctoPrint\config.yaml`).
- App key "OrcaSlicer" for user `wheatlay` (`%APPDATA%\OctoPrint\data\appkeys\keys.yaml`, also in `OCTOPRINT_API_KEY`).
- OrcaSlicer printer preset "Sovol SV06 0.4 High-Speed nozzle - Copy": host type OctoPrint, `127.0.0.1:5000`,
  the app key. "Print" offers **Upload and print**.
- OctoPrint starts by itself at logon (task "OctoPrint"); web UI at http://127.0.0.1:5000.

## Things to know

- The PC must stay awake during the whole print: sleep or hibernation cuts the USB stream and the print stops.
  Turn off sleep while printing (or leave OctoPrint on a Raspberry Pi later; the Orca setup stays the same).
- "Start later" and choosing a spool before the start are only on the printer's own SD menu. A host print
  counts filament into the spool active on the printer.
- Firmware options for host printing (Configuration_adv.h): `EMERGENCY_PARSER` (stop and M108 act at once),
  `BUFSIZE 16`. `HOST_PROMPT_SUPPORT` is off to fit the flash limit: on a filament change, confirm on the printer.
- Keep Warm works for host prints too. OctoPrint's cancel G-code (M104 S0 / M140 S0) also counts as the
  end of a print, so a cancelled print keeps the bed warm when Keep Warm is on.
