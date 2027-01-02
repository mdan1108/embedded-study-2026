#ifndef MEM_H
#define MEM_H
#include <stddef.h>
#include <stdint.h>

/* Bai 1-3: ham bo nho tu viet, cung hanh vi voi ham chuan */
void *my_memset(void *dst, int c, size_t n);
void *my_memcpy(void *dst, const void *src, size_t n);   /* vung nho KHONG duoc chong nhau */
void *my_memmove(void *dst, const void *src, size_t n);  /* vung nho duoc phep chong nhau */

/* Bai 4: 1 neu may dang chay la little-endian, 0 neu big-endian */
int is_little_endian(void);

/* Bai 5: doc/ghi so 32 bit theo thu tu byte cho truoc, dung tren moi may */
uint32_t bswap32(uint32_t x);                 /* dao thu tu 4 byte */
uint32_t rd_be32(const uint8_t *p);           /* doc 4 byte big-endian (kieu Motorola) */
void     wr_le32(uint8_t *p, uint32_t v);     /* ghi 4 byte little-endian (kieu Intel) */

/* Bai 6: can le dia chi. align luon la luy thua cua 2 */
uintptr_t align_up(uintptr_t addr, uintptr_t align);
int       is_aligned(uintptr_t addr, uintptr_t align);

#endif
