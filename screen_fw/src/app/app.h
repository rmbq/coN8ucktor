/*
 * app.h - the portable application: power board client, settings and UI.
 *
 * The platform's main() calls app_init() once and app_step() in a loop.
 */
#ifndef APP_H
#define APP_H

#include <stdint.h>

#define APP_VERSION "0.2.0"

void app_init(void);
void app_step(void);

/* Input power limit (all boards together) and the budget sent to each board */
uint32_t app_input_limit_mw(void);
uint16_t app_budget_mw(void);
uint32_t app_vin_mv(void);

#endif
