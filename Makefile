BOOT_FILE	= boot/BOOT.S

AS			= i686-elf-as
CC			= i686-elf-gcc

boota:
	${AS} ${BOOT_FILE} -o out/boot.o
kernela:
	${CC} -c kernel/kernel.c -o out/kernel.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra -m32 -w
	${CC} -c kernel/memory.c -o out/memory.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra -m32 -w
	${CC} -c kernel/idt.c -o out/idt.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra -m32 -w
	nasm -felf32 kernel/gdt_idt.s -o out/gdt.o
isoa:
	${CC} -T kernel/linker.ld -o out/myos.bin -ffreestanding -O2 -nostdlib out/boot.o out/kernel.o out/gdt.o out/memory.o out/idt.o -lgcc

	mkdir -p iso/boot/grub
	cp out/myos.bin iso/boot/kernel.bin

	echo 'menuentry "miOS" {' > iso/boot/grub/grub.cfg
	echo '    multiboot /boot/kernel.bin' >> iso/boot/grub/grub.cfg
	echo '    boot' >> iso/boot/grub/grub.cfg
	echo '}' >> iso/boot/grub/grub.cfg

	grub-mkrescue -o MyOs.iso iso/
run:
	qemu-system-i386 -cdrom MyOs.iso
all: boota kernela isoa run