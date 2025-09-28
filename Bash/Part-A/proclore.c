#include "proclore.h"

void proclore(char *command){
    int pid=0;
    char* str = strstr(command, "proclore") + strlen("proclore") - 1;
    while(!('0'<=(*str) && (*str)<='9') && (*str)!='\0') str++;
    while('0'<=(*str) && (*str)<='9' && (*str)!='\0'){
        pid = pid*10 + ((*str)-'0');
        str++;
    }
    if(!pid) pid = getpid();
    printf("pid  :  %d\n", pid);
    char path[100], buffer[4096];
    FILE *f;
    snprintf(path, sizeof(path), "/proc/%d/stat", pid);
    f = fopen(path, "r");
    if (f == NULL)
    {
        perror("\033[1;31mError opening file\033[0m\n");
        return;
    }
    char state[3];
    if (fgets(buffer, sizeof(buffer), f) != NULL)
    {
        pid_t ppid, pgid, tpgid;
        sscanf(buffer, "%*d %*s %c %d %*d %d %*d %*d %d", &state[0], &ppid, &pgid, &tpgid);
        int i = 1;
        if (pgid == tpgid)
        {
            state[i] = '+';
            i++;
        }
        state[i] = '\0';
    }
    else
    {
        perror("\033[1;31mError reading file\033[0m\n");
        fclose(f);
        return;
    }
    fclose(f);
    printf("process status  :  %s\n", state);
    printf("Process group  :  %d\n", getpgid(pid));
    snprintf(path, sizeof(path), "/proc/%d/status", pid);
    f = fopen(path, "r");
    if(!f) perror("Fopen failed\n");
    char s[4097];
    int size = 0;
    while(1){
        if(fgets(s, 4097, f)==NULL) break;
        if(strncmp(s, "VmSize:", 7)==0){
            int i=0;
            while(!('0'<=s[i] && s[i]<='9')) i++;
            while('0'<=s[i] && s[i]<='9'){
                size = size*10+(s[i]-'0');
                i++;
            }
        }
    }
    fclose(f);
    printf("Virtual memory  :  %d kB\n", size);
    char path2[4096], execute_path[4096];
    snprintf(path2, sizeof(path2), "/proc/%d/exe", pid);
    readlink(path2, execute_path, sizeof(path2) - 1);
    printf("executable path  :  %s\n", execute_path);
}