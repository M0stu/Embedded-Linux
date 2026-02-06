#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog)
{
    printf("Usage:\n");
    printf("  %s \"string\" -s START -e END\n", prog);
    printf("  %s \"string\" -n N\n", prog);
    printf("  %s \"string\" -l N\n", prog);
    printf("Options:\n");
    printf("  -s    Start position (0-based)\n");
    printf("  -e    End position (exclusive)\n");
    printf("  -n    First N characters\n");
    printf("  -l    Last N characters\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[])
{
    int opt;
    int start = -1, end = -1, first_n = -1, last_n = -1;

    while ((opt = getopt(argc, argv, "hs:e:n:l:")) != -1) {
        switch (opt) {
        case 's': start = atoi(optarg); break;
        case 'e': end = atoi(optarg); break;
        case 'n': first_n = atoi(optarg); break;
        case 'l': last_n = atoi(optarg); break;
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

    const char *str = argv[optind];
    size_t len = strlen(str);

    if (start != -1 && end != -1) {
        if (start < 0) start = 0;
        if (end > (int)len) end = len;
        if (start >= end) {
            fprintf(stderr, "Error: start >= end\n");
            return 1;
        }
        fwrite(str + start, 1, end - start, stdout);
    } else if (first_n != -1) {
        if (first_n > (int)len) first_n = len;
        fwrite(str, 1, first_n, stdout);
    } else if (last_n != -1) {
        if (last_n > (int)len) last_n = len;
        fwrite(str + len - last_n, 1, last_n, stdout);
    } else {
        fprintf(stderr, "Error: no valid option provided\n");
        usage(argv[0]);
        return 1;
    }

    putchar('\n');
    return 0;
}
