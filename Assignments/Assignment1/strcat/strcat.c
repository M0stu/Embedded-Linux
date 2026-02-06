#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void usage(const char *prog)
{
    printf("Usage:\n");
    printf("  %s \"str1\" \"str2\" [str3 ...]\n", prog);
    printf("  %s -s \"sep\" \"str1\" \"str2\" [str3 ...]\n", prog);
    printf("Options:\n");
    printf("  -s    Separator string\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[])
{
    int opt;
    const char *sep = "";

    while ((opt = getopt(argc, argv, "hs:")) != -1) {
        switch (opt) {
        case 's':
            sep = optarg;
            break;
        case 'h':
            usage(argv[0]);
            return 0;
        default:
            usage(argv[0]);
            return 1;
        }
    }

    if (argc - optind < 2) {
        fprintf(stderr, "Error: at least two strings required\n");
        usage(argv[0]);
        return 1;
    }

    /* Print first string */
    fputs(argv[optind], stdout);

    /* Print remaining strings with separator */
    for (int i = optind + 1; i < argc; i++) {
        fputs(sep, stdout);
        fputs(argv[i], stdout);
    }

    putchar('\n');
    return 0;
}
