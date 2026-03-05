#include"main.h"

// Executes all built-in shell commands
void execute_internal_commands(char *input_string)
{
    if (strcmp(input_string, "exit") == 0) // Exit the shell
    {
        exit(0);
    }
    else if (strcmp(input_string, "pwd") == 0) // Print current working directory
    {
        char str[100];
        getcwd(str, sizeof(str));
        printf("%s\n", str);
    }
    else if (strncmp(input_string, "cd", 2) == 0)  // Change directory
    {
        if (strlen(input_string) <= 3)
        {
            // If no directory is given, go to HOME
            chdir(getenv("HOME"));
        }
        // Change to given directory
        else
        {
            if (chdir(&input_string[3]) == -1)
                perror("cd");
        }
    }
    else if (strncmp(input_string, "echo", 4) == 0) // Echo command handling
    {
        // Print SHELL environment variable
        if (strncmp(&input_string[5], "$SHELL", 6) == 0)
            printf("%s\n", getenv("SHELL"));
        // Print exit status of last command    
        else if (strncmp(&input_string[5], "$?", 2) == 0)
            printf("%d\n", WEXITSTATUS(status));
        // Print current process ID    
        else if (strncmp(&input_string[5], "$$", 2) == 0)
            printf("%d\n", getpid());
    }
    else if (strcmp(input_string, "jobs") == 0) // Display stopped background jobs
    {
        print_jobs();
    }
    else if (strcmp(input_string, "fg") == 0) // Bring last stopped job to foreground
    {
        if (head)
        {
            job_t *temp = head;
            job_t *last_valid = NULL;

            while (temp)
            {
                if (temp->pid > 0)
                last_valid = temp;  // update last valid job
                temp = temp->next;
            }

            if (!last_valid)
            {
                printf("fg: no current job\n");
                return;
            }

            temp = last_valid;  // select the most recent valid job

            printf("%s\n", temp->command);

            //Resume the job and wait for it in foreground
            kill(temp->pid, SIGCONT);  
            waitpid(temp->pid, &status, WUNTRACED);
            
            if (WIFEXITED(status) || WIFSIGNALED(status))  // check if job exited or was killed
            {
                delete_at_last();
            }
        }
        else
        {
            printf("fg: no current job\n");
        }
    }
    else if (strcmp(input_string, "bg") == 0)  // Resume last stopped job in background
    {
        if (head)
        {
            job_t *temp = head;
            job_t *last_valid = NULL;

            while (temp)
            {
                if (temp->pid > 0)
                last_valid = temp;  // update last valid job
                temp = temp->next;
            }

            if (!last_valid)
            {
                printf("bg: no current job\n");   // or fg message
                return;
            }

            temp = last_valid;   // select the most recent valid job

            if (temp->state == RUNNING)
            {
                printf("bg: job already running\n");
                return;
            }

            kill(temp->pid, SIGCONT);
            temp->state = RUNNING;

            printf("[%d] %s &\n", temp->pid, temp->command);
        }
        else
        {
            printf("bg: no current job\n");
        }
    }
}
