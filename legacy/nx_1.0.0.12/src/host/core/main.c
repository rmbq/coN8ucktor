/*
 * main.c - host (NXHOST) start-up path and FreeRTOS task bodies.
 *
 * Hand-reconstructed from Ghidra output of the decrypted host image.
 * Addresses in comments are the original function entry points; every
 * function named here is also named in generated/ and analysis/host/names_all.tsv.
 *
 * Boot chain: Reset_Handler (0x08030130) -> SystemInit (0x08021DB4)
 *             -> __main (Keil scatter-load, 0x080301E0) -> main (0x0801E502)
 */
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "stm32f10x.h"

/* ---- functions implemented elsewhere (see generated/) -------------------- */
extern void     Board_Init(void);                 /* 0x08021780 */
extern void     Board_DetectModel(void);          /* 0x08021D32 */
extern void     PcLink_Poll(void);                /* 0x0801AD94 */
extern void     Led_Breathe(void);                /* 0x080196A0 */
extern int      Charger_NoneRunning(void);        /* 0x0800CE8A */
extern void     PcUart_PollRx(void);              /* 0x0801B272: USART1 PC serial link */
extern void     SlaveUpdate_Process(int elapsed_ms); /* 0x08011EFA, see comm/ */
extern void     IWDG_ReloadCounter(void);         /* 0x080231F6 */
extern void     ADC_Task(void *arg);              /* 0x0802355A, see adc/ */

extern void     GUI_Init(void);                   /* 0x0801976C emWin */
extern void     GUI_Exec1(void);                  /* 0x08019844 emWin */
extern void     Gui_SetDefaultTheme(void);        /* 0x08019828 */
extern void     Gui_RemoteInit(void);             /* 0x0800F50C */
extern void     Gui_ShowScreen(int screen, int arg);   /* 0x0800F152 */
extern void     Gui_GoHome(void);                      /* 0x0800FEAA */
extern void     Gui_KeyScan(void);                     /* 0x0800F276 */
extern void     Gui_Step(void);                        /* 0x0800F52C */
extern void     Gui_UpdateProgress(void);              /* 0x0800F318 */
extern void     Gui_Draw(void);                        /* 0x0800F168 */

/* ---- RAM objects (addresses from literal pools) -------------------------- */
extern volatile uint8_t  g_ledSolid;          /* 0x200007D5 */
extern volatile int8_t   g_screen;            /* 0x200008E0 current screen id */
extern volatile uint8_t  g_slaveBusy;         /* 0x2000B65A */
extern volatile int8_t   g_slaveUpdateCount;  /* 0x20000CFC = SlaveUpd_t.phase (comm/slave_update.c) */

#define SCREEN_SLAVE_BUSY      10  /* shown while g_slaveBusy is set          */
#define SCREEN_SLAVE_UPDATING   8  /* shown while slave images are flashed    */

/* ---- static task memory (configSUPPORT_STATIC_ALLOCATION = 1) ------------ */
static StaticTask_t startTcb;                 /* 0x200093E8 */
static StackType_t  startStack[300];          /* 0x200093E8 + 0x54 */

typedef struct {                              /* 0x20007800 */
    TaskHandle_t  adc, gui, user;             /* +0x00, +0x04, +0x08 */
    StaticTask_t  adcTcb;                     /* +0x0C */
    StaticTask_t  guiTcb;                     /* +0x60 */
    StaticTask_t  userTcb;                    /* +0xB4 */
    StackType_t   adcStack[300];              /* +0x108 */
    StackType_t   guiStack[600];              /* +0x5B8 */
    StackType_t   userStack[200];             /* +0xF18 */
} AppTasks_t;
static AppTasks_t g_tasks;

static void User_Task(void *arg);
static void GUI_Task(void *arg);

/* 0x080217CE */
static void App_CreateTasks(void)
{
    /* Priorities above configMAX_PRIORITIES-1 (= 9) are clamped by the kernel. */
    g_tasks.adc  = xTaskCreateStatic(ADC_Task,  "ADC Task",  300, NULL, 11,
                                     g_tasks.adcStack,  &g_tasks.adcTcb);
    g_tasks.user = xTaskCreateStatic(User_Task, "User Task", 200, NULL, 10,
                                     g_tasks.userStack, &g_tasks.userTcb);
    g_tasks.gui  = xTaskCreateStatic(GUI_Task,  "GUI Task",  600, NULL, 4,
                                     g_tasks.guiStack,  &g_tasks.guiTcb);
}

/* 0x0801E4B0 */
static void StartTask(void *arg)
{
    (void)arg;
    Board_Init();
    App_CreateTasks();
    vTaskDelay(500);
    Board_DetectModel();

    for (;;) {
        vTaskDelay(10);
        PcLink_Poll();
        if (g_ledSolid && Charger_NoneRunning() == 0)
            TIM_SetCompare2(TIM4, 1600);   /* 0x0801BF04: status LED fully on */
        else
            Led_Breathe();
    }
}

/* 0x080217B6 - PC serial link, slave communication and watchdog */
static void User_Task(void *arg)
{
    (void)arg;
    for (;;) {
        vTaskDelay(2);
        PcUart_PollRx();             /* drain USART1 RX DMA ring (PC)     */
        SlaveUpdate_Process(2);      /* poll/flash slaves, 2 ms per step  */
        IWDG_ReloadCounter();
    }
}

/* 0x0800F3AE - emWin user interface */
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
            if (g_slaveUpdateCount < 1) {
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
    }
}

/* 0x0801E502 */
int main(void)
{
    SystemInit();
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);   /* 0x300 */
    xTaskCreateStatic(StartTask, "Start Task", 300, NULL, 3, startStack, &startTcb);
    vTaskStartScheduler();
    for (;;) { }
}
