#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "jobs.h"

#define MAXLINE 1024
pid_t fg_pid = 0;

/* ---------- SIGNAL HANDLERS ---------- */

void sigchld_handler(int sig) {
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG | WUNTRACED)) > 0) {
        job *j = get_job_by_pid(pid);
        if (!j) continue;

        if (WIFEXITED(status) || WIFSIGNALED(status))
            remove_job(pid);
        else if (WIFSTOPPED(status))
            j->state = STOPPED;
    }
}

void sigint_handler(int sig) {
    if (fg_pid) kill(-fg_pid, SIGINT);
}

void sigtstp_handler(int sig) {
    if (fg_pid) kill(-fg_pid, SIGTSTP);
}

/* ---------- EXECUTE PIPELINE ---------- */

void execute_pipeline(char **cmds, int n, int bg) {
    int pipes[2*(n-1)];
    for (int i = 0; i < n-1; i++)
        pipe(pipes + i*2);

    for (int i = 0; i < n; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            setpgid(0, 0);

            if (i > 0)
                dup2(pipes[(i-1)*2], 0);
            if (i < n-1)
                dup2(pipes[i*2 + 1], 1);

            for (int j = 0; j < 2*(n-1); j++)
                close(pipes[j]);

            execlp("sh", "sh", "-c", cmds[i], NULL);
            exit(1);
        }

        if (i == 0) setpgid(pid, pid);
        setpgid(pid, pid);

        if (!bg && i == 0) fg_pid = pid;
    }

    for (int i = 0; i < 2*(n-1); i++)
        close(pipes[i]);

    if (!bg) {
        waitpid(fg_pid, NULL, WUNTRACED);
        fg_pid = 0;
    } else {
        add_job(fg_pid, RUNNING, cmds[0]);
    }
}

/* ---------- MAIN ---------- */

int main() {
    char line[MAXLINE];

    signal(SIGCHLD, sigchld_handler);
    signal(SIGINT, sigint_handler);
    signal(SIGTSTP, sigtstp_handler);

    while (1) {
        printf("myshell> ");
        fflush(stdout);
        if (!fgets(line, MAXLINE, stdin)) break;

        if (strncmp(line, "cd ", 3) == 0) {
            chdir(line + 3);
            continue;
        }

        if (strncmp(line, "jobs", 4) == 0) {
            list_jobs();
            continue;
        }

        int bg = strstr(line, "&") != NULL;
        char *cmds[10];
        int n = 0;

        cmds[n++] = strtok(line, "|");
        while ((cmds[n] = strtok(NULL, "|")))
            n++;

        execute_pipeline(cmds, n, bg);
    }
    return 0;
}
