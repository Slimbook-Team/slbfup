OUT_SRC = fup
OUT_EFI = main

all: compile

compile:
	make -C src
	make -C efiSETNVRAMBoot

clean:
	rm src/$(OUT_SRC)
	rm efiSETNVRAMBoot/$(OUT_EFI)*

.PHONY: all
