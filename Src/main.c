/**
 * @file    main.c
 * @brief   Automated Parking Lot System - main entry point.
 *
 * @note    All the actual logic lives in APP/main_state_machine.c -
 *          this file is intentionally tiny. That's the entire point
 *          of the layered architecture: main() doesn't know about
 *          DIO, EXTI, the LCD, the keypad, or anything else - it just
 *          hands control to the one thing that's supposed to
 *          orchestrate them all.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#include "APP/main_state_machine.h"

int main(void)
{
    MainSM_Init();

    while (1)
    {
        MainSM_RunStep();
    }
}
