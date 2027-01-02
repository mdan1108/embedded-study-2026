#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "strs.h"

static int fails = 0;
static int total = 0;
#define CHECK(expr) do { total++; if (!(expr)) { printf("SAI: %s (dong %d)\n", #expr, __LINE__); fails++; } } while (0)

int main(void)
{
    int32_t x = 3, y = -7;
    swap_int(&x, &y);
    CHECK(x == -7 && y == 3);

    int32_t a5[5] = {1, 2, 3, 4, 5};
    reverse_array(a5, 5U);
    CHECK(a5[0] == 5 && a5[2] == 3 && a5[4] == 1);
    int32_t a4[4] = {10, 20, 30, 40};
    reverse_array(a4, 4U);
    CHECK(a4[0] == 40 && a4[1] == 30 && a4[2] == 20 && a4[3] == 10);
    int32_t a1[1] = {9};
    reverse_array(a1, 1U);
    CHECK(a1[0] == 9);
    reverse_array(a1, 0U);                       /* n = 0 khong duoc lam hong gi */
    CHECK(a1[0] == 9);

    CHECK(my_strlen("") == 0U);
    CHECK(my_strlen("Bosch") == 5U);
    CHECK(my_strlen("CAN\0FD") == 3U);

    CHECK(my_strcmp("abc", "abc") == 0);
    CHECK(my_strcmp("abc", "abd") < 0);
    CHECK(my_strcmp("abd", "abc") > 0);
    CHECK(my_strcmp("ab", "abc") < 0);
    CHECK(my_strcmp("abc", "ab") > 0);
    CHECK(my_strcmp("", "") == 0);
    CHECK(my_strcmp("\xC8", "A") > 0);           /* 200 > 65 khi so nhu unsigned char */

    char buf[16];
    memset(buf, 'X', sizeof buf);
    CHECK(my_strcpy(buf, "ECU") == buf);
    CHECK(strcmp(buf, "ECU") == 0 && buf[3] == '\0' && buf[4] == 'X');
    CHECK(my_strcpy(buf, "")[0] == '\0');

    CHECK(my_atoi("123") == 123);
    CHECK(my_atoi("  -42") == -42);
    CHECK(my_atoi("+7") == 7);
    CHECK(my_atoi("12abc") == 12);
    CHECK(my_atoi("abc") == 0);
    CHECK(my_atoi("") == 0);
    CHECK(my_atoi("2147483647") == INT32_MAX);
    CHECK(my_atoi("2147483648") == INT32_MAX);   /* tran: chan o gia tri lon nhat */
    CHECK(my_atoi("-2147483648") == INT32_MIN);
    CHECK(my_atoi("-99999999999") == INT32_MIN);

    if (fails == 0) {
        printf("Tat ca %d phep thu deu DUNG\n", total);
    } else {
        printf("%d/%d phep thu SAI\n", fails, total);
    }
    return fails;
}
