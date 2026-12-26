/* probatio_textura_genita.c - texturae materiae genitae: recusationes,
 * mensurae, determinatio (octeti iidem in omni machina), repetitio
 * sine sutura, relevum secundum altitudinem, et quid quodque
 * parametrum mutet. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "textura_genita.h"
#include <stdio.h>
#include <string.h>

#define LATUS  LXIV

/* digestum trium imaginum petitionis ordinariae, lateris LXIV,
 * seminis VII: idem in Windows, macOS et Linux */
#define DIGESTUM_FIXUM  3510032757u

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_textura_genita",
        (memoriae_index)IV * MXXIV * MXXIV);
}

/* FNV-1a trium imaginum */
interior i32
_digestum (
    constans TexturaGenita* t)
{
    constans Imago* imagines[III];
               i32  h = 2166136261u;
               i32  k;

    imagines[ZEPHYRUM]  = &t->color;
    imagines[I]         = &t->normales;
    imagines[II]        = &t->physica;
    per (k = ZEPHYRUM; k < III; k++)
    {
        memoriae_index n = (memoriae_index)imagines[k]->latitudo
            * imagines[k]->altitudo * IV;
        memoriae_index j;

        per (j = ZEPHYRUM; j < n; j++)
        {
            h ^= imagines[k]->pixela[j];
            h *= 16777619u;
        }
    }
    redde h;
}

/* media canalis, 0 .. 255 */
interior f32
_media (
    constans Imago* imago,
               i32  canalis)
{
    memoriae_index n = (memoriae_index)imago->latitudo
        * imago->altitudo;
    memoriae_index j;
               f32 summa = 0.0f;

    per (j = ZEPHYRUM; j < n; j++)
    {
        summa += (f32)imago->pixela[j * IV + canalis];
    }
    redde summa / (f32)n;
}

interior s32
_pixelum (
    constans Imago* imago,
               i32  x,
               i32  y,
               i32  canalis)
{
    redde (s32)imago->pixela[((memoriae_index)y * imago->latitudo + x)
        * IV + canalis];
}

/* minimum canalis */
interior s32
_minimum (
    constans Imago* imago,
               i32  canalis)
{
    memoriae_index n = (memoriae_index)imago->latitudo
        * imago->altitudo;
    memoriae_index j;
               s32 minimum = CCLV;

    per (j = ZEPHYRUM; j < n; j++)
    {
        si ((s32)imago->pixela[j * IV + canalis] < minimum)
        {
            minimum = (s32)imago->pixela[j * IV + canalis];
        }
    }
    redde minimum;
}

/* pixela ubi viride rubrum superat (lichen) */
interior i32
_viridia (
    constans Imago* imago)
{
    memoriae_index n = (memoriae_index)imago->latitudo
        * imago->altitudo;
    memoriae_index j;
               i32 numerus = ZEPHYRUM;

    per (j = ZEPHYRUM; j < n; j++)
    {
        si (imago->pixela[j * IV + I] > imago->pixela[j * IV])
        {
            numerus++;
        }
    }
    redde numerus;
}

interior s32
_absolutum (
    s32 v)
{
    redde v < ZEPHYRUM ? -v : v;
}

/* summa differentiarum inter columnas (aut ordines) a et b */
interior s32
_differentia (
    constans Imago* imago,
               b32  columnae,
               i32  a,
               i32  b)
{
    s32 summa = ZEPHYRUM;
    i32 k;
    i32 canalis;

    per (k = ZEPHYRUM; k < imago->latitudo; k++)
    {
        per (canalis = ZEPHYRUM; canalis < III; canalis++)
        {
            summa += columnae
                ? _absolutum(_pixelum(imago, a, k, canalis)
                    - _pixelum(imago, b, k, canalis))
                : _absolutum(_pixelum(imago, k, a, canalis)
                    - _pixelum(imago, k, b, canalis));
        }
    }
    redde summa;
}

interior TexturaGenita
_generata (
                     Piscina* piscina,
        TexturaGenitaPetitio* p)
{
    TexturaGenita t;

    memset(&t, ZEPHYRUM, magnitudo(t));
    (vacuum)textura_genita_generare(p, piscina, &t);
    redde t;
}

