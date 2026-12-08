#include "dashboard.h"
#include "dashboard_defines.h"
#include "glcd_graphics.h"
#include "glcd_icons.h"
#include "node3.h"

/* Temperature Display Cache */

static s16 prevTemperature;

static u8 prevTempAvailable;
static u8 prevTempBar;

/* Fuel Display Cache */

static u8 prevFuel;
static u8 prevFuelAvailable;
static u8 prevFuelBar;

/* Communication Status Cache */

static u8 prevCANStatus;

static u8 prevNode1Status;
static u8 prevNode2Status;

/* Warning Display Cache */

static u8 prevWarning;

void Dashboard_Invalidate(void)
{
    prevTemperature = TEMP_ERROR;

    prevTempAvailable = CACHE_INVALID;
    prevTempBar = CACHE_INVALID;

    prevFuel = FUEL_ERROR;

    prevFuelAvailable = CACHE_INVALID;
    prevFuelBar = CACHE_INVALID;

    prevCANStatus = CACHE_INVALID;

    prevNode1Status = CACHE_INVALID;
    prevNode2Status = CACHE_INVALID;

    prevWarning = CACHE_INVALID;
}

void Dashboard_BarGraph(u8 y,
                        u8 filledColumns,
                        u8 markerX,
                        u8 available)
{
    if(filledColumns > BAR_INNER_WIDTH)
        filledColumns = BAR_INNER_WIDTH;

    /* Clear Previous Bar */

    GLCD_ClearRegion(BAR_X, y,
                     BAR_WIDTH,
                     BAR_HEIGHT);

    /* Draw Outer Border */

    GLCD_DrawRect(BAR_X, y,
                  BAR_WIDTH,
                  BAR_HEIGHT);

    /* Draw Measurement Level */

    if(available && filledColumns)
    {
        GLCD_FillRect(BAR_X + 1,
                      y + 1,
                      filledColumns,
                      BAR_INNER_HEIGHT);
    }

    /* Draw Threshold Marker */

    if(markerX > BAR_X &&
       markerX < (BAR_X + BAR_WIDTH - 1))
    {
        GLCD_InvertRegion(markerX,
                          y + 1,
                          1,
                          BAR_INNER_HEIGHT);
    }
}

void Dashboard_Temperature(s16 temp,
                           u8 available)
{
    u16 integerPart;

    u8 decimalPart;
    u8 filledColumns = 0;

    char str[] = "TEMP:    .  C";

    str[11] = DEGREE_SYMBOL;

    /* Validate Measurement */

    if(!available ||
       temp < TEMP_DISPLAY_MIN ||
       temp > TEMP_DISPLAY_MAX)
    {
        available = 0;
        temp = TEMP_ERROR;
    }
    else
    {
        available = 1;
    }

    /* Update Numerical Reading */

    if(temp != prevTemperature ||
       available != prevTempAvailable)
    {
        if(!available)
        {
            str[7] = '-';
            str[8] = '-';
            str[10] = '-';
        }
        else
        {
            integerPart =
                temp / TEMP_DECIMAL_SCALE;

            decimalPart =
                temp % TEMP_DECIMAL_SCALE;

            if(integerPart >= 100)
            {
                str[6] =
                    (integerPart / 100)
                    + ASCII_ZERO;
            }

            if(integerPart >= 10)
            {
                str[7] =
                    ((integerPart / DECIMAL_BASE)
                    % DECIMAL_BASE)
                    + ASCII_ZERO;
            }

            str[8] =
                (integerPart % DECIMAL_BASE)
                + ASCII_ZERO;

            str[10] =
                decimalPart + ASCII_ZERO;
        }

        GLCD_BufferString(TEMP_TEXT_X,
                          TEMP_TEXT_Y,
                          str);
    }

    /* Calculate Bar Width */

    if(available)
    {
        filledColumns =
            (u8)(((u32)temp *
                  BAR_INNER_WIDTH) /
                  TEMP_BAR_MAX);
    }

    /* Update Bar Only When Required */

    if(filledColumns != prevTempBar ||
       available != prevTempAvailable)
    {
        Dashboard_BarGraph(TEMP_BAR_Y,
                           filledColumns,
                           TEMP_MARKER_X,
                           available);

        prevTempBar = filledColumns;
    }

    /* Update Cache */

    prevTemperature = temp;
    prevTempAvailable = available;
}

