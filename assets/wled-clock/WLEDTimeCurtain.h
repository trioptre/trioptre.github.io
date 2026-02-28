#pragma once
#include "wled.h"

/*
 * WLEDTimeCurtain — WLED Usermod for 18×18 LED Matrix Curtain
 * ============================================================
 * Displays the current time (HH:MM) on an 18×18 LED curtain using a
 * compact 3×5 pixel font. The colon blinks every second.
 *
 * Matrix layout (x=0 is left, y=0 is top):
 *
 *   Columns used per element:
 *     H-tens  : x = 0–2  (3 px)
 *     H-units : x = 4–6  (3 px)
 *     Colon   : x = 8    (1 px, dots at rows +1 and +3)
 *     M-tens  : x = 10–12 (3 px)
 *     M-units : x = 14–16 (3 px)
 *     Right margin: x = 17 (blank)
 *   Total width: 17 px content + 1 px margin = 18 ✓
 *
 *   Rows used: y = 6–10 (5 px tall font, centred in 18 rows)
 *   Top margin: y = 0–5 (6 rows blank)
 *   Bottom margin: y = 11–17 (7 rows blank)
 *
 * Wiring:
 *   Default: serpentine (zigzag). Set `serpentine = false` in config
 *   if your curtain is wired straight (all rows left-to-right).
 *
 * Installation:
 *   1. Copy this file to  wled00/usermods/WLEDTimeCurtain/WLEDTimeCurtain.h
 *   2. In  wled00/usermods/usermods_list.cpp  add:
 *        #include "usermods/WLEDTimeCurtain/WLEDTimeCurtain.h"
 *      and inside registerUsermods():
 *        usermods.add(new WLEDTimeCurtain());
 *   3. Compile & flash WLED.
 *   4. In WLED → Config → Time & Macros, set your NTP server and timezone.
 *   5. Set WLED effect to "Solid" with color black so the clock is the
 *      only thing displayed.  The usermod can also be toggled via JSON:
 *        POST /json  {"TimeCurtain": {"enabled": true}}
 *
 * Configuration (persisted in cfg.json):
 *   serpentine  bool   true   Zigzag wiring (most curtains)
 *   use12h      bool   false  12-hour clock (default: 24-hour)
 *   colonBlink  bool   true   Blink colon every second
 *   digitColor  uint32 0xFF8C00  Amber — digit colour as 0xRRGGBB
 *   colonColor  uint32 0xFF4500  Orange-red — colon colour
 *
 * Version: 1.0  (2026-02)
 */

#define USERMOD_ID_TIME_CURTAIN 210   // Unique ID; change if it clashes.

class WLEDTimeCurtain : public Usermod {
 private:
  // ── Dimensions ──────────────────────────────────────────────────────────
  static constexpr uint8_t  W         = 18;
  static constexpr uint8_t  H         = 18;
  static constexpr uint16_t LED_COUNT = W * H;   // 324

  // ── Config (persisted) ──────────────────────────────────────────────────
  bool     enabled    = true;
  bool     serpentine = true;
  bool     use12h     = false;
  bool     colonBlink = true;
  uint32_t digitColor = 0xFF8C00;   // amber
  uint32_t colonColor = 0xFF4500;   // orange-red
  uint32_t bgColor    = 0x000000;   // black / off

  // ── Runtime state ───────────────────────────────────────────────────────
  bool    colonOn  = true;
  uint8_t lastSec  = 255;   // trigger first draw immediately

  // ── 3×5 pixel font for digits 0–9 ───────────────────────────────────────
  // Each row is 3 bits, MSB = left pixel.
  static const uint8_t FONT[10][5];

  // ── Helpers ─────────────────────────────────────────────────────────────

  /** Map visual (x, y) to physical LED index, handling serpentine wiring. */
  uint16_t XY(uint8_t x, uint8_t y) const {
    if (x >= W || y >= H) return LED_COUNT;          // out-of-bounds guard
    if (serpentine && (y & 1u))
      return (uint16_t)y * W + (W - 1u - x);         // odd rows go right→left
    return (uint16_t)y * W + x;
  }

  void setPixel(uint8_t x, uint8_t y, uint32_t col) {
    uint16_t idx = XY(x, y);
    if (idx < LED_COUNT) strip.setPixelColor(idx, col);
  }

  /** Draw a 3×5 digit at top-left corner (startX, startY). */
  void drawDigit(uint8_t d, uint8_t startX, uint8_t startY, uint32_t col) {
    if (d > 9) return;
    for (uint8_t row = 0; row < 5; row++) {
      uint8_t mask = FONT[d][row];
      for (uint8_t c = 0; c < 3; c++) {
        bool lit = (mask >> (2u - c)) & 1u;
        setPixel(startX + c, startY + row, lit ? col : bgColor);
      }
    }
  }

  /**
   * Draw the blinking colon (1 px wide, 5 px tall).
   * Dots appear at rows startY+1 and startY+3.
   */
  void drawColon(uint8_t x, uint8_t startY, bool visible) {
    setPixel(x, startY + 0, bgColor);
    setPixel(x, startY + 1, visible ? colonColor : bgColor);
    setPixel(x, startY + 2, bgColor);
    setPixel(x, startY + 3, visible ? colonColor : bgColor);
    setPixel(x, startY + 4, bgColor);
  }

  /** Fill every LED with bgColor (black = off). */
  void clearMatrix() {
    for (uint16_t i = 0; i < LED_COUNT; i++)
      strip.setPixelColor(i, bgColor);
  }

