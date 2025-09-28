#include "reveal.h"

int cmp(const void *a, const void *b) {
    dirent_copy *dirA = (dirent_copy *)a;
    dirent_copy *dirB = (dirent_copy *)b;
    return strcmp(dirA->d_name, dirB->d_name);
}

void reveal(char* command, char* home_directory, char* previous_direc) {
    char current_direc[4096];
    getcwd(current_direc, sizeof(current_direc));
    while(*command == ' ') command++;
    char* e=command+strlen(command)-1;
    while((*e)==' '){
        *e = '\0';
        e--;
    }
    char* command1 = strdup(command);
    char* command2 = strtok(command1, " ");
    int flag_count[2] = {0};
    char path[4096] = {0};
    bool yes = true;
    char filepath[4360];
    while (command2) {
        if(yes){
            yes = false;
            command2 = strtok(NULL, " ");
            if(command2 == NULL){
                strcat(path, current_direc);
            }
            continue;
        }
        else if(command2[0] == '-' && strlen(command2) > 1){
            for (int i = 1; i < strlen(command2); i++){
                if (command2[i] == 'a') flag_count[0] = 1;
                else if (command2[i] == 'l') flag_count[1] = 1;
                else{
                    printf("\033[1;31mInvalid flags!\033[0m\n");
                    return;
                }
            }
            command2 = strtok(NULL, " ");
            if(command2==NULL) strcat(path, current_direc);
            continue;
        }
        else{
            if(command2[0] == '~'){
                strcat(path, home_directory);
                if(strlen(command2) > 1) strcat(path, command2 + 1);
            }
            else if(strcmp(command2, ".") == 0){
                strcat(path, current_direc);
            }
            else if(strcmp(command2, "-") == 0){
                if (strlen(previous_direc) == 0){
                    printf("\033[1;31mNo previous directory!\033[0m\n");
                    return;
                }
                strcat(path, previous_direc);
            }
            else if(strcmp(command2, "..") == 0){
                strcat(path, current_direc);
                int n = strlen(path);
                int k = n-1;
                while(k >= 0 && path[k]!='/'){
                    k--;
                }
                path[k] = '\0';
            }
        }
        command2 = strtok(NULL, " ");
    }
    DIR* dir = opendir(path);
    if (!dir){
        perror("opendir");
        return;
    }
    dirent_copy arr[4000];
    int size = 0;
    struct dirent* d;
    while((d = readdir(dir)) != NULL){
        if(!flag_count[0] && d->d_name[0] == '.') continue;
        if(size < 4000){
            arr[size].entry = d;
            strncpy(arr[size].d_name, d->d_name, sizeof(arr[size].d_name) - 1);
            arr[size].d_name[sizeof(arr[size].d_name) - 1] = '\0';
            size++;
        }
    }
    closedir(dir);
    qsort(arr, size, sizeof(dirent_copy), cmp);
    for(int i = 0; i < size; i++){
        snprintf(filepath, sizeof(filepath), "%s/%s", path, arr[i].d_name);
        if(flag_count[1]){
            struct stat file_stat;
            if(stat(filepath, &file_stat) == -1){
                perror("stat");
                continue;
            }
            printf((S_ISDIR(file_stat.st_mode)) ? "d" : "-");
            printf((file_stat.st_mode & S_IRUSR) ? "r" : "-");
            printf((file_stat.st_mode & S_IWUSR) ? "w" : "-");
            printf((file_stat.st_mode & S_IXUSR) ? "x" : "-");
            printf((file_stat.st_mode & S_IRGRP) ? "r" : "-");
            printf((file_stat.st_mode & S_IWGRP) ? "w" : "-");
            printf((file_stat.st_mode & S_IXGRP) ? "x" : "-");
            printf((file_stat.st_mode & S_IROTH) ? "r" : "-");
            printf((file_stat.st_mode & S_IWOTH) ? "w" : "-");
            printf((file_stat.st_mode & S_IXOTH) ? "x" : "-");
            printf(" ");
            printf("%lu ", file_stat.st_nlink);
            struct passwd* pw = getpwuid(file_stat.st_uid);
            struct group* gr = getgrgid(file_stat.st_gid);
            printf("%s %s ", pw ? pw->pw_name : "?", gr ? gr->gr_name : "?");
            printf("%5ld ", file_stat.st_size);
            char timebuf[80];
            struct tm lt;
            localtime_r(&file_stat.st_mtime, &lt);
            strftime(timebuf, sizeof(timebuf), "%b %d %H:%M", &lt);
            printf("%s ", timebuf);
        }
        struct stat file_stat;
        if(stat(filepath, &file_stat) == -1){
            perror("stat");
            continue;
        }
        if(S_ISDIR(file_stat.st_mode)) printf("\033[1;34m%s\n\033[0m", arr[i].d_name);
        else if(file_stat.st_mode & S_IXUSR) printf("\033[1;32m%s\n\033[0m", arr[i].d_name);
        else printf("%s\n", arr[i].d_name);
    }
}