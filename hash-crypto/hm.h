#ifndef HM_H
#define HM_H

#include <stddef.h>

/* запись: ключ принадлежит таблице, значение -- клиенту */
typedef struct Entry {
    char *key;
    void *value;
    struct Entry *next;
} Entry;

/* хеш-таблица на цепочках; nbuckets -- степень двойки */
typedef struct {
    Entry **buckets;
    size_t nbuckets;
    size_t count;
} HashMap;

/* все функции ниже: контракт -- заголовок задачи 3 */

HashMap *hm_new(size_t nbuckets);
int hm_put(HashMap *t, const char *key, void *value);
void *hm_get(const HashMap *t, const char *key);
int hm_del(HashMap *t, const char *key);
void hm_free(HashMap *t);

#endif
