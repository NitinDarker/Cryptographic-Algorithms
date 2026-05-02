#include <stdio.h>
#include <string.h>

void monoalphabetic(char text[], char key[]) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = key[text[i] - 'A'] - 'a' + 'A';
        } else if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = key[text[i] - 'a'];
        }
    }
}

void buildInverseKey(char key[], char inverse[]) {
    for (int i = 0; i < 26; i++) {
        inverse[key[i] - 'a'] = 'a' + i;
    }
    inverse[26] = 0;
}

int isValidKey(char key[]) {
    int seen[26] = {0};
    for (int i = 0; i < 26; i++) {
        if (!((key[i] >= 'A' && key[i] <= 'Z') || (key[i] >= 'a' && key[i] <= 'z'))) {
            return 0;
        }
        if (key[i] >= 'A' && key[i] <= 'Z') {
            key[i] = key[i] - 'A' + 'a';
        }
        int idx = key[i] - 'a';
        if (seen[idx]) {
            return 0;
        }
        seen[idx] = 1;
    }
    return key[26] == '\0';
}

int main() {
    char text[100];
    char key[27];
    char inverse[27];
    int choice;

    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    printf("Enter 26-letter key (A-Z permutation): ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    if (!isValidKey(key)) {
        printf("Invalid key. Use only A-Z permutation\n");
        return 1;
    }
    
    buildInverseKey(key, inverse);
    printf("key: %s\n", key);
    printf("inverse: %s\n", inverse);

    printf("1. Encrypt\n2. Decrypt\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        monoalphabetic(text, key);
        printf("Encrypted text: %s\n", text);
    } else if (choice == 2) {
        monoalphabetic(text, inverse);
        printf("Decrypted text: %s\n", text);
    } else {
        printf("Invalid choice.\n");
        return 1;
    }

    return 0;
}