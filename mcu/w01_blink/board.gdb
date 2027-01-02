# Dung voi board that: chay "make ocd" o mot terminal, roi
#   arm-none-eabi-gdb -x board.gdb blink.elf
# File nay noi vao OpenOCD, dung CPU o lenh dau tien sau reset,
# nap lai firmware va so Flash voi file ELF.
target remote :3333
monitor reset halt
maintenance flush register-cache
load
compare-sections
monitor reset halt
maintenance flush register-cache
info registers pc sp lr
