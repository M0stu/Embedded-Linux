#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("Options:\n");
    printf("  -u    Count uppercase letters only\n");
    printf("  -l    Count lowercase letters only\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int upper_only = 0, lower_only = 0;

    while ((opt = getopt(argc, argv, "hul")) != -1) {
        switch(opt) {
            case 'h': 
                usage(argv[0]); 
                return 0;
            case 'u': upper_only = 1; break;
            case 'l': lower_only = 1; break;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: string required\n");
        usage(argv[0]);
        return 1;
    }

    char *str = argv[optind];
    int count = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (upper_only && isupper(str[i])) count++;
        else if (lower_only && islower(str[i])) count++;
        else if (!upper_only && !lower_only && isalpha(str[i])) count++;
    }

    printf("%d\n", count);

    return 0;
}
