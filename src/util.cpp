#include "util.h"
#include "debug.h"

#include <cstdio>

std::string get_file_str(std::string path)
{
	std::string buf = "";
	FILE* f;
	size_t size;
	char c;
	int i;

	if(path.empty())
		return NULL;
		
	DEBUG_PRINT(path);
	
	f = fopen(path.data(), "r");
	std::fseek(f, 0, SEEK_END);
	size = std::ftell(f);
	std::fseek(f, 0, 0);
	
	i = 0;
	
	while(size-- != 0 || (c = fgetc(f) != EOF)){
		DEBUG_PRINT((char)c);
		buf += (char)c;
	}
		
	std::fclose(f);
	
	return buf;
}
