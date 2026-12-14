# NAFSAN ROBOTICS R1 – 3D-printed Bluetooth / Wi-Fi 4WD robot (ESP32 edition)

![NAFSAN ROBOTICS R1](STL/preview_1_finished_robot.png)

A compact 4-wheel-drive robot with a friendly "face": the HC-SR04P ultrasonic sensor is its eyes and it has a grille mouth. Its brain is an **ESP32 NodeMCU-32S** (the USB-C version). A **PCA9685** board and two small **DRV8833** motor drivers drive the 4 TT gear motors. You drive it from a phone:

- **Android:** an App Inventor app over Bluetooth.
- **iPhone, iPad, or anything else with a browser:** the robot makes its own Wi-Fi hotspot and serves its controller page at **http://192.168.4.1**.

It has 3 modes: manual, auto obstacle avoid and line follow.

This is the third "brain" for the same robot, next to the Arduino Uno and BBC micro:bit editions. The body, motors, wheels and battery are the same. What's different in the ESP32 edition:

- **The ESP32 deck.** A small printed plate carries the ESP32 (lying pins-up in a cradle, so Dupont wires plug straight onto it) and the PCA9685. The deck has the same 4 screw holes as the micro:bit's electronics carrier, so it sits on the same 4 pillars (now 15 mm tall).
- **Two DRV8833 motor drivers.** They lie on the plate beside the deck, left motors on one and right motors on the other.
- **Bluetooth and Wi-Fi are built into the ESP32.** There is no module to wire, and new programs can be uploaded **over Wi-Fi**.
- **A passive buzzer** is the horn. The optional head / tail lights hang on GPIO 4.
- **The roof is closed.** The micro:bit slot is gone. A **USB-C hole in the rear** of the shell lines up with the ESP32's socket, so you can reprogram it without opening the robot.

![Robot 1 in auto-avoid mode (from the animation)](Images/robot1_animation_preview.gif)

**▶ 3D animation:** [Images/robot1_animation.mp4](Images/robot1_animation.mp4). It shows driving, the wall stop, auto avoid and line follow. The ESP32 deck goes in during the build, and the driving follows a copy of the ESP32 program.

| Folder | What's inside |
|---|---|
| `STL/` | **The final print files: 2 print beds (200 × 200 mm)**, already laid out and in print orientation, plus 3 preview pictures. Load and slice. |
| `CAD/robot1_generator.py` | The parametric source. Edit numbers and run it (then `bed_layouts.py`, `shell_v2.py` and `release.py`) to rebuild the print files. Working files go to `CAD/build/`. `check_fit.py` tests that everything fits. `esp_hw.py` is the ESP32 deck. |
| `Firmware/` | The ESP32 program: the Arduino sketch **`NafsanRobot1_ESP32/`** plus ready-made **`NafsanRobot1_ESP32_full.bin`** (first flash, no Arduino IDE needed) and **`NafsanRobot1_ESP32.bin`** (Wi-Fi updates). |
| `PhoneApp/` | **`NafsanRobot1_Android.aia`** (MIT App Inventor project, Bluetooth) and **`NafsanRobot1_WiFi_iPhone.html`** (the Wi-Fi page; the robot already serves it itself). `build_app.py` regenerates both. |
| `Images/` | Rendered previews, the assembly pictures (`guide/`), the 2D design sheet, the wiring diagram and the animation. |
| `Robot 1 (ESP32) - Build Guide.pdf` | This guide as a printable PDF. |

**2D design sheet:** top, side, front and rear views drawn to scale with the main dimensions, plus an inside view (shell removed) and the underside. Every part is numbered and listed (`CAD/design_sheet.py` regenerates it).

![2D design sheet](Images/robot1_2D_design_sheet.png)

---

## 1. Parts list

