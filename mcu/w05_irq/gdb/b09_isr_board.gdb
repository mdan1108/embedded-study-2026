# Ban cho board that (OpenOCD + ST-Link), tao 31/12/2026. Chay "make ocd" truoc.
# Bai 09: gia lap mot lan nhan nut, dung trong ISR, xem trang thai CPU
target remote :3333
# Board that: chip dang chay san, reset ve lenh dau tien
monitor reset halt
maintenance flush register-cache
break main_irq.c:61
continue
printf "Truoc: ISER0=0x%08x IPR6=0x%02x g_irq_count=%u g_ms=%u\n", *(unsigned int*)0xE000E100, *(unsigned char*)0xE000E406, g_irq_count, g_ms
delete
# Dung o lenh dau tien cua ISR, truoc ca lenh push: SP tro dung vao khung 8 word CPU tu cat
break *EXTI0_IRQHandler
break App_ButtonNotification
set var g_sim_press = 1
continue
printf "Vao ISR: PC=0x%08x LR=0x%08x SP=0x%08x IPSR=%u\n", $pc, $lr, $sp, $xpsr & 0x1ff
printf "Khung ngat tai SP: R0 R1 R2 R3 R12 LR PC xPSR\n"
x/8xw $sp
printf "IABR0 (dang chay) = 0x%08x\n", *(unsigned int*)0xE000E300
continue
bt
finish
printf "Sau ISR: g_irq_count=%u g_press_count=%u g_last_press_ms=%u\n", g_irq_count, g_press_count, g_last_press_ms
