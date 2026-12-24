# Debug 1, bai 1: breakpoint co dieu kien
target remote :3333
break debounce.c:20 if d->count == 19
continue
print *d
print g_ms
info breakpoints
