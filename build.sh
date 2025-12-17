#!/bin/sh

set -xe
clang -Wall -Wextra -o main main.c -lm
clang -Wall -Wextra -o main-utf8 main-utf8.c -lm
