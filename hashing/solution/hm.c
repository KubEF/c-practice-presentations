/* strdup -- POSIX: в строгом режиме -std=c17 нужен feature macro */
#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <string.h>
#include "hashfun.h"
#include "hm.h"

/* порог загрузки: hm_put растёт при count > 3/4 * nbuckets */
#define LOAD_NUM 3
#define LOAD_DEN 4

/* Задача 4: calloc обнуляет -- пустые корзины без цикла;
   провал выделения корзин не должен утекать таблицу */
HashMap *hm_new(size_t nbuckets) {
    HashMap *t = calloc(1, sizeof *t);
    if (!t) {
        return NULL;
    }
    t->nbuckets = nbuckets;
    t->buckets = calloc(nbuckets, sizeof *t->buckets);
    if (!t->buckets) {
        free(t);
        return NULL;
    }
    return t;
}

/* Задача 4: спасти next до free; value не освобождаем */
void hm_free(HashMap *t) {
    if (!t) {
        return;
    }
    for (size_t i = 0; i < t->nbuckets; i++) {
        Entry *e = t->buckets[i];
        while (e) {
            Entry *next = e->next;
            free(e->key);
            free(e);
            e = next;
        }
    }
    free(t->buckets);
    free(t);
}

/* Задача 8: расширение вдвое; хеш тот же, индексы пересчитываются маской */
static int hm_rehash(HashMap *t) {
    size_t newn = t->nbuckets * 2;
    Entry **nb = calloc(newn, sizeof *nb);
    if (!nb) {
        return -1;
    }
    for (size_t i = 0; i < t->nbuckets; i++) {
        Entry *e = t->buckets[i];
        while (e) {
            Entry *next = e->next;
            size_t j = bucket_of(hash_fnv1a(e->key), newn);
            e->next = nb[j];
            nb[j] = e;
            e = next;
        }
    }
    free(t->buckets);
    t->buckets = nb;
    t->nbuckets = newn;
    return 0;
}

/* Задача 5: сначала обновление, затем рост, затем вставка в голову */
int hm_put(HashMap *t, const char *key, void *value) {
    size_t i = bucket_of(hash_fnv1a(key), t->nbuckets);
    for (Entry *e = t->buckets[i]; e; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            e->value = value;
            return 0;
        }
    }
    if (t->count * LOAD_DEN > t->nbuckets * LOAD_NUM) {
        if (hm_rehash(t) == 0) {
            i = bucket_of(hash_fnv1a(key), t->nbuckets);
        }
    }
    Entry *e = malloc(sizeof *e);
    if (!e) {
        return -1;
    }
    e->key = strdup(key);
    if (!e->key) {
        free(e);
        return -1;
    }
    e->value = value;
    e->next = t->buckets[i];
    t->buckets[i] = e;
    t->count++;
    return 0;
}

/* Задача 6: пустая корзина или отсутствие ключа -- NULL */
void *hm_get(const HashMap *t, const char *key) {
    size_t i = bucket_of(hash_fnv1a(key), t->nbuckets);
    for (Entry *e = t->buckets[i]; e; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            return e->value;
        }
    }
    return NULL;
}

/* Задача 7: Entry ** делает голову списка обычным случаем */
int hm_del(HashMap *t, const char *key) {
    Entry **p = &t->buckets[bucket_of(hash_fnv1a(key), t->nbuckets)];
    for (Entry *e = *p; e; p = &e->next, e = e->next) {
        if (strcmp(e->key, key) == 0) {
            *p = e->next;
            free(e->key);
            free(e);
            t->count--;
            return 0;
        }
    }
    return -1;
}
