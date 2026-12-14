#!/usr/bin/env python3
"""Legacy (NXHOST 1.0.0.12 address map, see legacy/nx_1.0.0.12).
Split a Ghidra all.c dump (from DumpAll.java) into per-module C files.

The module map is an ordered list of (start_address, relative_path). Every
function whose entry address is >= start and < next start goes into that file.
Module boundaries were derived from StdPeriph assert strings, peripheral base
addresses, emWin/FreeRTOS call patterns and string pools (see src/README.md).
"""
import re
import sys
from pathlib import Path

HOST_MAP = [
    (0x08004000, "generated/app/ui_main_screen.c"),
    (0x0800f3ae, "generated/app/gui_task_jobs.c"),
    (0x08010370, "generated/app/ui_boot.c"),
    (0x08010f00, "generated/drivers/lcd.c"),
    (0x080113e4, "generated/third_party/emwin/wm_default.c"),
    (0x0801155c, "generated/third_party/libc/libc.c"),
    (0x080118c2, "generated/app/slave_update.c"),
    (0x080121ac, "generated/drivers/buzzer.c"),
    (0x08012460, "generated/third_party/emwin/gui_color_font.c"),
    (0x080124b0, "generated/app/pc_commands.c"),
    (0x08012a10, "generated/app/language.c"),
    (0x08012aa4, "generated/app/settings_menu.c"),
    (0x080135b0, "generated/third_party/libc/memset.c"),
    (0x080135ea, "generated/third_party/emwin/gui_api.c"),
    (0x08013d08, "generated/third_party/emwin/gui_core.c"),
    (0x08013f2c, "generated/app/ui_screens.c"),
    (0x08018e00, "generated/app/keys.c"),
    (0x08018f9c, "generated/third_party/freertos/tasks.c"),
    (0x08019518, "generated/app/board_io.c"),
    (0x08019980, "generated/third_party/freertos/port.c"),
    (0x08019a48, "generated/third_party/emwin/wm_core.c"),
    (0x08019e14, "generated/stdperiph/stm32f10x_rcc.c"),
    (0x0801a0d4, "generated/stdperiph/stm32f10x_spi.c"),
    (0x0801a348, "generated/stdperiph/stm32f10x_gpio.c"),
    (0x0801a830, "generated/third_party/emwin/wm_api.c"),
    (0x0801ac50, "generated/app/pc_link_usb.c"),
    (0x0801af78, "generated/drivers/uart_links.c"),
    (0x0801b2f4, "generated/app/settings.c"),
    (0x0801b524, "generated/stdperiph/stm32f10x_tim.c"),
    (0x0801c030, "generated/third_party/emwin/lcd_api.c"),
    (0x0801c218, "generated/stdperiph/stm32f10x_pwr.c"),
    (0x0801c2c0, "generated/stdperiph/stm32f10x_bkp.c"),
    (0x0801c4a0, "generated/app/settings_flash.c"),
    (0x0801c638, "generated/third_party/emwin/gui_draw.c"),
    (0x0801e1a8, "generated/app/menu_factory.c"),
    (0x0801e2a0, "generated/third_party/libc/libc2.c"),
    (0x0801e420, "generated/third_party/freertos/list.c"),
    (0x0801e4b0, "generated/app/main.c"),
    (0x0801e558, "generated/third_party/emwin/gui_x_config.c"),
    (0x0801ec68, "generated/third_party/freertos/port_handlers.c"),
    (0x0801ecf0, "generated/third_party/emwin/gui_timer_wm.c"),
    (0x0801f3dc, "generated/usb/usb_hw_config.c"),
    (0x0801f544, "generated/usb/usb_regs.c"),
    (0x0801f7e4, "generated/stdperiph/stm32f10x_dma.c"),
    (0x0801fc78, "generated/stdperiph/stm32f10x_usart.c"),
    (0x0801ff80, "generated/app/pc_uart.c"),
    (0x08020128, "generated/storage/flash_store.c"),
    (0x08020384, "generated/third_party/emwin/gui_clip.c"),
    (0x080204d4, "generated/stdperiph/stm32f10x_flash.c"),
    (0x08020650, "generated/third_party/emwin/gui_draw2.c"),
    (0x08021748, "generated/third_party/libc/rt_static.c"),
    (0x0802174c, "generated/app/board_init.c"),
    (0x080218a6, "generated/app/model_detect.c"),
    (0x08021db4, "generated/cmsis/system_stm32f10x.c"),
    (0x08021f14, "generated/stdperiph/misc.c"),
    (0x08022000, "generated/third_party/emwin/gui_alloc.c"),
    (0x08022894, "generated/stdperiph/stm32f10x_exti.c"),
    (0x08022a04, "generated/usb/usb_mem.c"),
    (0x08022a4c, "generated/storage/eeprom_emul.c"),
    (0x08022bd8, "generated/stdperiph/stm32f10x_crc.c"),
    (0x08022bf8, "generated/third_party/libc/rt_memset.c"),
    (0x08022c60, "generated/third_party/emwin/gui_alloc2.c"),
    (0x08023194, "generated/stdperiph/stm32f10x_iwdg.c"),
    (0x08023220, "generated/app/adc_app.c"),
    (0x08023604, "generated/stdperiph/stm32f10x_dac.c"),
    (0x0802386c, "generated/third_party/emwin/gui_layers.c"),
    (0x08023ea0, "generated/third_party/libc/memmove.c"),
    (0x08023f18, "generated/storage/eeprom_emul_pages.c"),
    (0x08024444, "generated/stdperiph/stm32f10x_adc.c"),
    (0x080248a8, "generated/third_party/freertos/queue.c"),
    (0x08024c60, "generated/usb/usb_core.c"),
    (0x08029910, "generated/third_party/emwin/gui_memdev.c"),
    (0x0802a9d0, "generated/third_party/emwin/guidrv_lcd.c"),
    (0x0802bac4, "generated/third_party/emwin/gui_bitmap.c"),
    (0x0802c466, "generated/usb/usb_pwr.c"),
    (0x0802c988, "generated/third_party/emwin/wm_move.c"),
    (0x0802ccf8, "generated/usb/usb_int.c"),
    (0x0802ce9c, "generated/third_party/emwin/wm_move2.c"),
    (0x0802d694, "generated/usb/usb_istr.c"),
    (0x0802d7d4, "generated/third_party/emwin/gui_font.c"),
    (0x0802e470, "generated/startup/default_handlers.c"),
    (0x0802e550, "generated/third_party/emwin/gui_font2.c"),
    (0x0802fa5c, "generated/startup/keil_zeroinit.c"),
    (0x0802fa9c, "generated/third_party/emwin/gui_misc.c"),
    (0x0802fc98, "generated/usb/usb_endp.c"),
    (0x0802fd00, "generated/third_party/emwin/wm_misc.c"),
    (0x0802fe30, "generated/startup/keil_runtime.c"),
    (0x0802ff84, "generated/startup/startup_tail.c"),
]

