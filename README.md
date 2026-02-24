# Plotter

## Description

A two-axis CNC plotter built with an Arduino Nano microcontroller. The system demonstrates the core principles of computer numerical control using accessible, low-cost components. The plotter draws precise geometric shapes on a flat surface using 28BYJ-48 stepper motors for movement along the X and Y axes. The mechanical structure uses 3D-printed rack and pinion gears for linear motion conversion.

---

## Table of Contents

- [Features](#features)
- [Hardware Components](#hardware-components)
- [Wiring Overview](#wiring-overview)
- [Tech Stack](#tech-stack)
- [How It Works](#how-it-works)
- [Implemented Drawings](#implemented-drawings)
- [Getting Started](#getting-started)
- [Project Structure](#project-structure)
- [Precision Results](#precision-results)
- [Known Issues and Solutions](#known-issues-and-solutions)
- [Future Improvements](#future-improvements)

---

## Features

- Two-axis CNC motion control using stepper motors
- Trapezoidal acceleration and deceleration via the AccelStepper library
- Absolute position movement with `moveToAbsolute()` helper function
- Drawing of precise geometric shapes: rectangle and square
- Serial communication for debugging at 9600 baud
- Single-execution mode — draws the shape once and stops

---

## Hardware Components

| Component | Model | Specifications |
|---|---|---|
| Microcontroller | Arduino Nano | ATmega328P, 16 MHz |
| Motor X axis | 28BYJ-48 | 5V DC, 4096 steps/rotation |
| Motor Y axis | 28BYJ-48 | 5V DC, 4096 steps/rotation |
| Driver X axis | ULN2003 | 500 mA per channel |
| Driver Y axis | ULN2003 | 500 mA per channel |
| Power supply | DC Adapter | 12V, 2A |
| Frame | 3D-printed parts | Rack and pinion gear mechanism |

---

## Wiring Overview

- Both stepper motors connect to the Arduino through ULN2003 driver modules
- Motor X is connected to pins: A1, A2, A3, A4
- Motor Y is connected to pins: 2, 3, 4, 5
- Motors are powered at 5V from the Arduino
- Serial communication is active at 9600 baud for debugging output

---

## Tech Stack

| Layer | Technology |
|---|---|
| Language | C++ (Arduino) |
| Microcontroller | Arduino Nano (ATmega328P) |
| Motor control library | AccelStepper |
| IDE | Arduino IDE |

---

## How It Works

The system converts rotary motion from the stepper motors into linear movement using 3D-printed rack and pinion gears.

Steps per centimeter are calculated at startup using the formula:

```
stepsPerCm = STEPS_PER_ROTATION / (PI * wheelDiameter_mm / 10)
```

With `STEPS_PER_ROTATION = 4096` and `wheelDiameter_mm = 10`, this gives approximately 1303 steps per centimeter.

The `moveToAbsolute()` function moves a motor to a specified absolute position and waits for the movement to complete before continuing:

```cpp
void moveToAbsolute(AccelStepper &stepper, long target) {
  stepper.moveTo(target);
  while (stepper.distanceToGo() != 0) {
    stepper.run();
  }
}
```

---

## Implemented Drawings

### Rectangle (3 cm x 2 cm)

Draws a closed rectangle by moving the Y axis 3 cm forward, X axis 3 cm forward, Y axis back to 0, and X axis back by 2 cm.

```cpp
long dist      = stepsPerCm * 3.0;  // 3 cm
long distShort = stepsPerCm * 2.0;  // 2 cm

moveToAbsolute(stepperY, dist);
moveToAbsolute(stepperX, dist);
moveToAbsolute(stepperY, 0);
moveToAbsolute(stepperX, dist - distShort);
```

### Square (1.2 cm x 1.2 cm)

Draws a perfect square by moving both axes equally and returning to the origin.

```cpp
long dist = stepsPerCm * 1.2;  // 1.2 cm

moveToAbsolute(stepperY, dist);
moveToAbsolute(stepperX, dist);
moveToAbsolute(stepperY, 0);
moveToAbsolute(stepperX, 0);
```

### Comparison

| Aspect | Rectangle | Square |
|---|---|---|
| Dimensions | 3 x 2 cm | 1.2 x 1.2 cm |
| Symmetry | Symmetric | Perfectly symmetric |
| Closed shape | Yes | Yes |
| Purpose | Demonstrates dimensional flexibility | Demonstrates precision |

---

## Getting Started

### Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software)
- AccelStepper library — install via Arduino Library Manager: **Sketch > Include Library > Manage Libraries > search "AccelStepper"**

### Installation

1. Clone the repository

   ```bash
   git clone https://github.com/Adriana46Z/Plotter.git
   cd Plotter
   ```

2. Open the desired sketch in Arduino IDE

   - For rectangle: open `dreptunghi_cod/`
   - For square: open `patratcod/`

3. Connect the Arduino Nano via USB

4. Select the correct board and port in Arduino IDE

   - **Tools > Board > Arduino Nano**
   - **Tools > Processor > ATmega328P**
   - **Tools > Port > (your COM port)**

5. Upload the sketch

6. Open the Serial Monitor at 9600 baud to monitor execution

---

## Project Structure

```
Plotter/
├── dreptunghi_cod/           
├── patratcod/                
├── Plotter__SSC_final3.pdf   
├── video_functionare.mp4    
└── README.md
```

---

## Precision Results

| Parameter | Expected | Measured | Error |
|---|---|---|---|
| Square side length | 1.20 cm | 1.18 cm | -1.67% |
| Rectangle long side | 3.00 cm | 2.95 cm | -1.67% |
| Rectangle short side | 2.00 cm | 1.97 cm | -1.50% |
| Repeatability | ±0.1 mm | ±0.3 mm | Acceptable |
| Maximum speed | 1000 steps/s | 700 steps/s | Mechanical limitation |

The average error of approximately 1.6% is acceptable given the components used. Motors operate at stable temperatures (~50°C) during continuous use.

---

## Known Issues and Solutions

| Problem | Solution |
|---|---|
| Step loss at speeds above 800 steps/s | Maximum speed limited to 700 steps/s |
| Mechanical backlash in the transmission | Belt tension adjusted to minimize play |
| Incorrect motor directions | Used `setPinsInverted(true, false, false)` in software |

---

## Future Improvements

**Hardware:**
- Replace 28BYJ-48 motors with NEMA 17 for higher speed and precision
- Add optical limit switches for automatic homing
- Implement a Z axis for pen lift control
- Use aluminum extrusion profiles for a more rigid frame

**Software:**
- Add a G-code interpreter for compatibility with standard CNC software
- Develop a PC interface for loading custom shapes
- Implement wireless control via Bluetooth or Wi-Fi
- Port to Marlin or GRBL firmware

**Functional extensions:**
- Text rendering algorithms
- Bitmap to vector conversion for image plotting
- Continuous shapes such as spirals and circles
- Conversion to a 3D printer with an extruder

---
