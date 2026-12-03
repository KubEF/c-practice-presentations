/* strdup -- POSIX: в строгом режиме -std=c17 нужен этот макрос */
#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <string.h>
#include "hashfun.h"
#include "hm.h"

/* Задача 3: calloc обнуляет -- все корзины сразу пустые */
HashMap *hm_new(size_t nbuckets) {
    HashMap *t = malloc(sizeof *t);
    if (t == NULL) {
        return NULL;
    }
    t->buckets = calloc(nbuckets, sizeof *t->buckets);
    if (t->buckets == NULL) {
        free(t);
        return NULL;
    }
    t->nbuckets = nbuckets;
    t->count = 0;
    return t;
}

/* Задача 3: запомнить next до free(e) */
void hm_free(HashMap *t) {
    if (t == NULL) {
        return;
    }
    for (size_t i = 0; i < t->nbuckets; i++) {
        Entry *e = t->buckets[i];
        while (e != NULL) {
            Entry *next = e->next;
            free(e->key);
            free(e);
            e = next;
        }
    }
    free(t->buckets);
    free(t);
}

/* Задача 4: ключ нашёлся -- обновить, иначе новый узел в голову цепочки */
int hm_put(HashMap *t, const char *key, int value) {
    size_t i = bucket_of(hash_fnv1a(key), t->nbuckets);
    for (Entry *e = t->buckets[i]; e != NULL; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            e->value = value;
            return 0;
        }
    }
    Entry *e = malloc(sizeof *e);
    if (e == NULL) {
        return -1;
    }
    e->key = strdup(key);
    if (e->key == NULL) {
        free(e);
        return -1;
    }
    e->value = value;
    e->next = t->buckets[i];
    t->buckets[i] = e;
    t->count++;
    return 0;
}

/* Задача 5: смотрим только свою корзину */
int hm_get(const HashMap *t, const char *key) {
    size_t i = bucket_of(hash_fnv1a(key), t->nbuckets);
    for (Entry *e = t->buckets[i]; e != NULL; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            return e->value;
        }
    }
    return 0;
}

/* Задача 6: prev -- узел перед e; NULL, пока e -- голова */
int hm_del(HashMap *t, const char *key) {
    size_t i = bucket_of(hash_fnv1a(key), t->nbuckets);
    Entry *prev = NULL;
    Entry *e = t->buckets[i];
    while (e != NULL) {
        if (strcmp(e->key, key) == 0) {
            if (prev == NULL) {
                t->buckets[i] = e->next;
            } else {
                prev->next = e->next;
            }
            free(e->key);
            free(e);
            t->count--;
            return 0;
        }
        prev = e;
        e = e->next;
    }
    return -1;
}
