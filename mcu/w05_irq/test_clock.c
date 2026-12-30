/* Thu driver Mcu tren may tinh: gcc ... -DHOST_TEST (xem Makefile, make test) */
#include <stdio.h>
#include "Mcu.h"
#include "Mcu_Reg.h"

uint32 g_fake_rcc[10];
uint32 g_fake_flash_acr;

static int fails = 0, total = 0;
#define CHECK(c) do { total++; if (!(c)) { fails++; printf("SAI dong %d: %s\n", __LINE__, #c); } } while (0)

int main(void)
{
    Mcu_FreqType f;

    /* 1. Sau reset: CFGR = 0, chay HSI 8 MHz */
    Mcu_CalcFreq(0x00000000U, &f);
    CHECK(f.Sysclk == 8000000U && f.Hclk == 8000000U && f.Pclk1 == 8000000U && f.TimClk1 == 8000000U);

    /* 2. Cau hinh 72 MHz chuan: SWS=PLL, PLLSRC=HSE, x9, APB1 /2 */
    Mcu_CalcFreq(0x001D040AU, &f);
    CHECK(f.Sysclk == 72000000U);
    CHECK(f.Hclk == 72000000U);
    CHECK(f.Pclk1 == 36000000U);
    CHECK(f.Pclk2 == 72000000U);
    CHECK(f.TimClk1 == 72000000U);      /* APB1 chia 2 nen timer duoc nhan 2 */
    CHECK(f.TimClk2 == 72000000U);
    printf("72 MHz: SYSCLK %lu HCLK %lu PCLK1 %lu PCLK2 %lu TIM2-4 %lu TIM1 %lu\n",
           (unsigned long)f.Sysclk, (unsigned long)f.Hclk, (unsigned long)f.Pclk1,
           (unsigned long)f.Pclk2, (unsigned long)f.TimClk1, (unsigned long)f.TimClk2);

    /* 3. PLL lay HSI/2 x16 = 64 MHz (khong can thach anh) */
    Mcu_CalcFreq((2U << 2) | (14U << 18) | (4U << 8), &f);
    CHECK(f.Sysclk == 64000000U && f.Pclk1 == 32000000U && f.TimClk1 == 64000000U);

    /* 4. Loi prescaler: AHB /2 (HPRE=1000) ma nguoi viet tuong van 72 MHz */
    Mcu_CalcFreq(0x001D048AU, &f);
    CHECK(f.Hclk == 36000000U && f.Pclk1 == 18000000U && f.TimClk1 == 36000000U);

    /* 5. UART: BRR tinh theo clock nao? */
    CHECK(Mcu_UartBrr(72000000U, 115200U) == 625U);   /* USART1 tren APB2 */
    CHECK(Mcu_UartBrr(36000000U, 115200U) == 313U);   /* USART2 tren APB1 */
    printf("BRR 115200: USART1 (72 MHz) %lu = 0x%lX, USART2 (36 MHz) %lu = 0x%lX\n",
           (unsigned long)Mcu_UartBrr(72000000U, 115200U), (unsigned long)Mcu_UartBrr(72000000U, 115200U),
           (unsigned long)Mcu_UartBrr(36000000U, 115200U), (unsigned long)Mcu_UartBrr(36000000U, 115200U));
    printf("Neu USART2 dung nham BRR 625: baud thuc = %lu\n", (unsigned long)(36000000UL / 625UL));
    CHECK(36000000UL / 625UL == 57600UL);

    /* 6. Trinh tu Mcu_InitClock voi thanh ghi gia: dat san cac co "ready" */
    g_fake_rcc[0] = RCC_CR_HSERDY | RCC_CR_PLLRDY;
    g_fake_rcc[1] = 0x8U;                      /* SWS bao PLL (phan cung that tu dat) */
    CHECK(Mcu_InitClock(MCU_CLOCK_HSE_PLL_72MHZ) == E_OK);
    CHECK(Mcu_GetPllStatus() == MCU_PLL_LOCKED);
    CHECK(Mcu_DistributePllClock() == E_OK);
    CHECK(g_fake_flash_acr == 0x12U);
    CHECK(g_fake_rcc[1] == 0x001D040AU);
    printf("Sau Mcu_InitClock: RCC_CR 0x%08lX RCC_CFGR 0x%08lX FLASH_ACR 0x%02lX\n",
           (unsigned long)g_fake_rcc[0], (unsigned long)g_fake_rcc[1], (unsigned long)g_fake_flash_acr);

    /* 7. Thach anh khong len: HSERDY = 0 mai -> tra E_NOT_OK, tat HSEON, khong dong vao CFGR */
    g_fake_rcc[0] = 0U;
    g_fake_rcc[1] = 0U;
    CHECK(Mcu_InitClock(MCU_CLOCK_HSE_PLL_72MHZ) == E_NOT_OK);
    CHECK((g_fake_rcc[0] & RCC_CR_HSEON) == 0U);
    CHECK(g_fake_rcc[1] == 0U);
    CHECK(g_mcu_hse_wait == 0x500U);
    CHECK(Mcu_GetPllStatus() == MCU_PLL_STATUS_UNDEFINED);

    if (fails == 0) {
        printf("Tat ca %d phep thu deu dung\n", total);
    } else {
        printf("%d / %d phep thu sai\n", fails, total);
    }
    return fails;
}
