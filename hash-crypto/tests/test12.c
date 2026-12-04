// Задача 12: гибридный конверт
#include "crypto.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    RsaKey k = rsa_keys(61, 53, 17); // ключи получателя
    const char *msg = "attack at dawn";
    size_t n = strlen(msg);
    unsigned char enc[32];
    char dec[32];
    // отправитель
    uint64_t c = envelope_seal(k, 0x2a, (const unsigned char *)msg, enc, n);
    assert(c == 2557);       // 42^17 mod 3233
    assert(enc[0] == 0x4b);  // 'a' ^ 0x2a
    // получатель
    envelope_open(k, c, enc, (unsigned char *)dec, n);
    dec[n] = '\0';
    assert(strcmp(dec, msg) == 0);
    printf("test12: ok, конверт %llu, сообщение: %s\n", (unsigned long long)c, dec);
    return 0;
}
