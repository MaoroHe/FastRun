#include "run.h"
#include "detector.h"
#include "utils.h"
#include <stdio.h>
#include <stdbool.h>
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

// C

int compileC(const char *file, const char *output) {
    char *args[] = {"gcc", (char *)file, "-o", (char *)output, NULL};

    return executeCommand(args);
}

int runC(const char *output) {
    size_t length = strlen(output);

    char path[length + 3];

    if (output[0] == '/')
    {
        snprintf(path, sizeof(path), "%s", output);
    }
    else
    {
        snprintf(path, sizeof(path), "./%s", output);
    }

    char *args[] = {path, NULL};

    return executeCommand(args);
}

int handleC(const char *file, const char *extension) {
    char directory[] = "/tmp/fastrun-XXXXXX";
    size_t length = strlen(directory) + strlen("/program");

    if (createTempDir(directory) == false) {
        fprintf(stderr, "Error : Can't init temporary directory.\n");
        
        return 1;
    }

    printf("Temporary directory : %s\n", directory);
        
    char output[length + 1];
    getOutputName(file, extension, output);    

    printf("Output : %s\n", output);

    if (fileExists(output) == true)
    {
        fprintf(stderr, "Error : Output file already exist.\n");

        return 1;
    }

    printf("Compiling...\n");
    if (compileC(file, output) != 0)
    {
        fprintf(stderr, "Error : Compilation not successful.\n");

        return 1;
    }

    printf("Compilation successful !\n");

    printf("Running...\n\n");
    return runC(output);
}

// Python

int runPython(const char *file) {
    char *args[] = {"python3", (char *)file, NULL};

    return executeCommand(args);
}