interior vacuum
_sectio_interfacies (
    CredoContextus* c)
{
                             Piscina* piscina = _piscina();
                TexturaGenitaPetitio  p;
                TexturaGenitaPetitio  q;
                       TexturaGenita  t;
    constans TexturaGenitaParametrum* parametra;
                                 i32  numerus = XCIX;
                                 i32  k;

    (vacuum)c;
    /* genera et parametra */
    CREDO_AEQUALIS_S32 (textura_genita_genus_invenire("lapis"),
        TEXTURA_GENITA_LAPIS);
    CREDO_AEQUALIS_S32 (textura_genita_genus_invenire("lapi"), -I);
    CREDO_AEQUALIS_S32 (textura_genita_genus_invenire(NIHIL), -I);
    CREDO_VERUM (strcmp(textura_genita_titulus(TEXTURA_GENITA_LAPIS),
        "lapis") == ZEPHYRUM);
    CREDO_VERUM (textura_genita_titulus(TEXTURA_GENITA_GENERA)
        == NIHIL);
    CREDO_VERUM (textura_genita_parametra(TEXTURA_GENITA_GENERA,
        &numerus) == NIHIL);
    CREDO_AEQUALIS_I32 (numerus, ZEPHYRUM);
    parametra = textura_genita_parametra(TEXTURA_GENITA_LAPIS,
        &numerus);
    CREDO_NECESSE (parametra != NIHIL);
    CREDO_AEQUALIS_I32 (numerus, TEXTURA_GENITA_PARAMETRA);
    CREDO_VERUM (textura_genita_parametra(TEXTURA_GENITA_LAPIS, NIHIL)
        == parametra);
    CREDO_VERUM (strcmp(parametra[TEXTURA_LAPIS_SCALA].titulus,
        "scala") == ZEPHYRUM);
    CREDO_VERUM (strcmp(parametra[TEXTURA_LAPIS_NITOR].titulus,
        "nitor") == ZEPHYRUM);

    /* ordinaria: valores tabulae, latus CCLVI, semen nullum */
    memset(&p, 0xFF, magnitudo(p));
    textura_genita_ordinaria(TEXTURA_GENITA_LAPIS, &p);
    CREDO_AEQUALIS_I32 (p.genus, TEXTURA_GENITA_LAPIS);
    CREDO_AEQUALIS_I32 (p.latus, CCLVI);
    CREDO_AEQUALIS_I32 (p.semen, ZEPHYRUM);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        CREDO_VERUM (parametra[k].titulus != NIHIL
            && parametra[k].descriptio != NIHIL);
        CREDO_VERUM (parametra[k].initialis >= 0.0f
            && parametra[k].initialis <= 1.0f);
        CREDO_F32_PROXIMUS (p.valores[k], parametra[k].initialis,
            0.00001f);
    }
    /* genus ignotum et NIHIL: nihil fit */
    memset(&q, 0x5A, magnitudo(q));
    textura_genita_ordinaria(TEXTURA_GENITA_GENERA, &q);
    CREDO_AEQUALIS_I32 (q.latus, 0x5A5A5A5Au);
    textura_genita_ordinaria(TEXTURA_GENITA_LAPIS, NIHIL);

    /* recusationes */
    p.latus = LATUS;
    CREDO_VERUM (textura_genita_generare(&p, piscina, &t));
    CREDO_FALSUM (textura_genita_generare(NIHIL, piscina, &t));
    CREDO_FALSUM (textura_genita_generare(&p, NIHIL, &t));
    CREDO_FALSUM (textura_genita_generare(&p, piscina, NIHIL));
    q        = p;
    q.latus  = XLVIII;                      /* non potentia binarii */
    CREDO_FALSUM (textura_genita_generare(&q, piscina, &t));
    q.latus  = TEXTURA_GENITA_LATUS_MINIMUM / II;
    CREDO_FALSUM (textura_genita_generare(&q, piscina, &t));
    q.latus  = TEXTURA_GENITA_LATUS_MAXIMUM * II;
    CREDO_FALSUM (textura_genita_generare(&q, piscina, &t));
    q.latus  = ZEPHYRUM;
    CREDO_FALSUM (textura_genita_generare(&q, piscina, &t));
    q        = p;
    q.genus  = TEXTURA_GENITA_GENERA;
    CREDO_FALSUM (textura_genita_generare(&q, piscina, &t));
    q        = p;
    q.latus  = TEXTURA_GENITA_LATUS_MINIMUM;
    CREDO_VERUM (textura_genita_generare(&q, piscina, &t));
    CREDO_AEQUALIS_I32 (t.color.latitudo,
        TEXTURA_GENITA_LATUS_MINIMUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_imagines (
    CredoContextus* c)
{
                 Piscina* piscina = _piscina();
    TexturaGenitaPetitio  p;
    TexturaGenitaPetitio  q;
           TexturaGenita  t;
           TexturaGenita  iterum;
           TexturaGenita  alia;
                     i32  x;
                     i32  y;
                     i32  digestum;
                     b32  bene = VERUM;

    (vacuum)c;
    textura_genita_ordinaria(TEXTURA_GENITA_LAPIS, &p);
    p.latus  = LATUS;
    p.semen  = VII;
    t        = _generata(piscina, &p);
    CREDO_NECESSE (t.color.pixela != NIHIL);
    CREDO_AEQUALIS_I32 (t.color.latitudo, LATUS);
    CREDO_AEQUALIS_I32 (t.color.altitudo, LATUS);
    CREDO_AEQUALIS_I32 (t.normales.latitudo, LATUS);
    CREDO_AEQUALIS_I32 (t.normales.altitudo, LATUS);
    CREDO_AEQUALIS_I32 (t.physica.latitudo, LATUS);
    CREDO_AEQUALIS_I32 (t.physica.altitudo, LATUS);
    CREDO_VERUM (t.color.pixela != t.normales.pixela
        && t.color.pixela != t.physica.pixela);

    /* determinata; et octeti IIDEM UBIQUE: digestum fixum (ratio
     * integra sola - si hoc in una machina frangitur, ratio fluitans
     * aut ordo incertus irrepsit) */
    iterum = _generata(piscina, &p);
    CREDO_VERUM (_digestum(&t) == _digestum(&iterum));
    digestum = _digestum(&t);
    imprimere("    digestum %u\n", digestum);
    CREDO_AEQUALIS_I32 (digestum, DIGESTUM_FIXUM);
    /* semen aliud, imago alia */
    q        = p;
    q.semen  = VIII;
    alia     = _generata(piscina, &q);
    CREDO_VERUM (_digestum(&alia) != digestum);

    /* opaca omnia; normalis unitaria et ad spectantem; metallum
     * plenum (materia id suo numero multiplicat); asperitas numquam
     * speculum */
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            s32 nx = _pixelum(&t.normales, x, y, ZEPHYRUM) * II - CCLV;
            s32 ny = _pixelum(&t.normales, x, y, I) * II - CCLV;
            s32 n_z = _pixelum(&t.normales, x, y, II) * II - CCLV;
            s32 quadrata = nx * nx + ny * ny + n_z * n_z;

            bene = bene
                && _pixelum(&t.color, x, y, III) == CCLV
                && _pixelum(&t.normales, x, y, III) == CCLV
                && _pixelum(&t.physica, x, y, III) == CCLV
                && _pixelum(&t.physica, x, y, II) == CCLV
                && _pixelum(&t.physica, x, y, I) >= XXXVIII
                && _pixelum(&t.physica, x, y, ZEPHYRUM) >= LXXVI
                && n_z > ZEPHYRUM
                && quadrata > 240 * 240 && quadrata < 270 * 270;
        }
    }
    CREDO_VERUM (bene);
    piscina_destruere(piscina);
}

