#include"main.h"

// Insert job at end of list
void insert_at_last(pid_t pid, char *cmd)
{
    // Validate inputs
    if (pid <= 0 || cmd == NULL || cmd[0] == '\0')
        return;

    // Allocate memory for new job
    job_t *new = malloc(sizeof(job_t));

    // Store job details
    new->pid = pid;
    strcpy(new->command, cmd);

    new->state = STOPPED;   // Job is stopped initially

    new->next = NULL;

    // If list is empty, make this the first job
    if (!head)
    {
        head = new;
        return;
    }

    // Traverse to last job
    job_t *temp = head;
    while (temp->next)
        temp = temp->next;

    // Insert job at the end
    temp->next = new;
}

// Remove the last job from the list
void delete_at_last(void)
{
    // If list is empty, do nothing
    if (!head)
        return;

    // If only one job exists
    if (!head->next)
    {
        free(head);
        head = NULL;
        return;
    }

    // Traverse to second last job
    job_t *temp = head;
    while (temp->next->next)
        temp = temp->next;

    // Delete last job
    free(temp->next);
    temp->next = NULL;
}

void mark_job_done(pid_t pid)
{
    job_t *temp = head;

    while (temp)
    {
        if (temp->pid == pid)
        {
            temp->pid = 0;   // mark invalid
            temp->state = DONE;
            return;
        }
        temp = temp->next;
    }
}

void print_jobs(void)
{
    job_t *curr = head;
    job_t *prev = NULL;

    while (curr)
    {
        if (curr->pid == 0)
        {
            job_t *to_delete = curr; // Save current node for deletion

            if (prev == NULL)
            {
                // deleting head
                head = curr->next;
                curr = head;
            }
            else  
            {
                //deleting middle or last node
                prev->next = curr->next;
                curr = curr->next;
            }

            free(to_delete); // Free memory of deleted job node
        }
        else
        {
            prev = curr;
            curr = curr->next;
        }
    }

    // Now print remaining jobs
    curr = head;
    int i = 1;
    while (curr)
    {
        printf("[%d] %s  %s  [%d]\n", i++, curr->state == STOPPED ? "Stopped" : "Running", curr->command, curr->pid);
        curr = curr->next;
    }
}

