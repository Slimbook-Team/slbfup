// SPDX-FileCopyrightText: 2026 Slimbook. <dev@slimbook.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include <efi.h>
#include <efilib.h>

#ifdef SLB_DEBUG
#define PRINT(...) Print(__VA_ARGS__)
#else
#define PRINT(...)
#endif

#define SLB_UUID L"1e093ae7-065b-40d6-a725-9f174e04bbe9"

// UTILS

UINT64 FileSize(EFI_FILE_HANDLE handle)
{
	UINT64 ret;
	EFI_FILE_INFO* info = LibFileInfo(handle);
	
	PRINT(L"post info\n");
	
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
		PRINT(L"IMG IS NULL\n");

	stat = uefi_call_wrapper(BS->HandleProtocol, 3, img, &LoadedImageProtocol, (void**)&loaded_img);
	
	PRINT(L"STATUS\n");
	PRINT(u"%xh (%r)\n", stat, stat);
	
	PRINT(L"POST-IMG-LOAD\n");
	
	V = LibOpenRoot(loaded_img->DeviceHandle);
	
	if(V == NULL)
		PRINT(L"V is NULL\n");
	
	return V;
}

CHAR16* __GetVarPath(EFI_FILE_HANDLE handle, UINT64* size)
{
	UINT8* buf;
	EFI_STATUS stat;
	
	*size = FileSize(handle);
	buf = AllocateZeroPool(*size);
	
	stat = uefi_call_wrapper(handle->Read, 3, handle, size, (void*)buf);
	
	PRINT(u"%xh (%r)\n", stat, stat);
	
	PRINT(L"%llu\n", *size);
	
	return (CHAR16*)buf;
}

CHAR16* GetVarPath(EFI_FILE_HANDLE vol)
{
	CHAR16* name = L"varpath.text";
	CHAR16* path;
	EFI_FILE_HANDLE fileHandle;
	EFI_STATUS stat;
	UINT32 i;
	UINT64 size;
	
	PRINT(L"GETVARPATH start\n");
	
	stat = uefi_call_wrapper(vol->Open, 5, vol, &fileHandle, name, EFI_FILE_MODE_READ,\
	EFI_FILE_READ_ONLY | EFI_FILE_HIDDEN | EFI_FILE_SYSTEM);
	
	PRINT(u"%xh (%r)\n", stat, stat);
	
	path = __GetVarPath(fileHandle, &size);
	
	path[size/2] = L'\0';
	
	return path;
}


UINT8 GetECNum(EFI_FILE_HANDLE handle)
{
	UINT64 size = FileSize(handle);
	UINT8* buf = AllocateZeroPool(size);
	
	uefi_call_wrapper(handle->Read, 3, handle, &size, buf);
	
	return buf[0];
}

void DelFlashState(){
	EFI_STATUS stat;
	
	PRINT(L"SETFLASHSTATE\n");
	
	stat = uefi_call_wrapper(RT->SetVariable, 5, L"SlbFlashState", SLB_UUID, 0, 0, NULL);
	
	PRINT(u"%xh (%r)\n", stat, stat);	
}

void SetFlashState(CHAR16* value)
{
	EFI_STATUS stat;
	UINT32 neededSize = 2;
	
	PRINT(L"SETFLASHSTATE\n");
	
	stat = uefi_call_wrapper(RT->SetVariable, 5, L"SlbFlashState", SLB_UUID, EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, &neededSize, value);
	
	PRINT(u"%xh (%r)\n", stat, stat);

}

UINT8 GetFlashState()
{
	UINT8* buf = AllocateZeroPool(2);
	EFI_STATUS stat;
	UINT32 neededSize = 2;
	UINT32 i;
	
	PRINT(L"GETFLASHSTATE\n");

	stat = uefi_call_wrapper(RT->GetVariable, 5, L"SlbFlashState", SLB_UUID, EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, &neededSize, buf);
	
	PRINT(L"%d\n", neededSize);
	
	PRINT(u"%xh (%r)\n", stat, stat);
	
	if(stat == 1){
		SetFlashState(L"0");
		buf[0] = 0+ '0';
	}
	if(buf[0] != 0 && buf[0] != 1){
		DelFlashState();
		SetFlashState(L"0");
	}
	
	buf[0] += '0';
	buf[1] = '\0';
	
	return buf[0];
}

// END UTILS

EFI_STATUS EFIAPI efi_main(EFI_HANDLE imgHandle, EFI_SYSTEM_TABLE* sysTable)
{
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
	
	if(GetFlashState() == 0){
		SetFlashState(L"1");
	}
	
	vol = GetVolume(sysTable->BootServices, imgHandle);
	
	PRINT(L"POST-GET-VOLUME\n");
	
	if(vol == NULL)
		PRINT(L"Volume not found!\n");
	else{
	CHAR16 ec[80] = {'\0'};
	CHAR16* basePath = GetVarPath(vol);
	
	PRINT(L"OPEN EC path\n");
	
	StrCat(ec, L"efi\\");
	StrCat(ec, basePath);
	StrCat(ec, L"\\");
	StrCat(ec, L"ECnum.text");
	
	PRINT(ec);
	
	stat = uefi_call_wrapper(vol->Open, 5, vol, &EChandle, ec, EFI_FILE_MODE_READ,\
	EFI_FILE_READ_ONLY | EFI_FILE_HIDDEN | EFI_FILE_SYSTEM);
	
	PRINT(u"%xh (%r)\n", stat, stat);
		
	PRINT(L"POST-File-OPEN\n");
	
	PRINT(L"INFO\n");
	PRINT(L"VOL :%d\n", (unsigned long) vol);
	PRINT(L"Handle :%d\n", (unsigned long) EChandle);	
	PRINT(L"Textfile :%d\n", (unsigned long) ec);			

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
	
	stat = uefi_call_wrapper(RT->SetVariable, 5, L"BootNext", SLB_UUID, EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, 16, BootNext);

	PRINT(L"POST-Set-var\n");
	
	PRINT(L"%d\n",stat);
	
	neededSize = 20;

	stat = uefi_call_wrapper(RT->GetVariable, 5, L"BootNext", SLB_UUID, EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, &neededSize, BootNext);
	
	PRINT(L"%d\n",stat);	
		
	PRINT(BootNext);
	
	uefi_call_wrapper(EChandle->Close, 1, EChandle);
	uefi_call_wrapper(vol->Close, 1, vol);	
	}
	return EFI_SUCCESS;
}
