/* probatio_imago_deminutio.c - deminutor areae per fascias (imago_
 * photographica T4, spec D4, VI.2)
 *
 * ORACULUM: pro quoque pixelo destinationis omnes pixela fontis
 * percurruntur; superpositio rectangulorum [i*w, (i+1)*w) x [r*h,
 * (r+1)*h) cum [j*W, (j+1)*W) x [k*H, (k+1)*H) per max/min
 * intervallorum, sine tabula columnarum bibliothecae. Rotundatio ut
 * regula capitis: round(n/d) = (2n + d) / (2d).
 *
 * COMMUTATIO (D4): deminuere(orientare(I, o)) ==
 * orientare(deminuere(I), o) octetim pro omni o. Vicinum rubrum:
 * IMAGO_SCALA_AREA eodem modo ad 252x189 -> 200x150 (proportio
 * iPhone) deficit.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "sors.h"
#include "imago_typus.h"
#include "imago_forma.h"
#include "imago_opus.h"
#include "imago_orientatio.h"
#include "imago_deminutio.h"
#include <string.h>

#define SEMEN 0x1D3A5

interior Imago
_imaginem_fortuitam (
        i32  latitudo,
        i32  altitudo,
        i64  semen,
    Piscina* piscina)
{
    Imago  im;
     Sors  s;
      i32  k;
      i32  genus;
       i8* p;

    sors_seminare(&s, semen, ZEPHYRUM);
    im.latitudo = latitudo;
    im.altitudo = altitudo;
    im.pixela = (i8*)piscina_allocare(piscina,
        (memoriae_index)(latitudo * altitudo * IV));
    per (k = 0; k < latitudo * altitudo; k++)
    {
        p      = im.pixela + k * IV;
        p[0]   = (i8)sors_intra(&s, CCLVI);
        p[I]   = (i8)sors_intra(&s, CCLVI);
        p[II]  = (i8)sors_intra(&s, CCLVI);
        /* alpha: 0, plena, aut quaevis */
        genus = sors_intra(&s, IV);
        p[III] = genus == 0 ? (i8)0 : genus == I ? (i8)CCLV
            : (i8)sors_intra(&s, CCLVI);
    }
    redde im;
}

interior i64
_superpositio (
    i64 a0,
    i64 a1,
    i64 b0,
    i64 b1)
{
    i64 imum;
    i64 summum;

    imum    = a0 > b0 ? a0 : b0;
    summum  = a1 < b1 ? a1 : b1;
    redde summum > imum ? summum - imum : 0;
}

interior i64
_rotundare (
    i64 n,
    i64 d)
{
    redde (II * n + d) / (II * d);
}

interior Imago
_oraculum (
    constans Imago* fons,
               i32  latitudo,
               i32  altitudo,
           Piscina* piscina)
{
          Imago  ex;
            i64  lat_f;
            i64  alt_f;
            i64  lat_d;
            i64  alt_d;
            i64  pondus;
            i64  alpha;
            i64  summae[IV];
            i32  j;
            i32  k;
            i32  i;
            i32  r;
            i32  canalis;
    constans i8* p;
             i8* q;

    lat_f        = fons->latitudo;
    alt_f        = fons->altitudo;
    lat_d        = latitudo;
    alt_d        = altitudo;
    ex.latitudo  = latitudo;
    ex.altitudo  = altitudo;
    ex.pixela = (i8*)piscina_allocare(piscina,
        (memoriae_index)(latitudo * altitudo * IV));
    per (k = 0; k < altitudo; k++)
    {
        per (j = 0; j < latitudo; j++)
        {
            memset(summae, 0, magnitudo(summae));
            per (r = 0; r < fons->altitudo; r++)
            {
                per (i = 0; i < fons->latitudo; i++)
                {
                    pondus = _superpositio(i * lat_d, (i + I) * lat_d,
                        j * lat_f, (j + I) * lat_f) *
                        _superpositio(r * alt_d, (r + I) * alt_d,
                        k * alt_f, (k + I) * alt_f);
                    si (pondus == 0)
                    {
                        perge;
                    }
                    p = fons->pixela + (r * fons->latitudo + i) * IV;
                    alpha = p[III];
                    per (canalis = 0; canalis < III; canalis++)
                    {
                        summae[canalis] += p[canalis] * alpha *
                            pondus;
                    }
                    summae[III] += alpha * pondus;
                }
            }
            q       = ex.pixela + (k * latitudo + j) * IV;
            q[III]  = (i8)_rotundare(summae[III], lat_f * alt_f);
            per (canalis = 0; canalis < III; canalis++)
            {
                q[canalis] = summae[III] == 0 ? (i8)0
                    : (i8)_rotundare(summae[canalis], summae[III]);
            }
        }
    }
    redde ex;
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
        CREDO_NON_NIHIL(a->pixela);
        CREDO_NON_NIHIL(b->pixela);
        si (a->pixela != NIHIL && b->pixela != NIHIL)
        {
            CREDO_OCTETI_AEQUALES(a->pixela, b->pixela,
                a->latitudo * a->altitudo * IV);
        }
    }
}

