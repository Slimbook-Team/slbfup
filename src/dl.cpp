#include "dl.h"
#include "cli.h"
#include "comp.h"
#include "debug.h"

#include <cstring>

#include <curl/curl.h>

char* slug = (char*)std::calloc(1, 6);

void download_bios(){
	CURL* curl = curl_easy_init();
	char* url = datafile;
	FILE* f;
	char* tmp = (char*)std::calloc(1, 30);
	int num;
	int stat;
	
	num = std::rand() % 10000;
	std::strcat(tmp, "/tmp/");
	std::snprintf(slug, 6, "%d", num);
	
	std::strncat(tmp, slug, 6);

	std::strcat(url, product);
	std::strcat(url, ".tar.gz");
	std::strcat(tmp, ".tar.gz");
	
	DEBUG_PRINT(url);
	DEBUG_PRINT(tmp);
	DEBUG_PRINT(num);
	
	if(curl){
		f = fopen(tmp, "wb");
		curl_easy_setopt(curl, CURLOPT_URL, url);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, f);
		curl_easy_perform(curl);
		fclose(f);
	}
	
	stat = extract(tmp, slug);
	
	if(stat)
		DEBUG_PRINT("ERROR in extract");
}
