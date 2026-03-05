#include"main.h"

// Reads external commands from file
void extract_external_commands(char **external_commands)
{
    char ch;
    char buf[50] = {'\0'};
    int fd, i=0, j=0;

    fd = open("external_commands.txt", O_RDONLY);
    if(fd == -1)
    {
        perror("open");
        exit(1);
    }

    while(read(fd, &ch, 1) > 0)
    {
        if (ch != '\n' && ch != '\r')
        {
            buf[i++] = ch;
        }
        else
        {
            external_commands[j] = calloc(strlen(buf)+1, sizeof(char));
            strcpy(external_commands[j++], buf);
            external_commands[j] = NULL;

            memset(buf, '\0', 50);
            i=0;
        }
    }

    close(fd);
}