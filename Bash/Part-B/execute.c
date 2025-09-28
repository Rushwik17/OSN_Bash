#include"execute.h"
#include"shrc.h"
#include"activities.h"
#include"iman.h"
#include"pipe.h"
#include"ping.h"
#include"fg_bg.h"

bool checkbackground(char* command1, char* command2){
    char* start = strstr(command1, command2);
    start += strlen(command2)-1;
    while(*(start)!='\0' && *(start)!='&' && *(start)!=';') start++;
    if(*(start)=='&') return true;
    return false;
}

void check_ampercent(char* command1, queue* Q, char* history_path, char* home_direc, char* previous_directory, char* prompt, bool first, char* co, int* tim){
    char* command2;
    char* inter2 = (char*)malloc(4096*sizeof(char));
    bool isbackground = false;
    inter2[0] = '\0';
    strcpy(inter2, command1);
    while(command2 = strtok_r(inter2, "&", &inter2)){
        while(*command2==' ') command2++;
        if(strlen(command2)){
            char* start = strstr(command1, command2);
            isbackground = checkbackground(command1, command2);
            if(isbackground) system_command(command2, true, tim, co);
            else execute(command2, Q, history_path, home_direc, previous_directory, prompt, false, co, tim);
        }
    }
}

int execute(char* command, queue* Q, char* history_path, char* home_direc, char* previous_directory, char* prompt, bool first, char* co, int* tim){
    char* command1;
    char* intermediate = command;
    while(command1 = strtok_r(intermediate, ";", &intermediate)){
        char* command2 = (char*)malloc(4096*sizeof(char)); command2[0] = '\0';
        strcpy(command2, command1);
        char address[4096];
        address[0] = '\0';
        strcpy(address, home_direc);
        strcat(address, "/.myshrc");
        alias(command2, address);
        int out=-1, in=-1, fd, stdout_dup;
        FILE* F;
        if(first){
            char* command3 = (char*)malloc(4097*sizeof(char));
            command3[0] = '\0';
            char* command4 = strdup(command2);
            char* inter;
            int i=-1, j=-1;
            while(inter = strtok_r(command4, " ", &command4)){
                if(strcmp(inter, ">>")==0) i = 0;
                else if(strcmp(inter, ">")==0)i = 1;
                else if(strcmp(inter, "<")==0)j = 0;
                else if(i==0 || i==1){
                    if(i==0) fd = open(inter, O_CREAT| O_WRONLY| O_APPEND, 0644);
                    else fd = open(inter, O_CREAT| O_WRONLY| O_TRUNC, 0644);
                    out = 0; 
                    if(fd < 0){
                        perror("\033[1;31mOpen failed!\033[0m\n");
                        continue ;
                    }
                    stdout_dup = dup(STDOUT_FILENO);
                    dup2(fd, STDOUT_FILENO);
                    close(fd);
                    i = -1;
                }
                else if(j==0){
                    j = -1;
                    F = freopen(inter, "r", stdin);
                    in = 0;
                    if(!F){
                        perror("\033[1;31mFreopen failed!\033[0m\n");
                        continue;
                    }
                }
                else{
                    strcat(command3, inter);
                    strcat(command3, " ");
                }
            }
            strcpy(command2, command3);
            free(command3);
        }
        while(*(command2)==' ') command2++;
        if(strchr(command2, '|')) pipe_cmd(command2, Q, history_path, home_direc, previous_directory, prompt, first, co, tim);
        else if(strncmp(command2, "ping", 4)==0 && command2[4]==' ') ping_cmd(command2);
        else if(strncmp(command2, "bg", 2)==0 && command2[2]==' ') bg(command2);
        else if(strncmp(command2, "fg", 2)==0 && command2[2]==' ') fg(command2);
        else if(strncmp(command2, "log", 3)==0 && (command2[3]=='\0' || command2[3]==' ')) Q = log_command(command2, Q, history_path, history_path, home_direc, previous_directory, prompt, co, tim);
        else if(strncmp(command2, "exit", 4)==0 && (command2[4]=='\0' || command2[4]==' ')){
            free(co);
            free(previous_directory);
            free(history_path);
            free(Q);
            *tim = -1;
            return *tim;
        }
        else if(strncmp(command2, "hop", 3)==0 && (command2[3]=='\0' || command2[3]==' ')) hop_command(command2, home_direc, prompt, previous_directory, false);
        else if(strncmp(command2, "proclore", 8)==0 && (command2[8]=='\0' || command2[8]==' ')) proclore(command2);
        else if(strncmp(command2, "activities", 10)==0 && (command2[10]=='\0' || command2[10]==' ')) print_activities();
        else if(strncmp(command2, "reveal", 6)==0 && (command2[6]=='\0' || command2[6]==' ')) reveal(command2, home_direc, previous_directory);
        else if(strncmp(command2, "seek", 4)==0 && (command2[4]=='\0' || command2[4]==' ')) seek(command2, home_direc, prompt, previous_directory);
        else if(strncmp(command2, "iMan", 4)==0 && (command2[4]=='\0' || command2[4]==' ')) iman_command(command2);
        else{
            if(!first){
                int val = system_command(command2, false, tim, co);
                *tim = (*tim > val ? *tim : val);
                if(in != -1){
                    printf("%d\n", in);
                    fflush(stdout);
                    fclose(F);
                    freopen("/dev/tty", "r", stdin);
                }
                if(out != -1){
                    fflush(stdout);
                    dup2(stdout_dup, STDOUT_FILENO);
                }
                return *tim;
            }
            else check_ampercent(command2, Q, history_path, home_direc, previous_directory, prompt, first, co, tim);
        }
        if(in != -1){
            fclose(F);
            freopen("/dev/tty", "r", stdin);
        }
        if(out != -1){
            fflush(stdout);
            dup2(stdout_dup, STDOUT_FILENO);
        }
    }
    return 0;
}