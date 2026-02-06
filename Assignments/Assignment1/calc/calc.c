#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s -a num1 num2  # Addition\n", prog);
    printf("  %s -s num1 num2  # Subtraction\n", prog);
    printf("  %s -m num1 num2  # Multiplication\n", prog);
    printf("  %s -d num1 num2  # Division\n", prog);
    printf("  %s -p num1 num2  # Power\n", prog);
    printf("Options:\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int op = 0; // 1-add,2-sub,3-mul,4-div,5-pow

    while ((opt = getopt(argc, argv, "hasmdp")) != -1) {
        switch(opt) {
            case 'a': op = 1; break;
            case 's': op = 2; break;
            case 'm': op = 3; break;
            case 'd': op = 4; break;
            case 'p': op = 5; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind + 1 >= argc) {
        fprintf(stderr, "Error: two numeric arguments required\n");
        usage(argv[0]);
        return 1;
    }

    int num1 = atoi(argv[optind]);
    int num2 = atoi(argv[optind + 1]);
    int result = 0;

    switch(op) {
        case 1: result = num1 + num2; break;
        case 2: result = num1 - num2; break;
        case 3: result = num1 * num2; break;
        case 4: 
            if (num2 == 0) {
                fprintf(stderr, "Error: division by zero\n");
                return 1;
            }
            result = num1 / num2; 
            break;
        case 5: result = (int)pow(num1, num2); break;
        default: 
            fprintf(stderr, "Error: no operation specified\n");
            usage(argv[0]);
            return 1;
    }

    printf("%d\n", result);
    return 0;
}
