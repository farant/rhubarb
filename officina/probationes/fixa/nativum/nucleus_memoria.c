/* nucleus_memoria.c - onus mensurae nativae (officina/
 * mensura_nativa.sh, M5 T10): nucleus memoriae. Tabula structurarum
 * statica impletur (LCG), per insertionem ordinatur (structurae totae
 * moventur), summa ponderata redditur.
 *
 * Usus: interpretare -fons <haec plagula> [-nativum]
 *           fixum_nucleus_memoria 2048 */

#include "latina.h"

#define FIXUM_RES_MAXIMAE 4096

nomen structura {
    s32 clavis;
    s32 pondus;
} FixumRes;

hic_manens FixumRes fixum_res[FIXUM_RES_MAXIMAE];

s64
fixum_nucleus_memoria (
    s32 numerus);

s64
fixum_nucleus_memoria (
    s32 numerus)
{
    i32 semen = 2463534242U;
    s64 summa = ZEPHYRUM;
    s32 k;
    s32 j;

    si (numerus > FIXUM_RES_MAXIMAE)
    {
        numerus = FIXUM_RES_MAXIMAE;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        semen                = semen * 1664525U + 1013904223U;
        fixum_res[k].clavis  = (s32)((semen >> VIII) & 0xFFFFU);
        fixum_res[k].pondus  = k;
    }
    per (k = I; k < numerus; k++)
    {
        FixumRes res = fixum_res[k];

        j = k - I;
        dum (j >= ZEPHYRUM && fixum_res[j].clavis > res.clavis)
        {
            fixum_res[j + I] = fixum_res[j];
            j--;
        }
        fixum_res[j + I] = res;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        summa += (s64)fixum_res[k].clavis * (s64)(k + I)
            + (s64)fixum_res[k].pondus;
    }
    redde summa;
}
