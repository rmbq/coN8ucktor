/*
 * main_sdl.c - simulator with an SDL3 window (the default sim build).
 *
 * Keys:
 *   Up / Down          UP / DOWN keys of the charger
 *   Enter or Space     FUNC key (hold for a long press)
 *   1..8               insert / remove a battery in slot 1..8 of board 1
 *   Shift + 1..8       the same on board 2, Ctrl + 1..8 on board 3
 *   + / -              battery model speed x1, x2, x5, x10, x30, x60, x120
 *   B                  number of power boards 1 -> 2 -> 3 -> 1
 *   V                  input voltage 5 -> 9 -> 12 -> 15 -> 20 V
 *   H                  overheat the battery in slot 1 (over-temperature test)
 *   S                  screenshot sim_out/shot_NNN.bmp
 *   Esc                quit
 * The window shows the LCD at 2x; the backlight level dims it.
 */
#ifndef SIM_HEADLESS

#include <stdio.h>
#include <SDL3/SDL.h>
#include "app.h"
#include "hal.h"
#include "input.h"
#include "pb_sim.h"
#include "sim.h"

#define SCALE 2

static const int SPEEDS[] = { 1, 2, 5, 10, 30, 60, 120 };
static const uint32_t VINS[] = { 5000, 9000, 12000, 15000, 20000 };

static void title(SDL_Window *w)
{
    char t[128];
    snprintf(t, sizeof t, "conDUCKtor mini sim - %d board%s - x%d - Vin %.1f V",
             pbsim_boards(), pbsim_boards() > 1 ? "s" : "", pbsim_speed(), sim_vin() / 1000.0);
    SDL_SetWindowTitle(w, t);
}

int main(int argc, char **argv)
{
    SDL_Window *win;
    SDL_Renderer *ren;
    SDL_Texture *tex;
    int quit = 0, speed_i = 0, vin_i = 1, shot = 0;
    uint8_t keys = 0;
    uint64_t last_frame = 0;
    uint32_t last_tick;
    (void)argc; (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    if (!SDL_CreateWindowAndRenderer("conDUCKtor mini sim", HAL_LCD_W * SCALE, HAL_LCD_H * SCALE, 0, &win, &ren)) {
        fprintf(stderr, "SDL_CreateWindowAndRenderer failed: %s\n", SDL_GetError());
        return 1;
    }
    tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING, HAL_LCD_W, HAL_LCD_H);
    SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST);

    pbsim_init(1);
    sim_set_time((uint32_t)SDL_GetTicks() + 1u);
    app_init();
    last_tick = (uint32_t)SDL_GetTicks() + 1u;
    title(win);

    while (!quit) {
        SDL_Event e;
        uint32_t now;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) quit = 1;
            if (e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP) {
                int down = e.type == SDL_EVENT_KEY_DOWN;
                SDL_Keycode k = e.key.key;
                uint8_t bit = k == SDLK_UP ? HAL_KEY_UP : k == SDLK_DOWN ? HAL_KEY_DOWN :
                              (k == SDLK_RETURN || k == SDLK_KP_ENTER || k == SDLK_SPACE) ? HAL_KEY_FUNC : 0;
                if (bit) { keys = down ? (uint8_t)(keys | bit) : (uint8_t)(keys & ~bit); continue; }
                if (!down || e.key.repeat) continue;
                if (k >= SDLK_1 && k <= SDLK_8) {
                    int board = (e.key.mod & SDL_KMOD_CTRL) ? 2 : (e.key.mod & SDL_KMOD_SHIFT) ? 1 : 0;
                    pbsim_toggle(board * 8 + (int)(k - SDLK_1));
                } else if (k == SDLK_EQUALS || k == SDLK_PLUS || k == SDLK_KP_PLUS) {
                    if (speed_i < 6) speed_i++;
                    pbsim_set_speed(SPEEDS[speed_i]);
                } else if (k == SDLK_MINUS || k == SDLK_KP_MINUS) {
                    if (speed_i > 0) speed_i--;
                    pbsim_set_speed(SPEEDS[speed_i]);
                } else if (k == SDLK_B) {
                    pbsim_set_boards(pbsim_boards() % 3 + 1);
                } else if (k == SDLK_V) {
                    vin_i = (vin_i + 1) % 5;
                    sim_set_vin(VINS[vin_i]);
                } else if (k == SDLK_H) {
                    pbsim_heat(0);
                } else if (k == SDLK_S) {
                    char path[64];
                    SDL_CreateDirectory("sim_out");
                    snprintf(path, sizeof path, "sim_out/shot_%03d.bmp", shot++);
                    if (sim_save_bmp(path)) printf("screenshot %s\n", path);
                } else if (k == SDLK_ESCAPE) {
                    quit = 1;
                }
                title(win);
            }
        }
        sim_set_keys(keys);

        now = (uint32_t)SDL_GetTicks() + 1u;
        sim_set_time(now);
        pbsim_step(now);
        /* keys: one input_tick() per millisecond, from this thread only (the
         * board does it from SysTick); a long frame is caught up, up to 100 ms */
        if ((uint32_t)(now - last_tick) > 100u) last_tick = now - 100u;
        while (last_tick != now) input_tick(++last_tick);
        app_step();
        if (sim_take_reboot()) app_init();

        if (SDL_GetTicks() - last_frame >= 16) {
            uint8_t bl = sim_backlight();
            uint8_t m = (uint8_t)(40 + bl * 215 / 100);
            last_frame = SDL_GetTicks();
            SDL_UpdateTexture(tex, NULL, sim_fb, HAL_LCD_W * 2);
            SDL_SetTextureColorMod(tex, m, m, m);
            SDL_RenderClear(ren);
            SDL_RenderTexture(ren, tex, NULL, NULL);
            SDL_RenderPresent(ren);
        }
        SDL_Delay(1);
    }
    SDL_DestroyTexture(tex);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}

#endif /* !SIM_HEADLESS */
