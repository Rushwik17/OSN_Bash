#ifndef ACTIVITIES_H
#define ACTIVITIES_H
#include"shrc.h"

typedef struct activity{
    char* name;
    int pid;
    char* status;
}activity;

void swap(activity* a, activity* b);

void print_activities();
#endif