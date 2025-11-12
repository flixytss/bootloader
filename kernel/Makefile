AS			:= i686-elf-as
CC			:= i686-elf-gcc

ARGS		:= -std=gnu99 -ffreestanding -O2 -Wall -Wextra -m32

.C := ${wildcard *.c}
.S := ${wildcard *.s}

ALL = ${wildcard ../out/*.o} ${wildcard ../out/vital/*.o} ${wildcard ../out/keyboard/*.o}

.PHONY: all BOOT .S.O .C.O .ISO
all: BOOT .S.O .C.O .ISO

BOOT:
	${AS} ../boot/BOOT.S -o ../out/boot.o
.S.O:
	$(foreach src,$(.S), \
		nasm -felf32 ${src} -o ../../out/${src}.o \
	;)
.C.O:
	$(foreach src,$(.C), \
		${CC} -c ${src} -o ../out/${src}.o ${ARGS} \
	;)
.ISO:
	${CC} -T linker.ld -o ../out/myos.bin -ffreestanding -O2 -nostdlib ${ALL} -lgcc

	mkdir -p ../iso/boot/grub
	cp ../out/myos.bin ../iso/boot/kernel.bin
	echo 'set gfxpayload=keep' > ../iso/boot/grub/grub.cfg
	echo 'terminal_output console' >> ../iso/boot/grub/grub.cfg
	echo 'menuentry "KernelOS" {' >> ../iso/boot/grub/grub.cfg
	echo '    multiboot /boot/kernel.bin' >> ../iso/boot/grub/grub.cfg
	echo '    boot' >> ../iso/boot/grub/grub.cfg
	echo '}' >> ../iso/boot/grub/grub.cfg

	grub-mkrescue -o ../MyOs.iso ../iso/