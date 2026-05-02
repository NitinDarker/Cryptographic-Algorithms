#include <stdio.h>

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long long modexp(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;

    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

long long modInverse(long long e, long long phi) {
    for (long long d = 1; d < phi; d++) {
        if ((d * e) % phi == 1) return d;
    }
    return -1;
}

int generateKeys(long long p, long long q, long long *n, long long *e, long long *d) {
    *n = p * q;
    long long phi = (p - 1) * (q - 1);

    *e = 2; // pick smallest valid e
    while (*e < phi) {
        if (gcd(*e, phi) == 1) break;
        (*e)++;
    }

    *d = modInverse(*e, phi);
    if (*d == -1) return 0;

    return 1;
}

long long rsa(long long input, long long key, long long n) {
    return modexp(input, key, n);
}

int main() {
    long long p, q, n, e, d;
    int choice;

    printf("Enter prime p: ");
    scanf("%lld", &p);

    printf("Enter prime q: ");
    scanf("%lld", &q);

    if (!generateKeys(p, q, &n, &e, &d)) {
        printf("Key generation failed\n");
        return 1;
    }

    printf("Public Key: (%lld, %lld)\n", e, n);
    printf("Private Key: (%lld, %lld)\n", d, n);

    while (1) {
        long long input;

        printf("\n1. Encrypt\n2. Decrypt\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 3) break;

        printf("Enter number: ");
        scanf("%lld", &input);

        if (choice == 1) {
            printf("Encrypted: %lld\n", rsa(input, e, n));
        } else if (choice == 2) {
            printf("Decrypted: %lld\n", rsa(input, d, n));
        } else {
            printf("Invalid choice\n");
        }
    }

    return 0;
}