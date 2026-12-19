/*
 * hal_board.c - hal.h on the screen board (DT52048, HC32F460), on top of the
 * board support package in ../src/bsp/host.
 *
 *   time       1 kHz SysTick (the key decoder needs a 1 ms sample anyway)
 *   keys       PB4 pulse train decoded in keys_board.c from the SysTick
 *   LCD        lcd_st7789.c, straight to the panel (no frame buffer)
 *   link       USART2 115200 8N1: RX interrupt into a ring buffer, TX polled
 *   settings   a log of records in the flash sector at 0x7A000 (EFM)
 */
#include <string.h>
#include "hc32_ddl.h"
#include "board_host.h"
#include "bsp_host.h"
#include "lcd_st7789.h"
#include "hal.h"
#include "hal_board.h"
#include "input.h"
#include "keys_board.h"

#define LINK_UART      M4_USART2
#define RX_RING_SIZE   512u            /* power of two */
#define VIN_PERIOD_MS  10u
#define VIN_AVG        8u

static volatile uint32_t s_ms;
static volatile uint16_t s_rx_head;    /* written by the RX interrupt */
static uint16_t          s_rx_tail;
static uint8_t           s_rx[RX_RING_SIZE];
static volatile uint32_t s_rx_overruns;

static uint32_t s_beep_end;
static uint8_t  s_beeping;
static uint32_t s_vin_sum, s_vin_mv, s_vin_next;
static uint8_t  s_vin_n;

/* ---- time and keys: SysTick at 1 kHz ---------------------------------------- */
void SysTick_Handler(void)             /* overrides the DDL's weak handler */
{
    s_ms++;
    keys_board_tick(!BSP_KeyPressed()); /* BSP_KeyPressed() = line low */
    input_tick(s_ms);                   /* debounce and queue key events here, not in the
                                         * main loop: it can be busy for 100+ ms drawing */
}

uint32_t hal_millis(void) { return s_ms; }

/* Required by lcd_st7789.c */
void lcd_delay_ms(uint32_t ms)
{
    uint32_t t0 = s_ms;
    while ((s_ms - t0) < ms)
        BSP_WatchdogFeed();
}

/* ---- display --------------------------------------------------------------- */
void hal_lcd_fill(int x, int y, int w, int h, uint16_t color)
{
    if (w <= 0 || h <= 0) return;
    lcd_fill_rect((uint16_t)x, (uint16_t)y, (uint16_t)(x + w - 1), (uint16_t)(y + h - 1), color);
}

void hal_lcd_blit(int x, int y, int w, int h, const uint16_t *pixels)
{
    if (w <= 0 || h <= 0) return;
    lcd_set_window((uint16_t)x, (uint16_t)y, (uint16_t)(x + w - 1), (uint16_t)(y + h - 1));
    lcd_write_pixels(pixels, (uint32_t)w * (uint32_t)h);
}

/* ---- keys, backlight, LED, buzzer ----------------------------------------- */
/* All three keys come on PB4 as a pulse train (keys_board.c). */
static uint8_t board_read_keys(void)
{
    return keys_board_mask();
}

uint8_t hal_keys(void) { return board_read_keys(); }

void hal_backlight(uint8_t percent)
{
    if (percent > 100u) percent = 100u;
    BSP_BacklightSet((uint16_t)(BRD_PWM_PERIOD * percent / 100u));
}

void hal_led(uint8_t percent)
{
    if (percent > 100u) percent = 100u;
    BSP_LedSet((uint16_t)(BRD_LED_ON_COMPARE * percent / 100u));
}

void hal_beep(uint16_t ms)
{
    if (!ms) return;
    BSP_Buzzer(BRD_BUZZER_PERIOD, 1);
    s_beeping = 1;
    s_beep_end = s_ms + ms;
}

/* ---- input voltage: average of VIN_AVG samples, one every VIN_PERIOD_MS --- */
uint32_t hal_vin_mv(void) { return s_vin_mv; }

static void vin_poll(uint32_t now)
{
    if ((int32_t)(now - s_vin_next) < 0) return;
    s_vin_next = now + VIN_PERIOD_MS;
    s_vin_sum += BSP_VinRead_mV();
    if (++s_vin_n >= VIN_AVG) {
        s_vin_mv = s_vin_sum / VIN_AVG;
        s_vin_sum = 0;
        s_vin_n = 0;
    }
}

