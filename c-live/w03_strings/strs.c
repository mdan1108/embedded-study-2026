/* Code C tay 2: viet than ham vao day. Khong dung <string.h>. */
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "strs.h"
//Ham dao cho 2 so nguyen, truyen vao con tro boi vi neu truyen gia tri thi ham se chi copy gia tri truyen vao, chu ko 
//thuc su dao gia tri 2 bien
void swap_int(int32_t *a, int32_t *b)
{
    int32_t tmp = *a;
    *a = *b;
    *b = tmp;
}

void reverse_array(int32_t *arr, size_t n)
{
    if (n < 2U) {
        return;
    }
    int32_t *left = arr;
    int32_t *right = arr + (n - 1U);
    while (left < right) {
        swap_int(left, right);
        left++;
        right--;
    }
}

size_t my_strlen(const char *s)
{
    const char *p = s;
    while (*p != '\0') {
        p++;
    }
    return (size_t)(p - s);
}

int my_strcmp(const char *a, const char *b)
{
    const unsigned char *pa = (const unsigned char *)a;
    const unsigned char *pb = (const unsigned char *)b;
    while ((*pa != 0U) && (*pa == *pb)) {
        pa++;
        pb++;
    }
    return (int)*pa - (int)*pb;
}

char *my_strcpy(char *dst, const char *src)
{
    char *d = dst;
    while ((*d = *src) != '\0') {
        d++;
        src++;
    }
    return dst;
}

int32_t my_atoi(const char *s)
{
    uint32_t value = 0U;
    bool neg = false;

    while ((*s == ' ') || (*s == '\t')) {
        s++;
    }
    if ((*s == '-') || (*s == '+')) {
        neg = (*s == '-');
        s++;
    }
    const uint32_t limit = neg ? 2147483648U : 2147483647U;
    while ((*s >= '0') && (*s <= '9')) {
        uint32_t digit = (uint32_t)(*s - '0');
        if (value > ((limit - digit) / 10U)) {     /* value*10 + digit sẽ vượt limit */
            return neg ? INT32_MIN : INT32_MAX;
        }
        value = (value * 10U) + digit;
        s++;
    }
    if (neg) {
        return (value == 2147483648U) ? INT32_MIN : -(int32_t)value;
    }
    return (int32_t)value;
}
