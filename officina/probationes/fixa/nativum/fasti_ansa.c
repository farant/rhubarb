/* fasti_ansa.c - onus mensurae nativae (officina/mensura_nativa.sh,
 * M5 T10): ansa quae functionem bibliothecae veram vocat.
 * fasti_est_bissextilis super annos 1..anni; numerus bissextilium
 * redditur (242500 pro 1000000).
 *
 * Usus: interpretare -fons <haec plagula> -plagulae fasti [-nativum]
 *           fixum_fasti_ansa 1000000 */

#include "latina.h"
#include "fasti.h"

s32
fixum_fasti_ansa (
    s32 anni);

s32
fixum_fasti_ansa (
    s32 anni)
{
    s32 bissextiles = ZEPHYRUM;
    s32 annus;

    per (annus = I; annus <= anni; annus++)
    {
        si (fasti_est_bissextilis(annus))
        {
            bissextiles++;
        }
    }
    redde bissextiles;
}
