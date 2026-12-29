/* probatio_corpora_tactus.c - tactus formarum (corpora_tactus.h)
 *
 * nota: sphaerae, capsulae, capsae in sitibus quorum fructus manu
 * computatur. fortuita: MMMM paria omnium generum contra vim brutam
 * in f64 (omnes axes, omnes facies et costae): penetrantia tactum
 * dant profunditate vera, remota nullum, puncta inter superficies
 * iacent. versa: ordo formarum mutatus idem dat. vestigia: corpus
 * quiescens et tremens eadem servat; axis inter faciem et costam cum
 * memoria non saltat. prava: argumenta. bita: digestum fixum.
 */
#include "latina.h"
#include "corpora_forma.h"
#include "corpora_tactus.h"
#include "corpora_tactus_interna.h"
#include "credo.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SEMEN                0x7AC7u
#define FORTUITA             4000u
#define SOLIDORUM            XXIV
#define MARGO                0.05f
#define BITORUM_DIGESTUM     0xC72C268Au
/* casus fortuiti omnes, ordine utroque: ex via antiqua */
#define FORTUITORUM_DIGESTUM 0x9A10E180u
/* praelatio: quingentesima mensurae minoris, et rotundatio */
#define PRAELATIO            0.0021
#define EPSILON_F            1.0e-4f

nomen structura {
    f64 x;
    f64 y;
    f64 z;
} Triplex;

/* convexum in mundo, f64; rotundum: anguli duo et radius */
nomen structura {
                     Triplex  anguli[CORPORA_ANGULI_MAXIMI];
                         i32  angulorum;
                     Triplex  normales[CORPORA_FACIES_MAXIMAE];
                         i32  facierum;
                     Triplex  costae[CORPORA_COSTAE_MAXIMAE][II];
                         i32  costarum;
                         f64  radius;
                         f64  mensura;
    constans CorporaConvexum* convexum;
} Brutum;

interior f32
_inter (
    Sors* s,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(s);
}

/* tria trahit, x y z ordine: argumenta vocationis ordine incerto
 * computantur */
interior StereometriaVector
_vector_inter (
    Sors* s,
     f32  imum,
     f32  summum)
{
    StereometriaVector v;

    v.x = _inter(s, imum, summum);
    v.y = _inter(s, imum, summum);
    v.z = _inter(s, imum, summum);
    redde v;
}

interior StereometriaVector
_vector_fortuitus (
    Sors* s,
     f32  latus)
{
    redde _vector_inter(s, -latus, latus);
}

interior StereometriaQuaternio
_versio_fortuita (
    Sors* s)
{
    StereometriaQuaternio q;

    q.x = _inter(s, -1.0f, 1.0f);
    q.y = _inter(s, -1.0f, 1.0f);
    q.z = _inter(s, -1.0f, 1.0f);
    q.w = _inter(s, 0.05f, 1.0f);
    redde stereometria_quaternio_normalizare(q);
}

/* situs in craticula: latera et facies ad amussim congruunt */
interior CorporaSitus
_situs_craticulae (
    Sors* s)
{
    CorporaSitus situs;

    /* singillatim: vide _vector_inter */
    situs.positio.x  = (f32)sors_inter(s, -(s32)VI, VI) * 0.25f;
    situs.positio.y  = (f32)sors_inter(s, -(s32)VI, VI) * 0.25f;
    situs.positio.z  = (f32)sors_inter(s, -(s32)VI, VI) * 0.25f;
    situs.versio.x   = (f32)sors_inter(s, -I, I);
    situs.versio.y   = (f32)sors_inter(s, -I, I);
    situs.versio.z   = (f32)sors_inter(s, -I, I);
    situs.versio.w   = 1.0f;
    situs.versio     = stereometria_quaternio_normalizare(situs.versio);
    redde situs;
}

interior CorporaSitus
_situs (
    f32 x,
    f32 y,
    f32 z)
{
    CorporaSitus s = corpora_situs_identitas();

    s.positio = stereometria_vector(x, y, z);
    redde s;
}


/* ==================================================
 * VIS BRUTA
 * ================================================== */

interior Triplex
_triplex (
    StereometriaVector v)
{
    Triplex t;

    t.x = (f64)v.x;
    t.y = (f64)v.y;
    t.z = (f64)v.z;
    redde t;
}

interior Triplex
_minus (
    Triplex a,
    Triplex b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
    redde a;
}

interior Triplex
_plus (
    Triplex a,
    Triplex b,
        f64 t)
{
    a.x += b.x * t;
    a.y += b.y * t;
    a.z += b.z * t;
    redde a;
}

interior f64
_punctum (
    Triplex a,
    Triplex b)
{
    redde a.x * b.x + a.y * b.y + a.z * b.z;
}

interior Triplex
_crux (
    Triplex a,
    Triplex b)
{
    Triplex c;

    c.x = a.y * b.z - a.z * b.y;
    c.y = a.z * b.x - a.x * b.z;
    c.z = a.x * b.y - a.y * b.x;
    redde c;
}

