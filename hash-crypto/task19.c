/* Задача 9: гибридный конверт в миниатюре (схема TLS).
   Данные шифруются симметрично сеансовым ключом, а сам сеансовый
   ключ -- асимметрично открытым ключом получателя. Всё учебное:
   RSA -- игрушечный (12 бит), шифр -- XOR-гамма.
   Компиляция: gcc -Wall -Wextra -std=c17 task09.c -o task09 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

static uint64_t modpow(uint64_t x, uint64_t e, uint64_t m) {
    uint64_t r = 1;
    x %= m;
    while (e) {
        if (e & 1) {
            r = (uint64_t)((unsigned __int128)r * x % m);
        }
        x = (uint64_t)((unsigned __int128)x * x % m);
        e >>= 1;
    }
    return r;
}

static void xor_bytes(unsigned char key, const unsigned char *src,
                      unsigned char *dst, size_t n) {
    for (size_t i = 0; i < n; i++) {
        dst[i] = src[i] ^ key;
    }
}

static void print_hex(const unsigned char *buf, size_t n) {
    for (size_t i = 0; i < n; i++) {
        printf("%02x", buf[i]);
    }
}

int main(void) {
    /* ключи получателя: p=61, q=53 -- из задачи 15 */
    uint64_t n = 3233;
    uint64_t e = 17;
    uint64_t d = 2753;

    /* отправитель: случайный сеансовый ключ (демо: 0x2a) */
    unsigned char session = 0x2a;
    uint64_t envelope = modpow(session, e, n);   /* открытым ключом */
    printf("конверт: %llu\n", (unsigned long long)envelope);
    // конверт: 2557

    /* сообщение шифруем симметрично */
    const char *msg = "attack at dawn";
    size_t mlen = strlen(msg);
    unsigned char enc[64];
    xor_bytes(session, (const unsigned char *)msg, enc, mlen);
    printf("текст: ");
    print_hex(enc, mlen);
    printf("\n");

    /* получатель: извлекает сеансовый ключ закрытым ключом */
    unsigned char restored = (unsigned char)modpow(envelope, d, n);
    printf("ключ из конверта: %02x\n", restored);
    // ключ из конверта: 2a

    /* и расшифровывает сообщение */
    unsigned char dec[64];
    xor_bytes(restored, enc, dec, mlen);
    dec[mlen] = '\0';
    printf("сообщение: %s\n", dec);
    // сообщение: attack at dawn
    return 0;
}
