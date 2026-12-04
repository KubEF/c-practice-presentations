#ifndef CRYPTO_H
#define CRYPTO_H

#include <stddef.h>
#include <stdint.h>

/* Внимание: всё учебное, на маленьких числах -- не криптостойко. */

/* Задача 8: dst[i] = src[i] ^ key; шифрование и расшифрование -- одно и то же */
void xor_bytes(unsigned char key, const unsigned char *src, unsigned char *dst, size_t n);

/* Задача 9: x^e mod m быстрым возведением; m < 2^32, иначе произведение не влезет в uint64_t */
uint64_t modpow(uint64_t x, uint64_t e, uint64_t m);

/* Задача 10: возвращает g = НОД(a, b) и находит x, y, при которых a*x + b*y == g */
int64_t extgcd(int64_t a, int64_t b, int64_t *x, int64_t *y);

/* Задача 10: d от 0 до m-1, при котором e*d mod m == 1; такого нет -- 0 */
uint64_t inv(uint64_t e, uint64_t m);

/* Задача 11: ключи RSA -- открытый (n, e) и закрытый d */
typedef struct { uint64_t n; uint64_t e; uint64_t d; } RsaKey;

RsaKey rsa_keys(uint64_t p, uint64_t q, uint64_t e);
uint64_t rsa_encrypt(RsaKey k, uint64_t m);
uint64_t rsa_decrypt(RsaKey k, uint64_t c);

/* Задача 12: гибридный конверт.
   seal: msg шифрует XOR-ом с сеансовым ключом s в out,
         возвращает s, зашифрованный открытым ключом.
   open: достаёт s закрытым ключом и расшифровывает in в out. */
uint64_t envelope_seal(RsaKey k, unsigned char s, const unsigned char *msg, unsigned char *out, size_t n);
void envelope_open(RsaKey k, uint64_t c, const unsigned char *in, unsigned char *out, size_t n);

#endif
