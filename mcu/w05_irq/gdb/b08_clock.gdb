# Bai 08: doc ket qua cau hinh clock bang GDB
target remote :3333
break main_clk.c:44
continue
printf "g_clock_ok = %d (1 = PLL 72 MHz, 0 = van HSI)\n", g_clock_ok
printf "g_mcu_hse_wait = %u vong cho HSERDY\n", g_mcu_hse_wait
print g_clk
printf "RCC_CR   = 0x%08x\n", *(unsigned int *)0x40021000
printf "RCC_CFGR = 0x%08x\n", *(unsigned int *)0x40021004
printf "FLASH_ACR= 0x%08x\n", *(unsigned int *)0x40022000
next
printf "SysTick LOAD = %u\n", *(unsigned int *)0xE000E014
