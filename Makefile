CXX = g++
AS  = nasm
LD  = ld

CXXFLAGS = -ffreestanding -fno-exceptions -fno-rtti -fno-stack-protector \
           -nostdlib -nostartfiles -nodefaultlibs -m32

LDFLAGS = -m elf_i386 -T kernel/linker.ld

build:
	mkdir -p build

build/kernel.bin: kernel/boot.o kernel/main.o | build
	$(LD) $(LDFLAGS) kernel/boot.o kernel/main.o -o $@

kernel/boot.o:
	$(AS) -f elf32 kernel/boot.s -o kernel/boot.o

kernel/main.o:
	$(CXX) $(CXXFLAGS) -c kernel/main.cpp -o kernel/main.o

iso: build/kernel.bin
	mkdir -p iso/boot/grub
	cp build/kernel.bin iso/boot/kernel.bin
	cp boot/grub/grub.cfg iso/boot/grub/
	grub-mkrescue -o snake.iso iso

run: iso
	qemu-system-i386 -cdrom snake.iso

clean:
	rm -rf build iso snake.iso kernel/*.o
