#ifndef DISPLAY_H
#define DISPLAY_H
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<fcntl.h>
#include<unistd.h>
#include<sys/utsname.h>
#include<sys/wait.h>
#include<sys/stat.h>
#include<sys/types.h>
#include<dirent.h>
#include<time.h>
#include<sys/time.h>
#include<pwd.h>
#include<grp.h>
#include<signal.h>
#include<sys/socket.h>
#include<netdb.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<pcre.h>
#include<errno.h>

char* display();

char* home_dir();

void print_prompt(char* prompt, char* d, int t);
#endif