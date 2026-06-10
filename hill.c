#include <stdio.h>
#include <string.h>

#define MOD 26

int mod(int x) {
    return (x % MOD + MOD) % MOD;
}

int modInverse(int a) {
    a = mod(a);

    for (int i = 1; i < MOD; i++) {
        if ((a * i) % MOD == 1)
            return i;
    }
    return -1;
}

void encrypt(char plaintext[], int key[3][3], char ciphertext[]) {
    int len = strlen(plaintext);

    for (int i = 0; i < len; i += 3) {

        int p[3];
        for (int j = 0; j < 3; j++)
            p[j] = plaintext[i + j] - 'A';

        for (int row = 0; row < 3; row++) {
            int sum = 0;

            for (int col = 0; col < 3; col++)
                sum += key[row][col] * p[col];

            ciphertext[i + row] = mod(sum) + 'A';
        }
    }

    ciphertext[len] = '\0';
}

void inverseKey(int key[3][3], int invKey[3][3]) {

    int det =
        key[0][0]*(key[1][1]*key[2][2]-key[1][2]*key[2][1])
      - key[0][1]*(key[1][0]*key[2][2]-key[1][2]*key[2][0])
      + key[0][2]*(key[1][0]*key[2][1]-key[1][1]*key[2][0]);

    det = mod(det);

    int detInv = modInverse(det);

    if(detInv == -1) {
        printf("Khoa khong kha nghich!\n");
        return;
    }

    int adj[3][3];

    adj[0][0] =  (key[1][1]*key[2][2]-key[1][2]*key[2][1]);
    adj[0][1] = -(key[0][1]*key[2][2]-key[0][2]*key[2][1]);
    adj[0][2] =  (key[0][1]*key[1][2]-key[0][2]*key[1][1]);

    adj[1][0] = -(key[1][0]*key[2][2]-key[1][2]*key[2][0]);
    adj[1][1] =  (key[0][0]*key[2][2]-key[0][2]*key[2][0]);
    adj[1][2] = -(key[0][0]*key[1][2]-key[0][2]*key[1][0]);

    adj[2][0] =  (key[1][0]*key[2][1]-key[1][1]*key[2][0]);
    adj[2][1] = -(key[0][0]*key[2][1]-key[0][1]*key[2][0]);
    adj[2][2] =  (key[0][0]*key[1][1]-key[0][1]*key[1][0]);

    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            invKey[i][j] = mod(adj[i][j] * detInv);
        }
    }
}

void decrypt(char ciphertext[], int key[3][3], char plaintext[]) {

    int invKey[3][3];
    inverseKey(key, invKey);

    int len = strlen(ciphertext);

    for (int i = 0; i < len; i += 3) {

        int c[3];
        for (int j = 0; j < 3; j++)
            c[j] = ciphertext[i + j] - 'A';

        for (int row = 0; row < 3; row++) {

            int sum = 0;

            for (int col = 0; col < 3; col++)
                sum += invKey[row][col] * c[col];

            plaintext[i + row] = mod(sum) + 'A';
        }
    }

    plaintext[len] = '\0';
}

int main() {

    int key[3][3] = {
        {2, 3, 7},
        {5, 7, 9},
        {1, 2, 11}
    };

    char plaintext[] = "FHKNRHAFE";

    char ciphertext[100];
    char decrypted[100];

    encrypt(plaintext, key, ciphertext);

    printf("Plaintext : %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, decrypted);

    printf("Decrypted : %s\n", decrypted);

    return 0;
}