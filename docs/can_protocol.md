# CAN protocol

Standard 11-bit data frames, CAN1 at 125 kbps, PCLK 15 MHz, BTR 0x00270009.

| ID | Sender | DLC | Payload | Period |
|---|---|---:|---|---|
| 0x100 | N1 | 1 | Overheat 0/1 | 1000 ms |
| 0x110 | N2 | 1 | Low fuel 0/1 | On change and 1000 ms |
| 0x200 | N1 | 3 | Signed temperature ×10 little endian; validity | 1000 ms |
| 0x210 | N2 | 2 | Fuel percent; validity | 500 ms |
| 0x700 | N1 | 2 | Status; rolling counter | 1000 ms |
| 0x701 | N2 | 2 | Status; rolling counter | 1000 ms |
| 0x702 | N3 | 2 | Status; rolling counter | 1000 ms |

Validity: 0x01 valid, 0x02 sensor fault. Heartbeat status bit 0 operational, bit 1 sensor fault, bit 2 CAN error. Counter wraps modulo 256. Temperature 85.5 °C encodes `57 03 01`; fuel 12% encodes `0C 01`. Lower CAN identifier wins arbitration. Dashboard refresh 200 ms; supervision timeout >3000 ms; startup grace 3000 ms.
