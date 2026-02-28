---
layout: page
title: WLED Curtain Clock
subtitle: Time display on an 18×18 LED matrix
---

This project drives an **18×18 WLED LED curtain** (324 LEDs) as a real-time clock using a compact 3×5 pixel font.  Two approaches are provided — pick whichever suits you.

---

## Layout

```
18 columns × 18 rows (324 LEDs total)

Columns (x):  0-2  H-tens │  4-6  H-units │  8  colon │  10-12  M-tens │  14-16  M-units
              ↑ 3 px wide                    ↑ 1 px               ↑ 3 px wide
              blank gap at x=3, 7, 9, 13                          blank margin at x=17

Rows (y):     0-5  top blank (6 rows)
              6-10 clock digits  (5 rows — 3×5 font)
              11-17 bottom blank (7 rows)
```

The resulting image is 17 columns of content with a 1-pixel right margin — a perfect fit for 18 columns.

---

## Option A — Web Controller (no firmware change)

Download the standalone HTML file, open it **directly in your browser** (from `file://`), enter your WLED IP address, and it will push the current time to WLED every half-second using the WLED JSON API.

> **Important:** open the file from disk, not from an `https://` URL.  Browsers block outgoing `http://` requests from `https://` pages (mixed-content policy).

**[Download wled-curtain-clock-app.html](/assets/wled-clock/wled-curtain-clock-app.html)**

Features:
- Live 18×18 LED preview in the browser
- Configurable digit and colon colours
- Adjustable brightness
- 12 / 24-hour toggle
- Blinking colon toggle
- Serpentine / straight wiring toggle

Before connecting, set WLED to **Solid colour → black** so the web app has full control.

---

## Option B — WLED Usermod (on-device, no external controller)

The usermod runs entirely on the ESP and reads time from WLED's built-in NTP client.

**[Download WLEDTimeCurtain.h](/assets/wled-clock/WLEDTimeCurtain.h)**

### Installation

1. **Copy the file** into your WLED source tree:
   ```
   wled00/usermods/WLEDTimeCurtain/WLEDTimeCurtain.h
   ```

2. **Register the usermod** in `wled00/usermods/usermods_list.cpp`:
   ```cpp
   #include "usermods/WLEDTimeCurtain/WLEDTimeCurtain.h"
   // ...
   // inside registerUsermods():
   usermods.add(new WLEDTimeCurtain());
   ```

3. **Compile and flash** WLED to your ESP8266 / ESP32.

4. **Configure NTP** in WLED → Config → Time & Macros.  Set your timezone offset.

5. **Set effect to Solid / black** — the usermod overlays the clock on every frame, so a plain black background gives the cleanest result.

6. **Toggle via JSON** (optional):
   ```bash
   curl -X POST http://<wled-ip>/json \
        -H 'Content-Type: application/json' \
        -d '{"TimeCurtain": {"enabled": true}}'
   ```

### Configuration options

| Key | Type | Default | Description |
|-----|------|---------|-------------|
| `enabled` | bool | `true` | Enable/disable the clock overlay |
| `serpentine` | bool | `true` | Zigzag LED wiring (most curtains) |
| `use12h` | bool | `false` | 12-hour mode (false = 24-hour) |
| `colonBlink` | bool | `true` | Blink the colon every second |
| `digitColor` | uint32 | `0xFF8C00` | Digit colour (amber) |
| `colonColor` | uint32 | `0xFF4500` | Colon colour (orange-red) |

All settings are persisted in WLED's `cfg.json`.

---

## Font reference

```
0: ███    1: .█.    2: ███    3: ███    4: █.█
   █.█       ██.       ..█       ..█       █.█
   █.█       .█.       ███       ███       ███
   █.█       .█.       █..       ..█       ..█
   ███       ███       ███       ███       ..█

5: ███    6: ███    7: ███    8: ███    9: ███
   █..       █..       ..█       █.█       █.█
   ███       ███       ..█       ███       ███
   ..█       █.█       ..█       █.█       ..█
   ███       ███       ..█       ███       ███
```

---

## Hardware notes

- **Matrix size:** 18 × 18 = 324 LEDs
- **Wiring:** default assumes serpentine (row 0 left→right, row 1 right→left, …).  Change the toggle if your curtain is wired straight.
- **LED type:** WS2812B / SK6812 or any strip WLED supports
- **Power:** at full white brightness 324 LEDs ≈ 19 A; a dedicated 5 V PSU is recommended for anything above 20 % brightness
