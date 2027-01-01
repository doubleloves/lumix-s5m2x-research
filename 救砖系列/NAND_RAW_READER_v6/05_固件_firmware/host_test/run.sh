#!/usr/bin/env bash
set -e
cd "$(dirname "$0")/.."
CC=${CC:-cc}
$CC -std=c11 -Wall -Wextra -I host_test -I . -c nand.c -o /tmp/nand_ht.o
$CC -std=c11 -Wall -Wextra -I host_test -I . -Dmain=fw_main -Dfwrite=test_fwrite -Dfflush=test_fflush -c main.c -o /tmp/main_ht.o
$CC -std=c11 -Wall -Wextra -I host_test -I . host_test/host_test.c /tmp/nand_ht.o /tmp/main_ht.o -o /tmp/fw_host_test
/tmp/fw_host_test
