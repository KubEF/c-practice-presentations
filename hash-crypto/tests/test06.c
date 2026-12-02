// Задача 6: hm_get
#include "hm.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    HashMap *t = hm_new(8);
    assert(t != NULL);
    assert(hm_get(t, "нет такого") == NULL); // поиск в пустой таблице
    for (int i = 0; i < 100; i++) {
        char key[16];
        snprintf(key, sizeof key, "k%d", i);
        assert(hm_put(t, key, (void *)(size_t)(i + 5)) == 0);
    }
    for (int i = 0; i < 100; i++) {
        char key[16];
        snprintf(key, sizeof key, "k%d", i);
        assert((size_t)hm_get(t, key) == (size_t)(i + 5));
    }
    assert(hm_get(t, "k100") == NULL);  // за границей
    assert(hm_get(t, "k10 ") == NULL);  // не совпадает байт в байт
    hm_free(t);
    puts("test06: ok");
    return 0;
}
