all: compile

compile:
	make -C src $@
	make -C efiSETNVRAMBoot $@

clean:
	make -C src $@
	make -C efiSETNVRAMBoot $@

install: compile
	make -C src $@
	make -C efiSETNVRAMBoot $@


.PHONY: all
