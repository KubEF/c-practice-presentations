/* Задача 8: SHA-256 через OpenSSL EVP_Digest (одним вызовом).
   Уроки: дайджест фиксированной длины; лавинный эффект -- один бит
   входа меняет весь дайджест; для паролей нужны медленные хеши.
   Компиляция: gcc -Wall -Wextra -std=c17 task08.c -lcrypto -o task08 */
#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>

static void sha256_hex(const char *msg) {
    unsigned char md[EVP_MAX_MD_SIZE];
    unsigned int mdlen = 0;
    EVP_Digest(msg, strlen(msg), md, &mdlen, EVP_sha256(), NULL);
    printf("%zu байт: ", (size_t)mdlen);
    for (unsigned int i = 0; i < mdlen; i++) {
        printf("%02x", md[i]);
    }
    printf("\n");
}

int main(void) {
    /* а) дайджест строки; сверьте с: echo -n "hash me" | sha256sum */
    printf("SHA-256(\"hash me\"): ");
    sha256_hex("hash me");
    // 32 байта: eb201af5aaf0d60629d3d2a61e466cfc0fedb517add831ecac5235e1daa963d6

    /* б) лавинный эффект: отличается один символ -- другой дайджест */
    printf("SHA-256(\"hash me!\"): ");
    sha256_hex("hash me!");
    printf("SHA-256(\"hash me?\"): ");
    sha256_hex("hash me?");
    // оба дайджеста не имеют с оригиналом ни одного совпадающего байта

    /* в) пустая строка -- известный тест SHA-256 */
    printf("SHA-256(\"\"): ");
    sha256_hex("");
    // пустой дайджест: e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855
    return 0;
}
