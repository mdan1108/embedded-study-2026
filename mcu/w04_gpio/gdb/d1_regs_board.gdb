# Ban cho board that (OpenOCD + ST-Link), tao 31/12/2026. Chay "make ocd" truoc.
# Debug 1, bai 3: lenh tu dinh nghia de xem thanh ghi, va watchpoint doc
target remote :3333
# Board that: chip dang chay san, reset ve lenh dau tien
monitor reset halt
maintenance flush register-cache
define gpioc
  printf "GPIOC CRL=%08x CRH=%08x IDR=%08x ODR=%08x\n", *(unsigned*)0x40011000, *(unsigned*)0x40011004, *(unsigned*)0x40011008, *(unsigned*)0x4001100C
end
document gpioc
In 4 thanh ghi chinh cua GPIOC.
end
break main
continue
gpioc
rwatch g_ms
continue
continue
info watchpoints
