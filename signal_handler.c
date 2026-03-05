#include"main.h"

// Handles Ctrl+C, Ctrl+Z and child exit
void signal_handler(int signum)
{
    if(signum == SIGINT)
    {
        if(pid == 0)
        {
            printf("\n");
            printf("%s ", prompt);
            fflush(stdout);
        }
    }
    else if(signum == SIGTSTP)
    {
        if(pid == 0)
        {
            printf("\n");
            printf("%s ", prompt);
            fflush(stdout);
        }
    }
    else if(signum == SIGCHLD)
    {
        int cpid;

        //use waitpid to clear the resources
        while ((cpid = waitpid(-1, &status, WNOHANG)) > 0)
        {
            mark_job_done(cpid);  
        }
    }
}