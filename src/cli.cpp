#include "slbfup.h"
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

#define REPO_URL "https://raw.githubusercontent.com/Slimbook-Team/slbfup/refs/heads/main/data/"

void show_help()
{
	std::cout<<"Slimbook Firmware Updater"<<std::endl;
	std::cout<<"Usage: slbfup ..."<<std::endl;
	std::cout<<"Commands:"<<std::endl;
	std::cout<<"force: forces update, by default it prevents updating if you are already up to date"<<std::endl;
	std::cout<<"device: specifies the device path, by default it probes for mounts to find the device"<<std::endl;
	#ifdef DEBUG
	std::cout<<"datafile: overrides datafile (internal tests, uses file:// instead of https://)"<<std::endl;
	#endif
}

int main(int argc, char** argv)
{
	std::string command;
	std::string cmdarg;
	std::string datafile;

	slbfup::product = slb_info_product_name();
	slbfup::bios = slb_info_bios_version();
	slbfup::ec = slb_info_ec_firmware_release();

	int ret;
	bool force = false;
	
	std::cout<<"BIOS: "<<slbfup::bios<<std::endl;
	std::cout<<"EC: "<<slbfup::ec<<std::endl;
	
	std::srand(std::time({}));
	
	if (argc < 2) {
		show_help();
		return 0;
	}

	for (int i = 0; i < argc; i++) {
		command = argv[i];

		if (command.compare("device") == 0) {
			cmdarg = argv[i+1];
			
			if (!cmdarg.empty()) {
				slbfup::devpath = cmdarg;
			}
		}

		if (command.compare("datafile") == 0) {
			datafile = argv[i+1];
			DEBUG_PRINT("Using user provided datafile");
		}

		if (command.compare("force") == 0) {
			force = true;
		}
		
	}
	if (force) {
		DEBUG_PRINT("Forced update..");
	}

	if (slbfup::devpath.empty() || slbfup::devpart.empty()) {
		DEBUG_PRINT("DEVPATH NULL!, probing");
		slbfup::devpath = getESPDev();
		slbfup::devpart = getESPPart();
	}

	if (datafile.empty()) {
		datafile = REPO_URL;
	}	
	
	download_ver(datafile);
	
	if (!qualified_for_update() && !force) {
		std::cout<<"No updates needed"<<std::endl;
		return 0;
	}
		
	download_bios(datafile);
	ret = create_entry();
	
	if (ret) {
		DEBUG_PRINT("efibootmgr did not exit with 0");
		DEBUG_PRINT(ret);
	}
	
	return 0;
}