interior vacuum
_brutum_struere (
    constans CorporaForma* forma,
    constans CorporaSitus* situs,
                   Brutum* b)
{
    i32 i;

    memset(b, ZEPHYRUM, magnitudo(*b));
    b->radius = (f64)forma->radius;
    si (forma->genus != CORPORA_CONVEXUM)
    {
        b->angulorum         = II;
        b->anguli[ZEPHYRUM]  = _triplex(corpora_situs_punctum(situs,
            forma->a));
        b->anguli[I]         = _triplex(corpora_situs_punctum(situs,
            forma->b));
        si (forma->genus == CORPORA_CAPSULA)
        {
            b->costarum                    = I;
            b->costae[ZEPHYRUM][ZEPHYRUM]  = b->anguli[ZEPHYRUM];
            b->costae[ZEPHYRUM][I]         = b->anguli[I];
        }
        redde;
    }
    b->convexum   = forma->convexum;
    b->mensura    = (f64)forma->convexum->mensura;
    b->angulorum  = forma->convexum->angulorum;
    per (i = ZEPHYRUM; i < b->angulorum; i++)
    {
        b->anguli[i] = _triplex(corpora_situs_punctum(situs,
            forma->convexum->anguli[i]));
    }
    b->facierum = forma->convexum->facierum;
    per (i = ZEPHYRUM; i < b->facierum; i++)
    {
        b->normales[i] = _triplex(stereometria_quaternio_vertere(
            situs->versio, forma->convexum->facies[i].normalis));
    }
    b->costarum = forma->convexum->costarum;
    per (i = ZEPHYRUM; i < b->costarum; i++)
    {
        b->costae[i][ZEPHYRUM] =
            b->anguli[forma->convexum->costae[i].a];
        b->costae[i][I]        =
            b->anguli[forma->convexum->costae[i].b];
    }
}

/* spatium inter A et B secundum n unitariam (ab A ad B) */
interior f64
_spatium (
    constans Brutum* a,
    constans Brutum* b,
            Triplex  n)
{
    f64 summum  = -1.0e30;
    f64 imum    = 1.0e30;
    i32 i;

    per (i = ZEPHYRUM; i < a->angulorum; i++)
    {
        f64 d = _punctum(n, a->anguli[i]);

        summum = d > summum ? d : summum;
    }
    per (i = ZEPHYRUM; i < b->angulorum; i++)
    {
        f64 d = _punctum(n, b->anguli[i]);

        imum = d < imum ? d : imum;
    }
    redde imum - summum - a->radius - b->radius;
}

interior f64
_spatium_axis (
    constans Brutum* a,
    constans Brutum* b,
            Triplex  n,
                f64  maximum)
{
    f64 longitudo = sqrt(_punctum(n, n));
    f64 d;

    si (longitudo < 1.0e-9)
    {
        redde maximum;
    }
    n.x      /= longitudo;
    n.y      /= longitudo;
    n.z      /= longitudo;
    d        = _spatium(a, b, n);
    maximum  = d > maximum ? d : maximum;
    n.x      = -n.x;
    n.y      = -n.y;
    n.z      = -n.z;
    d        = _spatium(a, b, n);
    redde d > maximum ? d : maximum;
}

/* maximum spatium per omnes axes facierum et omnia paria costarum,
 * sine electione ulla */
interior f64
_separatio_bruta (
    constans Brutum* a,
    constans Brutum* b)
{
    f64 maximum = -1.0e30;
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < a->facierum; i++)
    {
        maximum = _spatium_axis(a, b, a->normales[i], maximum);
    }
    per (i = ZEPHYRUM; i < b->facierum; i++)
    {
        maximum = _spatium_axis(a, b, b->normales[i], maximum);
    }
    per (i = ZEPHYRUM; i < a->costarum; i++)
    {
        per (k = ZEPHYRUM; k < b->costarum; k++)
        {
            maximum = _spatium_axis(a, b, _crux(_minus(a->costae[i][I],
                a->costae[i][ZEPHYRUM]), _minus(b->costae[k][I],
                b->costae[k][ZEPHYRUM])), maximum);
        }
    }
    redde maximum;
}

/* minima distantia segmentorum, per capita et per interiora */
interior f64
_punctum_segmentum (
    Triplex p,
    Triplex a,
    Triplex b)
{
    Triplex u = _minus(b, a);
        f64 d = _punctum(u, u);
        f64 t = d > 0.0 ? _punctum(_minus(p, a), u) / d : 0.0;

    t = t < 0.0 ? 0.0 : t > 1.0 ? 1.0 : t;
    u = _minus(p, _plus(a, u, t));
    redde sqrt(_punctum(u, u));
}

