#ifndef CMD_H
#define CMD_H

#include <string>
#include <vector>

extern int run_cmd(std::string cmd, std::vector<std::string>args);
extern FILE* run_cmd2(std::string cmd, std::vector<std::string>args);
extern FILE* run_cmd3(std::string cmd);

#endif
