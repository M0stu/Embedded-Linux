#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>
#include <string.h>

void usage(const char *prog)
{
    printf("Usage:\n");
    printf("  %s \"str1\" \"str2\"\n", prog);
    printf("Options:\n");
    printf("  -i    Case-insensitive comparison\n");
    printf("  -h    Show this help\n");
}

int compare_strings(const char *s1, const char *s2, int case_insensitive)
{
    while (*s1 && *s2) {
        char c1 = *s1;
        char c2 = *s2;

        if (case_insensitive) {
            c1 = tolower((unsigned char)c1);
            c2 = tolower((unsigned char)c2);
        }

        if (c1 != c2)
            return 1; /* Not equal */

        s1++;
        s2++;
    }

    return (*s1 || *s2); /* 0 if both ended, 1 otherwise */
}

int main(int argc, char *argv[])
{
    int opt;
    int case_insensitive = 0;

    while ((opt = getopt(argc, argv, "ih")) != -1) {
        switch (opt) {
        case 'i':
            case_insensitive = 1;
            break;
        case 'h':
            usage(argv[0]);
            return 0;
        default:
            usage(argv[0]);
            return 1;
        }
    }

    if (argc - optind != 2) {
        fprintf(stderr, "Error: exactly two strings required\n");
        usage(argv[0]);
        return 1;
    }

    const char *s1 = argv[optind];
    const char *s2 = argv[optind + 1];

    if (compare_strings(s1, s2, case_insensitive) == 0) {
        printf("Equal\n");
        return 0;
    } else {
        printf("Not equal\n");
        return 1;
    }
}
