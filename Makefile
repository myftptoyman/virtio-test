CROSS_COMPILE ?= riscv64-linux-gnu-

CC = $(CROSS_COMPILE)gcc
OBJCOPY = $(CROSS_COMPILE)objcopy
OBJDUMP = $(CROSS_COMPILE)objdump

CFLAGS = -march=rv64g -mabi=lp64 -mcmodel=medany -nostdlib -nostartfiles -ffreestanding -static -O2 -Wall -fno-builtin
LDFLAGS = -T link.ld -nostdlib -static -Wl,--build-id=none

TARGET = virtio_test
SRCS = start.S virtio_test.c

all: $(TARGET).elf $(TARGET).bin $(TARGET).dump

$(TARGET).elf: $(SRCS) link.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(SRCS)

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).dump: $(TARGET).elf
	$(OBJDUMP) -d $< > $@

clean:
	rm -f $(TARGET).elf $(TARGET).bin $(TARGET).dump

.PHONY: all clean
