// CS 3503 Assignment 1 (Implementation file)
// Arlene Huerta

#include <stdio.h>
#include <stdint.h>
#include <string.h>

// First turn digit into a char

static char digit_to_char(int d)
{
    if (d < 10)
        return (char)('0' + d);
    return (char)('A' + (d - 10));
}

// Converting using div and remainder method
void div_convert(uint32_t n, int base, char *out)
{
    if (n == 0u)
    {
        out[0] = '0';
        out[1] = '\0';
        return;
    }

    char temp[65];
    int count = 0;

    while (n > 0u)
    {
        int rem = (int)(n % (uint32_t)base);
        n = n / (uint32_t)base;
        temp[count++] = digit_to_char(rem);
    }

    for (int i = 0; i < count; i++)
    {
        out[i] = temp[count - 1 - i];
    }
    out[count] = '\0';
}

// Converting using sub of powers method
void sub_convert(uint32_t n, int base, char *out)
{
    if (n == 0u)
    {
        out[0] = '0';
        out[1] = '\0';
        return;
    }

    //Finding highest pwr to prevent any overflow
    uint32_t b = (uint32_t)base;
    uint32_t pwr = 1u;
    while (pwr <= n / b)
    {
        pwr *= b;
    }

    int count = 0;
    while (pwr > 0u)
    {
        int digit = (int)(n / pwr);
        n -= (uint32_t)digit * pwr;
        out[count++] = digit_to_char(digit);
        pwr /= b;
    }
    out[count] = '\0';
}

// Printing given values, then shifted, and masked values
void print_tables(uint32_t n)
{
    char bin1[65], oct1[24], hex1[17];
    char bin2[65], oct2[24], hex2[17];
    char bin3[65], oct3[24], hex3[17];

    div_convert(n, 2, bin1);
    div_convert(n, 8, oct1);
    div_convert(n, 16, hex1);

    uint32_t nShift = n << 3;
    div_convert(nShift, 2, bin2);
    div_convert(nShift, 8, oct2);
    div_convert(nShift, 16, hex2);

    uint32_t nMask = n & 0xFFu;
    div_convert(nMask, 2, bin3);
    div_convert(nMask, 8, oct3);
    div_convert(nMask, 16, hex3);

    printf("Original: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin1, oct1, n, hex1);
    printf("Left Shift by 3: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin2, oct2, nShift, hex2);
    printf("AND with 0xFF: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin3, oct3, nMask, hex3);
}
