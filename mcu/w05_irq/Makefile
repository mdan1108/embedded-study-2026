# W05: make APP=clk (Bai 08), APP=irq (Bai 09), APP=spl (Bai 08+09 bang SPL),
#      APP=bug (Bai 09: quen xoa co EXTI), APP=prio (phan mo rong: uu tien ngat)
# Them QEMU=1 de dung linker 8 KB RAM cho qemu-system-arm -M stm32vldiscovery
APP     ?= irq
QEMU    ?= 0

CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

OPT     ?= -O0
DEFS    = -DSTM32F10X_MD -DUSE_STDPERIPH_DRIVER
INCS    = -I. -Ispl -Imcal
CFLAGS  = -mcpu=cortex-m3 -mthumb $(OPT) -g3 -Wall -Wextra -ffreestanding $(DEFS) $(INCS) -ffunction-sections -fdata-sections
LDSCRIPT = linker.ld
ifeq ($(QEMU),1)
LDSCRIPT = linker_qemu.ld
endif
LDFLAGS = -nostdlib -T $(LDSCRIPT) -Wl,-Map=app.map -Wl,--gc-sections

MCAL     = mcal/Port.c mcal/Port_Cfg.c mcal/Dio.c mcal/Mcu.c mcal/Mcu_Calc.c
SRC_clk  = main_clk.c $(MCAL)
SRC_irq  = main_irq.c $(MCAL) mcal/Icu.c mcal/Icu_Cfg.c
SRC_bug  = $(SRC_irq)
SRC_spl  = main_spl.c spl/stm32f10x_rcc.c spl/stm32f10x_gpio.c spl/stm32f10x_exti.c spl/stm32f10x_flash.c spl/misc.c
SRC_prio = main_prio.c
CFLAGS_bug = -DICU_BUG_FORGET_CLEAR
EXTRA   ?=

SRCS = startup.c $(SRC_$(APP))

all: app.elf app.hex

app.elf: $(SRCS) FORCE
	$(CC) $(CFLAGS) $(CFLAGS_$(APP)) $(EXTRA) $(LDFLAGS) $(SRCS) -o $@
	$(SIZE) $@

app.hex: app.elf
	$(OBJCOPY) -O ihex $< $@

test: test_clock.c mcal/Mcu.c mcal/Mcu_Calc.c
	gcc -std=c99 -Wall -Wextra -Wconversion -DHOST_TEST -Imcal test_clock.c mcal/Mcu.c mcal/Mcu_Calc.c -o test_clock
	./test_clock

clean:
	rm -f *.o *.elf *.hex *.bin *.map test_clock

FORCE:
.PHONY: all clean test FORCE

# ------------------------------------------------------------------
# Board that: Blue Pill + ST-Link V2 (them ngay 31/12/2026)
#   make flash          nap ELF vao Flash, doc lai de so (verify), reset, thoat
#   make ocd            mo OpenOCD lam GDB server o cong 3333 (giong Wokwi)
#   make erase          xoa toan bo Flash (mass erase)
#   make info           in thong tin chip: IDCODE, kich thuoc Flash
#   Chip nhai (CKS32, CS32, APM32...): them CLONE=1, vi du: make flash CLONE=1
# ------------------------------------------------------------------
OPENOCD ?= openocd
CLONE   ?= 0
ifeq ($(CLONE),1)
OCD_CFG  = -f interface/stlink.cfg -c "set CPUTAPID 0" -f target/stm32f1x.cfg
else
OCD_CFG  = -f interface/stlink.cfg -f target/stm32f1x.cfg
endif

flash: all
	$(OPENOCD) $(OCD_CFG) -c "program app.elf verify reset exit"

ocd:
	$(OPENOCD) $(OCD_CFG)

erase:
	$(OPENOCD) $(OCD_CFG) -c "init" -c "reset halt" -c "stm32f1x mass_erase 0" -c "exit"

info:
	$(OPENOCD) $(OCD_CFG) -c "init" -c "reset halt" -c "flash probe 0" -c "mdw 0xE0042000" -c "mdh 0x1FFFF7E0" -c "mdw 0xE000ED00" -c "exit"

.PHONY: flash ocd erase info
