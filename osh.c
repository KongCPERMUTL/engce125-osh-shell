/* osh_skeleton.c : starter code for the UNIX Shell project (phase 1)
   read a line, split words, fork() + execvp(); trailing & = no wait
   TODO by group: !! (history), < and > (redirection), | (pipe) */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 80
#define MAX_ARGS (MAX_LINE / 2 + 1)

/* split line into args, return count; *bg = 1 if last word is & */
static int parse(char *line, char *args[], int *bg) {
    int n = 0;
    *bg = 0;
    char *tok = strtok(line, " \t\n");
    while (tok != NULL && n < MAX_ARGS - 1) {
        args[n++] = tok;
        tok = strtok(NULL, " \t\n");
    }
    if (n > 0 && strcmp(args[n - 1], "&") == 0) { *bg = 1; n--; }
    args[n] = NULL;
    return n;
}

int main(void) {
    char line[MAX_LINE + 2];
    char *args[MAX_ARGS];
    int bg;

    for (;;) {
        /* reap finished background children (no zombies) */
        while (waitpid(-1, NULL, WNOHANG) > 0)
            ;
        printf("osh> ");
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL) break;
        if (parse(line, args, &bg) == 0) continue;
        if (strcmp(args[0], "exit") == 0) break;

        pid_t pid = fork();
        if (pid < 0) { perror("fork"); continue; }
        if (pid == 0) {
            execvp(args[0], args);
            perror(args[0]);       /* reached only if exec failed */
            _exit(127);
        }
        if (!bg) waitpid(pid, NULL, 0);
        else printf("[bg] pid %d\n", pid);
    }
    printf("\n");
    return 0;
}
