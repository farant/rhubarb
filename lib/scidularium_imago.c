/* scidularium_imago.c - vide scidularium_imago.h */

#include "scidularium_imago.h"
#include "chorda.h"
#include "dictum.h"
#include "filum.h"
#include "imago_deminutio.h"
#include <string.h>

/* mensurae in partibus M XXIV latitudinis */
#define MODULUS            1024
#define MARGO              42
#define PICTURAE_LATITUDO  940
#define PICTURAE_ALTITUDO  1253
#define TAENIA_MEDIA       1416
#define GLYPHARUM_LOCI     1024
#define GLYPHARUM_OCTETI   (IV * M * M)

/* mensura @m partium pro imagine huius latitudinis */
interior i32
_pars (
    i32 latitudo,
    i32 m)
{
    redde (latitudo * m + MODULUS / II) / MODULUS;
}

interior b32
_fontem_legere (
                Fusura* f,
    constans character* via,
               Piscina* piscina)
{
    chorda octeti = filum_legere_totum(via, piscina);

    redde octeti.mensura > ZEPHYRUM
        && fusura_aperire(f, octeti.datum, octeti.mensura, ZEPHYRUM)
            == FUSURA_BONA;
}

b32
scidularii_typos_aperire (
       ScidulariumTypi* typi,
    constans character* via_linguae,
    constans character* via_anglicae,
               Piscina* piscina)
{
    memset(typi, ZEPHYRUM, magnitudo(*typi));
    redde _fontem_legere(&typi->lingua, via_linguae, piscina)
        && _fontem_legere(&typi->anglica, via_anglicae, piscina)
        && glyphotheca_initiare(&typi->glyphae, piscina, GLYPHARUM_LOCI,
            GLYPHARUM_OCTETI);
}

vacuum
scidularii_typos_claudere (
    ScidulariumTypi* typi)
{
    glyphotheca_destruere(&typi->glyphae);
}


/* ==================================================
 * Charta et litterae
 * ================================================== */

interior i32
_fors (
    i32 x,
    i32 y)
{
    i32 h = x * 374761393u + y * 668265263u;

    h  = (h ^ (h >> XIII)) * 1274126177u;
    redde (h ^ (h >> XVI)) & 0xFFu;
}

interior i8
_octetus (
    f32 x)
{
    redde (i8)(x < 0.0f ? 0.0f : x > 255.0f ? 255.0f : x + 0.5f);
}

/* charta tota, @vis claritatis, cum grano levi */
interior vacuum
_chartam_implere (
    constans f32* color,
             f32  vis,
             i32  latitudo,
             i32  altitudo,
              i8* pixela)
{
    i32 x;
    i32 y;
    i32 c;

    per (y = ZEPHYRUM; y < altitudo; y++)
    {
        per (x = ZEPHYRUM; x < latitudo; x++)
        {
             i8* p = pixela + ((memoriae_index)y * latitudo + x) * IV;
            f32  g = ((f32)_fors(x, y) + (f32)_fors(x / III,
                y + 9000u)) * (1.0f / 510.0f) - 0.5f;

            per (c = ZEPHYRUM; c < III; c++)
            {
                p[c] = _octetus((color[c] * vis + g * 0.022f)
                    * 255.0f);
            }
            p[III] = CCLV;
        }
    }
}

/* rectangulum vacuum crassitudinis @c; @aurum: lamina fit */
interior vacuum
_lineam_rectanguli (
             i8* pixela,
            i32  latitudo,
            i32  altitudo,
            i32  margo,
            i32  crassitudo,
   constans i32* color,
            b32  aurum)
{
    i32 x;
    i32 y;
    i32 c;

    per (y = margo; y < altitudo - margo; y++)
    {
        per (x = margo; x < latitudo - margo; x++)
        {
            i8* p = pixela + ((memoriae_index)y * latitudo + x) * IV;

            si (   x >= margo + crassitudo && y >= margo + crassitudo
                && x + margo + crassitudo < latitudo
                && y + margo + crassitudo < altitudo)
            {
                perge;
            }
            per (c = ZEPHYRUM; c < III; c++)
            {
                p[c] = (i8)((*color >> (XVI - c * VIII)) & 0xFFu);
            }
            p[III] = aurum ? ZEPHYRUM : CCLV;
        }
    }
}

nomen structura {
    ScidulariumTypi* typi;
                 i8* pixela;
                i32  latitudo;
                i32  altitudo;
            Piscina* officina;
} Tabella;

