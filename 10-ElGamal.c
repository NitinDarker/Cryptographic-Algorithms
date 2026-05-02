#include <stdio.h>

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

void generatePublic(long long p, long long g, long long x, long long *y) {
    *y = modexp(g, x, p); // y = g^x mod p
}

void elgamalEncrypt(long long p, long long g, long long y, long long m, long long k, long long *c1, long long *c2) {
    *c1 = modexp(g, k, p);
    long long s = modexp(y, k, p); // shared secret
    *c2 = (m * s) % p;
}

long long elgamalDecrypt(long long p, long long x, long long c1, long long c2) {
    long long s = modexp(c1, x, p);
    long long s_inv = modexp(s, p - 2, p);
    return (c2 * s_inv) % p;
}

int main() {
    long long p, g, x, y;
    int choice;

    printf("Enter prime (p): ");
    scanf("%lld", &p);

    printf("Enter primitive root (g): ");
    scanf("%lld", &g);

    printf("Enter private key (x): ");
    scanf("%lld", &x);

    generatePublic(p, g, x, &y);

    printf("Public Key (p, g, y): (%lld, %lld, %lld)\n", p, g, y);

    while (1) {
        printf("\n1. Encrypt\n2. Decrypt\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 3) break;

        if (choice == 1) {
            long long m, k, c1, c2;

            printf("Enter message (m < p): ");
            scanf("%lld", &m);

            printf("Enter random k: ");
            scanf("%lld", &k);

            elgamalEncrypt(p, g, y, m, k, &c1, &c2);

            printf("Ciphertext: (%lld, %lld)\n", c1, c2);
        } else if (choice == 2) {
            long long c1, c2;

            printf("Enter ciphertext c1: ");
            scanf("%lld", &c1);

            printf("Enter ciphertext c2: ");
            scanf("%lld", &c2);

            long long m = elgamalDecrypt(p, x, c1, c2);
            printf("Decrypted message: %lld\n", m);
        } else {
            printf("Invalid choice\n");
        }
    }

    return 0;
}