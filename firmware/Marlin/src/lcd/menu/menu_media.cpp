/**
 * Marlin 3D Printer Firmware
 * Copyright (c) 2020 MarlinFirmware [https://github.com/MarlinFirmware/Marlin]
 *
 * Based on Sprinter and grbl.
 * Copyright (c) 2011 Camiel Gubbels / Erik van der Zalm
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

//
// SD Card Menu
//

#include "../../inc/MarlinConfigPre.h"

#if ALL(HAS_MARLINUI_MENU, HAS_MEDIA)

#include "menu_item.h"
#include "../../sd/cardreader.h"

#if ENABLED(DELAYED_START)
  #include "../../feature/delayed_start.h"
#endif
#if ENABLED(SPOOL_TRACKER)
  #include "../../feature/spool.h"
#endif

void lcd_sd_updir() {
  ui.encoderPosition = card.cdup() ? ENCODER_STEPS_PER_MENU_ITEM : 0;
  encoderTopLine = 0;
  ui.screen_changed = true;
  ui.refresh();
}

#if ENABLED(SD_REPRINT_LAST_SELECTED_FILE)

  uint16_t sd_encoder_position = 0xFFFF;
  int8_t sd_top_line, sd_items;

  void MarlinUI::reselect_last_file() {
    if (sd_encoder_position == 0xFFFF) return;
    goto_screen(menu_media, sd_encoder_position, sd_top_line, sd_items);
    sd_encoder_position = 0xFFFF;
    defer_status_screen();
    TERN_(HAS_TOUCH_SLEEP, ui.wakeup_screen());
  }

#endif

inline void sdcard_start_selected_file() {
  card.openAndPrintFile(card.filename);
  ui.return_to_status();
  ui.reset_status();
}

#if ENABLED(DELAYED_START)

  static uint8_t delay_half_hours = 2;

  // Knob sets the delay in 30-minute steps, click arms the countdown
  static void screen_start_later() {
    ui.defer_status_screen();
    if (ui.use_click()) {
      delayed_start.arm(delay_half_hours * 30);
      ui.return_to_status();
      return;
    }
    if (ui.encoderPosition) {
      delay_half_hours = constrain(int16_t(delay_half_hours) + int16_t(ui.encoderPosition), 1, 48);
      ui.encoderPosition = 0;
      ui.refresh(LCDVIEW_REDRAW_NOW);
    }
    if (ui.should_draw()) {
      char hm[8];
      sprintf_P(hm, PSTR("%u:%02u"), delay_half_hours / 2, (delay_half_hours & 1) * 30);
      MenuEditItemBase::draw_edit_screen(GET_TEXT_F(MSG_DELAYED_START_IN), hm);
    }
  }

  #if ENABLED(SPOOL_TRACKER)
    // Spool for this print only (applied when the job starts); one function per slot, a menu action has no argument
    template<uint8_t I> static void spool_pick() { spool.pending_spool = I; ui.goto_previous_screen(); }
    static void (* const spool_pick_fn[SPOOL_MAX])() = {
      spool_pick<0>, spool_pick<1>, spool_pick<2>, spool_pick<3>,
      spool_pick<4>, spool_pick<5>, spool_pick<6>, spool_pick<7>
    };

    static void menu_spool_pick() {
      static char label[SPOOL_MAX][SPOOL_NAME_LEN + 8];
      START_MENU();
      BACK_ITEM(MSG_BACK);
      for (uint8_t i = 0; i < SPOOL_MAX; i++) {
        const Spool &s = spool.spools[i];
        if (!s.name[0]) continue;
        if (s.grams_left) sprintf_P(label[i], PSTR("%s %ug"), s.name, uint16_t(s.grams_left));
        else sprintf_P(label[i], PSTR("%s --"), s.name);
        ACTION_ITEM_F(FSTR_P(label[i]), spool_pick_fn[i]);
      }
      END_MENU();
    }
  #endif

  static void menu_sd_start() {
    START_MENU();
    // SV06: Print now first (a double click prints), Start later second, Cancel last
    ACTION_ITEM(MSG_PRINT_NOW, sdcard_start_selected_file);
    SUBMENU(MSG_START_LATER, screen_start_later);
    #if ENABLED(SPOOL_TRACKER)
      const uint8_t ps = spool.pending_spool >= 0 ? uint8_t(spool.pending_spool) : spool.active;
      static char spool_label[SPOOL_NAME_LEN + 12];
      sprintf_P(spool_label, PSTR("%s: %s"), GET_TEXT(MSG_SPOOL_SPOOL), spool.spools[ps].name);
      SUBMENU_F(FSTR_P(spool_label), menu_spool_pick);
      if (spool.candidates() >= 2) {
        static char several[16];
        sprintf_P(several, PSTR(" %ux %s"), spool.candidates(), material_name(spool.pending_material)); // "Pick spool: 2x PLA"
        STATIC_ITEM(MSG_SPOOL_SEVERAL, SS_LEFT | SS_WARN, several);
      }
      if (spool.pending_low()) {
        static char need_left[24];
        sprintf_P(need_left, PSTR(" %ug, left %ug"), uint16_t(spool.pending_grams), uint16_t(spool.spools[ps].grams_left)); // "Low: 120g, left 80g"
        STATIC_ITEM(MSG_SPOOL_LOW, SS_LEFT | SS_WARN, need_left);
      }
      if (spool.pending_mismatch()) {
        static char type_name[24];
        sprintf_P(type_name, PSTR(" %s, not %s"), material_name(spool.pending_material), material_name(spool.spools[ps].material)); // "File: PETG, not PLA"
        STATIC_ITEM(MSG_SPOOL_MISMATCH, SS_LEFT | SS_WARN, type_name);
      }
    #endif
    #if ENABLED(SPOOL_TRACKER)
      // Cancel forgets the spool picked for this file, so a later print (e.g. from a host) doesn't switch to it
      ACTION_ITEM(MSG_BUTTON_CANCEL, []{
        spool.pending_spool = -1; spool.pending_material = 0xFF; spool.pending_grams = 0;
        ui.goto_previous_screen();
      });
    #else
      BACK_ITEM(MSG_BUTTON_CANCEL);
    #endif
    END_MENU();
  }

#endif // DELAYED_START

class MenuItem_sdfile : public MenuItem_sdbase {
  public:
    static inline void draw(const bool sel, const uint8_t row, FSTR_P const fstr, CardReader &theCard) {
      MenuItem_sdbase::draw(sel, row, fstr, theCard, false);
    }
    static void action(FSTR_P const fstr, CardReader &) {
      #if ENABLED(SD_REPRINT_LAST_SELECTED_FILE)
        // Save menu state for the selected file
        sd_encoder_position = ui.encoderPosition;
        sd_top_line = encoderTopLine;
        sd_items = screen_items;
      #endif
      #if ENABLED(DELAYED_START)
        #if ENABLED(SPOOL_TRACKER)
          { char path[MAXPATHNAMELENGTH]; card.getAbsSelectedFilename(path); spool.file_chosen(path); }
        #endif
        MenuItem_submenu::action(fstr, menu_sd_start);
      #elif ENABLED(SD_MENU_CONFIRM_START)
        MenuItem_submenu::action(fstr, []{
          char * const filename = card.longest_filename();
          MenuItem_confirm::select_screen(
            GET_TEXT_F(MSG_BUTTON_PRINT), GET_TEXT_F(MSG_BUTTON_CANCEL),
            sdcard_start_selected_file, nullptr,
            GET_TEXT_F(MSG_START_PRINT), filename, F("?")
          );
        });
      #else
        sdcard_start_selected_file();
        UNUSED(fstr);
      #endif
    }
};

class MenuItem_sdfolder : public MenuItem_sdbase {
  public:
    static inline void draw(const bool sel, const uint8_t row, FSTR_P const fstr, CardReader &theCard) {
      MenuItem_sdbase::draw(sel, row, fstr, theCard, true);
    }
    static void action(FSTR_P const, CardReader &theCard) {
      card.cd(theCard.filename);
      encoderTopLine = 0;
      ui.encoderPosition = 2 * (ENCODER_STEPS_PER_MENU_ITEM);
      ui.screen_changed = true;
      TERN_(HAS_MARLINUI_U8GLIB, ui.drawing_screen = false);
      ui.refresh();
    }
};

void menu_media_filelist() {
  ui.encoder_direction_menus();

  #if HAS_MARLINUI_U8GLIB
    static int16_t fileCnt;
    if (ui.first_page) fileCnt = card.get_num_items();
  #else
    const int16_t fileCnt = card.get_num_items();
  #endif

  START_MENU();
  #if ENABLED(MULTI_VOLUME)
    ACTION_ITEM(MSG_BACK, []{ ui.goto_screen(menu_media); });
  #else
    BACK_ITEM_F(TERN1(BROWSE_MEDIA_ON_INSERT, screen_history_depth) ? GET_TEXT_F(MSG_MAIN_MENU) : GET_TEXT_F(MSG_BACK));
  #endif
  if (card.flag.workDirIsRoot) {
    #if !HAS_SD_DETECT
      ACTION_ITEM(MSG_REFRESH, []{ encoderTopLine = 0; card.mount(); });
    #endif
  }
  else if (card.isMounted())
    ACTION_ITEM_F(F(LCD_STR_FOLDER " .."), lcd_sd_updir);

  if (ui.should_draw()) {
    for (int16_t i = 0; i < fileCnt; i++) {
      if (_menuLineNr != _thisItemNr)
        SKIP_ITEM();
      else {
        card.selectFileByIndexSorted(i);
        if (card.flag.filenameIsDir)
          MENU_ITEM(sdfolder, MSG_MEDIA_MENU, card);
        else
          MENU_ITEM(sdfile, MSG_MEDIA_MENU, card);
      }
    }
  }
  END_MENU();
}

#if ENABLED(MULTI_VOLUME)
  void menu_media_select() {
    START_MENU();
    BACK_ITEM_F(TERN1(BROWSE_MEDIA_ON_INSERT, screen_history_depth) ? GET_TEXT_F(MSG_MAIN_MENU) : GET_TEXT_F(MSG_BACK));
    #if ENABLED(VOLUME_SD_ONBOARD)
      ACTION_ITEM(MSG_SD_CARD, []{ card.changeMedia(&card.media_driver_sdcard); card.mount(); ui.goto_screen(menu_media_filelist); });
    #endif
    #if ENABLED(VOLUME_USB_FLASH_DRIVE)
      ACTION_ITEM(MSG_USB_DISK, []{ card.changeMedia(&card.media_driver_usbFlash); card.mount(); ui.goto_screen(menu_media_filelist); });
    #endif
    END_MENU();
  }
#endif

void menu_media() {
  #if ENABLED(DELAYED_START) && DISABLED(MULTI_VOLUME)
    // SV06: a card with a single file (no folders) skips the file list and opens its print screen
    if (card.isMounted() && card.flag.workDirIsRoot && card.get_num_items() == 1) {
      card.selectFileByIndexSorted(0);
      if (!card.flag.filenameIsDir) {
        #if ENABLED(SPOOL_TRACKER)
          { char path[MAXPATHNAMELENGTH]; card.getAbsSelectedFilename(path); spool.file_chosen(path); }
        #endif
        ui.goto_screen(menu_sd_start);
        return;
      }
    }
  #endif
  TERN(MULTI_VOLUME, menu_media_select, menu_media_filelist)();
}

#endif // HAS_MARLINUI_MENU && HAS_MEDIA
