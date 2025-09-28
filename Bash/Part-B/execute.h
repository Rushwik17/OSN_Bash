#ifndef EXECUTE_H
#define EXECUTE_H
#include"seek.h"

bool checkbackground(char* command1, char* command2);

void check_ampercent(char* command, queue* Q, char* history_path, char* home_direc, char* previous_directory, char* prompt, bool first, char* co, int* tim);

int execute(char* command, queue* Q, char* history_path, char* home_direc, char* previous_directory, char* prompt, bool first, char* co, int* tim);
#endif