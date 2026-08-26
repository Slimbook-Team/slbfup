#include <efi.h>
#include <efilib.h>

#ifdef SLB_DEBUG
#define PRINT(...) Print(__VA_ARGS__)
#else
#define PRINT(...)
#endif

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
	
	PRINT(L"INIT-GV\n");
	
	if(img == NULL)
		PRINT(L"IMG IS NULL");
		
	if(&loaded_img == NULL)
		PRINT(L"LOADED IS NULL");
		
	stat = uefi_call_wrapper(BS->HandleProtocol, 3, img, &LoadedImageProtocol, (void**)&loaded_img);
	
	PRINT(L"STATUS");
	PRINT(u"%xh (%r)\n", stat, stat);
	
	PRINT(L"POST-IMG-LOAD\n");
	
	V = LibOpenRoot(loaded_img->DeviceHandle);
	
	if(V == NULL)
		PRINT(L"V is NULL");
	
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
	CHAR16 BootNext[8] = {};
	EFI_STATUS stat;
	UINT8 neededSize;
	
	InitializeLib(imgHandle, sysTable);
	
	if(imgHandle)
		PRINT(L"imgHandle not null\n");
	
	PRINT(L"INIT\n");
	
	vol = GetVolume(sysTable->BootServices, imgHandle);
	
	PRINT(L"POST-GET-VOLUME\n");
	
	if(vol == NULL)
		PRINT(L"Volume not found!\n");
	else{
	uefi_call_wrapper(vol->Open, 5, vol, &EChandle, ec, EFI_FILE_MODE_READ,\
	EFI_FILE_READ_ONLY | EFI_FILE_HIDDEN | EFI_FILE_SYSTEM);
	
	PRINT(L"POST-File-OPEN\n");
		
	num = GetECNum(EChandle);
	
	PRINT(L"NUM\n");
	PRINT(L"%d\n",num);

	BootIdx[0] = (UINT8)num;
	
	StrCat(BootNext, L"Boot000");
	StrCat(BootNext, BootIdx);
	
	PRINT(L"BootNum\n");
	PRINT(BootNext);
	PRINT(L"\n");
			
	PRINT(L"POST-File-read\n");
	
	stat = uefi_call_wrapper(RT->SetVariable, 5, L"BootNext", L"1e093ae7-065b-40d6-a725-9f174e04bbe9", EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, 16, BootNext);

	PRINT(L"POST-Set-var\n");
	
	PRINT(L"%d\n",stat);
	
	neededSize = 20;

	stat = uefi_call_wrapper(RT->GetVariable, 5, L"BootNext", L"1e093ae7-065b-40d6-a725-9f174e04bbe9", EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, &neededSize, BootNext);
	
	PRINT(L"%d\n",stat);	
		
	PRINT(BootNext);
	
	uefi_call_wrapper(EChandle->Close, 1, EChandle);
	}
	return EFI_SUCCESS;
}
