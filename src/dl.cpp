// SPDX-FileCopyrightText: 2026 Slimbook. <dev@slimbook.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "slbfup.h"
#include "dl.h"
#include "cli.h"
#include "comp.h"
#include "debug.h"

#include <cstring>

#include <curl/curl.h>

char* slug = (char*)std::calloc(1, 6);
char* slug2 = (char*)std::calloc(1,15);

void download_bios(std::string datafile){
	std::string tmp;
	std::string curlURL;
	CURL* curl = curl_easy_init();
	CURLcode res;
	FILE* f;
	int num;
	int stat;
	
	curlURL = datafile;
		
	if(curlURL.empty()){
		std::cout << "Error downloading BIOS" << std::endl;
		exit(1);		
	}
	
	num = std::rand() % 10000;
	tmp = "/tmp/";
	
	std::snprintf(slug, 6, "%d", num);
	
	tmp += slug;

	curlURL += slbfup::product;
	
	curlURL += ".tar";
	tmp = ".tar";
	
	DEBUG_PRINT(curlURL);
	DEBUG_PRINT(tmp);
	DEBUG_PRINT(num);
	
	if(curl){
		f = fopen(tmp.data(), "wb");
		curl_easy_setopt(curl, CURLOPT_URL, curlURL.data());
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
	
	stat = extract(tmp.data(), slug);
	
	if(stat)
		DEBUG_PRINT("ERROR in extract");
}

void download_ver(std::string datafile){
	std::string tmp;
	std::string curlURL;
	CURL* curl = curl_easy_init();
	CURLcode res;
	FILE* f;
	int num;
	
	DEBUG_PRINT("START!");

	num = std::rand() % 10000;
	
	curlURL = datafile;
	curlURL += "bios.json";
	tmp = "/tmp/bios.json";
	
	std::snprintf(slug2, 7, "%d", num);
	tmp += slug2;
	
	DEBUG_PRINT(curlURL);
	DEBUG_PRINT(tmp);
	
	if(curl){
		f = fopen(tmp.data(), "wb");
		curl_easy_setopt(curl, CURLOPT_URL, curlURL.data());
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, f);
		res = curl_easy_perform(curl);
		DEBUG_PRINT("RES");
		DEBUG_PRINT(res);
		fclose(f);
		curl_easy_cleanup(curl);
		
		if(res != CURLE_OK){
			std::cout << "Error downloading version" << std::endl;
			exit(1);
		}
	}
}
