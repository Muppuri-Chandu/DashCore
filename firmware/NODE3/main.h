#ifndef MAIN_H
#define MAIN_H

#include "types.h"

#include "can.h"
#include "can_defines.h"

#include "timer.h"

#include "node3.h"
#include "node3_defines.h"

#include "glcd.h"

#include "dashboard.h"
#include "dashboard_defines.h"

#include "alert.h"
#include "alert_defines.h"

#include "glcd_graphics.h"
#include "glcd_icons.h"

#define CAN_RX_BATCH_LIMIT 8U

/* Application Function Prototypes */

void Init_System(void);

void Process_CAN(void);

void Process_Supervision(void);

void Process_Heartbeat(void);

void Update_Dashboard(void);

#endif
