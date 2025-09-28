#ifndef HISTORY_H
#define HISTORY_H
#include"queue.h"

queue* read_file(char* address, queue* Q);

void history(char* address);

void write_file(char* address, queue* Q);

int no_char(char* s);

queue* log_command(char* s, queue* q, char* address, char* history_path, char* home_direc, char* previous_directory, char* prompt, char* co, int* tim);
#endif