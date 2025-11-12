AS			:= i686-elf-as
CC			:= i686-elf-gcc

ARGS		:= -std=gnu99 -ffreestanding -O2 -Wall -Wextra -m32

.C := ${wildcard keyboard/*.c}
.S := ${wildcard keyboard/*.s}

.PHONY: all .S.O .C.O
all: .S.O .C.O

.S.O:
	$(foreach src,$(.S), \
		nasm -felf32 ${src} -o ../../out/${src}.o \
		;)
.C.O:
	$(foreach src,$(.C), \
		${CC} -c ${src} -o ../../out/${src}.o ${ARGS} \
		;)