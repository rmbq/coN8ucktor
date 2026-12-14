#!/usr/bin/env python3
"""Split a named Ghidra dump (DumpAll.java all.c) into module files by name.

Every function goes to the first module whose regular expression matches its
name. Compiler fragments named "<Owner>_frag_<addr>" follow their owner.
Usage: split_by_name.py {host|slave} ALL_C OUT_ROOT
"""
import re
import sys
from pathlib import Path

HOST_RULES = [
    (r"^(x|v|pv|prv|ux|ul|port|pxPort|traceTASK)|Task(Create|Delay|Suspend|Resume)|^vList|^uxList", "third_party/freertos/freertos.c"),
    (r"^(GUI|WM|LCD|GUIPROP|Drv)_|^GUI__|^WM__|^LCD__", "third_party/emwin/emwin.c"),
    (r"^(USBD|DCD|USB_OTG|USB)_", "usb/usb_device.c"),
    (r"^(PORT|PWC|SPI|TIMERA|TIMER0|CLK|SRAM|EFM|USART|DMA|ADC|DDL|NVIC)_|^enIrqRegistration|^IRQ\d+_Handler|^SystemInit$", "ddl/hc32f46x_ddl.c"),
    (r"^(__aeabi|__rt|__scatter|__decompress|__cpp|_printf|_sys|mem|str|sprintf|vsprintf|abs|absdiff|rand|exit|Read16|Read32)", "third_party/libc/libc.c"),
    (r"^(main|StartTask|StartTask_GetTicks|App_CreateTasks|User_Task|GUI_Task|SystemClock_Init|Board_Init)$", "app/main.c"),
    (r"^(ADC_Task|Adc_)", "app/adc.c"),
    (r"^(Slave|Channels_|ChainOut|Checksum32)", "app/slave_update.c"),
    (r"^(Pc|Link_|Boot_|Device_|UsbHid_)", "app/pc_link.c"),
    (r"^(Settings_|Option_|Calib)", "app/settings.c"),
    (r"^(Lcd_)", "drivers/lcd.c"),
    (r"^(Buzzer_|Backlight_|Led_|Board_|Key_|Wdt_|Out_)", "app/board.c"),
    (r"^(Charger_|Job_)", "app/charger_jobs.c"),
    (r"^(Ui_Show|Ui_.*Callback|Gui_|Ui_FmtCh|Ui_Go|Ui_Restore|Ui_Delete|Ui_Progress)", "app/ui_screens.c"),
    (r"^(Ui_|Text_)", "app/ui_main_screen.c"),
    (r"^(Detail_)", "app/ui_detail.c"),
    (r"^(Menu|List_|Value_|Unlock_|About_|Msg_|Crc16_)", "app/ui_menus.c"),
    (r"^(Lang_)", "app/language.c"),
    (r"^(GuiRemote_|Vin_)", "app/ui_screens.c"),
    (r"^(Filter_)", "app/adc.c"),
    (r"^(Rect_)", "third_party/emwin/emwin.c"),
    (r"^(Uart_)", "ddl/hc32f46x_ddl.c"),
    (r"^(queue_)", "third_party/freertos/freertos.c"),
    (r"^(Reset_Handler)", "startup/handlers.c"),
    (r"^(NMI|HardFault|MemManage|BusFault|UsageFault|SVC|DebugMon|PendSV|SysTick)_Handler", "startup/handlers.c"),
]

SLAVE_RULES = [
    (r"^(Channel|Charge_|Discharge_|Meter_)", "channel/channel.c"),
    (r"^(PowerStage_)", "channel/power_stage.c"),
    (r"^(Chem)", "channel/chemistry.c"),
    (r"^(Filter_)", "channel/filters.c"),
    (r"^(PowerHw_)", "power/power_hw.c"),
    (r"^(Adc_|AnalogMux|Ntc_)", "adc/adc.c"),
    (r"^(Calib|Settings_|Flash_|Eeprom)", "storage/storage.c"),
    (r"^(Led|Leds_|Board_|Out_|Wdt_|Safety_)", "board/board.c"),
    (r"^(SelfTest_)", "app/self_test.c"),
    (r"^(HostLink_|HostUart_|Link_|Boot_|Uart_Dma|Uart_Tx)", "app/host_link.c"),
    (r"^(main|SystemClock_Init|SysTick_Handler|delay1ms|App_InitChannels)$", "app/main.c"),
    (r"^(Bt_|Adt_|Tim3_|Uart_|Dma_|Gpio_|Sysctrl_|Vc_|Lvd_|I2c_|NVIC|EnableNvic|SysTick_Config|SystemCoreClockUpdate|DDL_|Flash_Irq)", "ddl/hc32f030_ddl.c"),
    (r"_IRQHandler$|_Handler$", "startup/handlers.c"),
    (r"^(__aeabi|__rt|__scatter|__decompress|_sys|mem|exit)", "third_party/libc/libc.c"),
]

HEADER = """/*
 * {path}
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/{tag}/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

"""


def main(tag, all_c, out_root):
    rules = [(re.compile(r), p) for r, p in (HOST_RULES if tag == "host" else SLAVE_RULES)]
    text = Path(all_c).read_text(encoding="utf-8", errors="replace")
    buckets = {}
    prev = "misc/misc.c"
    for part in re.split(r"(?m)^// ===== ", text)[1:]:
        name = part.split()[1]
        owner = re.sub(r"_frag_[0-9a-f]{8}(_[0-9a-f]{8})?$", "", name)
        if re.match(r"^(nop|lit|frag|assert)_[0-9a-f]{8}", name) or name.startswith(("FUN_", "thunk_FUN_")):
            dest = prev          # unowned fragment: keep with the preceding function
        else:
            dest = "misc/misc.c"
            probe = owner if owner != name else name
            for rx, path in rules:
                if rx.search(probe) or rx.search(probe + "_"):
                    dest = path
                    break
        prev = dest
        buckets.setdefault(dest, []).append("// ===== " + part.rstrip() + "\n\n")
    root = Path(out_root)
    for rel, funcs in sorted(buckets.items()):
        dst = root / rel
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_text(HEADER.format(path=rel, tag=tag) + "".join(funcs), encoding="utf-8")
        print(f"{rel}: {len(funcs)}")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], sys.argv[3])
