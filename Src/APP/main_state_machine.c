/**
 * @file    main_state_machine.c
 * @brief   Implementation of the Main State Machine (Scheduler).
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#include "main_state_machine.h"
#include "../LIB/PLATFORM_CONFIG.h" /* F_CPU before util/delay.h */
#include <util/delay.h>

#include "../MCAL/DIO/DIO_Interface.h"
#include "../MCAL/EXTI/EXTI_Interface.h"
#include "../HAL/LED/LED_Interface.h"
#include "../HAL/LCD/LCD_Interface.h"
#include "../HAL/KEYPAD/KeyPad_Interface.h"
#include "../HAL/BUTTON/Button_Interface.h"

#include "spot_tracker.h"
#include "gate_controller.h"
#include "admin_ui.h"

/* ---- Pin assignments, straight from the Readme's Hardware Pin
   Assignment table. Centralized here (the top of the one file that
   ties the whole system together) rather than scattered, so anyone
   re-checking the wiring only has to look in one place. ---- */
#define LED_GREEN_GROUP   DIO_GroupA
#define LED_GREEN_PIN     DIO_Pin0
#define LED_RED_GROUP     DIO_GroupA
#define LED_RED_PIN       DIO_Pin1
/** Both status LEDs assumed wired MCU-pin -> resistor -> LED -> GND
 *  ("source": pin HIGH = LED on). If your board is wired the
 *  opposite way (LED to VCC, MCU pin sinks current), this is the
 *  ONE line to flip to LED_SINK_CONNECTION - the LED driver already
 *  supports both, see HAL/LED/LED_Program.c. */
#define LED_CONNECTION    LED_SourceConnection

/** PD6 - per the Readme, this is a plain push button, NOT wired to
 *  a hardware interrupt pin (ATmega32's INT2 is on PB2, not PD6), so
 *  it's polled here rather than handled via EXTI/ISR like Entry/Exit. */
#define ADMIN_BTN_GROUP       DIO_GroupD
#define ADMIN_BTN_PIN         DIO_Pin6
#define ADMIN_BTN_CONNECTION  Button_InternalPullUp

typedef enum
{
    SM_STATE_NORMAL,
    SM_STATE_GATE_OPERATION,
    SM_STATE_LOT_FULL,
    SM_STATE_ADMIN
} SystemState_t;

typedef enum
{
    SM_OP_ENTRY,
    SM_OP_EXIT
} SM_PendingOperation_t;

static SystemState_t CurrentState;
static SM_PendingOperation_t PendingOperation;

/**
 * Set by the EXTI0/EXTI1 ISRs, consumed by MainSM_RunStep(). Kept as
 * the ONLY thing the ISRs do - all the real work (LCD writes, servo
 * motion, multi-second delays) happens later in the main loop, never
 * inside interrupt context, per standard embedded practice (an ISR
 * should be as short as possible).
 *
 * @note    Thread-safety: these are single uint8_t variables on an
 *          8-bit AVR, so a plain read or a plain write of one is a
 *          single atomic instruction - no risk of the main loop
 *          seeing a half-written value, so no cli()/sei() guard is
 *          needed around the simple checks/clears below. This would
 *          NOT be true for anything wider (e.g. a uint16_t counter)
 *          shared between an ISR and the main loop.
 */
static volatile uint8_t EntryEventFlag = 0;
static volatile uint8_t ExitEventFlag = 0;

/** Remembers what's currently on the LCD so UpdateStatusIndicators()
 *  only rewrites it when something actually changed - avoids
 *  needless flicker/rewrite work every single loop iteration.
 *  0xFF is not a valid "available spots" count (capped at 99) or a
 *  valid 0/1 IsFull flag, so it safely forces the very first draw. */
static uint8_t LastDisplayedAvailable = 0xFFU;
static uint8_t LastDisplayedWasFull = 0xFFU;

static void EXTI0_EntryCallback(void)
{
    EntryEventFlag = 1;
}

static void EXTI1_ExitCallback(void)
{
    ExitEventFlag = 1;
}

/**
 * @brief   Refreshes the two status LEDs and, only if the displayed
 *          value actually changed, the LCD's top line.
 */
static void UpdateStatusIndicators(void)
{
    uint8_t Available = SpotTracker_GetAvailable();
    uint8_t IsFull = SpotTracker_IsFull();

    if (IsFull)
    {
        Led_Off(LED_GREEN_GROUP, LED_GREEN_PIN, LED_CONNECTION);
        Led_On(LED_RED_GROUP, LED_RED_PIN, LED_CONNECTION);
    }
    else
    {
        Led_On(LED_GREEN_GROUP, LED_GREEN_PIN, LED_CONNECTION);
        Led_Off(LED_RED_GROUP, LED_RED_PIN, LED_CONNECTION);
    }

    if ((Available != LastDisplayedAvailable) || (IsFull != LastDisplayedWasFull))
    {
        LCD_MoveTo(Lcd_Line1, 0);
        if (IsFull)
        {
            LCD_WriteString((uint8_t *)"Parking Lot Full!       ");
        }
        else
        {
            LCD_WriteString((uint8_t *)"Available:      ");
            /* Clear the old 1-or-2-digit number before writing the new
               one - e.g. going from "10" down to "9" would otherwise
               leave a stray "0" behind ("90") since LCD_WriteNumber()
               only writes as many characters as the new value needs. */
            LCD_MoveTo(Lcd_Line1, 11);
            LCD_WriteString((uint8_t *)"  ");
            LCD_MoveTo(Lcd_Line1, 11);
            LCD_WriteNumber(Available);
        }
        LastDisplayedAvailable = Available;
        LastDisplayedWasFull = IsFull;
    }
}

