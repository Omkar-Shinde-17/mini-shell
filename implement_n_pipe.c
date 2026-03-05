#include"main.h"

void implement_n_pipe(int argc, char **argv)
{
    int cmd_pos[argc], pipe_index[argc];
    int pipe_count=0, x=0, i=0;
    pid_t pid;
    int com_count;
    int  prev_fd = -1; // Stores read end of previous pipe

    // Find all pipe positions
    for(i=1; i < argc ; i++)
    {
        if(strcmp(argv[i], "|") == 0)
        {
            pipe_index[pipe_count++] = i;
        }
    }

    // If no pipe is found
    if (pipe_count == 0)
    {
        printf("ERROR: No pipe found\n");
        return;
    }

    com_count = pipe_count+1;  // Number of commands is pipes + 1
    printf("com_count = %d\n", com_count);
    printf("argc = %d\n", argc);

    // Store starting positions of each command
    cmd_pos[0] = 0;
    for(i=0; i < pipe_count; i++)
    {
        argv[pipe_index[i]] = NULL;  // Replace '|' with NULL
        cmd_pos[i+1] = pipe_index[i]+1;
    }

    // Create pipeline
    for(i=0; i < com_count; i++)
    {
        int fd[2];

        // Create pipe for all except last command
        if(i < com_count-1)
        {
            if (pipe(fd) == -1) 
            {
                perror("pipe");
                return;
            }
        }

        pid = fork();
        if(pid < 0)
        {
            perror("fork");
            return;
        }

        if(pid == 0)
        {
            // Read from previous pipe if not first command
            if(prev_fd != -1)
            {
                dup2(prev_fd, 0);
                close(prev_fd);
            }

            // Write to next pipe if not last command
            if(i < com_count-1)
            {
                close(fd[0]);
                dup2(fd[1], 1); 
                close(fd[1]);
            }

            if(execvp(argv[cmd_pos[i]], &argv[cmd_pos[i]]) == -1)  // Execute command
            {
                perror("execvp");
                _exit(1);
            }
        }
        else
        {
            // Close previous read end
            if(prev_fd != -1)
            close(prev_fd);

            // Save read end for next command
            if(i < com_count-1)
            {
                close(fd[1]);
                prev_fd = fd[0];
            }
        }
    }

    // Wait for all children processes
    for(i=0; i < com_count; i++)
        wait(NULL);
}