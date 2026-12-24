#ifndef DEBOUNCE_H
#define DEBOUNCE_H
#include <stdint.h>

#define DEBOUNCE_SAMPLES  20U   /* 20 lan lay mau x 1 ms = 20 ms */

typedef struct {
    uint8_t  stable;     /* muc da on dinh: 1 = nhan, 0 = nha */
    uint8_t  last_raw;   /* muc doc duoc lan truoc */
    uint16_t count;      /* so lan lien tiep muc moi giu nguyen */
} debounce_t;

void    debounce_init(debounce_t *d, uint8_t level);
uint8_t debounce_update(debounce_t *d, uint8_t raw);  /* tra 1 khi vua nhan */

#endif
