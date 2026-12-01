#include <unistd.h>
#include <stdbool.h>

bool fileExists(const char *file) {
    return access(file, F_OK) == 0;
}