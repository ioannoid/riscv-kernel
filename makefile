TARGET 	:= riscv64-elf-

CC 		:= $(TARGET)gcc
CFLAGS 	:= -Wall -Wextra -march=rv64gc -mcmodel=medany -ffreestanding -mno-relax -O1 -fpie -pie

AS 		:= $(TARGET)as
ASFLAGS :=

ARCH 	:= arch/riscv
SUBDIR  := kernel $(ARCH)

CSRC 	:= $(wildcard $(foreach fd,$(SUBDIR),$(fd)/*.c))
ASMSRC 	:= $(wildcard $(foreach fd,$(SUBDIR),$(fd)/*.s))

LD      := $(TARGET)ld
LDFLAGS := -T kernel.ld -nostdlib

OBJDIR 	:= objects

OBJECTS := $(addprefix $(OBJDIR)/,$(patsubst %.s,%.o,$(ASMSRC)))
OBJECTS += $(addprefix $(OBJDIR)/,$(patsubst %.c,%.o,$(CSRC)))

INCLUDE := -Iinclude -Iarch/riscv/include

.PHONY: all run clean

all: kernel.elf

run: kernel.elf
	qemu-system-riscv64 -machine virt -bios none -device VGA -kernel kernel.elf -m 2G -smp 2 -serial mon:stdio

kernel.elf: $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o kernel.elf 

$(OBJDIR)/%.o: %.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

$(OBJDIR)/%.o: %.s
	mkdir -p $(@D)
	$(AS) $(ASFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJECTS) kernel.elf
