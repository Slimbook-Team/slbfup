#include "json.h"
#include "cli.h"
#include "debug.h"
#include "dl.h"
#include "util.h"

#include <json.h>
#include <json_visit.h>
#include <unistd.h>

#include <sys/stat.h>

#include <cstring>

static char* __curKeyC;
static int __curKeyI;

int ver;

static std::string getNamePath()
{
	return geteuid() == 1000 ? "/root/" : "/home/"+std::string(getenv("SUDO_USER"));
	
}

static int get_keyC(json_object* o, int flags, json_object* parent, const char* key, size_t* idx, void* userarg){
	__curKeyC = (char*)key;
	
	return JSON_C_VISIT_RETURN_STOP;
}

static int get_keyI(json_object* o, int flags, json_object* parent, const char* key, size_t* idx, void* userarg){
	__curKeyI = std::atoi(key);
	
	return JSON_C_VISIT_RETURN_STOP;
}


static int __get_latest_bios_no()
{
	json_object* o;
	std::string str = get_file_str(VER_PATH+std::string(slug2));
	size_t len;
	size_t len2;
	int i;
	int j;
	int no = -1;
	int currentNo = -1;
	
	o = json_tokener_parse(str.data());
	
	len = json_object_array_length(o);
	
	DEBUG_PRINT("JSON start");
	
	for(i = 0; i < len; i++){
		char* key;
		json_object* prod_entry;
		json_object* bios_entry;
		
		prod_entry = json_object_array_get_idx(o, i);
		
		DEBUG_PRINT("Prod entry");
		
		json_c_visit(prod_entry, 0, get_keyC, NULL);
		
		key = __curKeyC;
		
		DEBUG_PRINT(key);
		
		len2 = json_object_array_length(prod_entry);
		
		if(!strcmp(product.data(), key))
			continue;
		
		for(j = 0; j < len2; j++){
			if(j == len2){
				json_c_visit(prod_entry, 0, get_keyI, NULL);
				break;
			}
			
			bios_entry = json_object_array_get_idx(prod_entry, j);
			
			if(strcmp(bios.data(), json_object_get_string(bios_entry))){
				 json_c_visit(prod_entry, 0, get_keyC, NULL);
			}
		}
		
		if(currentNo != -1)
			break;
	}
	
	return ver = __curKeyI;
}

static int __get_bios_num()
{
	FILE* f;
	std::size_t len;
	int res = -1;
	std::string path = getNamePath();
		
	path += "/.config/slbfup";
	mkdir(path.data(), S_IRWXU | S_IRWXG | S_IRWXO);

	path += "/slbver.cnf";
	f = std::fopen(path.data(), "a");

	
	len = std::ftell(f);
	
	if(!len)
		return res;
		
	std::fseek(f,0, 0);

	res = std::fgetc(f);
	
	if(res != EOF)
		res = res - '0';
	
	std::fclose(f);
	
	return ver = res;
}

int qualified_for_update(){
	int num = __get_bios_num();

	//fallback to bios compare
	if(num == -1)
		num = __get_latest_bios_no();
		
	return num;
}
