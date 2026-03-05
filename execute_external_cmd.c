#include"main.h"

// Executes external command using execvp
void execute_external_commands(char **argv)
{
    execvp(argv[0], argv);
    perror("execvp");  // only runs if execvp fails
}