/* Textus medius in x, a @summo (aut medius circa @summum si @medius).
 * Nimis latus aut altus: minuitur. Redde altitudinem; 0: defectus aut
 * textus vacuus */
interior i32
_scribere (
      constans Tabella* t,
       constans Fusura* fons,
    constans character* textus,
                   i32  pixela,
                   i32  latitudo_maxima,
                   s32  summus,
                   b32  medius,
                   i32  color,
                   b32  aurum)
{
    DictumForma  f;
         Dictum  d;
            i32  colores[DICTUM_GENERUM];
             i8* alba;
            i32  latitudo;
            i32  altitudo;
            s32  x0;
            s32  y0;
            i32  x;
            i32  y;
            i32  k;
            i32  margo;

    si (!textus[ZEPHYRUM])
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < XII; k++)
    {
        memset(&f, ZEPHYRUM, magnitudo(f));
        f.fons              = fons;
        f.fons_glossae      = &t->typi->anglica;
        f.pixela            = pixela;
        f.pixela_lectionis  = pixela * III / VII;
        f.pixela_glossae    = I;
        f.pixela_soni       = I;
        /* medius: linea una; aliter in lineas frangitur */
        f.latitudo          = medius ? 16384u : latitudo_maxima;
        si (!strchr(textus, '|'))
        {
            f.pixela_lectionis = I;
        }
        si (!dictum_componere(&d, chorda_ex_literis(textus,
            t->officina), NIHIL, ZEPHYRUM, &f, t->officina))
        {
            redde ZEPHYRUM;
        }
        si (d.latitudo <= latitudo_maxima || pixela < XII)
        {
            frange;
        }
        pixela = pixela * IX / X;
    }
    margo     = pixela / III + II;
    latitudo  = d.latitudo + margo * II;
    altitudo  = d.altitudo + margo * II;
    alba      = (i8*)piscina_conari_allocare(t->officina,
        (memoriae_index)latitudo * altitudo * IV);
    si (!alba)
    {
        redde ZEPHYRUM;
    }
    memset(alba, ZEPHYRUM, (memoriae_index)latitudo * altitudo * IV);
    per (k = ZEPHYRUM; k < DICTUM_GENERUM; k++)
    {
        colores[k] = 0xFFFFFFu;
    }
    dictum_pingere(&d, &t->typi->glyphae, alba, latitudo, altitudo,
        (s32)margo, (s32)margo, colores, d.nudus.mensura);
    x0 = ((s32)t->latitudo - (s32)latitudo) / II;
    y0 = medius ? summus - (s32)altitudo / II : summus - (s32)margo;
    per (y = ZEPHYRUM; y < altitudo; y++)
    {
        s32 ty = y0 + (s32)y;

        si (ty < ZEPHYRUM || ty >= (s32)t->altitudo)
        {
            perge;
        }
        per (x = ZEPHYRUM; x < latitudo; x++)
        {
            s32 tx = x0 + (s32)x;
            i32 a  = alba[((memoriae_index)y * latitudo + x) * IV
                + III];
             i8* p;

            si (   a == ZEPHYRUM || tx < ZEPHYRUM || tx
                >= (s32)t->latitudo)
            {
                perge;
            }
            p = t->pixela + ((memoriae_index)ty * t->latitudo
                + (memoriae_index)tx) * IV;
            per (k = ZEPHYRUM; k < III; k++)
            {
                i32 c = (color >> (XVI - k * VIII)) & 0xFFu;

                p[k] = (i8)((c * a + p[k] * (CCLV - a) + CXXVII)
                    / CCLV);
            }
            si (aurum)
            {
                p[III] = (i8)((p[III] * (CCLV - a) + CXXVII) / CCLV);
            }
        }
    }
    redde d.altitudo;
}


/* ==================================================
 * Frons
 * ================================================== */

/* pars media forma data: margines aequaliter desecantur, ne pictura
 * comprimatur. Memoria deficiente pictura integra */
