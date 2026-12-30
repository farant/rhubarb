/* probatio_tofus_superficies.c - duae facies tofi: recusationes,
 * determinatio (octeti iidem ubique), sutura nulla, pumex, lineae
 * iacentes in molli solo. Colores stratorum quoque. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "tofus.h"
#include "tofus_superficies.h"
#include <string.h>

#define LATUS  CXXVIII

/* digestum utriusque faciei, valores ordinarii, latus CXXVIII, semen
 * VII; idem in Windows et macOS */
#define DIGESTUM_FIXUM  3074592878u

interior vacuum
_ordinarii (
    f32* valores)
{
    i32 k;

    per (k = ZEPHYRUM; k < TOFUS_PARAMETRA; k++)
    {
        valores[k] = TOFUS_FAMILIA.parametra[k].initialis;
    }
}

interior TexturaGenita
_generata (
         Piscina* piscina,
    constans f32* valores,
             i32  facies)
{
    TofusSuperficiesPetitio p;
              TexturaGenita t;

    memset(&t, ZEPHYRUM, magnitudo(t));
    p.valores  = valores;
    p.semen    = VII;
    p.latus    = LATUS;
    p.facies   = facies;
    CREDO_NECESSE (tofus_superficies_generare(&p, piscina, &t));
    redde t;
}

/* FNV-1a trium imaginum */
interior i32
_digestum (
    constans TexturaGenita* t,
                       i32  h)
{
    constans Imago* imagines[III];
               i32  k;
               i32  j;

    imagines[ZEPHYRUM]  = &t->color;
    imagines[I]         = &t->normales;
    imagines[II]        = &t->physica;
    per (k = ZEPHYRUM; k < III; k++)
    {
        per (j = ZEPHYRUM; j < LATUS * LATUS * IV; j++)
        {
            h = (h ^ imagines[k]->pixela[j]) * 16777619u;
        }
    }
    redde h;
}

interior s32
_viride (
    constans Imago* imago,
               i32  x,
               i32  y)
{
    redde (s32)imago->pixela[((y % LATUS) * LATUS + x % LATUS) * IV
        + I];
}

/* claritas media lineae y: lineae iacentes hic variant, granum non */
interior s32
_lineam_mediam (
    constans Imago* imago,
               i32  y)
{
    s32 summa = ZEPHYRUM;
    i32 x;

    per (x = ZEPHYRUM; x < LATUS; x++)
    {
        summa += _viride(imago, x, y);
    }
    redde summa;
}

/* quantum lineae mediae inter se differant */
interior s32
_differentiam_linearum (
    constans Imago* imago)
{
    s32 summa = ZEPHYRUM;
    i32 y;

    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        s32 d = _lineam_mediam(imago, y + I) - _lineam_mediam(imago,
            y);

        summa += d < ZEPHYRUM ? -d : d;
    }
    redde summa / (s32)LATUS;
}

/* pixela multo obscuriora quam solita: foveae et frusta */
interior s32
_obscura (
    constans Imago* imago)
{
    s32 n = ZEPHYRUM;
    i32 x;
    i32 y;

    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            n += _viride(imago, x, y) < CL ? I : ZEPHYRUM;
        }
    }
    redde n;
}

interior vacuum
_sectio_recusationes (
    CredoContextus* c)
{
    TofusSuperficiesPetitio p;
              TexturaGenita t;
                        f32 valores[TOFUS_PARAMETRA];

    _ordinarii(valores);
    p.valores  = valores;
    p.semen    = I;
    p.latus    = LXIV;
    p.facies   = TOFUS_FACIES_DURA;
    CREDO_VERUM (tofus_superficies_generare(&p, c->piscina, &t));
    CREDO_FALSUM (tofus_superficies_generare(NIHIL, c->piscina, &t));
    CREDO_FALSUM (tofus_superficies_generare(&p, NIHIL, &t));
    CREDO_FALSUM (tofus_superficies_generare(&p, c->piscina, NIHIL));
    p.facies = TOFUS_FACIERUM;
    CREDO_FALSUM (tofus_superficies_generare(&p, c->piscina, &t));
    p.facies  = TOFUS_FACIES_MOLLIS;
    p.latus   = L;
    CREDO_FALSUM (tofus_superficies_generare(&p, c->piscina, &t));
    p.latus    = LXIV;
    p.valores  = NIHIL;
    CREDO_FALSUM (tofus_superficies_generare(&p, c->piscina, &t));
}

interior vacuum
_sectio_determinatio (
    CredoContextus* c)
{
    TexturaGenita t;
              f32 valores[TOFUS_PARAMETRA];
              i32 h = 2166136261u;
              i32 k;

    _ordinarii(valores);
    per (k = ZEPHYRUM; k < TOFUS_FACIERUM; k++)
    {
        t  = _generata(c->piscina, valores, k);
        h  = _digestum(&t, h);
    }
    CREDO_AEQUALIS_I32 (h, DIGESTUM_FIXUM);
}

interior vacuum
_sectio_facies (
    CredoContextus* c)
{
    TexturaGenita dura;
    TexturaGenita mollis;
    TexturaGenita t;
              f32 valores[TOFUS_PARAMETRA];
              s32 lineae;

    _ordinarii(valores);
    dura    = _generata(c->piscina, valores, TOFUS_FACIES_DURA);
    mollis  = _generata(c->piscina, valores, TOFUS_FACIES_MOLLIS);
    /* 10.2.2: lineae iacentes molli solo */
    lineae = _differentiam_linearum(&mollis.color);
    CREDO_VERUM (lineae > _differentiam_linearum(&dura.color));
    /* 8.1.2: foveae in duro multae, in molli paucae */
    CREDO_VERUM (_obscura(&dura.color)
        > II * _obscura(&mollis.color));
    valores[TOFUS_LAMINAE] = 0.0f;
    t = _generata(c->piscina, valores, TOFUS_FACIES_MOLLIS);
    CREDO_VERUM (_differentiam_linearum(&t.color) * II < lineae);
    valores[TOFUS_PUMEX] = 0.0f;
    t = _generata(c->piscina, valores, TOFUS_FACIES_DURA);
    CREDO_VERUM (_obscura(&t.color) * IV < _obscura(&dura.color));
}

interior vacuum
_sectio_colores (
    CredoContextus* c)
{
    f32 valores[TOFUS_PARAMETRA];
    f32 durum[III];
    f32 molle[III];
    f32 canus[III];
    i32 k;

    (vacuum)c;
    _ordinarii(valores);
    per (k = I; k < TOFUS_COLORES; k++)
    {
        valores[TOFUS_COLOR] = (f32)k;
        tofus_colorem_strati(valores, I, VERUM, durum);
        tofus_colorem_strati(valores, ZEPHYRUM, FALSUM, molle);
        /* molle clarius (2.3), omnia intra octetum */
        CREDO_VERUM (molle[I] > durum[I]);
        CREDO_VERUM (durum[ZEPHYRUM] > 0.0f && durum[II] > 0.0f);
        CREDO_VERUM (molle[ZEPHYRUM] <= 255.0f);
    }
    valores[TOFUS_COLOR] = (f32)TOFUS_COLOR_CANUS;
    tofus_color(valores, canus);
    tofus_colorem_strati(valores, III, VERUM, durum);
    CREDO_VERUM (memcmp(canus, durum, magnitudo(canus)) == ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "recusationes", _sectio_recusationes, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "determinatio", _sectio_determinatio, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "facies", _sectio_facies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "colores", _sectio_colores, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("tofus_superficies", SECTIONES);
}
