#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "cli.h"
#include "detector.h"
#include "run.h"
#include "utils.h"

int main(int argc, char *argv[]) {

    // vérif de la commande

    if (argc == 1) {
        displayHelp();
        return 0;
    }

    if (argc > 2) {
        fprintf(stderr, "Error : Too many arguments.\n");

        return 1;
    }

    // vérifie que le dossier existe

    if (fileExists(argv[1]) == false)
    {
        fprintf(stderr, "Error : File not found or inaccessible.\n");

        return 1;
    }

    // vérifie que c'est un fichier et non un dossier

    if (isRegularFile(argv[1]) == false)
    {
        fprintf(stderr, "Error : This is not a file.\n");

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
        return handleC(argv[1], extension);
    }
    
    if (strcmp(language, "Python") == 0)
    {
        printf("Running...\n\n");
        return runPython(argv[1]);
        
    }
    else
    {
        fprintf(stderr, "Error : Unsupported Language.\n");

        return 1;
    }
}