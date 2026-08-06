#include "cmd.h"

#include "unistd.h"

#include <sys/wait.h>

#include <iostream>
#include <string>
#include <vector>


int run_cmd(std::string cmd, std::vector<std::string>args)
{
	pid_t pid = fork();
	int stat;
	
	if(pid == 0)
	{
		char* argv[5];
		int n;
		
		*argv = (char*)cmd.c_str();
		
		while(n = 1, n < (int)args.size())
			argv[n] = (char*)args[n++-1].c_str();
			
		argv[n] = NULL;
		
		setuid(0);
		stat = execvp(argv[0], argv);
		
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
