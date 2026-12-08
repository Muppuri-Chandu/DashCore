# Final hardware validation — pending

Record date, firmware revision, measured values, result and evidence for each case. Do not mark pass without observing the result.

| Test | Expected | Result |
|---|---|---|
| All three Keil rebuilds | Zero errors/warnings | Pending |
| Normal operation | Live readings, alive LED only | Pending |
| Fuel sweep 0/25/50/75/100% | Stable calibrated readings | Pending |
| LM35 reference comparison | Record error against thermometer | Pending |
| High temp and low fuel | Both LEDs active; GLCD alternates | Pending |
| Hysteresis boundaries | Correct retention and clearance | Pending |
| Each sensor fault | Own fault LED; own physical warning off | Pending |
| Each node power-off >3 s | Own offline and comm LEDs; other node independent | Pending |
| Reconnection | Fresh readings and warnings restore | Pending |
| Missing warning frames | Comm LED; stale warning suppressed | Pending |
| Stuck heartbeat counter | Comm fault, affected reading unavailable | Pending |
| Genuine bus-off using supported test equipment | Recovery without MCU reset after fault removal | Pending |
| Persistent bus fault | Application remains responsive | Pending |
| CAN arbitration trace | Lower ID wins simultaneous arbitration | Pending |
| Different power-up orders | Startup grace and recovery | Pending |
| 60-minute endurance | No unexplained resets or stale display | Pending |

Do not short CAN lines to power or ground. Power off before rewiring. Missing ACK alone may not produce bus-off. Use safe controlled ADC inputs for warning tests. Preserve actual logs and photographs.
