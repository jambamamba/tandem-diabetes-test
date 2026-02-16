#pragma once

/*
 * Automatic target-generation algorithm.
 * Returns desired speed when the pump is not in manual mode.
 */
void algo_init(void);
int algo_step(void);