/* fons per fascias 'gradus' versuum */
interior Imago
_per_fascias (
    constans Imago* fons,
               i32  latitudo,
               i32  altitudo,
               i32  gradus,
           Piscina* piscina)
{
    ImagoDeminutor* d;
       ImagoFascia  f;
             Imago  ex;
               i32  linea;

    ex.pixela    = NIHIL;
    ex.latitudo  = 0;
    ex.altitudo  = 0;
    d = imago_deminutorem_aperire(fons->latitudo, fons->altitudo,
        latitudo, altitudo, piscina);
    si (d == NIHIL)
    {
        redde ex;
    }
    per (linea = 0; linea < fons->altitudo; linea += gradus)
    {
        f.pixela       = fons->pixela + linea * fons->latitudo * IV;
        f.linea_prima  = linea;
        f.lineae = linea + gradus <= fons->altitudo ? gradus
            : fons->altitudo - linea;
        f.latitudo = fons->latitudo;
        si (!imago_deminutori_fasciam_dare(d, &f))
        {
            redde ex;
        }
    }
    si (!imago_deminutoris_imago(d, &ex))
    {
        ex.pixela    = NIHIL;
        ex.latitudo  = 0;
        ex.altitudo  = 0;
    }
    redde ex;
}


/* ==================================================
 * Oraculum
 * ================================================== */

interior vacuum
_oraculum_in (
    CredoContextus* c,
               i32  latitudo,
               i32  altitudo)
{
    Imago fons;
    Imago ex;
    Imago oraculi;

    fons     = _imaginem_fortuitam(LXXV, LIII, SEMEN, c->piscina);
    ex       = imago_deminuere(&fons, latitudo, altitudo, c->piscina);
    oraculi  = _oraculum(&fons, latitudo, altitudo, c->piscina);
    _aequales(&ex, &oraculi);
}

interior vacuum
_oraculum_probare (
    CredoContextus* c)
{
    CREDO_GRADUS("75x53 -> 16x11");
    _oraculum_in(c, XVI, XI);
    CREDO_GRADUS("75x53 -> 33x7");
    _oraculum_in(c, XXXIII, VII);
    CREDO_GRADUS("75x53 -> 75x53 (identitas)");
    _oraculum_in(c, LXXV, LIII);
    CREDO_GRADUS("75x53 -> 1x1");
    _oraculum_in(c, I, I);
}


/* ==================================================
 * Fasciae
 * ================================================== */

interior vacuum
_fasciae_probare (
    CredoContextus* c)
{
    Imago fons;
    Imago tota;
    Imago ex;

    fons = _imaginem_fortuitam(LXXV, LIII, SEMEN, c->piscina);
    tota = imago_deminuere(&fons, XVI, XI, c->piscina);
    CREDO_GRADUS("fasciae I");
    ex = _per_fascias(&fons, XVI, XI, I, c->piscina);
    _aequales(&ex, &tota);
    CREDO_GRADUS("fasciae VII");
    ex = _per_fascias(&fons, XVI, XI, VII, c->piscina);
    _aequales(&ex, &tota);
    CREDO_GRADUS("fasciae XVI");
    ex = _per_fascias(&fons, XVI, XI, XVI, c->piscina);
    _aequales(&ex, &tota);
    CREDO_GRADUS("fasciae VII, 33x7");
    tota  = imago_deminuere(&fons, XXXIII, VII, c->piscina);
    ex    = _per_fascias(&fons, XXXIII, VII, VII, c->piscina);
    _aequales(&ex, &tota);
}


