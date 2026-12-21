# Host build: the firmware runs on your computer against a simulated board.
CC      ?= cc
CFLAGS  := -std=c11 -Wall -Wextra -Werror -O2 -Isrc -Isim
SRC     := $(wildcard src/*.c) $(wildcard sim/*.c)
TESTS   := $(patsubst tests/%.c,build/%,$(wildcard tests/test_*.c))

# Target build: the same src/ for an ARM Cortex-M3, run in QEMU.
XCC     := arm-none-eabi-gcc
XFLAGS  := -std=c11 -Wall -Wextra -Werror -O2 -mcpu=cortex-m3 -mthumb -ffreestanding \
           -nostdlib -fno-tree-loop-distribute-patterns -Isrc -Isim
XSRC    := $(wildcard src/*.c) sim/plant.c $(wildcard port/qemu/*.c)
SCENARIO ?= spikes

.PHONY: run test qemu clean

build/node: $(SRC) port/host/main.c | build
	$(CC) $(CFLAGS) -o $@ $^

run: build/node
	./build/node $(SCENARIO)

build/test_%: tests/test_%.c $(SRC) | build
	$(CC) $(CFLAGS) -o $@ $^

test: $(TESTS)
	@set -e; for t in $(TESTS); do ./$$t; done

build/node-%.elf: $(XSRC) port/qemu/link.ld | build
	$(XCC) $(XFLAGS) -DSCENARIO_$* -T port/qemu/link.ld -o $@ $(XSRC) -lgcc

qemu: build/node-$(SCENARIO).elf
	qemu-system-arm -M netduino2 -nographic -icount shift=4 \
	  -semihosting-config enable=on,target=native -kernel $<

build:
	mkdir -p build

clean:
	rm -rf build
