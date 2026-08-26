#include "cmd.h"
#include "debug.h"

#include "unistd.h"

#include <errno.h>
#include <sys/wait.h>

#include <iostream>
#include <string>
#include <vector>


int run_cmd(std::string cmd, std::vector<std::string>args)
{
	pid_t pid = fork();
	int stat;
	
	DEBUG_PRINT(pid);
	
	if(pid == 0)
	{
		int fd = open("/var/log/slb", O_RDWR | O_CREAT, S_IRUSR | SIWUSR);
		char* argv[7];
		int i = 1;
		
		*argv = (char*)cmd.c_str();
		
		for(; i <= args.size();i++)
			argv[i] = (char*)args[i-1].c_str();
			
		DEBUG_PRINT("POST ARGS");
			
		argv[i+1] = NULL;
		
		stat = setuid(0);
		if(stat == -1){
			DEBUG_PRINT("root set failed:");
			DEBUG_PRINT(errno);
		}
		dup2(fd, 1);
		
		stat = execvp(argv[0], argv);
		
		DEBUG_PRINT("POST EXEC");
		
		if(stat < 0)
			exit(stat);
			
			
		return 0;
	}
	else{
		int ret = waitpid(pid, &stat, 0);
		
		if(ret > 0 and WIFEXITED(stat))
			return WEXITSTATUS(stat);
			
		return 1;
	}
}
