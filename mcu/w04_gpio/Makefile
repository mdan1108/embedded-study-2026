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
