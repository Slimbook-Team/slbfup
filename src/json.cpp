// SPDX-FileCopyrightText: 2026 Slimbook. <dev@slimbook.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "slbfup.h"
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

std::string biosSTR;
std::string ecSTR;

static int __get_bios_no()
{
	static int lastBIOSId = 0;
	static int lastECId = 0;
	static int biosver;
	static int ecver;	
	static int lastbiosver;
	static int lastecver;
		
	struct json_object* o;
	std::string str = get_file_str(VER_PATH+std::string(slug2));
	size_t len;
	
	o = json_tokener_parse(str.data());
	
	len = json_object_object_length(o);
	
	DEBUG_PRINT("JSON start");
	
	{
		static int id = -1;
	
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
						
						if(!prod.compare(slbfup::product)){
							json_object_object_get_ex(o2, "versions", &o4);
							
							for(j = 0; j < json_object_array_length(o4); j++){
								o5 = json_object_array_get_idx(o4, j);
								
								json_object_object_foreach(o5, key3, val3){							
									if(strcmp("id", key3) == 0){
										id = json_object_get_int(val3);
									}
									if(strcmp("version", key3) == 0){ 			
										if(!isEC){									
											if(slbfup::bios.compare(json_object_get_string(val3)) == 0){
												biosSTR = json_object_get_string(val3);
												biosver = id;
											}
											if(lastBIOSId < id){
												lastBIOSId = id;
											}
										}
										else{
											if(slbfup::ec.compare(json_object_get_string(val3)) == 0){
												ecSTR = json_object_get_string(val3);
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

int qualified_for_update(){
	return __get_bios_no();
}
