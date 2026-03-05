#include"main.h"

// Extracts first word from input string
char *get_command(char *input_string)
{
    static char command[20];
    int i=0;

    while(input_string[i] != '\0')
    {
        if(input_string[i] != ' ')
        {
            command[i] = input_string[i];
        }
        else
        {
            break;
        }
        i++;
    }

    command[i] = '\0';  //null terminator
    return command;
}