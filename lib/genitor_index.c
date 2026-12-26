/* genitor_index.c - index ordinum eligendorum: vide genitor_index.h */
#include "genitor_index.h"
#include "figura.h"
#include "fons.h"
#include "thema.h"
#include <stdio.h>
#include <string.h>

#define LITTERA_LATITUDO  VI
#define LINEA_ALTITUDO    XI
#define LIMBUS            VI
#define SCALA_MAXIMA      IV

interior Fines
_fines (
    s32 x,
    s32 y,
    s32 latitudo,
    s32 altitudo)
{
    Fines f;

    f.x         = x;
    f.y         = y;
    f.latitudo  = latitudo;
    f.altitudo  = altitudo;
    redde f;
}

interior vacuum
_textum (
               Mandata* md,
                   s32  x,
                   s32  y,
    constans character* textus,
            ColorThema  color)
{
    mandata_textus(md, x, y, chorda_ex_literis(textus, md->piscina),
        FONS_PARVUS, figura_color_thematis(color));
}

vacuum
genitor_index_vacare (
          GenitorIndex* x,
    constans character* titulus)
{
    b32 apertus;

    si (!x)
    {
        redde;
    }
    apertus = x->apertus;
    memset(x, ZEPHYRUM, magnitudo(*x));
    x->apertus = apertus;
    sprintf(x->titulus, "%.*s", GENITOR_INDEX_COLUMNAE,
        titulus ? titulus : "");
    strcpy(x->auxilium, "A choose   B back");
}

s32
genitor_index_addere (
          GenitorIndex* x,
    constans character* textus)
{
    si (!x || !textus || x->numerus >= GENITOR_INDEX_ORDINES)
    {
        redde -I;
    }
    sprintf(x->ordines[x->numerus], "%.*s", GENITOR_INDEX_COLUMNAE,
        textus);
    redde (s32)x->numerus++;
}

i32
genitor_index_textum_addere (
          GenitorIndex* x,
    constans character* textus)
{
    character linea[GENITOR_INDEX_COLUMNAE + I];
          i32 additi = ZEPHYRUM;

    dum (x && textus && *textus)
    {
        i32 n        = ZEPHYRUM;
        i32 spatium  = ZEPHYRUM;

        dum (*textus == ' ')
        {
            textus++;
        }
        dum (textus[n] && n < GENITOR_INDEX_COLUMNAE)
        {
            si (textus[n] == ' ')
            {
                spatium = n;
            }
            n++;
        }
        /* linea plena in medio verbi: ad spatium ultimum redit */
        si (textus[n] && textus[n] != ' ' && spatium > ZEPHYRUM)
        {
            n = spatium;
        }
        si (n == ZEPHYRUM)
        {
            frange;
        }
        memcpy(linea, textus, (memoriae_index)n);
        linea[n] = '\0';
        si (genitor_index_addere(x, linea) < ZEPHYRUM)
        {
            frange;
        }
        additi++;
        textus += n;
    }
    redde additi;
}

vacuum
genitor_index_movere (
    GenitorIndex* x,
             s32  gradus)
{
    s32 n;

    si (   !x || !x->apertus || x->numerus == ZEPHYRUM
        || x->electus < ZEPHYRUM)
    {
        redde;
    }
    n           = (s32)x->numerus;
    x->electus  = ((x->electus + gradus) % n + n) % n;
}

vacuum
genitor_index_mensura (
    constans GenitorIndex* x,
                      i32  scala,
                      s32* latitudo,
                      s32* altitudo)
{
    s32 s = scala < I ? I : (s32)scala;

    si (latitudo)
    {
        *latitudo = (GENITOR_INDEX_COLUMNAE * LITTERA_LATITUDO
            + II * LIMBUS) * s;
    }
    si (altitudo)
    {
        /* titulus, spatium dimidium, ordines, linea auxilii */
        *altitudo = (((x ? (s32)x->numerus : ZEPHYRUM) + III)
            * LINEA_ALTITUDO + II * LIMBUS) * s;
    }
}

i32
genitor_index_scala (
    constans GenitorIndex* x,
                      s32  altitudo_picturae,
                      s32  margo)
{
    s32 una = ZEPHYRUM;
    i32 scala;

    genitor_index_mensura(x, I, NIHIL, &una);
    per (scala = SCALA_MAXIMA; scala > I; scala--)
    {
        si (una * (s32)scala + II * margo <= altitudo_picturae)
        {
            frange;
        }
    }
    redde scala;
}

vacuum
genitor_index_pingere (
    constans GenitorIndex* x,
                  Mandata* md,
                      s32  angulus_x,
                      s32  angulus_y,
                      i32  scala)
{
    s32 latitudo;
    s32 altitudo;
    s32 ly;
    i32 coetus;
    i32 k;

    si (!x || !x->apertus || !md)
    {
        redde;
    }
    scala = scala < I ? I : scala;
    genitor_index_mensura(x, I, &latitudo, &altitudo);
    coetus = mandata_coetus_incipere(md, _fines(angulus_x, angulus_y,
        latitudo * (s32)scala, altitudo * (s32)scala), FALSUM,
        ZEPHYRUM, ZEPHYRUM, scala, chorda_ex_literis("genitor:index",
            md->piscina));
    mandata_rectangulum(md, _fines(ZEPHYRUM, ZEPHYRUM, latitudo,
        altitudo), figura_color_thematis(COLOR_BACKGROUND), VERUM);
    mandata_rectangulum(md, _fines(ZEPHYRUM, ZEPHYRUM, latitudo,
        altitudo), figura_color_thematis(COLOR_TEXT), FALSUM);
    ly = LIMBUS;
    _textum(md, LIMBUS, ly, x->titulus, COLOR_TEXT);
    ly += LINEA_ALTITUDO + LINEA_ALTITUDO / II;
    per (k = ZEPHYRUM; k < x->numerus; k++)
    {
        si ((s32)k == x->electus)
        {
            mandata_rectangulum(md, _fines(LIMBUS - II, ly - II,
                latitudo - II * LIMBUS + IV, LINEA_ALTITUDO),
                figura_color_thematis(COLOR_TEXT), VERUM);
            _textum(md, LIMBUS, ly, x->ordines[k], COLOR_BACKGROUND);
        }
        alioquin
        {
            _textum(md, LIMBUS, ly, x->ordines[k], COLOR_TEXT);
        }
        ly += LINEA_ALTITUDO;
    }
    ly += LINEA_ALTITUDO / II;
    _textum(md, LIMBUS, ly, x->auxilium, COLOR_TEXT_DIM);
    mandata_coetus_finire(md, coetus);
}
