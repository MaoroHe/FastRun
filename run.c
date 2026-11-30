#include "run.h"
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int compileC(const char *file, const char *output) {
    pid_t pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Process creation failed.\n");

        return 1;
    }
    else if (pid == 0) {
        char *args[] = {"gcc", (char *)file, "-o", (char *)output, NULL};

        execvp(args[0], args);

        perror("execvp");
        _exit(1);
    }
    else {
        int status;

        if (waitpid(pid, &status, 0) == -1)
        {
            perror("waitpid");
            return 1;
        }

        if (WIFEXITED(status))
        {
            return WEXITSTATUS(status);
        }
        else
        {
            return 1;
        }
    }
}