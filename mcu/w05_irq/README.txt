w05_irq: MCU W05 (Bai 08 clock + Bai 09 ngat EXTI/NVIC/SysTick + Mcu/Icu kieu MCAL)

1. Thu muc spl/ can 10 file cua STM32F10x Standard Peripheral Library V3.5.0
   (goi STSW-STM32054 tren st.com). 7 file giong W04, them 3 cap file moi:
     Libraries/CMSIS/CM3/CoreSupport/core_cm3.h
     Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x/stm32f10x.h
     Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x/system_stm32f10x.h
     Libraries/STM32F10x_StdPeriph_Driver/inc/  stm32f10x_gpio.h stm32f10x_rcc.h
                                                stm32f10x_exti.h stm32f10x_flash.h misc.h
     Libraries/STM32F10x_StdPeriph_Driver/src/  stm32f10x_gpio.c stm32f10x_rcc.c
                                                stm32f10x_exti.c stm32f10x_flash.c misc.c
   Chep vao spl/ (khong giu thu muc con). stm32f10x_conf.h da co o thu muc goc.
   Chi APP=spl can spl/; cac APP khac build duoc ngay.

2. Build (moi lan ra app.elf va app.hex, wokwi.toml tro vao hai file nay):
     make APP=clk    Bai 08: HSE + PLL 72 MHz, SysTick 1 ms, PA1 dao moi 1 ms
     make APP=irq    Bai 09: nut PA0 -> EXTI0 -> NVIC, chong doi 50 ms, WFI
     make APP=bug    Bai 09 co loi cai san: ISR quen xoa co PR
     make APP=spl    Bai 08 + 09 viet bang SPL
     make APP=prio   Phan mo rong: long ngat, PRIGROUP, BASEPRI
     make APP=irq EXTRA=-DNO_WFI     bo WFI de so sanh g_loops
     make QEMU=1 APP=...             build cho QEMU stm32vldiscovery (RAM 8K)
     make test       test tren may tinh: tinh clock, BRR UART, trinh tu ghi RCC

3. Chay:
   - Wokwi (VS Code): F1 > "Wokwi: Start Simulator". diagram.json co nut A0,
     logic analyzer D0 = PA1, D1 = PC13, D2 = PA0.
   - Renode: renode/press_test.resc (APP=irq, bug), renode/clock_test.resc (APP=clk).
     w05.resc gia lap RCC bang "sysbus Tag" vi Renode khong co RCC cho F103.
   - QEMU + GDB: xem cac file trong gdb/ (b08_clock, b09_isr, ext_prio).

4. MISRA:
   cppcheck --enable=style --addon=misra.json --suppressions-list=misra_supp.txt -Imcal -I. mcal/Mcu.c mcal/Mcu_Calc.c mcal/Icu.c mcal/Icu_Cfg.c main_irq.c