interior f64
_segmentum_segmentum (
    Triplex a,
    Triplex b,
    Triplex c,
    Triplex d)
{
    Triplex u = _minus(b, a);
    Triplex v = _minus(d, c);
    Triplex n = _crux(u, v);
    Triplex r = _minus(c, a);
        f64 q = _punctum(n, n);
        f64 minimum;
        f64 e;

    minimum  = _punctum_segmentum(a, c, d);
    e        = _punctum_segmentum(b, c, d);
    minimum  = e < minimum ? e : minimum;
    e        = _punctum_segmentum(c, a, b);
    minimum  = e < minimum ? e : minimum;
    e        = _punctum_segmentum(d, a, b);
    minimum  = e < minimum ? e : minimum;
    si (q > 1.0e-18)
    {
        f64 s = _punctum(_crux(r, v), n) / q;
        f64 t = _punctum(_crux(r, u), n) / q;

        si (s >= 0.0 && s <= 1.0 && t >= 0.0 && t <= 1.0)
        {
            e        = fabs(_punctum(r, n)) / sqrt(q);
            minimum  = e < minimum ? e : minimum;
        }
    }
    redde minimum;
}

/* anguli @p supra facies @f: distantia, aut @minimum */
interior f64
_anguli_supra (
    constans Brutum* p,
    constans Brutum* f,
                f64  minimum)
{
    i32 i;
    i32 k;
    i32 m;

    per (i = ZEPHYRUM; i < f->facierum; i++)
    {
        constans CorporaFacies* facies = &f->convexum->facies[i];
                   constans i8* orae = &f->convexum->orae[
                       facies->initium];
                     Triplex n = f->normales[i];

        per (k = ZEPHYRUM; k < p->angulorum; k++)
        {
            f64 h = _punctum(n, _minus(p->anguli[k],
                f->anguli[orae[ZEPHYRUM]]));

            si (h < 0.0 || h >= minimum)
            {
                perge;
            }
            per (m = ZEPHYRUM; m < (i32)facies->numerus; m++)
            {
                Triplex a = f->anguli[orae[m]];
                Triplex b = f->anguli[orae[(m + I)
                    % (i32)facies->numerus]];

                si (_punctum(_crux(n, _minus(b, a)),
                    _minus(p->anguli[k], a)) < 0.0)
                {
                    frange;
                }
            }
            si (m == (i32)facies->numerus)
            {
                minimum = h;
            }
        }
    }
    redde minimum;
}

/* distantia vera formarum quae se non penetrant */
interior f64
_distantia_bruta (
    constans Brutum* a,
    constans Brutum* b)
{
    f64 minimum = 1.0e30;
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < (a->costarum ? a->costarum : I); i++)
    {
        per (k = ZEPHYRUM; k < (b->costarum ? b->costarum : I); k++)
        {
            f64 d;

            d = _segmentum_segmentum(
                a->costarum ? a->costae[i][ZEPHYRUM] : a->anguli[I],
                a->costarum ? a->costae[i][I] : a->anguli[I],
                b->costarum ? b->costae[k][ZEPHYRUM] : b->anguli[I],
                b->costarum ? b->costae[k][I] : b->anguli[I]);
            minimum = d < minimum ? d : minimum;
        }
    }
    minimum = _anguli_supra(a, b, minimum);
    minimum = _anguli_supra(b, a, minimum);
    redde minimum - a->radius - b->radius;
}

/* quantum punctum extra formam sit (convexi: per plana) */
interior f64
_extra (
    constans Brutum* f,
            Triplex  p)
{
    f64 maximum = -1.0e30;
    i32 i;

    si (!f->convexum)
    {
        redde _punctum_segmentum(p, f->anguli[ZEPHYRUM], f->anguli[I])
            - f->radius;
    }
    per (i = ZEPHYRUM; i < f->facierum; i++)
    {
        f64 d = _punctum(f->normales[i], _minus(p, f->anguli[
            f->convexum->orae[f->convexum->facies[i].initium]]));

        maximum = d > maximum ? d : maximum;
    }
    redde maximum;
}


/* ==================================================
 * SECTIONES
 * ================================================== */

#define CREDO_VECTOR(v, ex, ey, ez) \
    fac { \
        CREDO_F32_PROXIMUS ((v).x, (ex), EPSILON_F); \
        CREDO_F32_PROXIMUS ((v).y, (ey), EPSILON_F); \
        CREDO_F32_PROXIMUS ((v).z, (ez), EPSILON_F); \
    } dum (FALSUM)

