CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CFLAGS  = -mcpu=cortex-m3 -mthumb -O0 -g3 -Wall -ffreestanding
LDFLAGS = -nostdlib -T linker.ld -Wl,-Map=blink.map -Wl,--print-memory-usage

all: blink.elf blink.hex blink.bin

blink.elf: main.o startup.o
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@
	$(SIZE) $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

blink.hex: blink.elf
	$(OBJCOPY) -O ihex $< $@

blink.bin: blink.elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -f *.o *.elf *.hex *.bin *.map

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
	$(OPENOCD) $(OCD_CFG) -c "program blink.elf verify reset exit"

ocd:
	$(OPENOCD) $(OCD_CFG)

erase:
	$(OPENOCD) $(OCD_CFG) -c "init" -c "reset halt" -c "stm32f1x mass_erase 0" -c "exit"

info:
	$(OPENOCD) $(OCD_CFG) -c "init" -c "reset halt" -c "flash probe 0" -c "mdw 0xE0042000" -c "mdh 0x1FFFF7E0" -c "mdw 0xE000ED00" -c "exit"

.PHONY: flash ocd erase info
