#!/bin/sh

set -eu

readonly CURDIR="$(dirname "$0")"
readonly FNAME="${CURDIR}/input/in.txt"

cat "${FNAME}" | sort | uniq -c | sort -t' ' -k1,1 | tail -3 | rev | cut -d' ' -f 1 | rev | paste -sd* | bc
cat "${FNAME}" | sort | uniq -c | sort -t' ' -k1,1 | head -3 | rev | cut -d' ' -f 1 | rev | paste -sd* | bc
