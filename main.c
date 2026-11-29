#include <stdio.h>
#include <string.h>
#include "cli.h"
#include "detector.h"

int main(int argc, char *argv[]) {

    if (argc == 1) {
        displayHelp();
        return 0;
    }
    else if (argc == 2) {     
        const char *extension = getExtension(argv[1]);

        if (extension == NULL)
        {
            fprintf(stderr, "Error : No filetype.\n");

            return 1;
        }
        

        printf("Selected file : %s\n", argv[1]);

        const char *language = getLanguage(extension);

        if (language == NULL)
        {
            fprintf(stderr, "Error : This language is not supported.\n");
        
            return 1;
        }
        
        printf("Language : %s\n", language);

        return 0;
    }
    else if (argc > 2) {
        fprintf(stderr, "Error : Too many arguments.\n");

        return 1;
    }
}