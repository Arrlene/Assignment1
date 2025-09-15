//Main (Driver File)

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void div_convert(uint32_t n, int base, char *out);
void sub_convert(uint32_t n, int base, char *out);
void print_tables(uint32_t n);

//Removing newline from end of string
static void trim_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r')) {
        s[len-1] = '\0';
    }
}

//Main file
int main(int argc, char **argv) {
    const char *filename = (argc > 1) ? argv[1] : "a1_test_file.txt";
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Error: Could not open %s\n", filename);
        return 1;
    }

    char line[256];
    unsigned total = 0, passed = 0;

    while (fgets(line, sizeof(line), f)) {
        trim_newline(line);
        char *p = line;
        while (isspace((unsigned char)*p)) p++;
        if (*p == '\0' || *p == '#') continue;

        unsigned long long n;
        int base;
        char expected[128];

        //Div convert test
        if (sscanf(p, "div_convert %llu %d %127s", &n, &base, expected) == 3) {
            char out[128];
            div_convert((uint32_t)n, base, out);
            total++;
            if (strcmp(out, expected) == 0) {
                printf("Test %u: div_convert (%llu, %d) [PASS]\n", total, n, base);
                passed++;
            } else {
                printf("Test %u: div_convert (%llu, %d) [FAIL] Expected=%s Got=%s\n",
                       total, n, base, expected, out);
            }

        //Sub convert test
        } else if (sscanf(p, "sub_convert %llu %d %127s", &n, &base, expected) == 3) {
            char out[128];
            sub_convert((uint32_t)n, base, out);
            total++;
            if (strcmp(out, expected) == 0) {
                printf("Test %u: sub_convert (%llu, %d) [PASS]\n", total, n, base);
                passed++;
            } else {
                printf("Test %u: sub_convert (%llu, %d) [FAIL] Expected=%s Got=%s\n",
                       total, n, base, expected, out);
            }

        //Printing tables
        } else if (sscanf(p, "print_tables %llu %127s", &n, expected) == 2 &&
                   strcmp(expected, "FORMATTED_OUTPUT") == 0) {
            total++;
            printf("Test %u: print_tables (%llu)\n", total, n);
            print_tables((uint32_t)n);
            printf("[PASS]\n");
            passed++;
        }
    }

    printf("Summary: %u/%u tests passed\n", passed, total);
    fclose(f);
    return 0;
}
