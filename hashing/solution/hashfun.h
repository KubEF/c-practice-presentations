#ifndef HASHFUN_H
#define HASHFUN_H

#include <stdint.h>
#include <stddef.h>

/* хеш «сумма байтов»: наивный, ломается на анаграммах */
static inline uint32_t hash_sum(const char *s) {
    uint32_t h = 0;
    while (*s) {
        h += (unsigned char)*s++;
    }
    return h;
}

/* K&R, 1-е издание: h = h*31 + c */
static inline uint32_t hash_kr(const char *s) {
    uint32_t h = 0;
    while (*s) {
        h = h * 31u + (unsigned char)*s++;
    }
    return h;
}

/* djb2 (Bernstein): старт 5381, множитель 33 */
static inline uint32_t hash_djb2(const char *s) {
    uint32_t h = 5381u;
    while (*s) {
        h = h * 33u + (unsigned char)*s++;
    }
    return h;
}

/* FNV-1a, 32 бита: XOR до умножения */
static inline uint32_t hash_fnv1a(const char *s) {
    uint32_t h = 2166136261u;
    while (*s) {
        h ^= (unsigned char)*s++;
        h *= 16777619u;
    }
    return h;
}

/* индекс корзины: корректен, когда m -- степень двойки */
static inline size_t bucket_of(uint32_t h, size_t m) {
    return h & (m - 1);
}

#endif
