/* probatio_imago_orientatio.c - octo orientationes EXIF (imago_
 * photographica T3, spec III, VI.2)
 *
 * SINGULAE: imago 5x3 pixelis distinctis; pro quaque orientatione
 * tabula exspectata MANU scripta ex definitione EXIF (ubi versus 0 et
 * columna 0 iacent), non ex bibliotheca.
 *
 * COMPOSITIO: oraculum independens - matrices integrae 2x2 in
 * coordinatis centratis duplicatis (2x - (L - 1), 2y - (A - 1)), ut
 * centrum integrum maneat etiam latere pari. orientatio o mittit
 * pixelum fontis p ad q = M[o] p. Composita 'a deinde b' = M[b] M[a];
 * eius index in probatione quaeritur, et imago per eandem regulam ab
 * oraculo construitur.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "imago_typus.h"
#include "imago_orientatio.h"
#include <string.h>

/* M[o] = { a, b, c, d } : qx = a px + b py, qy = c px + d py */
hic_manens constans s32 MATRICES[IX][IV] = {
    {  I,  0,  0,  I },  /* 0: extra, ut I */
    {  I,  0,  0,  I },  /* I    identitas */
    { -I,  0,  0,  I },  /* II   speculum horizontale */
    { -I,  0,  0, -I },  /* III  CLXXX */
    {  I,  0,  0, -I },  /* IV   speculum verticale */
    {  0,  I,  I,  0 },  /* V    transpositio */
    {  0, -I,  I,  0 },  /* VI   XC dextrorsum */
    {  0, -I, -I,  0 },  /* VII  transversio */
    {  0,  I, -I,  0 }   /* VIII XC sinistrorsum */
};

/* pixelum k: quattuor canales distincti, ut permutatio canalium
 * appareat */
interior vacuum
_pixelum_ponere (
     i8* p,
    i32  k)
{
    p[0]    = (i8)k;
    p[I]    = (i8)(LXIV + k);
    p[II]   = (i8)(CXXVIII + k);
    p[III]  = (i8)(CCLV - k);
}

interior Imago
_imaginem_facere (
        i32  latitudo,
        i32  altitudo,
    Piscina* piscina)
{
    Imago im;
      i32 k;

    im.latitudo = latitudo;
    im.altitudo = altitudo;
    im.pixela = (i8*)piscina_allocare(piscina,
        (memoriae_index)(latitudo * altitudo * IV + I));
    per (k = 0; k < latitudo * altitudo; k++)
    {
        _pixelum_ponere(im.pixela + k * IV, k);
    }
    redde im;
}

/* oraculum: per matrices, independens a bibliotheca */
interior Imago
_referentia (
    constans Imago* fons,
               i32  orientatio,
           Piscina* piscina)
{
    constans s32* m;
           Imago  ex;
             s32  px;
             s32  py;
             s32  qx;
             s32  qy;
             i32  x;
             i32  y;
             i32  dx;
             i32  dy;

    m = MATRICES[orientatio <= VIII ? orientatio : 0];
    si (m[0] == 0)
    {
        ex.latitudo = fons->altitudo;
        ex.altitudo = fons->latitudo;
    }
    alioquin
    {
        ex.latitudo = fons->latitudo;
        ex.altitudo = fons->altitudo;
    }
    ex.pixela = (i8*)piscina_allocare(piscina,
        (memoriae_index)(ex.latitudo * ex.altitudo * IV + I));
    per (y = 0; y < fons->altitudo; y++)
    {
        per (x = 0; x < fons->latitudo; x++)
        {
            px = (s32)(II * x) - (s32)(fons->latitudo - I);
            py = (s32)(II * y) - (s32)(fons->altitudo - I);
            qx = m[0] * px + m[I] * py;
            qy = m[II] * px + m[III] * py;
            dx = (i32)(qx + (s32)(ex.latitudo - I)) / II;
            dy = (i32)(qy + (s32)(ex.altitudo - I)) / II;
            memcpy(ex.pixela + (dy * ex.latitudo + dx) * IV,
                fons->pixela + (y * fons->latitudo + x) * IV,
                (size_t)IV);
        }
    }
    redde ex;
}

