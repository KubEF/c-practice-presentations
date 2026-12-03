// Задача 6: hm_del
// одна корзина -- все слова в одной цепочке: удаляем из головы, середины и хвоста
#include "hm.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    HashMap *t = hm_new(1);
    assert(t != NULL);
    // вставка в голову: цепочка получится кит -> ёж -> бобр -> енот -> лиса
    assert(hm_put(t, "лиса", 1) == 0);
    assert(hm_put(t, "енот", 2) == 0);
    assert(hm_put(t, "бобр", 3) == 0);
    assert(hm_put(t, "ёж", 4) == 0);
    assert(hm_put(t, "кит", 5) == 0);
    assert(hm_del(t, "бобр") == 0); // середина
    assert(hm_del(t, "кит") == 0);  // голова
    assert(hm_del(t, "лиса") == 0); // хвост
    assert(t->count == 2);
    assert(hm_get(t, "бобр") == 0);
    assert(hm_get(t, "кит") == 0);
    assert(hm_get(t, "лиса") == 0);
    assert(hm_get(t, "ёж") == 4);   // соседи на месте
    assert(hm_get(t, "енот") == 2);
    assert(hm_del(t, "бобр") == -1); // второй раз -- уже нет
    assert(hm_del(t, "волк") == -1); // и не было
    assert(hm_del(t, "ёж") == 0);
    assert(hm_del(t, "енот") == 0);
    assert(t->count == 0);
    assert(t->buckets[0] == NULL); // цепочка пуста
    hm_free(t);
    puts("test06: ok");
    return 0;
}
