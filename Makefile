all: compile

compile:
	make -C src $@
	make -C slbfup-efi-helper $@

clean:
	make -C src $@
	make -C slbfup-efi-helper $@

install: compile
	make -C src $@
	make -C slbfup-efi-helper $@


.PHONY: all
