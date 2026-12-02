// SPDX-FileCopyrightText: 2026 Slimbook. <dev@slimbook.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "cmd.h"
#include "debug.h"

#include "unistd.h"

#include <errno.h>
#include <fcntl.h>
#include <sys/wait.h>

#include <cstring>
#include <iostream>
#include <string>
#include <vector>

#define SETUID(x) do{\
		int stat = setuid(0);\
		\
		if(stat == -1){\
		DEBUG_PRINT("root set failed:");\
		DEBUG_PRINT(errno);\
		}\
	}while(0)

static void __printCmd(char** argv){
	int i = 0;
	
	while(argv[i] != NULL){
		DEBUG_PRINT(argv[i++]);
	}
}

int run_cmd(std::string cmd, std::vector<std::string>args)
{
	pid_t pid = fork();
	int stat;
	
	if(pid == 0)
	{
		char* argv[14] = {};
		int i;
		
		DEBUG_PRINT(cmd);
		
		for(i = 0; i < args.size(); i++){
			argv[i+1] = (char*)args[i].data();
		}
		
		
		argv[0] = (char*)cmd.data();
		
		SETUID();
		
		DEBUG_PRINT("args normed");
		
		__printCmd(argv);
		
		stat = execv(argv[0], argv);
		
		DEBUG_PRINT("POST EXEC");
		std::perror("EFIBOOTMGR");
		
		DEBUG_PRINT(stat);
		
		if(stat < 0)
			exit(stat);	
			
		return 0;
	}
	else{
		int cpid = waitpid(pid, &stat, 0);
		
		if(cpid > 0 and WIFEXITED(stat))
			return WEXITSTATUS(stat);
			
		return 1;
	}
}
