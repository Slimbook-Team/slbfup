#include <slimbook.h>
#include "cli.h"
#include "debug.h"
#include "dl.h"
#include "file.h"

#include <iostream>
#include <string>
#include <cstring>
#include <ctime>


char* product = (char*)slb_info_product_name();
char* bios = (char*)slb_info_bios_version();
char* ec = (char*)slb_info_ec_firmware_release();
char* datafile;

void show_help()
{
	std::cout<<"Slimbook Firmware Updater"<<std::endl;
	std::cout<<"Usage: slbfup ..."<<std::endl;
	std::cout<<"Commands:"<<std::endl;
	#ifdef DEBUG
	std::cout<<"datafile: overrides datafile (internal tests, uses file:// instead of https://)"<<std::endl;
	#endif
}

int main(int argc, char** argv)
{
	std::string command;
	
	std::cout<<"BIOS: "<<bios<<std::endl;
	std::cout<<"EC: "<<ec<<std::endl;
	int i ;
	
	std::srand(std::time({}));

	if(argc < 2){
		show_help();
		return 0;
	}
	else
		command = argv[1];
	
	if(command.compare("datafile") == 0){
		if(argc < 3){
			show_help();
			return 0;
		}
		else{
			datafile = argv[2];
		}
	}
	
	if(datafile == NULL)
		DEBUG_PRINT("datafile NULL!");
			
	download_bios();
	create_entry();
			
	return 0;
}
