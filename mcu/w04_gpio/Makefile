# Chon chuong trinh: make APP=reg (Bai 06), make APP=spl (Bai 07), make APP=mcal, make APP=bug (Debug 1)
APP     ?= reg

CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

OPT     ?= -O0
DEFS    = -DSTM32F10X_MD -DUSE_STDPERIPH_DRIVER
INCS    = -I. -Ispl -Imcal
CFLAGS  = -mcpu=cortex-m3 -mthumb $(OPT) -g3 -Wall -Wextra -ffreestanding $(DEFS) $(INCS) -ffunction-sections -fdata-sections
LDFLAGS = -nostdlib -T linker.ld -Wl,-Map=app.map -Wl,--gc-sections

SRC_reg  = main_reg.c
SRC_spl  = main_spl.c debounce.c spl/stm32f10x_gpio.c spl/stm32f10x_rcc.c
SRC_mcal = main_mcal.c debounce.c mcal/Port.c mcal/Port_Cfg.c mcal/Dio.c
SRC_bug  = main_bug.c mcal/Port.c mcal/Port_Cfg.c mcal/Dio.c

SRCS = startup.c $(SRC_$(APP))

all: app.elf app.hex

app.elf: $(SRCS) FORCE
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	$(SIZE) $@

app.hex: app.elf
	$(OBJCOPY) -O ihex $< $@

clean:
	rm -f *.o *.elf *.hex *.bin *.map

FORCE:
.PHONY: all clean FORCE
