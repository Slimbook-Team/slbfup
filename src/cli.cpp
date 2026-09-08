#include "cli.h"
#include "debug.h"
#include "dev.h"
#include "dl.h"
#include "file.h"
#include "json.h"

#include <slimbook.h>

#include <iostream>
#include <string>
#include <cstring>
#include <ctime>


char* product = (char*)slb_info_product_name();
char* bios = (char*)slb_info_bios_version();
char* ec = (char*)slb_info_ec_firmware_release();
char* datafile;
char* devpath;
char* devpart;

void show_help()
{
	std::cout<<"Slimbook Firmware Updater"<<std::endl;
	std::cout<<"Usage: slbfup ..."<<std::endl;
	std::cout<<"Commands:"<<std::endl;
	std::cout<<"device: specifies the device path, by default it probes for mounts to find the device"<<std::endl;
	#ifdef DEBUG
	std::cout<<"datafile: overrides datafile (internal tests, uses file:// instead of https://)"<<std::endl;
	#endif
}

int main(int argc, char** argv)
{
	std::string command;
	std::string cmdarg;
	int i;
	int ret;
	
	std::cout<<"BIOS: "<<bios<<std::endl;
	std::cout<<"EC: "<<ec<<std::endl;
	
	std::srand(std::time({}));

	if(argc < 2){
		show_help();
		return 0;
	}
		
	for(i = 0; i < argc; i++){
		command = argv[i];

		if(command.compare("device") == 0){
			cmdarg = argv[i+1];
			
			if(!cmdarg.empty()){
				devpath = cmdarg.data();
			}
		}
		if(command.compare("datafile") == 0){
			datafile = argv[i+1];
		}
		
	}
	
	if(devpath == NULL || devpart == NULL){
		DEBUG_PRINT("DEVPATH NULL!, probing");
		devpath = getESPDev().data();
		devpart = getESPPart().data();
		DEBUG_PRINT(devpath);
	}
		
	if(datafile == NULL)
		DEBUG_PRINT("datafile NULL!");
		
	download_ver();
	download_bios();
	ret = create_entry();
	
	if(ret){
		DEBUG_PRINT("efibootmgr did not exit with 0");
		DEBUG_PRINT(ret);
	}
	
	return 0;
}
