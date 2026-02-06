#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>
#include <string.h>


void usage(const char *prog)
{
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("  %s -f file\n", prog);
    printf("Options:\n");
    printf("  -f    Read from file\n");
    printf("  -h    Show this help\n");
}

void print_upper_stream(FILE *fp)
{
    int c;
    while ((c = fgetc(fp)) != EOF) {
        putchar(toupper((unsigned char)c));
    }
}

void print_upper_string(const char *str)
{
    while (*str) {
        putchar(toupper((unsigned char)*str));
        str++;
    }
    putchar('\n');
}

int main(int argc, char *argv[]) {
    char c;
    FILE *input = stdin;

    if (argc == 2 && strcmp(argv[1], "-f") != 0) {
        /* read string from argv[1] */
        for (size_t i = 0; i < strlen(argv[1]); i++) {
            putchar(toupper((unsigned char)argv[1][i]));
        }
        putchar('\n');
        return 0;
    } else if (argc == 3 && strcmp(argv[1], "-f") == 0) {
        /* read from file */
        input = fopen(argv[2], "r");
        if (!input) {
            perror("fopen");
            return 1;
        }
    }

    /* read from stdin or file */
    while ((c = fgetc(input)) != EOF) {
        putchar(toupper((unsigned char)c));
    }

    if (input != stdin) fclose(input);

    return 0;
}