| Qty | Part | Notes |
|---|---|---|
| 1 | **ESP32 NodeMCU-32S, USB-C** (38 pins, ESP-32S / WROOM-32 module) | 25.5 × 51.5 mm, pin rows 22.9 mm (0.9") apart. The cradle has 0.4 mm play; check that yours matches before printing. |
| 1 | **PCA9685** 16-channel 12-bit PWM / servo board (Adafruit-style, 62.5 × 25.4 mm) | Makes the motor speed signals (outputs 8–15). Address 0x40: leave the address pads open. |
| 2 | **DRV8833** dual motor driver modules (the small red 2 × 6-pin board: IN1–IN4, OUT1–OUT4, VCC, GND, EEP, ULT) | One for the left motors, one for the right |
| 4 | TT gear motors (yellow, 3–6 V, double shaft) | |
| 4 | Wheels that came with the TT motors (65 mm, rubber tyres) | Nothing to print for the wheels |
| 1 | **HC-SR04P** ultrasonic sensor (the 3.3 V version, or RCWL-1601) | The eyes. The ESP32 pins are 3.3 V: the old 5 V-only HC-SR04 does not work reliably. |
| 1 | Passive buzzer module or bare passive buzzer (5 V or 3.3 V) | The horn and the beeps |
| 1 | 2 × 18650 battery holder + 2 × 18650 cells | 7.4 V |
| 1 | **5 V buck converter, 3 A or more** (for example an LM2596 module, or a 5 V fixed "mini 360" 3 A) | Turns 7.4 V into 5 V for the PCA9685, the DRV8833s and the ESP32. Set to 5.0 V before connecting. |
| 1 | Mini rocker switch KCD1 (cut-out 19 × 13 mm) | Fits in the roof |
| 3 | TCRT5000 IR line-sensor modules | Optional (line-follow mode) |
| 8 | M3 × 25 **pan-head** screws + M3 nuts | Motors: 2 per motor, nuts go in the bracket nut traps. Low heads so the wheels don't rub. |
| 8 | M3 × 10 screws | 4 for the shell (from under the plate into the shell posts), 4 for the pillars (from under the plate into each pillar) |
| 4 | **M3 × 8 countersunk** screws | ESP32 deck onto its 4 pillars |
| 2 | M2.5 × 6 self-tapping screws | PCA9685 onto the deck's 2 inner posts |
| 2 + 3 | M3 × 10 + nuts, M3 × 12 + nuts | Bumper (2 × M3 × 10) and line-sensor bracket (3 × M3 × 12) |
| 2 | 16 mm velcro straps, about 20 cm each | Hold the battery holder under the plate |
| — | Double-sided foam tape | ESP32 on its 2 ledges, the buck converter and the 2 DRV8833s |
| — | Dupont jumper wires **female–female** (about 30), 2-core wire for the motors and power | |
| — | USB-C **data** cable | Uploading the program the first time |

**No soldering on the boards:** the power goes into screw terminals and everything else plugs onto header pins with Dupont wires. You only solder the wires onto the motors (if they don't have them) and the switch. If your PCA9685 or DRV8833 came with loose header pins, solder those on first.

## 2. Printing

Print everything in **2 jobs**. Both files are in `STL/`, already laid out for a 200 × 200 mm bed, with every part in its print orientation:

| File | What's on the bed | Layout size | Settings | Supports |
|---|---|---|---|---|
| `NAFSAN_R1_BED_1_plate_pillars_deck_bracket.stl` | Chassis plate + 4 board pillars + **ESP32 deck** + line-sensor bracket | 175 × 168 × 40 mm | PLA, 0.2 mm, 3 walls, 25 % infill | none |
| `NAFSAN_R1_BED_2_shell_v2_bumper.stl` | Honeycomb body shell (roof-down) + front bumper | 177 × 127 × 52 mm | PLA, 0.2 mm, 3 walls, 15 % infill | none (all overhangs ≤ 45°, every bridge under 5 mm) |

| Finished robot | Bed 1 | Bed 2 |
|---|---|---|
| ![finished robot](STL/preview_1_finished_robot.png) | ![bed 1](STL/preview_2_BED_1_plate_pillars_deck_bracket.png) | ![bed 2](STL/preview_3_BED_2_shell_v2_bumper.png) |

- Orange looks great for the shell, dark grey for the plate and bumper.
- Not using line-follow mode? In the slicer, split BED 1 into parts ("Split to objects" in Orca or Creality Print) and delete the bracket.
- The 4 pillars stand upright on the bed (8 mm thick, 15 mm tall). The ESP32 deck prints flat side down, cradle and posts up.
- The robot uses the **wheels that came with your TT motors**, so there are no wheels to print.

### Studs that fit LEGO® bricks: 2 × 4 on top, 2 × 4 underneath

- **On top: 8 studs** (2 × 4), standard 4.8 mm studs on the standard 8 mm brick grid, in the roof, at the back. The body shell prints roof-down, so the studs stand in a pocket 1.8 mm deep with their tops level with the roof: the roof still prints flat, without supports. Push a 2 × 4 LEGO® brick or plate into the pocket, then build as big as you like on top of it.
- **Underneath: 8 sockets** (2 × 4), under the chassis plate, behind the battery (the NAFSAN ROBOTICS R1 badge is now in front of the battery). They take the studs of a 2 × 4 brick or plate from below. (Studs pointing down can't print, because the floor lies on the print bed.)
- Eight points hold far better than two, so the mount carries bigger builds: a rider, a sensor holder, a flag, a cargo box, a trailer hitch or your own add-on.
- Too tight or too loose with your bricks? Change `STUD_D` (studs) or `SOCKET_D` (sockets) in `CAD/lego.py` and re-run the generator; the notes at the top of that file say which way to go. `check_fit.py` checks that both spots are flat and solid and that a 2 × 4 brick on them stays clear of everything that moves.

### Branding

The printed parts carry engraved **NAFSAN ROBOTICS R1** lettering. Nothing extra to do, it's in the STLs:

| Part | Text | Depth |
|---|---|---|
| Body shell, roof | NAFSAN / ROBOTICS / — R1 — (reads from behind the robot) | 0.8 mm |
| Front bumper, curved face | NAFSAN ROBOTICS | 0.6 mm |
| Chassis plate, underside behind the battery | NAFSAN / ROBOTICS R1 | 0.6 mm |
| Line-sensor bracket, back face | NAFSAN R1 | 0.6 mm |
| Board pillars (all 4), around the side | NAFSAN | 0.4 mm |

- The shell prints roof-down, so the roof lettering is on the first layer. Level the bed well and don't over-squish the first layer, or the thin gaps close up.
- To make the letters stand out, rub white acrylic paint or a paint marker into them and wipe the surface clean straight away (the pictures show them painted).
- The text comes from `BRAND_TOP`, `BRAND_SUB` and `MODEL` at the top of `CAD/robot1_generator.py`.

## 3. Before printing: check your measurements

The design uses typical TT-motor dimensions and the usual NodeMCU-32S and PCA9685 sizes. Measure your parts with calipers and, if needed, change the numbers at the top of `CAD/robot1_generator.py` (or `CAD/esp_hw.py` for the ESP32 deck), then run it again.

| Parameter | Default | What it is |
|---|---|---|
| `MOTOR_THICK` | 18.8 | Motor body thickness, measured along the shaft |
| `MOTOR_HEIGHT` | 22.5 | Motor body height |
| `MOTOR_HOLE_DX` | 20.0 | Shaft centre to the two through-holes. The bracket slots allow ±3 mm. |
| `MOTOR_HOLE_DZ` | 8.75 | Half the spacing of the two holes (17.5 / 2) |
| `SHAFT_D`, `SHAFT_FLAT` | 5.45 / 3.75 | D-shaft fit in the wheel. Make them 0.1 smaller for a tighter press-fit. |
| `PILLAR_H` | 15.0 | Pillar height: puts the ESP32's USB-C socket in line with the rear hole and keeps the Dupont plugs 4 mm under the roof |
| `ESP_W`, `ESP_L` (`esp_hw.py`) | 25.6 / 51.5 | ESP32 board size: the cradle is made 0.4 mm bigger |
| `EYE_DY` | 13.0 | Half the spacing of the HC-SR04P transducers |

To regenerate: `pip install manifold3d numpy` and then `python robot1_generator.py`. `python check_fit.py` then checks that every part fits: the screw holes line up, the HC-SR04P clicks in, the ESP32 deck and its Dupont plugs stay clear of the shell, a USB-C plug reaches the ESP32 through the rear hole, and nothing collides.

## 4. Assembly

### Which part goes where

| Part | Where it goes | Fixed with |
|---|---|---|
| Chassis plate (printed) | The base. The 4 motor brackets hang underneath. | — |
| 4 × TT motor | Under the plate, one in each bracket. Shaft outward, gearbox end at the front or back, motor can towards the middle. | 2 × M3 × 25 pan-head + 2 nuts each |
| 2 × 18650 holder | Under the middle of the plate, between the motors, cells facing down | 2 velcro straps through the 4 slots |
| 4 pillars (printed) | On top of the plate, at the rear | 1 × M3 × 10 from under the plate into each |
| ESP32 deck (printed) + ESP32 + PCA9685 | On the 4 pillars. The ESP32's **USB-C end points to the rear** of the robot. | 4 × M3 × 8 countersunk into the pillars |
| 2 × DRV8833 | On the plate beside the deck: one on the left, one on the right | Foam tape |
| 5 V buck converter | Top of the plate, at the front, long side across the robot | Foam tape |
| Front bumper (printed) | Under the front edge of the plate | 2 × M3 × 10 + nuts, outer front holes |
| Line-sensor bracket (printed, optional) | Under the front of the plate, behind the bumper | 3 × M3 × 12 + nuts, middle front holes |
| 3 × TCRT5000 (optional) | Face-down under the bracket's shelf | 1 small screw each in the slots |
| Body shell (printed) | Over everything, same outline as the plate | 4 × M3 × 10 from under the plate into its 4 posts |
| HC-SR04P | Just behind the shell's front wall. The transducers are the eyes. | Pushed in from inside; 4 stop pads and 2 snap hooks hold it |
| Rocker switch | Roof hole | Snap-in |
| Buzzer | Anywhere inside, on the plate | Foam tape |
| 4 × stock wheel | On the motor shafts | The small screw that came with each wheel |

**Tools:** small Phillips and Allen (2.5 mm) screwdrivers, pliers or a 5.5 mm nut driver, side cutters, a multimeter (to set the buck converter), a soldering iron only for the motor wires and the switch.

**Before you start:**

- Solder 2 wires (red and black, about 15 cm) to each motor's terminals if they have none.
- Set the buck converter's output to **5.0 V** with the multimeter (turn its little screw) while it is powered from the battery.
- Upload the program to the ESP32 now, while it is easy to reach (section 6).
- Check your measurements first (section 3).

![Which part goes where](Images/guide/guide_00_parts_map.png)

### Step 1: Motors

![Step 1: motors](Images/guide/guide_01_motors.png)

1. Turn the plate upside down, so the 4 brackets point up.
2. Push an M3 nut into each of the 8 hex nut traps, on the inside face of the brackets (the side facing the middle of the robot). A tight nut can be pressed in with the flat of a screwdriver.
3. Lay each motor between the plate and its bracket: the **shaft points outward**, the **gearbox end towards the front or back** of the robot, and the **motor can towards the middle**. The top face of the motor rests on the plate.
4. Push 2 × M3 × 25 pan-head screws from the outside through the motor's holes and the bracket slot into the nuts. The slots let you slide the motor 3 mm forward or back so all 4 wheels line up. Tighten until the motor can't move.
5. Push the motor wires up through the oval hole on that side.

### Step 2: Battery holder

![Step 2: battery](Images/guide/guide_02_battery.png)

1. With the plate still upside down, put the 2 × 18650 holder in the middle, between the motors, with the open side (cells) facing **down** so you can change the cells later.
2. Thread one velcro strap through each pair of slots (front pair and rear pair) and close it around the holder. Pull it tight.
3. Route the battery leads up through an oval hole too.

### Step 3: Pillars, buck converter and the ESP32 deck

![Step 3: pillars, buck and the ESP32 deck](Images/guide/guide_03_boards.png)

1. Turn the plate right way up.
2. Stand a printed pillar on each of the 4 holes at the rear of the plate. Screw each one down with an M3 × 10 **from under the plate**. The screw cuts its own thread in the pillar; stop when it's snug.
3. Stick the **buck converter** to the front of the plate with foam tape, long side across the robot.
4. Stick the two **DRV8833** boards on the plate beside the deck's place, header pins up: board **A** on the left and board **B** on the right.
5. Put the empty **deck** on the pillars, with its cradle (the open end) towards the **rear**. Screw it down with 4 × M3 × 8 countersunk screws. Two of them sit inside the PCA9685's hollow outer posts and one sits under the ESP32's USB end, so do this **before** the boards go on.
6. Put a strip of foam tape on each of the cradle's 2 ledges. Press the **ESP32** in **pins up** (its metal module facing down), with the USB-C socket at the open end, facing the rear.
7. Screw the **PCA9685** onto its 4 posts with 2 × M2.5 self-tapping screws in the inner posts. The servo headers face the ESP32.

### Step 4: Motor wires to the DRV8833 boards

![Step 4: motor wires](Images/guide/guide_04_hc05_wires.png)

1. Push the motor wires to **DRV8833 A** (left side): **left front** red / black on **OUT1 / OUT2**, **left rear** on **OUT3 / OUT4**. Do the same on **DRV8833 B** (right side): **right front** on OUT1 / OUT2, **right rear** on OUT3 / OUT4. The DRV8833 pins take Dupont plugs: crimp or solder a female Dupont end onto each motor wire, or use a jumper with one end cut off.
2. Wire the 8 motor signals from the PCA9685's **PWM** row to the DRV8833 inputs with F-F jumpers (wiring diagram, section 5):
   - Channels **8, 9** go to **A IN1, IN2** (left front).
   - Channels **12, 13** go to **A IN3, IN4** (left rear).
   - Channels **10, 11** go to **B IN1, IN2** (right front).
   - Channels **14, 15** go to **B IN3, IN4** (right rear).
3. Connect the power:
   - Battery + goes to the roof switch, and the switch to buck IN+. Battery − goes to buck IN−.
   - Buck OUT+ / OUT− go to the PCA9685's blue **V+ / −** screw terminal.
   - Use leads about 20 cm long to the switch, so the shell can sit beside the chassis while you work.
4. Add the short jumpers that share this power:
   - PCA9685 right header **V+ / GND** to both DRV8833s' **VCC / GND**.
   - PCA9685 left header **V+** to the ESP32 **5V** pin.
   - ESP32 **21 / 22 / GND / 3V3** to the PCA9685 **SDA / SCL / GND / VCC**.

### Step 5: Bumper and line sensors

![Step 5: bumper and line sensors](Images/guide/guide_05_bumper_line_sensors.png)

1. Turn the plate upside down again (rest it on its sides so the deck doesn't take the weight).
2. **Bumper:** put it under the front edge, with its two tabs on the two **outer** front holes. Push 2 × M3 × 10 up through the tabs (the heads sit in the round recesses) and put a nut on each on top of the plate.
3. **Line-sensor bracket (optional):** put its top flange on the 3 **middle** front holes, with the shelf pointing forward. Fix it with 3 × M3 × 12 from below and nuts on top.
4. Screw the 3 TCRT5000 modules face-down under the shelf, one in each slot, with the sensor at the front end. Slide them so the sensors are about 3 mm above the floor. Their wires go up through the window in the bracket's wall. OUT goes to **GPIO 32** (left), **33** (centre) and **34** (right).

### Step 6: Prepare the shell

![Step 6: shell](Images/guide/guide_06_shell_prep.png)

1. Turn the shell upside down.
2. Fit the HC-SR04P **from inside**, transducers facing the front and the pins at the bottom edge (towards the open bottom):
   - Lower it in behind the 2 short front screw posts, until its top edge is level with the roof.
   - Push it straight forward. The 2 transducers go through the eye holes, and the board's ends slide between the 2 hook fingers.
   - Press until it **clicks** behind both hooks. The board then rests on 4 small pads behind the front wall, with the eyes poking out of the holes.
   - **To take it out:** unplug its 4 wires, then press both eyes from the front of the shell with your thumbs. The board pops out backwards past the hooks.
3. Press the rocker switch into the roof hole from outside until it clicks, and connect its two wires.

### Step 7: Wiring, then fit the shell

![Step 7: fit the shell](Images/guide/guide_07_shell_fix.png)

1. Plug the HC-SR04P in with 4 F-F jumper wires (section 5):
   - **TRIG → GPIO 26** and **ECHO → GPIO 27** on the ESP32.
   - **VCC → VCC** and **GND → GND** on the PCA9685's left header (3.3 V).
2. Plug the buzzer **+ → GPIO 25** and **− → GND**.
3. Check that no wire is pinched and that every Dupont plug is pushed fully down. Then lower the shell straight down onto the plate. The shell has the same outline as the plate and sits flat on top; the **USB-C hole** in the rear wall lines up with the ESP32's socket.
4. Inside, the shell has **4 screw posts** (2.9 mm pilot holes). Line them up with the 4 matching holes in the plate.
5. From under the plate, screw an M3 × 10 into each post. The first time, the screws cut their own thread in the PLA. Stop as soon as it's snug. You can take the shell off and refit it many times.

### Step 8: Wheels

![Step 8: wheels](Images/guide/guide_08_wheels.png)

1. Push each stock wheel onto its motor shaft. The flats on the shaft line up with the hole.
2. Leave a 2–3 mm gap between the wheel and the motor, so the wheel doesn't rub the motor screw heads. Spin each wheel by hand to check.
3. Fix each wheel with the small screw that came with it.

![Finished robot](Images/guide/guide_09_finished.png)

## 5. Wiring

![Wiring diagram](Images/robot1_wiring_diagram.png)

For a sharp version that you can zoom or print, open `Images/robot1_wiring_diagram.svg` (it's regenerated by `CAD/wiring_diagram.py`). The ESP32 is drawn as you see it in the robot: from below, pins up, with each pin's name next to it.

```
 BATTERY 7.4 V (+) ──► roof SWITCH ──► buck IN+      buck OUT+ (5.0 V) ──► PCA9685 V+ terminal
 BATTERY (–) ───────────────────────► buck IN–      buck OUT–         ──► PCA9685 – terminal
 PCA9685 left header  V+ ──► ESP32 5V        PCA9685 right header V+ / GND ──► DRV8833 A + B VCC / GND
```

| From | To | Note |
|---|---|---|
| ESP32 **GPIO 21 / GPIO 22** | PCA9685 **SDA / SCL** | I²C (right header) |
| ESP32 **3V3 / GND** | PCA9685 **VCC / GND** | Logic power for the PCA9685 |
| PCA9685 **8 / 9** (PWM row) | DRV8833 A **IN1 / IN2** | M1 left front |
| PCA9685 **12 / 13** | DRV8833 A **IN3 / IN4** | M3 left rear |
| PCA9685 **10 / 11** | DRV8833 B **IN1 / IN2** | M2 right front |
| PCA9685 **14 / 15** | DRV8833 B **IN3 / IN4** | M4 right rear |
| Motors | DRV8833 **OUT1 / OUT2** and **OUT3 / OUT4** | red on OUT1 / OUT3 |
| HC-SR04P **TRIG / ECHO** | **GPIO 26 / GPIO 27** | |
| HC-SR04P **VCC / GND** | PCA9685 left header **VCC / GND** (= 3.3 V) | 3.3 V only |
| Buzzer **+ / −** | **GPIO 25** / GND | |
| Line sensors **OUT** (left / centre / right) | **GPIO 32 / 33 / 34** | Optional. VCC / GND spliced onto the HC-SR04P's VCC / GND wires. |
| Lights (optional) | **GPIO 4** → LED + 220 Ω → GND | |

- **Never connect the 7.4 V battery straight to any board.** Always go through the buck converter set to 5.0 V.
- **The ESP32 pins are 3.3 V.** Never put 5 V on a GPIO.
- A wheel turns the wrong way? Swap that motor's two wires. If a whole side is backwards, set `INVERT_LEFT` / `INVERT_RIGHT` to `true` at the top of the sketch instead.

## 6. The ESP32 program

**Option A – flash the ready-made file (no Arduino IDE needed):**

1. Plug the ESP32 into the computer with a USB-C **data** cable, through the hole in the rear of the shell. If no serial port appears, install the CP210x or CH340 USB driver (whichever chip your board has).
2. Open the Espressif web flasher **https://espressif.github.io/esptool-js/** in Chrome or Edge. Set the baud rate to 460800, click **Connect** and pick the port.
3. Add **`Firmware/NafsanRobot1_ESP32_full.bin`** at flash address **0x0**, then click **Program**. If it can't connect, hold the board's **BOOT** button while it starts.
4. Press **EN** (reset). The blue LED blinks briefly every 2 seconds: the robot is waiting for a phone.

**Option B – Arduino IDE (to change the program):**

1. Install the **esp32 by Espressif Systems** board package (version 3.x) in the Boards Manager.
2. Open `Firmware/NafsanRobot1_ESP32/NafsanRobot1_ESP32.ino`. `nafsan_esp32.h` comes with it.
3. Choose these settings, then **Upload**. No extra libraries are needed.
   - Board: **ESP32 Dev Module**
   - Partition Scheme: **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)**
4. The settings are at the top of the sketch: speeds, distances, `INVERT_LEFT` / `INVERT_RIGHT` and `LINE_ON_BLACK`.

**Updates over Wi-Fi (no cable):**

1. Join the robot's Wi-Fi (section 7) and open **http://192.168.4.1/update**.
2. Pick **`NafsanRobot1_ESP32.bin`** (the small file, not `_full`).
3. To make your own, use Arduino IDE **Sketch → Export Compiled Binary**.

**Names:** the robot calls itself **NAFSAN-R1-xxxx** on Bluetooth and on Wi-Fi. xxxx comes from the ESP32's own chip number, so a class full of robots never mixes them up. The Wi-Fi password is **nafsan123**. The serial monitor (115200 baud) prints both names at start-up and accepts the same commands.

**Behaviour**

- **Manual:** hold a direction in the app. The robot drives while you hold and stops when you let go.
- **Wall stop:** in manual mode it refuses to drive forward into anything closer than 15 cm and beeps.
- **Auto Avoid:** it drives on its own. When something is closer than 25 cm it beeps, backs up, turns a random way and carries on.
- **Line Follow:** it follows a black line (15–25 mm wide electrical tape) using the 3 IR sensors, and stops if something is on the track.
- **Failsafe:** the apps repeat the held button every 200 ms. If the phone goes silent for 0.7 s or disconnects, the robot stops.
- **Telemetry:** the robot sends the distance its eyes measure to the app, where it shows live.
- **Horn and beeps:** the passive buzzer on GPIO 25.
- **Blue LED on the ESP32:**
  - Short blink every 2 s: waiting.
  - Steady: a phone is connected.
  - Double blink: auto mode.

**Commands** (one letter per line, the same over Bluetooth, Wi-Fi and USB serial). The letters are the same as the common "Bluetooth RC car" apps.

| Key | Action | Key | Action |
|---|---|---|---|
| F B L R S | forward, back, spin left, spin right, stop | G I H J | curves: fwd-left, fwd-right, back-left, back-right |
| 0 – 9, q | speed slow … fast, q = maximum | U / u | lights (GPIO 4) on / off |
| V / v | horn on / off | X / x | auto mode on / off |
| M, A, N | manual, avoid, line-follow mode | D | stop everything |
| # | app hello: turns on the failsafe and the telemetry | | |

## 7. Phone apps

![Phone app](Images/phone_app.png)

**Android – App Inventor app over Bluetooth (`PhoneApp/NafsanRobot1_Android.aia`)**

1. Open **https://ai2.appinventor.mit.edu**, sign in and choose **Projects → Import project (.aia) from my computer**.
2. Then **Build → Android App (.apk)** and install it on the phone. To try it straight away instead, use the **MIT AI2 Companion** app with **Connect → AI Companion**.
3. Pair the phone with **NAFSAN-R1-xxxx** once, in the phone's Bluetooth settings.
4. Open the app, tap **CONNECT** and pick the robot. Allow "Nearby devices" when asked.

**iPhone / iPad (and any phone, tablet or laptop) – Wi-Fi**

iPhones can't use the ESP32's Bluetooth Classic, so the robot also makes its own Wi-Fi hotspot.

1. Switch the robot on. In the phone's Wi-Fi settings, join **NAFSAN-R1-xxxx** (password **nafsan123**). Stay connected even if the phone says "No internet".
2. Open **http://192.168.4.1** in Safari or Chrome. The controller page loads from the robot itself, so nothing needs installing.
3. **Share → Add to Home Screen** makes it open like an app.

`PhoneApp/NafsanRobot1_WiFi_iPhone.html` is a copy of that page.

Both apps have:

- A big D-pad with 8 directions and a red STOP. Holding a button drives; releasing it stops.
- A speed slider (1–10).
- **MANUAL**, **AUTO AVOID** and **LINE FOLLOW** buttons.
- **HORN** (hold), **LIGHTS** toggle and **STOP ALL**.
- Live distance from the robot's ultrasonic eyes.

**Other apps:** any "Bluetooth serial terminal" or "Bluetooth RC car" app on Android works too. Send the letters above, each followed by a newline. With those apps the 0.7 s failsafe stays off.

## 8. Troubleshooting

| Problem | Fix |
|---|---|
| Nothing happens at power-on | Check that the buck converter gives 5.0 V and is wired to the PCA9685's V+ terminal the right way round. Then check the jumper from the PCA9685 left header V+ to the ESP32 5V pin. The ESP32's red power LED must be on. |
| The serial monitor says "PCA9685 not found" | Check the 4 I²C jumpers: SDA → 21, SCL → 22, VCC → 3V3, GND → GND. Leave the PCA9685's address pads open (0x40). |
| The computer doesn't see the ESP32 | Use a USB-C **data** cable (not charge-only) and install the CP210x / CH340 driver. To upload, hold **BOOT** while the upload starts. |
| Android can't find the robot | Pair it first in the phone's Bluetooth settings (NAFSAN-R1-xxxx). Turn the robot off and on, and make sure no other phone is connected to it. |
| iPhone: the page doesn't load | Check that the phone is still on the NAFSAN-R1 Wi-Fi (it may jump back to your home Wi-Fi). Type **http://** in front of 192.168.4.1. Turn off mobile data, or iOS's "Private Relay", if it keeps trying the internet. |
| Connected but the robot doesn't move | Check the 8 jumpers from PCA9685 8–15 to the DRV8833 inputs and the VCC / GND jumpers to both DRV8833s. Raise the speed slider to 5 or more. Charge the 18650s. If a DRV8833 board has no pull-up on EEP, link EEP to VCC. |
| The robot spins instead of going forward | One side is reversed. Swap that side's motor wires, or set `INVERT_LEFT` / `INVERT_RIGHT` in the sketch. |
| The ESP32 resets when the motors start | The buck converter is too weak or set too low. Use a 3 A (or bigger) converter set to 5.0 V, and charge the cells. Don't run the motors from USB power alone. |
| The distance always shows "--" | Check TRIG → GPIO 26, ECHO → GPIO 27 and VCC on 3.3 V. Use the **HC-SR04P** (3.3 V) version. |
| The robot stops in front of nothing | The ultrasonic sensor is seeing the floor or a tilted wall. Make sure the sensor has clicked in behind both hooks, with both eyes fully in their holes. |
| Line follow drives off the line | Adjust the little screw on each TCRT5000 so its LED turns on over the black tape and off over the floor. Use a matt floor and 15–25 mm black tape. If your modules output 0 on black, set `LINE_ON_BLACK = 0` in the sketch. |
| A wheel is loose on the shaft | Fit the small screw that came with the wheels through the hub into the shaft. |

![underside](Images/robot1_underside.png)

## Licence

© 2026 NAFSAN ROBOTICS.

- **3D designs, pictures and this guide** (`STL/`, `Images/`, the PDF, this README): [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/). Build it, change it and share it for non-commercial use, with credit to NAFSAN ROBOTICS R1. Selling printed parts or kits needs our permission.
- **Code** (`CAD/`, `Firmware/`, `PhoneApp/`): MIT.

See [LICENSE](LICENSE) for the full text.

ESP32 is a trademark of Espressif Systems (Shanghai) Co., Ltd. NAFSAN ROBOTICS is not connected with or endorsed by Espressif. App Inventor is a project of MIT. LEGO® is a trademark of the LEGO Group, which does not sponsor or endorse this project.
