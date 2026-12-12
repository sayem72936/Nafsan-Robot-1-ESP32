#!/usr/bin/env python3
"""Draws Images/robot1_wiring_diagram.svg and .png - NAFSAN ROBOTICS R1, ESP32 edition.

Run:  python wiring_diagram.py      (the PNG needs Chrome or Edge, the SVG does not)
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import esp_wiring  # noqa: E402

ROOT = os.path.dirname(HERE)
CFG = {
    "title": "NAFSAN ROBOTICS R1",
    "motors": [("M1", ["LEFT FRONT"]), ("M2", ["RIGHT FRONT"]), ("M3", ["LEFT REAR"]), ("M4", ["RIGHT REAR"])],
    "drv": [["M1", "M3"], ["M2", "M4"]],
    "sonar": "HC-SR04P (eyes, in the face)",
    "line": [("32", "left"), ("33", "centre"), ("34", "right")],
    "buck_amps": "3 A",
    "map_title": "WHICH PART IS WHICH",
    "map_lines": ["Robot seen from above, eyes at the front:",
                  "  DRV8833 A (left side):  M1 left front · M3 left rear",
                  "  DRV8833 B (right side): M2 right front · M4 right rear",
                  "  All red motor wires on OUT1 / OUT3. A wheel turns",
                  "  backwards: swap its 2 wires.",
                  "HC-SR04P: VCC → 3V3, TRIG → GPIO 26, ECHO → GPIO 27",
                  "Line sensors (optional): OUT → GPIO 32 / 33 / 34",
                  "Lights (optional): LED + 220 Ω from GPIO 4 to GND"],
}

if __name__ == "__main__":
    esp_wiring.draw(CFG, os.path.join(ROOT, "Images", "robot1_wiring_diagram.svg"),
                   os.path.join(ROOT, "Images", "robot1_wiring_diagram.png"))
