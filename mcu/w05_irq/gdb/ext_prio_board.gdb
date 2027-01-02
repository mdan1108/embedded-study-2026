# Ban cho board that (OpenOCD + ST-Link), tao 31/12/2026. Chay "make ocd" truoc.
# Phan mo rong: chay main_prio den khi xong 4 bai thu roi in vet su kien
target remote :3333
# Board that: chip dang chay san, reset ve lenh dau tien
monitor reset halt
maintenance flush register-cache
break main_prio.c:129
continue
printf "Vet su kien: %s\n", g_ev
set $i = 0
while $i < g_n
  if g_lr[$i] != 0
    printf "  %c%c  LR=0x%08x  SP=0x%08x\n", g_ev[$i], g_ev[$i+1], g_lr[$i], g_sp[$i]
  end
  set $i = $i + 2
end