static uint8_t AdminButtonPressed(void)
{
    return (Btn_ReadState(ADMIN_BTN_GROUP, ADMIN_BTN_PIN, ADMIN_BTN_CONNECTION) == Button_Pressed);
}

void MainSM_Init(void)
{
    /* LCD has its own strict power-on init timing sequence - start
       it first. Order among the rest doesn't matter. */
    LCD_Init();
    Led_Init(LED_GREEN_GROUP, LED_GREEN_PIN);
    Led_Init(LED_RED_GROUP, LED_RED_PIN);
    KPD_Init();
    Btn_Init(ADMIN_BTN_GROUP, ADMIN_BTN_PIN, ADMIN_BTN_CONNECTION);
    GateController_Init();  /* also closes the gate */
    SpotTracker_Init();

    /* Entry (PD2/INT0) and Exit (PD3/INT1): interrupt-driven, exactly
       like the earlier DIO+EXTI+TIMER integration test - except now
       the callbacks only raise a flag instead of touching the servo
       directly (see the note on EntryEventFlag/ExitEventFlag above).
       BUGFIX: EXTI_Init() only configures the interrupt itself
       (sense control + GICR enable bit) - it deliberately does NOT
       touch DIO direction/pull-up (separation of responsibilities).
       That GPIO setup was missing here entirely, so D2/D3 were left
       floating (no pull-up) with only their reset-default state -
       the buttons were wired correctly and DID toggle the pin
       electrically (confirmed with the isolated diagnostics), but
       without an internal pull-up there was no stable HIGH reference
       for the "idle" state, so the interrupt never saw a clean,
       reliable falling edge. Missing on Btn_Init() for the admin
       button too, until this fix - only D6 (via Btn_Init) had it. */
    DIO_DirectionSelectforPin(DIO_GroupD, DIO_Pin2, DIO_PIN_INPUT);
    DIO_WritePin(DIO_GroupD, DIO_Pin2, DIO_PIN_HIGH);
    DIO_DirectionSelectforPin(DIO_GroupD, DIO_Pin3, DIO_PIN_INPUT);
    DIO_WritePin(DIO_GroupD, DIO_Pin3, DIO_PIN_HIGH);

    EXTI_SetCallback(EXTI0, EXTI0_EntryCallback);
    EXTI_SetCallback(EXTI1, EXTI1_ExitCallback);
    EXTI_Init(EXTI0, EXTI_Falling);
    EXTI_Init(EXTI1, EXTI_Falling);
    EXTI_EnableGlobalInterrupt();

    CurrentState = SM_STATE_NORMAL;

    UpdateStatusIndicators(); /* draw the initial screen */
}

/**
 * @brief   Runs a full gate cycle: open, blocking-wait
 *          (SM_GATE_OPEN_WAIT_MS), close, then updates the spot
 *          count for whichever operation (entry/exit) was pending.
 */
static void HandleGateOperation(void)
{
    GateController_Open();
    _delay_ms(SM_GATE_OPEN_WAIT_MS); /* see the blocking-wait design
                                         note in main_state_machine.h */
    GateController_Close();

    if (PendingOperation == SM_OP_ENTRY)
    {
        SpotTracker_VehicleEntered();
    }
    else
    {
        SpotTracker_VehicleExited();
    }

    UpdateStatusIndicators();
    CurrentState = SM_STATE_NORMAL;
}

void MainSM_RunStep(void)
{
    switch (CurrentState)
    {
        case SM_STATE_NORMAL:
            if (AdminButtonPressed())
            {
                CurrentState = SM_STATE_ADMIN;
                break;
            }
            if (EntryEventFlag)
            {
                EntryEventFlag = 0;
                if (SpotTracker_IsFull())
                {
                    /* Shouldn't normally happen (SM_STATE_LOT_FULL
                       should already have been entered the moment the
                       lot hit 0), but handled defensively in case an
                       entry event and the transition into LOT_FULL
                       raced on the exact same RunStep() call. */
                    CurrentState = SM_STATE_LOT_FULL;
                }
                else
                {
                    PendingOperation = SM_OP_ENTRY;
                    CurrentState = SM_STATE_GATE_OPERATION;
                }
            }
            else if (ExitEventFlag)
            {
                ExitEventFlag = 0;
                PendingOperation = SM_OP_EXIT;
                CurrentState = SM_STATE_GATE_OPERATION;
            }
            else if (SpotTracker_IsFull())
            {
                CurrentState = SM_STATE_LOT_FULL;
            }
            break;

        case SM_STATE_GATE_OPERATION:
            HandleGateOperation(); /* blocking - see design note */
            break;

        case SM_STATE_LOT_FULL:
            UpdateStatusIndicators(); /* keeps "Lot Full!" + red LED shown */

            if (AdminButtonPressed())
            {
                CurrentState = SM_STATE_ADMIN;
                break;
            }
            if (ExitEventFlag)
            {
                /* Exits are always allowed, even while full - a car
                   leaving is exactly what un-fulls the lot. */
                ExitEventFlag = 0;
                PendingOperation = SM_OP_EXIT;
                CurrentState = SM_STATE_GATE_OPERATION;
                break;
            }
            if (EntryEventFlag)
            {
                /* Per the Readme: "the entry gate must not open even
                   if a vehicle is detected". We still MUST consume
                   (clear) the flag here, or it would stay set and
                   fire immediately the moment we leave LOT_FULL later -
                   we simply never act on it while full. */
                EntryEventFlag = 0;
            }
            break;

        case SM_STATE_ADMIN:
            AdminUI_Run(); /* blocking: runs the whole menu until logout */
            UpdateStatusIndicators();
            CurrentState = SpotTracker_IsFull() ? SM_STATE_LOT_FULL : SM_STATE_NORMAL;
            break;

        default:
            CurrentState = SM_STATE_NORMAL;
            break;
    }
}
