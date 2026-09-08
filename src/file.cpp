#include "file.h"
#include "cli.h"
#include "cmd.h"
#include "debug.h"
#include "dl.h"

#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <regex>
#include <string>

#define efi_entry_name "BAU"
#define SLB_FOLDER_EFI "SLBFUP"

static void __set_boot_next(void);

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
	
	std::filesystem::path entry_dir = std::filesystem::path((type == ENTRY_PATH_BOOT ?  "/boot/efi/" : "/efi/") + std::string("EFI/") + +SLB_FOLDER_EFI+ "/"+ std::string(dir));
	std::filesystem::path src = std::filesystem::path(fullpath);
	
	DEBUG_PRINT((type == ENTRY_PATH_BOOT ?  "/boot/efi/" : "/efi/") + std::string("EFI/") + SLB_FOLDER_EFI 
	 "/" + std::string(dir));
		
	std::free(fullpath);
	std::free(slug);
	
	DEBUG_PRINT("copy");
	DEBUG_PRINT(src.parent_path());
	
	DEBUG_PRINT("entry");
	DEBUG_PRINT(entry_dir.parent_path());
	
	DEBUG_PRINT("copying..");
	std::filesystem::copy(src, entry_dir, std::filesystem::copy_options::recursive);
	DEBUG_PRINT("copied..");
}

static void __setInfoDir(std::filesystem::path* upd, enum _ENTRY_PATH* type, std::filesystem::path path, char* entry_name){
	std::filesystem::path slbFolder = std::filesystem::path(path.string()+"/EFI/"+SLB_FOLDER_EFI);
	
	if(!std::filesystem::exists(slbFolder)){
		std::filesystem::create_directory(slbFolder);
	}
	
	*upd = std::filesystem::path(path.string()+"/EFI"+SLB_FOLDER_EFI+std::string(entry_name)); 
	*type = path.string() == "/boot/efi" ? ENTRY_PATH_BOOT : ENTRY_PATH_EFI;
	
	
	std::filesystem::create_directory(*upd);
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
		__setInfoDir(&upd, &type, boot, entry_name);
	}
	else if(std::filesystem::exists(efi)){
		__setInfoDir(&upd, &type, efi, entry_name);
	}
	else{
		return 0;
	}
	
	copy_data(type, entry_name);
	
	std::strcat(path, "/EFI/");
	std::strcat(path, SLB_FOLDER_EFI);
	std::strcat(path, "/");
	std::strcat(path, entry_name);
	std::strcat(path, "/boot");
	std::strcat(path, "/bootX64.efi");
		
	DEBUG_PRINT("PREVEC");
	
	DEBUG_PRINT(path);
	
	v.push_back(path);

	DEBUG_PRINT("DEVICE");
	DEBUG_PRINT(devpath);
	
	v.push_back("-d");
	v.push_back(devpath);
	
	v.push_back("-p");
	v.push_back(devpart);
	
	DEBUG_PRINT("PART");
	DEBUG_PRINT(devpart);

	std::free(entry_name);
	
	DEBUG_PRINT("PRECMD");
	
	ret = run_cmd("efibootmgr", v);
	
	DEBUG_PRINT("EFIBOOTMGR add entry exit code");
	DEBUG_PRINT(ret);
	
	__set_boot_next();
	
	std::free(path);
	
	return ret;
}

static void __set_boot_next(){
	std::smatch m;
	char* buf;
	int len;
	int ret;
	int dummy;
	std::string entry_num = ".*";
	std::string buf2;
	int i;
	FILE* p;
	
	entry_num += std::string(efi_entry_name);
	entry_num += ".*\n?";
	
	{
		std::regex entry(entry_num);
	
		p = run_cmd2("efibootmgr");
		
		DEBUG_PRINT(p);
		
		return;
		
		if(p){
			std::fseek(p, 0, SEEK_END);
			len = std::ftell(p);
		
			std::fseek(p, 0, SEEK_SET);
		
			buf = (char*)calloc(1, len);
			
			DEBUG_PRINT("len");
			DEBUG_PRINT(len);
			
			for(i = 0; i < len; i++){
				DEBUG_PRINT(buf[i]);
			}
			
		
			if(buf){
				dummy = std::fread(buf, 1, len, p);
			}
			
			buf2 = std::string(buf);
		}
		
		pclose(p);
	
		if(std::regex_search(buf2, m, entry)){
			std::regex num("^(.+)*");
			
			DEBUG_PRINT(m[0]);
		
			if(std::regex_search(buf2, m, entry)){
				std::vector<std::string> v = {"-n", m[0]};
				int i;
				
				ret = run_cmd("/usr/bin/efibootmgr", v);
				
				if(ret){
					DEBUG_PRINT("EFIBOOTMGR set next boot exit code");
					DEBUG_PRINT(ret);
				}
				
			}
		}
	}
	
	std::free(buf);
}
