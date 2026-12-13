/* probatio_fortuita.c - Probationes fontis fortuiti systematis */
#include "latina.h"
#include "fortuita.h"
#include "piscina.h"
#include "credo.h"
#include <string.h>


    /* ==================================================
     * PROBARE: fons implet, et bis non idem reddit
     * ================================================== */

interior vacuum
_sectio_implet (
    CredoContextus* c)
{
     i8 a[XXXII];
     i8 b[XXXII];
    i32 i;
    i32 differentiae;
    i32 non_nulli;

    (vacuum)c;
    memset(a, ZEPHYRUM, magnitudo(a));
    memset(b, ZEPHYRUM, magnitudo(b));
    CREDO_NECESSE(fortuita_systematis(a, XXXII));
    CREDO_NECESSE(fortuita_systematis(b, XXXII));

    differentiae  = ZEPHYRUM;
    non_nulli     = ZEPHYRUM;
    per (i = ZEPHYRUM; i < XXXII; i++)
    {
        si (a[i] != b[i])
        {
            differentiae++;
        }
        si (a[i] != ZEPHYRUM)
        {
            non_nulli++;
        }
    }
    /* XXXII octeti fortuiti: omnes nulli aut bis iidem casu fieri
     * non possunt (2^-256) - fons fractus aut constans id facit */
    CREDO_VERUM(differentiae > ZEPHYRUM);
    CREDO_VERUM(non_nulli > ZEPHYRUM);
}


    /* ==================================================
     * PROBARE: argumenta mala - FALSUM, effusio intacta
     * ================================================== */

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
     i8 sentinella[VIII];
    i32 i;

    (vacuum)c;
    memset(sentinella, 0x5A, magnitudo(sentinella));
    CREDO_FALSUM(fortuita_systematis(NIHIL, VIII));
    CREDO_FALSUM(fortuita_systematis(sentinella, ZEPHYRUM));
    per (i = ZEPHYRUM; i < VIII; i++)
    {
        CREDO_AEQUALIS_I32((i32)sentinella[i], 0x5A);
    }
}


    /* ==================================================
     * PROBARE: petitio magna tota impletur, valores sparsi
     * ================================================== */

interior vacuum
_sectio_magna (
    CredoContextus* c)
{
     i8* alveus;
    i32  visa[CCLVI];
    i32  i;
    i32  distincti;
    i32  cauda;

    alveus = (i8*)piscina_allocare(c->piscina, IV * MXXIV);
    CREDO_NECESSE_NON_NIHIL(alveus);
    memset(alveus, ZEPHYRUM, IV * MXXIV);
    memset(visa, ZEPHYRUM, magnitudo(visa));
    CREDO_NECESSE(fortuita_systematis(alveus, IV * MXXIV));

    distincti = ZEPHYRUM;
    per (i = ZEPHYRUM; i < IV * MXXIV; i++)
    {
        si (visa[alveus[i]] == ZEPHYRUM)
        {
            distincti++;
        }
        visa[alveus[i]]++;
    }
    /* in MMMMXCVI octetis omnes CCLVI valores fere certe apparent;
     * CC limen laxum est quod fontem angustum (rand() & 0x7F,
     * constans) tamen capit */
    CREDO_VERUM(distincti >= CC);

    /* cauda quoque impleta: lectio brevis pro successu non habetur */
    cauda = ZEPHYRUM;
    per (i = IV * MXXIV - LXIV; i < IV * MXXIV; i++)
    {
        si (alveus[i] != ZEPHYRUM)
        {
            cauda++;
        }
    }
    CREDO_VERUM(cauda > ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "fons implet", _sectio_implet, NIHIL, NIHIL, NIHIL, NIHIL },
    { "argumenta mala", _sectio_argumenta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "petitio magna", _sectio_magna, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("fortuita", SECTIONES);
}