/* margo dexter sinistro et imus summo continuatur: differentia trans
 * suturam eiusdem ordinis est ac inter columnas vicinas intus */
interior vacuum
_sectio_repetitio (
    CredoContextus* c)
{
                 Piscina* piscina = _piscina();
    TexturaGenitaPetitio  p;
           TexturaGenita  t;
          constans Imago* imagines[III];
                     i32  k;

    (vacuum)c;
    textura_genita_ordinaria(TEXTURA_GENITA_LAPIS, &p);
    p.latus  = CXXVIII;
    p.semen  = III;
    t        = _generata(piscina, &p);
    CREDO_NECESSE (t.color.pixela != NIHIL);
    imagines[ZEPHYRUM]  = &t.color;
    imagines[I]         = &t.normales;
    imagines[II]        = &t.physica;
    per (k = ZEPHYRUM; k < III; k++)
    {
        s32 intus_c  = _differentia(imagines[k], VERUM, LXIII, LXIV)
            + _differentia(imagines[k], VERUM, XXXI, XXXII);
        s32 sutura_c = _differentia(imagines[k], VERUM, ZEPHYRUM,
            CXXVII);
        s32 longe_c  = _differentia(imagines[k], VERUM, ZEPHYRUM,
            LXIV);
        s32 intus_o  = _differentia(imagines[k], FALSUM, LXIII, LXIV)
            + _differentia(imagines[k], FALSUM, XXXI, XXXII);
        s32 sutura_o = _differentia(imagines[k], FALSUM, ZEPHYRUM,
            CXXVII);
        s32 longe_o  = _differentia(imagines[k], FALSUM, ZEPHYRUM,
            LXIV);

        imprimere("    imago %u: columnae intus %d sutura %d longe %d;"
            " ordines intus %d sutura %d longe %d\n", k, intus_c,
            sutura_c, longe_c, intus_o, sutura_o, longe_o);
        /* sutura non maior quam DUO paria vicina intus (ergo vicinis
         * similis); columnae longinquae in colore et tabula physica
         * plus differunt, ergo mensura suturam fractam caperet */
        CREDO_VERUM (sutura_c < intus_c);
        CREDO_VERUM (sutura_o < intus_o);
        si (k != I)
        {
            CREDO_VERUM (longe_c > intus_c);
            CREDO_VERUM (longe_o > intus_o);
        }
    }
    piscina_destruere(piscina);
}

