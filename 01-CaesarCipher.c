#include <stdio.h>
#include <string.h>

void caesar(char text[], int key) {
    int shift = ((key % 26) + 26) % 26;

    for (int i = 0; text[i] != '\0'; i++) {
        char ch = text[i];
        
        if (ch >= 'a' && ch <= 'z') {
            text[i] = (ch - 'a' + shift) % 26 + 'a';
        } else if (ch >= 'A' && ch <= 'Z') {
            text[i] = (ch - 'A' + shift) % 26 + 'A';
        }
    }
}

int main() {
    char text[100];
    int choice;
    int key;

    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    printf("1. Encrypt\n2. Decrypt\nEnter choice: ");
    scanf("%d", &choice);

    printf("Enter key: ");
    scanf("%d", &key);

    if (choice == 1) {
        caesar(text, key);
        printf("Encrypted text: %s\n", text);
    } else if (choice == 2) {
        caesar(text, -key);
        printf("Decrypted text: %s\n", text);
    } else {
        printf("Invalid choice.\n");
        return 1;
    }

    return 0;
}