#include"pipe.h"

void pipe_cmd(char* command, queue* Q, char* history_path, char* home_direc, char* previous_directory, char* prompt, bool first, char* co, int* tim){
    char* command2 = strdup(command);
    char* orig = command2;
    int pipe_count = 0;
    for(int i=0;i<strlen(command);i++){
        if(command[i]=='|') pipe_count++;
    }
    int pipefd[pipe_count][2];
    for(int i=0;i<pipe_count;i++){
        if(pipe(pipefd[i])==-1){
            perror("\033[1;31mPipe failed!\033[0m\n");
            free(orig);
            return ;
        }
    }
    int i=0;
    char* inter;
    while(inter = strtok_r(command2, "|", &command2)){
        int child = fork();
            if(child == 0){
                if(i!=pipe_count){
                    dup2(pipefd[i][1], STDOUT_FILENO);
                }
                if(i!=0){
                    dup2(pipefd[i-1][0], STDIN_FILENO);
                }
                for(int j=0;j<pipe_count;j++){
                    close(pipefd[j][0]);
                    close(pipefd[j][1]);
                }
                execute(inter, Q, history_path, home_direc, previous_directory, prompt, first, co, tim);
                exit(1);
            }
        i++;
    }
    for(int j=0;j<pipe_count;j++){
        close(pipefd[j][0]);
        close(pipefd[j][1]);
    }
    for(int i=0;i<pipe_count+1;i++) wait(NULL);
    free(orig);
}