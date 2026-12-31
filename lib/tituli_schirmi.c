/* tituli_schirmi.c - vide tituli_schirmi.h */

#include "tituli_schirmi.h"
#include "chorda.h"
#include "dictum.h"
#include "filum.h"
#include <string.h>

#define GLYPHAE         DXII
#define PIXELA_GLYPHAE  (IV * M * M)

b32
tituli_schirmi_initiare (
          TituliSchirmi* ts,
                Piscina* piscina,
                Piscina* quadri,
     constans character* via)
{
    chorda fons = filum_legere_totum(via, piscina);

    memset(ts, ZEPHYRUM, magnitudo(*ts));
    ts->quadri = quadri;
    redde fons.mensura > ZEPHYRUM
        && fusura_aperire(&ts->fons, fons.datum, fons.mensura, ZEPHYRUM)
            == FUSURA_BONA
        && glyphotheca_initiare(&ts->glyphae, piscina, GLYPHAE,
            PIXELA_GLYPHAE);
}

vacuum
tituli_schirmi_ligare (
      TituliSchirmi* ts,
    ImaginesSchirmi* imagines)
{
    ts->imagines = imagines;
}

vacuum
tituli_schirmi_destruere (
    TituliSchirmi* ts)
{
    glyphotheca_destruere(&ts->glyphae);
}

vacuum
titulum_schirmi_solvere (
     TituliSchirmi* ts,
    TitulusSchirmi* t)
{
    si (t->textura.ansa != ZEPHYRUM && ts->imagines)
    {
        pictrix_texturam_solvere(ts->imagines->pictrix, t->textura);
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
}

vacuum
titulum_schirmi_oblivisci (
    TitulusSchirmi* t)
{
    memset(t, ZEPHYRUM, magnitudo(*t));
}

b32
titulum_schirmi_parare (
         TituliSchirmi* ts,
        TitulusSchirmi* t,
    constans character* textus,
                   i32  pixela)
{
    hic_manens constans i32 ALBI[DICTUM_GENERUM] = { 0xFFFFFFu,
        0xFFFFFFu, 0xFFFFFFu, 0xFFFFFFu, 0xFFFFFFu };
        DictumForma  f;
             Dictum  d;
                i32* tabula;
                i32  k;
                i32  margo = pixela / VI + II;

    si (   t->textura.ansa != ZEPHYRUM && t->textus == textus
        && t->pixela       == pixela)
    {
        redde VERUM;
    }
    si (t->textura.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(ts->imagines->pictrix, t->textura);
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
    memset(&f, ZEPHYRUM, magnitudo(f));
    f.fons              = &ts->fons;
    f.fons_glossae      = &ts->fons;
    f.pixela            = pixela;
    f.pixela_lectionis  = I;
    f.pixela_glossae    = I;
    f.pixela_soni       = I;
    f.latitudo          = 16384u;
    si (!dictum_componere(&d, chorda_ex_literis(textus, ts->quadri),
        NIHIL, ZEPHYRUM, &f, ts->quadri))
    {
        redde FALSUM;
    }
    t->latitudo = d.latitudo + margo * II;
    t->altitudo = d.altitudo + margo * II;
    tabula       = (i32*)piscina_allocare_ordinatum(ts->quadri,
        (memoriae_index)t->latitudo * t->altitudo * magnitudo(i32),
        VIII);
    si (!tabula)
    {
        redde FALSUM;
    }
    /* album translucidum: margo litterae non obscuratur */
    per (k = ZEPHYRUM; k < t->latitudo * t->altitudo; k++)
    {
        tabula[k] = 0x00FFFFFFu;
    }
    dictum_pingere(&d, &ts->glyphae, (i8*)tabula,
        t->latitudo, t->altitudo, (s32)margo, (s32)margo, ALBI,
        d.nudus.mensura);
    t->textura  = imagines_schirmi_imaginem(ts->imagines,
        "titulus", t->latitudo, t->altitudo, tabula);
    t->textus = textus;
    t->pixela = pixela;
    redde t->textura.ansa != ZEPHYRUM;
}

interior vacuum
_colorem (
    f32* c,
    f32  r,
    f32  g,
    f32  b,
    f32  a)
{
    c[ZEPHYRUM]  = r;
    c[I]         = g;
    c[II]        = b;
    c[III]       = a;
}

vacuum
titulum_schirmi_pingere (
              TituliSchirmi* ts,
    constans TitulusSchirmi* t,
                        f32  x,
                        f32  y,
                        f32  scala,
               constans f32* color)
{
    f32 umbra[IV];
    f32 l = (f32)t->latitudo * scala;
    f32 a = (f32)t->altitudo * scala;
    f32 d = (f32)t->pixela * scala * 0.045f + 1.0f;

    si (t->textura.ansa == ZEPHYRUM || color[III] <= 0.004f)
    {
        redde;
    }
    _colorem(umbra, 0.05f, 0.04f, 0.03f, color[III] * 0.62f);
    imagines_schirmi_rectangulum(ts->imagines, t->textura, x - l
        * 0.5f + d * 0.6f, y - a * 0.5f + d, l, a, umbra, FALSUM);
    imagines_schirmi_rectangulum(ts->imagines, t->textura, x - l
        * 0.5f, y - a * 0.5f, l, a, color, FALSUM);
}

vacuum
titulum_schirmi_taenia (
              TituliSchirmi* ts,
    constans TitulusSchirmi* t,
                        f32  x,
                        f32  y,
                        f32  scala,
                        f32  vis)
{
    PictrixTextura nulla;
               f32 c[IV];
               f32 l = ((f32)t->latitudo + (f32)t->pixela) * scala;
               f32 a = (f32)t->pixela * 1.55f * scala;

    nulla.ansa = ZEPHYRUM;
    _colorem(c, 0.07f, 0.06f, 0.05f, vis);
    imagines_schirmi_rectangulum(ts->imagines, nulla, x - l * 0.5f,
        y - a * 0.5f, l, a, c, FALSUM);
}
