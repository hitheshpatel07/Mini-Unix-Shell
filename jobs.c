#include "jobs.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static job *job_list = NULL;
static int jid_counter = 1;

void add_job(pid_t pid, job_state state, const char *cmd) {
    job *j = malloc(sizeof(job));
    j->jid = jid_counter++;
    j->pid = pid;
    j->state = state;
    strncpy(j->cmd, cmd, 255);
    j->cmd[255] = '\0';
    j->next = job_list;
    job_list = j;
}

void remove_job(pid_t pid) {
    job **p = &job_list;
    while (*p) {
        if ((*p)->pid == pid) {
            job *tmp = *p;
            *p = (*p)->next;
            free(tmp);
            return;
        }
        p = &(*p)->next;
    }
}

job* get_job_by_pid(pid_t pid) {
    job *j = job_list;
    while (j) {
        if (j->pid == pid) return j;
        j = j->next;
    }
    return NULL;
}

job* get_job_by_jid(int jid) {
    job *j = job_list;
    while (j) {
        if (j->jid == jid) return j;
        j = j->next;
    }
    return NULL;
}

void list_jobs() {
    job *j = job_list;
    while (j) {
        printf("[%d] %s %s\n",
            j->jid,
            j->state == RUNNING ? "Running" : "Stopped",
            j->cmd);
        j = j->next;
    }
}
