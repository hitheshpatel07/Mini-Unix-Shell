#ifndef JOBS_H
#define JOBS_H

#include <sys/types.h>

typedef enum { RUNNING, STOPPED } job_state;

typedef struct job {
    int jid;
    pid_t pid;
    job_state state;
    char cmd[256];
    struct job *next;
} job;

void add_job(pid_t pid, job_state state, const char *cmd);
void remove_job(pid_t pid);
job* get_job_by_pid(pid_t pid);
job* get_job_by_jid(int jid);
void list_jobs();

#endif
