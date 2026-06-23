#include <stdio.h>
#include <stdint.h>

typedef unsigned __int128 uint128_t;

// For unsigned:
void printu128(unsigned __int128 n) {
    if (n > 9) printu128(n / 10);
    putchar('0' + (int)(n % 10));
}

uint128_t fib_128(uint128_t num) {
    if (num < 2) return num;
    int bits = __builtin_clzg(num);
    num <<= bits;
    uint128_t mask = (uint128_t)(1) << ((sizeof(num) * __CHAR_BIT__) - 1);
    bits = (sizeof(num) * __CHAR_BIT__) - bits;
    uint128_t a = 0, b = 1, c; 
    while (bits) {
        c = a;
        a = a * (2*b - a);
        b = c * c + b * b;
        if (num & mask) {
            c = a;
            a = b;
            b += c;
        }
        num *= 2;
        bits--;
    }
    return a;
}

uint64_t fib_64(uint64_t num) {
    if (num < 2) return num;
    int bits = __builtin_clzg(num);
    num <<= bits;
    uint64_t mask = (uint64_t)(1) << ((sizeof(num) * __CHAR_BIT__) - 1);
    bits = (sizeof(num) * __CHAR_BIT__) - bits;
    uint64_t a = 0, b = 1, c; 
    while (bits) {
        c = a;
        a = a * (2*b - a);
        b = c * c + b * b;
        if (num & mask) {
            c = a;
            a = b;
            b += c;
        }
        num *= 2;
        bits--;
    }
    return a;
}

int main() {
    uint128_t num = (uint128_t)(10);
    printu128(fib_128(num));
}