interior Imago
_desecare (
    constans Imago* fons,
               i32  latitudo,
               i32  altitudo,
           Piscina* officina)
{
    Imago i = *fons;
      i32 x0;
      i32 y0;
      i32 y;

    si (   !fons->pixela || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || fons->latitudo == ZEPHYRUM || fons->altitudo == ZEPHYRUM)
    {
        redde i;
    }
    si ((i64)fons->latitudo * altitudo > (i64)fons->altitudo * latitudo)
    {
        i.latitudo = (i32)((i64)fons->altitudo * latitudo / altitudo);
    }
    alioquin
    {
        i.altitudo = (i32)((i64)fons->latitudo * altitudo / latitudo);
    }
    si (   i.latitudo == ZEPHYRUM || i.altitudo == ZEPHYRUM
        || (i.latitudo == fons->latitudo && i.altitudo
               == fons->altitudo))
    {
        redde *fons;
    }
    i.pixela = (i8*)piscina_conari_allocare(officina,
        (memoriae_index)i.latitudo * i.altitudo * IV);
    si (!i.pixela)
    {
        redde *fons;
    }
    x0 = (fons->latitudo - i.latitudo) / II;
    y0 = (fons->altitudo - i.altitudo) / II;
    per (y = ZEPHYRUM; y < i.altitudo; y++)
    {
        memcpy(i.pixela + (memoriae_index)y * i.latitudo * IV,
            fons->pixela + ((memoriae_index)(y0 + y) * fons->latitudo
                + x0) * IV, (memoriae_index)i.latitudo * IV);
    }
    redde i;
}

/* ad mensuram datam: maior minuitur; minor (raro) proximis pixelis
 * augetur. pixela NIHIL si memoria deest */
interior Imago
_aptare (
    constans Imago* fons,
               i32  latitudo,
               i32  altitudo,
           Piscina* officina)
{
    Imago i;
      i32 x;
      i32 y;

    si (   fons->pixela && fons->latitudo == latitudo
        && fons->altitudo == altitudo)
    {
        redde *fons;             /* iam aptata, saepe in operario */
    }
    si (fons->latitudo >= latitudo && fons->altitudo >= altitudo)
    {
        redde imago_deminuere(fons, latitudo, altitudo, officina);
    }
    memset(&i, ZEPHYRUM, magnitudo(i));
    si (   !fons->pixela || fons->latitudo == ZEPHYRUM || fons->altitudo
        == ZEPHYRUM)
    {
        redde i;
    }
    i.latitudo = latitudo;
    i.altitudo = altitudo;
    i.pixela    = (i8*)piscina_conari_allocare(officina,
        (memoriae_index)latitudo * altitudo * IV);
    per (y = ZEPHYRUM; i.pixela && y < altitudo; y++)
    {
        constans i8* versus = fons->pixela + (memoriae_index)(y
            * fons->altitudo / altitudo) * fons->latitudo * IV;

        per (x = ZEPHYRUM; x < latitudo; x++)
        {
            memcpy(i.pixela + ((memoriae_index)y * latitudo + x) * IV,
                versus + x * fons->latitudo / latitudo * IV, IV);
        }
    }
    redde i;
}

Imago
scidulae_picturam_aptare (
    constans Imago* pictura,
               i32  latitudo,
           Piscina* piscina)
{
      i32 l      = latitudo - _pars(latitudo, MARGO) * II;
      i32 a      = _pars(latitudo, PICTURAE_ALTITUDO);
    Imago media  = _desecare(pictura, l, a, piscina);

    redde _aptare(&media, l, a, piscina);
}

Imago
scidulae_umbram_aptare (
    constans Imago* umbra,
               i32  latitudo,
           Piscina* piscina)
{
    i32 l = latitudo * IV / V;

    redde _aptare(umbra, l, l * IV / III, piscina);
}

/* pictura in rectangulum, coloribus suis */
interior b32
_picturam_ponere (
    constans Tabella* t,
      constans Imago* pictura,
                 i32  x0,
                 i32  y0,
                 i32  latitudo,
                 i32  altitudo)
{
    Imago media  = _desecare(pictura, latitudo, altitudo, t->officina);
    Imago i      = _aptare(&media, latitudo, altitudo, t->officina);
      i32 x;
      i32 y;

    si (!i.pixela)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < altitudo; y++)
    {
        i8* meta = t->pixela + ((memoriae_index)(y0 + y) * t->latitudo
            + x0) * IV;
        constans i8* fons = i.pixela + (memoriae_index)y * latitudo
            * IV;

        per (x = ZEPHYRUM; x < latitudo; x++)
        {
            memcpy(meta + x * IV, fons + x * IV, III);
            meta[x * IV + III] = CCLV;
        }
    }
    redde VERUM;
}

