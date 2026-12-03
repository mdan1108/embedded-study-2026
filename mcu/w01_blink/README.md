# W01 – Bare-metal Blink (STM32F103 "Blue Pill")

Blinks the on-board LED on **PC13** of an STM32F103C8 (Cortex-M3) with no HAL, no CMSIS and no C library: just register writes, a hand-written startup file and a custom linker script.

The firmware is about 300 bytes.

## Files

| File | Purpose |
|------|---------|
| `main.c` | Enables the GPIOC clock, sets PC13 as an output, toggles it in a busy-wait loop |
| `startup.c` | Vector table (initial SP plus the 15 Cortex-M3 system exceptions), `Reset_Handler` that copies `.data` and zeroes `.bss`, then calls `main` |
| `linker.ld` | Memory map: FLASH 64 KB @ `0x08000000`, RAM 20 KB @ `0x20000000`; defines the `_sidata/_sdata/_edata/_sbss/_ebss/_estack` symbols |
| `Makefile` | Builds `blink.elf`, `blink.hex`, `blink.bin` and `blink.map` |
| `wokwi.toml`, `diagram.json` | Wokwi simulator setup (Blue Pill board) |
| `blink.resc` | Renode script: loads the ELF and opens a GDB server on port 3333 |

## Registers used

| Register | Address | Use |
|----------|---------|-----|
| `RCC_APB2ENR` | `0x40021018` | bit 4 (IOPCEN): clock for port C |
| `GPIOC_CRH` | `0x40011004` | bits 23:20: PC13 mode, `0b0010` = 2 MHz push-pull output |
| `GPIOC_ODR` | `0x4001100C` | bit 13: toggled to blink the LED |

## Build

Requires the [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) (`arm-none-eabi-gcc`) and `make`.

```sh
make          # blink.elf, blink.hex, blink.bin, blink.map
make clean
```

Flags: `-mcpu=cortex-m3 -mthumb -O0 -g3 -ffreestanding -nostdlib`. The linker prints memory usage, and `arm-none-eabi-size` runs after linking.

## Run

**Wokwi (VS Code extension):** open this folder and start the simulator. It loads `blink.hex` and `blink.elf` and opens a GDB server on port 3333.

**Renode:** first change the `sysbus LoadELF` path in `blink.resc` to your local path, then:

```sh
renode blink.resc
```

**Real board:** flash `blink.bin` at `0x08000000`, for example with an ST-Link:

```sh
st-flash write blink.bin 0x08000000
```

**Debug** (works with Wokwi and Renode):

```sh
arm-none-eabi-gdb blink.elf -ex "target remote :3333"
```

## Memory layout (from `blink.map`)

| Section | Address (VMA) | Load (LMA) | Size | Contents |
|---------|---------------|------------|------|----------|
| `.isr_vector` | `0x08000000` | Flash | 0x40 | `vector_table` |
| `.text` | `0x08000040` | Flash | 0xEC | code + `.rodata` (`fw_version`) |
| `.data` | `0x20000000` | `0x0800012C` | 0x4 | `blink_delay` (initialized, copied by `Reset_Handler`) |
| `.bss` | `0x20000004` | – | 0x4 | `blink_count` (zeroed by `Reset_Handler`) |

The three globals in `main.c` each land in a different section on purpose: `const` goes to `.rodata` (Flash), an initialized variable goes to `.data`, and an uninitialized one goes to `.bss`.

## What this week covers

- How a Cortex-M boots: the core reads the SP from word 0 of the vector table and the reset vector from word 1
- Why `.data` needs a load address in Flash and a run address in RAM
- How `volatile` pointers to fixed addresses give access to peripheral registers
- Turning on a peripheral clock before using it (RCC)
