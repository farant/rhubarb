/* recusanda.c - fixum lanceatorum (probatio_officina_lanceatores,
 * 'interpretare -nativum'): functio quam dorsum nativum RECUSAT, ut
 * via recusationis lanceatoris (causa in stderr, cursus interpretatus,
 * fructus idem) exemplum stabile habeat. setjmp: tabulata interpretis
 * mutat, ergo dorsum functionem EX CONSILIO recusat ("dorsum:
 * aedificatum interpretis solius", M5b I.1). Olim exemplum recursio
 * mutua erat; a M5b II.8 ea compilatur (fixum circulus.c).
 *
 * Usus: interpretare -fons <haec plagula> -nativum
 *           fixum_recusanda 10 */

#include "latina.h"
#include <setjmp.h>

s32
fixum_recusanda (
    s32 numerus);

s32
fixum_recusanda (
    s32 numerus)
{
    jmp_buf sedes;

    si (setjmp(sedes) != ZEPHYRUM)
    {
        redde -I;
    }
    redde (numerus % II == ZEPHYRUM) ? VERUM : FALSUM;
}
