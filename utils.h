#include <stdbool.h>

bool fileExists(const char *file);

bool isRegularFile(const char *file);

bool createTempDir(char *directory);