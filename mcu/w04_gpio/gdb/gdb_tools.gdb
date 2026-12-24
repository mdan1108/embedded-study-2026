# gdb_tools.gdb: lenh tu dinh nghia dung lai cho moi bai.
# Nap bang:  source gdb/gdb_tools.gdb  (hoac them vao .gdbinit)

define cpu
  printf "PC=%08x  LR=%08x  SP=%08x  xPSR=%08x\n", $pc, $lr, $sp, $xpsr
end
document cpu
In nhanh PC, LR, SP va xPSR.
end

define stk
  x/8wx $sp
end
document stk
In 8 word dau cua stack (word dau tien la noi SP dang tro).
end

define gpio
  printf "CRL=%08x CRH=%08x IDR=%08x ODR=%08x\n", *(unsigned *)($arg0), *(unsigned *)($arg0 + 4), *(unsigned *)($arg0 + 8), *(unsigned *)($arg0 + 12)
end
document gpio
In 4 thanh ghi chinh cua mot cong GPIO. Vi du: gpio 0x40011000 (GPIOC), gpio 0x40010800 (GPIOA).
end

define rcc
  printf "APB2ENR=%08x  (IOPA=%d IOPB=%d IOPC=%d)\n", *(unsigned *)0x40021018, (*(unsigned *)0x40021018 >> 2) & 1, (*(unsigned *)0x40021018 >> 3) & 1, (*(unsigned *)0x40021018 >> 4) & 1
end
document rcc
In RCC_APB2ENR va cac bit bat clock cong A, B, C.
end
