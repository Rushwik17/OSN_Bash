Mini Project - 1

Specification-1

-> I used getcwd(), getlogin() and gethostname() to print the prompt.
-> I also used printf("\033[1;32m\"my string\"\033[0m") with different colour codes to achieve colours.


Specification-2

-> I used strtok_r() and strtok() to split between different commands given.
->I tokenized using ';' first and the tokenized string using '&' next.


Specification-3

-> I used chdir() to check whether the folder exists or not and then I changed my prompt accordingly.


Specification-4

-> I used readdir(), opendir() and closedir() from dirent.h to print all the files in my current directory.
-> I used stat struct to check whether my folder is directory or executable or any other file.
        -> Assumption : 
                -> I assumed that reveal - works such that all the '-' in reveal works in tandem with '-' in hop
                -> In essence if I didn't use hop to change directory atleast once my reveal - outputs "No previous directories".


Specification-5

-> I used queue data structure in order to read previous history from history.txt into the queue and then according to the input given I executed different functions.


Specification-6

-> I first checked if my input is background or foreground and then I used struct sigaction and signals to check if my background process is exited normally or abnormally.
-> In foreground process all the above is not needed. I just used wait() and passed control to terminal.


Specification-7

->I read data from proc/[pid]/stat and proc/[pid]/status to acquire my required data.


Specification-8

-> I just modified my code for reveal to achieve seek 

Specification-9

-> I assumed that every line with alias will begin with the word alias
-> I created a file .myshrc, then for every word in the command i check if there exist an alias for it in .myshrc. 
-> If it did i will modify the command and then continue;

Specification-10

-> If the characters '<', '>', '>>' exist in my command i used dup2 to redirect stdout to the file name after the character or used freopen to redirect stdin to the file name.

Specification-11 & 12

-> I made an array pipe [n][2] where n equal to the number of '|' in the command
-> I used pipe() function on the 2D array to make piping possible.
-> I tokenized the command with respect to "|" and then appropriately used the 2D array to redirect STDOUT, and STDIN to handle piping and then closed all file descriptors in pipe.

Specification-13

-> I used /proc/pid/task/pid/children to find out the pids of all backbround processes.
-> Then similar to proclore, I printed the name and state of the process.

Specification-14

-> I achieved ping command using kill function

Specification-15

-> I achieved fg and bg commands using kill function using SIGCONT, and for fg i used waitpid with flag WUNTRACED to hand over control to terminal.

Specification-17

-> For iMan we send a request to the website after making changes to url and recieve a string from which we remove the HTML tags and then print it.