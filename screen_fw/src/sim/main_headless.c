/*
 * main_headless.c - simulator without a window (built with -D SIM_HEADLESS),
 * driven by a script, for automated screenshots and regression checks.
 *
 *   program --script "wait 2000; key long; wait 500; screenshot out/menu.bmp"
 *   program --script-file FILE
 *
 * Commands, separated by ';' or new lines ('#' starts a comment):
 *   wait MS                 run the simulation for MS milliseconds
 *   key up|down|func        press and release a key (FUNC: short press)
 *   key short|long          FUNC short / long press (long: held 1 s)
 *   hold up|down|func MS    hold a key for MS milliseconds, then release
 *   insert N [CHEM] [SOC]   insert a battery in slot N (1..24); CHEM: nimh,
 *                           nicd, eneloop, liion, lihv, lifepo4, nizn
 *   remove N                remove the battery from slot N
 *   hot N                   overheat the cell in slot N (over-temperature stop)
 *   fault N REASON          power stage fault in slot N (reason 1..6 as D5 s[31])
 *   speed X                 battery model speed, x1..x120
 *   boards N                number of power boards, 1..3 (they are rediscovered)
 *   vin MV                  input voltage in mV
 *   screenshot FILE         save the screen as a 24-bit BMP
 *   echo TEXT               print TEXT
 *   status                  print time, backlight, LED and board count
 *   pbboot N                put power board N (1..3) into its bootloader with
 *                           an erased application, as after a cut-off update
 *   pbfail N [COUNT]        the next COUNT (default 1) writes to board N fail
 *   pbstock N [0|1]         power board N (1..3) behaves like the stock
 *                           firmware: no per-slot jobs (default 1 = stock)
 *   pbinfo                  print each simulated board (application version
 *                           or bootloader) and the screen's update state
 *
 * The clock is virtual: one loop iteration = 1 ms, so runs are repeatable.
 */
#ifdef SIM_HEADLESS

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "app.h"
#include "hal.h"
#include "input.h"
#include "pb_client.h"
#include "pb_sim.h"
#include "sim.h"

static uint32_t s_t = 1;

static void run_ms(uint32_t ms)
{
    while (ms--) {
        s_t++;
        sim_set_time(s_t);
        pbsim_step(s_t);
        input_tick(s_t);                 /* keys are tracked once per ms, as from SysTick */
        app_step();
        if (sim_take_reboot()) app_init();
    }
}

static uint8_t key_mask(const char *k)
{
    if (!strcmp(k, "up")) return HAL_KEY_UP;
    if (!strcmp(k, "down")) return HAL_KEY_DOWN;
    if (!strcmp(k, "func") || !strcmp(k, "short") || !strcmp(k, "long")) return HAL_KEY_FUNC;
    return 0;
}

static void press(uint8_t mask, uint32_t ms)
{
    sim_set_keys(mask);
    run_ms(ms);
    sim_set_keys(0);
    run_ms(120);
}

