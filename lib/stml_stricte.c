/* stml_stricte.c - vide stml_stricte.h */

#include "stml_stricte.h"
#include "chorda.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

b32
stml_stricte_recusare (
             character* causa,
    constans StmlNodus* nodus,
    constans character* quid,
    constans character* res)
{
    character elementum[XXXII];

    si (!causa)
    {
        redde FALSUM;
    }
    elementum[ZEPHYRUM] = '\0';
    si (nodus && nodus->titulus)
    {
        sprintf(elementum, "%.*s", nodus->titulus->mensura > XXX
            ? XXX : (integer)nodus->titulus->mensura,
            (constans character*)nodus->titulus->datum);
    }
    sprintf(causa, "line %d: <%.30s> %.80s%s%.40s%s",
        nodus ? (integer)nodus->linea : ZEPHYRUM, elementum,
        quid ? quid : "", res ? " '" : "", res ? res : "",
        res ? "'" : "");
    redde FALSUM;
}

b32
stml_stricte_elementum_est (
    constans StmlNodus* nodus,
    constans character* titulus)
{
    redde nodus && nodus->genus == STML_NODUS_ELEMENTUM
        && nodus->titulus
        && chorda_aequalis_literis(*nodus->titulus, titulus);
}

b32
stml_stricte_attributa_licita (
                       character* causa,
              constans StmlNodus* nodus,
    constans character* constans* licita)
{
    i32 numerus = nodus->attributa ? xar_numerus(nodus->attributa)
        : ZEPHYRUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans StmlAttributum* a =
            (constans StmlAttributum*)xar_obtinere(nodus->attributa,
                k);
                             b32 notum = FALSUM;

        per (j = ZEPHYRUM; a && a->titulus && licita[j]; j++)
        {
            si (chorda_aequalis_literis(*a->titulus, licita[j]))
            {
                notum = VERUM;
                frange;
            }
        }
        si (!notum)
        {
            character titulus[XLIV];

            titulus[ZEPHYRUM] = '\0';
            si (a && a->titulus)
            {
                sprintf(titulus, "%.*s", a->titulus->mensura > XL
                    ? XL : (integer)a->titulus->mensura,
                    (constans character*)a->titulus->datum);
            }
            redde stml_stricte_recusare(causa, nodus,
                "has an unknown attribute", titulus);
        }
    }
    redde VERUM;
}

b32
stml_stricte_numerus (
             character* causa,
    constans StmlNodus* nodus,
    constans character* titulus,
                   f32  absens,
                   f32  minimum,
                   f32  maximum,
                   f32* exitus)
{
    constans chorda* valor   = stml_attributum_capere(nodus, titulus);
                f64  lectus  = 0.0;

    *exitus = absens;
    si (!valor)
    {
        redde VERUM;
    }
    /* comparatio in f32: "0.35" ut f64 maius est quam finis 0.35f,
     * sed idem numerus est postquam in f32 cadit */
    si (   !chorda_ut_f64(*valor, &lectus) || !((f32)lectus >= minimum)
        || !((f32)lectus <= maximum))
    {
        redde stml_stricte_recusare(causa, nodus,
            "has a value that is not a number in range, attribute",
            titulus);
    }
    *exitus = (f32)lectus;
    redde VERUM;
}

b32
stml_stricte_textus (
    constans StmlNodus* nodus,
    constans character* titulus,
             character* alveus,
                   i32  capacitas)
{
    constans chorda* valor = stml_attributum_capere(nodus, titulus);
                i32  n;

    alveus[ZEPHYRUM] = '\0';
    si (!valor || valor->mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    n = valor->mensura < capacitas - I ? valor->mensura
        : capacitas - I;
    memcpy(alveus, valor->datum, (memoriae_index)n);
    alveus[n] = '\0';
    redde VERUM;
}

b32
stml_stricte_textus_integer (
    constans StmlNodus* nodus,
    constans character* titulus,
             character* alveus,
                   i32  capacitas)
{
    constans chorda* valor = stml_attributum_capere(nodus, titulus);

    alveus[ZEPHYRUM] = '\0';
    redde valor && valor->mensura < capacitas
        && stml_stricte_textus(nodus, titulus, alveus, capacitas);
}
