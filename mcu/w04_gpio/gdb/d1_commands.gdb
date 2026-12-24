# Debug 1, bai 2: breakpoint tu in roi chay tiep (giong printf ma khong sua code)
target remote :3333
break debounce.c:19
commands
  silent
  printf "ms=%u count=%u\n", g_ms, d->count
  continue
end
tbreak main_spl.c:48
continue
print g_press_count
