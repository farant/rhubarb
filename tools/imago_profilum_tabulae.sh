#!/bin/bash

# tools/imago_profilum_tabulae.sh - tabulae conversionis Display P3 ->
# sRGB GENERATAE (imago_photographica T5, spec IV, D8, recepta I)
#
# lib/imago_profilum_tabulae.c ex Pythone fluitante; plagula C numeros
# integros solos tenet:
#   DECODIFICATIO[256]   curva sRGB (quam P3 communicat: para typi III,
#                        g 2.4, a 1/1.055, b 0.055/1.055, c 1/12.92,
#                        d 0.04045) -> lineare 0..65535, rotundatum
#   MATRIX[9]            P3 D65 -> sRGB D65 = M_sRGB^-1 M_P3 ex
#                        chromaticitatibus publicatis, x 2^14; quisque
#                        versus ad 16384 summatur (diagonali correcta),
#                        ut cineres immutati maneant
#   CODIFICATIO[4096]    lineare >> 4 -> sRGB 8 bit, valore medii
#                        intervalli; deinde pro omni v
#                        CODIFICATIO[DECODIFICATIO[v] >> 4] = v (iter
#                        circulare exactum), monotonia probata
#
# Usus: ./tools/imago_profilum_tabulae.sh            # scribit
#       ./tools/imago_profilum_tabulae.sh -probare   # recens? 0/1

set -u
export LC_ALL=C
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR/.."

EXITUS="lib/imago_profilum_tabulae.c"
PROBARE=0
for arg in "$@"; do
    case "$arg" in
        -probare) PROBARE=1 ;;
        *) echo "usus: imago_profilum_tabulae.sh [-probare]" >&2
           exit 2 ;;
    esac
done

generare () {
python3 -I - <<'EOF'
import sys

def matrix_ex_primariis(primariae, album):
    (xr, yr), (xg, yg), (xb, yb) = primariae
    p = [[xr / yr, xg / yg, xb / yb],
         [1.0, 1.0, 1.0],
         [(1 - xr - yr) / yr, (1 - xg - yg) / yg, (1 - xb - yb) / yb]]
    w = [album[0] / album[1], 1.0, (1 - album[0] - album[1]) / album[1]]
    s = solvere(p, w)
    return [[p[i][j] * s[j] for j in range(3)] for i in range(3)]

def solvere(a, b):
    a = [r[:] for r in a]
    b = b[:]
    for i in range(3):
        k = max(range(i, 3), key=lambda r: abs(a[r][i]))
        a[i], a[k] = a[k], a[i]
        b[i], b[k] = b[k], b[i]
        for r in range(3):
            if r != i:
                f = a[r][i] / a[i][i]
                a[r] = [a[r][j] - f * a[i][j] for j in range(3)]
                b[r] -= f * b[i]
    return [b[i] / a[i][i] for i in range(3)]

def inversa(a):
    cols = [solvere(a, [1.0 if i == j else 0.0 for i in range(3)])
            for j in range(3)]
    return [[cols[j][i] for j in range(3)] for i in range(3)]

def multiplicare(a, b):
    return [[sum(a[i][k] * b[k][j] for k in range(3)) for j in range(3)]
            for i in range(3)]

def decodificare(c):
    return c / 12.92 if c <= 0.04045 else ((c + 0.055) / 1.055) ** 2.4

def codificare(l):
    l = min(max(l, 0.0), 1.0)
    return 12.92 * l if l <= 0.0031308 else 1.055 * l ** (1 / 2.4) - 0.055

D65 = (0.3127, 0.3290)
P3 = matrix_ex_primariis([(0.680, 0.320), (0.265, 0.690), (0.150, 0.060)],
                         D65)
SRGB = matrix_ex_primariis([(0.640, 0.330), (0.300, 0.600), (0.150, 0.060)],
                           D65)
m = multiplicare(inversa(SRGB), P3)

UNUM = 1 << 14
matrix = []
for i in range(3):
    versus = [int(round(m[i][j] * UNUM)) for j in range(3)]
    versus[i] += UNUM - sum(versus)
    assert sum(versus) == UNUM
    matrix.append(versus)

dec = [int(round(decodificare(v / 255) * 65535)) for v in range(256)]
assert dec[0] == 0 and dec[255] == 65535
assert all(dec[v + 1] - dec[v] >= 16 for v in range(255))

cod = [int(round(255 * codificare((16 * k + 7.5) / 65535)))
       for k in range(4096)]
correctiones = 0
for v in range(256):
    k = dec[v] >> 4
    if cod[k] != v:
        cod[k] = v
        correctiones += 1
assert all(cod[k] <= cod[k + 1] for k in range(4095))
assert all(cod[dec[v] >> 4] == v for v in range(256))

o = []
o.append('/* imago_profilum_tabulae.c - GENERATUM '
         '(tools/imago_profilum_tabulae.sh)')
o.append(' * NOLI MANU EDERE - regenera et confer (-probare).')
o.append(' * Display P3 -> sRGB (recepta I); caput')
o.append(' * include/imago_profilum_tabulae.h. Correctiones itineris')
o.append(' * circularis in CODIFICATIO: %d.' % correctiones)
o.append(' */')
o.append('#include "imago_profilum_tabulae.h"')
o.append('')
o.append('constans i32 IMAGO_PROFILUM_DECODIFICATIO[256] = {')
for k in range(0, 256, 8):
    o.append('    ' + ', '.join('%d' % x for x in dec[k:k + 8]) +
             (',' if k + 8 < 256 else ''))
o.append('};')
o.append('')
o.append('/* x 2^14, versus summa 16384 */')
o.append('constans s32 IMAGO_PROFILUM_MATRIX[9] = {')
for i in range(3):
    o.append('    ' + ', '.join('%d' % x for x in matrix[i]) +
             (',' if i < 2 else ''))
o.append('};')
o.append('')
o.append('constans i8 IMAGO_PROFILUM_CODIFICATIO[4096] = {')
for k in range(0, 4096, 16):
    o.append('    ' + ', '.join('%d' % x for x in cod[k:k + 16]) +
             (',' if k + 16 < 4096 else ''))
o.append('};')
print('\n'.join(o))
EOF
}

if [ "$PROBARE" = "1" ]; then
    if [ ! -f "$EXITUS" ]; then
        echo "imago_profilum_tabulae: $EXITUS abest - RANCIDUM" >&2
        exit 1
    fi
    if diff -q <(generare) "$EXITUS" >/dev/null; then
        echo "imago_profilum_tabulae: recens ($EXITUS)"
        exit 0
    fi
    echo "imago_profilum_tabulae: RANCIDUM - regenera: $0" >&2
    exit 1
fi

# FABRICA_SCRIPTURA (bin/fabrica -plenus)
if [ -n "${FABRICA_SCRIPTURA:-}" ]; then
    EXITUS="$FABRICA_SCRIPTURA/$EXITUS"
    mkdir -p "$(dirname "$EXITUS")" || exit 1
fi
TEMP="$EXITUS.temp.$$"
if ! generare > "$TEMP"; then
    rm -f "$TEMP"
    echo "imago_profilum_tabulae: generator defecit" >&2
    exit 1
fi
mv "$TEMP" "$EXITUS"
echo "imago_profilum_tabulae: scriptum $EXITUS"