static int command(char *line)
{
    char *argv[8];
    int argc = 0;
    char *p = strchr(line, '#');
    if (p) *p = 0;
    for (p = strtok(line, " \t\r\n"); p && argc < 8; p = strtok(0, " \t\r\n")) argv[argc++] = p;
    if (!argc) return 1;

    if (!strcmp(argv[0], "wait") && argc >= 2) {
        run_ms((uint32_t)strtoul(argv[1], 0, 10));
    } else if (!strcmp(argv[0], "key") && argc >= 2 && key_mask(argv[1])) {
        press(key_mask(argv[1]), !strcmp(argv[1], "long") ? 1000u : 100u);
    } else if (!strcmp(argv[0], "hold") && argc >= 3 && key_mask(argv[1])) {
        press(key_mask(argv[1]), (uint32_t)strtoul(argv[2], 0, 10));
    } else if (!strcmp(argv[0], "insert") && argc >= 2) {
        int chem = argc >= 3 ? pbsim_parse_chem(argv[2]) : 0;
        if (chem < 0) { fprintf(stderr, "unknown chemistry '%s'\n", argv[2]); return 0; }
        pbsim_insert(atoi(argv[1]) - 1, chem, argc >= 4 ? atoi(argv[3]) : -1);
    } else if (!strcmp(argv[0], "remove") && argc >= 2) {
        pbsim_remove(atoi(argv[1]) - 1);
    } else if (!strcmp(argv[0], "hot") && argc >= 2) {
        pbsim_heat(atoi(argv[1]) - 1);
    } else if (!strcmp(argv[0], "fault") && argc >= 3) {
        pbsim_fault(atoi(argv[1]) - 1, atoi(argv[2]));
    } else if (!strcmp(argv[0], "speed") && argc >= 2) {
        pbsim_set_speed(atoi(argv[1]));
    } else if (!strcmp(argv[0], "boards") && argc >= 2) {
        pbsim_set_boards(atoi(argv[1]));
    } else if (!strcmp(argv[0], "vin") && argc >= 2) {
        sim_set_vin((uint32_t)strtoul(argv[1], 0, 10));
    } else if (!strcmp(argv[0], "screenshot") && argc >= 2) {
        if (!sim_save_bmp(argv[1])) return 0;
        printf("screenshot %s\n", argv[1]);
    } else if (!strcmp(argv[0], "status")) {
        printf("t=%lu ms backlight=%u%% led=%u%% boards=%d speed=x%d\n", (unsigned long)s_t,
               sim_backlight(), sim_led(), pbsim_boards(), pbsim_speed());
    } else if (!strcmp(argv[0], "pbboot") && argc >= 2) {
        pbsim_enter_boot(atoi(argv[1]) - 1);
    } else if (!strcmp(argv[0], "pbfail") && argc >= 2) {
        pbsim_fail_writes(atoi(argv[1]) - 1, argc >= 3 ? atoi(argv[2]) : 1);
    } else if (!strcmp(argv[0], "pbstock") && argc >= 2) {
        pbsim_set_stock(atoi(argv[1]) - 1, argc >= 3 ? atoi(argv[2]) : 1);
    } else if (!strcmp(argv[0], "pbinfo")) {
        const pb_update_t *u = &pb_state()->update;
        for (int k = 0; k < pbsim_boards(); k++) {
            uint8_t v[4];
            int boot = pbsim_board_info(k, v);
            if (boot) printf("board %d: bootloader\n", k + 1);
            else      printf("board %d: application %u.%u.%u.%u\n", k + 1, v[0], v[1], v[2], v[3]);
        }
        printf("update: %s, error %s, attempt %u, %u/%u writes; screen sees %u board(s)\n",
               pb_update_phase_name(u->phase), pb_update_error_name(u->error), u->attempt,
               u->done, u->total, pb_state()->board_count);
    } else if (!strcmp(argv[0], "restart")) {
        app_init();                       /* the screen restarts; the boards run on */
    } else if (!strcmp(argv[0], "powercycle")) {
        pbsim_init(pbsim_boards());       /* everything restarts, the batteries are out */
        app_init();
    } else if (!strcmp(argv[0], "echo")) {
        for (int i = 1; i < argc; i++) printf("%s%s", argv[i], i + 1 < argc ? " " : "\n");
    } else {
        fprintf(stderr, "bad command: %s\n", argv[0]);
        return 0;
    }
    return 1;
}

static int run_script(char *text)
{
    char *save = text;
    for (char *p = text; ; p++) {
        if (*p == ';' || *p == '\n' || *p == 0) {
            int end = *p == 0;
            *p = 0;
            if (!command(save)) return 1;
            if (end) break;
            save = p + 1;
        }
    }
    return 0;
}

static char *read_file(const char *path)
{
    FILE *f = fopen(path, "rb");
    long n;
    char *buf;
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    buf = malloc((size_t)n + 1);
    if (buf && fread(buf, 1, (size_t)n, f) != (size_t)n) { free(buf); buf = 0; }
    if (buf) buf[n] = 0;
    fclose(f);
    return buf;
}

int main(int argc, char **argv)
{
    char *script = 0;
    int rc;
    for (int i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--script")) script = strdup(argv[i + 1]);
        else if (!strcmp(argv[i], "--script-file")) script = read_file(argv[i + 1]);
    }
    if (!script) {
        fprintf(stderr, "usage: %s --script \"wait 1000; screenshot a.bmp\" | --script-file FILE\n", argv[0]);
        return 2;
    }
    pbsim_init(1);
    sim_set_time(s_t);
    app_init();
    rc = run_script(script);
    free(script);
    return rc;
}

#endif /* SIM_HEADLESS */
