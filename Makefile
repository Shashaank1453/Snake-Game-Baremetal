# =========================
# CONFIG
# =========================
ARCH        := x86_64
EFI_CC      := x86_64-linux-gnu-gcc
EFI_LD      := x86_64-linux-gnu-ld
OBJCOPY     := objcopy

EFI_INC     := /usr/include/efi
EFI_INC_ARCH:= /usr/include/efi/$(ARCH)
EFI_LDS     := /usr/lib/elf_$(ARCH)_efi.lds

CFLAGS := \
	-I$(EFI_INC) \
	-I$(EFI_INC_ARCH) \
	-Ikernel \
	-fno-stack-protector \
	-fpic \
	-fshort-wchar \
	-mno-red-zone \
	-DEFI_FUNCTION_WRAPPER \
	-O2 \
	-Wall

LDFLAGS := \
	-nostdlib \
	-znocombreloc \
	-T $(EFI_LDS) \
	-shared \
	-Bsymbolic

# =========================
# FILES
# =========================
SRC := \
	kernel/efi_main.c \
	kernel/keyboard_uefi.c \
	kernel/main.cpp

OBJ := $(SRC:.c=.o)
OBJ := $(OBJ:.cpp=.o)

TARGET_SO  := BOOTX64.so
TARGET_EFI := BOOTX64.EFI

# =========================
# RULES
# =========================
all: $(TARGET_EFI)

# Compile C
kernel/%.o: kernel/%.c
	$(EFI_CC) $(CFLAGS) -c $< -o $@

# Compile C++
kernel/%.o: kernel/%.cpp
	$(EFI_CC) $(CFLAGS) -fno-exceptions -fno-rtti -c $< -o $@

# Link ELF shared object
$(TARGET_SO): $(OBJ)
	$(EFI_LD) $(LDFLAGS) $^ -o $@

# Convert to EFI binary
$(TARGET_EFI): $(TARGET_SO)
	$(OBJCOPY) \
		-j .text -j .sdata -j .data -j .dynamic \
		-j .dynsym -j .rel -j .rela -j .reloc \
		--target=efi-app-$(ARCH) \
		$< $@

clean:
	rm -f kernel/*.o *.so *.EFI

.PHONY: all clean
