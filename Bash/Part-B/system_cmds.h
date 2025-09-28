#ifndef SYSTEM_CMDS_H
#define SYSTEM_CMDS_H
#include"proclore.h"

void sigchld_handler(int sig);

int system_command(char* command1, bool isbackground, int* tim, char* co);
#endif