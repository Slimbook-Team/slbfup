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
int lastbiosver;
int lastecver;

#define CONF_PATH "/.config/slbfup"

static std::string getNamePath()
{
	return geteuid() == 1000 ? "/root/" : "/home/"+std::string(getenv("SUDO_USER"));
	
}

static void __write_to_conf(int type)
{
	FILE* f;
	std::string path = getNamePath();	
	path += CONF_PATH;	
	path += "/slbver.cnf";
	
	f = std::fopen(path.data(), "r+");
	
	
}

static int __populate_bios_no()
{
	static int lastBIOSId;
	static int lastECId;
		
	struct json_object* o;
	std::string str = get_file_str(VER_PATH+std::string(slug2));
	size_t len;
	
	o = json_tokener_parse(str.data());
	
	len = json_object_object_length(o);
	
	DEBUG_PRINT("JSON start");
	
	{
		static int id;
	
		struct json_object* o2;
		struct json_object* o3;
		struct json_object* o4;
		struct json_object* o5;
		size_t len = json_object_object_length(o);
		int i = 0;
		int j = 0;
		int isEC;
		
		json_object_object_foreach(o, key, val){
			isEC = strcmp(key, "BIOS");
			
			for(i = 0; i < json_object_array_length(val); i++){
				o2 = json_object_array_get_idx(val, i);
				
				json_object_object_foreach(o2, key1, val1){
					if(strcmp("product", key1) == 0){
						std::string prod = json_object_get_string(val1);
						
						if(!prod.compare(product)){	
							json_object_object_get_ex(o2, "versions", &o4);
							
							for(j = 0; j < json_object_array_length(o4); j++){
								o5 = json_object_array_get_idx(o4, j);
								
								json_object_object_foreach(o5, key3, val3){							
									if(strcmp("id", key3) == 0){
										id = json_object_get_int(val3);
									}
									if(strcmp("version", key3) == 0){ 			
										if(!isEC){									
											if(bios.compare(json_object_get_string(val3)) == 0){
												biosver = id;
											}
											if(lastBIOSId < id){
												lastBIOSId = id;
											}
										}
										else{
											if(ec.compare(json_object_get_string(val3)) == 0){
												ecver = id;
											}
											if(lastECId < id){
												lastECId = id;
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}	

	return lastBIOSId > biosver || lastECId > ecver ? 1 : 0;
}

static int __get_bios_num()
{
	FILE* f;
	std::size_t len;
	int res = -1;
	std::string path = getNamePath();
		
	path += CONF_PATH;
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
	
	
}

int qualified_for_update(){
	int res = __populate_bios_no();
	
	return 0;
}
