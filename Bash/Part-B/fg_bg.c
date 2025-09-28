#include"fg_bg.h"

void bg(char* command){
    char* inter = strtok(command, " ");
    int i=0, pid;
    while(inter){
        if(i==1){
            pid = atoi(inter);
        }
        i++;
        inter = strtok(NULL, " ");
    }
    if(kill(pid, SIGCONT)==-1 && errno ==ESRCH){
        printf("\033[1;31mNo such process found!\033[0m\n");
    }
}

void fg(char* command){
    char* inter = strtok(command, " ");
    int i=0, pid;
    while(inter){
        if(i==1){
            pid = atoi(inter);
        }
        i++;
        inter = strtok(NULL, " ");
    }
    if(kill(pid, 0)==-1 && errno ==ESRCH){
        printf("\033[1;31mNo such process found!\033[0m\n");
    }
    else{
        if(kill(pid, SIGCONT)==-1){
            perror("Error resuming process\n");
        }
        int status;
        waitpid(pid, &status, WUNTRACED);
    }
}