/* pictura_qualitas.c - qualitas picturae ex textu (vide caput) */

#include "pictura_qualitas.h"
#include <stdlib.h>
#include <string.h>

#define VERBUM_MAXIMUM  XXXII

/* valor verbi 'titulus=' intra fines; VERUM si verbum hoc est */
interior b32
_numerum (
    constans character* verbum,
    constans character* titulus,
                   f64  minimum,
                   f64  maximum,
                   f64* valor,
                   b32* bene)
{
    memoriae_index  n = strlen(titulus);
         character* finis;

    si (strncmp(verbum, titulus, n) != ZEPHYRUM || verbum[n] != '=')
    {
        redde FALSUM;
    }
    *valor  = strtod(verbum + n + I, &finis);
    *bene   = finis != verbum + n + I && *finis == '\0'
        && *valor >= minimum && *valor <= maximum;
    redde VERUM;
}

interior b32
_verbum_ponere (
       constans character* verbum,
    StatuaPictrixQualitas* q)
{
    f64 v     = 0.0;
    b32 bene  = VERUM;

    si (strcmp(verbum, "sine-acie") == ZEPHYRUM)
    {
        q->sine_acie = VERUM;
    }
    alioquin si (strcmp(verbum, "sine-tabulis") == ZEPHYRUM)
    {
        q->sine_tabulis = VERUM;
    }
    alioquin si (strcmp(verbum, "simplex") == ZEPHYRUM)
    {
        q->umbrator_simplex = VERUM;
    }
    alioquin si (_numerum(verbum, "scala", 0.1, 1.0, &v, &bene))
    {
        q->scala = (f32)v;
    }
    alioquin si (_numerum(verbum, "umbrae", 0.0, 8192.0, &v, &bene))
    {
        q->umbrarum_latus = (i32)v;
    }
    alioquin si (_numerum(verbum, "umbrarum-ratio", 0.0, 1.0, &v,
                 &bene))
    {
        q->umbrarum_ratio = (f32)v;
    }
    alioquin si (_numerum(verbum, "textura", 0.0, 16384.0, &v, &bene))
    {
        q->texturae_latus = (i32)v;
    }
    alioquin si (_numerum(verbum, "parva", 0.0, 1.0, &v, &bene))
    {
        q->res_minima = (f32)v;
    }
    alioquin si (_numerum(verbum, "foci", 0.0,
                 (f64)STATUA_PICTRIX_FOCI_UMBRAE, &v, &bene))
    {
        q->focorum_umbrae = (i32)v;
    }
    alioquin si (_numerum(verbum, "umbra-parva", 0.0, 1.0, &v, &bene))
    {
        q->umbra_minima = (f32)v;
    }
    alioquin
    {
        bene = FALSUM;
    }
    redde bene;
}

b32
pictura_qualitatem_legere (
        constans character* textus,
     StatuaPictrixQualitas* qualitas)
{
    StatuaPictrixQualitas q = statua_pictrix_qualitas_ordinaria();
                character verbum[VERBUM_MAXIMUM];

    si (!qualitas)
    {
        redde FALSUM;
    }
    *qualitas = q;
    dum (textus && *textus)
    {
        memoriae_index n = strcspn(textus, ",");

        si (n >= VERBUM_MAXIMUM)
        {
            redde FALSUM;
        }
        memcpy(verbum, textus, n);
        verbum[n] = '\0';
        si (!_verbum_ponere(verbum, &q))
        {
            redde FALSUM;
        }
        textus += n;
        si (*textus == ',')
        {
            textus++;
        }
    }
    *qualitas = q;
    redde VERUM;
}
