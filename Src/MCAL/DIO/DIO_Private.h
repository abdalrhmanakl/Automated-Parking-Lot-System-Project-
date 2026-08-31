/**
 * @file    DIO_private.h
 * @brief   Private types used internally / by the caller of the DIO driver.
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef DIO_PRIVATE_H
#define DIO_PRIVATE_H

/** Port groups available on the ATmega32 */
typedef enum
{
    DIO_GroupA = 0,
    DIO_GroupB,
    DIO_GroupC,
    DIO_GroupD
} DIO_Groups_t;

/** Pin numbers within a group */
typedef enum
{
    DIO_Pin0 = 0,
    DIO_Pin1,
    DIO_Pin2,
    DIO_Pin3,
    DIO_Pin4,
    DIO_Pin5,
    DIO_Pin6,
    DIO_Pin7
} DIO_Pins_t;

/** Direction of a SINGLE pin */
typedef enum
{
    DIO_PIN_INPUT  = 0,
    DIO_PIN_OUTPUT = 1
} DIO_PinDirection_t;

/** Direction of a WHOLE group/port (written directly to DDRx) */
typedef enum
{
    DIO_GROUP_INPUT  = 0x00,
    DIO_GROUP_OUTPUT = 0xFF
} DIO_GroupDirection_t;

/** Output value of a SINGLE pin */
typedef enum
{
    DIO_PIN_LOW  = 0,
    DIO_PIN_HIGH = 1
} DIO_PinValue_t;

/** Output value of a WHOLE group/port (written directly to PORTx) */
typedef enum
{
    DIO_GROUP_LOW  = 0x00,
    DIO_GROUP_HIGH = 0xFF
} DIO_GroupValue_t;

#endif /* DIO_PRIVATE_H */
