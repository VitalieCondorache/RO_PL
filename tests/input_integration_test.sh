#!/bin/sh

set -eu

rompp="$1"
sursa="$2"
intrare="$3"
asteptat="$4"
director="${TMPDIR:-/tmp}/rompp-input-test-$$"

mkdir -p "$director"
trap 'rm -rf "$director"' EXIT

"$rompp" "$sursa" -o "$director/program"
rezultat="$(printf '%s' "$intrare" | "$director/program")"

if [ "$rezultat" != "$asteptat" ]; then
    echo "Rezultatul asteptat era '$asteptat', dar am primit '$rezultat'."
    exit 1
fi

echo "Testul de integrare cu intrare a trecut."
