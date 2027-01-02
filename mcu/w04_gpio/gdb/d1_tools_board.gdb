# Ban cho board that (OpenOCD + ST-Link), tao 31/12/2026. Chay "make ocd" truoc.
# Debug 1, bai 6: dung gdb_tools.gdb
target remote :3333
# Board that: chip dang chay san, reset ve lenh dau tien
monitor reset halt
maintenance flush register-cache
source gdb/gdb_tools.gdb
break Port_Init
continue
cpu
stk
rcc
gpio 0x40011000
help gpio
