# Hardware configuration (source-derived; verify physical wiring)

Three LPC2129 boards, 12 MHz crystal, CCLK 60 MHz, PCLK 15 MHz. Common ground and CANH/CANL; two 120 Ω end terminations (approximately 60 Ω across an unpowered correctly terminated bus). Verify onboard transceivers and termination jumpers.

Node 1 and Node 2: ADC CH1 P0.28, CAN1 RD1 P0.25, dedicated TD1. Standard LM35 requires suitable supply per variant; ADC input must remain within its permitted voltage range. Use a current-limited divider for the dry fuel sender; never connect an unverified sender directly across a supply. Calibration ADC 100 empty, 900 full, accepted 80–920 is provisional.

Node 3 GLCD: D0–D7 = P0.0,1,2,8,4,5,6,7 respectively. RS P0.11, EN P0.15, RW P1.21, CS1 P1.16, CS2 P1.17, active-high chip selects. Verify actual module reset, contrast, supply and logic thresholds; avoid 5 V readback to MCU. P0.3 unused. Verify UART connections do not contend with GLCD pins.

LEDs active LOW, P0.16–23 respectively: high temperature, low fuel, N1 offline, N2 offline, LM35 fault, fuel sensor fault, communication fault, alive. Use appropriate current-limiting resistors and verify GPIO loading. Alive toggles every 500 ms.
