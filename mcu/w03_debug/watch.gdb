# Bài tập 1: tìm ai ghi đè g_ctx.limit
# Dùng: arm-none-eabi-gdb -x watch.gdb debug.elf  (Wokwi/Renode đang mở cổng 3333)
target remote :3333
break main
continue
print g_ctx
watch g_ctx.limit
continue
bt
print i
