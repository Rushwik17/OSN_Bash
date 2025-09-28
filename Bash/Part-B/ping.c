#include"ping.h"

void ping_cmd(char* command){
    char* inter = strtok(command, " ");
    int i=0;
    int pid, signal_no;
    while(inter){
        if(i==1){
            pid = atoi(inter);
        }
        else if(i==2){
            signal_no = atoi(inter);
            signal_no %= 32;
        }
        i++;
        inter = strtok(NULL, " ");
    }
    if(kill(pid, signal_no)==-1 && errno ==ESRCH){
        printf("\033[1;31mNo such process found!\033[0m\n");
    }
    else printf("Sent signal %d to process with pid %d\n", signal_no, pid);
}