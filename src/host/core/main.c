/*
 * main.c - host (NXHOSTP 2.2.0.4, HC32F460) start-up path and task bodies.
 *
 * Hand-reconstructed from Ghidra output; addresses in comments are the
 * original entry points (named the same in generated/ and analysis/host/).
 *
 * Boot chain: Reset_Handler (0x00036FC0) -> SystemInit (0x00036D5C, FPU on)
 *             -> __rt_entry (Keil scatter-load) -> main (0x00021B12)
 */
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"

/* ---- functions implemented elsewhere (see generated/) -------------------- */
extern void SystemClock_Init(void);        /* 0x00021844: XTAL + MPLL */
extern void Board_Init(void);              /* 0x00021A26 */
extern void PcLink_Poll(void);             /* 0x00026476: USB HID */
extern void PcUart_Init(uint32_t baud);    /* 0x00022100 */
extern void PcUart_Poll(void);             /* 0x0001A622 */
extern void SlaveUpdate_Process(int ms);   /* 0x00019C9A, see comm/ */
extern void Wdt_Feed(void);                /* 0x00025DCC */
extern void Led_Breathe(void);             /* 0x00020676 */
extern int  Charger_NoneRunning(void);     /* 0x0001581C */
extern void TIMERA_SetCompareValue(void *unit, int ch, uint16_t v);
extern void TIMERA_CompareCmd(void *unit, int ch, int on);
extern void ADC_Task(void *arg);           /* 0x000261B8, see adc/ */

extern void GUI_Init(void);                /* 0x00025DE4 emWin */
extern void GUI_Exec1(void);               /* 0x00025EBC emWin */
extern void Gui_SetDefaultTheme(void);
extern void Gui_RemoteInit(void);
extern void Gui_ShowScreen(int screen, int arg);
extern void Gui_GoHome(void);
extern void Gui_KeyScan(void);
extern void Gui_Step(void);
extern void Gui_UpdateProgress(void);
extern void Gui_Draw(void);
extern void Settings_SaveIfDirty(void);    /* new in 2.x: called from GUI_Task */

extern void *g_ledTimer;                    /* Timer A unit driving the status LED */
extern volatile uint8_t  g_ledSolid;
extern volatile uint32_t g_startTicks;
extern volatile int8_t   g_screen;
extern volatile uint8_t  g_slaveBusy;
extern volatile int8_t   g_slaveUpdatePhase; /* SlaveUpd_t.phase, see comm/slave_update.c */

#define SCREEN_SLAVE_BUSY      10
#define SCREEN_SLAVE_UPDATING   8

static StaticTask_t startTcb;
static StackType_t  startStack[300];

typedef struct {
    TaskHandle_t adc, gui, user;
    StaticTask_t adcTcb, guiTcb, userTcb;
    StackType_t  adcStack[0x80];
    StackType_t  guiStack[600];
    StackType_t  userStack[200];
} AppTasks_t;
static AppTasks_t g_tasks;

static void User_Task(void *arg);
static void GUI_Task(void *arg);

/* 0x00021A58 */
static void App_CreateTasks(void)
{
    g_tasks.adc  = xTaskCreateStatic(ADC_Task,  "ADC Task",  0x80, NULL, 5,
                                     g_tasks.adcStack,  &g_tasks.adcTcb);
    g_tasks.gui  = xTaskCreateStatic(GUI_Task,  "GUI Task",  600,  NULL, 2,
                                     g_tasks.guiStack,  &g_tasks.guiTcb);
    g_tasks.user = xTaskCreateStatic(User_Task, "User Task", 200,  NULL, 4,
                                     g_tasks.userStack, &g_tasks.userTcb);
}

/* 0x00021AC6 */
static void StartTask(void *arg)
{
    (void)arg;
    Board_Init();
    App_CreateTasks();
    for (;;) {
        vTaskDelay(10);
        PcLink_Poll();
        g_startTicks++;
        if (g_ledSolid && Charger_NoneRunning() == 0) {
            TIMERA_SetCompareValue(g_ledTimer, 1, 1600);   /* status LED fully on */
            TIMERA_CompareCmd(g_ledTimer, 1, 1);
        } else {
            Led_Breathe();
        }
    }
}

/* 0x0002198C - PC serial link, slave communication and watchdog */
static void User_Task(void *arg)
{
    (void)arg;
    PcUart_Init(115200);
    for (;;) {
        vTaskDelay(2);
        PcUart_Poll();
        SlaveUpdate_Process(2);
        Wdt_Feed();
    }
}

/* 0x000219AC - emWin user interface */
static void GUI_Task(void *arg)
{
    (void)arg;
    GUI_Init();
    Gui_SetDefaultTheme();
    Gui_RemoteInit();
    Gui_ShowScreen(1, 0);
    for (;;) {
        Gui_KeyScan();
        Gui_Step();
        if (!g_slaveBusy) {
            if (g_screen == SCREEN_SLAVE_BUSY)
                Gui_GoHome();
            if (g_slaveUpdatePhase < 1) {
                if (g_screen == SCREEN_SLAVE_UPDATING)
                    Gui_GoHome();
            } else {
                if (g_screen != SCREEN_SLAVE_UPDATING)
                    Gui_ShowScreen(SCREEN_SLAVE_UPDATING, 0);
                Gui_UpdateProgress();
            }
        } else if (g_screen != SCREEN_SLAVE_BUSY) {
            Gui_ShowScreen(SCREEN_SLAVE_BUSY, 0);
        }
        Gui_Draw();
        GUI_Exec1();
        vTaskDelay(2);
        Settings_SaveIfDirty();
    }
}

/* 0x00021B12 */
int main(void)
{
    SystemClock_Init();
    xTaskCreateStatic(StartTask, "Start Task", 300, NULL, 1, startStack, &startTcb);
    vTaskStartScheduler();
    for (;;) { }
}
