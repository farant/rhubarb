/* scaena_titulus.c - vide scaena_titulus.h */

#include "scaena_titulus.h"

b32
scaena_titulus_validus (
    chorda titulus)
{
    i32 k;

    si (   titulus.mensura < I
        || titulus.mensura > SCAENA_TITULUS_MAXIMUS || !titulus.datum)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < titulus.mensura; k++)
    {
        i8 littera = titulus.datum[k];

        si (   !(littera >= 'a' && littera <= 'z')
            && !(littera >= '0' && littera <= '9') && littera != '-'
            && littera != '_')
        {
            redde FALSUM;
        }
    }
    redde !chorda_aequalis_literis(titulus, SCAENA_EXITUS_MUNDUS);
}
