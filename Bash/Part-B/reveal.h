#ifndef REVEAL_H
#define REVEAL_H
#include"system_cmds.h"

typedef struct{
    struct dirent *entry;
    char d_name[256];
}dirent_copy;

typedef struct dirent dirent;

int cmp(const void *a, const void *b);

void reveal(char* command, char* home_directory, char* previous_direc);
#endif