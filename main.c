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

    if (argc > 2) {
        fprintf(stderr, "Error : Too many arguments.\n");

        return 1;
    }
    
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

    if (strcmp(language, "C") == 0)
    {
        size_t length = strlen(argv[1]) - strlen(extension);    
        
        char output[length + 1];
        getOutputName(argv[1], extension, output);

        printf("Output : %s\n", output);

        printf("Compiling...\n");
        if (compileC(argv[1], output) != 0)
        {
            fprintf(stderr, "Error : Compilation not successful.\n");

            return 1;
        }

        printf("Compilation successful !\n");

        printf("Running...\n\n");
        return runC(output);
    }
    
    if (strcmp(language, "Python") == 0)
    {
        printf("Running...\n\n");
        return runPython(argv[1]);
        
    }
    else
    {
        fprintf(stderr, "Error : Unsupported Language.");

        return 1;
    }
}