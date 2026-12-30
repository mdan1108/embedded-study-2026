#ifndef IRQ_UTIL_H
#define IRQ_UTIL_H
#include <stdint.h>

/* Vung gang (critical section): cat moi ngat co the cau hinh duoc, roi tra lai nhu cu.
 * Luu PRIMASK de goi long nhau van dung. */
static inline uint32_t irq_save(void)
{
    uint32_t primask;
    __asm volatile ("mrs %0, primask\n\tcpsid i" : "=r" (primask) : : "memory");
    return primask;
}

static inline void irq_restore(uint32_t primask)
{
    __asm volatile ("msr primask, %0" : : "r" (primask) : "memory");
}

/* Ngu cho den khi co ngat (Wait For Interrupt) */
static inline void cpu_wfi(void)
{
    __asm volatile ("wfi");
}

#endif