interior vacuum
_sectio_nota (
    CredoContextus* c)
{
    StereometriaVector o = stereometria_vector(0.0f, 0.0f, 0.0f);
       CorporaConvexum cubus;
       CorporaConvexum tabula;
          CorporaForma globus = corpora_forma_sphaera(o, 1.0f);
          CorporaForma baculum = corpora_forma_capsula(
              stereometria_vector(-1.0f, 0.0f, 0.0f),
              stereometria_vector(1.0f, 0.0f, 0.0f), 0.5f);
          CorporaForma f_cubi;
          CorporaForma f_tabulae;
          CorporaSitus a = corpora_situs_identitas();
          CorporaSitus b;
         CorporaTactus t;
                   i32 i;

    (vacuum)c;
    corpora_convexum_capsa(stereometria_vector(0.5f, 0.5f, 0.5f),
        &cubus);
    corpora_convexum_capsa(stereometria_vector(5.0f, 0.5f, 5.0f),
        &tabula);
    f_cubi     = corpora_forma_convexum(&cubus);
    f_tabulae  = corpora_forma_convexum(&tabula);
    /* sphaerae */
    b = _situs(1.5f, 0.0f, 0.0f);
    CREDO_VERUM (corpora_tactus_quaerere(&globus, &a, &globus, &b, 0.0f,
        NIHIL, &t));
    CREDO_AEQUALIS_I32 (t.punctorum, I);
    CREDO_VECTOR (t.normalis, 1.0f, 0.0f, 0.0f);
    CREDO_VECTOR (t.puncta[ZEPHYRUM].locus, 0.75f, 0.0f, 0.0f);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].profunditas, 0.5f,
        EPSILON_F);
    /* margo: spatium 0.1 */
    b = _situs(0.0f, 2.1f, 0.0f);
    CREDO_FALSUM (corpora_tactus_quaerere(&globus, &a, &globus, &b,
        0.05f, NIHIL, &t));
    CREDO_AEQUALIS_I32 (t.punctorum, ZEPHYRUM);
    CREDO_VERUM (corpora_tactus_quaerere(&globus, &a, &globus, &b,
        0.15f, NIHIL, &t));
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].profunditas, -0.1f,
        EPSILON_F);
    /* centra eadem: normalis unitaria tamen */
    CREDO_VERUM (corpora_tactus_quaerere(&globus, &a, &globus, &a, 0.0f,
        NIHIL, &t));
    CREDO_F32_PROXIMUS (stereometria_longitudo(t.normalis), 1.0f,
        EPSILON_F);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].profunditas, 2.0f,
        EPSILON_F);
    /* capsulae parallelae: duo puncta; decussatae: unum */
    b = _situs(1.0f, 0.9f, 0.0f);
    CREDO_VERUM (corpora_tactus_quaerere(&baculum, &a, &baculum, &b,
        0.0f, NIHIL, &t));
    CREDO_AEQUALIS_I32 (t.punctorum, II);
    CREDO_VECTOR (t.normalis, 0.0f, 1.0f, 0.0f);
    CREDO_VECTOR (t.puncta[ZEPHYRUM].locus, 0.0f, 0.45f, 0.0f);
    CREDO_VECTOR (t.puncta[I].locus, 1.0f, 0.45f, 0.0f);
    CREDO_F32_PROXIMUS (t.puncta[I].profunditas, 0.1f, EPSILON_F);
    CREDO_VERUM (t.puncta[ZEPHYRUM].vestigium
        != t.puncta[I].vestigium);
    b         = _situs(0.0f, 0.9f, 0.0f);
    b.versio  = stereometria_quaternio_ex_axe(stereometria_vector(0.0f,
        1.0f, 0.0f), 1.5707963f);
    CREDO_VERUM (corpora_tactus_quaerere(&baculum, &a, &baculum, &b,
        0.0f, NIHIL, &t));
    CREDO_AEQUALIS_I32 (t.punctorum, I);
    CREDO_VECTOR (t.puncta[ZEPHYRUM].locus, 0.0f, 0.45f, 0.0f);
    /* sphaera in tabula; intra tabulam */
    b = _situs(1.0f, 1.4f, 2.0f);
    CREDO_VERUM (corpora_tactus_quaerere(&f_tabulae, &a, &globus, &b,
        0.0f, NIHIL, &t));
    CREDO_VECTOR (t.normalis, 0.0f, 1.0f, 0.0f);
    CREDO_VECTOR (t.puncta[ZEPHYRUM].locus, 1.0f, 0.45f, 2.0f);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].profunditas, 0.1f,
        EPSILON_F);
    b = _situs(1.0f, 0.2f, 2.0f);
    CREDO_VERUM (corpora_tactus_quaerere(&globus, &b, &f_tabulae, &a,
        0.0f, NIHIL, &t));
    CREDO_VECTOR (t.normalis, 0.0f, -1.0f, 0.0f);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].profunditas, 1.3f,
        EPSILON_F);
    /* capsula iacens: duo puncta; ultra oram prominens */
    b = _situs(4.5f, 0.98f, 0.0f);
    CREDO_VERUM (corpora_tactus_quaerere(&f_tabulae, &a, &baculum, &b,
        0.0f, NIHIL, &t));
    CREDO_AEQUALIS_I32 (t.punctorum, II);
    CREDO_VECTOR (t.normalis, 0.0f, 1.0f, 0.0f);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].profunditas, 0.02f,
        EPSILON_F);
    CREDO_F32_PROXIMUS ((f32)fabs((f64)(t.puncta[ZEPHYRUM].locus.x
        - t.puncta[I].locus.x)), 1.5f, EPSILON_F);
    /* cubus in tabula: IV puncta in angulis cubi */
    b = _situs(1.0f, 0.99f, -2.0f);
    CREDO_VERUM (corpora_tactus_quaerere(&f_tabulae, &a, &f_cubi, &b,
        0.0f, NIHIL, &t));
    CREDO_AEQUALIS_I32 (t.punctorum, IV);
    CREDO_VECTOR (t.normalis, 0.0f, 1.0f, 0.0f);
    per (i = ZEPHYRUM; i < IV; i++)
    {
        CREDO_F32_PROXIMUS (t.puncta[i].profunditas, 0.01f, EPSILON_F);
        CREDO_F32_PROXIMUS ((f32)fabs((f64)t.puncta[i].locus.x - 1.0),
            0.5f, EPSILON_F);
        CREDO_F32_PROXIMUS ((f32)fabs((f64)t.puncta[i].locus.z + 2.0),
            0.5f, EPSILON_F);
    }
    /* cubus prominens inciditur */
    b = _situs(5.2f, 0.99f, 0.0f);
    CREDO_VERUM (corpora_tactus_quaerere(&f_tabulae, &a, &f_cubi, &b,
        0.0f, NIHIL, &t));
    CREDO_AEQUALIS_I32 (t.punctorum, IV);
    per (i = ZEPHYRUM; i < IV; i++)
    {
        CREDO_VERUM (t.puncta[i].locus.x > 4.699f
            && t.puncta[i].locus.x < 5.001f);
    }
    /* costa contra costam: cubi uterque in costa stans, decussati */
    a.versio   = stereometria_quaternio_ex_axe(stereometria_vector(
        1.0f, 0.0f, 0.0f), 0.78539816f);
    b          = _situs(0.0f, 1.4f, 0.0f);
    b.versio   = stereometria_quaternio_ex_axe(stereometria_vector(
        0.0f, 0.0f, 1.0f), 0.78539816f);
    CREDO_VERUM (corpora_tactus_quaerere(&f_cubi, &a, &f_cubi, &b, 0.0f,
        NIHIL, &t));
    CREDO_AEQUALIS_I32 (t.punctorum, I);
    CREDO_VECTOR (t.normalis, 0.0f, 1.0f, 0.0f);
    CREDO_VECTOR (t.puncta[ZEPHYRUM].locus, 0.0f, 0.7f, 0.0f);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].profunditas, 0.0142136f,
        EPSILON_F);
}

