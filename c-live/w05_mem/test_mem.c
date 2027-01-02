/* Bai thu cho Code C tay 3. Build va chay:
 *   gcc -std=c99 -Wall -Wextra -Wconversion test_mem.c mem.c -o t && ./t
 */
#include <stdio.h>
#include <string.h>
#include "mem.h"

static int fails = 0;
static int total = 0;
#define CHECK(expr) do { total++; if (!(expr)) { printf("SAI: %s (dong %d)\n", #expr, __LINE__); fails++; } } while (0)

int main(void)
{
    /* Bai 1: memset */
    unsigned char b[8];
    for (int i = 0; i < 8; i++) { b[i] = 0x11U; }
    CHECK(my_memset(b + 2, 0xAB, 4U) == b + 2);          /* tra ve dst */
    CHECK(b[1] == 0x11U && b[2] == 0xABU && b[5] == 0xABU && b[6] == 0x11U);
    my_memset(b, 0x1FF, 1U);                              /* chi lay byte thap: 0xFF */
    CHECK(b[0] == 0xFFU);
    my_memset(b, 0, 0U);                                  /* n = 0: khong lam gi */
    CHECK(b[0] == 0xFFU);

    /* Bai 2: memcpy */
    char d[10] = "xxxxxxxxx";
    CHECK(my_memcpy(d, "Bosch", 5U) == d);
    CHECK(memcmp(d, "Boschxxxx", 9U) == 0);
    my_memcpy(d, "ZZ", 0U);
    CHECK(d[0] == 'B');
    uint32_t w = 0U;
    const uint8_t bytes[4] = {0x78U, 0x56U, 0x34U, 0x12U};
    my_memcpy(&w, bytes, 4U);                             /* copy byte vao bien 32 bit */
    CHECK(w == (is_little_endian() == 1 ? 0x12345678U : 0x78563412U));

    /* Bai 3: memmove, ca hai chieu chong nhau */
    char m1[] = "123456789";
    CHECK(my_memmove(m1 + 2, m1, 5U) == m1 + 2);          /* dich phai: dst sau src */
    CHECK(strcmp(m1, "121234589") == 0);
    char m2[] = "123456789";
    my_memmove(m2, m2 + 2, 5U);                           /* dich trai: dst truoc src */
    CHECK(strcmp(m2, "345676789") == 0);
    char m3[] = "abc";
    my_memmove(m3, m3, 3U);                               /* dst == src */
    CHECK(strcmp(m3, "abc") == 0);

    /* Bai 4: endianness */
    CHECK(is_little_endian() == 1);                       /* PC x86 va Cortex-M deu la little-endian */

    /* Bai 5: dao byte, doc ghi theo thu tu byte */
    CHECK(bswap32(0x12345678U) == 0x78563412U);
    CHECK(bswap32(bswap32(0xCAFEBABEU)) == 0xCAFEBABEU);
    const uint8_t be[5] = {0x00U, 0x12U, 0x34U, 0x56U, 0x78U};
    CHECK(rd_be32(be + 1) == 0x12345678U);                /* be + 1: dia chi le, van phai dung */
    uint8_t le[5] = {0};
    wr_le32(le + 1, 0xA1B2C3D4U);
    CHECK(le[1] == 0xD4U && le[2] == 0xC3U && le[3] == 0xB2U && le[4] == 0xA1U && le[0] == 0U);

    /* Bai 6: can le */
    CHECK(align_up(0x20000001U, 4U) == 0x20000004U);
    CHECK(align_up(0x20000004U, 4U) == 0x20000004U);      /* da can le: giu nguyen */
    CHECK(align_up(0x20000005U, 8U) == 0x20000008U);
    CHECK(align_up(0U, 4U) == 0U);
    CHECK(is_aligned(0x20000008U, 8U) == 1);
    CHECK(is_aligned(0x20000006U, 4U) == 0);
    CHECK(is_aligned(0x20000006U, 2U) == 1);

    printf("%d/%d phep thu dung\n", total - fails, total);
    return (fails == 0) ? 0 : 1;
}
