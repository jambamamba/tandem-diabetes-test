#pragma once

void pump_init(void);
void pump_set_target(int target);
void pump_set_manual(int enable, int target);
void pump_step(void);
int pump_get_speed(void);
int pump_get_target(void);
int pump_is_manual(void);
