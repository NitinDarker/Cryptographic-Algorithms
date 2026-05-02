#include <stdio.h>

// GCD
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Fast modular exponentiation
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

// Modular inverse (simple)
long long modInverse(long long e, long long phi) {
    for (long long d = 1; d < phi; d++) {
        if ((d * e) % phi == 1)
            return d;
    }
    return -1;
}

// Key generation
int generateKeys(long long p, long long q,
                 long long *n, long long *e, long long *d) {

    *n = p * q;
    long long phi = (p - 1) * (q - 1);

    *e = 2;
    while (*e < phi) {
        if (gcd(*e, phi) == 1) break;
        (*e)++;
    }

    *d = modInverse(*e, phi);
    if (*d == -1) return 0;

    return 1;
}

// SIGN: signature = m^d mod n
long long sign(long long message, long long d, long long n) {
    return modexp(message, d, n);
}

// VERIFY: check m == (sig^e mod n)
int verify(long long message, long long signature,
           long long e, long long n) {

    long long recovered = modexp(signature, e, n);
    return recovered == message;
}

int main() {
    long long p, q;
    long long n, e, d;
    int choice;

    printf("Enter prime p: ");
    scanf("%lld", &p);

    printf("Enter prime q: ");
    scanf("%lld", &q);

    if (!generateKeys(p, q, &n, &e, &d)) {
        printf("Key generation failed\n");
        return 1;
    }

    printf("Public Key (e, n): (%lld, %lld)\n", e, n);
    printf("Private Key (d, n): (%lld, %lld)\n", d, n);

    while (1) {
        printf("\n1. Sign\n2. Verify\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 3) break;

        if (choice == 1) {
            long long m;
            printf("Enter message (number): ");
            scanf("%lld", &m);

            long long sig = sign(m, d, n);
            printf("Signature: %lld\n", sig);
        } 
        else if (choice == 2) {
            long long m, sig;

            printf("Enter original message: ");
            scanf("%lld", &m);

            printf("Enter signature: ");
            scanf("%lld", &sig);

            if (verify(m, sig, e, n))
                printf("Signature VALID\n");
            else
                printf("Signature INVALID\n");
        } 
        else {
            printf("Invalid choice\n");
        }
    }

    return 0;
}