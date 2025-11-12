BOOT_FILE	:= boot/BOOT.S

AS			:= i686-elf-as
CC			:= i686-elf-gcc

ARGS		:= -std=gnu99 -ffreestanding -O2 -Wall -Wextra -m32

.PHONY: all clean kernel
all: clean kernel run

kernel:
	${MAKE} -C kernel/init
	${MAKE} -C kernel/drivers

	${MAKE} -C kernel # Always the last one
run:
	qemu-system-i386 -cdrom MyOs.iso -d cpu_reset
clean:
	-@rm out/*