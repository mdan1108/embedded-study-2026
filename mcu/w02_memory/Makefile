CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

OPT     ?= -O0
CFLAGS  = -mcpu=cortex-m3 -mthumb $(OPT) -g3 -Wall -ffreestanding
LDFLAGS = -nostdlib -T linker.ld -Wl,-Map=memory.map -Wl,--print-memory-usage

all: memory.elf memory.hex memory.bin

memory.elf: main.o startup.o
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@
	$(SIZE) $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

memory.hex: memory.elf
	$(OBJCOPY) -O ihex $< $@

memory.bin: memory.elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -f *.o *.elf *.hex *.bin *.map
