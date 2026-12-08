<div align="center">

<img src="assets/diagrams/banner.svg" alt="DashCore — Sense, Communicate, Visualize" width="100%">

# DashCore

**CAN-Based Digital Instrument Cluster**

A distributed, fault-aware instrument cluster built on three ARM7 microcontrollers and a shared CAN network.

![MCU](https://img.shields.io/badge/MCU-LPC2129-1679ad?style=flat-square) ![Language](https://img.shields.io/badge/Language-Embedded%20C-1679ad?style=flat-square) ![Protocol](https://img.shields.io/badge/Protocol-CAN%202.0A-1679ad?style=flat-square) ![Bus](https://img.shields.io/badge/Bus-125%20kbps-1679ad?style=flat-square) ![Architecture](https://img.shields.io/badge/Architecture-3%20nodes-1679ad?style=flat-square) ![Display](https://img.shields.io/badge/Display-128x64%20GLCD-1679ad?style=flat-square)

[Overview](#overview) · [Architecture](#system-architecture) · [Features](#key-features) · [Hardware](#hardware) · [Node 1](#node-1--temperature-ecu) · [Node 2](#node-2--fuel-ecu) · [Node 3](#node-3--dashboard-ecu) · [Firmware](#firmware) · [Repository](#repository-layout) · [Validation](#validation) · [Build](#build-and-run)

</div>

## Overview

DashCore separates sensor acquisition from visualization: dedicated temperature and fuel ECUs publish CAN messages, while a dashboard ECU validates data, monitors communication health and renders live instrumentation. Built from register-level drivers upward, it demonstrates distributed embedded design without an RTOS.

<img src="assets/previews/prototype-concept.jpg" width="100%" alt="Illustrative three-board DashCore prototype concept">

*AI-generated prototype concept, not a wiring reference or a hardware test photograph. LED illumination and board details in this render are illustrative; the firmware behavior is represented in the state diagrams below.*

## System architecture

<img src="assets/diagrams/architecture.svg" width="100%" alt="Three LPC2129 nodes sharing a 125 kbps CAN bus">

## Key features

<table>
<tr><td width="50%"><b>Distributed CAN network</b><br>Three independent ARM7 nodes; seven standard frame identifiers.</td><td width="50%"><b>Fault supervision</b><br>Heartbeat, rolling counter, measurement and warning freshness.</td></tr>
<tr><td><b>Custom graphics engine</b><br>1 KiB framebuffer, bitmap icons and dirty-region updates.</td><td><b>Independent alerts</b><br>Eight active-low LEDs with per-node warning dependencies.</td></tr>
<tr><td><b>Signal processing</b><br>ADC averaging, fixed-point fuel filtering and hysteresis.</td><td><b>Controlled CAN recovery</b><br>Bus-off diagnostics, timed holdoff and bounded TX waits.</td></tr>
</table>

## Dashboard experience

<img src="assets/diagrams/dashboard-states.svg" width="100%" alt="Illustrative normal, concurrent warning, sensor fault and offline dashboard states">

The dashboard never treats an unavailable measurement as zero. Warnings from healthy nodes remain independent; offline or invalid sources suppress their own physical warnings. The GLCD alternates high-temperature and low-fuel messages when both are active.

## Hardware

<img src="assets/diagrams/can-wiring.svg" width="100%" alt="CANH and CANL network with two end terminations and common ground">

| Component | Configuration |
|---|---|
| Controller | 3 × Vector LPC2129 CAN Node boards |
| Clock | 12 MHz crystal; 60 MHz CCLK; 15 MHz PCLK |
| Sensors | LM35 and dry resistive float-arm sender |
| Display | KS0108-compatible 128 × 64 monochrome GLCD |
| Alerts | 8 active-low LEDs; no buzzer |

<details>
<summary><b>GPIO header reference and final pin mapping</b></summary>

<img src="assets/diagrams/gpio-reference.svg" width="100%" alt="Vector LPC2129 board header reference">

| Signal | GPIO |
|---|---|
| ADC CH1 (Nodes 1 and 2) | P0.28 |
| CAN1 receive | P0.25; dedicated TD1 transmit |
| GLCD D0–D7 | P0.0, P0.1, P0.2, P0.8, P0.4, P0.5, P0.6, P0.7 |
| GLCD RS / EN | P0.11 / P0.15 |
| GLCD RW / CS1 / CS2 | P1.21 / P1.16 / P1.17 |
| LEDs 1–8 | P0.16–P0.23 |

Verify actual board labels, chip-select wiring, voltage compatibility and termination before connecting. [Hardware setup →](docs/hardware.md)

</details>

## Node 1 — Temperature ECU

**Sense → validate → convert → warn → transmit.** Node 1 owns the LM35 acquisition and overheat hysteresis. It publishes measurements and health even when the sensor is invalid (provided CAN is available).

<img src="assets/diagrams/node1-wiring.svg" alt="Node 1 LM35 and CAN connections" width="100%">

### Node 1 pin connections

| LM35 / interface | LPC2129 board connection | Purpose |
|---|---|---|
| VS | Regulated 5 V, subject to LM35 variant | Sensor supply |
| VOUT | P0.28 / AIN1 (CH1, function 1) | Analog temperature |
| GND | GND | Common reference |
| CAN RX | P0.25 / RD1 (function 1) | CAN1 receive |
| CAN TX | Dedicated TD1 | CAN1 transmit |
| Transceiver H / L | Shared CANH / CANL | Differential bus |

For the common TO-92 LM35, verify the exact package pinout before wiring. Never connect the 5 V supply directly to AIN1. Keep analog voltage within the MCU's permitted input range.

### Node 1 working principle

| Stage | Implementation |
|---|---|
| Acquisition | 10 samples, 10-bit ADC, 3 MHz ADC clock |
| Validation | Reject zero, saturation (1023), timeout and converted values outside 0–150 °C |
| Conversion | LM35 sensitivity 10 mV/°C; nominal reference 3300 mV |
| Warning | Set above 80 °C; clear below 78 °C; retain within band and during invalid input |
| Transmission | Measurement `0x200`, warning `0x100`, heartbeat `0x700`, all every 1000 ms |

`temperature_x10 = round(sum_of_10_samples × 3300 / (10 × 1023))`

Example: 855 mV corresponds nominally to 85.5 °C; the encoded example is `57 03 01`. ADC quantization affects actual readings. Invalid temperature is `-32768`, validity `02`. The dashboard suppresses the retained warning when the measurement is unusable.

### Node 1 firmware flowchart

<img src="assets/diagrams/node1-flow.svg" alt="Node 1 actual periodic application flow" width="100%">

Source: [main.c](firmware/NODE1/main.c) · [lm35.c](firmware/NODE1/lm35.c) · [adc.c](firmware/NODE1/adc.c) · [node1.c](firmware/NODE1/node1.c)

## Node 2 — Fuel ECU

**Sense → filter → calibrate → warn → transmit.** The dry float-arm sender changes resistance with position. A voltage divider converts resistance to an ADC-compatible voltage.

<img src="assets/diagrams/node2-wiring.svg" alt="Illustrative current-limited fuel sender divider and Node 2 connections" width="100%">

*Proposed divider topology, not an as-built schematic. Actual sender resistance, fixed resistor value and direction must be verified. Do not connect the sender directly across a supply.*

### Node 2 pin connections

| Interface | LPC2129 board connection | Purpose |
|---|---|---|
| Divider supply | Regulated 3.3 V | Current-limited excitation |
| Divider junction | P0.28 / AIN1 (CH1, function 1) | Fuel analog input |
| Sender return | GND | Common reference |
| CAN RX | P0.25 / RD1 (function 1) | CAN1 receive |
| CAN TX | Dedicated TD1 | CAN1 transmit |
| Transceiver H / L | Shared CANH / CANL | Differential bus |

For the illustrated topology, `Vadc = 3.3 × Rsender / (Rfixed + Rsender)`. Select the fixed resistor from measured sender limits and allowable current; verify ADC source impedance and voltage. If resistance decreases as the float rises, reverse calibration or divider orientation as appropriate. Firmware currently assumes increasing ADC with fuel level.

### Node 2 working principle

| Stage | Implementation |
|---|---|
| Acquisition | 10 ADC samples every 500 ms |
| Validation | Every sample must be 80–920 inclusive; invalid input resets filter initialization |
| Filtering | Fixed-point scale 256; first valid sample initializes filter; subsequent updates use 1/4 correction |
| Calibration | Empty ADC 100; full ADC 900; clamp to 0–100% |
| Warning | Set below 15%; clear above 18%; retain within band or during sensor fault |
| Transmission | `0x210` every 500 ms; `0x110` on change or every 1000 ms; `0x701` every 1000 ms |

`filtered += (current - filtered) / 4` (integer arithmetic, values scaled by 256).

`fuel_percent = clamp(100 × (filtered_ADC - 100) / 800, 0, 100)`

| Settled ADC | 100 | 300 | 500 | 700 | 900 |
|---|---:|---:|---:|---:|---:|
| Fuel | 0% | 25% | 50% | 75% | 100% |

These are configured calibration points, not measured sender results. Invalid payload is `FF 02`; a valid 12% example is `0C 01`.

### Node 2 firmware flowchart

<img src="assets/diagrams/node2-flow.svg" alt="Node 2 independent sampling warning and heartbeat schedules" width="100%">

Source: [main.c](firmware/NODE2/main.c) · [fuel.c](firmware/NODE2/fuel.c) · [fuel_defines.h](firmware/NODE2/fuel_defines.h) · [node2.c](firmware/NODE2/node2.c)

## Node 3 — Dashboard ECU

**Receive → decode → supervise → visualize → alert.** Node 3 owns the display and independent warning outputs. It never substitutes zero for missing measurements.

<img src="assets/diagrams/node3-wiring.svg" alt="Node 3 display LED and CAN interfaces" width="100%">

### Node 3 pin connections

| GLCD signal | GPIO | GLCD signal | GPIO |
|---|---|---|---|
| D0 | P0.0 | D4 | P0.4 |
| D1 | P0.1 | D5 | P0.5 |
| D2 | P0.2 | D6 | P0.6 |
| D3 | P0.8 | D7 | P0.7 |
| RS | P0.11 | EN | P0.15 |
| RW | P1.21 | CS1 (firmware) | P1.16 |
| CS2 (firmware) | P1.17 | EN1 | Disabled |

D3 bypasses P0.3; data mask `0x1F7`. Chip selects are active high. Firmware CS1 selects the left controller and CS2 the right; physical module labels may require swapping the leads. Confirm orientation using a left/right test. RW is driven low for writes; avoid 5 V readback. Connect module supply, GND, reset, contrast and backlight according to its exact datasheet. Verify 3.3 V logic compatibility and disconnect conflicting UART connections.

| LED | GPIO | Function |
|---|---|---|
| 1 | P0.16 | High temperature |
| 2 | P0.17 | Low fuel |
| 3 | P0.18 | Node 1 offline |
| 4 | P0.19 | Node 2 offline |
| 5 | P0.20 | LM35 fault |
| 6 | P0.21 | Fuel sensor fault |
| 7 | P0.22 | Communication fault |
| 8 | P0.23 | Alive (500 ms half-period) |

All LEDs are active low. Use current limiting and verify board jumper routing. CAN1 uses RD1 P0.25 and dedicated TD1; connect the transceiver to the shared bus. No buzzer is used.

### Node 3 firmware flowchart

<img src="assets/diagrams/node3-flow.svg" alt="Node 3 polling application and timed tasks" width="100%">

The receiver processes up to eight attempts per loop, checks identifiers, DLC and payload validity, and timestamps accepted streams. Supervision runs before alerts and rendering. Timer0 provides a 1 ms timebase; heartbeat and display tasks run at 1000 ms and 200 ms respectively.

### Graphics engine

<img src="assets/diagrams/graphics-pipeline.svg" alt="Framebuffer and dirty-region rendering pipeline" width="100%">

The 128 × 64 monochrome display is represented by eight pages of 128 bytes (1024 bytes). Pixel coordinates select page `y / 8`, column `x`, and bit `y % 8`. Drawing primitives build text, icons, rectangles and bars in RAM. Dirty start/end columns per page limit display writes; the driver selects the next controller at column 64. The dashboard caches displayed values and redraws changed regions.

| Display region | Content |
|---|---|
| y=0–15 | Title and CAN/node status |
| y=17–34 | Temperature, icon and threshold bar |
| y=37–54 | Fuel, icon and threshold bar |
| y=56–63 | Prioritized warning line |

Source: [main.c](firmware/NODE3/main.c) · [node3.c](firmware/NODE3/node3.c) · [dashboard.c](firmware/NODE3/dashboard.c) · [glcd_graphics.c](firmware/NODE3/glcd_graphics.c) · [alert.c](firmware/NODE3/alert.c)

## Firmware

<img src="assets/diagrams/firmware.svg" width="100%" alt="Dashboard driver, decoder, supervision and output pipeline">

| Temperature | Fuel | Dashboard | Heartbeats |
|:---:|:---:|:---:|:---:|
| 1 s | 500 ms | 200 ms | 1 s |

Configured periods, not measured latency. Timeout: greater than 3 s; startup grace: 3 s.

### CAN message map

| Identifier | Message | DLC |
|---|---|---:|
| `0x100` | Overheat warning | 1 |
| `0x110` | Low-fuel warning | 1 |
| `0x200` | Temperature × 10 + validity | 3 |
| `0x210` | Fuel percentage + validity | 2 |
| `0x700` / `0x701` / `0x702` | Node heartbeats | 2 each |

Validity byte: bit 0 valid, bit 1 sensor fault. Heartbeat byte 0: bit 0 operational, bit 1 sensor fault (sensor nodes), bit 2 CAN error; byte 1 rolling counter modulo 256. Warning byte: 0 clear, 1 active. Standard 11-bit data frames; lower identifier wins arbitration when frames contend. Temperature is signed little-endian.

CAN timing: 15 MHz PCLK / (10 × 12 time quanta) = 125 kbps; nominal sample point 75%. Timer-based TX waits are bounded at 20 ms per wait with a fallback polling limit.

Example: `0x200 [57 03 01]` = 85.5 °C, valid. `0x210 [0C 01]` = 12%, valid. [Full protocol →](docs/can_protocol.md)

### Warning management

<img src="assets/diagrams/warning-dependencies.svg" alt="Per-node warning dependency logic" width="100%">

| LED | Function | LED | Function |
|---|---|---|---|
| 1 | High temperature | 5 | LM35 fault |
| 2 | Low fuel | 6 | Fuel sensor fault |
| 3 | Node 1 offline | 7 | Communication fault |
| 4 | Node 2 offline | 8 | Dashboard alive |

Per node: **offline → sensor fault → valid physical warning → normal**, subject to freshness and operational status. Communication fault and alive are separate outputs. Overheat activates above 80 °C and clears below 78 °C; low fuel activates below 15% and clears above 18%.

<img src="assets/diagrams/recovery.svg" width="100%" alt="CAN bus-off recovery state sequence">

Supervision tracks heartbeat, measurement, rolling-counter and warning freshness separately. After the 3 s startup grace, expired streams (age greater than 3000 ms) are flagged. Warning expiry suppresses the physical alert while preserving a valid numerical reading. Offline, sensor fault and stale data invalidate affected warning information; recovery requires usable data and a fresh warning. CAN recovery waits 100 ms after bus-off, releases reset mode and waits for hardware synchronization. Persistent faults may prevent recovery indefinitely without blocking the main loop. A controller recovery count is not proof of peer communication.

[Fault management →](docs/fault_management.md) · [Detailed engineering reference →](docs/engineering-reference.md)

## Validation

| Verification | Status |
|---|---|
| ARM7-target production C compilation | Passed, 28 translation units |
| Sensor conversion, faults and hysteresis | Passed, host tests |
| 16 basic warning combinations | Passed, host tests |
| Heartbeat and freshness supervision | Passed, host tests |
| Recovery state machine, all three drivers | Passed, register mocks |
| Keil builds and hardware acceptance | Developer-reported successful |
| Final hardware photographs, captures and measured results | To be added |

[Executed software results](tests/results.txt) · [Hardware acceptance checklist](docs/validation.md)

The images above are illustrative, not captured measurements. Mock-register tests do not establish electrical CAN behavior or timing. The final evidence gallery will be added when the recorded results are available. Reserve `assets/evidence/` for actual prototype, normal operation, concurrent warnings, sensor fault, offline recovery and CAN captures. The dashboard state gallery above remains explicitly illustrative.

## Repository layout

```text
DashCore/
├── .github/  # CI configuration
│   └── workflows/
│       └── firmware-tests.yml
├── assets/  # Visual assets
│   ├── diagrams/
│   │   ├── architecture.svg
│   │   ├── banner.svg
│   │   ├── can-wiring.svg
│   │   ├── dashboard-states.svg
│   │   ├── firmware.svg
│   │   ├── gpio-reference.svg
│   │   ├── graphics-pipeline.svg
│   │   ├── node1-flow.svg
│   │   ├── node1-wiring.svg
│   │   ├── node2-flow.svg
│   │   ├── node2-wiring.svg
│   │   ├── node3-flow.svg
│   │   ├── node3-wiring.svg
│   │   ├── recovery.svg
│   │   └── warning-dependencies.svg
│   ├── evidence/
│   │   └── README.md
│   └── previews/
│       └── prototype-concept.jpg
├── diagnostics/  # Archived standalone diagnostics
│   ├── NODE1/  # Temperature ECU
│   │   └── main1.c
│   ├── NODE2/  # Fuel ECU
│   │   └── main1.c
│   ├── NODE3/  # Dashboard ECU
│   │   └── main1.c
│   └── README.md
├── docs/  # Engineering references
│   ├── can_protocol.md
│   ├── engineering-reference.md
│   ├── fault_management.md
│   ├── hardware.md
│   └── validation.md
├── firmware/  # Production Keil projects
│   ├── NODE1/  # Temperature ECU
│   │   ├── adc.c
│   │   ├── adc.h
│   │   ├── adc_defines.h
│   │   ├── can.c
│   │   ├── can.h
│   │   ├── CAN_debug.ini
│   │   ├── can_defines.h
│   │   ├── clock.h
│   │   ├── defines.h
│   │   ├── delay.c
│   │   ├── delay.h
│   │   ├── lm35.c
│   │   ├── lm35.h
│   │   ├── lm35_defines.h
│   │   ├── main.c
│   │   ├── main.h
│   │   ├── node1.c
│   │   ├── node1.h
│   │   ├── node1_defines.h
│   │   ├── Node1_temp.uvproj
│   │   ├── PinFunSet.c
│   │   ├── PinFunSet.h
│   │   ├── Startup.s
│   │   ├── timer.c
│   │   ├── timer.h
│   │   ├── timer_defines.h
│   │   └── types.h
│   ├── NODE2/  # Fuel ECU
│   │   ├── adc.c
│   │   ├── adc.h
│   │   ├── adc_defines.h
│   │   ├── can.c
│   │   ├── can.h
│   │   ├── CAN_debug.ini
│   │   ├── can_defines.h
│   │   ├── clock.h
│   │   ├── defines.h
│   │   ├── delay.c
│   │   ├── delay.h
│   │   ├── fuel.c
│   │   ├── fuel.h
│   │   ├── fuel_defines.h
│   │   ├── main.c
│   │   ├── main.h
│   │   ├── node2.c
│   │   ├── node2.h
│   │   ├── node2_defines.h
│   │   ├── Node2_Fuel.uvproj
│   │   ├── PinFunSet.c
│   │   ├── PinFunSet.h
│   │   ├── Startup.s
│   │   ├── timer.c
│   │   ├── timer.h
│   │   ├── timer_defines.h
│   │   └── types.h
│   └── NODE3/  # Dashboard ECU
│       ├── alert.c
│       ├── alert.h
│       ├── alert_defines.h
│       ├── can.c
│       ├── can.h
│       ├── can_defines.h
│       ├── clock.h
│       ├── dashboard.c
│       ├── dashboard.h
│       ├── dashboard_defines.h
│       ├── defines.h
│       ├── delay.c
│       ├── delay.h
│       ├── font.c
│       ├── font.h
│       ├── glcd.c
│       ├── glcd.h
│       ├── glcd_defines.h
│       ├── glcd_graphics.c
│       ├── glcd_graphics.h
│       ├── glcd_graphics_defines.h
│       ├── glcd_icons.c
│       ├── glcd_icons.h
│       ├── main.c
│       ├── main.h
│       ├── node3.c
│       ├── node3.h
│       ├── Node3_Dashboard.uvproj
│       ├── node3_defines.h
│       ├── Node3_Integration_Test_Updated.ini
│       ├── PinFunSet.c
│       ├── PinFunSet.h
│       ├── Startup.s
│       ├── timer.c
│       ├── timer.h
│       ├── timer_defines.h
│       └── types.h
├── tests/  # Software verification
│   ├── LPC21xx.h
│   ├── results.txt
│   ├── run_tests.sh
│   ├── test3.c
│   ├── test_freshness.c
│   ├── test_recovery.c
│   └── testsensor.c
├── .gitignore
├── CHANGELOG.md
└── README.md
```

## Build and run

1. Open the three Keil projects: [Node 1](firmware/NODE1/Node1_temp.uvproj), [Node 2](firmware/NODE2/Node2_Fuel.uvproj), [Node 3](firmware/NODE3/Node3_Dashboard.uvproj).
2. Install the appropriate legacy LPC2129 device support and ARM compiler; rebuild the production targets and generate HEX files.
3. Program each board using Flash Magic and its ISP interface (12 MHz oscillator). Verify the actual COM port and board ISP settings.
4. Connect sensors, GLCD, LEDs and the terminated CAN network using the [hardware guide](docs/hardware.md).
5. Run the automated software tests on Linux or WSL with GCC and Clang:

```bash
bash tests/run_tests.sh firmware
```

## Engineering decisions

| Challenge | Solution |
|---|---|
| GLCD GPIO fault | Remapped D3 to P0.8 |
| Redundant display writes | Dirty-page column ranges |
| Misleading stale readings | Independent freshness supervision |
| Contradictory alerts | Per-node warning dependencies |
| CAN controller bus-off | Controlled recovery service |

## Roadmap

Speed/RPM acquisition · diagnostic event logging · nonvolatile calibration · stronger cross-frame consistency · automotive-grade interfaces.

## Documentation and scope

[Engineering reference](docs/engineering-reference.md) · [Hardware](docs/hardware.md) · [CAN protocol](docs/can_protocol.md) · [Fault management](docs/fault_management.md) · [Validation](docs/validation.md)

Educational bench prototype, not automotive-qualified or safety-critical. No live fuel. Third-party startup and institution-provided code remain subject to their original terms; redistribution permission must be confirmed before public publication.

<div align="center">

**DASHCORE** · Sense. Communicate. Visualize.

</div>
