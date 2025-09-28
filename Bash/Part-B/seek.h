#ifndef SEEK_H
#define SEEK_H
#include"reveal.h"

void print_files(char* path, char* output, char* filename, int* flags, bool yes, int* count, char* prompt, char* previous_direc, char* home_direc);

void seek(char* command, char* home_direc, char* prompt, char* previous_direc);
#endif