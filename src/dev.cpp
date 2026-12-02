// SPDX-FileCopyrightText: 2026 Slimbook. <dev@slimbook.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "dev.h"
#include "debug.h"

#include "mntent.h"

#include <cctype>
#include <cstdlib>
#include <string>

static std::string __getESPMount(){
	struct mntent* ent;
	FILE* mounts;
	std::string ESP;
	
	mounts = setmntent("/proc/mounts", "r");
	
	if(!mounts){
		return NULL;
	}
	
	while((ent = getmntent(mounts)) != NULL){
		std::string probe;
		
		probe = std::string(ent->mnt_dir);
		
		if(probe.compare("/boot/efi") == 0 || probe.compare("/EFI/") == 0){
			return std::string(ent->mnt_fsname);
		}
	}
	
	return NULL;
}

std::string getESPPart(){
	DEBUG_PRINT("getESPPart");
	
	std::string full = __getESPMount();
	std::string part = full.substr(full.size() - 1, 1);

	return part;
}

std::string getESPDev(){
	DEBUG_PRINT("getESPDev");
	
	std::string full = __getESPMount();
	std::string dev = full.substr(0, full.size() - 2);
	
	
	if(!std::isdigit(dev.at(dev.size() -1))){
		dev = full.substr(0, full.size() - 1);
	}
		
	return dev;
}

