#include "dl.h"
#include "cli.h"
#include "comp.h"
#include "debug.h"

#include <cstring>

#include <curl/curl.h>

char* slug = (char*)std::calloc(1, 6);

void download_bios(){
	CURL* curl = curl_easy_init();
	CURLcode res;
	char* url = datafile;
	FILE* f;
	char* tmp = (char*)std::calloc(1, 30);
	int num;
	int stat;
	
	if(url == NULL){
		std::cout << "Error downloading BIOS" << std::endl;
		exit(1);		
	}
	
	num = std::rand() % 10000;
	std::strcat(tmp, "/tmp/");
	std::snprintf(slug, 6, "%d", num);
	
	std::strncat(tmp, slug, 6);

	std::strcat(url, product);
	std::strcat(url, ".tar");
	std::strcat(tmp, ".tar");
	
	DEBUG_PRINT(url);
	DEBUG_PRINT(tmp);
	DEBUG_PRINT(num);
	
	if(curl){
		f = fopen(tmp, "wb");
		curl_easy_setopt(curl, CURLOPT_URL, url);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, f);
		res = curl_easy_perform(curl);
		DEBUG_PRINT("RES");
		DEBUG_PRINT(res);
		fclose(f);
		curl_easy_cleanup(curl);
		
		if(res != CURLE_OK){
			std::cout << "Error downloading BIOS" << std::endl;
			exit(1);
		}
	}
	
	stat = extract(tmp, slug);
	
	if(stat)
		DEBUG_PRINT("ERROR in extract");
}
