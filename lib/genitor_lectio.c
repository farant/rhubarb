/* genitor_lectio.c - vide genitor_lectio.h */
#include "genitor_lectio.h"
#include "chorda.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

hic_manens constans character* constans LICITA_PARAMETRI[] = {
    "titulus", "valor", "dispersio", NIHIL
};

b32
genitor_lectio_recusare (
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
genitor_lectio_elementum_est (
    constans StmlNodus* nodus,
    constans character* titulus)
{
    redde nodus && nodus->genus == STML_NODUS_ELEMENTUM
        && nodus->titulus
        && chorda_aequalis_literis(*nodus->titulus, titulus);
}

b32
genitor_lectio_attributa_licita (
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
            redde genitor_lectio_recusare(causa, nodus,
                "has an unknown attribute", titulus);
        }
    }
    redde VERUM;
}

b32
genitor_lectio_numerus (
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
        redde genitor_lectio_recusare(causa, nodus,
            "has a value that is not a number in range, attribute",
            titulus);
    }
    *exitus = (f32)lectus;
    redde VERUM;
}

b32
genitor_lectio_textus (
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
genitor_lectio_parametra (
             character* causa,
    constans StmlNodus* nodus,
      constans Genitor* g,
        GenitorPetitio* petitio,
                   f32* dispersiones,
                   b32* fixa,
                   b32  dispersio_licet)
{
    i32 liberi = nodus->liberi ? xar_numerus(nodus->liberi) : ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < liberi; k++)
    {
                             StmlNodus** locus;
                    constans StmlNodus*  liber;
            constans GenitorParametrum*  par;
                             character   titulus[LXIV];
                                   s32   q;
                                   f32   valor;
                                   f32   dispersio;

        locus = (StmlNodus**)xar_obtinere(nodus->liberi, k);
        liber = locus ? *locus : NIHIL;
        si (!liber || liber->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (!genitor_lectio_elementum_est(liber, "par"))
        {
            redde genitor_lectio_recusare(causa, liber,
                "is not allowed here (only <par>)", NIHIL);
        }
        si (!genitor_lectio_attributa_licita(causa, liber,
            LICITA_PARAMETRI))
        {
            redde FALSUM;
        }
        si (!genitor_lectio_textus(liber, "titulus", titulus, LXIV))
        {
            redde genitor_lectio_recusare(causa, liber,
                "needs the attribute", "titulus");
        }
        q = genitor_parametrum_invenire(g, titulus);
        si (q < ZEPHYRUM)
        {
            redde genitor_lectio_recusare(causa, liber,
                "names an unknown parameter", titulus);
        }
        par = genitor_parametrum(g, (i32)q);
        si (   !genitor_lectio_numerus(causa, liber, "valor",
                petitio->valores[q], par->minimum, par->maximum,
                &valor)
            || !genitor_lectio_numerus(causa, liber, "dispersio", 0.0f,
                0.0f, (par->maximum - par->minimum) * 0.5f,
                &dispersio))
        {
            redde FALSUM;
        }
        si (dispersio > 0.0f && !dispersio_licet)
        {
            redde genitor_lectio_recusare(causa, liber,
                "has a spread, which only a <sparsio> can use", NIHIL);
        }
        petitio->valores[q]  = valor;
        dispersiones[q]      = dispersio;
        si (fixa)
        {
            fixa[q] = VERUM;
        }
    }
    redde VERUM;
}
