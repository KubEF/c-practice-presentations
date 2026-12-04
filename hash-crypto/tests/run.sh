#!/bin/sh
# Собирает и запускает тесты к задачам 1-6 и 8-12 под ASan и UBSan.
# По умолчанию проверяется раздатка (practice/);
# "./run.sh solution" проверяет решения из solution/.
# Запуск: hash-crypto/tests/run.sh [solution] [NN ...]
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
impl=practice
if [ "${1:-}" = solution ]; then
    impl=solution
    shift
fi
cflags="-Wall -Wextra -Werror -std=c17 -g -I $impl -I practice -fsanitize=address,undefined -fno-sanitize-recover=all"

for t in ${*:-01 02 03 04 05 06 08 09 10 11 12}; do
    case $t in
        01|02)
            gcc $cflags tests/test$t.c -o "$out/test$t"
            ;;
        0[3-6])
            gcc $cflags tests/test$t.c "$impl/hm.c" -o "$out/test$t"
            ;;
        08|09|1[0-2])
            gcc $cflags tests/test$t.c "$impl/crypto.c" -o "$out/test$t"
            ;;
        *) echo "unknown test: $t" >&2; exit 2 ;;
    esac
    "$out/test$t"
done
