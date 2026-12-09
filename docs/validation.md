# Verification and validation

[Return to project](../README.md)

The project was developed through individual node simulation, CAN frame inspection, integrated dashboard tests and physical three-board operation. Final firmware builds and expected hardware results are reported successful by the project developer. Detailed measured accuracy, electrical traces and endurance logs are not included here; no numerical performance claim is inferred from that confirmation.

### Automated software verification

The archived release candidate was previously checked using Clang targeting ARM7TDMI and GCC host test harnesses. All 28 production C translation units compiled with warnings treated as errors. The following software checks passed:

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

The included GitHub Actions workflow runs the main regression script on pushes and pull requests. The separate recovery harness is not currently invoked by that workflow. Mock-register tests do not establish electrical CAN behaviour, actual timing or hardware qualification.

### Hardware acceptance — 9 December 2026

The developer confirms completion of the previously requested hardware acceptance checks, including final calibration, warning LEDs, hysteresis and recovery. The photographs establish selected displayed states; raw timing, electrical measurements, CAN traces and endurance duration were not supplied. The archived firmware is the prior release candidate, not a byte-for-byte copy of the final flashed builds.

| Test | Result / evidence |
|---|---|
| Three-node operation | Pass — developer confirmation and prototype photo |
| Live temperature and fuel | Pass — actual GLCD photos |
| Sensor fault and restoration | Pass — actual GLCD photos and developer confirmation |
| Fuel sweep and calibration | Pass — developer confirmation; exact endpoints not recorded here |
| Eight LEDs, warning dependencies and hysteresis | Pass — developer confirmation; no dedicated final trace |
| Node timeout and recovery | Pass — developer confirmation; earlier offline photo |
| CAN bus-off recovery | Pass — developer confirmation; no electrical trace supplied |
| Endurance | Developer confirms completion; duration not recorded |

## Actual hardware results gallery

All photographs in this section are supplied by the project developer. Images are rotated and resized for readability, not regenerated. Values are displayed readings, not independently calibrated reference measurements.

<table><tr><td width="50%"><img src="../assets/evidence/dashboard-normal.jpg" width="100%" alt="Normal dashboard"></td><td width="50%"><img src="../assets/evidence/dashboard-23.jpg" width="100%" alt="Normal dashboard with changed fuel"></td></tr><tr><td>29.9 °C / 25% — NORMAL</td><td>29.7 °C / 23% — NORMAL</td></tr><tr><td><img src="../assets/evidence/sensor-fault.jpg" width="100%" alt="Temperature sensor fault"></td><td><img src="../assets/evidence/warm-sensor.jpg" width="100%" alt="Valid temperature restored"></td></tr><tr><td>Temperature unavailable / fuel 33% — SENSOR FAULT</td><td>34.2 °C / 33% — NORMAL</td></tr><tr><td><img src="../assets/evidence/recovery-normal.jpg" width="100%" alt="Normal operation"></td><td><img src="../assets/evidence/earlier-offline.jpg" width="100%" alt="Earlier offline test"></td></tr><tr><td>30.4 °C / 33% — NORMAL</td><td>Earlier development test — Node 2 offline</td></tr></table>

### Physical ECU boards

<table><tr><td width="33%"><img src="../assets/evidence/node1.jpg" width="100%" alt="Temperature ECU"></td><td width="33%"><img src="../assets/evidence/node2.jpg" width="100%" alt="Fuel ECU"></td><td width="33%"><img src="../assets/evidence/node3.jpg" width="100%" alt="Dashboard ECU"></td></tr><tr><td>Node 1 — temperature</td><td>Node 2 — fuel</td><td>Node 3 — dashboard</td></tr></table>

[Photo provenance and evidence notes](../assets/evidence/README.md) · [Validation record](validation.md)

## Repeatable acceptance procedure

| Test | Expected outcome |
|---|---|
| Normal operation | Both nodes online, live values, alive LED blinking |
| Heat above 80 °C then below 78 °C | High temperature warning activates then clears |
| Fuel below 15% then above 18% | Low fuel warning activates then clears |
| Concurrent physical warnings | Both LEDs active; warning text alternates |
| Invalid sensor input | Associated sensor fault; no misleading physical warning |
| Stop each sensor node for over 3 s | Affected reading unavailable; other node remains usable |
| Restore communication | Fresh valid measurement and warning restore appropriate indications |
| Bus-off recovery | Controller recovery without full MCU reset when bus conditions permit |

Record actual ADC endpoints, firmware revision, CAN traces, timing and endurance duration for reproducibility. These procedures are expected outcomes, not new measured results.
