#ifndef DL_H
#define DL_H

#include <string>

void download_bios(std::string datafile);
void download_ver(std::string datafile);

extern char* slug;
extern char* slug2;

#define VER_PATH "/tmp/bios.json"

#endif
