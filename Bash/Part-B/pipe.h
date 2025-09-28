#ifndef PIPE_H
#define PIPE_H
#include"iman.h"

void pipe_cmd(char* command, queue* Q, char* history_path, char* home_direc, char* previous_directory, char* prompt, bool first, char* co, int* tim);

#endif