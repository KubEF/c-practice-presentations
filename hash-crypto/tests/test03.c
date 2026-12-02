// Задача 3: интерфейс hm.h -- compile-only тест.
// Проверяет прототипы и структуры: собирается -fsyntax-only в run.sh.
#include "hm.h"
#include <assert.h>
#include <stdio.h>

typedef HashMap *(*new_fn)(size_t);
typedef int (*put_fn)(HashMap *, const char *, void *);
typedef void *(*get_fn)(const HashMap *, const char *);
typedef int (*del_fn)(HashMap *, const char *);
typedef void (*free_fn)(HashMap *);

// функции в hm.c обязаны иметь ровно эти типы
new_fn want_new = hm_new;
put_fn want_put = hm_put;
get_fn want_get = hm_get;
del_fn want_del = hm_del;
free_fn want_free = hm_free;

int main(void) {
    (void)want_new;
    (void)want_put;
    (void)want_get;
    (void)want_del;
    (void)want_free;
    puts("test03: ok");
    return 0;
}
