#!/bin/sh

set -eu

rompp="$1"
sursa="$2"
director="${TMPDIR:-/tmp}/rompp-test-$$"

mkdir -p "$director"
trap 'rm -rf "$director"' EXIT

"$rompp" "$sursa" -o "$director/salut"
rezultat="$("$director/salut")"

if [ "$rezultat" != "7" ]; then
    echo "Rezultatul asteptat era 7, dar am primit '$rezultat'."
    exit 1
fi

echo "Testul de integrare a trecut."
