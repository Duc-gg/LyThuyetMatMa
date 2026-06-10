#include <stdio.h>
#include <string.h>

const char cipher_alphabet[26] = {
    'N', 'O', 'A', 'T', 'R', 'B', 'E', 'C', 'F', 'U', 'X', 'D', 'Q', 
    'G', 'Y', 'L', 'K', 'H', 'V', 'I', 'J', 'M', 'P', 'Z', 'S', 'W'
};

const char plain_alphabet[26] = {
    'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 
    'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'
};

void Cipher(const char plaintext[], char ciphertext[]) {
    int i = 0;
    size_t len = strlen(plaintext);

    for (i = 0; i < len; i++) {
        if (plaintext[i] >= 'a' && plaintext[i] <= 'z') {
            int m = 0;
            for (m = 0; m < 26; m++){
                if (plaintext[i] == plain_alphabet[m]) {
                    break;
                }
            }
            ciphertext[i] = cipher_alphabet[m];
        } else {
            ciphertext[i] = plaintext[i]; 
        }
    }
    
    ciphertext[i] = '\0'; 
}

void Decipher(const char ciphertext[], char plaintext[]) {
    int i = 0;
    size_t len = strlen(ciphertext);

    for (i = 0; i < len; i++) {
        if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            int m = 0;
            for (m = 0; m < 26; m++){
                if (ciphertext[i] == cipher_alphabet[m]) {
                    break;
                }
            }
            plaintext[i] = plain_alphabet[m];
        } else {
            plaintext[i] = ciphertext[i]; 
        }
    }
    plaintext[i] = '\0'; 
}

int main() {
    char plaintext[1000] = "this message";
    char ciphertext[1000]; 

    Cipher(plaintext, ciphertext);
    Decipher(ciphertext, plaintext);

    // In kết quả kiểm tra
    printf("Plaintext : %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    return 0;
}