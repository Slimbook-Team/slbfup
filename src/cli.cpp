#include <slimbook.h>
#include "cli.h"
#include "file.h"
#include "debug.h"

#include <iostream>
#include <string>
#include <cstring>
#include <curl/curl.h>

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

void download_bios(){
	CURL* curl = curl_easy_init();
	char* url = datafile;
	FILE* f;
	char tmp[10] = "/tmp/";
	char slug[6];
	int num;
	
	num = std::rand() % 10000;
	
	std::snprintf(slug, 6, "%d", num);
	
	std::strncat(tmp, slug, 6);
	std::strcat(url, product);
	std::strcat(url, ".tar.gz");
	
	DEBUG_PRINT(tmp);
	DEBUG_PRINT(num);
	
	
	if(curl){
		f = fopen(tmp, "wb");
		curl_easy_setopt(curl, CURLOPT_URL, url);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, f);
		curl_easy_perform(curl);
		fclose(f);
	}
}

int main(int argc, char** argv)
{
	std::string command;
	
	std::cout<<"BIOS: "<<bios<<std::endl;
	std::cout<<"EC: "<<ec<<std::endl;
	int i ;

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
			
	return 0;
}
