# Fault management

Per node, offline suppresses sensor and measurement warnings. Sensor fault suppresses the associated physical warning. A valid fresh measurement and warning frame are required for a physical warning. Other node warnings remain independent. Missing warning stream with a usable measurement after startup grace sets communication fault without hiding the numerical reading. GLCD prioritizes communication/offline, sensor faults, then physical warnings (alternates high/low when both active). LEDs show independent supervised states.

Overheat activates >80 °C, clears <78 °C; low fuel activates <15%, clears >18%. Warning frames expire after 3000 ms. Cached warnings are discarded when source faults are observed. A fresh warning may be needed after recovery; CAN frames do not contain a common sample sequence number, so atomic cross-frame consistency is not guaranteed.

CAN recovery: normal → 100 ms holdoff → release reset → hardware synchronization → normal. TX wait 20 ms per wait with fallback polling bound. Recovery counters measure observed controller transitions, not proof of successful delivery. Persistent bus faults can prevent synchronization indefinitely.
