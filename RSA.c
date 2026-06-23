#include <stdio.h>
#include <string.h>

long long extended_gcd(long long a, long long b, long long *x, long long *y) {
    if (b == 0) {
        *x = 1;
        *y = 0;
        return a;
    }
    long long x1, y1;
    long long gcd = extended_gcd(b, a % b, &x1, &y1);
    
    *x = y1;
    *y = x1 - (a / b) * y1;
    
    return gcd;
}
long long mod_inverse(long long e, long long phi) {
    long long x, y;
    long long gcd = extended_gcd(e, phi, &x, &y);
    if (gcd != 1) {
        return -1;
    }
    return (x % phi + phi) % phi;
}

long long power_mod(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (__int128)result * base % mod; 
        }
        exp = exp >> 1; 
        base = (__int128)base * base % mod;
    }
    return result;
}

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int main() {
    long long p = 131;
    long long q = 197;

    long long n = p * q;
    
    long long phi = (p - 1) * (q - 1);
    
    long long e = 23; 
    if (gcd(e, phi) != 1) {
        printf("Error: e and phi(n) are not coprime!\n");
        return 1;
    }

    long long d = mod_inverse(e, phi);

    printf("[+] Step 1: Key Generation\n");
    printf("  - Prime p         = %lld\n", p);
    printf("  - Prime q         = %lld\n", q);
    printf("  - Modulus n (p*q) = %lld\n", n);
    printf("  - phi(n)          = %lld\n", phi);
    printf("  - Public Exp (e)  = %lld\n", e);
    printf("  - Private Exp (d) = %lld\n\n", d);
    
    printf("  >> Public Key  = {e: %lld, n: %lld}\n", e, n);
    printf("  >> Private Key = {d: %lld, n: %lld}\n", d, n);
    printf("--------------------------------------------------\n\n");


    char original_msg = 85; 
    long long M = (long long)original_msg;
    
    long long C = power_mod(M, e, n);

    printf("[+] Step 2: Encryption\n");
    printf("  - Original Plaintext Character : %c\n", original_msg);
    printf("  - Plaintext Integer Value (M)  : %lld\n", M);
    printf("  - Ciphertext Integer Value (C) : %lld\n\n", C);
    printf("--------------------------------------------------\n\n");

    long long decrypted_M = power_mod(C, d, n);
    char decrypted_msg = (char)decrypted_M;

    printf("[+] Step 3: Decryption & Verification\n");
    printf("  - Decrypted Integer Value (M') : %lld\n", decrypted_M);
    printf("  - Decrypted Character          : %c\n\n", decrypted_msg);
    long long S = power_mod(M, d, n);

    printf("[+] Step 4: Digital Signature\n");
    printf("  - Message (M)     : %lld\n", M);
    printf("  - Signature (S)   : %lld\n\n", S);
    long long verified_M = power_mod(S, e, n);

    printf("[+] Step 5: Signature Verification\n");

    if (verified_M == M)
        printf(" S: [SUCCESS] \n");
    else
        printf(" S: [FAILURE] \n");
    // --- VERIFICATION ---
    if (M == decrypted_M) {
        printf(" C: [SUCCESS] \n");
    } else {
        printf(" C: [FAILURE] \n");
    }
    printf("==================================================\n");

    return 0;
}