/* relevum altitudinem sequitur. Color cum altitudine clarescit
 * (cava et rimae obscuriores), ergo: ubi claritas dextrorsum
 * crescit normalis SINISTRORSUM inclinat (rubrum minus), et ubi
 * deorsum imaginis crescit normalis SURSUM imaginis (viride maius) */
interior vacuum
_sectio_eminentia (
    CredoContextus* c)
{
                 Piscina* piscina = _piscina();
    TexturaGenitaPetitio  p;
           TexturaGenita  t;
           TexturaGenita  plana;
                     s64  cum_x             = ZEPHYRUM;
                     s64  cum_y             = ZEPHYRUM;
                     s64  inclinatio        = ZEPHYRUM;
                     s64  inclinatio_plana  = ZEPHYRUM;
                     i32  x;
                     i32  y;

    (vacuum)c;
    textura_genita_ordinaria(TEXTURA_GENITA_LAPIS, &p);
    p.latus                             = CXXVIII;
    p.semen                             = V;
    p.valores[TEXTURA_LAPIS_MACULAE]    = 0.0f;
    p.valores[TEXTURA_LAPIS_ASPERITAS]  = 1.0f;
    t                                   = _generata(piscina, &p);
    p.valores[TEXTURA_LAPIS_ASPERITAS]  = 0.0f;
    plana                               = _generata(piscina, &p);
    CREDO_NECESSE (t.color.pixela != NIHIL
        && plana.color.pixela != NIHIL);
    per (y = I; y < CXXVII; y++)
    {
        per (x = I; x < CXXVII; x++)
        {
            s32 dx = _pixelum(&t.color, x + I, y, I)
                - _pixelum(&t.color, x - I, y, I);
            s32 dy = _pixelum(&t.color, x, y + I, I)
                - _pixelum(&t.color, x, y - I, I);
            s32 nx = _pixelum(&t.normales, x, y, ZEPHYRUM) - CXXVIII;
            s32 ny = _pixelum(&t.normales, x, y, I) - CXXVIII;

            cum_x       += (s64)dx * nx;
            cum_y       += (s64)dy * ny;
            inclinatio  += _absolutum(nx) + _absolutum(ny);
            inclinatio_plana
                += _absolutum(_pixelum(&plana.normales, x, y,
                    ZEPHYRUM) - CXXVIII)
                + _absolutum(_pixelum(&plana.normales, x, y, I)
                    - CXXVIII);
        }
    }
    imprimere("    cum_x %ld cum_y %ld inclinatio %ld plana %ld\n",
        (longus)cum_x, (longus)cum_y, (longus)inclinatio,
        (longus)inclinatio_plana);
    CREDO_VERUM (cum_x < -(s64)100000);
    CREDO_VERUM (cum_y > (s64)100000);
    /* asperitas relevum auget; nulla non omnino planum (altitudo
     * minima manet) */
    CREDO_VERUM (inclinatio > inclinatio_plana * II);
    CREDO_VERUM (inclinatio_plana > ZEPHYRUM);
    /* asperitas colorem et tabulam physicam non mutat */
    CREDO_VERUM (memcmp(t.color.pixela, plana.color.pixela,
        (memoriae_index)CXXVIII * CXXVIII * IV) == ZEPHYRUM);
    CREDO_VERUM (memcmp(t.physica.pixela, plana.physica.pixela,
        (memoriae_index)CXXVIII * CXXVIII * IV) == ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_parametra (
    CredoContextus* c)
{
                 Piscina* piscina = _piscina();
    TexturaGenitaPetitio  basis;
    TexturaGenitaPetitio  p;
           TexturaGenita  imum;
           TexturaGenita  summum;
           TexturaGenita  extra;
                     i32  k;

    (vacuum)c;
    textura_genita_ordinaria(TEXTURA_GENITA_LAPIS, &basis);
    basis.latus = LATUS;
    basis.semen = II;
    /* quodque parametrum aliquid mutat */
    per (k = ZEPHYRUM; k < TEXTURA_GENITA_PARAMETRA; k++)
    {
        p             = basis;
        p.valores[k]  = 0.0f;
        imum          = _generata(piscina, &p);
        p.valores[k]  = 1.0f;
        summum        = _generata(piscina, &p);
        CREDO_NECESSE (imum.color.pixela != NIHIL
            && summum.color.pixela != NIHIL);
        si (_digestum(&imum) == _digestum(&summum))
        {
            imprimere("    parametrum %u nihil mutat\n", k);
        }
        CREDO_VERUM (_digestum(&imum) != _digestum(&summum));
        /* extra fines cogitur */
        p.valores[k]  = 7.5f;
        extra         = _generata(piscina, &p);
        CREDO_VERUM (_digestum(&extra) == _digestum(&summum));
        p.valores[k]  = -3.0f;
        extra         = _generata(piscina, &p);
        CREDO_VERUM (_digestum(&extra) == _digestum(&imum));
    }
    /* claritas: color clarior */
    p                                  = basis;
    p.valores[TEXTURA_LAPIS_CLARITAS]  = 0.0f;
    imum                               = _generata(piscina, &p);
    p.valores[TEXTURA_LAPIS_CLARITAS]  = 1.0f;
    summum                             = _generata(piscina, &p);
    CREDO_VERUM (_media(&summum.color, I)
        > _media(&imum.color, I) + 40.0f);
    /* calor: rubrum supra caeruleum; frigidus contra */
    p                                 = basis;
    p.valores[TEXTURA_LAPIS_MACULAE]  = 0.0f;
    p.valores[TEXTURA_LAPIS_CALOR]    = 0.0f;
    imum                              = _generata(piscina, &p);
    p.valores[TEXTURA_LAPIS_CALOR]    = 1.0f;
    summum                            = _generata(piscina, &p);
    CREDO_VERUM (_media(&summum.color, ZEPHYRUM)
        > _media(&summum.color, II) + 15.0f);
    CREDO_VERUM (_media(&imum.color, II)
        > _media(&imum.color, ZEPHYRUM));
    /* nitor: asperitas (viride tabulae physicae) minor */
    p                               = basis;
    p.valores[TEXTURA_LAPIS_NITOR]  = 0.0f;
    imum                            = _generata(piscina, &p);
    p.valores[TEXTURA_LAPIS_NITOR]  = 1.0f;
    summum                          = _generata(piscina, &p);
    CREDO_VERUM (_media(&summum.physica, I)
        < _media(&imum.physica, I) - 30.0f);
    CREDO_VERUM (_media(&imum.physica, I) > 230.0f);
    /* politus numquam speculum: asperitas minima 0.15 */
    imprimere("    asperitas minima %d\n",
        _minimum(&summum.physica, I));
    CREDO_VERUM (_minimum(&summum.physica, I) >= XXXVIII);
    /* rimae: obscuratio maior (rubrum minus) et color obscurior */
    p                               = basis;
    p.valores[TEXTURA_LAPIS_RIMAE]  = 0.0f;
    imum                            = _generata(piscina, &p);
    p.valores[TEXTURA_LAPIS_RIMAE]  = 1.0f;
    summum                          = _generata(piscina, &p);
    CREDO_VERUM (_media(&summum.physica, ZEPHYRUM)
        < _media(&imum.physica, ZEPHYRUM) - 2.0f);
    CREDO_VERUM (_media(&summum.color, I)
        < _media(&imum.color, I));
    /* maculae: viride supra rubrum crescit */
    p                                 = basis;
    p.valores[TEXTURA_LAPIS_MACULAE]  = 0.0f;
    imum                              = _generata(piscina, &p);
    p.valores[TEXTURA_LAPIS_MACULAE]  = 1.0f;
    summum                            = _generata(piscina, &p);
    /* maculae nullae: nullum pixelum viride; plenae: multa */
    imprimere("    viridia %u et %u\n", _viridia(&imum.color),
        _viridia(&summum.color));
    CREDO_AEQUALIS_I32 (_viridia(&imum.color), ZEPHYRUM);
    CREDO_VERUM (_viridia(&summum.color) > CC);
    CREDO_VERUM (_media(&summum.color, I)
            - _media(&summum.color, ZEPHYRUM)
        > _media(&imum.color, I) - _media(&imum.color, ZEPHYRUM)
            + 3.0f);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "interfacies", _sectio_interfacies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "imagines", _sectio_imagines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "repetitio", _sectio_repetitio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "relevum", _sectio_eminentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "parametra", _sectio_parametra, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("textura_genita", SECTIONES);
}
