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
