#ifndef STRS_H
#define STRS_H
#include <stddef.h>
#include <stdint.h>

void    swap_int(int32_t *a, int32_t *b);
void    reverse_array(int32_t *arr, size_t n);
size_t  my_strlen(const char *s);
int     my_strcmp(const char *a, const char *b);
char   *my_strcpy(char *dst, const char *src);
int32_t my_atoi(const char *s);

#endif
