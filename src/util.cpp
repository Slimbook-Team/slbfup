// SPDX-FileCopyrightText: 2026 Slimbook. <dev@slimbook.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "util.h"
#include "debug.h"

#include <cstdio>
#include <vector>

std::string get_file_str(std::string path)
{
	std::string ret;
	FILE* f;
	size_t size;
	int dummy;

	if(path.empty())
		return NULL;
		
	DEBUG_PRINT(path);
	
	f = fopen(path.data(), "r");
	std::fseek(f, 0, SEEK_END);
	size = std::ftell(f);
	std::fseek(f, 0, SEEK_SET);
	
	{
		std::vector<char> buf(size);
	
		DEBUG_PRINT("FILE SIZE");
		DEBUG_PRINT(size);
	
		dummy = std::fread(buf.data(), sizeof(char), buf.size(), f);
	
		ret = std::string(buf.begin(), buf.end());
	}
		
	std::fclose(f);
	
	return ret;
}