void Dashboard_Fuel(u8 fuel,
                    u8 available)
{
    u8 filledColumns = 0;

    char str[] = "FUEL:    %";

    /* Validate Measurement */

    if(!available || fuel > FUEL_BAR_MAX)
    {
        available = 0;
        fuel = FUEL_ERROR;
    }
    else
    {
        available = 1;
    }

    /* Update Numerical Reading */

    if(fuel != prevFuel ||
       available != prevFuelAvailable)
    {
        if(!available)
        {
            str[7] = '-';
            str[8] = '-';
            str[9] = ' ';
        }
        else
        {
            if(fuel >= 100)
            {
                str[6] =
                    (fuel / 100)
                    + ASCII_ZERO;
            }

            if(fuel >= 10)
            {
                str[7] =
                    ((fuel / DECIMAL_BASE)
                    % DECIMAL_BASE)
                    + ASCII_ZERO;
            }

            str[8] =
                (fuel % DECIMAL_BASE)
                + ASCII_ZERO;
        }

        GLCD_BufferString(FUEL_TEXT_X,
                          FUEL_TEXT_Y,
                          str);
    }

    /* Calculate Bar Width */

    if(available)
    {
        filledColumns =
            (u8)(((u32)fuel *
                  BAR_INNER_WIDTH) /
                  FUEL_BAR_MAX);
    }

    /* Update Bar Only When Required */

    if(filledColumns != prevFuelBar ||
       available != prevFuelAvailable)
    {
        Dashboard_BarGraph(FUEL_BAR_Y,
                           filledColumns,
                           FUEL_MARKER_X,
                           available);

        prevFuelBar = filledColumns;
    }

    /* Update Cache */

    prevFuel = fuel;
    prevFuelAvailable = available;
}

void Dashboard_CANStatus(u8 commFault)
{
    u8 canStatus;
    u8 n1Status;
    u8 n2Status;

    /* CAN Communication Status */

    if(commFault)
        canStatus = DASH_CAN_FAULT;

    else if(startupGrace &&
            (!node1HeartbeatReceived ||
             !node2HeartbeatReceived))
        canStatus = DASH_CAN_WAIT;

    else
        canStatus = DASH_CAN_OK;

    /* Node 1 Status */

    if(node1Offline)
        n1Status = NODE_OFFLINE;

    else if(!node1HeartbeatReceived)
        n1Status = NODE_WAIT;

    else if(node1CounterStuck ||
            !(node1Status & APP_OPERATIONAL) ||
            (node1Status & STATUS_CAN_ERROR))
        n1Status = NODE_FAULT;

    else
        n1Status = NODE_ONLINE;

    /* Node 2 Status */

    if(node2Offline)
        n2Status = NODE_OFFLINE;

    else if(!node2HeartbeatReceived)
        n2Status = NODE_WAIT;

    else if(node2CounterStuck ||
            !(node2Status & APP_OPERATIONAL) ||
            (node2Status & STATUS_CAN_ERROR))
        n2Status = NODE_FAULT;

    else
        n2Status = NODE_ONLINE;

    /* Update CAN Status */

    if(canStatus != prevCANStatus)
    {
        if(canStatus == DASH_CAN_FAULT)
            GLCD_BufferString(0,
                              CAN_STATUS_Y,
                              "CAN:FAIL");

        else if(canStatus == DASH_CAN_WAIT)
            GLCD_BufferString(0,
                              CAN_STATUS_Y,
                              "CAN:WAIT");

        else
            GLCD_BufferString(0,
                              CAN_STATUS_Y,
                              "CAN:OK  ");

        prevCANStatus = canStatus;
    }

    /* Update Node 1 Status */

    if(n1Status != prevNode1Status)
    {
        if(n1Status == NODE_ONLINE)
            GLCD_BufferString(54,
                              CAN_STATUS_Y,
                              "N1:OK");

        else if(n1Status == NODE_FAULT)
            GLCD_BufferString(54,
                              CAN_STATUS_Y,
                              "N1:ER");

        else
            GLCD_BufferString(54,
                              CAN_STATUS_Y,
                              "N1:--");

        prevNode1Status = n1Status;
    }

    /* Update Node 2 Status */

    if(n2Status != prevNode2Status)
    {
        if(n2Status == NODE_ONLINE)
            GLCD_BufferString(90,
                              CAN_STATUS_Y,
                              "N2:OK");

        else if(n2Status == NODE_FAULT)
            GLCD_BufferString(90,
                              CAN_STATUS_Y,
                              "N2:ER");

        else
            GLCD_BufferString(90,
                              CAN_STATUS_Y,
                              "N2:--");

        prevNode2Status = n2Status;
    }
}

