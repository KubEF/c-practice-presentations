#!/bin/sh
# Собирает и запускает тесты к слайдам hashing/ под ASan и UBSan.
# По умолчанию проверяется раздатка (../hashfun.h, ../hm.c);
# "./run.sh solution" проверяет эталон из ../solution.
# test03 -- compile-only: проверка прототипов hm.h.
# Запуск: hashing/tests/run.sh [solution] [NN ...]
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
impl=.
if [ "${1:-}" = solution ]; then
    impl=solution
    shift
fi
cflags="-Wall -Wextra -Werror -std=c17 -g -I $impl -I . -fsanitize=address,undefined -fno-sanitize-recover=all"

for t in ${*:-01 02 03 04 05 06 07 08 09}; do
    case $t in
        03)
            gcc -Wall -Wextra -Werror -std=c17 -fsyntax-only -I "$impl" -I . tests/test03.c
            echo "test03: ok"
            continue
            ;;
        0[1-2]|09)
            gcc $cflags tests/test$t.c -o "$out/test$t"
            ;;
        0[4-8])
            gcc $cflags tests/test$t.c "$impl/hm.c" -o "$out/test$t"
            ;;
        *) echo "unknown test: $t" >&2; exit 2 ;;
    esac
    "$out/test$t"
done
