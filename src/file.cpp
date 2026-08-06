#include "file.h"
#include "cli.h"
#include "cmd.h"
#include "debug.h"

#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <string>

enum _ENTRY_PATH
{
	ENTRY_PATH_BOOT,
	ENTRY_PATH_EFI,
};

void copy_data(enum _ENTRY_PATH type, const char* dir)
{
	DEBUG_PRINT("COPY DATA");
	DEBUG_PRINT(efipath);
	char* fullpath = efipath;
	std::strcat(fullpath, product);
	DEBUG_PRINT(fullpath);
	std::filesystem::path entry_dir = std::filesystem::path((type == ENTRY_PATH_BOOT ?  "/boot/efi" : "/efi") + std::string(dir));
	std::filesystem::path src = std::filesystem::path(fullpath);
	
	std::filesystem::copy(src, entry_dir);
}

int create_entry()
{
	std::filesystem::path boot = std::filesystem::path("/boot/efi");
	std::filesystem::path efi = std::filesystem::path("/EFI");
	std::filesystem::path upd;
	char entry_name[30] = {};
	char* path = NULL;
	enum _ENTRY_PATH type;
	std::vector<std::string> v = {"-c", "-L", "BOOT", "-l"};
	
	std::strcat(entry_name, product);
	std::strcat(entry_name, bios);
	std::strcat(entry_name, ec);
	std::strcat(entry_name, std::to_string(std::rand()).c_str());
	
	DEBUG_PRINT(entry_name);
	
	if(std::filesystem::exists(boot)){
		type = ENTRY_PATH_BOOT;
		upd = std::filesystem::path(boot.string()+"/"+std::string(entry_name)); 
	}
	else if(std::filesystem::exists(efi)){
		type = ENTRY_PATH_EFI;
		upd = std::filesystem::path(efi.string()+"/"+std::string(entry_name)); 
	}
	else{
		return 0;
	}
	
	std::filesystem::create_directory(upd);
		
	copy_data(type, entry_name);
	
	std::strcat(path, "\\EFI\\");
	std::strcat(path, entry_name);
	std::strcat(path, "\\boot\\bootX64.efi");
	
	v.push_back(path);
	
	return run_cmd("/usr/bin/efibootmgr", v);
}