void Dashboard_Warning(u8 commFault,
                       u8 overheatWarning,
                       u8 lowFuelWarning,
                       u32 currentTime)
{
    u8 warning;
    u8 x;
    u8 length = 0;

    const char *str;
    const char *ptr;

    /* Select one message for the limited GLCD warning region.
       The LED driver independently displays all qualified warnings. */

    if(commFault)
    {
        if(node1Offline || node2Offline)
            warning = DASH_WARN_OFFLINE;
        else
            warning = DASH_WARN_COMM;
    }

    else if(tempSensorFault || fuelSensorFault)
    {
        warning = DASH_WARN_SENSOR;
    }

    else if(overheatWarning && lowFuelWarning)
    {
        if((currentTime /
            WARNING_ALT_PERIOD) % 2 == 0)
        {
            warning = DASH_WARN_HIGH_TEMP;
        }
        else
        {
            warning = DASH_WARN_LOW_FUEL;
        }
    }

    else if(overheatWarning)
    {
        warning = DASH_WARN_HIGH_TEMP;
    }

    else if(lowFuelWarning)
    {
        warning = DASH_WARN_LOW_FUEL;
    }

    else if(startupGrace &&
            (!tempAvailable || !fuelAvailable ||
             !overheatWarningReady || !lowFuelWarningReady))
    {
        warning = DASH_WARN_STARTUP;
    }

    else
    {
        warning = DASH_WARN_NORMAL;
    }

    /* Skip Unchanged Warning */

    if(warning == prevWarning)
        return;

    /* Select Warning Text */

    if(warning == DASH_WARN_OFFLINE)
        str = "NODE OFFLINE";

    else if(warning == DASH_WARN_COMM)
        str = "COMM FAULT";

    else if(warning == DASH_WARN_SENSOR)
        str = "SENSOR FAULT";

    else if(warning == DASH_WARN_HIGH_TEMP)
        str = "HIGH TEMP";

    else if(warning == DASH_WARN_LOW_FUEL)
        str = "LOW FUEL";

    else if(warning == DASH_WARN_STARTUP)
        str = "INITIALIZING";

    else
        str = "NORMAL";

    /* Calculate Text Length */

    ptr = str;

    while(*ptr != '\0')
    {
        length++;
        ptr++;
    }

    /* Calculate Center Position */

    x = (DASHBOARD_WIDTH -
         (length * DASHBOARD_CHAR_WIDTH)) / 2;

    /* Clear Previous Warning */

    GLCD_ClearRegion(WARNING_X,
                     WARNING_Y,
                     DASHBOARD_WIDTH,
                     WARNING_HEIGHT);

    /* Display New Warning */

    GLCD_BufferString(x, WARNING_Y, str);

    /* Invert Active Warning */

    if(warning != DASH_WARN_NORMAL &&
       warning != DASH_WARN_STARTUP)
    {
        GLCD_InvertRegion(WARNING_X,
                          WARNING_Y,
                          DASHBOARD_WIDTH,
                          WARNING_HEIGHT);
    }

    /* Update Cache */

    prevWarning = warning;
}

void Init_Dashboard(void)
{
    /* Initialize Framebuffer */

    GLCD_BufferClear();

    GLCD_Invalidate();

    Dashboard_Invalidate();

    /* Static Dashboard Title */

    GLCD_BufferString(TITLE_X,
                      TITLE_Y,
                      "DASHCORE");

    /* Thermometer Icon */

    GLCD_DrawBitmap(TEMP_ICON_X,
                    TEMP_ICON_Y,
                    ICON_WIDTH,
                    ICON_HEIGHT,
                    Temp_Icon);

    /* Fuel Pump Icon */

    GLCD_DrawBitmap(FUEL_ICON_X,
                    FUEL_ICON_Y,
                    ICON_WIDTH,
                    ICON_HEIGHT,
                    Fuel_Icon);

    /* Initial Measurement Display */

    Dashboard_Temperature(TEMP_ERROR, 0);

    Dashboard_Fuel(FUEL_ERROR, 0);

    /* Initial Communication Display */

    GLCD_BufferString(CAN_STATUS_X,
                      CAN_STATUS_Y,
                      "CAN:WAIT N1:-- N2:--");

    /* Initial Warning Display */

    GLCD_BufferString(28,
                      WARNING_Y,
                      "INITIALIZING");

    /* Transfer Initial Framebuffer */

    GLCD_Update();
}

void Dashboard_Update(u32 currentTime)
{
    /* Update Temperature Region */

    Dashboard_Temperature(temperature,
                          tempAvailable);

    /* Update Fuel Region */

    Dashboard_Fuel(fuelPercentage,
                   fuelAvailable);

    /* Update Communication Region */

    Dashboard_CANStatus(commFault);

    /* Use the same supervised warning flags as the LED driver. */

    Dashboard_Warning(commFault,
                      overheatWarning,
                      lowFuelWarning,
                      currentTime);

    /* Transfer Modified Regions */

    GLCD_Update();
}
