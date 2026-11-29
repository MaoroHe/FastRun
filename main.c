#include <stdio.h>

int main(int argc, char *argv[]) {

    if (argc == 1) {
        printf("FastRun v0.1.0\n");
        printf("\n\tUsage: fastrun [file]\n");
        printf("\n\tCompile and run your code easily !\n");

        return 0;
    }
    else if (argc == 2) {
        printf("Selected file : %s\n", argv[1]);

        return 0;
    }
    else if (argc > 2) {
        fprintf(stderr, "Error : Too many arguments.\n");

        return 1;
    }
}