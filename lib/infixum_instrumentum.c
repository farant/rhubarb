/* infixum_instrumentum.c - vide infixum_instrumentum.h */
#include "infixum_instrumentum.h"
#include <string.h>

#define OCTETI_PER_LINEAM  XVI
#define MARGO              "   "
#define MARGO_MENSURA      III
#define OCTETUS_MENSURA    VI    /* " 0xHH," */

b32
infixum_instrumentum_octeti (
     chorda  introitus,
     chorda* exitus,
    Piscina* piscina)
{
    hic_manens constans character  DIGITI[] = "0123456789abcdef";
                        character* alveus;
                        character* p;
                              i32  lineae;
                              i32  mensura;
                              i32  i;

    exitus->datum    = NIHIL;
    exitus->mensura  = ZEPHYRUM;
    si (introitus.mensura > INFIXUM_INTROITUS_MAXIMUS)
    {
        redde FALSUM;
    }
    lineae = (introitus.mensura + OCTETI_PER_LINEAM - I)
           / OCTETI_PER_LINEAM + I;
    mensura = introitus.mensura * OCTETUS_MENSURA
            + lineae * (MARGO_MENSURA + I);
    alveus = (character*)piscina_allocare(piscina,
        (memoriae_index)mensura);
    si (alveus == NIHIL)
    {
        redde FALSUM;
    }
    p = alveus;
    per (i = ZEPHYRUM; i < introitus.mensura; i++)
    {
        i8 octetus = introitus.datum[i];

        si (i % OCTETI_PER_LINEAM == ZEPHYRUM)
        {
            si (i > ZEPHYRUM)
            {
                *p++ = '\n';
            }
            memcpy(p, MARGO, (memoriae_index)MARGO_MENSURA);
            p += MARGO_MENSURA;
        }
        *p++ = ' ';
        *p++ = '0';
        *p++ = 'x';
        *p++ = DIGITI[(octetus >> IV) & XV];
        *p++ = DIGITI[octetus & XV];
        *p++ = ',';
    }
    si (introitus.mensura > ZEPHYRUM)
    {
        *p++ = '\n';
    }
    memcpy(p, MARGO, (memoriae_index)MARGO_MENSURA);
    p     += MARGO_MENSURA;
    *p++  = '\n';

    exitus->datum    = (i8*)alveus;
    exitus->mensura  = (i32)(p - alveus);
    redde exitus->mensura == mensura;
}