b32
scidulae_frontem_componere (
              ScidulariumTypi* typi,
    constans ScidulariumIndex* index,
             constans Scidula* scidula,
               constans Imago* pictura,
                          i32  latitudo,
                           i8* pixela,
                      Piscina* officina)
{
    hic_manens constans i32 LINEA = 0x8A7A62u;
    hic_manens constans i32 AURUM = 0xB08A3Cu;
                    Tabella t;
                        i32 altitudo  = latitudo * III / II;
                        i32 margo     = _pars(latitudo, MARGO);
                        b32 iaponica = strchr(scidula->scriptura, '|')
                            != NIHIL;

    t.typi      = typi;
    t.pixela    = pixela;
    t.latitudo  = latitudo;
    t.altitudo  = altitudo;
    t.officina  = officina;
    _chartam_implere(index->charta, 1.0f, latitudo, altitudo, pixela);
    si (scidula->lamina)
    {
        _lineam_rectanguli(pixela, latitudo, altitudo,
            _pars(latitudo, XIV), _pars(latitudo, XVI), &AURUM, VERUM);
    }
    si (   !pictura || !_picturam_ponere(&t, pictura, margo, margo,
        latitudo - margo * II, _pars(latitudo, PICTURAE_ALTITUDO)))
    {
        /* charta pro pictura: linea sola locum monstrat */
        _lineam_rectanguli(pixela, latitudo, _pars(latitudo,
            PICTURAE_ALTITUDO + MARGO * II), margo, _pars(latitudo, IV),
            &LINEA, FALSUM);
    }
    redde _scribere(&t, &typi->lingua, scidula->scriptura,
        _pars(latitudo, iaponica ? 144u : 156u), _pars(latitudo, 900u),
        (s32)_pars(latitudo, TAENIA_MEDIA), VERUM, 0x2A211Au, FALSUM)
            > ZEPHYRUM;
}


/* ==================================================
 * Tergum
 * ================================================== */

b32
scidulae_tergum_componere (
              ScidulariumTypi* typi,
    constans ScidulariumIndex* index,
             constans Scidula* scidula,
                          i32  latitudo,
                           i8* pixela,
                      Piscina* officina)
{
    Tabella t;
        i32 altitudo  = latitudo * III / II;
        i32 linea     = 0xA89878u;
        i32 a;
        s32 y;
        s32 spatium  = (s32)_pars(latitudo, 26u);

    t.typi      = typi;
    t.pixela    = pixela;
    t.latitudo  = latitudo;
    t.altitudo  = altitudo;
    t.officina  = officina;
    _chartam_implere(index->charta, 0.975f, latitudo, altitudo, pixela);
    _lineam_rectanguli(pixela, latitudo, altitudo, _pars(latitudo,
        XLII), _pars(latitudo, V), &linea, FALSUM);
    _lineam_rectanguli(pixela, latitudo, altitudo, _pars(latitudo,
        LVI), _pars(latitudo, II), &linea, FALSUM);
    y  = (s32)_pars(latitudo, 190u);
    a  = _scribere(&t, &typi->lingua, scidula->scriptura,
        _pars(latitudo, 112u), _pars(latitudo, 820u), y, FALSUM,
        0x2A211Au, FALSUM);
    si (a == ZEPHYRUM)
    {
        redde FALSUM;
    }
    y += (s32)a + spatium;
    a  = _scribere(&t, &typi->lingua, scidula->forma,
        _pars(latitudo, LX), _pars(latitudo, 840u), y, FALSUM,
        0x6A5A44u, FALSUM);
    y += (s32)a;
    a  = _scribere(&t, &typi->anglica, scidula->lectio,
        _pars(latitudo, LX), _pars(latitudo, 840u), y, FALSUM,
        0x6A5A44u, FALSUM);
    y += (s32)a + spatium * II;
    a  = _scribere(&t, &typi->anglica, scidula->sensus,
        _pars(latitudo, 104u), _pars(latitudo, 840u), y, FALSUM,
        0x7A2A1Cu, FALSUM);
    y += (s32)a;
    si (scidula->dictum[ZEPHYRUM])
    {
        s32 initium = (s32)_pars(latitudo, 900u);

        y  = y + spatium * III > initium ? y + spatium * III : initium;
        a  = _scribere(&t, &typi->lingua, scidula->dictum,
            _pars(latitudo, LXII), _pars(latitudo, 800u), y, FALSUM,
            0x2A211Au, FALSUM);
        y += (s32)a + spatium;
        a  = _scribere(&t, &typi->anglica, scidula->dicti_sensus,
            _pars(latitudo, XLVI), _pars(latitudo, 780u), y, FALSUM,
            0x5A4C3Cu, FALSUM);
        y += (s32)a + spatium;
        (vacuum)_scribere(&t, &typi->anglica, scidula->dicti_quis,
            _pars(latitudo, XXXVIII), _pars(latitudo, 780u), y, FALSUM,
            0x8A7A62u, FALSUM);
    }
    redde VERUM;
}


