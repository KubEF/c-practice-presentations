// Задача 7: hm_del -- голова, середина, повторное удаление
#include "hm.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    HashMap *t = hm_new(8);
    assert(t != NULL);
    for (int i = 0; i < 100; i++) {
        char key[16];
        snprintf(key, sizeof key, "k%d", i);
        assert(hm_put(t, key, (void *)(size_t)i) == 0);
    }
    // голова и середина цепочки удаляются одним кодом
    assert(hm_del(t, "k50") == 0);
    assert(hm_del(t, "k0") == 0);
    assert(t->count == 98);
    assert(hm_get(t, "k50") == NULL);
    assert(hm_get(t, "k0") == NULL);
    // остальные целы
    for (int i = 1; i < 100; i++) {
        if (i == 50) {
            continue;
        }
        char key[16];
        snprintf(key, sizeof key, "k%d", i);
        assert((size_t)hm_get(t, key) == (size_t)i);
    }
    assert(hm_del(t, "k50") == -1); // повторное удаление
    assert(hm_del(t, "нет") == -1); // нет ключа -- нет удаления
    assert(t->count == 98);
    hm_free(t);
    puts("test07: ok");
    return 0;
}
