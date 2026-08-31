/**
 * @file    Button_Private.h
 * @author  Team2
 * @brief   Private types for the Button driver.
 * @author  Automated Parking Lot Team
 * @date    2026
 */
#ifndef _BUTTON_PRIVATE_H
#define _BUTTON_PRIVATE_H

/** How the button is physically wired to the pin. */
typedef enum
{
    Button_InternalPullUp,
    Button_ExternalPullUp,
    Button_ExternalPullDown
} Button_ConnectionType_t;

/**
 * Canonical, WIRING-INDEPENDENT press state returned by
 * Btn_ReadState(). The caller never needs to know whether the button
 * is active-low (pull-up wiring) or active-high (pull-down wiring) -
 * Btn_ReadState() does that translation internally now.
 */
typedef enum
{
    Button_NotPressed = 0,
    Button_Pressed = 1
} Button_State_t;

#endif /*_BUTTON_PRIVATE_H */
