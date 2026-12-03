/* Задача 15: готовая программа -- SHA-256 через OpenSSL.
   Криптографический хеш: 32 байта для входа любой длины.
   Компиляция: gcc -Wall -Wextra -std=c17 sha256.c -lcrypto -o sha256 */
#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>

static void sha256_hex(const char *msg) {
    unsigned char md[EVP_MAX_MD_SIZE];
    unsigned int len = 0;
    EVP_Digest(msg, strlen(msg), md, &len, EVP_sha256(), NULL);
    for (unsigned int i = 0; i < len; i++) {
        printf("%02x", md[i]);
    }
    printf("\n");
}

int main(void) {
    sha256_hex("hash me");   // eb201af5aaf0d60629d3d2a61e466cfc0fedb517add831ecac5235e1daa963d6
    sha256_hex("hash me!");  // f1df4a6d8659471333f7f6470d593e0911b4d487856d88c83d2d187afa195927
    sha256_hex("hash me?");  // ca5b018cd532216059c5ebe5ce0021b2cba25e3570e791d77f6dbf48eec1762a
    sha256_hex("");          // e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855
    return 0;
}
