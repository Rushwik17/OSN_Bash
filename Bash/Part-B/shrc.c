#include"shrc.h"

void alias(char* command, char* address){
    char* command2 = (char*)malloc(4097*sizeof(char));
    command2[0] = '\0';
    char* command1 = (char*)malloc(4097*sizeof(char));
    command1[0] = '\0';
    strcpy(command1, command);
    char* original = command1;
    char* inter;
    char* args[100];
    int size=0;
    while(inter = strtok_r(command1, " ", &command1)) args[size++] = inter;
    args[size] = NULL;
    int i=0;
    while(i<size){
        FILE* f = fopen(address, "r");
        if(!f) perror("Fopen failed\n");
        char s[4097];
        int noob = 0;
        while(fgets(s, 4097, f)){
            if(strncmp(s, "alias", 5)==0){
                char* dummy2 = strtok(s, " ");
                int j = 0;
                while(dummy2){
                    if(j==0 || j==2) j++;
                    else if(j==1){
                        if(strcmp(args[i], dummy2)==0){
                            noob = 1;
                            j++;
                        }
                        else break;
                    }
                    else{
                        int len = strlen(dummy2);
                        if(dummy2[len-1]=='\n') dummy2[len-1] = '\0';
                        strcat(command2, dummy2);
                        strcat(command2, " ");
                        noob = 1;
                    }
                    dummy2 = strtok(NULL, " ");
                }
            }
        }
        if(!noob){
            strcat(command2, args[i]);
            strcat(command2, " ");
        }
        fclose(f);
        i++;
    }
    strcpy(command, command2);
    free(command2);
    free(original);
}