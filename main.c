#include <stdio.h>
#include <string.h>
#include "cli.h"
#include "detector.h"
#include "run.h"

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

        size_t length = strlen(argv[1]) - strlen(extension);

        printf("Selected file : %s\n", argv[1]);

        const char *language = getLanguage(extension);

        if (language == NULL)
        {
            fprintf(stderr, "Error : This language is not supported.\n");
        
            return 1;
        }
        
        printf("Language : %s\n", language);

        char output[length + 1];

        getOutputName(argv[1], extension, output);
        printf("Output : %s\n", output);

        if (strcmp(language, "C") == 0)
        {
            printf("Compiling...\n");
            if (compileC(argv[1], output) == 0)
            {
                printf("Compilation successful !\n");

                printf("Running...\n\n");
                return runC(output);
            }
            else
            {
                fprintf(stderr, "Error : Compilation not successful.\n");

                return 1;
            }
        }
        

        return 0;
    }
    else if (argc > 2) {
        fprintf(stderr, "Error : Too many arguments.\n");

        return 1;
    }
}