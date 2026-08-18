# Autonomous Irrigation Controller — ESP32 (Actuator Logic)

> A closed-loop irrigation system: reads live soil moisture, applies hysteresis-based threshold logic, and automatically switches a relay-driven DC water pump ON/OFF — no manual intervention required.

[![Platform](https://img.shields.io/badge/platform-ESP32-blue)]()
[![IDE](https://img.shields.io/badge/IDE-Arduino-teal)]()
[![Status](https://img.shields.io/badge/status-complete-brightgreen)]()
[![Internship](https://img.shields.io/badge/DecodeLabs-Internship%20Project%202-orange)]()

## Table of Contents

- [Overview](#overview)
- [Hardware Used](#hardware-used)
- [Wiring](#wiring)
- [Circuit Diagram](#circuit-diagram)
- [Relay Logic (Active-LOW)](#relay-logic-active-low)
- [Threshold Logic (with Hysteresis)](#threshold-logic-with-hysteresis)
- [Software & Dependencies](#software--dependencies)
- [How to Run](#how-to-run)
- [Results](#results)
- [Recommendations](#recommendations)
- [Full Source Code](#full-source-code)
- [Author](#author)

## Overview

**Goal:** Build an automated, closed-loop feedback system that activates mechanical hardware based on real-time environmental input.

This project reads an analog soil moisture value from a soil sensor, evaluates it against threshold values, and automatically switches a 5V relay ON/OFF to drive a DC water pump — watering the plant when the soil is dry and stopping automatically once it is wet, with no manual intervention.

**Key requirements met:**
- Read analog input from a Soil Moisture Sensor
- Design explicit threshold logic to evaluate dry vs. wet soil
- Trigger a digital output pin to switch a 5V relay module ON/OFF, simulating a water pump actuator

**Key skills demonstrated:** Analog-to-Digital Conversion (ADC), electronic relay mechanics, closed-loop threshold logic (hysteresis).

## Hardware Used

| Component | Quantity | Notes |
|---|---|---|
| ESP32 Dev Board | 1 | ADC input + digital output control |
| Soil Moisture Sensor | 1 | Analog output (AO) pin |
| 5V Single-Channel Relay Module | 1 | Active-LOW trigger |
| Small DC Water Pump | 1 | Submersible, driven via relay COM/NO |
| 9V Battery | 1 | Powers the pump circuit |
| External Regulated 5V Supply | 1 | Powers the relay coil |
| Breadboard + Jumper Wires | 1 set | Sensor + relay wiring |
| Water Container + Plant Pot | 1 each | Pump reservoir and soil test bed |

## Wiring

### Soil Moisture Sensor → ESP32

| Sensor Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| AO | GPIO 34 |

### Relay Module → ESP32 & Power

| Relay Pin | Connects To |
|---|---|
| VCC | External regulated 5V (+) |
| GND | External 5V (−) **and** ESP32 GND (common ground) |
| IN | ESP32 GPIO 26 |

> **Important:** The external 5V supply's negative (−) rail and the ESP32's GND must be tied together, or the relay's digital trigger signal from the ESP32 will not have a valid reference and will behave unpredictably.

### Relay → Pump (Actuator Wiring)

| Connection | Description |
|---|---|
| Battery (+) | → Relay COM |
| Relay NO (Normally Open) | → Pump (+) |
| Pump (−) | → Battery (−) |
| Relay NC | Not connected |

## Circuit Diagram

```
Soil moisture sensor (VCC, GND, AO)
        │ AO → GPIO34
        ▼
ESP32 dev board (3.3V, GND, GPIO34, GPIO26)
        │ GPIO26 → IN
        ▼
5V relay module (IN, VCC, GND, COM, NO) ── powered by ── Ext. 5V supply
   │ COM                              │ NO
   ▼                                  ▼
9V battery ◄── return (−) ──── DC water pump
```

- NC (Normally Closed) is left disconnected.
- Use external 5V for the relay instead of Vin from the ESP32.
- Connect the external supply's (−) to relay GND, and make it common with ESP32 GND.

## Relay Logic (Active-LOW)

This relay module is **active-LOW** — it energizes (turns ON) when its IN pin receives a **LOW** signal, not HIGH:

| ESP32 Output | Relay State | Pump |
|---|---|---|
| LOW | ON | ON |
| HIGH | OFF | OFF |

```cpp
const int RELAY_ON  = LOW;
const int RELAY_OFF = HIGH;
```

## Threshold Logic (with Hysteresis)

| ADC Value Range | Interpretation | Pump Action |
|---|---|---|
| `> 2300` (DRY_THRESHOLD) | Soil is dry | Pump turns ON |
| `< 1700` (WET_THRESHOLD) | Soil is wet | Pump turns OFF |
| Between 1700–2300 | Ambiguous / transitioning | Pump holds previous state |

This dead-band between the two thresholds is intentional — it prevents the pump from rapidly switching ON and OFF (chattering) when the soil moisture reading hovers right around a single cutoff value.

## Software & Dependencies

- Arduino IDE
- Board: **ESP32 Dev Module** (installed via Boards Manager)
- Libraries: **None** — only core `analogRead()` / `digitalWrite()` functions are used

## How to Run

1. Wire the soil moisture sensor, relay, and pump exactly as shown in [Wiring](#wiring) and the [Circuit Diagram](#circuit-diagram).
2. Double-check the common ground connection between the external 5V supply and the ESP32 — this is the most common cause of erratic relay behavior.
3. Open `Autonomous_Irrigation_Controller.ino` in Arduino IDE.
4. Select **Board: ESP32 Dev Module** and the correct COM port.
5. Click **Upload**.
6. Open `Tools` → `Serial Monitor` at **115200 baud** to watch live ADC readings and pump status.
7. Place the sensor in dry soil to confirm the pump activates, then let it water until the reading drops below the wet threshold and the pump switches off automatically.

## Results

- **Dry soil:** ADC readings around 3600–4000 (well above the 2300 dry threshold) — Relay and Pump both report **ON**.
- **After irrigation / wet soil:** ADC readings around 1200–1250 (below the 1700 wet threshold) — Relay and Pump both report **OFF**, confirming the closed-loop system shuts itself off automatically.

### Sample Serial Monitor Log

```
Dry Threshold: 2300
Wet Threshold: 1700
----------------------------------------
Soil Moisture ADC Value: 4019
Soil Status : DRY
Relay       : ON
Pump        : ON
----------------------------------------
Soil Moisture ADC Value: 3646
Soil Status : DRY
Relay       : ON
Pump        : ON
----------------------------------------
...irrigation runs, soil moisture rises...
----------------------------------------
Soil Moisture ADC Value: 1219
Soil Status : WET
Relay       : OFF
Pump        : OFF
----------------------------------------
Soil Moisture ADC Value: 1245
Soil Status : WET
Relay       : OFF
Pump        : OFF
----------------------------------------
```

## Recommendations

1. **Add a minimum pump run-time and cooldown period** so the relay can't be re-triggered too soon after switching off, protecting the pump motor from rapid cycling.
2. **Calibrate `DRY_THRESHOLD` and `WET_THRESHOLD`** for the specific soil type and sensor batch being used, since readings vary between units and soil compositions.
3. **Add a low-water-level cutoff** (e.g. a float switch in the reservoir) so the pump doesn't run dry and burn out if the water container empties.
4. **Log soil moisture readings over time** (via SD card or Wi-Fi upload) to track watering frequency and validate the threshold values are well-tuned.
5. **Move to a MOSFET-driven pump or a properly rated relay** if scaling up to a larger pump, to keep the relay operating well within its safe switching limits.

## Full Source Code

<details>
<summary><strong>Click to expand — <code>Autonomous_Irrigation_Controller.ino</code></strong></summary>

```cpp
/*
 PROJECT 2: AUTONOMOUS IRRIGATION CONTROLLER
 ESP32 + Soil Moisture Sensor + 5V Relay + DC Pump

 SOIL MOISTURE SENSOR:
   VCC -> ESP32 3.3V
   GND -> ESP32 GND
   AO  -> ESP32 GPIO 34

 RELAY:
   VCC -> External regulated 5V (+)
   GND -> External 5V (-)
   IN  -> ESP32 GPIO 26

 IMPORTANT:
   External 5V (-) and ESP32 GND must be connected together.

 PUMP:
   Battery (+) -> Relay COM
   Relay NO    -> Pump (+)
   Pump (-)    -> Battery (-)
   NC          -> Not connected
*/

// PIN REPRESENTATIONS
const int SOIL_SENSOR_PIN = 34;
const int RELAY_PIN = 26;

// SETTING THRESHOLD
const int DRY_THRESHOLD = 2300;
const int WET_THRESHOLD = 1700;

// ---------- RELAY LOGIC ----------
// Relay is active-LOW:
// LOW  = Relay ON
// HIGH = Relay OFF
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

// PUMP
bool pumpState = false;

void setup() {
  Serial.begin(115200);
  pinMode(SOIL_SENSOR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // Keep pump OFF when ESP32 starts
  digitalWrite(RELAY_PIN, RELAY_OFF);
  pumpState = false;

  Serial.println();
  Serial.println("========================================");
  Serial.println("   AUTOMATED IRRIGATION CONTROLLER");
  Serial.println("========================================");
  Serial.println("System Started");
  Serial.println();
}

void loop() {
  // Read analog soil moisture value
  int soilValue = analogRead(SOIL_SENSOR_PIN);
  Serial.print("Soil Moisture ADC Value: ");
  Serial.println(soilValue);

  // THRESHOLD LOGIC
  if (soilValue > DRY_THRESHOLD) {
    // Soil is dry
    pumpState = true;
  } else if (soilValue < WET_THRESHOLD) {
    // Soil is wet
    pumpState = false;
  }
  // Between 1700 and 2300: keep the previous pump state.
  // This prevents rapid ON/OFF switching (hysteresis).

  // RELAY CONTROL
  if (pumpState == true) {
    digitalWrite(RELAY_PIN, RELAY_ON);
    Serial.println("Soil Status : DRY");
    Serial.println("Relay       : ON");
    Serial.println("Pump        : ON");
  } else {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    Serial.println("Soil Status : WET");
    Serial.println("Relay       : OFF");
    Serial.println("Pump        : OFF");
  }

  Serial.print("Dry Threshold: ");
  Serial.println(DRY_THRESHOLD);
  Serial.print("Wet Threshold: ");
  Serial.println(WET_THRESHOLD);
  Serial.println("----------------------------------------");

  delay(2000);
}
```

</details>

## Author

**Bisma Ahmad**
Mechatronics Engineering Student — Wah Engineering College, University of Wah
IoT Engineering Intern — DecodeLabs

| | |
|---|---|
| Internship Task | Project 2 |
| Mentor | Vishal Rajpoot |
| Submission Date | Aug 15, 2026 |
