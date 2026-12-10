#include <stdint.h>

extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;
int main(void);

void Reset_Handler(void);
void Default_Handler(void);

void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));

__attribute__((section(".isr_vector"), used))
const uint32_t vector_table[16] = {
    (uint32_t)&_estack,             /* ô 0: giá trị đầu của SP */
    (uint32_t)&Reset_Handler,       /* ô 1: hàm chạy đầu tiên */
    (uint32_t)&NMI_Handler,
    (uint32_t)&HardFault_Handler,
    (uint32_t)&MemManage_Handler,
    (uint32_t)&BusFault_Handler,
    (uint32_t)&UsageFault_Handler,
    0, 0, 0, 0,                     /* ô 7 đến 10: để trống */
    (uint32_t)&SVC_Handler,
    (uint32_t)&DebugMon_Handler,
    0,                              /* ô 13: để trống */
    (uint32_t)&PendSV_Handler,
    (uint32_t)&SysTick_Handler,
};

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {              /* chép .data từ Flash sang RAM */
        *dst++ = *src++;
    }
    for (dst = &_sbss; dst < &_ebss; ) { /* xóa .bss về 0 */
        *dst++ = 0;
    }
    main();                              /* gọi chương trình chính */
    for (;;) { }
}

void Default_Handler(void)
{
    for (;;) { }
}
