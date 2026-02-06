#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("  %s -i \"string\"\n", prog);
    printf("Options:\n");
    printf("  -i    Case-insensitive\n");
    printf("  -h    Show this help\n");
}

int is_consonant(char c, int case_insensitive) {
    if (!isalpha((unsigned char)c)) return 0; // ignore non-letters
    if (case_insensitive) c = tolower((unsigned char)c);
    return !(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
}

int count_consonants(const char *str, int case_insensitive) {
    int count = 0;
    for (size_t i = 0; i < strlen(str); i++) {
        if (is_consonant(str[i], case_insensitive)) count++;
    }
    return count;
}

int main(int argc, char *argv[]) {
    int opt;
    int case_insensitive = 0;

    while ((opt = getopt(argc, argv, "ih")) != -1) {
        switch(opt) {
            case 'i': case_insensitive = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    const char *input = NULL;
    if (optind < argc) {
        input = argv[optind];
    } else {
        fprintf(stderr, "Error: no input provided\n");
        usage(argv[0]);
        return 1;
    }

    int consonants = count_consonants(input, case_insensitive);
    printf("%d consonants\n", consonants);
    return 0;
}
