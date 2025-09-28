#include"execute.h"

bool checkbackground(char* command1, char* command2){
    char* start = strstr(command1, command2);
    start += strlen(command2)-1;
    while(*(start)!='\0' && *(start)!='&' && *(start)!=';') start++;
    if(*(start)=='&') return true;
    return false;
}

void check_ampercent(char* command1, queue* Q, char* history_path, char* home_direc, char* previous_directory, char* prompt, bool first, char* co, int* tim){
    char* command2;
    char* inter2 = (char*)malloc(1024*sizeof(char));
    char* original = inter2;
    bool isbackground = false;
    inter2[0] = '\0';
    strcpy(inter2, command1);
    while(command2 = strtok_r(inter2, "&", &inter2)){
        char* start = strstr(command1, command2);
        isbackground = checkbackground(command1, command2);
        if(isbackground) system_command(command2, true, tim, co);
        else execute(command2, Q, history_path, home_direc, previous_directory, prompt, false, co, tim);
    }
}

int execute(char* command, queue* Q, char* history_path, char* home_direc, char* previous_directory, char* prompt, bool first, char* co, int* tim){
    char* command1;
    char* intermediate = command;
    while(command1 = strtok_r(intermediate, ";", &intermediate)){
        while(*(command1)==' ') command1++;
        if(strncmp(command1, "log", 3)==0 && (command1[3]=='\0' || command1[3]==' ')) Q = log_command(command1, Q, history_path, history_path, home_direc, previous_directory, prompt, co, tim);
        else if(strncmp(command1, "exit", 4)==0 && (command1[4]=='\0' || command1[4]==' ')){
            free(co);
            free(previous_directory);
            free(history_path);
            free(Q);
            *tim = -1;
            return *tim;
        }
        else if(strncmp(command1, "hop", 3)==0 && (command1[3]=='\0' || command1[3]==' ')){
            hop_command(command1, home_direc, prompt, previous_directory, false);
        }
        else if(strncmp(command1, "proclore", 8)==0 && (command1[8]=='\0' || command1[8]==' ')) proclore(command1);
        else if(strncmp(command1, "reveal", 6)==0 && (command1[6]=='\0' || command1[6]==' ')) reveal(command1, home_direc, previous_directory);
        else if(strncmp(command1, "seek", 4)==0 && (command1[4]=='\0' || command1[4]==' ')) seek(command1, home_direc, prompt, previous_directory);
        else{
            if(!first){
                int val = system_command(command1, false, tim, co);
                *tim = (*tim > val ? *tim : val);
                return *tim;
            }
            else check_ampercent(command1, Q, history_path, home_direc, previous_directory, prompt, first, co, tim);
        }
    }
    return 0;
}