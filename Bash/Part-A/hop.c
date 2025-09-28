#include"hop.h"

void hop_command(char* command, char* home_directory, char* working_directory, char* previous_direc, bool fcall){
    char tilda[4096];
    tilda[0] = '\0';
    strcat(tilda, home_directory+1);
    int j=4, count=0;
    while(j < 4097){
        if(command[j-1]==' ' && command[j] == ' ') count++;
        command[j-count] = command[j];
        if(command[j]=='\0') break;
        j++;
    }
    char* command1;
    char* rest = command;
    bool yes = true;
    char s[4096];
    while(command1 = strtok_r(rest, " ", &rest)){
        if(strcmp(command1, "hop")==0) continue;
        getcwd(s, 4096);
        yes = false;
        int n = strlen(working_directory);
        if(strcmp(command1, ".")==0){
            int flag = chdir(command1);
            getcwd(s, 4096);
            printf("%s\n", s);
            continue;
        }
        else if(strcmp(command1, "..")==0){
            strcpy(previous_direc, s);
            int flag = chdir(command1);
            if(working_directory[n-1]=='~'){
                working_directory[n-1] = '\0';
                strcat(working_directory, tilda);
            }
            int d = strlen(working_directory)-1;
            while(working_directory[d]!='/' && working_directory[d]!='~'){
                d--;
            }
            working_directory[d] = '\0';
        }
        else if(command1[0]=='~' && command1[1]=='/'){
            char k[4096];
            strcpy(k, home_directory);
            strcat(k, "/");
            strcat(k, command1+2);
            if(chdir(k)==-1){
                printf("\033[1;31mNo such file/directory exists!\033[0m\n");
                continue;
            }
            strcpy(previous_direc, s);
            chdir(home_directory);
            for(int i=1;i<4096;i++){
                if(working_directory[i-1]==':'){
                    working_directory[i] = '~';
                    working_directory[i+1] = '\0';
                    break;
                }
            }
            hop_command(command1+2, home_directory, working_directory, previous_direc, true);
        }
        else if(strcmp(command1, "~")==0){
            strcpy(previous_direc, s);
            chdir(home_directory);
            for(int i=1;i<4096;i++){
                if(working_directory[i-1]==':'){
                    working_directory[i] = '~';
                    working_directory[i+1] = '\0';
                    break;
                }
            }
        }
        else if(strcmp(command1, "-")==0){
            if(previous_direc[0]!='\0') chdir(previous_direc);
            else{
                printf("\033[1;31mNo previous directory!\033[0m\n");
                continue;
            }
            int k = 1;
            while(working_directory[k]!=':') k++;
            working_directory[k+1] = '\0';
            strcat(working_directory, previous_direc+1);
            if(strstr(working_directory, tilda)){
                char* cont = (char*)malloc(4096*sizeof(char));
                cont[0] = '\0';
                int d = -1, end = 0;
                for(int i=0;i<4096;i++){
                    if(working_directory[i]=='\0') break;
                    if(working_directory[i]==':'){
                        d = i+1;
                        end  = i+1;
                    }
                    else if(d >= 0 && working_directory[i] != home_directory[i-d+1]){
                        d = i;
                        break;
                    }
                }
                if(d!=end) strcat(cont, &working_directory[d]);
                working_directory[end] = '~';
                working_directory[end+1] = '\0';
                strcat(working_directory, cont);
                free(cont);
            }
        }
        else{
            int flag = chdir(command1);
            if(flag == -1){
                printf("\033[1;31mNo such file/directory in the current directory!\033[0m\n");
                continue;
            }
            else{
                strcpy(previous_direc, s);
                strcat(working_directory, "/");
                strcat(working_directory, command1);
                if(strstr(working_directory, tilda)){
                    char* cont = (char*)malloc(4096*sizeof(char));
                    cont[0] = '\0';
                    int d = -1, end = 0;
                    for(int i=0;i<4096;i++){
                        if(working_directory[i]=='\0') break;
                        if(working_directory[i]==':'){
                            d = i+1;
                            end  = i+1;
                        }
                        else if(d >= 0 && working_directory[i] != home_directory[i-d+1]){
                            d = i;
                            break;
                        }
                    }
                    if(d!=end) strcat(cont, &working_directory[d]);
                    working_directory[end] = '~';
                    working_directory[end+1] = '\0';
                    strcat(working_directory, cont);
                    free(cont);
                }
            }
        }
        getcwd(s, 4096);
        if(!fcall) printf("%s\n", s);
    }
    getcwd(s, 4096);
    if(yes) printf("%s\n", s);
}