/* ---- power board link: USART2 ------------------------------------------- */
static void link_clear_errors(void)
{
    if (USART_GetStatus(LINK_UART, UsartOverrunErr) == Set) {
        USART_ClearStatus(LINK_UART, UsartOverrunErr);
        s_rx_overruns++;
    }
    if (USART_GetStatus(LINK_UART, UsartFrameErr) == Set) USART_ClearStatus(LINK_UART, UsartFrameErr);
    if (USART_GetStatus(LINK_UART, UsartParityErr) == Set) USART_ClearStatus(LINK_UART, UsartParityErr);
}

static void link_rx_irq(void)
{
    while (USART_GetStatus(LINK_UART, UsartRxNoEmpty) == Set) {
        uint8_t b = (uint8_t)USART_RecData(LINK_UART);
        uint16_t next = (uint16_t)((s_rx_head + 1u) & (RX_RING_SIZE - 1u));
        if (next != s_rx_tail) {
            s_rx[s_rx_head] = b;
            s_rx_head = next;
        }
    }
}

static void link_err_irq(void)
{
    link_clear_errors();
}

static void link_init(void)
{
    stc_irq_regi_conf_t irq;

    BSP_SlaveUartInit();

    memset(&irq, 0, sizeof irq);
    irq.enIntSrc = INT_USART2_RI;
    irq.enIRQn = Int000_IRQn;
    irq.pfnCallback = &link_rx_irq;
    enIrqRegistration(&irq);
    NVIC_SetPriority(Int000_IRQn, DDL_IRQ_PRIORITY_DEFAULT);
    NVIC_ClearPendingIRQ(Int000_IRQn);
    NVIC_EnableIRQ(Int000_IRQn);

    irq.enIntSrc = INT_USART2_EI;
    irq.enIRQn = Int001_IRQn;
    irq.pfnCallback = &link_err_irq;
    enIrqRegistration(&irq);
    NVIC_SetPriority(Int001_IRQn, DDL_IRQ_PRIORITY_DEFAULT);
    NVIC_ClearPendingIRQ(Int001_IRQn);
    NVIC_EnableIRQ(Int001_IRQn);

    link_clear_errors();
    USART_FuncCmd(LINK_UART, UsartRxInt, Enable);
}

void hal_link_write(const uint8_t *data, int len)
{
    for (int i = 0; i < len; i++) {
        while (USART_GetStatus(LINK_UART, UsartTxEmpty) != Set) { }
        USART_SendData(LINK_UART, data[i]);
    }
    while (USART_GetStatus(LINK_UART, UsartTxComplete) != Set) { }
}

int hal_link_read(uint8_t *buf, int max)
{
    int n = 0;
    uint16_t head = s_rx_head;
    while (n < max && s_rx_tail != head) {
        buf[n++] = s_rx[s_rx_tail];
        s_rx_tail = (uint16_t)((s_rx_tail + 1u) & (RX_RING_SIZE - 1u));
    }
    return n;
}

/* ---- settings ---------------------------------------------------------------- */
/* The settings live in the 8 KB flash sector at BRD_FLASH_SETTINGS (the stock
 * firmware's settings page) as a log of records. Each save appends one
 * record; the last one is in force. The sector is erased only when it is
 * full, so one erase serves about 8 KB / record size saves.
 *
 *   word 0     SET_REC_MAGIC << 16 | payload length in bytes
 *   words 1..  the payload, the last word padded with 0xFF
 *
 * The payload is written before its header word. A save cut short by a reset
 * leaves no header: the scan stops there, and the next save finds that space
 * not erased and erases the sector first. settings.c checks the payload
 * itself (magic, version, sum) and falls back to the defaults.
 *
 * The CPU runs from the same flash: it stalls while the flash is busy (a
 * sector erase takes milliseconds). Interrupts are off meanwhile, as in the
 * stock firmware; the link recovers lost bytes by its retries. */
#define SET_SECTOR      BRD_FLASH_SETTINGS
#define SET_SECTOR_LEN  0x2000u
#define SET_SECTOR_END  (SET_SECTOR + SET_SECTOR_LEN)
#define SET_REC_MAGIC   0xC5E7u

static uint32_t flash_rd(uint32_t a) { return *(const volatile uint32_t *)a; }
static uint32_t rec_bytes(uint32_t len) { return 4u + ((len + 3u) & ~3u); }

