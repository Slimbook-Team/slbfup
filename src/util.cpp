#include "util.h"

#include <cstdio>

char* get_file_str(std::string path)
{
	char* buf = (char*)std::calloc(0, 2048);
	FILE* f;
	size_t size;
	char c;
	int i;

	if(path.empty())
		return NULL;
	
	f = fopen(path.data(), "r");
	std::fseek(f, 0, SEEK_END);
	size = std::ftell(f);
	std::fseek(f, 0, 0);
	
	i = 0;
	
	while(size-- != 0 || (c = fgetc(f) != EOF))
		buf[i++] = c;
		
	std::fclose(f);
	
	return buf;
}
