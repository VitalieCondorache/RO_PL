#!/bin/sh

set -eu

rompp="$1"
sursa="$2"
asteptat="$3"
director="${TMPDIR:-/tmp}/rompp-test-$$"

mkdir -p "$director"
trap 'rm -rf "$director"' EXIT

"$rompp" "$sursa" -o "$director/salut"
rezultat="$("$director/salut")"

if [ "$rezultat" != "$asteptat" ]; then
    echo "Rezultatul asteptat era '$asteptat', dar am primit '$rezultat'."
    exit 1
fi

echo "Testul de integrare a trecut."
