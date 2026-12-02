#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/stat.h>

bool fileExists(const char *file) {
    return access(file, F_OK) == 0;
}

bool isRegularFile(const char *file) {
    struct stat info;

    if (stat(file, &info) != 0)
    {
        return false;
    }

    return S_ISREG(info.st_mode);
}

bool createTempDir(char *directory) {
    return mkdtemp(directory) != NULL;
}