#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>

void usage(const char *prog)
{
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("  %s -f file\n", prog);
    printf("Options:\n");
    printf("  -f    Read from file\n");
    printf("  -h    Show this help\n");
}

void print_lower_stream(FILE *fp)
{
    int c;
    while ((c = fgetc(fp)) != EOF) {
        putchar(tolower((unsigned char)c));
    }
}

void print_lower_string(const char *str)
{
    while (*str) {
        putchar(tolower((unsigned char)*str));
        str++;
    }
    putchar('\n');
}

int main(int argc, char *argv[])
{
    int opt;
    const char *filename = NULL;

    while ((opt = getopt(argc, argv, "hf:")) != -1) {
        switch (opt) {
        case 'f':
            filename = optarg;
            break;
        case 'h':
            usage(argv[0]);
            return 0;
        default:
            usage(argv[0]);
            return 1;
        }
    }

    if (filename) {
        FILE *fp = fopen(filename, "r");
        if (!fp) {
            perror("fopen");
            return 1;
        }
        print_lower_stream(fp);
        fclose(fp);
    } else if (optind < argc) {
        print_lower_string(argv[optind]);
    } else {
        fprintf(stderr, "Error: no input provided\n");
        usage(argv[0]);
        return 1;
    }

    return 0;
}
