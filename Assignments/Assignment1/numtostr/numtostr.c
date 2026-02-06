#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s number           # Convert number to digit words\n", prog);
    printf("  %s -w number        # Convert number to full words\n", prog);
    printf("Options:\n");
    printf("  -w    Full words\n");
    printf("  -h    Show this help\n");
}

// Arrays for digit and full words
char *digits_words[] = {"zero","one","two","three","four","five","six","seven","eight","nine"};
char *num_words_1to19[] = {"one","two","three","four","five","six","seven","eight","nine",
                           "ten","eleven","twelve","thirteen","fourteen","fifteen",
                           "sixteen","seventeen","eighteen","nineteen"};
char *tens_words[] = {"","","twenty","thirty","forty","fifty","sixty","seventy","eighty","ninety"};

// Function to convert numbers < 1000 to words
void convert_hundreds(int n) {
    if (n >= 100) {
        printf("%s hundred", num_words_1to19[n/100 -1]);
        n %= 100;
        if (n) printf(" ");
    }
    if (n >= 20) {
        printf("%s", tens_words[n/10]);
        if (n % 10) printf(" %s", num_words_1to19[n%10 -1]);
    } else if (n >= 1) {
        printf("%s", num_words_1to19[n-1]);
    } else if (n == 0) {
        if (n==0) printf("zero");
    }
}

int main(int argc, char *argv[]) {
    int opt;
    int full_words = 0;

    while ((opt = getopt(argc, argv, "wh")) != -1) {
        switch(opt) {
            case 'w': full_words = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: number required\n");
        usage(argv[0]);
        return 1;
    }

    char *num_str = argv[optind];
    int number = atoi(num_str);

    if (!full_words) {
        // Digit by digit
        for (int i = 0; num_str[i] != '\0'; i++) {
            if (num_str[i] >= '0' && num_str[i] <= '9') {
                printf("%s", digits_words[num_str[i]-'0']);
                if (num_str[i+1] != '\0') printf(" ");
            }
        }
        printf("\n");
    } else {
        if (number == 0) {
            printf("zero\n");
        } else {
            if (number >= 1000) {
                printf("%s thousand ", digits_words[number/1000]);
                number %= 1000;
            }
            if (number) convert_hundreds(number);
            printf("\n");
        }
    }

    return 0;
}
