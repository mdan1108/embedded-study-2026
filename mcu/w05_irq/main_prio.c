/* Phan mo rong W05: uu tien ngat, ngat long nhau, nhom uu tien (PRIGROUP), BASEPRI.
 * Ba "ngat phan mem" A, B, C muon so IRQ 28, 29, 30 (TIM2, TIM3, TIM4; timer khong chay).
 * Ghi so IRQ vao NVIC_STIR la kich ngat do, nen chay duoc tren moi mo phong co NVIC. */
#include <stdint.h>
#include "Nvic_Reg.h"

#define IRQ_A  28U
#define IRQ_B  29U
#define IRQ_C  30U
#define TRACE_LEN 64U

volatile uint8  g_test;              /* bai thu dang chay: 1..4 */
volatile char   g_ev[TRACE_LEN];     /* chuoi su kien, vi du "A+B+B-A-" */
volatile uint32 g_lr[TRACE_LEN];     /* LR luc vao handler (gia tri EXC_RETURN) */
volatile uint32 g_sp[TRACE_LEN];     /* SP luc vao handler */
volatile uint32 g_n;
volatile uint8  g_done;

static void log_ev(char who, char what, uint32 lr, uint32 sp)
{
    if (g_n < (TRACE_LEN - 1U)) {
        g_ev[g_n] = who;
        g_lr[g_n] = lr;
        g_sp[g_n] = sp;
        g_n++;
        g_ev[g_n] = what;
        g_lr[g_n] = 0U;
        g_sp[g_n] = 0U;
        g_n++;
    }
}

static void pend(uint32 irq)
{
    NVIC_STIR = irq;                          /* kich ngat bang phan mem */
    __asm volatile ("dsb\n\tisb" ::: "memory"); /* cho lenh ghi co hieu luc ngay */
}

#define GET_LR(v)  __asm volatile ("mov %0, lr" : "=r" (v))
#define GET_SP(v)  __asm volatile ("mov %0, sp" : "=r" (v))

void TIM2_IRQHandler(void)       /* A */
{
    uint32 lr, sp;
    GET_LR(lr);
    GET_SP(sp);
    log_ev('A', '+', lr, sp);
    if ((g_test == 1U) || (g_test == 3U)) {
        pend((g_test == 1U) ? IRQ_B : IRQ_C);   /* thu 1: B cao hon; thu 3: C cung nhom */
    }
    log_ev('A', '-', 0U, 0U);
}

void TIM3_IRQHandler(void)       /* B */
{
    uint32 lr, sp;
    GET_LR(lr);
    GET_SP(sp);
    log_ev('B', '+', lr, sp);
    if (g_test == 2U) {
        pend(IRQ_A);                        /* A thap hon: phai doi B xong */
    }
    log_ev('B', '-', 0U, 0U);
}

void TIM4_IRQHandler(void)       /* C */
{
    uint32 lr, sp;
    GET_LR(lr);
    GET_SP(sp);
    log_ev('C', '+', lr, sp);
    log_ev('C', '-', 0U, 0U);
}

static void set_prio(uint32 irq, uint8 p)
{
    NVIC_IPR_B(irq) = p;
    NVIC_ISER(irq >> 5U) = 1U << (irq & 31U);
}

static void set_prigroup(uint32 g)
{
    /* AIRCR can khoa 0x05FA o 16 bit cao moi cho ghi */
    SCB_AIRCR = (0x05FAU << 16) | ((g & 7U) << 8);
}

static void mark(char c)
{
    log_ev('|', c, 0U, 0U);                   /* danh dau ranh gioi giua cac bai thu */
}

int main(void)
{
    uint32 key;

    /* Thu 1: A (0xC0, thap) dang chay thi kich B (0x40, cao) -> B chen ngang A */
    set_prigroup(0U);
    set_prio(IRQ_A, 0xC0U);
    set_prio(IRQ_B, 0x40U);
    set_prio(IRQ_C, 0xA0U);
    g_test = 1U;  mark('1');  pend(IRQ_A);

    /* Thu 2: B (cao) dang chay thi kich A (thap) -> A phai doi */
    g_test = 2U;  mark('2');  pend(IRQ_B);

    /* Thu 3: PRIGROUP = 5: chi 2 bit cao la "nhom" (preempt), 2 bit sau la sub.
     * A = 0x80 (nhom 2, sub 0), C = 0xA0 (nhom 2, sub 2): cung nhom, khong chen nhau */
    set_prigroup(5U);
    set_prio(IRQ_A, 0x80U);
    g_test = 3U;  mark('3');  pend(IRQ_A);
    /* 3b: ca hai cung cho, nhom bang nhau -> sub nho hon chay truoc (A), du C kich truoc */
    g_test = 0U;  mark('b');
    key = 0U;
    __asm volatile ("cpsid i" ::: "memory");
    pend(IRQ_C);
    pend(IRQ_A);
    __asm volatile ("cpsie i" ::: "memory");

    /* Thu 4: BASEPRI = 0x80 chan moi ngat co uu tien 0x80..0xFF; 0x40 van vao */
    set_prigroup(0U);
    set_prio(IRQ_A, 0xC0U);
    g_test = 4U;  mark('4');
    __asm volatile ("msr basepri, %0" :: "r" (0x80U) : "memory");
    pend(IRQ_A);                              /* bi chan: chua chay */
    pend(IRQ_B);                              /* duoc vao */
    log_ev('M', 'x', 0U, 0U);                 /* main van dang chay, A van cho */
    __asm volatile ("msr basepri, %0" :: "r" (key) : "memory");   /* mo lai: A chay ngay */

    g_done = 1U;
    for (;;) { }
}
