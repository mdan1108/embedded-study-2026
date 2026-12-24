# Debug 1, bai 5: tim "ai da ghi g_blink_ms" bang watchpoint
target remote :3333
watch g_blink_ms
continue
continue
bt
print g_ms
print s_idx
print &g_history[16]
print &g_blink_ms
print/x g_blink_ms
