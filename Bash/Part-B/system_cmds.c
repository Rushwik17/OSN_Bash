#include"system_cmds.h"

void handle_sigchld(int sig){
    int status;
    pid_t pid;
    while((pid = waitpid(-1, &status, WNOHANG)) > 0){
        if(WIFEXITED(status)){
            printf("Child process %d exited normally with status %d\n", pid, WEXITSTATUS(status));
        }
        else if(WIFSIGNALED(status)){
            printf("Child process %d was terminated by signal %d\n", pid, WTERMSIG(status));
        }
        else{
            printf("Child process %d exited abnormaly\n", pid);
        }
    }
}

int system_command(char* command, bool isbackground, int* tim, char* co){
    struct sigaction sa;
    struct timeval start, end;
    sa.sa_handler = &handle_sigchld;
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigemptyset(&sa.sa_mask);
    if(sigaction(SIGCHLD, &sa, NULL) == -1){
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
    int pid = fork();
    if(pid==0){
        if(pid==0){
            char* argv[] = {NULL};
            int i=0;
            char* command1;
            while(command1 = strtok_r(command, " ", &command)){
                argv[i] = command1;
                i++;
            }
            argv[i] = NULL;
            if(execvp(argv[0], argv)==-1){
                printf("\033[1;31mInvalid command!\033[0m\n");
            }
            exit(0);
        }
    }
    else if(!isbackground){
        gettimeofday(&start, NULL);
        // printf("%d\n", pid);
        wait(NULL);
        gettimeofday(&end, NULL);
        int time = (int)(end.tv_sec-start.tv_sec);
        if(time > 2) strcpy(co, command);
        return time;
    }
    else{
        printf("%d\n", pid);
    }
}