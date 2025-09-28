#include"seek.h"

void print_files(char* path, char* output, char* filename, int* flags, bool yes, int* match_count, char* prompt, char* previous_direc, char* home_direc){
    struct dirent *d;
    char dire_file;
    struct stat statbuf;
    char e_flag[4096];
    e_flag[0] = '\0';
    char filepath[4096];
    DIR* dir = opendir(path);
    if(dir == NULL){
        perror("opendir");
        return ;
    }
    while((d = readdir(dir)) != NULL){
        if(d->d_name[0] == '.')continue;
        snprintf(filepath, sizeof(filepath), "%s/%s", path, d->d_name);
        stat(filepath, &statbuf);

        if(S_ISDIR(statbuf.st_mode)){
            if(!flags[2] && strncmp(d->d_name, filename, strlen(filename)) == 0){
                printf("\033[1;34m%s/%s\033[0m\n", output, d->d_name);
                dire_file = 'd';
                (*match_count)++;
                strcpy(e_flag, output+2);
                strcat(e_flag, d->d_name);
            }
            char new_output[4096];
            snprintf(new_output, sizeof(new_output), "%s/%s", output, d->d_name);
            print_files(filepath, new_output, filename, flags, false, match_count, prompt, previous_direc, home_direc);
        }
        else{
            if(!flags[0] && strncmp(d->d_name, filename, strlen(filename)) == 0){
                printf("\033[1;32m%s/%s\033[0m\n", output, d->d_name);
                dire_file = 'f';
                (*match_count)++;
                strcpy(e_flag, output+2);
                strcat(e_flag, d->d_name);
            }
        }
    }
    closedir(dir);
    if(yes && *(match_count)==0){
        printf("\033[1;31mNo match found!\033[0m\n");
    }
    if(yes && flags[1] && (*match_count) == 1){
        if(dire_file=='d'){
            hop_command(e_flag, home_direc, prompt, previous_direc, false);
        }
        else if(dire_file=='f'){
            FILE *file = fopen(e_flag, "r");
            if(file){
                int c;
                while((c = fgetc(file)) != EOF){
                    putchar(c);
                }
                fclose(file);
                printf("\n");
            }
            else{
                printf("Missing permissions for task!\n");
            }
        }
    }
}

void seek(char* command, char* home_direc, char* prompt, char* previous_direc){
    char current_direc[4096];
    getcwd(current_direc, 4096);
    while(*command == ' ') command++;
    char* e = command+strlen(command)-1;
    int flags[3] = {0};
    while((*e)==' '){
        *e = '\0';
        e--;
    }
    char* command1=strdup(command);
    char* inter = strtok(command1, " ");
    int i=0;
    char filename[4096];
    filename[0]='\0';
    while(inter){
        if(i==0){
            i++;
        }
        else if(inter[0]=='-'){
            flags[inter[1]-'d']=1;
        }
        else{
            i++;
            strcpy(filename, inter);
        }
        inter = strtok(NULL, " ");
    }
    if(flags[0] && flags[2]){
        printf("\033[1;31mInvalid flags!\033[0m\n");
        return ;
    }
    char path[4096];
    char out[4096];
    out[0]='.'; out[1]='\0';
    strcpy(path, current_direc);
    int kj = 0;
    print_files(path, out, filename, flags, true, &kj, prompt, previous_direc, home_direc);
}