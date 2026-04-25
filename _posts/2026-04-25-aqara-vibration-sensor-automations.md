---
layout: post
title: Setting Up Aqara Vibration Sensor Automations
subtitle: A step-by-step guide to automating alerts and scenes with the Aqara vibration sensor
cover-img: /assets/img/path.jpg
thumbnail-img: /assets/img/thumb.png
share-img: /assets/img/path.jpg
tags: [smart-home, aqara, automation, how-to]
---

The Aqara Vibration Sensor (model DJT11LM) detects motion, dropping, and tilting, making it useful for securing drawers, safes, doors, and valuables. Here's how to wire up useful automations in the Aqara Home app.

## Prerequisites

- Aqara Vibration Sensor paired to an Aqara hub (M2, M3, E1, etc.)
- Aqara Home app installed on iOS or Android
- Hub and sensor showing as **online**

---

## Automation 1: Send a Notification When Vibration Is Detected

This is the most common use case — get an alert if a drawer, safe, or cabinet is disturbed.

1. Open the **Aqara Home** app and go to **Automation** (the robot icon at the bottom).
2. Tap the **+** in the top-right corner to create a new automation.
3. Under **If**, tap **Add Condition** → **Device Status**.
4. Select your vibration sensor, then choose **Vibration Detected** as the trigger.
5. Under **Then**, tap **Add Action** → **Send Notification**.
6. Customize the notification message (e.g., "Safe disturbed!") and confirm.
7. Give the automation a name and tap **Save**.

> **Tip:** You can restrict when this automation runs by tapping **Effective Period** and setting a time window — for example, only alert between 10 PM and 7 AM.

---

## Automation 2: Turn On a Light When Vibration Is Detected

Useful for a package shelf or entryway — light up the area when something moves.

1. Create a new automation as above.
2. **If**: Vibration sensor → **Vibration Detected**
3. **Then**: Add Action → **Control Device** → select your smart light → set to **Turn On**.
4. Optionally add a second **Then** action using **Delay** (e.g., 5 minutes) followed by **Turn Off** on the same light.
5. Save the automation.

---

## Automation 3: Alert on Drop Detection

The sensor also has a dedicated **Drop Detected** event — handy for fragile items or wall-mounted objects.

1. Create a new automation.
2. **If**: Vibration sensor → **Drop Detected**
3. **Then**: Send Notification (e.g., "Item may have fallen!") or trigger a siren/alert device.
4. Save.

---

## Automation 4: Tilt Threshold Alert

The vibration sensor reports tilt angle, so you can trigger automations when something tilts beyond a set degree (useful for picture frames, monitors, or equipment).

1. Create a new automation.
2. **If**: Vibration sensor → **Tilt Angle** → select a comparison (e.g., **greater than 15°**).
3. **Then**: Add your desired action (notification, light, etc.).
4. Save.

---

## Sensitivity Settings

If you're getting too many false positives, adjust the sensitivity:

1. Go to the **Devices** tab and tap your vibration sensor.
2. Tap the **settings gear** in the top-right.
3. Find **Vibration Sensitivity** and set it to **Low**, **Medium**, or **High** based on your needs.

---

## Tips

- **Arm/Disarm with a shortcut**: Create a second automation that disables the first using a **virtual switch** as a condition, so you can temporarily silence alerts without deleting the automation.
- **Group conditions**: Use **All Conditions Met** (AND) vs **Any Condition Met** (OR) to combine the vibration sensor with time-of-day or presence sensors for smarter triggering.
- **Check battery**: The vibration sensor is CR2032-powered. Low battery can cause missed events — enable low battery notifications under the device settings.
