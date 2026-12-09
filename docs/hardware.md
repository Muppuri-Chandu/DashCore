# Hardware configuration

[Return to project](../README.md)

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

### Circuit block diagram

![Functional circuit block diagram](../assets/diagrams/circuit-block.svg)

The diagram shows logical interfaces and supply domains. It does not establish exact divider resistance, regulator part numbers or electrical measurements.

### Clock configuration

![Clock configuration](../assets/diagrams/clock-configuration.svg)

All three archived startup files set PLLCFG to `0x24`, MAMCR to `2`, MAMTIM to `4`; VPBDIV setup is disabled and the reset divide-by-four setting is used. The PLL internal oscillator frequency is `2 × P × CCLK = 240 MHz`. Timer0 uses a prescaler of 14999 for a nominal millisecond tick.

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

![CAN wiring](../assets/diagrams/can-wiring.svg)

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

### Complete pin allocation

| Node | Pin | Function | Direction | Connection / notes |
|---|---|---|---|---|
| N1 | P0.28 | ADC CH1 | Analog in | LM35 output |
| N2 | P0.28 | ADC CH1 | Analog in | Sender divider output |
| All | P0.25 | RD1 | In | CAN transceiver RX |
| All | Dedicated TD1 | CAN TX | Out | CAN transceiver TX input |
| N3 | P0.0 | GLCD D0 | Out | Data bit 0 |
| N3 | P0.1 | GLCD D1 | Out | Data bit 1 |
| N3 | P0.2 | GLCD D2 | Out | Data bit 2 |
| N3 | P0.8 | GLCD D3 | Out | Data bit 3 |
| N3 | P0.4 | GLCD D4 | Out | Data bit 4 |
| N3 | P0.5 | GLCD D5 | Out | Data bit 5 |
| N3 | P0.6 | GLCD D6 | Out | Data bit 6 |
| N3 | P0.7 | GLCD D7 | Out | Data bit 7 |
| N3 | P0.11 | RS | Out | Command/data select |
| N3 | P0.15 | EN | Out | Enable pulse |
| N3 | P1.21 | RW | Out | Write-only operation |
| N3 | P1.16 | CS1 | Out | Active high, archived mapping |
| N3 | P1.17 | CS2 | Out | Active high, archived mapping |
| N3 | P0.16 | LED 1 | Out | High temperature, active low |
| N3 | P0.17 | LED 2 | Out | Low fuel, active low |
| N3 | P0.18 | LED 3 | Out | N1 offline, active low |
| N3 | P0.19 | LED 4 | Out | N2 offline, active low |
| N3 | P0.20 | LED 5 | Out | LM35 fault, active low |
| N3 | P0.21 | LED 6 | Out | Fuel fault, active low |
| N3 | P0.22 | LED 7 | Out | Communication fault, active low |
| N3 | P0.23 | LED 8 | Out | Alive, active low |

![GPIO header reference](../assets/diagrams/gpio-reference.svg)

## Sensor calibration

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

The first valid sample initializes the filter; invalid input resets filter initialization. The archived source defaults are empty = 100, full = 900 and valid ADC range = 80–920. A hardware calibration screenshot showed full = 500 during tuning; the final flashed endpoint values were not supplied numerically. The developer confirms successful final calibration. The archive is deliberately not changed to guessed constants. These are firmware calibration constants, not universal sender characteristics. Recalibrate for a different divider or sender. The linear mapping estimates float position; actual tank volume may require a nonlinear calibration curve.

## Bring-up

Verify power and ground first, then ADC inputs, static GLCD output, LED polarity and CAN communication. Check the final flashed source against the archived pin mapping before rewiring. Exact final fuel endpoints and divider resistance are not recorded.