interior i32
_compositam_quaerere (
    i32 prima,
    i32 secunda)
{
    constans s32* a;
    constans s32* b;
             s32  r[IV];
             i32  o;

    a       = MATRICES[prima];
    b       = MATRICES[secunda];
    r[0]    = b[0] * a[0] + b[I] * a[II];
    r[I]    = b[0] * a[I] + b[I] * a[III];
    r[II]   = b[II] * a[0] + b[III] * a[II];
    r[III]  = b[II] * a[I] + b[III] * a[III];
    per (o = I; o <= VIII; o++)
    {
        si (memcmp(r, MATRICES[o], magnitudo(r)) == 0)
        {
            redde o;
        }
    }
    redde 0;
}

interior vacuum
_aequales (
    constans Imago* a,
    constans Imago* b)
{
    CREDO_AEQUALIS_I32(a->latitudo, b->latitudo);
    CREDO_AEQUALIS_I32(a->altitudo, b->altitudo);
    si (   a->latitudo == b->latitudo && a->altitudo == b->altitudo
        && a->latitudo * a->altitudo > 0)
    {
        CREDO_OCTETI_AEQUALES(a->pixela, b->pixela,
            a->latitudo * a->altitudo * IV);
    }
}


/* ==================================================
 * Singulae: tabulae manu scriptae
 * ================================================== */

/* fons 5x3:
 *    0  1  2  3  4
 *    5  6  7  8  9
 *   10 11 12 13 14
 */
hic_manens constans i32 EXSPECTATA[IX][XV] = {
    { 0 },
    /* I */
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 },
    /* II speculum horizontale */
    { 4, 3, 2, 1, 0, 9, 8, 7, 6, 5, 14, 13, 12, 11, 10 },
    /* III CLXXX */
    { 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0 },
    /* IV speculum verticale */
    { 10, 11, 12, 13, 14, 5, 6, 7, 8, 9, 0, 1, 2, 3, 4 },
    /* V transpositio, 3x5: versus = columna fontis */
    { 0, 5, 10, 1, 6, 11, 2, 7, 12, 3, 8, 13, 4, 9, 14 },
    /* VI XC dextrorsum, 3x5: columna sinistra ab imo sursum fit
     * versus summus; angulus sinister summus fit dexter summus */
    { 10, 5, 0, 11, 6, 1, 12, 7, 2, 13, 8, 3, 14, 9, 4 },
    /* VII transversio, 3x5 */
    { 14, 9, 4, 13, 8, 3, 12, 7, 2, 11, 6, 1, 10, 5, 0 },
    /* VIII XC sinistrorsum, 3x5: columna dextra fit versus summus */
    { 4, 9, 14, 3, 8, 13, 2, 7, 12, 1, 6, 11, 0, 5, 10 }
};

interior vacuum
_singulae_probare (
    CredoContextus* c)
{
    Imago fons;
    Imago ex;
    Imago exspectata;
       i8 servata[XV * IV];
      i32 o;
      i32 k;

    fons = _imaginem_facere(V, III, c->piscina);
    memcpy(servata, fons.pixela, magnitudo(servata));
    exspectata.pixela = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)(XV * IV));
    per (o = I; o <= VIII; o++)
    {
        CREDO_GRADUS(o == I ? "I" : o == II ? "II" : o == III ? "III"
            : o == IV ? "IV" : o == V ? "V" : o == VI ? "VI"
            : o == VII ? "VII" : "VIII");
        exspectata.latitudo = o >= V ? III : V;
        exspectata.altitudo = o >= V ? V : III;
        per (k = 0; k < XV; k++)
        {
            _pixelum_ponere(exspectata.pixela + k * IV,
                EXSPECTATA[o][k]);
        }
        ex = imago_orientare(&fons, o, c->piscina);
        _aequales(&ex, &exspectata);
        CREDO_INAEQUALITAS_PTR(ex.pixela, fons.pixela);
        /* oraculum matricum cum tabula manu scripta consentit */
        ex = _referentia(&fons, o, c->piscina);
        _aequales(&ex, &exspectata);
    }

    CREDO_GRADUS("extra I..VIII ut I");
    ex = imago_orientare(&fons, 0, c->piscina);
    _aequales(&ex, &fons);
    CREDO_INAEQUALITAS_PTR(ex.pixela, fons.pixela);
    ex = imago_orientare(&fons, IX, c->piscina);
    _aequales(&ex, &fons);

    CREDO_GRADUS("fons intactus");
    CREDO_OCTETI_AEQUALES(fons.pixela, servata, magnitudo(servata));
}


