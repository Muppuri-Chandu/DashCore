# Diagnostic experiments

[Return to project](../README.md)

The archived `main1.c` programs isolate subsystems during development. They are not production entry points.

| Experiment | Source | Purpose |
|---|---|---|
| Temperature | [NODE1/main1.c](NODE1/main1.c) | Inspect ADC conversion and temperature display |
| Fuel | [NODE2/main1.c](NODE2/main1.c) | Inspect sender ADC and fuel mapping |
| Dashboard | [NODE3/main1.c](NODE3/main1.c) | Exercise synthetic display states |

## Running experiments

Create a separate Keil test target; exclude production main.c when using a diagnostic main1.c. Node 1 and Node 2 archived experiments lack original GLCD dependencies and do not cover every ADC fault. Node 3 synthetic tests may require adapting readiness flags. Do not flash these as production firmware.

## Debug sequence

1. Verify ADC using a known safe input and inspect raw code.
2. Inspect conversion, validity and hysteresis before enabling CAN.
3. Verify standard frame IDs, DLC and byte order against the [message dictionary](../docs/can_protocol.md).
4. Exercise normal, warning, invalid and offline dashboard states.
5. Inspect CAN status, error counters and recovery transitions.

## Automated regression

From repository root on Linux with GCC and Clang, run `bash tests/run_tests.sh DashCore_Firmware`. The [validation record](../docs/validation.md) describes the separate recovery harness and evidence limitations. Mock tests are not physical CAN measurements.
