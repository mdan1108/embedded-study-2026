# Debug 1, bai 6: dung gdb_tools.gdb
target remote :3333
source gdb/gdb_tools.gdb
break Port_Init
continue
cpu
stk
rcc
gpio 0x40011000
help gpio
