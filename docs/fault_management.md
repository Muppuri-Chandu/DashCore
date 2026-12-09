# Fault management and recovery

[Return to project](../README.md)

### Independent LED panel

![LED mapping](../assets/diagrams/alert-panel.svg)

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

<img src="../assets/evidence/earlier-offline.jpg" width="480" alt="Physical dashboard showing Node 2 offline and unavailable fuel reading">

*Offline indication captured during prototype development; this photograph predates the final reliability update.*

## CAN diagnostics and automatic recovery

![Recovery state diagram](../assets/diagrams/recovery.svg)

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

## Thresholds

| Warning | Activate | Clear | Between thresholds |
|---|---|---|---|
| Overheat | > 80.0 °C | < 78.0 °C | Retain previous state |
| Low fuel | < 15% | > 18% | Retain previous state |

Hysteresis prevents repeated toggling near thresholds. The dashboard independently suppresses warnings when their source data becomes unavailable.
