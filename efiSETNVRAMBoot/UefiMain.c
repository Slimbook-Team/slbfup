#include <efi.h>
#include <efilib.h>

// UTILS

UINT64 FileSize(EFI_FILE_HANDLE handle)
{
	UINT64 ret;
	EFI_FILE_INFO* info = LibFileInfo(handle);
	
	ret = info->FileSize;
	FreePool(info);
	
	return ret;
}

EFI_FILE_HANDLE GetVolume(EFI_BOOT_SERVICES* BS, EFI_HANDLE img)
{
	EFI_LOADED_IMAGE* loaded_img;
	EFI_FILE_HANDLE V;
	EFI_STATUS stat;
	
	Print(L"INIT-GV\n");
	
	if(img == NULL)
		Print(L"IMG IS NULL");
		
	if(&loaded_img == NULL)
		Print(L"LOADED IS NULL");
		
	stat = uefi_call_wrapper(BS->HandleProtocol, 3, img, &LoadedImageProtocol, (void**)&loaded_img);
	
	Print(L"STATUS");
	Print(u"%xh (%r)\n", stat, stat);
	
	Print(L"POST-IMG-LOAD\n");
	
	V = LibOpenRoot(loaded_img->DeviceHandle);
	
	if(V == NULL)
		Print(L"V is NULL");
	
	return V;
}

// END UTILS

UINT8 GetECNum(EFI_FILE_HANDLE handle)
{
	UINT64 size = FileSize(handle);
	UINT8* buf = AllocatePool(size);
	
	uefi_call_wrapper(handle->Read, 3, handle, &size, buf);
	
	return buf[0];
}

EFI_STATUS EFIAPI efi_main(EFI_HANDLE imgHandle, EFI_SYSTEM_TABLE* sysTable)
{
	CHAR16* ec = L"ECnum.text";
	EFI_FILE_HANDLE EChandle;
	EFI_FILE_HANDLE vol;
	UINT8 num;
	CHAR16 BootIdx[1] = {};
	CHAR16 BootNext[9];
	
	InitializeLib(imgHandle, sysTable);
	
	if(imgHandle)
		Print(L"imgHandle not null\n");
	
	Print(L"INIT\n");
	
	vol = GetVolume(sysTable->BootServices, imgHandle);
	
	Print(L"POST-GET-VOLUME\n");
	
	if(vol == NULL)
		Print(L"Volume not found!\n");
	else{
	uefi_call_wrapper(vol->Open, 5, vol, &EChandle, ec, EFI_FILE_MODE_READ,\
	EFI_FILE_READ_ONLY | EFI_FILE_HIDDEN | EFI_FILE_SYSTEM);
	
	Print(L"POST-File-OPEN\n");
		
	num = GetECNum(EChandle);

	BootIdx[0] = num + '0';
	
	StrCat(BootNext, L"Boot000");
	StrCat(BootNext, BootIdx);
		
	Print(L"POST-File-read\n");
	
	uefi_call_wrapper(RT->SetVariable, 5, L"BootNext", L"1e093ae7-065b-40d6-a725-9f174e04bbe9", EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, sizeof(BootNext), BootNext);
	
	Print(L"POST-Set-var\n");
	
	uefi_call_wrapper(EChandle->Close, 1, EChandle);
	}
	return EFI_SUCCESS;
}
