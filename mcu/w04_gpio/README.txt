w04_gpio: MCU W04 (Bai 06-07 + Port/Dio kieu MCAL + Debug 1)

1. Thu muc spl/ can 7 file cua STM32F10x Standard Peripheral Library V3.5.0
   (tai goi STSW-STM32054 tren st.com, can tai khoan mien phi):
     Libraries/CMSIS/CM3/CoreSupport/core_cm3.h
     Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x/stm32f10x.h
     Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x/system_stm32f10x.h
     Libraries/STM32F10x_StdPeriph_Driver/inc/stm32f10x_gpio.h
     Libraries/STM32F10x_StdPeriph_Driver/inc/stm32f10x_rcc.h
     Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_gpio.c
     Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_rcc.c
   Chep 7 file nay vao spl/ (khong giu thu muc con).
   File stm32f10x_conf.h ban rut gon da co san o thu muc goc.

2. Build:  make APP=reg   (Bai 06, chi thanh ghi)
           make APP=spl   (Bai 07, SPL + chong doi)
           make APP=mcal  (Port va Dio kieu AUTOSAR MCAL)
           make APP=bug   (Debug 1: chuong trinh co bug cai san)
   Moi lan deu ra app.elf va app.hex; wokwi.toml tro vao hai file nay.

3. Chong doi tren may tinh:
   gcc -std=c99 -Wall -Wextra -Wconversion test_debounce.c debounce.c -o t && ./t

4. MISRA:
   cppcheck --enable=style --addon=misra.json --suppressions-list=misra_supp.txt -Imcal -I. mcal/Port.c mcal/Port_Cfg.c mcal/Dio.c main_mcal.c

5. Debug 1: cac file lenh GDB trong gdb/ (d1_cond, d1_commands, d1_regs, d1_hwlimit
   dung APP=spl; d1_bug va d1_tools dung APP=bug). Chay Wokwi truoc, roi:
     arm-none-eabi-gdb -x gdb/d1_cond.gdb app.elf
   gdb/gdb_tools.gdb: cac lenh tu dinh nghia cpu, stk, gpio, rcc.