SLAVE_MAP = [
    (0x08002800, "generated/channel/channel.c"),
    (0x08003e6c, "generated/channel/power_stage.c"),
    (0x08003f4c, "generated/channel/chemistry.c"),
    (0x08004104, "generated/channel/filters.c"),
    (0x08004218, "generated/third_party/libc/memcpy.c"),
    (0x08004290, "generated/power/power_hw.c"),
    (0x080058f8, "generated/adc/adc.c"),
    (0x08005bc0, "generated/storage/settings_store.c"),
    (0x08005e4c, "generated/board/board_gpio.c"),
    (0x080062f4, "generated/board/leds.c"),
    (0x080066c0, "generated/channel/channel_group.c"),
    (0x08006c34, "generated/third_party/libc/memcmp.c"),
    (0x08006c98, "generated/gd32f3x0/gd32f3x0_gpio.c"),
    (0x08006d9c, "generated/gd32f3x0/gd32f3x0_timer.c"),
    (0x08007254, "generated/gd32f3x0/gd32f3x0_rcu.c"),
    (0x080075e0, "generated/gd32f3x0/gd32f3x0_dma.c"),
    (0x08007744, "generated/gd32f3x0/gd32f3x0_misc.c"),
    (0x080077d8, "generated/gd32f3x0/gd32f3x0_adc.c"),
    (0x08007a18, "generated/third_party/libc/aeabi_div.c"),
    (0x08007b4c, "generated/board/ntc.c"),
    (0x08007bf4, "generated/app/self_test.c"),
    (0x080088c4, "generated/storage/eeprom_emul.c"),
    (0x08008a98, "generated/gd32f3x0/gd32f3x0_crc.c"),
    (0x08008ac0, "generated/storage/calibration.c"),
    (0x08008c58, "generated/storage/eeprom_emul_pages.c"),
    (0x080091b8, "generated/storage/flash.c"),
    (0x08009258, "generated/gd32f3x0/gd32f3x0_fmc.c"),
    (0x08009366, "generated/app/host_link.c"),
    (0x08009aa4, "generated/gd32f3x0/gd32f3x0_usart.c"),
    (0x08009b90, "generated/app/host_uart.c"),
    (0x08009c28, "generated/app/main.c"),
    (0x08009dbc, "generated/gd32f3x0/gd32f3x0_fwdgt.c"),
    (0x08009e28, "generated/cmsis/system_gd32f3x0.c"),
    (0x08009ee8, "generated/startup/keil_runtime.c"),
    (0x0800a064, "generated/startup/handlers.c"),
]

HEADER = """/*
 * {path}
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/{tag}/functions.tsv.
 * Address range: 0x{lo:08x} .. 0x{hi:08x}
 */
#include "ghidra_types.h"

"""


def main(tag, all_c, out_root):
    mod = HOST_MAP if tag == "host" else SLAVE_MAP
    text = Path(all_c).read_text(encoding="utf-8", errors="replace")
    parts = re.split(r"(?m)^// ===== ", text)[1:]
    buckets = {}
    for p in parts:
        addr = int(p.split()[0], 16)
        idx = max(i for i, (s, _) in enumerate(mod) if s <= addr) if addr >= mod[0][0] else 0
        buckets.setdefault(idx, []).append("// ===== " + p.rstrip() + "\n\n")
    out_root = Path(out_root)
    for idx, funcs in sorted(buckets.items()):
        lo, rel = mod[idx]
        hi = mod[idx + 1][0] if idx + 1 < len(mod) else 0xFFFFFFFF
        dst = out_root / rel
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_text(HEADER.format(path=rel, tag=tag, lo=lo, hi=hi) + "".join(funcs), encoding="utf-8")
        print(f"{rel}: {len(funcs)} functions")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], sys.argv[3])
