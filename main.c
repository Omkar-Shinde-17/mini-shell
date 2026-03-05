#include"main.h"

// Global shell prompt
char prompt[20] = "minishell$";
int main()
{
    // Clear terminal screen
    system("clear");
    char input_string[40];

    // Start shell input loop
    scan_input(prompt, input_string);
    return 0;
}