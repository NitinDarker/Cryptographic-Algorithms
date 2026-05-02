#include <ctype.h>
#include <stdio.h>
#include <string.h>

int buildKeyMatrix(char keyStr[], int key[2][2]) {
    if (strlen(keyStr) != 4) {
        return 0;
    }

    for (int i = 0; i < 4; i++) {
        if (!isalpha(keyStr[i])) {
            return 0;
        }
        char ch = toupper(keyStr[i]);
        key[i / 2][i % 2] = ch - 'A';
    }

    return 1;
}

int modInverse(int det) {
    det = (det % 26 + 26) % 26;
    for (int i = 1; i < 26; i++) {
        if ((det * i) % 26 == 1) {
            return i;
        }
    }
    return -1;
}

int getInverseKey(int key[2][2], int inv[2][2]) {
    int det = key[0][0] * key[1][1] - key[0][1] * key[1][0];
    int invDet = modInverse(det);

    if (invDet == -1) {
        return 0; // not invertible
    }

    inv[0][0] = key[1][1] * invDet;
    inv[1][1] = key[0][0] * invDet;
    inv[0][1] = -key[0][1] * invDet;
    inv[1][0] = -key[1][0] * invDet;

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            inv[i][j] = (inv[i][j] % 26 + 26) % 26;
        }
    }

    return 1;
}

void hill(char text[], int mat[2][2]) {
    int len = strlen(text);

    // pad if odd length
    if (len % 2 != 0) {
        text[len] = 'X';
        text[len + 1] = '\0';
        len++;
    }

    for (int i = 0; i < len; i += 2) {
        int a = text[i] - 'A';
        int b = text[i + 1] - 'A';

        int x = (mat[0][0] * a + mat[0][1] * b) % 26;
        int y = (mat[1][0] * a + mat[1][1] * b) % 26;

        text[i] = x + 'A';
        text[i + 1] = y + 'A';
    }
}

int main() {
    char text[100];
    int choice;

    char keyStr[10];
    int key[2][2], inv[2][2];

    printf("Enter 4-letter key: ");
    scanf("%s", keyStr);
    getchar(); // consume leftover newline

    if (!buildKeyMatrix(keyStr, key)) {
        printf("Invalid key format\n");
        return 1;
    }

    if (!getInverseKey(key, inv)) {
        printf("Key not invertible mod 26\n");
        return 1;
    }

    printf("Enter text (uppercase): ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    printf("1. Encrypt\n2. Decrypt\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        hill(text, key);
        printf("Encrypted text: %s\n", text);
    } else if (choice == 2) {
        if (!getInverseKey(key, inv)) {
            printf("Key matrix is not invertible mod 26\n");
            return 1;
        }
        hill(text, inv);
        printf("Decrypted text: %s\n", text);
    } else {
        printf("Invalid choice\n");
    }

    return 0;
}