  /** Render HH:MM on the matrix. */
  void drawTime(uint8_t h, uint8_t m) {
    clearMatrix();
    constexpr uint8_t Y = 6;   // top row of the clock face

    drawDigit(h / 10, 0,  Y, digitColor);   // H tens
    drawDigit(h % 10, 4,  Y, digitColor);   // H units
    drawColon(        8,  Y, colonOn);       // :
    drawDigit(m / 10, 10, Y, digitColor);   // M tens
    drawDigit(m % 10, 14, Y, digitColor);   // M units
  }

 public:
  // ── Usermod interface ────────────────────────────────────────────────────

  void setup() override {}   // Nothing to initialise; NTP is handled by WLED.
  void loop()  override {}   // All work is done in handleOverlayDraw().

  /**
   * Called by WLED after it renders the current effect, immediately before
   * the frame is pushed to the LEDs.  Our clock therefore always appears on
   * top of whatever effect/colour is running.
   *
   * Tip: set WLED effect to "Solid" + colour black for a clean clock display.
   */
  void handleOverlayDraw() override {
    if (!enabled) return;

    updateLocalTime();   // sync localTime from NTP (no-op if already fresh)

    uint8_t h = hour(localTime);
    uint8_t m = minute(localTime);
    uint8_t s = second(localTime);

    if (use12h) {
      h = h % 12;
      if (h == 0) h = 12;
    }

    // Update colon visibility at each second boundary
    if (s != lastSec) {
      lastSec = s;
      if (colonBlink) colonOn = (s % 2 == 0);
    }

    drawTime(h, m);
  }

  uint16_t getId() override { return USERMOD_ID_TIME_CURTAIN; }

  // ── JSON state (runtime toggle via /json) ────────────────────────────────

  void addToJsonInfo(JsonObject& root) override {
    JsonObject user = root["u"];
    if (user.isNull()) user = root.createNestedObject("u");
    JsonArray row = user.createNestedArray(F("Time Curtain"));
    row.add(enabled ? F("enabled") : F("disabled"));
  }

  void addToJsonState(JsonObject& root) override {
    JsonObject um = root.createNestedObject(F("TimeCurtain"));
    um[F("enabled")]    = enabled;
    um[F("serpentine")] = serpentine;
    um[F("use12h")]     = use12h;
    um[F("colonBlink")] = colonBlink;
    um[F("digitColor")] = digitColor;
    um[F("colonColor")] = colonColor;
  }

  void readFromJsonState(JsonObject& root) override {
    JsonObject um = root[F("TimeCurtain")];
    if (um.isNull()) return;
    if (!um[F("enabled")].isNull())    enabled    = um[F("enabled")].as<bool>();
    if (!um[F("serpentine")].isNull()) serpentine = um[F("serpentine")].as<bool>();
    if (!um[F("use12h")].isNull())     use12h     = um[F("use12h")].as<bool>();
    if (!um[F("colonBlink")].isNull()) colonBlink = um[F("colonBlink")].as<bool>();
    if (!um[F("digitColor")].isNull()) digitColor = um[F("digitColor")].as<uint32_t>();
    if (!um[F("colonColor")].isNull()) colonColor = um[F("colonColor")].as<uint32_t>();
  }

  // ── Persistent config (saved to cfg.json) ────────────────────────────────

  void addToConfig(JsonObject& root) override {
    JsonObject top = root.createNestedObject(F("TimeCurtain"));
    top[F("serpentine")] = serpentine;
    top[F("use12h")]     = use12h;
    top[F("colonBlink")] = colonBlink;
    top[F("digitColor")] = digitColor;
    top[F("colonColor")] = colonColor;
  }

  bool readFromConfig(JsonObject& root) override {
    JsonObject top = root[F("TimeCurtain")];
    if (top.isNull()) return false;
    if (!top[F("serpentine")].isNull()) serpentine = top[F("serpentine")].as<bool>();
    if (!top[F("use12h")].isNull())     use12h     = top[F("use12h")].as<bool>();
    if (!top[F("colonBlink")].isNull()) colonBlink = top[F("colonBlink")].as<bool>();
    if (!top[F("digitColor")].isNull()) digitColor = top[F("digitColor")].as<uint32_t>();
    if (!top[F("colonColor")].isNull()) colonColor = top[F("colonColor")].as<uint32_t>();
    return true;
  }
};

// ── Font data ────────────────────────────────────────────────────────────────
// Each row is a 3-bit bitmask: bit2=left, bit1=centre, bit0=right pixel.
const uint8_t WLEDTimeCurtain::FONT[10][5] = {
  {0b111, 0b101, 0b101, 0b101, 0b111},   // 0
  {0b010, 0b110, 0b010, 0b010, 0b111},   // 1
  {0b111, 0b001, 0b111, 0b100, 0b111},   // 2
  {0b111, 0b001, 0b111, 0b001, 0b111},   // 3
  {0b101, 0b101, 0b111, 0b001, 0b001},   // 4
  {0b111, 0b100, 0b111, 0b001, 0b111},   // 5
  {0b111, 0b100, 0b111, 0b101, 0b111},   // 6
  {0b111, 0b001, 0b001, 0b001, 0b001},   // 7
  {0b111, 0b101, 0b111, 0b101, 0b111},   // 8
  {0b111, 0b101, 0b111, 0b001, 0b111},   // 9
};
