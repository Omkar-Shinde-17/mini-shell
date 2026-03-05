#include"main.h"

// Global variables used across files
char *external_commands[200];
char *argv[50];
int pid = 0;
int status;
job_t *head = NULL;
char last_cmd[40];

// Reads input and decides how to execute it
void scan_input(char *prompt, char *input_string)
{
    int found = 0;
    char ch;

    // Register signal handlers
    signal(SIGINT, signal_handler);    //Ctrl+C doesn’t kill the shell
    signal(SIGTSTP, signal_handler);
    signal(SIGCHLD, signal_handler);

    // Load external commands list
    extract_external_commands(external_commands);

    while(1)
    {
        // Display prompt
        printf("%s ", prompt);
    
        scanf(" %[^\n]", input_string);

        // Change shell prompt
        if((strncmp(input_string, "PS1=", 4)) == 0)
        {
            found = 0;
            for(int i=0; input_string[i]!= '\0'; i++)
            {
                if(isspace((unsigned char)input_string[i]))
                {
                    found = 1;
                    break;
                }
            }

            if(found)
            {
               printf("usage: PS1=<new_prompt>\n");
            }
            else
            {
                printf("Change prompt? (y/n): ");
                scanf(" %c", &ch);

                if(ch == 'y' || ch == 'Y')
                {
                   strcpy(prompt, (input_string+4));
                }
                else
                {
                  printf("Prompt is not changed\n");
                }
            }
        }
        else
        {
            // Extract command
            char *cmd = get_command(input_string);

            // Identify command type
            int res = check_command_type(cmd);

            if(res == BUILTIN)  
            {
                execute_internal_commands(input_string);
            }
            else if(res == EXTERNAL) 
            {
                strcpy(last_cmd, input_string);

                char *temp = input_string;
                char *token;
                int pipe_flag = 0, count=0, i=0;

                token = strtok(temp, " ");

                // Tokenize input
                while(token)
                {
                    count++;
                    argv[i++] = token;          //Convert 1D array (input_string) to 2D array (argv)
                    token = strtok(NULL, " ");  //Return the next token
                }
                argv[i] = NULL;

                // Check for pipes
                for(i=0; argv[i] != NULL; i++)
                {
                    if(strcmp(argv[i], "|") == 0)
                    {
                        pipe_flag = 1;
                        break;
                    }
                }

                // Check background execution
                int bg_flag = 0;
                if (argv[count-1] && strcmp(argv[count-1], "&") == 0)
                {
                  bg_flag = 1;
                  argv[count-1] = NULL;
                }

                pid = fork();
                if(pid == 0)
                {
                    //signal handlers are reset to their default behavior
                    signal(SIGINT, SIG_DFL);
                    signal(SIGTSTP, SIG_DFL);
                    signal(SIGCHLD, SIG_DFL);
    
                    if(pipe_flag == 1)
                    {
                        implement_n_pipe(count, argv);
                    }
                    else
                    {
                        execute_external_commands(argv);
                    }
                }
                else if(pid > 0)
                {
                    if (!bg_flag)
                    {
                        int cpid = pid; 
                        waitpid(pid, &status, WUNTRACED);

                        if (WIFSTOPPED(status) && pid > 0)
                        {
                           printf("[Stopped] %s\n", last_cmd);
                           insert_at_last(cpid, last_cmd);
                        }
                    }
                    else
                    {
                       printf("[Background pid %d]\n", pid);
                    }
                    //pid = 0;
                }
            }
            else
            {
                printf("Command not found\n");
            }
        }
    }
}