/* ==================================================
 * Loculus vacuus et titulus
 * ================================================== */

b32
scidulae_vacuam_componere (
    constans ScidulariumIndex* index,
               constans Imago* umbra,
                          i32  latitudo,
                           i8* pixela,
                      Piscina* officina)
{
    /* cinis tepidus: nec scidula nec foramen */
    hic_manens constans f32 CINIS[III]  = { 0.655f, 0.630f, 0.590f };
                        i32 altitudo    = latitudo * III / II;
                        i32 lu          = latitudo * IV / V;
                        i32 au          = lu * IV / III;
                      Imago i;
                        i32 x;
                        i32 y;
                        i32 c;

    (vacuum)index;
    _chartam_implere(CINIS, 1.0f, latitudo, altitudo, pixela);
    si (!umbra)
    {
        redde VERUM;
    }
    i = _aptare(umbra, lu, au, officina);
    si (!i.pixela)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < au; y++)
    {
        per (x = ZEPHYRUM; x < lu; x++)
        {
            constans i8* f = i.pixela + ((memoriae_index)y * lu + x)
                * IV;
            i8* p = pixela + ((memoriae_index)(y + (altitudo - au)
                / II) * latitudo + x + (latitudo - lu) / II) * IV;
            /* nigrum umbrae clarius cinere apparet */
            i32 vis = (CCLV - f[I]) * LXXII / CCLV;

            per (c = ZEPHYRUM; c < III; c++)
            {
                p[c] = (i8)(p[c] + vis > CCLV ? CCLV : p[c] + vis);
            }
        }
    }
    redde VERUM;
}

b32
scidularii_titulum_componere (
       ScidulariumTypi* typi,
    constans character* textus,
                   i32  latitudo,
                   i32  altitudo,
                    i8* pixela,
               Piscina* officina)
{
           Tabella t;
    memoriae_index k;
    memoriae_index n = (memoriae_index)latitudo * altitudo;

    t.typi      = typi;
    t.pixela    = pixela;
    t.latitudo  = latitudo;
    t.altitudo  = altitudo;
    t.officina  = officina;
    memset(pixela, 0xFF, n * IV);
    si (_scribere(&t, &typi->lingua, textus, altitudo / II,
        latitudo * IX / X, (s32)(altitudo / II), VERUM, 0xFFFFFFu,
        VERUM) == ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* aurum (alpha 0) in perspicuitatem vertitur */
    per (k = ZEPHYRUM; k < n; k++)
    {
        pixela[k * IV + III] = (i8)(CCLV - pixela[k * IV + III]);
    }
    redde VERUM;
}

s32
scidularii_runa_deest (
        constans Fusura* fons,
     constans character* textus)
{
    constans i8* q      = (constans i8*)textus;
            b32  in_id  = FALSUM;

    dum (*q)
    {
        i32 runa;
        i32 sequentes;

        sequentes = *q < 0x80u ? ZEPHYRUM : *q < 0xE0u ? I
            : *q < 0xF0u ? II : III;
        runa = sequentes == ZEPHYRUM ? (i32)*q
            : (i32)*q & (0x3Fu >> sequentes);
        q++;
        per (; sequentes > ZEPHYRUM && *q; sequentes--, q++)
        {
            runa = runa << VI | ((i32)*q & 0x3Fu);
        }
        /* [id|scriptura|lectio]: id non scribitur */
        si (runa == '[')
        {
            in_id = VERUM;
        }
        alioquin si (runa == '|')
        {
            in_id = FALSUM;
        }
        alioquin si (   !in_id && runa != ']' && runa != ' '
                     && fusura_glypha(fons, (s32)runa) == ZEPHYRUM)
        {
            redde (s32)runa;
        }
    }
    redde ZEPHYRUM;
}