interior vacuum
_formam_fortuitam (
                        Sors* s,
    constans CorporaConvexum* solida,
                CorporaForma* f)
{
    StereometriaVector a;
    StereometriaVector b;

    commutatio (sors_intra(s, V))
    {
        casus ZEPHYRUM:
            a  = _vector_fortuitus(s, 0.3f);
            *f = corpora_forma_sphaera(a, _inter(s, 0.1f, 0.8f));
            frange;
        casus I:
            a  = _vector_fortuitus(s, 1.0f);
            b  = _vector_fortuitus(s, 1.0f);
            *f = corpora_forma_capsula(a, b, _inter(s, 0.05f, 0.5f));
            frange;
        ordinarius:
            *f = corpora_forma_convexum(&solida[sors_intra(s,
                SOLIDORUM)]);
            frange;
    }
}

interior vacuum
_solida_struere (
               Sors* s,
    CorporaConvexum* solida)
{
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < SOLIDORUM; i++)
    {
        StereometriaVector p[XVI];
                       i32 n = VI + sors_intra(s, XI);

        si (i < IV)
        {
            corpora_convexum_capsa(stereometria_vector(0.5f, 0.5f,
                (f32)(i + I) * 0.25f), &solida[i]);
            perge;
        }
        si (i % III == ZEPHYRUM)
        {
            corpora_convexum_capsa(_vector_inter(s,
                0.2f, 1.0f), &solida[i]);
            perge;
        }
        per (k = ZEPHYRUM; k < n; k++)
        {
            p[k] = _vector_fortuitus(s, 1.0f);
        }
        corpora_convexum_struere(p, n, &solida[i]);
    }
}

/* fructum unum iudicare. Redde: vitium primum ut numerus, 0 bonum */
interior i32
_iudicare (
    constans CorporaForma* fa,
    constans CorporaSitus* sa,
    constans CorporaForma* fb,
    constans CorporaSitus* sb,
                      b32  tangit,
   constans CorporaTactus* t,
                      f64* separatio)
{
        Brutum a;
        Brutum b;
           f64 vera;
           f64 praelatio;
           f64 profunditas;
           i32 i;
           i32 k;

    _brutum_struere(fa, sa, &a);
    _brutum_struere(fb, sb, &b);
    praelatio = 2.0e-4;
    si (fa->convexum || fb->convexum)
    {
        f64 mensura = fa->convexum && (!fb->convexum
            || a.mensura < b.mensura) ? a.mensura : b.mensura;

        praelatio += PRAELATIO * mensura;
    }
    vera = _distantia_bruta(&a, &b);
    si (fa->convexum || fb->convexum)
    {
        /* media intra se: per axes; aliter distantia sola valet */
        f64 mediorum = _separatio_bruta(&a, &b) + a.radius + b.radius;

        si (mediorum <= 0.0)
        {
            vera = mediorum - a.radius - b.radius;
        }
    }
    *separatio = vera;
    si (vera > (f64)MARGO + praelatio)
    {
        redde tangit ? I : ZEPHYRUM;
    }
    si (vera < -1.0e-5 && !tangit)
    {
        redde II;
    }
    si (!tangit)
    {
        redde ZEPHYRUM;
    }
    si (   t->punctorum == ZEPHYRUM || t->punctorum > IV
        || fabs(_punctum(_triplex(t->normalis), _triplex(t->normalis))
        - 1.0) > 1.0e-5)
    {
        redde III;
    }
    profunditas = -1.0e30;
    per (i = ZEPHYRUM; i < t->punctorum; i++)
    {
        f64 p = (f64)t->puncta[i].profunditas;

        profunditas = p > profunditas ? p : profunditas;
        si (p < -(f64)MARGO - 1.0e-5)
        {
            redde IV;
        }
        /* punctum medium inter superficies: a neutra longius dimidio */
        si (   _extra(&a, _triplex(t->puncta[i].locus)) > fabs(p) * 0.5
            + praelatio || _extra(&b, _triplex(t->puncta[i].locus))
            > fabs(p) * 0.5 + praelatio)
        {
            redde V;
        }
        per (k = ZEPHYRUM; k < i; k++)
        {
            si (t->puncta[k].vestigium == t->puncta[i].vestigium)
            {
                redde VI;
            }
        }
    }
    si (vera < 0.0)
    {
        /* profunditas vera, et motus secundum normalem sufficit */
        si (fabs(profunditas + vera) > praelatio)
        {
            redde VII;
        }
        si (_spatium(&a, &b, _triplex(t->normalis)) < vera - praelatio)
        {
            redde VIII;
        }
    }
    alioquin si (   -profunditas > vera + praelatio
                 && !(fa->convexum && fb->convexum))
    {
        redde IX;
    }
    redde ZEPHYRUM;
}

