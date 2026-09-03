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
		
	for(; i <= args.size();i++)
		argv[i] = (char*)args[i-1].data();
			
	DEBUG_PRINT("POST ARGS");
	DEBUG_PRINT(args.size());
	DEBUG_PRINT(i);
			
	argv[i+1] = NULL;
	
	for(i = 0; i < 9; i++){
		DEBUG_PRINT(argv[i]);
	}
		
		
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
		char* argv[9];
		int i;
		
		for(i = 0; i < 9; i++){
			argv[i] = NULL;
		}
		
		DEBUG_PRINT(cmd);
		
		__norm_args(cmd, args, argv);
		
		dup2(fd, 1);
		
		stat = execvp(argv[0], argv+1);
		
		DEBUG_PRINT("POST EXEC");
		std::perror("EFIBOOTMGR");
		
		DEBUG_PRINT(stat);
		
		dup2(old_fd, 1);
		close(old_fd);
		close(fd);
		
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
	pid = fork();
	
	if(pid == 0){
		close(fds[1]);
		dup2(fds[0], 1);
		close(fds[0]);
		
		stat = execvp(_cmd[0], _cmd+1);
		
		DEBUG_PRINT(errno);
		
		if(stat < 0)
			exit(stat);	
			
		return NULL;
	}
	else{
		return fdopen(fds[1], "a");
	}
}