/* ==================================================
 * Commutatio (D4)
 * ================================================== */

interior vacuum
_commutatio_in (
    CredoContextus* c,
               i32  lat_f,
               i32  alt_f,
               i32  latitudo,
               i32  altitudo)
{
    Imago fons;
    Imago parva;
    Imago erecta;
    Imago prius_rotata;
    Imago prius_deminuta;
      i32 o;

    fons = _imaginem_fortuitam(lat_f, alt_f, SEMEN + lat_f, c->piscina);
    parva = imago_deminuere(&fons, latitudo, altitudo, c->piscina);
    per (o = I; o <= VIII; o++)
    {
        erecta = imago_orientare(&fons, o, c->piscina);
        prius_rotata = imago_deminuere(&erecta,
            o >= V ? altitudo : latitudo,
            o >= V ? latitudo : altitudo, c->piscina);
        prius_deminuta = imago_orientare(&parva, o, c->piscina);
        _aequales(&prius_rotata, &prius_deminuta);
    }
}

interior vacuum
_commutatio_probare (
    CredoContextus* c)
{
    CREDO_GRADUS("75x53 -> 16x11");
    _commutatio_in(c, LXXV, LIII, XVI, XI);
    CREDO_GRADUS("252x189 -> 200x150");
    _commutatio_in(c, CCLII, CLXXXIX, CC, CL);
    CREDO_GRADUS("97x61 -> 13x9");
    _commutatio_in(c, XCVII, LXI, XIII, IX);
}

/* idem per IMAGO_SCALA_AREA: speculum (II) non commutat */
interior vacuum
_vicinum_rubrum_probare (
    CredoContextus* c)
{
    Imago fons;
    Imago parva;
    Imago erecta;
    Imago prius_rotata;
    Imago prius_deminuta;

    fons = _imaginem_fortuitam(CCLII, CLXXXIX, SEMEN + CCLII,
        c->piscina);
    parva = imago_scalare(&fons, CC, CL, IMAGO_SCALA_AREA, c->piscina);
    erecta = imago_orientare(&fons, II, c->piscina);
    prius_rotata = imago_scalare(&erecta, CC, CL, IMAGO_SCALA_AREA,
        c->piscina);
    prius_deminuta = imago_orientare(&parva, II, c->piscina);
    CREDO_NECESSE_NON_NIHIL(prius_rotata.pixela);
    CREDO_NECESSE_NON_NIHIL(prius_deminuta.pixela);
    CREDO_VERUM(memcmp(prius_rotata.pixela, prius_deminuta.pixela,
        (size_t)(CC * CL * IV)) != 0);
}


/* ==================================================
 * Extrema (Review Focus 4)
 * ================================================== */

interior vacuum
_extrema_probare (
    CredoContextus* c)
{
    Imago  fons;
    Imago  ex;
    Imago  oraculi;
      i32  x;
      i32  y;
       i8* p;

    CREDO_GRADUS("3x5000 -> 1x1600");
    fons     = _imaginem_fortuitam(III, V * M, SEMEN, c->piscina);
    ex       = imago_deminuere(&fons, I, MDC, c->piscina);
    oraculi  = _oraculum(&fons, I, MDC, c->piscina);
    _aequales(&ex, &oraculi);

    CREDO_GRADUS("5000x3 -> 1600x1");
    fons     = _imaginem_fortuitam(V * M, III, SEMEN, c->piscina);
    ex       = imago_deminuere(&fons, MDC, I, c->piscina);
    oraculi  = _oraculum(&fons, MDC, I, c->piscina);
    _aequales(&ex, &oraculi);

    /* 8x8: columnae 0-3 pellucidae et nigrae, 4-7 albae opacae; 3x3
     * columna media utramque tegit: color albus manet, alpha media */
    CREDO_GRADUS("dimidium pellucidum non obscurat");
    fons.latitudo = VIII;
    fons.altitudo = VIII;
    fons.pixela = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)(VIII * VIII * IV));
    per (y = 0; y < VIII; y++)
    {
        per (x = 0; x < VIII; x++)
        {
            p = fons.pixela + (y * VIII + x) * IV;
            memset(p, x < IV ? 0 : CCLV, (size_t)IV);
        }
    }
    ex = imago_deminuere(&fons, III, III, c->piscina);
    CREDO_NECESSE_NON_NIHIL(ex.pixela);
    per (y = 0; y < III; y++)
    {
        p = ex.pixela + (y * III + I) * IV;
        CREDO_AEQUALIS_I32(p[0], CCLV);
        CREDO_AEQUALIS_I32(p[I], CCLV);
        CREDO_AEQUALIS_I32(p[II], CCLV);
        /* dimidium tectum: 255/2 rotundatum */
        CREDO_AEQUALIS_I32(p[III], CXXVIII);
        CREDO_AEQUALIS_I32(ex.pixela[(y * III) * IV + III], 0);
        CREDO_AEQUALIS_I32(ex.pixela[(y * III) * IV], 0);
    }
}


