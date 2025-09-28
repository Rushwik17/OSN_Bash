#include"display.h"

char* display(){
    char* s = (char*)malloc(4096*sizeof(char));
    s = getlogin();
    int size  = strlen(s);
    s[size] = '@';
    size++;
    s[size]='\0';
    char* d = (char*)malloc(sizeof(char)*10);
    gethostname(d, 10);
    strcat(s, d);
    size = strlen(s);
    char c[4] = ":~";
    c[3] = '\0';
    strcat(s, c);
    return s;
}

char* home_dir(){
    char* s = (char*)malloc(4096*sizeof(char));
    s = getcwd(s, 4096);
    return s;
}

void print_prompt(char* prompt, char* d, int t){
    bool after = false;
    for(int i=0;;i++){
        if(prompt[i]=='\0') break;
        if(prompt[i]==':'){
            printf(":");
            after = true;
            continue;
        }
        if(!after){
            printf("\033[1;32m%c\033[0m", prompt[i]);
        }
        if(after) printf("\033[1;34m%c\033[0m", prompt[i]);
    }
    if(t > 2) printf("%s : %d\033[1;34m>\033[0m", d, t);
    else printf("\033[1;34m>\033[0m");
}