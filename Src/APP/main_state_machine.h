/**
 * @file    main_state_machine.h
 * @brief   The system's main scheduler/state machine, implementing
 *          the state diagram in the Readme (Init -> NormalMode ->
 *          GateOperation/LotFullLockdown -> ... -> AdminMode).
 *
 * @note    DESIGN TRADEOFF - BLOCKING GATE OPERATION: while the gate
 *          is open waiting for a vehicle to pass (SM_GATE_OPEN_WAIT_MS),
 *          this implementation calls _delay_ms() and the whole system
 *          is unresponsive for that window - no admin button, no
 *          second entry/exit event, nothing is processed until the
 *          gate closes again. This project has no RTOS and no
 *          system-tick-driven scheduler (the Readme's "Scheduler" is
 *          this cooperative switch/case, run once per main-loop
 *          iteration, not a preemptive one) - a proper non-blocking
 *          version would replace the delay with a timestamp captured
 *          via a free-running timer/counter, and compare against it
 *          on each RunStep() call instead of blocking. Documented
 *          here explicitly as a known, deliberate simplification
 *          appropriate for this project's scope, not an oversight.
 *
 * @author  Automated Parking Lot Team
 * @date    2026
 */

#ifndef MAIN_STATE_MACHINE_H
#define MAIN_STATE_MACHINE_H

/** How long (ms) the gate stays open before auto-closing, i.e. how
 *  long a vehicle has to actually drive through. See the blocking-wait
 *  note above. */
#define SM_GATE_OPEN_WAIT_MS  3000U

/**
 * @brief   One-time setup: initializes every HAL/MCAL driver this
 *          system uses, sets up the EXTI entry/exit callbacks, and
 *          enters SM_STATE_NORMAL. Call once from main() before the
 *          loop.
 * @return  void
 */
void MainSM_Init(void);

/**
 * @brief   Runs exactly one step of the state machine. Call this
 *          repeatedly, forever, from main()'s while(1) loop - this
 *          function is the entire "scheduler".
 * @return  void
 */
void MainSM_RunStep(void);

#endif /* MAIN_STATE_MACHINE_H */
