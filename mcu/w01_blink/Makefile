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
