#include <stdio.h>
#include <string.h>

int getModInverse(int a, int m) {
    a = a % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    return -1; // Không tồn tại
}

void Cipher(const char plaintext[], int k1,int k2, char ciphertext[]) {
    int i = 0;
    size_t len = strlen(plaintext);

    for (i = 0; i < len; i++) {
        if (plaintext[i] >= 'a' && plaintext[i] <= 'z') {
            ciphertext[i] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"[((plaintext[i] - 'a') * k1 + k2) % 26];
        } else {
            ciphertext[i] = plaintext[i]; 
        }
    }
    
    ciphertext[i] = '\0'; 
}

void Decipher(const char ciphertext[], int k1, int k2, char plaintext[]) {
    int i = 0;
    size_t len = strlen(ciphertext);
    int invKey = getModInverse(k1, 26); // Tìm nghịch đảo đồng dư của key theo modulo 26

    for (i = 0; i < len; i++) {
        if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            // Thay phép chia thành phép nhân với nghịch đảo đồng dư
            plaintext[i] = "abcdefghijklmnopqrstuvwxyz"[((ciphertext[i] - 'A' - k2 + 26) * invKey) % 26];
        } else {
            plaintext[i] = ciphertext[i]; 
        }
    }
    plaintext[i] = '\0'; 
}

int main() {
    int key_domain[12] = {1, 3, 5, 7, 9, 11, 15, 17, 19, 21, 23, 25};
    char plaintext[1000] = "daihocbachkhoa";
    char ciphertext[1000]; 
    int k1 = 7;
    int k2 = 22;

    for (int i = 0; i < 12; i++) {
        if (k1 == key_domain[i]){
            Cipher(plaintext, k1, k2, ciphertext);
            Decipher(ciphertext, k1, k2, plaintext);

            // In kết quả kiểm tra
            printf("Plaintext : %s\n", plaintext);
            printf("Ciphertext: %s\n", ciphertext);
        }

    }
    return 0;
}