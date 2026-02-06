#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog)
{
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("Options:\n");
    printf("  -l    Trim leading whitespace\n");
    printf("  -r    Trim trailing whitespace\n");
    printf("  -h    Show this help\n");
}

void strtrim(const char *str, int trim_leading, int trim_trailing)
{
    const char *start = str;
    const char *end = str + strlen(str);

    /* Trim leading */
    if (trim_leading) {
        while (*start && isspace((unsigned char)*start)) {
            start++;
        }
    }

    /* Trim trailing */
    if (trim_trailing) {
        const char *tmp = end;
        while (tmp > start && isspace((unsigned char)*(tmp - 1))) {
            tmp--;
        }
        end = tmp;
    }

    fwrite(start, 1, end - start, stdout);
    putchar('\n');
}

int main(int argc, char *argv[])
{
    int opt;
    int trim_leading = 1;
    int trim_trailing = 1;

    while ((opt = getopt(argc, argv, "lrh")) != -1) {
        switch (opt) {
        case 'l':
            trim_trailing = 0;
            break;
        case 'r':
            trim_leading = 0;
            break;
        case 'h':
            usage(argv[0]);
            return 0;
        default:
            usage(argv[0]);
            return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: missing string argument\n");
        usage(argv[0]);
        return 1;
    }

    strtrim(argv[optind], trim_leading, trim_trailing);

    return 0;
}
