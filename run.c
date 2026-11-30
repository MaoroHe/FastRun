#include "run.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

static int executeCommand(char *args[]) {
    pid_t pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Process creation failed.\n");

        return 1;
    }
    else if (pid == 0) {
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

int compileC(const char *file, const char *output) {
    char *args[] = {"gcc", (char *)file, "-o", (char *)output, NULL};

    return executeCommand(args);
}

int runC(const char *output) {
    size_t length = strlen(output);

    char path[length + 3];

    snprintf(path, sizeof(path), "./%s", output);

    char *args[] = {path, NULL};

    return executeCommand(args);
}

int runPython(const char *file) {
    char *args[] = {"python3", (char *)file, NULL};

    return executeCommand(args);
}