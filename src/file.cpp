#include "file.h"
#include "cli.h"
#include "cmd.h"
#include "debug.h"
#include "dl.h"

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
	char* fullpath = (char*)calloc(1, 50 + std::strlen(slug) + std::strlen(product));
	
	std::strcat(fullpath, "/tmp/");
	std::strcat(fullpath, slug);
	std::strcat(fullpath, "/");
	std::strcat(fullpath, product);
	DEBUG_PRINT(fullpath);
	
	std::filesystem::path entry_dir = std::filesystem::path((type == ENTRY_PATH_BOOT ?  "/boot/efi/" : "/efi/") + std::string("EFI/") + std::string(dir));
	std::filesystem::path src = std::filesystem::path(fullpath);
	
	DEBUG_PRINT((type == ENTRY_PATH_BOOT ?  "/boot/efi/" : "/efi/") + std::string("EFI/") + std::string(dir));
		
	std::free(fullpath);
	std::free(slug);
	
	DEBUG_PRINT("copy");
	DEBUG_PRINT(src.parent_path());
	
	DEBUG_PRINT("entry");
	DEBUG_PRINT(entry_dir.parent_path());
	
	std::filesystem::copy(src, entry_dir, std::filesystem::copy_options::recursive);

}

int create_entry()
{
	std::filesystem::path boot = std::filesystem::path("/boot/efi");
	std::filesystem::path efi = std::filesystem::path("/EFI");
	std::filesystem::path upd;
	char* entry_name = (char*)calloc(1, 50);
	char* path = (char*)calloc(1, 80);
	enum _ENTRY_PATH type;
	std::vector<std::string> v = {"-c", "-L", "BAU", "-l"};
	int ret;
	
	std::strcat(entry_name, product);
	std::strcat(entry_name, bios);
	std::strcat(entry_name, ec);
	std::strcat(entry_name, std::to_string(std::rand()).c_str());
	
	DEBUG_PRINT(entry_name);
	
	if(std::filesystem::exists(boot)){
		type = ENTRY_PATH_BOOT;
		upd = std::filesystem::path(boot.string()+"/EFI/"+std::string(entry_name)); 
	}
	else if(std::filesystem::exists(efi)){
		type = ENTRY_PATH_EFI;
		upd = std::filesystem::path(efi.string()+"/EFI/"+std::string(entry_name)); 
	}
	else{
		return 0;
	}
	
	std::filesystem::create_directory(upd);
		
	copy_data(type, entry_name);
	
	std::strcat(path, "\\EFI\\");
	std::strcat(path, entry_name);
	std::strcat(path, "\\boot");
	std::strcat(path, "\\bootX64.efi");
		
	DEBUG_PRINT("PREVEC");
	
	DEBUG_PRINT(path);
	
	v.push_back(path);
	
	v.push_back("-d");
	v.push_back(devpath);
	
	std::free(path);
	
	DEBUG_PRINT("ARGS");
	
	for(std::string n: v){
		DEBUG_PRINT(n);	
	}	
	
	DEBUG_PRINT("PRECMD");
	
	ret = run_cmd("/usr/bin/efibootmgr", v);
	
	DEBUG_PRINT("EFIBOOTMGR exit code");
	DEBUG_PRINT(ret);
	
	std::free(entry_name);
	
	return ret;
}
