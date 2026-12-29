#!/bin/sh
set -e
gcc -O2 -o census census.c
nice -n 10 ./census 1000000000000 work-pilot
nice -n 10 python3 verify.py .
