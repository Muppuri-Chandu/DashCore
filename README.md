<div align="center">

<img src="assets/diagrams/banner.svg" alt="DashCore — Sense, Communicate, Visualize" width="100%">

# DashCore

**CAN-Based Digital Instrument Cluster**

A distributed, fault-aware instrument cluster built on three ARM7 microcontrollers and a shared CAN network.

![MCU](https://img.shields.io/badge/MCU-LPC2129-1679ad?style=flat-square) ![Language](https://img.shields.io/badge/Language-Embedded%20C-1679ad?style=flat-square) ![Protocol](https://img.shields.io/badge/Protocol-CAN%202.0A-1679ad?style=flat-square) ![Bus](https://img.shields.io/badge/Bus-125%20kbps-1679ad?style=flat-square) ![Architecture](https://img.shields.io/badge/Architecture-3%20nodes-1679ad?style=flat-square) ![Display](https://img.shields.io/badge/Display-128x64%20GLCD-1679ad?style=flat-square)

[Overview](#overview) · [Architecture](#system-architecture) · [Features](#key-features) · [Hardware](#hardware) · [Firmware](#firmware) · [Validation](#validation) · [Build](#build-and-run)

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

Example: `0x200 [57 03 01]` = 85.5 °C, valid. `0x210 [0C 01]` = 12%, valid. [Full protocol →](docs/can_protocol.md)

### Warning management

| LED | Function | LED | Function |
|---|---|---|---|
| 1 | High temperature | 5 | LM35 fault |
| 2 | Low fuel | 6 | Fuel sensor fault |
| 3 | Node 1 offline | 7 | Communication fault |
| 4 | Node 2 offline | 8 | Dashboard alive |

Per node: **offline → sensor fault → valid physical warning → normal**, subject to freshness and operational status. Communication fault and alive are separate outputs. Overheat activates above 80 °C and clears below 78 °C; low fuel activates below 15% and clears above 18%.

<img src="assets/diagrams/recovery.svg" width="100%" alt="CAN bus-off recovery state sequence">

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

The images above are illustrative, not captured measurements. Mock-register tests do not establish electrical CAN behavior or timing. The final evidence gallery will be added when the recorded results are available.

## Repository layout

```text
DashCore/
├── firmware/       # Three independent Keil projects
│   ├── NODE1/      # Temperature ECU
│   ├── NODE2/      # Fuel ECU
│   └── NODE3/      # Dashboard ECU
├── assets/         # Branding, diagrams, concept previews
├── docs/           # Engineering reference and setup
├── diagnostics/    # Standalone diagnostic source (archival)
├── tests/          # Host regression and ARM compilation checks
├── .github/        # Automated software tests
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