/* ==================================================
 * Recusationes
 * ================================================== */

interior vacuum
_recusationes_probare (
    CredoContextus* c)
{
    ImagoDeminutor* d;
       ImagoFascia  f;
             Imago  fons;
             Imago  ex;
             Imago  tota;

    CREDO_GRADUS("maior aut 0");
    CREDO_NIHIL(imago_deminutorem_aperire(X, X, XI, X, c->piscina));
    CREDO_NIHIL(imago_deminutorem_aperire(X, X, X, XI, c->piscina));
    CREDO_NIHIL(imago_deminutorem_aperire(X, X, 0, V, c->piscina));
    CREDO_NIHIL(imago_deminutorem_aperire(X, X, V, 0, c->piscina));
    CREDO_NIHIL(imago_deminutorem_aperire(0, X, 0, V, c->piscina));

    fons  = _imaginem_fortuitam(X, X, SEMEN, c->piscina);
    ex    = imago_deminuere(&fons, XI, V, c->piscina);
    CREDO_NIHIL(ex.pixela);

    CREDO_GRADUS("lacuna");
    d = imago_deminutorem_aperire(X, X, V, V, c->piscina);
    CREDO_NECESSE_NON_NIHIL(d);
    f.pixela       = fons.pixela;
    f.linea_prima  = 0;
    f.lineae       = IV;
    f.latitudo     = X;
    CREDO_VERUM(imago_deminutori_fasciam_dare(d, &f));
    CREDO_FALSUM(imago_deminutoris_imago(d, &ex));
    f.linea_prima  = V;
    f.lineae       = I;
    CREDO_FALSUM(imago_deminutori_fasciam_dare(d, &f));

    CREDO_GRADUS("iteratio");
    f.linea_prima  = III;
    f.lineae       = II;
    CREDO_FALSUM(imago_deminutori_fasciam_dare(d, &f));

    CREDO_GRADUS("latitudo alia");
    f.linea_prima  = IV;
    f.lineae       = I;
    f.latitudo     = IX;
    CREDO_FALSUM(imago_deminutori_fasciam_dare(d, &f));

    CREDO_GRADUS("ultra finem");
    f.latitudo     = X;
    f.linea_prima  = IV;
    f.lineae       = VII;
    CREDO_FALSUM(imago_deminutori_fasciam_dare(d, &f));

    CREDO_GRADUS("recusatio nihil consumit; deinde post ultimum");
    f.pixela       = fons.pixela + IV * X * IV;
    f.linea_prima  = IV;
    f.lineae       = VI;
    CREDO_VERUM(imago_deminutori_fasciam_dare(d, &f));
    CREDO_VERUM(imago_deminutoris_imago(d, &ex));
    tota = imago_deminuere(&fons, V, V, c->piscina);
    _aequales(&ex, &tota);
    f.linea_prima  = X;
    f.lineae       = I;
    CREDO_FALSUM(imago_deminutori_fasciam_dare(d, &f));
}


hic_manens constans CredoSectio SECTIONES[] = {
    { "oraculum", _oraculum_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fasciae", _fasciae_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "commutatio", _commutatio_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vicinum rubrum", _vicinum_rubrum_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "extrema", _extrema_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusationes", _recusationes_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_deminutio", SECTIONES);
}