/* ==================================================
 * Compositio: LXIV paria contra oraculum matricum
 * ================================================== */

interior vacuum
_compositio_in (
    CredoContextus* c,
               i32  latitudo,
               i32  altitudo)
{
    Imago fons;
    Imago media;
    Imago bis;
    Imago semel;
    Imago oraculi;
      i32 a;
      i32 b;
      i32 composita;

    fons = _imaginem_facere(latitudo, altitudo, c->piscina);
    per (a = I; a <= VIII; a++)
    {
        per (b = I; b <= VIII; b++)
        {
            composita = _compositam_quaerere(a, b);
            CREDO_AEQUALIS_I32(
                imago_orientationes_componere(a, b), composita);
            media  = imago_orientare(&fons, a, c->piscina);
            bis    = imago_orientare(&media, b, c->piscina);
            semel = imago_orientare(&fons,
                imago_orientationes_componere(a, b), c->piscina);
            _aequales(&bis, &semel);
            oraculi = _referentia(&fons, composita, c->piscina);
            _aequales(&semel, &oraculi);
        }
    }
}

interior vacuum
_compositio_probare (
    CredoContextus* c)
{
    i32 o;

    CREDO_GRADUS("5x3");
    _compositio_in(c, V, III);
    CREDO_GRADUS("4x6 (latera paria)");
    _compositio_in(c, IV, VI);

    CREDO_GRADUS("extra I..VIII ut I");
    per (o = I; o <= VIII; o++)
    {
        CREDO_AEQUALIS_I32(imago_orientationes_componere(0, o), o);
        CREDO_AEQUALIS_I32(imago_orientationes_componere(o, IX), o);
    }
}


/* ==================================================
 * Extrema (Review Focus 4): versus et columnae unius pixeli
 * ================================================== */

interior vacuum
_extrema_in (
    CredoContextus* c,
               i32  latitudo,
               i32  altitudo)
{
    Imago fons;
    Imago ex;
    Imago oraculi;
      i32 o;

    fons = _imaginem_facere(latitudo, altitudo, c->piscina);
    per (o = I; o <= VIII; o++)
    {
        ex       = imago_orientare(&fons, o, c->piscina);
        oraculi  = _referentia(&fons, o, c->piscina);
        _aequales(&ex, &oraculi);
    }
}

interior vacuum
_extrema_probare (
    CredoContextus* c)
{
    Imago vacua;
    Imago ex;

    CREDO_GRADUS("1x1");
    _extrema_in(c, I, I);
    CREDO_GRADUS("1x7");
    _extrema_in(c, I, VII);
    CREDO_GRADUS("7x1");
    _extrema_in(c, VII, I);

    CREDO_GRADUS("vacua 0x0");
    vacua.pixela    = NIHIL;
    vacua.latitudo  = 0;
    vacua.altitudo  = 0;
    ex              = imago_orientare(&vacua, VI, c->piscina);
    CREDO_AEQUALIS_I32(ex.latitudo * ex.altitudo, 0);
}


hic_manens constans CredoSectio SECTIONES[] = {
    { "singulae", _singulae_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "compositio", _compositio_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "extrema", _extrema_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_orientatio", SECTIONES);
}
