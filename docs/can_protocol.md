# CAN communication protocol

[Return to project](../README.md)

DashCore uses Classical CAN standard data frames, not CAN FD or a standardized automotive diagnostic protocol. The application defines its own identifiers and payloads.

### Bit timing

![CAN bit timing](../assets/diagrams/can-bit-timing.svg)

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

## Receiver validation and supervision

Reject unexpected DLCs, unsupported identifiers, reserved flag bits and out-of-range valid measurements. Track heartbeat, counter progress, measurement and warning ages independently. A timeout occurs when age exceeds 3000 ms. A valid zero fuel reading is distinct from invalid data.

## Debugging

Inspect CAN ID, DLC and payload in Keil before checking the physical bus. Confirm common ground, transceiver connections and termination. Arbitration priority does not guarantee a fixed delivery latency. See [fault management](fault_management.md).
