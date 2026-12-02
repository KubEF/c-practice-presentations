// Задача 8: рост таблицы (hm_put вызывает hm_rehash)
#include "hm.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    HashMap *t = hm_new(4);
    assert(t != NULL);
    for (int i = 0; i < 1000; i++) {
        char key[16];
        snprintf(key, sizeof key, "id_%d", i);
        assert(hm_put(t, key, (void *)(size_t)i) == 0);
    }
    assert(t->count == 1000);
    // порог 3/4: 1000/0.75 = 1334 -> ближайшая степень двойки 2048
    assert(t->nbuckets >= 1334);
    assert((t->nbuckets & (t->nbuckets - 1)) == 0); // степень двойки
    for (int i = 0; i < 1000; i++) { // после rehash ничего не потеряно
        char key[16];
        snprintf(key, sizeof key, "id_%d", i);
        assert((size_t)hm_get(t, key) == (size_t)i);
    }
    hm_free(t);
    puts("test08: ok");
    return 0;
}
