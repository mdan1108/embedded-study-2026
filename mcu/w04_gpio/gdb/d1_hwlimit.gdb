# Debug 1, bai 4: dat 8 hardware breakpoint (chip that chi co 6)
target remote :3333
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
