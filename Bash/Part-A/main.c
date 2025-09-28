#include"execute.h"

int main(){
    char* prompt = display();
    char* home_direc = home_dir();
    char* co = (char*)malloc(4096*sizeof(char));
    co[0] = '\0';
    char* previous_directory = (char*)malloc(4096*sizeof(char));
    previous_directory[0] = '\0';
    char* history_path = (char*)malloc(4096*sizeof(char));
    strcpy(history_path, home_direc);
    strcat(history_path, "/history.txt");
    queue* Q = (queue*)malloc(sizeof(queue));
    Q->size = 0; Q->front = NULL;  Q->rear = NULL;
    Q = read_file(history_path, Q);
    int t = 0;
    while(1){
        print_prompt(prompt, co, t);
        char command[4096];
        int i=0;
        while(i<4096){
            scanf("%c", &command[i]);
            if(command[i]=='\n'){
                command[i] = '\0';
                break;
            }
            i++;
        }
        if((Q->size == 0 || strcmp(Q->rear->val, command)!=0) && no_char(command) == 0 && strstr(command, "log")==NULL){
            Q = enqueue(Q, command);
        }
        write_file(history_path, Q);
        t = 0;
        execute(command, Q, history_path, home_direc, previous_directory, prompt, true, co, &t);
        if(t==-1) return 0;
    }
}