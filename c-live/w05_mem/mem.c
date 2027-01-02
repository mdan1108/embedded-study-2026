/* Code C tay 3: viet than cac ham duoi day. Khong dung <string.h>. */
#include "mem.h"

void *my_memset(void *dst, int c, size_t n)
{
    unsigned char *d = dst;
    while (n-- > 0U) {
        *d++ = (unsigned char)c;
    }
    return dst;
}

void *my_memcpy(void *dst, const void *src, size_t n)
{
    unsigned char *d = dst;
    const unsigned char *s = src;
    while (n-- > 0U) {
        *d++ = *s++;
    }
    return dst;
}

void *my_memmove(void *dst, const void *src, size_t n)
{
    unsigned char *d = dst;
    const unsigned char *s = src;

    /* So sanh qua uintptr_t: so sanh < giua con tro cua hai mang khac nhau la UB */
    if ((uintptr_t)d <= (uintptr_t)s) {
        return my_memcpy(dst, src, n);      /* dst truoc src: chep xuoi */
    }
    while (n-- > 0U) {                      /* dst sau src: chep nguoc de khong de len byte chua doc */
        d[n] = s[n];
    }
    return dst;
}

int is_little_endian(void)
{
    const uint16_t x = 1U;
    return *(const uint8_t *)&x == 1U;      /* byte o dia chi thap nhat la byte thap? */
}

uint32_t bswap32(uint32_t x)
{
    return (x << 24) | ((x & 0xFF00U) << 8) | ((x >> 8) & 0xFF00U) | (x >> 24);
}

/* Doc/ghi tung byte: khong ep sang uint32_t* nen p o dia chi le van an toan */
uint32_t rd_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

void wr_le32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

uintptr_t align_up(uintptr_t addr, uintptr_t align)
{
    return (addr + align - 1U) & ~(align - 1U);
}

int is_aligned(uintptr_t addr, uintptr_t align)
{
    return (addr & (align - 1U)) == 0U;
}
