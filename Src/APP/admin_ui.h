/**
 * @file    admin_ui.h
 * @brief   Password-protected admin menu: manual gate override, reset
 *          the spot counter, change max capacity, logout.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef ADMIN_UI_H
#define ADMIN_UI_H

/** Default admin PIN, checked digit-for-digit against what's typed
 *  on the keypad.
 */
#define ADMIN_UI_PIN          "1234"
#define ADMIN_UI_PIN_MAX_LEN  4U

/**
 * @brief   Blocking. Prompts for the admin PIN via LCD+keypad; if
 *          correct, runs the admin menu loop until the admin selects
 *          Logout or the wrong PIN was entered.
 * @return  void
 */
void AdminUI_Run(void);

#endif /* ADMIN_UI_H */
