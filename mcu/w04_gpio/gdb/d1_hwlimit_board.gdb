# Ban cho board that (OpenOCD + ST-Link), tao 31/12/2026. Chay "make ocd" truoc.
# Debug 1, bai 4: dat 8 hardware breakpoint (chip that chi co 6)
target remote :3333
# Board that: chip dang chay san, reset ve lenh dau tien
monitor reset halt
maintenance flush register-cache
hbreak main
hbreak debounce_update
hbreak debounce_init
hbreak gpio_setup
hbreak GPIO_Init
hbreak RCC_APB2PeriphClockCmd
hbreak GPIO_SetBits
hbreak SysTick_Handler
continue
info breakpoints