/* Address of the last record, 0 if none; *end = the address after it */
static uint32_t set_scan(uint32_t *end)
{
    uint32_t a = SET_SECTOR, last = 0;
    while (a + 4u <= SET_SECTOR_END) {
        uint32_t h = flash_rd(a), len = h & 0xFFFFu;
        if ((h >> 16) != SET_REC_MAGIC || len == 0 || a + rec_bytes(len) > SET_SECTOR_END) break;
        last = a;
        a += rec_bytes(len);
    }
    *end = a;
    return last;
}

static int set_erased(uint32_t a, uint32_t n)
{
    for (uint32_t i = 0; i < n; i += 4u)
        if (flash_rd(a + i) != 0xFFFFFFFFu) return 0;
    return 1;
}

int hal_settings_load(void *blob, int len)
{
    uint32_t end, a = set_scan(&end);
    if (!a || len <= 0 || (flash_rd(a) & 0xFFFFu) != (uint32_t)len) return 0;
    memcpy(blob, (const void *)(a + 4u), (size_t)len);
    return 1;
}

void hal_settings_save(const void *blob, int len)
{
    const uint8_t *p = (const uint8_t *)blob;
    uint32_t end, last, n, primask;
    int ok = 1;
    if (len <= 0 || rec_bytes((uint32_t)len) > SET_SECTOR_LEN) return;
    n = rec_bytes((uint32_t)len);
    last = set_scan(&end);
    if (last && (flash_rd(last) & 0xFFFFu) == (uint32_t)len &&
        memcmp((const void *)(last + 4u), blob, (size_t)len) == 0)
        return;                                     /* unchanged: spare the flash */

    BSP_WatchdogFeed();
    primask = __get_PRIMASK();
    __disable_irq();
    EFM_Unlock();
    EFM_FlashCmd(Enable);
    for (uint32_t t = 0; t < 0x100000u && EFM_GetFlagStatus(EFM_FLAG_RDY) != Set; t++) {}
    if (end + n > SET_SECTOR_END || !set_erased(end, n)) {
        ok = EFM_SectorErase(SET_SECTOR) == Ok && set_erased(SET_SECTOR, SET_SECTOR_LEN);
        end = SET_SECTOR;
    }
    for (uint32_t i = 0; ok && i < (uint32_t)len; i += 4u) {
        uint32_t w = 0xFFFFFFFFu, k = (uint32_t)len - i < 4u ? (uint32_t)len - i : 4u;
        memcpy(&w, p + i, k);
        if (w != 0xFFFFFFFFu) ok = EFM_SingleProgram(end + 4u + i, w) == Ok;
    }
    if (ok) EFM_SingleProgram(end, (uint32_t)SET_REC_MAGIC << 16 | (uint32_t)len);
    EFM_DataCacheRstCmd(Enable);                    /* no stale cache lines of the sector */
    EFM_DataCacheRstCmd(Disable);
    EFM_Lock();
    __set_PRIMASK(primask);
    BSP_WatchdogFeed();
}

/* ---- system -------------------------------------------------------------------- */
void hal_reboot_bootloader(void)
{
    BSP_Buzzer(BRD_BUZZER_PERIOD, 0);
    BSP_RebootToBootloader();
}

void hal_poll(void)
{
    uint32_t now = s_ms;
    BSP_WatchdogFeed();
    if (s_beeping && (int32_t)(now - s_beep_end) >= 0) {
        BSP_Buzzer(BRD_BUZZER_PERIOD, 0);
        s_beeping = 0;
    }
    link_clear_errors();
    vin_poll(now);
}

/* ---- init ----------------------------------------------------------------------- */
void hal_board_init(void)
{
    uint32_t core_hz = BRD_HRC_IS_16MHZ() ? 168000000u : 160000000u;

    BSP_ClockInit();
    BSP_WatchdogFeed();
    SysTick_Config(core_hz / 1000u);
    BSP_GpioInit(1);                   /* keep SWD for the debug probe */
    BSP_PwmInit();
    BSP_LcdSpiInit();
    BSP_VinInit();
    link_init();
    BSP_ChainOutEnable();              /* enable the first power board's chain input */

    lcd_init();
    lcd_fill_rect(0, 0, BRD_LCD_WIDTH - 1u, BRD_LCD_HEIGHT - 1u, 0x0000u);
    lcd_display_on();

    for (unsigned i = 0; i < VIN_AVG; i++) s_vin_sum += BSP_VinRead_mV();
    s_vin_mv = s_vin_sum / VIN_AVG;
    s_vin_sum = 0;
}
