#ifndef HASHFUN_H
#define HASHFUN_H

#include <stdint.h>
#include <stddef.h>

/* Раздатка: заполните заглушки по задачам 1-2 колоды.
   Байт строки: (unsigned char)*s++.
   Переполнение uint32_t -- по замыслу, это и есть сжатие. */

/* Задача 1: наивный «сумма байтов» -- h += байт */
static inline uint32_t hash_sum(const char *s) {
    /* TODO(1): для каждого байта строки */
    (void)s;
    return 0;
}

/* Задача 1: K&R, 1-е издание -- h = h*31 + c */
static inline uint32_t hash_kr(const char *s) {
    /* TODO(1): для каждого байта строки */
    (void)s;
    return 0;
}

/* Задача 1: djb2 -- старт 5381, h = h*33 + c */
static inline uint32_t hash_djb2(const char *s) {
    /* TODO(1): для каждого байта строки */
    (void)s;
    return 0;
}

/* Задача 1: FNV-1a -- старт 2166136261, XOR до умножения на 16777619 */
static inline uint32_t hash_fnv1a(const char *s) {
    /* TODO(1): для каждого байта строки */
    (void)s;
    return 0;
}

/* Задача 2: индекс корзины. Контракт: m -- степень двойки. */
static inline size_t bucket_of(uint32_t h, size_t m) {
    /* TODO(2): младшие биты хеша */
    (void)h;
    (void)m;
    return 0;
}

#endif
