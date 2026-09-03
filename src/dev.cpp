#include "dev.h"
#include "debug.h"

#include "mntent.h"

#include <string>
#include <cstdlib>

std::string getESPMount(){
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
