#include <stdio.h>
#include <string.h>

void encrypt(char text[], char key[]) {
    int i, j = 0;
    int keyLen = strlen(key);

    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = ((text[i] - 'A' + key[j % keyLen] - 'A') % 26) + 'A';
            j++;
        } else if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = ((text[i] - 'a' + key[j % keyLen] - 'a') % 26) + 'a';
            j++;
        }
    }
}

void decrypt(char text[], char key[]) {
    int i, j = 0;
    int keyLen = strlen(key);

    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = ((text[i] - 'A' - (key[j % keyLen] - 'A') + 26) % 26) + 'A';
            j++;
        } else if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = ((text[i] - 'a' - (key[j % keyLen] - 'a') + 26) % 26) + 'a';
            j++;
        }
    }
}

int main() {
    char text[100], key[100];
    int choice;

    printf("1. Encrypt\n2. Decrypt\nEnter choice: ");
    scanf("%d", &choice);
    getchar();

    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    printf("Enter key: ");
    scanf("%s", key);

    if (choice == 1) {
        encrypt(text, key);
        printf("Encrypted text: %s", text);
    } else if (choice == 2) {
        decrypt(text, key);
        printf("Decrypted text: %s", text);
    } else {
        printf("Invalid choice");
    }

    return 0;
}