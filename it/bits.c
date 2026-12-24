/* Code C tay 1: tự viết các hàm dưới đây, không gợi ý, có bấm giờ.
 * Biên dịch: gcc -std=c99 -Wall -Wextra -Wconversion -o t test_bits.c bits.c && ./t
 */
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
scanf ()
uint32_t bit_set(uint32_t x, unsigned n)    
{ 
    x |= (1U << n);  
    return x; 
}
uint32_t bit_clear(uint32_t x, unsigned n)  
{ 
    x &= ~(1U << n);  
    return x;
}
uint32_t bit_toggle(uint32_t x, unsigned n) 
{ 
    x ^= (1U << n); 
    return x;
}
bool     bit_read(uint32_t x, unsigned n)   
{
    if ((x >> n) & 1U == 1U) 
    return true; 
    else;
    return false;
}

unsigned count_ones(uint32_t x) // cach 1 : duyệt qua cả 32 bit của x     
{ 
    unsigned count = 0;
    for (uint32_t i = 0; i <= 31; i++)
    {
        if (((x >> i) & 1U) == 1U)
        count ++;
    }
    return count;
}

// unsigned count_ones(uint32_t x) // cach 2   : x & (x - 1) xóa đúng bit 1 thấp nhất của x, Ví dụ x = 0b1100, x - 1 = 0b1011, AND lại ra 0b1000        
// { 
//     unsigned count;
//     while (x != 0U)
//     {
//         x & (x - 1U);
//         count ++;
//     }
//     return count;
// }
bool     is_power_of_two(uint32_t x)       
{ (void)x; 
    
    return false;  
}
uint8_t  reverse_bits(uint8_t b)           { return b; /* TODO */ }

uint32_t field_write(uint32_t reg, unsigned pos, unsigned len, uint32_t val)
{
    (void)pos; (void)len; (void)val;
    return reg; /* TODO */
}

uint32_t swap_bytes(uint32_t x)            { return x; /* TODO */ }
