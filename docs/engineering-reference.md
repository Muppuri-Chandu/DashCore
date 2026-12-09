<div align="center">

# DASHCORE

### CAN-Based Digital Instrument Cluster

**Distributed sensing · Bare-metal firmware · Fault-aware instrumentation**

![Embedded C](https://img.shields.io/badge/Language-Embedded%20C-00599C?style=flat-square)
![ARM7](https://img.shields.io/badge/MCU-LPC2129%20ARM7TDMI-334155?style=flat-square)
![CAN](https://img.shields.io/badge/CAN-125%20kbps-00796B?style=flat-square)
![Keil](https://img.shields.io/badge/IDE-Keil%20%C2%B5Vision4-3949AB?style=flat-square)
![GLCD](https://img.shields.io/badge/Display-128%C3%9764-475569?style=flat-square)
![Validation](https://img.shields.io/badge/Software%20tests-Passed-16803C?style=flat-square)

A three-node embedded instrument cluster that acquires temperature and fuel level, exchanges structured CAN messages, and presents live measurements and independently supervised warnings on a graphical dashboard.

[Architecture](#system-architecture) · [CAN protocol](#can-communication-protocol) · [Hardware](#hardware-implementation) · [Build](#build-and-run) · [Validation](#verification-and-validation)



</div>

## Project overview

DashCore models the distributed architecture of an automotive instrument cluster using three independent LPC2129 microcontrollers. Instead of connecting every sensor to one controller, dedicated acquisition nodes process their own measurements and publish them over a shared Controller Area Network (CAN). A third node acts as the instrument cluster, combining numerical readings, graphical indicators, communication health and warning outputs.

The engineering objective is not simply to display sensor values: it is to ensure that unavailable or invalid information is distinguishable from a legitimate measurement, that faults in one sensing node do not unnecessarily suppress the other, and that communication recovery does not require a full MCU reset.

> Educational bench prototype, not an automotive-qualified or safety-critical instrument. Temperature and fuel level are demonstrated using laboratory sensors, not a running vehicle or live fuel.

## Key capabilities

| Domain | Implementation |
|---|---|
| Distributed architecture | Three independent firmware projects on ARM7TDMI controllers |
| Sensor acquisition | 10-bit ADC, ten-sample averaging, integer temperature conversion |
| Fuel processing | Calibrated resistive sender, fixed-point low-pass filter, saturation and fault checks |
| Communication | Classical CAN, 11-bit identifiers, 125 kbps, periodic and event-driven frames |
| Fault supervision | Heartbeat, rolling counter, measurement and warning freshness monitoring |
| Recovery | Bus-off detection, timed holdoff, hardware synchronization and bounded TX waits |
| Graphics | 1 KiB framebuffer, pixel primitives, bitmap icons, dirty-page column ranges |
| Alerts | Eight active-low LEDs, dependent per-node warnings, independent cross-node warnings |
| Verification | Keil builds, Proteus experiments, physical prototype and automated C regression tests |

## System architecture

```mermaid
flowchart LR
    T[LM35 temperature sensor] --> A[Node 1: Temperature]
    F[Resistive float sender] --> B[Node 2: Fuel]
    A <--> BUS[Shared CAN1 bus / 125 kbps]
    B <--> BUS
    BUS <--> C[Node 3: Dashboard]
    C --> G[128 x 64 GLCD]
    C --> L[Eight warning and status LEDs]
```

| Node | Responsibility | Transmitted information |
|---|---|---|
| Node 1 | Acquire, validate and convert LM35 output; evaluate overheat hysteresis | Temperature, overheat warning, heartbeat |
| Node 2 | Acquire and filter sender voltage; map calibrated ADC counts to fuel percentage | Fuel level, low-fuel warning, heartbeat |
| Node 3 | Decode messages, supervise freshness, render dashboard and drive alerts | Dashboard heartbeat |



## Hardware implementation

| Component | Configuration |
|---|---|
| MCU | NXP LPC2129, ARM7TDMI-S, three boards |
| Oscillator / CPU / peripheral clock | 12 MHz / 60 MHz / 15 MHz |
| ADC | 10-bit, channel 1, nominal 3.3 V reference |
| CAN | CAN1 with board-level transceivers |
| Temperature sensor | LM35, nominal 10 mV/°C |
| Fuel sensor | Two-wire resistive float-arm sender, dry bench setup |
| Display | KS0108-compatible 128 × 64 monochrome GLCD |
| Alert panel | Eight active-low LEDs with suitable current limiting |
| Development | Keil µVision4, Embedded C, Proteus, Flash Magic ISP |

### CAN physical network

```text
 120 Ω                                                    120 Ω
   │                                                        │
   ├────────────── CANH ────────────────────────────────────┤
   │        │                 │                  │          │
   │     Node 1            Node 2             Node 3        │
   │        │                 │                  │          │
   ├────────────── CANL ────────────────────────────────────┤
            └──────────── Common ground ─────────┘
```

Use two 120 Ω terminations at the physical bus ends, not one at every node. With power removed, a correctly terminated network typically measures approximately 60 Ω across CANH and CANL. Check existing board termination jumpers before adding resistors. Use a common ground and suitable transceivers; never connect CANH/CANL directly to MCU logic pins.

### GPIO mapping

Node 1 and Node 2 use P0.28 (ADC CH1). All three nodes use CAN1 RD1 on P0.25 and the dedicated TD1 pin.

| GLCD signal | Node 3 GPIO | GLCD signal | Node 3 GPIO |
|---|---|---|---|
| D0 | P0.0 | D4 | P0.4 |
| D1 | P0.1 | D5 | P0.5 |
| D2 | P0.2 | D6 | P0.6 |
| D3 | P0.8 | D7 | P0.7 |
| RS | P0.11 | EN | P0.15 |
| CS1 | P1.16 | CS2 | P1.17 |
| RW | P1.21 | Optional EN1 | Disabled |

Chip selects are active high in the final source. P0.3 is intentionally unused; D3 was remapped to P0.8. The driver packs this non-contiguous bus using `0x000001F7`, while the LED bank uses `0x00FF0000`. The masks do not overlap. Disconnect conflicting UART/peripheral connections when these pins are used as GPIO.

Confirm the actual GLCD module's pinout, contrast circuit, reset polarity and logic thresholds. The driver uses writes only; do not expose MCU pins to incompatible readback voltage. Supply the LM35 according to its exact variant and keep ADC input within its allowed range. Use a current-limited divider for the resistive sender; never wire an unverified sender directly across a supply.

## Firmware architecture

```mermaid
flowchart TB
    APP[Application main loops] --> LOGIC[Sensor processing / message encoding / supervision]
    APP --> UI[Dashboard and alert logic]
    LOGIC --> DRV[ADC / CAN / Timer0]
    UI --> GRAPH[Graphics / font / icons]
    GRAPH --> GLCD[GLCD driver]
    DRV --> HW[LPC2129 registers and GPIO]
    GLCD --> HW
    UI --> HW
```

Each node is an independent bare-metal project. Hardware-specific operations are separated from application algorithms through modular C drivers and configuration headers. A free-running Timer0 provides millisecond scheduling without an RTOS or application interrupt handlers. The dashboard limits CAN reception to eight attempts per loop to avoid monopolizing foreground processing.

| Module | Responsibility |
|---|---|
| `PinFunSet.c`, `defines.h`, `types.h` | Pin multiplexing, bit operations and common types |
| `Startup.s`, `clock.h` | Startup and clock configuration |
| `adc.c`, `timer.c`, `delay.c` | Acquisition, timebase and peripheral delays |
| `can.c`, `can_defines.h` | Frame transfer, diagnostics, timeout and recovery |
| `lm35.c`, `fuel.c` | Measurement conversion and hysteresis |
| `node1.c`, `node2.c` | Sensor-node CAN payload construction |
| `node3.c` | Message decoding and fault supervision |
| `glcd.c`, `glcd_graphics.c` | Display bus and framebuffer drawing |
| `font.c`, `glcd_icons.c`, `dashboard.c` | Text, icons and dashboard composition |
| `alert.c` | Active-low warning and alive outputs |

### Scheduling

| Task | Nominal interval |
|---|---:|
| Temperature acquisition / publication | 1000 ms |
| Fuel acquisition / publication | 500 ms |
| Warning publication | On change and 1000 ms refresh |
| Heartbeat (each node) | 1000 ms |
| Dashboard refresh | 200 ms |
| Alive LED toggle | 500 ms |
| Alternating physical warning text | 1000 ms |
| Startup grace | 3000 ms |
| Heartbeat, measurement, counter and warning expiry | Age > 3000 ms |

These are configured scheduling intervals, not measured worst-case execution times. CAN transmission is bounded but synchronous; the foreground loop is not a hard-real-time scheduler.

## Sensor processing

### Node 1 — Temperature

The LM35 output is digitized using ten ADC samples. Zero, saturation and ADC timeout values are rejected. With nominal reference voltage 3300 mV and 10-bit maximum code 1023:

```text
V_mV = ADC_average × 3300 / 1023
Temperature_°C = V_mV / 10
Temperature_x10 = round(V_mV)
```

The implementation uses integer arithmetic with rounding on the accumulated samples. Temperature is represented as a signed 16-bit value in tenths of a degree; the accepted application range is 0–150.0 °C, with `-32768` reserved for invalid data. Display resolution of 0.1 °C does not imply 0.1 °C measurement accuracy.

### Node 2 — Fuel

The sender voltage is sampled ten times, validated and averaged. A fixed-point filter smooths changes without floating-point arithmetic:

```text
X = sum(ADC samples) × 256 / 10
F = F + (X - F) / 4
Fuel_% = clamp(100 × (F - Empty × 256) / ((Full - Empty) × 256), 0, 100)
```

The first valid sample initializes the filter; invalid input resets filter initialization. The source defaults are empty = 100, full = 900 and valid ADC range = 80–920. These are firmware calibration constants, not universal sender characteristics. Recalibrate for a different divider or sender. The linear mapping estimates float position; actual tank volume may require a nonlinear calibration curve.

### Warning hysteresis

| Warning | Activate | Clear | Between thresholds |
|---|---|---|---|
| Overheat | > 80.0 °C | < 78.0 °C | Retain previous state |
| Low fuel | < 15% | > 18% | Retain previous state |

Hysteresis prevents repeated toggling near thresholds. The dashboard independently suppresses warnings when their source data becomes unavailable.

## CAN communication protocol

DashCore uses Classical CAN standard data frames, not CAN FD or a standardized automotive diagnostic protocol. The application defines its own identifiers and payloads.

### Bit timing

| Parameter | Value |
|---|---:|
| PCLK | 15 MHz |
| Prescaler | 10 (BRP field = 9) |
| Synchronization segment | 1 TQ |
| TSEG1 / TSEG2 | 8 / 3 TQ |
| SJW | 1 TQ |
| Total bit time | 12 TQ |
| Sample point | 75% |
| C1BTR | `0x00270009` |
| Bit rate | 125,000 bit/s |

`Bit rate = 15,000,000 / (10 × 12)`

### Message dictionary

| CAN ID | Source | DLC | Byte layout | Nominal period |
|---|---|---:|---|---|
| `0x100` | N1 | 1 | Overheat: 0/1 | Change + 1 s |
| `0x110` | N2 | 1 | Low fuel: 0/1 | Change + 1 s |
| `0x200` | N1 | 3 | Temperature LSB, MSB, validity | 1 s |
| `0x210` | N2 | 2 | Fuel %, validity | 500 ms |
| `0x700` | N1 | 2 | Status, counter | 1 s |
| `0x701` | N2 | 2 | Status, counter | 1 s |
| `0x702` | N3 | 2 | Status, counter | 1 s |

Temperature uses signed little-endian encoding. Measurement validity is `0x01` for valid or `0x02` for sensor fault. Heartbeat bit 0 indicates operational state, bit 1 sensor fault, bit 2 CAN error; remaining bits are reserved. The rolling counter wraps modulo 256.

| Illustrative frame | Payload (hex) | Interpretation |
|---|---|---|
| `0x200` | `57 03 01` | 855 / 10 = 85.5 °C, valid |
| `0x210` | `0C 01` | 12%, valid |
| `0x100` | `01` | Overheat active |
| `0x110` | `01` | Low fuel active |
| `0x701` | `01 2A` | Operational, counter 42 |

These examples illustrate encoding, not a captured bus trace. Warning identifiers are lower than measurement and heartbeat identifiers, giving warnings higher arbitration priority when frames contend simultaneously. Normal periodic traffic is eight frames per second, excluding event-driven changes and retransmissions.

## Dashboard graphics engine

The 128 × 64 display contains 8192 monochrome pixels, organized into eight pages of eight vertical pixels. The framebuffer uses 1024 bytes. Drawing operations modify memory first, and dirty start/end columns track the affected range on each page. The update routine writes only changed ranges, handling the controller boundary at column 64. Dashboard caches avoid redrawing unchanged regions.

```text
┌──────────────────────────────┐
│           DASHCORE           │  y = 0–7
│ CAN:OK   N1:OK   N2:OK       │  y = 8–15
│ TEMP: 31.5 °C                │
│ [███████──────────────]      │  temperature region
│ FUEL: 32%                    │
│ [██████───────────────]      │  fuel region
│           NORMAL             │  y = 56–63
└──────────────────────────────┘
```

The diagram is a schematic representation, not a pixel-exact screenshot. The graphics layer supports pixels, horizontal/vertical lines, rectangles, filled bars, bitmap icons, text and inversion. Temperature and fuel bars include threshold markers. Unavailable readings use `--.-` or `--`, rather than displaying stale values as current.

## Warning and fault management

### Independent LED panel

| LED | GPIO | Meaning |
|---|---|---|
| L1 | P0.16 | High temperature |
| L2 | P0.17 | Low fuel |
| L3 | P0.18 | Node 1 offline |
| L4 | P0.19 | Node 2 offline |
| L5 | P0.20 | Temperature sensor fault |
| L6 | P0.21 | Fuel sensor fault |
| L7 | P0.22 | Communication fault |
| L8 | P0.23 | Dashboard alive (1 s blink cycle) |

Outputs are active low. The buzzer concept was replaced with independent visual indicators so multiple legitimate warnings can remain visible simultaneously.

```mermaid
flowchart TD
    A[Evaluate one sensor node] --> B{Offline?}
    B -- Yes --> C[Offline indication; suppress sensor and physical warning]
    B -- No --> D{Qualified sensor fault?}
    D -- Yes --> E[Sensor fault; suppress physical warning]
    D -- No --> F{Measurement and warning usable?}
    F -- Yes --> G[Apply received warning state]
    F -- No --> H[Suppress physical warning; supervise communication]
```

The same dependency logic is applied independently to each sensor node. Representative warning combinations below exclude the alive LED, which continues blinking.

| Node 1 | Node 2 | Active warning LEDs |
|---|---|---|
| Normal | Normal | None |
| High temperature | Low fuel | L1, L2 |
| Sensor fault | Low fuel | L5, L2 |
| High temperature | Sensor fault | L1, L6 |
| Offline | Low fuel | L3, L2, L7 |
| High temperature | Offline | L1, L4, L7 |
| Both sensors faulty | Both sensors faulty | L5, L6 |
| Offline | Offline | L3, L4, L7 |
| Valid temperature, missing warning | Normal | L7 |

The GLCD has one warning line: communication/offline faults take precedence, followed by sensor faults, then physical warnings. High temperature and low fuel alternate when both are active. The LED panel is not restricted to this display priority.

### Communication supervision

Node 3 validates identifiers, DLCs, payload ranges and status flags. It separately tracks the last heartbeat, last measurement, last warning and last rolling-counter change. A startup grace period avoids premature offline declarations. Missing heartbeat marks the node offline; stale measurement or stuck counter prevents the affected reading from being used. A missing warning stream with a usable measurement suppresses the physical warning and raises communication fault without hiding the valid numerical reading.

Fresh usable information is required after recovery; previously cached warnings are invalidated when source availability is lost. The other sensor node remains independently supervised.



## CAN diagnostics and automatic recovery

All three nodes expose hardware error counters, status snapshots and software event counters through debugger-visible variables. Timer-based TX waits are configured for 20 ms per wait, with a backup polling limit. The backup limit may expire sooner depending on execution speed.

```mermaid
stateDiagram-v2
    [*] --> Normal
    Normal --> Holdoff: Bus-off observed
    Holdoff --> Synchronize: 100 ms elapsed / release reset
    Synchronize --> Synchronize: Bus-off or reset still active
    Synchronize --> Normal: Bus-off clear and reset released
```

`CAN_Service()` runs in the foreground loop. It detects bus-off, waits without blocking the application, releases CAN reset mode and allows the hardware to complete bus-free synchronization. It does not force-clear error counters to bypass recovery. Transmission is prevented while the controller is unavailable. Persistent physical faults can keep synchronization incomplete indefinitely.

| Debug variable | Meaning |
|---|---|
| `canGlobalStatus` | C1GSR snapshot |
| `canTxErrorCount`, `canRxErrorCount` | Hardware error counter fields |
| `canBusOff`, `canErrorState` | Bus-off and error-warning status |
| `canRecoveryState` | Normal (0), holdoff (1), synchronization (2) |
| `canBusOffCount` | Observed bus-off transitions |
| `canRecoveryCount` | Completed controller recovery transitions |
| `canTxTimeoutCount` | Observed transmit timeouts |

Controller recovery is not proof of successful frame delivery; fresh messages and heartbeat supervision provide application-level confirmation.

## Repository structure

```text
DashCore/
├── README.md
├── CHANGELOG.md
├── DashCore_Firmware/
│   ├── NODE1/                 # Temperature firmware
│   ├── NODE2/                 # Fuel firmware
│   └── NODE3/                 # Dashboard firmware
├── diagnostics/               # Standalone development experiments
├── tests/                     # Host tests and ARM compilation checks
├── docs/                      # Supporting technical documentation
├── assets/images/             # Prototype photographs
└── .github/workflows/         # Automated software checks
```

## Build and run

### Prerequisites

Keil µVision4 with ARM compiler and LPC2129 device support, three compatible boards, suitable power supplies and transceivers, GLCD, sensors, LEDs and ISP programming interface.

1. Open the production projects separately:
   - [`Node1_temp.uvproj`](../DashCore_Firmware/NODE1/Node1_temp.uvproj)
   - [`Node2_Fuel.uvproj`](../DashCore_Firmware/NODE2/Node2_Fuel.uvproj)
   - [`Node3_Dashboard.uvproj`](../DashCore_Firmware/NODE3/Node3_Dashboard.uvproj)
2. Select the LPC2129 production target and verify the 12 MHz oscillator configuration. Rebuild each project and enable HEX output if needed.
3. Program each corresponding board using Flash Magic or the supported ISP interface. Select the actual serial port and LPC2129 device, and follow the board's ISP/reset procedure.
4. With power removed, connect the sensors, GLCD, LED bank and correctly terminated CAN network. Verify supply voltages and pin mapping before powering up.
5. Start all three nodes. After fresh valid frames arrive, the dashboard should show live readings, CAN OK and both node statuses OK. Under normal conditions only the alive LED blinks.

Use the vendor device header for production builds. `tests/LPC21xx.h` is a mock header and must never replace the production header. Standalone diagnostic experiments are archived separately and may require missing GLCD dependencies.

## Verification and validation

The project was developed through individual node simulation, CAN frame inspection, integrated dashboard tests and physical three-board operation. Final firmware builds and expected hardware results are reported successful by the project developer. Detailed measured accuracy, electrical traces and endurance logs are not included here; no numerical performance claim is inferred from that confirmation.

### Automated software verification

The final repository was independently rechecked using Clang targeting ARM7TDMI and GCC host test harnesses. All 28 production C translation units compiled with warnings treated as errors. The following software checks passed:

| Test group | Result |
|---|---|
| Temperature and fuel conversion, faults, hysteresis, encoding | PASS |
| All 16 basic cross-node warning combinations | PASS |
| Startup, offline recovery, stale measurement and stuck counter | PASS |
| Heartbeat encoding and startup frame ordering | PASS |
| Warning timeout boundaries, independence and recovery | PASS |
| Both warning streams missing and sensor fault recovery | PASS |
| CAN diagnostics, holdoff, synchronization, TX timeout and repeated bus-off (three drivers) | PASS — separate register-mock runs |

Run the included regression suite on Linux with Clang and GCC:

```bash
bash tests/run_tests.sh firmware
```

Run the recovery harness separately for all three drivers:

```bash
for node in NODE1 NODE2 NODE3; do
  gcc -I"DashCore_Firmware/$node" -Itests tests/test_recovery.c \
    "DashCore_Firmware/$node/can.c" -o "/tmp/dashcore-recovery-$node"
  "/tmp/dashcore-recovery-$node"
done
```

The included GitHub Actions workflow runs the main regression script on pushes and pull requests. The workflow also invokes the recovery harness for each node. Mock-register tests do not establish electrical CAN behaviour, actual timing or hardware qualification.

### Hardware acceptance

| Area | Acceptance behaviour |
|---|---|
| Normal operation | Live temperature and fuel, healthy node status |
| Sensor validation | Calibrated sender sweep, plausible temperature, invalid-data handling |
| Warning logic | Hysteresis, simultaneous warnings, dependent fault suppression |
| Communication loss | Affected node offline or stale; unaffected node remains usable |
| Recovery | Fresh readings and warnings restored after reconnection |
| CAN reliability | Controlled recovery after a genuine bus-off fault is removed |
| Stability | Correct GLCD and LED behaviour, no unexplained resets during endurance testing |

Overall hardware acceptance is developer-reported. Individual final measurements, bus-off traces and timed endurance records should be retained with the project if available. Earlier prototype photographs demonstrate normal operation and offline indication, not every final acceptance case.

## Engineering challenges and solutions

| Challenge | Engineering response |
|---|---|
| Noisy sender readings | Averaging and fixed-point low-pass filtering |
| Warning chatter | Separate activation and clearance thresholds |
| Misleading stale values | Independent freshness tracking and unavailable placeholders |
| Contradictory warnings | Per-node dependency logic with independent cross-node outputs |
| GLCD pin and controller constraints | Non-contiguous GPIO packing, configurable chip select polarity, explicit controller boundary handling |
| Excessive display writes | Framebuffer, dirty column ranges and cached dashboard regions |
| Communication failures | Bounded TX waits, diagnostics and non-blocking recovery service |
| Regression risk | Repeatable host tests and ARM-target compilation checks |

## Design boundaries and future work

DashCore is an educational prototype. It does not implement automotive functional-safety qualification, EMC qualification, authenticated messaging, production diagnostics or vehicle-grade power protection. Warning and measurement frames do not share a sample sequence number, so exact cross-frame atomicity is not guaranteed. Sensor calibration depends on the actual hardware. Future extensions include speed/RPM nodes, nonlinear fuel-volume calibration, diagnostic event logging, configurable thresholds in nonvolatile memory, stronger message consistency and automotive-grade interfaces.

## Supporting documentation

- [CAN protocol](can_protocol.md)
- [Hardware configuration](hardware.md)
- [Fault management](fault_management.md)
- [Validation checklist](validation.md) — original acceptance procedure; historical pending entries are not final results.
- [Diagnostic experiments](../diagnostics/README.md)
- [Change history](../CHANGELOG.md)

## Acknowledgments and licensing

Developed as a practical embedded systems engineering project using LPC2129 development boards, Keil tools and laboratory resources. Consult the NXP LPC21xx user manual, LM35 datasheet and the actual GLCD module datasheet for electrical and register-level requirements.

No open-source license has been selected. Vendor startup code and institution-provided material may carry separate rights. Verify redistribution permission before making the repository public; do not assume that a project-level license overrides third-party terms.

---

<div align="center">

**DashCore — From sensor acquisition to fault-aware distributed instrumentation.**

</div>
