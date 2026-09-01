@cls
@echo "Slimbook Update Flasher"

@set SlbFlashState 0

@if not %SlbFlashState% == 0 then
	@set -v FlashStr "EC"
@else
	@set -v FlashStr "BIOS"
endif

@echo "Flashing %FlashStr%, please wait.."

@fs0:
@fs1:
@fs2:
@fs3:
@fs4:
@fs5:
@fs6:
@fs7:

@if %SlbFlashState% == 0 then
	main.efi
	set SlbFlashState 1
	cd BIOS
	f.nsh
@else
	cd EC
	f.nsh
endif

