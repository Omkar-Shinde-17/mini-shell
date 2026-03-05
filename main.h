#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <ctype.h>

#define BUILTIN     1
#define EXTERNAL    2
#define NO_COMMAND  3

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

typedef enum
{
    STOPPED,
    RUNNING,
    DONE
} job_state_t;

typedef struct job
{
    pid_t pid;           // Process ID
    char command[40];
    job_state_t state;   // Job state
    struct job *next;    // Pointer to next job
} job_t;

extern int pid;                       // Current process ID
extern int status;                    // Child exit status
extern job_t *head;                   // Job list head
extern char last_cmd[40];             // Last executed command
extern char prompt[20];               // Shell prompt string
extern char *external_commands[];     // List of external commands

//Input handling
void scan_input(char *prompt, char *input_string);
char *get_command(char *input_string);

//Command handling
int check_command_type(char *command);
void extract_external_commands(char **external_commands);
void echo(char *input_string, int status);

//Execution
void execute_internal_commands(char *input_string);
void execute_external_commands(char **argv);
void implement_n_pipe(int argc, char **argv);

//Signal handling
void signal_handler(int signum);

//handler functions
void insert_at_last(pid_t pid, char *cmd);
void delete_at_first(void);
void delete_at_last(void);   
void print_jobs(void);
void mark_job_done(pid_t pid);

#endif
