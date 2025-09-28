#ifndef HISTORY_H
#define HISTORY_H
#include"execute.h"
#endif

queue* read_file(char* address, queue* q){
    FILE* f = freopen(address, "r+", stdin);
    if(!f) perror("Freopen failed\n");
    char s[4097];
    while (1){
        if(fgets(s, 4097, f)  == NULL) break;
        int n = strlen(s);
        s[n-1] = '\0';
        q = enqueue(q, s);
    }
    fclose(f);
    freopen("/dev/tty", "r", stdin);
    return q;
}

void history(char* address){
    FILE* f = freopen(address, "r", stdin);
    if(!f) perror("Freopen failed\n");
    char s[4097];
    int i = 1;
    while (1){
        if(fgets(s, 4097, f)  == NULL) break;
        int n = strlen(s);
        s[n-1] = '\0';
        printf("%d) %s\n", i, s);
        fflush(stdout);
        i++;
    }
    fclose(f);
    freopen("/dev/tty", "r", stdin);
}

void write_file(char* address, queue* Q){
    FILE* f = fopen(address, "w");
    node* D = Q->front;
    for(int i=0;i<Q->size;i++){
        fprintf(f, "%s\n", Q->front->val);
        Q->front = Q->front->next;
        fflush(stdout);
    }
    fclose(f);
    Q->front = D;
}

int no_char(char* s){
    int n = strlen(s);
    if(n==0) return 1;
    for(int i=0;i<n;i++){
        if(s[i] != ' ' && s[i] !='\n') return 0;
    }
    return 1;
}

queue* log_command(char* command, queue* Q, char* address, char* history_path, char* home_direc, char* previous_directory, char* prompt, char* co, int* tim){
    char* j = command+strlen(command)-1;
    while((*j)==' '){
        (*j)='\0';
        j--;
    }
    int i=0;
    char* command1 = strdup(command);
    char* token=strtok(command1, " ");
    while(token){
        if(i==0){
            i++;
            token = strtok(NULL, " ");
            if(token == NULL){
                history(address);
                return Q;
            }
        }
        else if(i==1){
            if(strcmp(token, "purge")==0){
                while(Q->size) dequeue(Q);
                write_file(address, Q);
                return Q;
            }
            else if(strcmp(token, "execute")==0){
                token = strtok(NULL, " ");
                if(token==NULL){
                    printf("\033[1;31mInvalid command!\033[0m\n");   
                    return Q;
                }
                i++;
                continue;
            }
            else{
                printf("\033[1;31mInvalid command!\033[0m\n");
                return Q;
            }
        }
        else if(i==2){
            int num = 0;
            for(int i=0;i<strlen(token);i++){
                num = num*10+(token[i]-'0');
            }
            int j=0;
            node* D = Q->front;
            while(j!=Q->size-num){
                D = D->next;
                j++;
            }
            execute(D->val, Q, history_path, home_direc, previous_directory, prompt, true, co, tim);
            return Q;
        }
    }
}