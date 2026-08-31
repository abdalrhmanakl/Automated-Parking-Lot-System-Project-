/**
 * @file    KeyPad_Program.c
 * @author  Hesham Ahmed (Hisham4Ahmed@gmail.com)
 * @brief   Implementation of the 4x3 Keypad driver.
 * @version 0.2
 * @date    2026-08-25
 *
 * @copyright Copyright (c) 2026
 */

#include "KeyPad_Interface.h"

/* Local lookup tables built from the individual KPD_RxGroup/KPD_RxPin
   macros in KeyPad_Config.h, so the scan loop below can iterate
   instead of repeating itself 4 times. */
static const uint8_t KPD_RowGroups[KPD_ROWS_NUM] = { KPD_R0Group, KPD_R1Group, KPD_R2Group, KPD_R3Group };
static const uint8_t KPD_RowPins[KPD_ROWS_NUM]   = { KPD_R0Pin,   KPD_R1Pin,   KPD_R2Pin,   KPD_R3Pin   };
static const uint8_t KPD_ColGroups[KPD_COLS_NUM] = { KPD_C0Group, KPD_C1Group, KPD_C2Group };
static const uint8_t KPD_ColPins[KPD_COLS_NUM]   = { KPD_C0Pin,   KPD_C1Pin,   KPD_C2Pin   };

static const uint8_t KPD_ButtonMap[KPD_ROWS_NUM][KPD_COLS_NUM] = KPD_ButtonValue;

void KPD_Init(void)
{
    uint8_t Row, Col;

    for (Row = 0; Row < KPD_ROWS_NUM; Row++)
    {
        DIO_DirectionSelectforPin(KPD_RowGroups[Row], KPD_RowPins[Row], DIO_PIN_OUTPUT);
        DIO_WritePin(KPD_RowGroups[Row], KPD_RowPins[Row], DIO_PIN_HIGH); /* idle = inactive */
    }

    for (Col = 0; Col < KPD_COLS_NUM; Col++)
    {
        DIO_DirectionSelectforPin(KPD_ColGroups[Col], KPD_ColPins[Col], DIO_PIN_INPUT);
        DIO_WritePin(KPD_ColGroups[Col], KPD_ColPins[Col], DIO_PIN_HIGH); /* enable pull-up */
    }
}

uint8_t KPD_GetPressedKey(void)
{
    uint8_t Row, Col;
    uint8_t ColState;

    for (Row = 0; Row < KPD_ROWS_NUM; Row++)
    {
        /* Drive only this row LOW ("active"); every other row stays
           HIGH from KPD_Init()/the previous iteration's cleanup. */
        DIO_WritePin(KPD_RowGroups[Row], KPD_RowPins[Row], DIO_PIN_LOW);

        for (Col = 0; Col < KPD_COLS_NUM; Col++)
        {
            DIO_ReadPin(KPD_ColGroups[Col], KPD_ColPins[Col], &ColState);

            if (ColState == DIO_PIN_LOW) /* this row+col button appears pressed */
            {
                /* Debounce: wait briefly and re-check before trusting it -
                   a matrix keypad bounces just like any mechanical switch. */
                _delay_ms(KPD_DEBOUNCE_MS);
                DIO_ReadPin(KPD_ColGroups[Col], KPD_ColPins[Col], &ColState);

                if (ColState == DIO_PIN_LOW)
                {
                    DIO_WritePin(KPD_RowGroups[Row], KPD_RowPins[Row], DIO_PIN_HIGH); /* deactivate before returning */
                    return KPD_ButtonMap[Row][Col];
                }
            }
        }

        DIO_WritePin(KPD_RowGroups[Row], KPD_RowPins[Row], DIO_PIN_HIGH); /* deactivate, move to next row */
    }

    return KPD_NotPressed;
}
