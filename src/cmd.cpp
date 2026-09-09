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

static inline void __norm_args(std::string cmd, std::vector<std::string>args, char** argv)
{
	int i = 1;
	int stat;
	
	argv[0] = (char*)cmd.data();
		
	for(; i <= args.size();i++){
		argv[i] = (char*)args[i-1].data();
	}
	
	argv[i] = NULL;
	
	DEBUG_PRINT("ARGS:");
	
	for(i = 0; i < args.size()-1;i++){
		DEBUG_PRINT(argv[i]);
	}
	
	DEBUG_PRINT("POST ARGS");
		
	stat = setuid(0);
	if(stat == -1){
		DEBUG_PRINT("root set failed:");
		DEBUG_PRINT(errno);
	}
}

int run_cmd(std::string cmd, std::vector<std::string>args)
{
	pid_t pid = fork();
	int stat;
	
	if(pid == 0)
	{
		int fd = open("/dev/null", O_WRONLY);
		int old_fd = dup(1);
		char* argv[11] = {};
		int i;
		
		DEBUG_PRINT(cmd);
		
		__norm_args(cmd, args, argv);
		
		DEBUG_PRINT("args normed");
		
		//dup2(fd, 1);
		
		stat = execvp(argv[0], argv);
		
		DEBUG_PRINT("POST EXEC");
		std::perror("EFIBOOTMGR");
		
		DEBUG_PRINT(stat);
		
		//dup2(old_fd, 1);
		//close(fd);
		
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

FILE* run_cmd2(std::string cmd){
	int fds[2];
	pid_t pid;
	char* _cmd[] = {cmd.data(), 0};
	int dummy;
	int stat;
	
	dummy = pipe(fds);
	std::perror("CMD PIPE");
	
	pid = fork();
	
	if(pid == 0){
		close(fds[1]);
		std::perror("CMD CLOSE");
		dup2(fds[0], 1);
		std::perror("CMD DUP");
		
		stat = execvp(_cmd[0], &_cmd[0]);
		
		std::perror("EFIBOOTMGR STANDALONE");
		
		DEBUG_PRINT(stat);
		
		exit(1);
	}
	else{
		int cpid = waitpid(pid, &stat, 0);
		
		if(cpid > 0 and WIFEXITED(stat))
			return fdopen(fds[1], "a");
			
		return NULL;
	}
}
