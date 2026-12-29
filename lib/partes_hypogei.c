/* partes_hypogei.c - vide partes_hypogei.h */

#include "partes_hypogei.h"
#include "partes_caverna.h"
#include "partes_cella.h"
#include "partes_cisterna.h"
#include <string.h>

hic_manens constans character* constans TITULI[PARTES_GENERA] = {
    "solum", "aqua", "murus", "ostium", "angulus", "columna",
    "stalagmitae", "suggestus", "moles", "pons", "ripa",
        "ripae_angulus",
    "fungi", "rudera", "dolium", "arca", "ara", "crystalli", "ossa",
    "filices", "amphorae", "nymphaeae"
};

PartisForma
partes_hypogei_forma (
    PartisGenus genus)
{
    PartisForma f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.genus      = genus;
    f.longitudo  = XVI;
    f.latitudo   = VIII;
    f.summum     = VI;
    commutatio (genus)
    {
        casus PARS_SOLUM:
            f.latitudo  = XVI;
            f.imum      = -VIII;
            f.summum    = ZEPHYRUM;
            frange;
        casus PARS_AQUA:
            f.latitudo = XVI;
            frange;
        ordinarius:
            frange;
    }
    redde f;
}

b32
partes_hypogei_valet (
    constans PartisForma* forma)
{
    b32 moles;

    si (!forma || (i32)forma->genus >= (i32)PARTES_GENERA)
    {
        redde FALSUM;
    }
    moles = forma->genus == PARS_SUGGESTUS
        || forma->genus == PARS_MOLES;
    redde forma->longitudo >= PARTES_LATUS_MINIMUM
        && forma->longitudo <= PARTES_LATUS_MAXIMUM
        && forma->latitudo >= PARTES_LATUS_MINIMUM
        && forma->latitudo <= PARTES_LATUS_MAXIMUM
        && forma->imum >= -PARTES_ALTITUDO_MAXIMA
        && forma->summum <= PARTES_ALTITUDO_MAXIMA
        && (!moles || forma->imum < forma->summum)
        && (forma->genus != PARS_SOLUM || forma->imum < ZEPHYRUM);
}

Statua*
partes_hypogei_struere (
                 Piscina* piscina,
             PartesThema  thema,
    constans PartisForma* forma)
{
    si (!piscina || !partes_hypogei_valet(forma))
    {
        redde NIHIL;
    }
    commutatio (thema)
    {
        casus PARTES_CAVERNA:
            redde partes_cavernam_struere(piscina, forma);
        casus PARTES_CELLA:
            redde partes_cellam_struere(piscina, forma);
        casus PARTES_CISTERNA:
            redde partes_cisternam_struere(piscina, forma);
        ordinarius:
            redde NIHIL;
    }
}

interior PartisCapsa
_capsa (
    f32 x,
    f32 dimidium_x,
    f32 dimidium_z,
    f32 imum,
    f32 summum)
{
    PartisCapsa c;

    c.x           = x;
    c.z           = 0.0f;
    c.dimidium_x  = dimidium_x;
    c.dimidium_z  = dimidium_z;
    c.imum        = imum;
    c.summum      = summum;
    redde c;
}

i32
partes_hypogei_capsas (
    constans PartisForma* forma,
             PartisCapsa* capsae,
                     i32  maximum)
{
    PartisCapsa c[PARTES_CAPSAE_MAXIMAE];
            i32 n = I;
            f32 l;
            f32 b;
            f32 imum;

    si (!partes_hypogei_valet(forma) || !capsae)
    {
        redde ZEPHYRUM;
    }
    l     = (f32)forma->longitudo * PARTES_QUARTA * 0.5f;
    b     = (f32)forma->latitudo * PARTES_QUARTA * 0.5f;
    imum  = (f32)forma->imum * PARTES_QUARTA;
    commutatio (forma->genus)
    {
        casus PARS_MURUS:
            c[ZEPHYRUM] = _capsa(0.0f, l, 0.5f, PARTES_MURI_IMUM,
                PARTES_MURI_ALTITUDO);
            frange;
        casus PARS_OSTIUM:
            c[ZEPHYRUM] = _capsa(-1.75f, 0.25f, 0.5f, PARTES_MURI_IMUM,
                PARTES_MURI_ALTITUDO);
            c[I] = _capsa(1.75f, 0.25f, 0.5f, PARTES_MURI_IMUM,
                PARTES_MURI_ALTITUDO);
            n = II;
            frange;
        casus PARS_ANGULUS:
            c[ZEPHYRUM] = _capsa(0.0f, 0.55f, 0.55f, PARTES_MURI_IMUM,
                PARTES_MURI_ALTITUDO);
            frange;
        casus PARS_COLUMNA:
            c[ZEPHYRUM] = _capsa(0.0f, 0.5f, 0.5f, 0.0f, 2.34f);
            frange;
        casus PARS_STALAGMITAE:
            c[ZEPHYRUM] = _capsa(0.0f, 0.5f, 0.5f, 0.0f, 0.95f);
            frange;
        casus PARS_SOLUM:
            c[ZEPHYRUM] = _capsa(0.0f, l, b, imum, 0.0f);
            frange;
        casus PARS_PONS:
            c[ZEPHYRUM] = _capsa(0.0f, l, b, -0.25f, 0.0f);
            frange;
        casus PARS_SUGGESTUS:
        casus PARS_MOLES:
            c[ZEPHYRUM] = _capsa(0.0f, l, b, imum, (f32)forma->summum
                * PARTES_QUARTA);
            frange;
        casus PARS_DOLIUM:
            c[ZEPHYRUM] = _capsa(0.0f, 0.42f, 0.42f, 0.0f, 1.0f);
            frange;
        casus PARS_ARCA:
            c[ZEPHYRUM] = _capsa(0.0f, 0.62f, 0.4f, 0.0f, 0.78f);
            frange;
        casus PARS_ARA:
            c[ZEPHYRUM] = _capsa(0.0f, 0.88f, 0.6f, 0.0f, 1.0f);
            frange;
        ordinarius:
            n = ZEPHYRUM;
            frange;
    }
    n = n < maximum ? n : maximum;
    memcpy(capsae, c, (memoriae_index)n * magnitudo(PartisCapsa));
    redde n;
}

constans character*
partes_hypogei_titulus (
    PartisGenus genus)
{
    redde (i32)genus < (i32)PARTES_GENERA ? TITULI[genus] : NIHIL;
}
