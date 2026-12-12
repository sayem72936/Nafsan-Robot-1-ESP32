#!/usr/bin/env python3
"""Builds the phone apps of NAFSAN ROBOTICS R1 (ESP32 edition) - run:  python build_app.py

  NafsanRobot1_Android.aia      MIT App Inventor project (Android, Bluetooth)
  NafsanRobot1_WiFi_iPhone.html the Wi-Fi controller page (iPhone / iPad / any browser); the robot serves
                                this page itself at http://192.168.4.1 - it is built into the firmware
                                as Firmware/NafsanRobot1_ESP32/app_page.h
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "Common"))
import esp_app  # noqa: E402

H = lambda t, c, cls="": {"text": t, "hold": c, "cls": cls}          # drive while held  # noqa: E731
T = lambda t, c, cls="purple", st=None: {"text": t, "tap": c, "cls": cls, "status": st}  # noqa: E731

CFG = {
    "title": "NAFSAN R1", "sub": "4WD robot · ESP32 edition", "accent": "#ff7814",
    "tele": "Eyes -- cm",
    "items": [
        ("row", [H("↖", "G", "big"), H("▲", "F", "big acc"), H("↗", "I", "big")]),
        ("row", [H("⟲", "L", "big acc"), T("■", "S", "big red"), H("⟳", "R", "big acc")]),
        ("row", [H("↙", "H", "big"), H("▼", "B", "big acc"), H("↘", "J", "big")]),
        ("slider", {"id": "spd", "label": "Speed", "min": 1, "max": 10, "value": 8, "cmd": "#", "digit": True,
                    "sendOnConnect": True}),
        ("sec", "Modes"),
        ("row", [T("MANUAL", "M", "grey", "Manual"), T("AUTO AVOID", "A", "grey", "Auto obstacle avoid"),
                 T("LINE FOLLOW", "N", "grey", "Line follow")]),
        ("sec", "Fun"),
        ("row", [{"text": "HORN", "hold": "V", "up": "v", "cls": "green"},
                 {"text": "LIGHTS: OFF", "toggle": ("U", "u", "LIGHTS: ON", "LIGHTS: OFF"), "cls": "green"},
                 T("STOP ALL", "D", "red", "Everything stopped")]),
    ],
    "note": "Held arrows drive, release = stop.",
    "note_wifi": "Held arrows drive, release = stop.<br>Wi-Fi: NAFSAN-R1-xxxx · password nafsan123 · "
                 "http://192.168.4.1<br>Android app (Bluetooth): PhoneApp/NafsanRobot1_Android.aia",
}

if __name__ == "__main__":
    esp_app.build_all(CFG, HERE, "NafsanRobot1", "R1",
                      os.path.join(HERE, "..", "Firmware", "NafsanRobot1_ESP32"),
                      os.path.join(HERE, "..", "Images", "phone_app.png"))
