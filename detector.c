#include <string.h>
#include <stdio.h>
#include "detector.h"

const char *getExtension(const char *filename) {
    return strrchr(filename, '.');
}

const char *getLanguage(const char *filetype) {
    if (strcmp(filetype, ".c") == 0)
    {
        return "C";
    }
    else if (strcmp(filetype, ".py") == 0)
    {
        return "Python";
    } else {
        return NULL;
    }
    
}

void getOutputName(const char *file, const char *extension, char *output) {
    size_t length = strlen(file) - strlen(extension);
    
    strncpy(output, file, length);
    output[length] = '\0';
}