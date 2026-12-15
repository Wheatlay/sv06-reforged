/**
 * Marlin 3D Printer Firmware
 * Copyright (c) 2020 MarlinFirmware [https://github.com/MarlinFirmware/Marlin]
 * Copyright (c) 2026 Wheatlay (SV06 Reforged)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

/**
 * Keep warm: when a print ends, the end G-code's M140 S0 keeps the bed at its print temperature and
 * M104 S0 drops the nozzle to KEEP_WARM_HOTEND_TEMP instead of turning them off, so the next print
 * heats up faster. Heaters still holding those values go off after KEEP_WARM_MINUTES. Off at every boot.
 */

#include "../inc/MarlinConfig.h"

class KeepWarm {
public:
  static bool enabled;

  static void changed();                        // Menu callback after the value was flipped
  static celsius_t filter_bed(const celsius_t t);    // M140/M190: target to really set
  static celsius_t filter_hotend(const celsius_t t); // M104/M109: target to really set
  static void task();                           // From idle(): ends the hold after the timeout
  static bool holding() { return hold_until != 0; }

private:
  static millis_t hold_until;
  static celsius_t held_bed, held_hotend;
  static void arm();
};

extern KeepWarm keepwarm;
