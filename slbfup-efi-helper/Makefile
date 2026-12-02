OUT := slbfup-efi-helper

CC := gcc
LD := ld
OBJCOPY := objcopy

SRC_FILES := UefiMain.c

GNU-EFI-BASE :=

DEBUG :=

ifneq ($(wildcard /usr/include/efi/),)
	INSTALLED_GNU_EFI := 1
else
	INSTALLED_GNU_EFI := 0
endif

ifneq (, $(GNU-EFI-BASE))
	INSTALLED_GNU_EFI := 0
endif

ifeq ($(INSTALLED_GNU_EFI),1)
	CC_LIB := -I/usr/include/efi/
	LD_LIB := -L/usr/lib/
	LD_SCRIPT := -T/usr/lib/elf_x86_64_efi.lds

	EFI_CRT := /usr/lib/crt0-efi-x86_64.o
else
	CC_LIB := -I$(GNU-EFI-BASE)/inc
	LD_LIB := -L$(GNU-EFI-BASE)/x86_64/lib -L$(GNU-EFI-BASE)/x86_64/gnuefi
	LD_SCRIPT := -T$(GNU-EFI-BASE)/gnuefi/elf_x86_64_efi.lds

	EFI_CRT := $(GNU-EFI-BASE)/x86_64/gnuefi/crt0-efi-x86_64.o
endif

CC_FLAGS := -fpic -ffreestanding -fno-stack-protector -fno-stack-check
CC_FLAGS += -fshort-wchar -mno-red-zone -maccumulate-outgoing-args

ifeq ($(DEBUG), 1)
	CC_FLAGS += -DSLB_DEBUG
endif

LD_FLAGS := -shared -Bsymbolic
LD_LIBS :=  -lgnuefi -lefi

OBJCOPY_FLAGS := -j .text -j .sdata -j .data -j .rodata -j .dynamic -j .dynsym
OBJCOPY_FLAGS += -j .rel -j .rela -j .rel.* -j .rela.* -j .reloc 
OBJCOPY_FLAGS += --output-target efi-app-x86_64 --subsystem=10

all: compile

compile:
	@echo "Compiling"
	@$(CC) $(CC_LIB) $(CC_FLAGS) -c $(SRC_FILES) -o $(OUT).o
	@echo "Linking"
	@$(LD) $(LD_FLAGS) $(LD_LIB) $(LD_SCRIPT) $(EFI_CRT) $(OUT).o -o $(OUT).so $(LD_LIBS)
	@echo "Converting to efi"
	@$(OBJCOPY) $(OBJCOPY_FLAGS) $(OUT).so $(OUT).efi

clean:
	@rm -rf $(OUT).o $(OUT).so $(OUT).efi

install: compile
	install -d $(DESTDIR)/usr/share/slbfup/
	install -m 755 $(OUT).efi $(DESTDIR)/usr/share/slbfup/

.PHONY := all