interior i32
_digerere (
                i32  digestum,
    constans vacuum* data,
     memoriae_index  octeti)
{
    constans insignatus character* p =
        (constans insignatus character*)data;
                   memoriae_index i;

    per (i = ZEPHYRUM; i < octeti; i++)
    {
        digestum = (digestum ^ (i32)p[i]) * 0x01000193u;
    }
    redde digestum;
}

interior vacuum
_sectio_fortuita (
    CredoContextus* c)
{
               CorporaConvexum solida[SOLIDORUM];
                          Sors s;
                           i32 vitia[X];
                           i32 penetrantia  = ZEPHYRUM;
                           i32 vicina       = ZEPHYRUM;
                           i32 aversa       = ZEPHYRUM;
                           i32 dissentiunt  = ZEPHYRUM;
                           i32 tarda        = ZEPHYRUM;
                           i32 quattuor     = ZEPHYRUM;
                           i32 digestum     = 0x811C9DC5u;
                           i32 i;

    (vacuum)c;
    memset(vitia, ZEPHYRUM, magnitudo(vitia));
    sors_seminare(&s, SEMEN, I);
    _solida_struere(&s, solida);
    per (i = ZEPHYRUM; i < FORTUITA; i++)
    {
         CorporaForma fa;
         CorporaForma fb;
         CorporaSitus sa;
         CorporaSitus sb;
        CorporaTactus t;
        CorporaTactus versus;
                  f64 separatio;
                  b32 tangit;
                  b32 iterum;
                  i32 vitium;

        _formam_fortuitam(&s, solida, &fa);
        _formam_fortuitam(&s, solida, &fb);
        sa.positio  = _vector_fortuitus(&s, 4.0f);
        sa.versio   = _versio_fortuita(&s);
        sb.positio  = stereometria_addere(sa.positio,
            _vector_fortuitus(&s, 1.6f));
        sb.versio   = _versio_fortuita(&s);
        si (i % IV == ZEPHYRUM)
        {
            sa = _situs_craticulae(&s);
            sb = _situs_craticulae(&s);
        }
        tangit = corpora_tactus_quaerere(&fa, &sa, &fb, &sb, MARGO,
            NIHIL, &t);
        /* via brevis et via tarda: octeti idem */
        si (   corpora_tactus_tarde(&fa, &sa, &fb, &sb, MARGO, NIHIL,
            &versus) != tangit
            || memcmp(&versus, &t, magnitudo(t)) != ZEPHYRUM)
        {
            tarda++;
        }
        vitium = _iudicare(&fa, &sa, &fb, &sb, tangit, &t, &separatio);
        si (vitium != ZEPHYRUM && vitia[vitium] < III)
        {
            imprimere("\n    vitium %u: casus %u, genera %d %d, "
                "separatio %g, puncta %u, profunditas %g\n", vitium, i,
                (integer)fa.genus, (integer)fb.genus, separatio,
                t.punctorum, (f64)t.puncta[ZEPHYRUM].profunditas);
        }
        vitia[vitium]++;
        penetrantia  += separatio < 0.0 ? I : ZEPHYRUM;
        vicina       += separatio >= 0.0 && tangit ? I : ZEPHYRUM;
        quattuor     += t.punctorum == IV ? I : ZEPHYRUM;
        /* ordine verso */
        iterum = corpora_tactus_quaerere(&fb, &sb, &fa, &sa, MARGO,
            NIHIL, &versus);
        digestum = _digerere(digestum, &t, magnitudo(t));
        digestum = _digerere(digestum, &versus, magnitudo(versus));
        si (separatio < -1.0e-5 && tangit && iterum)
        {
            si (_iudicare(&fb, &sb, &fa, &sa, iterum, &versus,
                &separatio) != ZEPHYRUM)
            {
                dissentiunt++;
            }
            si (stereometria_productum(t.normalis, versus.normalis)
                > -0.999f)
            {
                aversa++;
            }
        }
        si (tangit != iterum && separatio < -1.0e-5)
        {
            dissentiunt++;
        }
    }
    per (i = I; i < X; i++)
    {
        CREDO_AEQUALIS_I32 (vitia[i], ZEPHYRUM);
    }
    CREDO_AEQUALIS_I32 (dissentiunt, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (tarda, ZEPHYRUM);
    si (digestum != FORTUITORUM_DIGESTUM)
    {
        imprimere("\n    fortuita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32 (digestum, FORTUITORUM_DIGESTUM);
    imprimere("\n    fortuita: penetrantia %u, vicina %u, quattuor "
        "punctorum %u, normalis alia ordine verso %u\n", penetrantia,
        vicina, quattuor, aversa);
    CREDO_MAIOR_I32 (penetrantia, M);
    CREDO_MAIOR_I32 (vicina, L);
    CREDO_MINOR_I32 (aversa * C, penetrantia * II);
}

/* cubus in tabula tremens: quattuor vestigia eadem manent */
interior vacuum
_sectio_vestigia (
    CredoContextus* c)
{
         CorporaConvexum cubus;
         CorporaConvexum tabula;
            CorporaForma f_cubi;
            CorporaForma f_tabulae;
            CorporaSitus a = corpora_situs_identitas();
            CorporaSitus b;
           CorporaTactus t;
    CorporaTactusMemoria memoria;
                    Sors s;
                     i32 prima[IV];
                     i32 mutata       = ZEPHYRUM;
                     i32 saltus_cum   = ZEPHYRUM;
                     i32 saltus_sine  = ZEPHYRUM;
                     f32 imum;
                     f32 summum;
                     i32 i;
                     i32 k;

    (vacuum)c;
    sors_seminare(&s, SEMEN, II);
    corpora_convexum_capsa(stereometria_vector(0.5f, 0.5f, 0.5f),
        &cubus);
    corpora_convexum_capsa(stereometria_vector(5.0f, 0.5f, 5.0f),
        &tabula);
    f_cubi     = corpora_forma_convexum(&cubus);
    f_tabulae  = corpora_forma_convexum(&tabula);
    memset(&memoria, ZEPHYRUM, magnitudo(memoria));
    memset(prima, ZEPHYRUM, magnitudo(prima));
    per (i = ZEPHYRUM; i < D; i++)
    {
        b         = _situs(1.0f, 0.998f, -2.0f);
        b.positio = stereometria_addere(b.positio,
            _vector_fortuitus(&s, 0.002f));
        b.versio  = stereometria_quaternio_provehere(
            stereometria_quaternio_identitas(),
            _vector_fortuitus(&s, 0.004f), 1.0f);
        corpora_tactus_quaerere(&f_tabulae, &a, &f_cubi, &b, 0.02f,
            &memoria, &t);
        si (t.punctorum != IV)
        {
            mutata++;
            perge;
        }
        per (k = ZEPHYRUM; k < IV; k++)
        {
            si (i == ZEPHYRUM)
            {
                prima[k] = t.puncta[k].vestigium;
            }
            mutata += prima[k] != t.puncta[k].vestigium ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32 (mutata, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)memoria.axis, (s32)CORPORA_AXIS_FACIES_A);
    /* cubus super costam alterius tollitur donec axis a costis ad
     * faciem transit; ibi tremit */
    a.versio  = stereometria_quaternio_normalizare(
        stereometria_quaternio_provehere(
        stereometria_quaternio_identitas(),
        stereometria_vector(0.9f, 0.0f, 0.0f), 1.0f));
    b = _situs(0.05f, 1.15f, 0.08f);
    /* primus transitus inter gradus vicinos, deinde bisectio */
    imum    = 0.0f;
    summum  = 0.0f;
    per (i = ZEPHYRUM; i < CC + XL; i++)
    {
        f32 medium = i < CC ? (f32)i * 0.01f : (imum + summum) * 0.5f;

        si (i < CC && summum > 0.0f)
        {
            perge;
        }
        b.versio  = stereometria_quaternio_provehere(
            stereometria_quaternio_identitas(),
            stereometria_vector(0.1f, 0.05f, medium), 1.0f);
        memset(&memoria, ZEPHYRUM, magnitudo(memoria));
        corpora_tactus_quaerere(&f_cubi, &a, &f_cubi, &b, 0.2f,
            &memoria, &t);
        si (memoria.axis == CORPORA_AXIS_COSTAE)
        {
            summum = medium;
        }
        alioquin
        {
            imum = medium;
        }
    }
    {
        CorporaTactusMemoria sine;
                 CorporaAxis axis_cum;
                 CorporaAxis axis_sine;

        memset(&memoria, ZEPHYRUM, magnitudo(memoria));
        axis_cum   = CORPORA_AXIS_NULLUS;
        axis_sine  = CORPORA_AXIS_NULLUS;
        per (i = ZEPHYRUM; i < C; i++)
        {
            b.versio = stereometria_quaternio_provehere(
                stereometria_quaternio_identitas(),
                stereometria_vector(0.1f, 0.05f, (imum + summum) * 0.5f
                + (i % II == ZEPHYRUM ? 0.0002f : -0.0002f)), 1.0f);
            memset(&sine, ZEPHYRUM, magnitudo(sine));
            corpora_tactus_quaerere(&f_cubi, &a, &f_cubi, &b, 0.2f,
                &memoria, &t);
            corpora_tactus_quaerere(&f_cubi, &a, &f_cubi, &b, 0.2f,
                &sine, &t);
            si (i > ZEPHYRUM)
            {
                saltus_cum   += memoria.axis != axis_cum ? I : ZEPHYRUM;
                saltus_sine  += sine.axis != axis_sine ? I : ZEPHYRUM;
            }
            axis_cum   = memoria.axis;
            axis_sine  = sine.axis;
        }
    }
    imprimere("\n    vestigia: saltus axis sine memoria %u, cum ea "
        "%u\n", saltus_sine, saltus_cum);
    CREDO_MAIOR_I32 (saltus_sine, XC);
    CREDO_AEQUALIS_I32 (saltus_cum, ZEPHYRUM);
}

interior vacuum
_sectio_prava (
    CredoContextus* c)
{
            CorporaForma f = corpora_forma_sphaera(stereometria_vector(
                0.0f, 0.0f, 0.0f), 1.0f);
            CorporaForma nulla  = corpora_forma_convexum(NIHIL);
            CorporaSitus s      = corpora_situs_identitas();
           CorporaTactus t;
         CorporaConvexum cubus;
            CorporaForma f_cubi;
    CorporaTactusMemoria memoria;

    (vacuum)c;
    CREDO_FALSUM (corpora_tactus_quaerere(NIHIL, &s, &f, &s, 0.0f,
        NIHIL, &t));
    CREDO_FALSUM (corpora_tactus_quaerere(&f, NIHIL, &f, &s, 0.0f,
        NIHIL, &t));
    CREDO_FALSUM (corpora_tactus_quaerere(&f, &s, &nulla, &s, 0.0f,
        NIHIL, &t));
    CREDO_FALSUM (corpora_tactus_quaerere(&f, &s, &f, &s, -1.0f, NIHIL,
        &t));
    CREDO_FALSUM (corpora_tactus_quaerere(&f, &s, &f, &s, 0.0f, NIHIL,
        NIHIL));
    /* memoria corrupta aut paris alieni nihil laedit */
    corpora_convexum_capsa(stereometria_vector(1.0f, 1.0f, 1.0f),
        &cubus);
    f_cubi        = corpora_forma_convexum(&cubus);
    memoria.axis  = CORPORA_AXIS_COSTAE;
    memoria.a     = LXXX;
    memoria.b     = LXXX;
    CREDO_VERUM (corpora_tactus_quaerere(&f_cubi, &s, &f_cubi, &s, 0.0f,
        &memoria, &t));
    CREDO_VERUM (memoria.a < XII);
}

/* paria per gradus volventia, cum memoria: status longus */
interior vacuum
_sectio_bita (
    CredoContextus* c)
{
               CorporaConvexum solida[SOLIDORUM];
                          Sors s;
                           i32 digestum  = 0x811C9DC5u;
                           i32 tactus    = ZEPHYRUM;
                           i32 i;
                           i32 k;

    (vacuum)c;
    sors_seminare(&s, SEMEN, III);
    _solida_struere(&s, solida);
    per (i = ZEPHYRUM; i < CC; i++)
    {
                CorporaForma fa;
                CorporaForma fb;
                CorporaSitus sa;
                CorporaSitus sb;
        CorporaTactusMemoria memoria;
          StereometriaVector velocitas = _vector_fortuitus(&s, 3.0f);

        memset(&memoria, ZEPHYRUM, magnitudo(memoria));
        _formam_fortuitam(&s, solida, &fa);
        _formam_fortuitam(&s, solida, &fb);
        sa.positio  = _vector_fortuitus(&s, 4.0f);
        sa.versio   = _versio_fortuita(&s);
        sb.positio  = stereometria_addere(sa.positio,
            _vector_fortuitus(&s, 0.8f));
        sb.versio   = _versio_fortuita(&s);
        per (k = ZEPHYRUM; k < C; k++)
        {
            CorporaTactus t;

            sb.versio = stereometria_quaternio_provehere(sb.versio,
                velocitas, 1.0f / 60.0f);
            tactus   += corpora_tactus_quaerere(&fa, &sa, &fb, &sb,
                MARGO, &memoria, &t) ? I : ZEPHYRUM;
            digestum  = _digerere(digestum, &t, magnitudo(t));
        }
    }
    CREDO_MAIOR_I32 (tactus, 5000u);
    si (digestum != BITORUM_DIGESTUM)
    {
        imprimere("\n    bita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32 (digestum, BITORUM_DIGESTUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "nota", _sectio_nota, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fortuita", _sectio_fortuita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vestigia", _sectio_vestigia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "prava", _sectio_prava, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_tactus", SECTIONES);
}
