#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

/* Check that every character of text is a valid digit in the given base */
int isValid(const char *text, int base) {
    if (*text == '\0') return 0;
    for (; *text; text++) {
        int c = toupper((unsigned char)*text);
        int value;
        if (c >= '0' && c <= '9') value = c - '0';
        else if (c >= 'A' && c <= 'F') value = c - 'A' + 10;
        else return 0;
        if (value >= base) return 0;
    }
    return 1;
}

/* Fill buffer with the binary digits of n, return number of digits */
int toBinary(unsigned long long n, char *bits) {
    char tmp[65];
    int i = 0, len = 0;
    if (n == 0) { bits[0] = '0'; bits[1] = '\0'; return 1; }
    while (n > 0) { tmp[i++] = (n % 2) ? '1' : '0'; n /= 2; }
    while (i > 0) bits[len++] = tmp[--i];
    bits[len] = '\0';
    return len;
}

/* Print binary grouped in 4 bits (nibbles) for easy reading */
void printGrouped(const char *bits, int len) {
    int pad = (4 - len % 4) % 4;
    for (int i = 0; i < pad; i++) putchar('0');
    for (int i = 0; i < len; i++) {
        if ((i + pad) % 4 == 0 && (i + pad) != 0) putchar(' ');
        putchar(bits[i]);
    }
}

/* Show the repeated division by 2 method */
void showDivisionSteps(unsigned long long n) {
    printf("\nDecimal to binary by repeated division by 2:\n");
    if (n == 0) { printf("  0 / 2 = 0 remainder 0\n"); return; }
    while (n > 0) {
        printf("  %llu / 2 = %llu remainder %llu\n", n, n / 2, n % 2);
        n /= 2;
    }
    printf("  Read the remainders from bottom to top.\n");
}

/* BCD: each decimal digit written as 4 bits */
void showBCD(unsigned long long n) {
    char dec[32];
    snprintf(dec, sizeof dec, "%llu", n);
    printf("BCD:         ");
    for (char *p = dec; *p; p++) {
        int d = *p - '0';
        for (int b = 3; b >= 0; b--) putchar((d >> b) & 1 ? '1' : '0');
        putchar(' ');
    }
    printf("\n");
}

/* 1's and 2's complement using the smallest standard width: 8, 16, 32 or 64 bits */
void showComplements(unsigned long long n) {
    int width = 8;
    if (n > 0x7FFFFFFFULL) width = 64;
    else if (n > 0x7FFFULL) width = 32;
    else if (n > 0x7FULL) width = 16;

    unsigned long long mask = (width == 64) ? ~0ULL : ((1ULL << width) - 1);
    unsigned long long ones = (~n) & mask;
    unsigned long long twos = (ones + 1) & mask;

    char b[65];
    printf("\nComplements (%d-bit):\n", width);
    int len = toBinary(n, b);
    printf("  Number:        ");
    for (int i = 0; i < width - len; i++) putchar('0');
    printf("%s\n", b);
    len = toBinary(ones, b);
    printf("  1's complement: ");
    for (int i = 0; i < width - len; i++) putchar('0');
    printf("%s\n", b);
    len = toBinary(twos, b);
    printf("  2's complement: ");
    for (int i = 0; i < width - len; i++) putchar('0');
    printf("%s  (this represents -%llu)\n", b, n);
}

int main(void) {
    int choice;
    char input[100];
    int bases[] = {0, 2, 8, 10, 16};
    const char *names[] = {"", "Binary", "Octal", "Decimal", "Hexadecimal"};

    printf("Number System Converter\n");

    while (1) {
        printf("\nEnter the base of your number:\n");
        printf("1. Binary\n2. Octal\n3. Decimal\n4. Hexadecimal\n5. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Please enter a number from 1 to 5.\n");
            while (getchar() != '\n');
            continue;
        }
        if (choice == 5) break;
        if (choice < 1 || choice > 4) {
            printf("Invalid choice.\n");
            continue;
        }

        int base = bases[choice];
        printf("Enter the %s number: ", names[choice]);
        scanf("%99s", input);

        if (!isValid(input, base)) {
            printf("Invalid number for base %d.\n", base);
            continue;
        }

        errno = 0;
        unsigned long long n = strtoull(input, NULL, base);
        if (n == ULLONG_MAX && errno == ERANGE) {
            printf("Number is too large (maximum is 64 bits).\n");
            continue;
        }

        char bits[65];
        int len = toBinary(n, bits);

        printf("\nResult\n");
        printf("Binary:      %s\n", bits);
        printf("Grouped:     ");
        printGrouped(bits, len);
        printf("\nOctal:       %llo", n);
        printf("\nDecimal:     %llu", n);
        printf("\nHexadecimal: %llX\n", n);

        char more;
        printf("\nShow working steps (BCD, division method, complements)? (y/n): ");
        scanf(" %c", &more);
        if (more == 'y' || more == 'Y') {
            printf("Bits needed: %d\n", len);
            showBCD(n);
            showDivisionSteps(n);
            showComplements(n);
        }
    }

    printf("Goodbye!\n");
    return 0;
}
