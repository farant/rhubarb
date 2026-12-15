/* productum_summa.c - 'a * b + c' gradibus duobus computatur (M5b
 * II.3): productum rotundatum, deinde summa. (1 + 2^-27)^2 =
 * 1 + 2^-26 + 2^-54; rotundatum 1 + 2^-26; minus (1 + 2^-26) = 0.
 * Instructum fusum (fmadd) 2^-54 daret. Fructus I = nihil; II =
 * fusum. tools/vexilla_fumus.sh VIII idem de clang probat.
 *
 * Usus: interpretare -fons <haec plagula> [-nativum]
 *           fixum_productum_summa */

#include "latina.h"

s32
fixum_productum_summa (vacuum);

s32
fixum_productum_summa (vacuum)
{
    duplex a = 1.0 + 1.0 / 134217728.0;
    duplex c = -(1.0 + 1.0 / 67108864.0);
    duplex r = a * a + c;

    redde r == 0.0 ? I : II;
}
