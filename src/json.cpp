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

int biosver;
int ecver;

static std::string getNamePath()
{
	return geteuid() == 1000 ? "/root/" : "/home/"+std::string(getenv("SUDO_USER"));
	
}

static int __populate_bios_no(bool fallback)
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
	
	len = json_object_object_length(o);
	
	DEBUG_PRINT("JSON start");
	
	{
		struct json_object* o2;
		struct json_object* o3;
		size_t len = json_object_object_length(o);
		int i = 0;
		
		DEBUG_PRINT("JSON LEN");
		DEBUG_PRINT(len);
		
		
		json_object_object_foreach(o, key, val){
			DEBUG_PRINT(json_object_get_type(val));
			
			o2 = json_object_array_get_idx(val, i++);
			
			DEBUG_PRINT(json_object_get_string(o2));
			
			json_object_object_foreach(o2, key1, val1){
				bool match = false;
				
				DEBUG_PRINT(key1);
				DEBUG_PRINT(json_object_get_string(val1));
				DEBUG_PRINT(product);
				
				DEBUG_PRINT("compare");
				DEBUG_PRINT(product.compare(json_object_get_string(val1)));
				
				match = strcmp("product", key1) == 0 && product.compare(json_object_get_string(val1)) == 0 ? true : false;
				
				DEBUG_PRINT(match);
				
				if(match){
					o3 = json_object_get(o2);
				}
			}
		}
		
		DEBUG_PRINT(o3);
			
		if(json_object_get_type(o3)){
			struct json_object* o4; 
				
			DEBUG_PRINT("versions start");
				
			json_object_object_get_ex(o3, "versions", &o4);
				
			DEBUG_PRINT(json_object_get_type(o4));
				
			i = 0;
			
			DEBUG_PRINT("pre o5");
			
			json_object_object_foreach(o4, key3, val3){
				struct json_object* o5;
				
				DEBUG_PRINT("o5");
				
				o5 = json_object_array_get_idx(val3, i++);
				
				DEBUG_PRINT(json_object_get_string(o5));
			}
		}
	}
	
	exit(1);
	return 0;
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
	
	return biosver = res;
}

int qualified_for_update(){
	int num = __get_bios_num();	
	
	if(num == -1){
		__populate_bios_no(true);
	}
	
	//__populate_bios_no(false);
		
	return num;
}
