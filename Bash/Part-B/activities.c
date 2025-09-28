#include "activities.h"

void swap(activity* a, activity* b){
    activity d = *a;
    *a = *b;
    *b = d;
}

void print_activities(){
    int parent = getpid();
    char path[1024];
    snprintf(path, sizeof(path), "/proc/%d/task/%d/children", parent, parent);
    FILE *f;
    f = fopen(path, "r");
    if (f == NULL){
        perror("\033[1;31mError opening file\033[0m\n");
        return;
    }
    char *str = (char *)malloc(1024 * sizeof(char));
    char* orig = str;
    fgets(str, 1024, f);
    fclose(f);
    int count = 0;
    int pid[1000];
    char *token;
    while (token = strtok_r(str, " ", &str)){
        pid[count] = atoi(token);
        count++;
    }
    free(orig);
    char *d = (char *)malloc(1024 * sizeof(char));
    activity arr[count];
    for (int i = 0; i < count; i++){
        arr[i].pid = pid[i];
        arr[i].name = (char*)malloc(1024*sizeof(char));
        arr[i].name[0] = '\0';
        arr[i].status = (char*)malloc(12*sizeof(char));
        arr[i].status[0] = '\0';
        char fpath[1024];
        snprintf(fpath, sizeof(fpath), "/proc/%d/status", pid[i]);
        // printf("%s\n", fpath);
        f = fopen(fpath, "r");
        if (f == NULL){
            return;
        }
        while (fgets(d, 1024, f)){
            if (strncmp(d, "Name:", 5) == 0){
                sscanf(d+6, "%s", arr[i].name);
            }
            char c;
            if (strncmp(d, "State:", 6) == 0){
                sscanf(d, "State: %c", &c);
                if (c == 'T') strcat(arr[i].status, "Stopped");
                else strcat(arr[i].status, "Running");
                break;
            }
        }
        fclose(f);
    }
    for(int i=0;i<count;i++){
        for(int j=i+1;j<count;j++){
            if(arr[j].pid < arr[i].pid){
                swap(&arr[i], &arr[j]);
            }
        }
    }
    for (int i = 0; i < count; i++){
        printf("%d : %s - %s\n", arr[i].pid, arr[i].name, arr[i].status);
        free(arr[i].name);
        free(arr[i].status);
    }
    free(d);
}