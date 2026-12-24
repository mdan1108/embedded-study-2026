#include "debounce.h"

void debounce_init(debounce_t *d, uint8_t level)
{
    d->stable = level;
    d->last_raw = level;
    d->count = 0U;
}

/* Goi moi 1 ms. Tra 1 dung mot lan khi nut chuyen sang "nhan" on dinh. */
uint8_t debounce_update(debounce_t *d, uint8_t raw)
{
    uint8_t pressed_event = 0U;

    if (raw != d->last_raw) {          /* muc vua doi: dem lai tu dau */
        d->last_raw = raw;
        d->count = 0U;
    } else if (raw != d->stable) {     /* muc moi dang giu nguyen */
        d->count++;
        if (d->count >= DEBOUNCE_SAMPLES) {
            d->stable = raw;           /* du 20 ms: chap nhan muc moi */
            d->count = 0U;
            if (raw == 1U) {
                pressed_event = 1U;
            }
        }
    } else {
        d->count = 0U;                 /* van bang muc on dinh */
    }
    return pressed_event;
}
