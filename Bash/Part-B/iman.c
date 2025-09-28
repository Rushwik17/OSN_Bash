#include"iman.h"

void iman(char* command){
    char *host = "man.he.net";
    char path[512];
    int sockfd;
    snprintf(path, sizeof(path), "/?topic=%s&section=all", command);
    struct addrinfo hints, *res, *d;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, "80", &hints, &res) != 0){
        perror("\033[1;31mgetaddrinfo error!\033[0m\n");
        return ;
    }
    for(d = res;d!=NULL; d=d->ai_next){
        sockfd = socket(d->ai_family, d->ai_socktype, d->ai_protocol);
        if (sockfd == -1){
            perror("\033[1;31msocket!\033[0m\n");
            continue;
        }
        if (connect(sockfd, d->ai_addr, d->ai_addrlen) != -1){
            break;
        }
        perror("\033[1;31mconnect!\033[0m\n");
        close(sockfd);
    }
    if(!d){
        printf("\033[1;31mConnection failed!\033[0m\n");
        return ;
    }
    freeaddrinfo(res);
    char request[4096];
    snprintf(request, sizeof(request), "GET %s HTTP/1.1\r\n""Host: %s\r\n""Connection: close\r\n\r\n", path, host);
    if (send(sockfd, request, strlen(request), 0) == -1) {
        perror("\033[1;31msend!\033[0m\n");
        close(sockfd);
        return ;
    }
    char buffer[4096];
    char output[4096];
    int bytes_received;
    while ((bytes_received = recv(sockfd, buffer, 4096 - 1, 0)) > 0) {
        buffer[bytes_received] = '\0';
        pcre *re;
        pcre_extra *extra;
        const char* error;
        int error_offset;
        const char* pattern = "<[^>]*>";
        int rc;
        re = pcre_compile(pattern, 0, &error, &error_offset, NULL);
        if(!re){
            fprintf(stderr, "PCRE compilation failed: %s\n", error);
            strncpy(output, buffer, 4096 - 1);
            output[4096 - 1] = '\0';
            printf("%s", output);
            return;
        }
        extra = pcre_study(re, 0, &error);
        if(error){
            fprintf(stderr, "PCRE study failed: %s\n", error);
            pcre_free(re);
            strncpy(output, buffer, 4096 - 1);
            output[4096 - 1] = '\0';
            printf("%s", output);
            return;
        }
        char* subject = buffer;
        char* output_ptr = output;
        int ovector[30];
        int subject_len = strlen(subject);
        size_t rem_size = 4095;
        while((rc = pcre_exec(re, extra, subject, subject_len, 0, 0, ovector, sizeof(ovector) / sizeof(ovector[0]))) >= 0){
            if (rc == 0) rc = sizeof(ovector) / sizeof(ovector[0]) - 1;
            int start = ovector[0];
            int end = ovector[1];
            int copy_length = start < rem_size ? start : rem_size;
            memcpy(output_ptr, subject, copy_length);
            output_ptr += copy_length;
            rem_size -= copy_length;
            subject += end;
            subject_len -= end;
            if (rem_size <= 0) break;
        }
        if(rem_size > 0){
            strncpy(output_ptr, subject, rem_size);
            output_ptr[rem_size] = '\0';
        }
        pcre_free(re);
        if(extra) pcre_free(extra);
        printf("%s", output);
    }
    if(bytes_received < 0){
        perror("\033[1;31mrecv!\033[0m\n");
    }
    close(sockfd);
}

void iman_command(char* command){
    char command1[4096];
    command1[0] = '\0';
    strcpy(command1, command);
    char* inter = strtok(command1, " ");
    while(inter){
        if(strcmp(inter, "iMan")){
            iman(inter);
            return ;
        } 
        inter = strtok(NULL, " ");
    }
}