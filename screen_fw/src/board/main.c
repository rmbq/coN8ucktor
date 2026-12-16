/*
 * main.c - screen board firmware: ISDT N8 style user interface on the
 * DT52048 screen board, controlling up to three stock power boards.
 *
 * Board bring-up is in hal_board.c, everything else in the portable
 * application (src/app), which the PC simulator (src/sim) runs as well.
 */
#include "hc32_ddl.h"
#include "app.h"
#include "hal_board.h"
#include "board_host.h"

extern void app_info_keep(void);

int main(void)
{
    SCB->VTOR = BRD_FLASH_APP_BASE;    /* as the stock Reset_Handler does; before any interrupt */
    app_info_keep();                   /* keep the image info table in the link */

    hal_board_init();
    app_init();
    for (;;)
        app_step();
}
