#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

uint32_t bit_set(uint32_t x, unsigned n);
uint32_t bit_clear(uint32_t x, unsigned n);
uint32_t bit_toggle(uint32_t x, unsigned n);
bool     bit_read(uint32_t x, unsigned n);
unsigned count_ones(uint32_t x);
bool     is_power_of_two(uint32_t x);
uint8_t  reverse_bits(uint8_t b);
uint32_t field_write(uint32_t reg, unsigned pos, unsigned len, uint32_t val);
uint32_t swap_bytes(uint32_t x);

static int fails = 0;
#define CHECK(expr) do { if (!(expr)) { printf("SAI: %s (dong %d)\n", #expr, __LINE__); fails++; } } while (0)

int main(void)
{
    CHECK(bit_set(0x00, 3) == 0x08);
    CHECK(bit_set(0x00, 31) == 0x80000000UL);
    CHECK(bit_clear(0xFF, 0) == 0xFE);
    CHECK(bit_toggle(0x0F, 4) == 0x1F);
    CHECK(bit_toggle(0x1F, 4) == 0x0F);
    CHECK(bit_read(0x2000, 13) == true);
    CHECK(bit_read(0x2000, 12) == false);

    CHECK(count_ones(0) == 0);
    CHECK(count_ones(0xF0) == 4);
    CHECK(count_ones(0xFFFFFFFFUL) == 32);

    CHECK(is_power_of_two(0) == false);
    CHECK(is_power_of_two(1) == true);
    CHECK(is_power_of_two(64) == true);
    CHECK(is_power_of_two(96) == false);
    CHECK(is_power_of_two(0x80000000UL) == true);

    CHECK(reverse_bits(0x01) == 0x80);
    CHECK(reverse_bits(0xB4) == 0x2D);
    CHECK(reverse_bits(0xFF) == 0xFF);

    CHECK(field_write(0x44444444UL, 20, 4, 0x2) == 0x44244444UL);   /* PC13 output 2 MHz */
    CHECK(field_write(0xFFFFFFFFUL, 0, 8, 0x00) == 0xFFFFFF00UL);
    CHECK(field_write(0x00000000UL, 4, 3, 0xF) == 0x00000070UL);    /* val quá rộng bị cắt */

    CHECK(swap_bytes(0x11223344UL) == 0x44332211UL);
    CHECK(swap_bytes(0x000000FFUL) == 0xFF000000UL);

    if (fails == 0) {
        printf("Tat ca 23 phep thu deu DUNG\n");
    }
    return fails;
}
