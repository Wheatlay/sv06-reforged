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

#include "../inc/MarlinConfigPre.h"

#if ENABLED(KEEP_WARM)

#include "keep_warm.h"
#include "../MarlinCore.h"
#include "../module/temperature.h"
#include "../module/printcounter.h"
#include "../sd/cardreader.h"
#include "../lcd/marlinui.h"

KeepWarm keepwarm;

bool KeepWarm::enabled; // = false
millis_t KeepWarm::hold_until; // = 0
celsius_t KeepWarm::held_bed, KeepWarm::held_hotend;

void KeepWarm::changed() {
  if (!enabled) hold_until = 0;  // Turning it off doesn't cool anything already held; Cooldown does
  ui.set_status(enabled ? GET_TEXT_F(MSG_KEEP_WARM_ON) : GET_TEXT_F(MSG_KEEP_WARM_OFF));
}

void KeepWarm::arm() {
  hold_until = millis() + MIN_TO_MS(KEEP_WARM_MINUTES);
  if (!hold_until) hold_until = 1;
  // A host print has no M1001: stop the job timer here, or a warm bed would keep it running
  if (!IS_SD_PRINTING()) print_job_timer.stop();
  ui.set_status(GET_TEXT_F(MSG_KEEP_WARM_HOLDING));
}

celsius_t KeepWarm::filter_bed(const celsius_t t) {
  if (t) { hold_until = 0; held_bed = held_hotend = 0; return t; } // A new target (next print, preheat) ends the hold
  const celsius_t cur = thermalManager.degTargetBed();
  if (!enabled || !printJobOngoing() || cur <= 0) return t;
  held_bed = cur;
  arm();
  return cur;
}

celsius_t KeepWarm::filter_hotend(const celsius_t t) {
  if (t) { hold_until = 0; held_bed = held_hotend = 0; return t; }
  const celsius_t cur = thermalManager.degTargetHotend(0);
  if (!enabled || !printJobOngoing() || cur <= 0) return t;
  held_hotend = _MIN(cur, celsius_t(KEEP_WARM_HOTEND_TEMP));
  arm();
  return held_hotend;
}

void KeepWarm::task() {
  if (!hold_until || PENDING(millis(), hold_until) || printJobOngoing()) return;
  hold_until = 0;
  // Only switch off what is still on the held value; a later manual preheat stays
  if (held_bed && thermalManager.degTargetBed() == held_bed) thermalManager.setTargetBed(0);
  if (held_hotend && thermalManager.degTargetHotend(0) == held_hotend) thermalManager.setTargetHotend(0, 0);
  held_bed = held_hotend = 0;
  ui.set_status(GET_TEXT_F(MSG_KEEP_WARM_ENDED));
}

#endif // KEEP_WARM
