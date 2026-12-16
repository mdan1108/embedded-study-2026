#include <stdint.h>

#define SCB_CFSR  (*(volatile uint32_t *)0xE000ED28U)  /* lý do lỗi chi tiết */
#define SCB_HFSR  (*(volatile uint32_t *)0xE000ED2CU)  /* lý do HardFault */
#define SCB_MMFAR (*(volatile uint32_t *)0xE000ED34U)  /* địa chỉ lỗi MemManage */
#define SCB_BFAR  (*(volatile uint32_t *)0xE000ED38U)  /* địa chỉ lỗi BusFault */

struct fault_info {
    uint32_t r0, r1, r2, r3, r12;
    uint32_t lr;     /* LR của code bị lỗi */
    uint32_t pc;     /* lệnh gây lỗi (hoặc lệnh ngay sau với lỗi không chính xác) */
    uint32_t xpsr;
    uint32_t cfsr, hfsr, mmfar, bfar;
    uint32_t exc_return;  /* LR lúc vào handler: 0xFFFFFFF9 = dùng MSP */
};

volatile struct fault_info g_fault;

void HardFault_C(uint32_t *frame, uint32_t exc_return)
{
    g_fault.r0   = frame[0];
    g_fault.r1   = frame[1];
    g_fault.r2   = frame[2];
    g_fault.r3   = frame[3];
    g_fault.r12  = frame[4];
    g_fault.lr   = frame[5];
    g_fault.pc   = frame[6];
    g_fault.xpsr = frame[7];
    g_fault.cfsr  = SCB_CFSR;
    g_fault.hfsr  = SCB_HFSR;
    g_fault.mmfar = SCB_MMFAR;
    g_fault.bfar  = SCB_BFAR;
    g_fault.exc_return = exc_return;
    for (;;) {                 /* dừng ở đây, mở GDB để đọc g_fault */
    }
}

/* Handler "trần": không có prologue, để SP còn nguyên lúc CPU vừa cất khung */
__attribute__((naked)) void HardFault_Handler(void)
{
    __asm volatile (
        "tst lr, #4      \n"   /* bit 2 của EXC_RETURN: 0 = MSP, 1 = PSP */
        "ite eq          \n"
        "mrseq r0, msp   \n"
        "mrsne r0, psp   \n"
        "mov r1, lr      \n"
        "b HardFault_C   \n"
    );
}
