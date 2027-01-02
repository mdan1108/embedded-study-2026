# Ban cho board that (OpenOCD + ST-Link), tao 31/12/2026. Chay "make ocd" truoc.
# Debug 1, bai 1: breakpoint co dieu kien
target remote :3333
# Board that: chip dang chay san, reset ve lenh dau tien
monitor reset halt
maintenance flush register-cache
break debounce.c:20 if d->count == 19
continue
print *d
print g_ms
info breakpoints
