#pragma once

/*
 * Pump state machine and ramp behavior.
 * Current speed moves by one unit per step toward desired target.
 */
void pump_init(void);
void pump_set_target(int target);
void pump_set_manual(int enable, int target);
void pump_step(void);
int pump_get_speed(void);
int pump_get_target(void);
int pump_is_manual(void);
