#pragma once

/*
 * Top-level application orchestration.
 * `app_step` runs one control-loop tick and is called by each platform main.
 */
void app_init(void);
void app_step(void);
