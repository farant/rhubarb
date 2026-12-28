/*
 * corpora_tactus.c - tactus duarum formarum (vide corpora_tactus.h)
 *
 * Omnia in spatio formae unius computantur (convexi A, aut convexi
 * si altera rotunda est): numeri parvi manent quantumvis procul ab
 * origine mundi formae iaceant.
 *
 * Sphaera hic est capsula cuius capita eadem sunt: ROTUNDUM est
 * segmentum cum radio.
 */

#include "corpora_tactus.h"
#include "corpora_tactus_interna.h"

#include <math.h>
#include <string.h>

/* pars mensurae minoris qua axis alius priorem superare debet */
#define PRAELATIO            0.002f
/* sinus quadratus infra quem duo segmenta parallela habentur */
#define PARALLELUM           0.0025f
#define COSTAE_PARALLELAE    1.0e-6f
/* capsula in facie iacet: sinus et cosinus anguli */
#define IACENS_SINUS         0.1f
#define IACENS_COSINUS       0.99f
#define MARGO_MAXIMA         1.0e12f
/* pars mensurarum qua limes costae rotundationem vincit */
#define LIMINIS_MARGO        1.0e-3f
/* polygonum facie incisum: anguli incidentis et latera secantia */
#define ANGULI_INCISI        LXIV

/* genera vestigiorum: tria bita summa */
#define VESTIGIUM_ROTUNDA    ((i32)I << XXIX)
#define VESTIGIUM_ROTUNDI_FACIES ((i32)II << XXIX)
#define VESTIGIUM_ROTUNDI_COSTA  ((i32)III << XXIX)
#define VESTIGIUM_FACIES_A   ((i32)IV << XXIX)
#define VESTIGIUM_FACIES_B   ((i32)V << XXIX)
#define VESTIGIUM_COSTAE     ((i32)VI << XXIX)
#define VESTIGIUM_EXTREMUS   ((i32)VII << XXIX)
/* signum lateris secantis (contra costam incidentem) */
#define LATUS                XXXII

/* tactus in spatio formae basis, antequam in mundum vertitur */
nomen structura {
    StereometriaVector locus;
                   f32 spatium;      /* negativum: penetratio */
                   i32 vestigium;
} Punctum;

nomen structura {
    StereometriaVector normalis;     /* ab A ad B */
               Punctum puncta[ANGULI_INCISI];
                   i32 numerus;
} Fructus;

/* convexum in spatio basis */
nomen structura {
    constans CorporaConvexum* forma;
    constans StereometriaVector* anguli;    /* formae, aut loci */
             StereometriaVector  loci[CORPORA_ANGULI_MAXIMI];
             StereometriaVector  normales[CORPORA_FACIES_MAXIMAE];
                            f32  distantiae[CORPORA_FACIES_MAXIMAE];
             StereometriaVector  medium;
} Solidum;

/* quantum testis duo (anguli alterius solidi) supra facies stent */
nomen structura {
    f32 primi[CORPORA_FACIES_MAXIMAE];
    f32 alterius[CORPORA_FACIES_MAXIMAE];
} Limites;

nomen structura {
    f32 separatio;
    i32 index;
} Iudicium;


/* ==================================================
 * AUXILIA
 * ================================================== */

/* a + u * t */
interior StereometriaVector
_secundum (
    StereometriaVector a,
    StereometriaVector u,
                   f32 t)
{
    redde stereometria_addere(a, stereometria_scalare(u, t));
}

interior f32
_artare (
    f32 t)
{
    redde t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
}

/* vector unitarius ad @u rectus, certus */
interior StereometriaVector
_rectus_ad (
    StereometriaVector u)
{
    StereometriaVector axis;

    si (   fabs((f64)u.x) <= fabs((f64)u.y)
        && fabs((f64)u.x) <= fabs((f64)u.z))
    {
        axis = stereometria_vector(1.0f, 0.0f, 0.0f);
    }
    alioquin si (fabs((f64)u.y) <= fabs((f64)u.z))
    {
        axis = stereometria_vector(0.0f, 1.0f, 0.0f);
    }
    alioquin
    {
        axis = stereometria_vector(0.0f, 0.0f, 1.0f);
    }
    redde stereometria_normalizare(stereometria_crux(u, axis));
}

/* puncta proxima segmentorum p + u s et q + v t; s, t in [0, 1].
 * Longitudines nullae licent */
interior vacuum
_segmenta_proxima (
    StereometriaVector  p,
    StereometriaVector  u,
    StereometriaVector  q,
    StereometriaVector  v,
                   f32* s,
                   f32* t)
{
    StereometriaVector r    = stereometria_subtrahere(p, q);
                   f32 u_u  = stereometria_productum(u, u);
                   f32 v_v  = stereometria_productum(v, v);
                   f32 u_v  = stereometria_productum(u, v);
                   f32 u_r  = stereometria_productum(u, r);
                   f32 v_r  = stereometria_productum(v, r);
                   f32 discrimen;

    si (!(u_u > 0.0f) && !(v_v > 0.0f))
    {
        *s = 0.0f;
        *t = 0.0f;
        redde;
    }
    si (!(u_u > 0.0f))
    {
        *s = 0.0f;
        *t = _artare(v_r / v_v);
        redde;
    }
    si (!(v_v > 0.0f))
    {
        *t = 0.0f;
        *s = _artare(-u_r / u_u);
        redde;
    }
    discrimen  = u_u * v_v - u_v * u_v;
    *s         = 0.0f;
    si (discrimen > 1.0e-7f * u_u * v_v)
    {
        *s = _artare((u_v * v_r - u_r * v_v) / discrimen);
    }
    *t = (u_v * *s + v_r) / v_v;
    si (*t < 0.0f || *t > 1.0f)
    {
        *t = _artare(*t);
        *s = _artare((u_v * *t - u_r) / u_u);
    }
}

interior vacuum
_punctum_ponere (
               Fructus* f,
    StereometriaVector  locus,
                   f32  spatium,
                   i32  vestigium)
{
    Punctum* p;

    si (f->numerus >= ANGULI_INCISI)
    {
        redde;
    }
    p             = &f->puncta[f->numerus++];
    p->locus      = locus;
    p->spatium    = spatium;
    p->vestigium  = vestigium;
}


/* ==================================================
 * ROTUNDUM CUM ROTUNDO
 * ================================================== */

interior i32
_finis_segmenti (
    f32 t)
{
    redde t <= 0.0f ? ZEPHYRUM : (t >= 1.0f ? I : II);
}

/* segmenta p + u, q + v radiis suis; normalis a primo ad alterum */
interior vacuum
_rotunda (
    StereometriaVector  p,
    StereometriaVector  u,
                   f32  radius_p,
    StereometriaVector  q,
    StereometriaVector  v,
                   f32  radius_q,
                   f32  margo,
               Fructus* f)
{
    StereometriaVector a;
    StereometriaVector b;
    StereometriaVector n;
    StereometriaVector c;
                   f32 s;
                   f32 t;
                   f32 u_u;
                   f32 v_v;
                   f32 distantia;

    _segmenta_proxima(p, u, q, v, &s, &t);
    a          = _secundum(p, u, s);
    b          = _secundum(q, v, t);
    n          = stereometria_subtrahere(b, a);
    distantia  = stereometria_longitudo(n);
    si (distantia - radius_p - radius_q > margo)
    {
        redde;
    }
    u_u  = stereometria_productum(u, u);
    v_v  = stereometria_productum(v, v);
    c    = stereometria_crux(u, v);
    si (distantia > 1.0e-6f * (radius_p + radius_q))
    {
        n = stereometria_scalare(n, 1.0f / distantia);
    }
    alioquin
    {
        /* media segmenta se secant: normalis certa eligitur */
        distantia = 0.0f;
        si (   u_u > 0.0f && v_v > 0.0f
            && stereometria_productum(c, c) > PARALLELUM * u_u * v_v)
        {
            n = stereometria_normalizare(c);
        }
        alioquin si (u_u > 0.0f)
        {
            n = _rectus_ad(u);
        }
        alioquin si (v_v > 0.0f)
        {
            n = _rectus_ad(v);
        }
        alioquin
        {
            n = stereometria_vector(0.0f, 1.0f, 0.0f);
        }
        si (stereometria_productum(n, stereometria_subtrahere(
            _secundum(q, v, 0.5f), _secundum(p, u, 0.5f))) < 0.0f)
        {
            n = stereometria_scalare(n, -1.0f);
        }
    }
    f->normalis = n;
    /* capsulae fere parallelae iuxta: duo puncta in finibus partis
     * communis */
    si (   u_u > 0.0f && v_v > 0.0f
        && stereometria_productum(c, c) <= PARALLELUM * u_u * v_v)
    {
        f32 t_q = stereometria_productum(stereometria_subtrahere(q, p),
            u) / u_u;
        f32 t_v            = t_q + stereometria_productum(v, u) / u_u;
        b32 recta          = t_q < t_v;
        f32 imum           = recta ? t_q : t_v;
        f32 summum         = recta ? t_v : t_q;
        i32 signum_minimi  = recta ? I : II;
        i32 signum_summi   = recta ? II : I;
        i32 i;

        si (imum < 0.0f)
        {
            imum           = 0.0f;
            signum_minimi  = ZEPHYRUM;
        }
        si (summum > 1.0f)
        {
            summum        = 1.0f;
            signum_summi  = ZEPHYRUM;
        }
        si ((summum - imum) * (summum - imum) * u_u
            > 0.01f * radius_p * radius_p)
        {
            per (i = ZEPHYRUM; i < II; i++)
            {
                f32 spatium;

                a = _secundum(p, u, i == ZEPHYRUM ? imum : summum);
                t = _artare(stereometria_productum(
                    stereometria_subtrahere(a, q), v) / v_v);
                b = _secundum(q, v, t);
                spatium = stereometria_productum(n,
                    stereometria_subtrahere(b, a)) - radius_p
                    - radius_q;
                si (spatium <= margo)
                {
                    _punctum_ponere(f, _secundum(a, n, radius_p
                        + spatium * 0.5f), spatium, VESTIGIUM_ROTUNDA
                        | ((i32)XVI << (i * II)) | (i == ZEPHYRUM
                        ? signum_minimi : signum_summi));
                }
            }
        }
        si (f->numerus > ZEPHYRUM)
        {
            redde;
        }
    }
    distantia -= radius_p + radius_q;
    _punctum_ponere(f, _secundum(a, n, radius_p + distantia * 0.5f),
        distantia, VESTIGIUM_ROTUNDA | (_finis_segmenti(s) << II)
        | _finis_segmenti(t));
}


/* ==================================================
 * ROTUNDUM CUM CONVEXO
 * ================================================== */

/* planum lateris k faciei: normalis extra, non unitaria */
interior StereometriaVector
_lateris_normalis (
      constans StereometriaVector* anguli,
         constans CorporaConvexum* c,
                              i32  facies,
                              i32  k,
               StereometriaVector  normalis,
               StereometriaVector* initium)
{
    constans CorporaFacies* f = &c->facies[facies];
        StereometriaVector  finis;

    *initium  = anguli[c->orae[f->initium + k]];
    finis     = anguli[c->orae[f->initium + (k + I == (i32)f->numerus
        ? ZEPHYRUM : k + I)]];
    redde stereometria_crux(stereometria_subtrahere(finis, *initium),
        normalis);
}

/* punctum supra faciem intra latera eius? */
interior b32
_supra_faciem (
    constans CorporaConvexum* c,
                         i32  facies,
          StereometriaVector  p)
{
    i32 k;

    per (k = ZEPHYRUM; k < (i32)c->facies[facies].numerus; k++)
    {
        StereometriaVector initium;
        StereometriaVector m;

        m = _lateris_normalis(c->anguli, c, facies, k,
            c->facies[facies].normalis, &initium);
        si (stereometria_productum(m, stereometria_subtrahere(p,
            initium)) > 0.0f)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* partem segmenti p + u supra faciem in duo puncta vertere.
 * f->normalis iam posita: contra normalem faciei */
interior vacuum
_segmentum_in_facie (
    constans CorporaConvexum* c,
                         i32  facies,
          StereometriaVector  p,
          StereometriaVector  u,
                         f32  radius,
                         f32  margo,
                     Fructus* f)
{
    StereometriaVector n = c->facies[facies].normalis;
                   f32 fines[II];
                   i32 signa[II];
                   i32 numerus;
                   i32 k;

    fines[ZEPHYRUM]  = 0.0f;
    fines[I]         = 1.0f;
    signa[ZEPHYRUM]  = ZEPHYRUM;
    signa[I]         = I;
    per (k = ZEPHYRUM; k < (i32)c->facies[facies].numerus; k++)
    {
        StereometriaVector initium;
        StereometriaVector m;
                       f32 a;
                       f32 d;

        m = _lateris_normalis(c->anguli, c, facies, k, n, &initium);
        a = stereometria_productum(m, stereometria_subtrahere(p,
            initium));
        d = stereometria_productum(m, u);
        si (d > 0.0f)
        {
            si (-a < fines[I] * d)
            {
                fines[I] = -a / d;
                signa[I] = LATUS + k;
            }
        }
        alioquin si (d < 0.0f)
        {
            si (-a < fines[ZEPHYRUM] * d)
            {
                fines[ZEPHYRUM] = -a / d;
                signa[ZEPHYRUM] = LATUS + k;
            }
        }
        alioquin si (a > 0.0f)
        {
            redde;
        }
    }
    si (fines[ZEPHYRUM] > fines[I])
    {
        redde;
    }
    numerus = stereometria_productum(u, u) > 0.0f ? II : I;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector s = _secundum(p, u, fines[k]);
                       f32 altitudo = stereometria_productum(n, s)
                           - c->facies[facies].distantia;

        si (altitudo - radius <= margo)
        {
            _punctum_ponere(f, _secundum(s, n, -(altitudo + radius)
                * 0.5f), altitudo - radius, VESTIGIUM_ROTUNDI_FACIES
                | (facies << VIII) | signa[k]);
        }
    }
}

/* pars segmenti intra convexum est? */
interior b32
_segmentum_intra (
    constans CorporaConvexum* c,
          StereometriaVector  p,
          StereometriaVector  u)
{
    f32 imum;
    f32 summum;
    i32 i;

    imum    = 0.0f;
    summum  = 1.0f;
    per (i = ZEPHYRUM; i < c->facierum; i++)
    {
        f32 a = stereometria_productum(c->facies[i].normalis, p)
            - c->facies[i].distantia;
        f32 d = stereometria_productum(c->facies[i].normalis, u);

        si (d > 0.0f)
        {
            summum = -a / d < summum ? -a / d : summum;
        }
        alioquin si (d < 0.0f)
        {
            imum = -a / d > imum ? -a / d : imum;
        }
        alioquin si (a > 0.0f)
        {
            redde FALSUM;
        }
        si (imum > summum)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* segmentum convexum penetrat: axis minimi motus */
interior vacuum
_rotundum_profundum (
    constans CorporaConvexum* c,
          StereometriaVector  p,
          StereometriaVector  u,
                         f32  radius,
                         f32  margo,
                     Fructus* f)
{
    StereometriaVector q = stereometria_addere(p, u);
    StereometriaVector normalis_costae;
              Iudicium facies;
              Iudicium costa;
                   i32 i;
                   i32 k;

    facies.separatio  = -MARGO_MAXIMA;
    facies.index      = ZEPHYRUM;
    costa             = facies;
    normalis_costae   = stereometria_vector(0.0f, 0.0f, 0.0f);
    per (i = ZEPHYRUM; i < c->facierum; i++)
    {
        f32 a = stereometria_productum(c->facies[i].normalis, p);
        f32 b = stereometria_productum(c->facies[i].normalis, q);

        a = (a < b ? a : b) - c->facies[i].distantia;
        si (a > facies.separatio)
        {
            facies.separatio  = a;
            facies.index      = i;
        }
    }
    per (i = ZEPHYRUM; i < c->costarum
        && stereometria_productum(u, u) > 0.0f; i++)
    {
        StereometriaVector a = c->anguli[c->costae[i].a];
        StereometriaVector e = stereometria_subtrahere(
            c->anguli[c->costae[i].b], a);
        StereometriaVector m    = stereometria_crux(u, e);
                       f32 m_m  = stereometria_productum(m, m);
                       f32 finis;
                       f32 separatio;

        si (m_m <= COSTAE_PARALLELAE * stereometria_productum(u, u)
            * stereometria_productum(e, e))
        {
            perge;
        }
        m = stereometria_scalare(m, 1.0f / (f32)sqrt((f64)m_m));
        si (stereometria_productum(m, stereometria_subtrahere(a,
            c->medium)) < 0.0f)
        {
            m = stereometria_scalare(m, -1.0f);
        }
        finis      = stereometria_productum(m, a);
        separatio  = stereometria_productum(m, p) - finis;
        si (separatio <= costa.separatio)
        {
            perge;
        }
        /* costa extrema esse debet secundum m */
        per (k = ZEPHYRUM; k < c->angulorum; k++)
        {
            si (stereometria_productum(m, c->anguli[k]) > finis
                + 1.0e-5f * c->mensura)
            {
                frange;
            }
        }
        si (k == c->angulorum)
        {
            costa.separatio  = separatio;
            costa.index      = i;
            normalis_costae  = m;
        }
    }
    si (costa.separatio > facies.separatio + PRAELATIO * c->mensura)
    {
        StereometriaVector a = c->anguli[c->costae[costa.index].a];
        StereometriaVector e = stereometria_subtrahere(
            c->anguli[c->costae[costa.index].b], a);
                       f32 s;
                       f32 t;

        _segmenta_proxima(p, u, a, e, &s, &t);
        f->normalis = stereometria_scalare(normalis_costae, -1.0f);
        _punctum_ponere(f, _secundum(_secundum(p, u, s),
            normalis_costae, -(costa.separatio + radius) * 0.5f),
            costa.separatio - radius, VESTIGIUM_ROTUNDI_COSTA
            | costa.index);
        redde;
    }
    f->normalis = stereometria_scalare(
        c->facies[facies.index].normalis, -1.0f);
    _segmentum_in_facie(c, facies.index, p, u, radius, margo, f);
    /* caput profundissimum, si extra latera cecidit */
    per (i = ZEPHYRUM; i < f->numerus; i++)
    {
        si (f->puncta[i].spatium <= facies.separatio - radius
            + PRAELATIO * c->mensura)
        {
            redde;
        }
    }
    {
        StereometriaVector n      = c->facies[facies.index].normalis;
                       b32 finis  = stereometria_productum(n, u) < 0.0f;

        _punctum_ponere(f, _secundum(finis ? q : p, n,
            -(facies.separatio + radius) * 0.5f),
            facies.separatio - radius, VESTIGIUM_ROTUNDI_FACIES
            | (facies.index << VIII) | (finis ? I : ZEPHYRUM));
    }
}

/* normalis a rotundo ad convexum */
interior vacuum
_rotundum_convexum (
    constans CorporaConvexum* c,
          StereometriaVector  p,
          StereometriaVector  u,
                         f32  radius,
                         f32  margo,
                     Fructus* f)
{
    StereometriaVector proximum;     /* in segmento */
    StereometriaVector normalis;     /* a convexo, longitudine d */
                   f32 minimum;      /* d quadratum */
                   f32 d;
                   i32 vestigium;
                   i32 i;
                   i32 k;
                   i32 facies;

    si (_segmentum_intra(c, p, u))
    {
        _rotundum_profundum(c, p, u, radius, margo, f);
        redde;
    }
    minimum    = MARGO_MAXIMA * MARGO_MAXIMA;
    proximum   = p;
    normalis   = p;
    vestigium  = ZEPHYRUM;
    /* capita segmenti supra facies */
    per (i = ZEPHYRUM; i < c->facierum; i++)
    {
        per (k = ZEPHYRUM; k < II; k++)
        {
            StereometriaVector s = k == ZEPHYRUM ? p
                : stereometria_addere(p, u);

            d = stereometria_productum(c->facies[i].normalis, s)
                - c->facies[i].distantia;
            si (   d > 0.0f && d * d < minimum
                && _supra_faciem(c, i, s))
            {
                minimum   = d * d;
                proximum  = s;
                normalis   = stereometria_scalare(
                    c->facies[i].normalis, d);
                vestigium  = VESTIGIUM_ROTUNDI_FACIES | (i << VIII) | k;
            }
        }
    }
    per (i = ZEPHYRUM; i < c->costarum; i++)
    {
        StereometriaVector a = c->anguli[c->costae[i].a];
        StereometriaVector e = stereometria_subtrahere(
            c->anguli[c->costae[i].b], a);
        StereometriaVector r;
                       f32 s;
                       f32 t;

        _segmenta_proxima(p, u, a, e, &s, &t);
        r = stereometria_subtrahere(_secundum(p, u, s),
            _secundum(a, e, t));
        si (stereometria_productum(r, r) < minimum)
        {
            minimum    = stereometria_productum(r, r);
            proximum   = _secundum(p, u, s);
            normalis   = r;
            vestigium  = VESTIGIUM_ROTUNDI_COSTA | i;
        }
    }
    d = (f32)sqrt((f64)minimum);
    si (d - radius > margo)
    {
        redde;
    }
    si (d <= 1.0e-6f * c->mensura)
    {
        _rotundum_profundum(c, p, u, radius, margo, f);
        redde;
    }
    normalis = stereometria_scalare(normalis, 1.0f / d);
    /* capsula in facie fere iacens: duo puncta */
    facies = ZEPHYRUM;
    per (i = I; i < c->facierum; i++)
    {
        si (stereometria_productum(c->facies[i].normalis, normalis)
            > stereometria_productum(c->facies[facies].normalis,
            normalis))
        {
            facies = i;
        }
    }
    {
        StereometriaVector n    = c->facies[facies].normalis;
                       f32 u_n  = stereometria_productum(u, n);
                       f32 u_u  = stereometria_productum(u, u);
                       f32 imum = stereometria_productum(n, p)
                           + (u_n < 0.0f ? u_n : 0.0f)
                           - c->facies[facies].distantia;

        /* normalis faciei fere aeque bene separare debet: caput ultra
         * oram demissum id vetat */
        si (   imum >= d - PRAELATIO * c->mensura
            && u_u > 0.0f
            && u_n * u_n < IACENS_SINUS * IACENS_SINUS * u_u
            && stereometria_productum(n, normalis) > IACENS_COSINUS)
        {
            f->normalis = stereometria_scalare(n, -1.0f);
            _segmentum_in_facie(c, facies, p, u, radius, margo, f);
            per (i = ZEPHYRUM; i < f->numerus; i++)
            {
                si (f->puncta[i].spatium <= d - radius
                    + PRAELATIO * c->mensura)
                {
                    redde;
                }
            }
            f->numerus = ZEPHYRUM;
        }
    }
    f->normalis = stereometria_scalare(normalis, -1.0f);
    _punctum_ponere(f, _secundum(proximum, normalis, -(d + radius)
        * 0.5f), d - radius, vestigium);
}


/* ==================================================
 * CONVEXUM CUM CONVEXO
 * ================================================== */

/* productum in loco scriptum: idem ac stereometria_productum, octetum
 * pro octeto, sed sine vocatione - circuli infra milies id quaerunt */
#define PRODUCTUM(p, q) \
    ((p)->x * (q)->x + (p)->y * (q)->y + (p)->z * (q)->z)

/* ut stereometria_quaternio_vertere, eodem ordine terminorum */
interior StereometriaVector
_vertere (
         constans StereometriaQuaternio* q,
            constans StereometriaVector* v)
{
    StereometriaVector r;
                   f32 x = (q->y * v->z - q->z * v->y) * 2.0f;
                   f32 y = (q->z * v->x - q->x * v->z) * 2.0f;
                   f32 z = (q->x * v->y - q->y * v->x) * 2.0f;

    r.x = v->x + x * q->w + (q->y * z - q->z * y);
    r.y = v->y + y * q->w + (q->z * x - q->x * z);
    r.z = v->z + z * q->w + (q->x * y - q->y * x);
    redde r;
}

/* anguli soli: ad axem prioris gradus fere sufficiunt */
interior vacuum
_solidum_parare (
    constans CorporaConvexum* c,
       constans CorporaSitus* situs,    /* NIHIL: basis ipsa */
                     Solidum* s)
{
    i32 i;

    s->forma   = c;
    s->anguli  = c->anguli;
    s->medium  = c->medium;
    si (!situs)
    {
        redde;
    }
    s->anguli = s->loci;
    s->medium = corpora_situs_punctum(situs, c->medium);
    per (i = ZEPHYRUM; i < c->angulorum; i++)
    {
        StereometriaVector p = _vertere(&situs->versio, &c->anguli[i]);

        s->loci[i].x = p.x + situs->positio.x;
        s->loci[i].y = p.y + situs->positio.y;
        s->loci[i].z = p.z + situs->positio.z;
    }
}

interior vacuum
_faciem_parare (
    constans CorporaSitus* situs,
                  Solidum* s,
                      i32  i)
{
    constans CorporaFacies* facies = &s->forma->facies[i];

    s->normales[i]    = facies->normalis;
    s->distantiae[i]  = facies->distantia;
    si (situs)
    {
        s->normales[i]    = _vertere(&situs->versio, &facies->normalis);
        s->distantiae[i] += PRODUCTUM(&s->normales[i], &situs->positio);
    }
}

interior StereometriaVector
_costa (
    constans Solidum* s,
                 i32  i)
{
     constans CorporaCosta* c = &s->forma->costae[i];
    constans StereometriaVector* a = &s->anguli[c->a];
    constans StereometriaVector* b = &s->anguli[c->b];
             StereometriaVector  e;

    e.x = b->x - a->x;
    e.y = b->y - a->y;
    e.z = b->z - a->z;
    redde e;
}

/* quantum @alterum supra faciem @i stet; *infimus: angulus eius
 * primus qui minimum tenet */
interior f32
_separatio_faciei (
    constans Solidum* s,
                 i32  i,
    constans Solidum* alterum,
                 i32* infimus)
{
    constans StereometriaVector* n        = &s->normales[i];
    constans StereometriaVector* p        = alterum->anguli;
                            i32  numerus  = alterum->forma->angulorum;
                            f32  minimum;
                            i32  k;

    *infimus  = ZEPHYRUM;
    minimum   = PRODUCTUM(n, p);
    per (k = I; k < numerus; k++)
    {
        f32 d = PRODUCTUM(n, p + k);

        si (d < minimum)
        {
            minimum   = d;
            *infimus  = k;
        }
    }
    redde minimum - s->distantiae[i];
}

/* costae i (A) et k (B) faciem summae Minkowskianae faciunt si arcus
 * normalium earum in sphaera se secant; tum separatio et axis (ab A ad
 * B, unitaria). FALSUM: hoc par nihil dicit */
interior b32
_separatio_costarum (
            constans Solidum* a,
                         i32  i,
    constans StereometriaVector* e,       /* costa i */
            constans Solidum* b,
                         i32  k,
    constans StereometriaVector* g,       /* costa k */
          StereometriaVector* axis,
                         f32* separatio)
{
          constans CorporaCosta* p = &a->forma->costae[i];
          constans CorporaCosta* q = &b->forma->costae[k];
             StereometriaVector  m;
                            f32  q_prima;
                            f32  q_altera;
                            f32  p_prima;
                            f32  p_altera;
                            f32  m_m;

    q_prima   = PRODUCTUM(&b->normales[q->facies[ZEPHYRUM]], e);
    q_altera  = PRODUCTUM(&b->normales[q->facies[I]], e);
    si (!(q_prima * q_altera < 0.0f))
    {
        redde FALSUM;
    }
    p_prima   = PRODUCTUM(&a->normales[p->facies[ZEPHYRUM]], g);
    p_altera  = PRODUCTUM(&a->normales[p->facies[I]], g);
    si (!(p_prima * p_altera < 0.0f) || !(q_prima * p_altera < 0.0f))
    {
        redde FALSUM;
    }
    m    = stereometria_crux(*e, *g);
    m_m  = stereometria_productum(m, m);
    si (m_m <= COSTAE_PARALLELAE * PRODUCTUM(e, e) * PRODUCTUM(g, g))
    {
        redde FALSUM;
    }
    m = stereometria_scalare(m, 1.0f / (f32)sqrt((f64)m_m));
    si (stereometria_productum(m, stereometria_subtrahere(
        a->anguli[p->a], a->medium)) < 0.0f)
    {
        m = stereometria_scalare(m, -1.0f);
    }
    *axis       = m;
    *separatio  = stereometria_productum(m, stereometria_subtrahere(
        b->anguli[q->a], a->anguli[p->a]));
    redde VERUM;
}

/* costae quae axem optimum dare possunt */
nomen structura {
    StereometriaVector vectores[CORPORA_COSTAE_MAXIMAE];
                    i8 costae[CORPORA_COSTAE_MAXIMAE];
                   i32 numerus;
} Electae;

/* Facies cuius separatio maxima est (prima inter pares).
 *
 * Angulus unus alterius solidi faciei cuique limitem dat: separatio
 * eius infra testem numquam stat. Facies quarum limes optimam non
 * attingit omittuntur; fructus idem ac omnibus computatis (@tarde) */
interior vacuum
_facies_iudicare (
    constans Solidum* s,
    constans Solidum* alterum,
                 b32  tarde,
             Limites* limites,
            Iudicium* optima)
{
    constans StereometriaVector* testis;
             StereometriaVector  ad;
                            f32  separatio;
                            f32  minimum;
                            i32  numerus = s->forma->facierum;
                            i32  infimus;
                            i32  i;

    /* testis primus: angulus alterius ad medium huius versus */
    ad       = stereometria_subtrahere(alterum->medium, s->medium);
    infimus  = ZEPHYRUM;
    minimum  = PRODUCTUM(&ad, alterum->anguli);
    per (i = I; i < alterum->forma->angulorum; i++)
    {
        separatio = PRODUCTUM(&ad, &alterum->anguli[i]);
        si (separatio < minimum)
        {
            minimum  = separatio;
            infimus  = i;
        }
    }
    testis         = &alterum->anguli[infimus];
    optima->index  = ZEPHYRUM;
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        limites->primi[i] = PRODUCTUM(&s->normales[i], testis)
            - s->distantiae[i];
        si (limites->primi[i] > limites->primi[optima->index])
        {
            optima->index = i;
        }
    }
    optima->separatio = _separatio_faciei(s, optima->index, alterum,
        &infimus);
    testis = &alterum->anguli[infimus];
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        f32 limes = PRODUCTUM(&s->normales[i], testis)
            - s->distantiae[i];

        limites->alterius[i] = limes;
        limes = limites->primi[i] < limes ? limites->primi[i] : limes;
        si (!tarde && limes < optima->separatio)
        {
            perge;
        }
        separatio = _separatio_faciei(s, i, alterum, &infimus);
        si (   separatio > optima->separatio
            || (separatio >= optima->separatio && i < optima->index))
        {
            optima->separatio  = separatio;
            optima->index      = i;
        }
    }
}

/* Axis costarum inter normales duarum facierum costae iacet, ergo
 * separatio eius infra maiorem duorum limitum testis EIUSDEM stat, dum
 * is negativus est. Costae infra @limen omittuntur */
interior vacuum
_costas_eligere (
    constans Solidum* s,
    constans Limites* limites,
                 f32  limen,
             Electae* electae)
{
    i32 i;

    electae->numerus = ZEPHYRUM;
    per (i = ZEPHYRUM; i < s->forma->costarum; i++)
    {
        constans i8* facies = s->forma->costae[i].facies;

        si (   (limites->primi[facies[ZEPHYRUM]] < limen
            && limites->primi[facies[I]] < limen)
            || (limites->alterius[facies[ZEPHYRUM]] < limen
            && limites->alterius[facies[I]] < limen))
        {
            perge;
        }
        electae->costae[electae->numerus]    = (i8)i;
        electae->vectores[electae->numerus]  = _costa(s, i);
        electae->numerus++;
    }
}

/* angulus polygoni incisi: costae quae intrat et exit */
nomen structura {
    StereometriaVector locus;
                   i32 intrans;
                   i32 exiens;
} Incisus;

/* faciem @basis solidi @s pro base, solidum @alterum inciditur.
 *
 * FALSUM: formae se penetrant sed punctum profundissimum iuxta faciem,
 * non supra eam, iacet. Si @ultima, additur tamen et VERUM redditur */
interior b32
_facies_incidere (
    constans Solidum* s,
                 i32  basis,
    constans Solidum* alterum,
                 f32  separatio,
                 f32  margo,
                 i32  genus,
                 b32  ultima,
             Fructus* f)
{
    constans CorporaConvexum* c = s->forma;
    constans CorporaConvexum* g = alterum->forma;
      constans CorporaFacies* incidens;
          StereometriaVector  n = s->normales[basis];
                     Incisus  tabulae[II][ANGULI_INCISI];
                         i32  numerus;
                         i32  hic;
                         i32  index;
                         i32  i;
                         i32  k;

    index = ZEPHYRUM;
    per (i = I; i < g->facierum; i++)
    {
        si (stereometria_productum(n, alterum->normales[i])
            < stereometria_productum(n, alterum->normales[index]))
        {
            index = i;
        }
    }
    incidens  = &g->facies[index];
    numerus   = (i32)incidens->numerus;
    hic       = ZEPHYRUM;
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        tabulae[ZEPHYRUM][i].locus    =
            alterum->anguli[g->orae[incidens->initium + i]];
        tabulae[ZEPHYRUM][i].intrans  = i == ZEPHYRUM ? numerus - I
            : i - I;
        tabulae[ZEPHYRUM][i].exiens   = i;
    }
    per (k = ZEPHYRUM; k < (i32)c->facies[basis].numerus
        && numerus > ZEPHYRUM; k++)
    {
        constans Incisus* prius = tabulae[hic];
                 Incisus* novum = tabulae[I - hic];
      StereometriaVector  initium;
      StereometriaVector  m;
                     f32  a;
                     i32  novi;

        m     = _lateris_normalis(s->anguli, c, basis, k, n, &initium);
        novi  = ZEPHYRUM;
        a     = stereometria_productum(m, stereometria_subtrahere(
            prius[ZEPHYRUM].locus, initium));
        per (i = ZEPHYRUM; i < numerus; i++)
        {
            i32 sequens = i + I == numerus ? ZEPHYRUM : i + I;
            f32 b = stereometria_productum(m, stereometria_subtrahere(
                prius[sequens].locus, initium));

            si (a <= 0.0f && novi < ANGULI_INCISI)
            {
                novum[novi++] = prius[i];
            }
            si (((a <= 0.0f) != (b <= 0.0f)) && novi < ANGULI_INCISI)
            {
                novum[novi].locus = _secundum(prius[i].locus,
                    stereometria_subtrahere(prius[sequens].locus,
                    prius[i].locus), a / (a - b));
                novum[novi].intrans = a <= 0.0f ? prius[i].exiens
                    : LATUS + k;
                novum[novi].exiens  = a <= 0.0f ? LATUS + k
                    : prius[sequens].intrans;
                novi++;
            }
            a = b;
        }
        numerus  = novi;
        hic      = I - hic;
    }
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        constans Incisus* p = &tabulae[hic][i];
                     f32  altitudo = stereometria_productum(n, p->locus)
                         - s->distantiae[basis];

        si (altitudo <= margo)
        {
            _punctum_ponere(f, _secundum(p->locus, n, altitudo
                * -0.5f), altitudo, genus | (basis << XVIII)
                | (index << XII) | (p->intrans << VI) | p->exiens);
        }
    }
    /* formae se penetrant: punctum profundissimum adesse debet */
    si (separatio <= 0.0f)
    {
        i32 extremus;

        per (i = ZEPHYRUM; i < f->numerus; i++)
        {
            si (f->puncta[i].spatium <= separatio + PRAELATIO
                * (c->mensura < g->mensura ? c->mensura : g->mensura))
            {
                redde VERUM;
            }
        }
        si (!ultima)
        {
            redde FALSUM;
        }
        extremus = ZEPHYRUM;
        per (i = I; i < g->angulorum; i++)
        {
            si (stereometria_productum(n, alterum->anguli[i])
                < stereometria_productum(n, alterum->anguli[extremus]))
            {
                extremus = i;
            }
        }
        _punctum_ponere(f, _secundum(alterum->anguli[extremus], n,
            separatio * -0.5f), separatio, VESTIGIUM_EXTREMUS
            | (genus == VESTIGIUM_FACIES_B ? (I << XX) : ZEPHYRUM)
            | (basis << VIII) | extremus);
    }
    redde VERUM;
}

interior vacuum
_memorare (
    CorporaTactusMemoria* memoria,
             CorporaAxis  axis,
                     i32  a,
                     i32  b)
{
    si (memoria)
    {
        memoria->axis  = axis;
        memoria->a     = a;
        memoria->b     = b;
    }
}

/* separatio axis prioris. FALSUM si iam non valet */
interior b32
_separatio_prior (
    constans CorporaTactusMemoria* memoria,
            constans CorporaSitus* relativus,
                          Solidum* a,
                          Solidum* b,
               StereometriaVector* axis,
                              f32* separatio)
{
    StereometriaVector e;
    StereometriaVector g;
                   i32 infimus;
                   i32 i;

    si (   memoria->axis == CORPORA_AXIS_FACIES_A
        && memoria->a < a->forma->facierum)
    {
        _faciem_parare(NIHIL, a, memoria->a);
        *separatio = _separatio_faciei(a, memoria->a, b, &infimus);
        redde VERUM;
    }
    si (   memoria->axis == CORPORA_AXIS_FACIES_B
        && memoria->a < b->forma->facierum)
    {
        _faciem_parare(relativus, b, memoria->a);
        *separatio = _separatio_faciei(b, memoria->a, a, &infimus);
        redde VERUM;
    }
    si (   memoria->axis != CORPORA_AXIS_COSTAE
        || memoria->a >= a->forma->costarum
        || memoria->b >= b->forma->costarum)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < II; i++)
    {
        _faciem_parare(NIHIL, a, (i32)a->forma->costae[memoria->a]
            .facies[i]);
        _faciem_parare(relativus, b, (i32)b->forma->costae[memoria->b]
            .facies[i]);
    }
    e = _costa(a, memoria->a);
    g = _costa(b, memoria->b);
    redde _separatio_costarum(a, memoria->a, &e, b, memoria->b, &g, axis,
        separatio);
}

/* puncta secundum axem electum. FALSUM: axis punctum profundissimum
 * non habet (numquam si @ultima) */
interior b32
_axem_exsequi (
        constans Solidum* a,
        constans Solidum* b,
    CorporaTactusMemoria  electa,
      StereometriaVector  axis,         /* costarum */
                     f32  separatio,
                     f32  praelatio,
                     f32  margo,
                     b32  ultima,
                 Fructus* f)
{
    StereometriaVector p;
    StereometriaVector q;
    StereometriaVector r;
    StereometriaVector e;
    StereometriaVector g;
                   f32 s;
                   f32 t;
                   f32 distantia;

    si (electa.axis == CORPORA_AXIS_FACIES_A)
    {
        f->normalis = a->normales[electa.a];
        redde _facies_incidere(a, electa.a, b, separatio, margo,
            VESTIGIUM_FACIES_A, ultima, f);
    }
    si (electa.axis == CORPORA_AXIS_FACIES_B)
    {
        f->normalis = stereometria_scalare(b->normales[electa.a],
            -1.0f);
        redde _facies_incidere(b, electa.a, a, separatio, margo,
            VESTIGIUM_FACIES_B, ultima, f);
    }
    p = a->anguli[a->forma->costae[electa.a].a];
    q = b->anguli[b->forma->costae[electa.b].a];
    e = _costa(a, electa.a);
    g = _costa(b, electa.b);
    _segmenta_proxima(p, e, q, g, &s, &t);
    p            = _secundum(p, e, s);
    q            = _secundum(q, g, t);
    r            = stereometria_subtrahere(q, p);
    distantia    = stereometria_longitudo(r);
    f->normalis  = axis;
    si (   separatio <= 0.0f && !ultima
        && distantia > praelatio - separatio)
    {
        redde FALSUM;    /* costae se non decussant */
    }
    si (separatio <= 0.0f || distantia <= margo)
    {
        _punctum_ponere(f, stereometria_miscere(p, q, 0.5f), separatio,
            VESTIGIUM_COSTAE | (electa.a << VIII) | electa.b);
    }
    redde VERUM;
}

interior vacuum
_convexa (
    constans CorporaConvexum* forma_a,
    constans CorporaConvexum* forma_b,
       constans CorporaSitus* relativus,
                         f32  margo,
        CorporaTactusMemoria* memoria,
                         b32  tarde,
                     Fructus* f)
{
                 Solidum a;
                 Solidum b;
                Iudicium facies_a;
                Iudicium facies_b;
                 Limites limites_a;
                 Limites limites_b;
                 Electae electae_a;
                 Electae electae_b;
    CorporaTactusMemoria optima;
      StereometriaVector axis;
      StereometriaVector axis_prior;
      StereometriaVector axis_costarum;
                     f32 separatio;
                     f32 prior;
                     f32 costarum;
                     f32 praelatio;
                     f32 maxima;
                     f32 limen;
                     b32 valet;
                     i32 costa_a;
                     i32 costa_b;
                     i32 i;
                     i32 k;

    _solidum_parare(forma_a, NIHIL, &a);
    _solidum_parare(forma_b, relativus, &b);
    axis        = stereometria_vector(0.0f, 1.0f, 0.0f);
    axis_prior  = axis;
    prior       = 0.0f;
    valet       = memoria && _separatio_prior(memoria, relativus, &a,
        &b, &axis_prior, &prior);
    si (valet && prior > margo)
    {
        redde;    /* idem axis adhuc separat */
    }
    per (i = ZEPHYRUM; i < forma_a->facierum; i++)
    {
        _faciem_parare(NIHIL, &a, i);
    }
    _facies_iudicare(&a, &b, tarde, &limites_a, &facies_a);
    si (facies_a.separatio > margo)
    {
        _memorare(memoria, CORPORA_AXIS_FACIES_A, facies_a.index,
            ZEPHYRUM);
        redde;
    }
    per (i = ZEPHYRUM; i < forma_b->facierum; i++)
    {
        _faciem_parare(relativus, &b, i);
    }
    _facies_iudicare(&b, &a, tarde, &limites_b, &facies_b);
    si (facies_b.separatio > margo)
    {
        _memorare(memoria, CORPORA_AXIS_FACIES_B, facies_b.index,
            ZEPHYRUM);
        redde;
    }
    /* costae solum valent si omnem faciem superant: infra id quaerere
     * nihil mutat */
    costarum  = facies_a.separatio > facies_b.separatio
        ? facies_a.separatio : facies_b.separatio;
    costa_a   = ZEPHYRUM;
    costa_b   = ZEPHYRUM;
    limen     = (costarum < 0.0f ? costarum : 0.0f) - LIMINIS_MARGO
        * (forma_a->mensura + forma_b->mensura);
    _costas_eligere(&a, &limites_a, tarde ? -MARGO_MAXIMA : limen,
        &electae_a);
    _costas_eligere(&b, &limites_b, tarde ? -MARGO_MAXIMA : limen,
        &electae_b);
    per (i = ZEPHYRUM; i < electae_a.numerus; i++)
    {
        per (k = ZEPHYRUM; k < electae_b.numerus; k++)
        {
            StereometriaVector m;

            si (   _separatio_costarum(&a, (i32)electae_a.costae[i],
                &electae_a.vectores[i], &b, (i32)electae_b.costae[k],
                &electae_b.vectores[k], &m, &separatio)
                && separatio > costarum)
            {
                costarum  = separatio;
                axis      = m;
                costa_a   = (i32)electae_a.costae[i];
                costa_b   = (i32)electae_b.costae[k];
            }
        }
    }
    si (costarum > margo)
    {
        _memorare(memoria, CORPORA_AXIS_COSTAE, costa_a, costa_b);
        redde;
    }
    /* facies costis, A ipsi B praefertur nisi alia manifeste melior */
    praelatio = PRAELATIO * (forma_a->mensura < forma_b->mensura
        ? forma_a->mensura : forma_b->mensura);
    optima.axis  = CORPORA_AXIS_FACIES_A;
    optima.a     = facies_a.index;
    optima.b     = ZEPHYRUM;
    separatio    = facies_a.separatio;
    maxima       = separatio;
    si (facies_b.separatio > separatio + praelatio)
    {
        optima.axis  = CORPORA_AXIS_FACIES_B;
        optima.a     = facies_b.index;
        separatio    = facies_b.separatio;
    }
    si (costarum > separatio + praelatio)
    {
        optima.axis  = CORPORA_AXIS_COSTAE;
        optima.a     = costa_a;
        optima.b     = costa_b;
        separatio    = costarum;
    }
    maxima = facies_b.separatio > maxima ? facies_b.separatio : maxima;
    maxima = costarum > maxima ? costarum : maxima;
    axis_costarum = axis;
    si (valet && maxima <= prior + praelatio)
    {
        optima     = *memoria;
        separatio  = prior;
        axis       = axis_prior;
    }
    si (!_axem_exsequi(&a, &b, optima, axis, separatio, praelatio,
        margo,
        FALSUM, f))
    {
        /* praelatio fefellit: axis vere optimus */
        optima.axis  = CORPORA_AXIS_COSTAE;
        optima.a     = costa_a;
        optima.b     = costa_b;
        si (facies_a.separatio >= maxima)
        {
            optima.axis  = CORPORA_AXIS_FACIES_A;
            optima.a     = facies_a.index;
            optima.b     = ZEPHYRUM;
        }
        alioquin si (facies_b.separatio >= maxima)
        {
            optima.axis  = CORPORA_AXIS_FACIES_B;
            optima.a     = facies_b.index;
            optima.b     = ZEPHYRUM;
        }
        f->numerus = ZEPHYRUM;
        _axem_exsequi(&a, &b, optima, axis_costarum, maxima, praelatio,
            margo, VERUM, f);
    }
    si (memoria)
    {
        *memoria = optima;
    }
}


/* ==================================================
 * PUNCTA PAUCA
 * ================================================== */

/* area duplex trianguli a b p circa n, cum signo */
interior f32
_area_signata (
    StereometriaVector n,
    StereometriaVector a,
    StereometriaVector b,
    StereometriaVector p)
{
    redde stereometria_productum(n, stereometria_crux(
        stereometria_subtrahere(b, a), stereometria_subtrahere(p, a)));
}

/* ad IV puncta: profundissimum, remotissimum ab eo, area maxima, et
 * quod plurimum extra triangulum addit. Ordo polygoni manet */
interior vacuum
_minuere (
    Fructus* f)
{
         b32 electa[ANGULI_INCISI];
         s32 q[IV];
         f32 maxima;
         i32 i;
         i32 scripta;

    si (f->numerus <= CORPORA_TACTUS_PUNCTA_MAXIMA)
    {
        redde;
    }
    q[ZEPHYRUM]  = ZEPHYRUM;
    q[I]         = -I;
    q[II]        = -I;
    q[III]       = -I;
    per (i = I; i < f->numerus; i++)
    {
        si (f->puncta[i].spatium < f->puncta[q[ZEPHYRUM]].spatium)
        {
            q[ZEPHYRUM] = (s32)i;
        }
    }
    maxima = 0.0f;
    per (i = ZEPHYRUM; i < f->numerus; i++)
    {
        StereometriaVector r = stereometria_subtrahere(
            f->puncta[i].locus, f->puncta[q[ZEPHYRUM]].locus);

        si (stereometria_productum(r, r) > maxima)
        {
            maxima  = stereometria_productum(r, r);
            q[I]    = (s32)i;
        }
    }
    maxima = 0.0f;
    per (i = ZEPHYRUM; i < f->numerus && q[I] >= ZEPHYRUM; i++)
    {
        f32 area = _area_signata(f->normalis,
            f->puncta[q[ZEPHYRUM]].locus, f->puncta[q[I]].locus,
            f->puncta[i].locus);

        si ((f32)fabs((f64)area) > (f32)fabs((f64)maxima))
        {
            maxima  = area;
            q[II]   = (s32)i;
        }
    }
    si (q[II] >= ZEPHYRUM)
    {
        f32 sensus = maxima > 0.0f ? -1.0f : 1.0f;

        maxima = 0.0f;
        per (i = ZEPHYRUM; i < f->numerus; i++)
        {
            i32 k;

            per (k = ZEPHYRUM; k < III; k++)
            {
                f32 area = sensus * _area_signata(f->normalis,
                    f->puncta[q[k]].locus, f->puncta[q[k == II
                    ? ZEPHYRUM : k + I]].locus, f->puncta[i].locus);

                si (area > maxima)
                {
                    maxima = area;
                    q[III] = (s32)i;
                }
            }
        }
    }
    memset(electa, ZEPHYRUM, magnitudo(electa));
    per (i = ZEPHYRUM; i < IV; i++)
    {
        si (q[i] >= ZEPHYRUM)
        {
            electa[q[i]] = VERUM;
        }
    }
    scripta = ZEPHYRUM;
    per (i = ZEPHYRUM; i < f->numerus; i++)
    {
        si (electa[i])
        {
            f->puncta[scripta++] = f->puncta[i];
        }
    }
    f->numerus = scripta;
}


/* ==================================================
 * INTERFACIES
 * ================================================== */

interior b32
_quaerere (
       constans CorporaForma* forma_a,
       constans CorporaSitus* situs_a,
       constans CorporaForma* forma_b,
       constans CorporaSitus* situs_b,
                         f32  margo,
        CorporaTactusMemoria* memoria,
                         b32  tarde,
               CorporaTactus* tactus)
{
    constans CorporaSitus* basis;
             CorporaSitus  relativus;
                  Fructus  f;
                      b32  versa;
                      i32  i;

    si (!tactus)
    {
        redde FALSUM;
    }
    memset(tactus, ZEPHYRUM, magnitudo(*tactus));
    si (   !situs_a || !situs_b || !corpora_forma_valida(forma_a)
        || !corpora_forma_valida(forma_b) || !(margo >= 0.0f)
        || !(margo <= MARGO_MAXIMA))
    {
        redde FALSUM;
    }
    f.numerus   = ZEPHYRUM;
    f.normalis  = stereometria_vector(0.0f, 1.0f, 0.0f);
    /* genus minus primum: rotundum ante convexum */
    versa = forma_a->genus > forma_b->genus;
    si (versa)
    {
        constans CorporaForma* forma = forma_a;
        constans CorporaSitus* situs = situs_a;

        forma_a = forma_b;
        situs_a = situs_b;
        forma_b = forma;
        situs_b = situs;
    }
    si (forma_a->genus == CORPORA_CONVEXUM)
    {
        basis      = situs_a;
        relativus  = corpora_situs_relativus(situs_a, situs_b);
        _convexa(forma_a->convexum, forma_b->convexum, &relativus,
            margo, memoria, tarde, &f);
    }
    alioquin
    {
        StereometriaVector p;
        StereometriaVector u;

        basis      = situs_b;
        relativus  = corpora_situs_relativus(situs_b, situs_a);
        p          = corpora_situs_punctum(&relativus, forma_a->a);
        u          = forma_a->genus == CORPORA_SPHAERA
            ? stereometria_vector(0.0f, 0.0f, 0.0f)
            : stereometria_quaternio_vertere(relativus.versio,
            stereometria_subtrahere(forma_a->b, forma_a->a));
        si (forma_b->genus == CORPORA_CONVEXUM)
        {
            _rotundum_convexum(forma_b->convexum, p, u,
                forma_a->radius, margo, &f);
        }
        alioquin
        {
            _rotunda(p, u, forma_a->radius, forma_b->a,
                forma_b->genus == CORPORA_SPHAERA
                ? stereometria_vector(0.0f, 0.0f, 0.0f)
                : stereometria_subtrahere(forma_b->b, forma_b->a),
                forma_b->radius, margo, &f);
        }
    }
    si (f.numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    _minuere(&f);
    tactus->normalis = stereometria_quaternio_vertere(basis->versio,
        versa ? stereometria_scalare(f.normalis, -1.0f) : f.normalis);
    tactus->punctorum = f.numerus;
    per (i = ZEPHYRUM; i < f.numerus; i++)
    {
        tactus->puncta[i].locus = corpora_situs_punctum(basis,
            f.puncta[i].locus);
        tactus->puncta[i].profunditas  = -f.puncta[i].spatium;
        tactus->puncta[i].vestigium    = f.puncta[i].vestigium;
    }
    redde VERUM;
}

b32
corpora_tactus_quaerere (
       constans CorporaForma* forma_a,
       constans CorporaSitus* situs_a,
       constans CorporaForma* forma_b,
       constans CorporaSitus* situs_b,
                         f32  margo,
        CorporaTactusMemoria* memoria,
               CorporaTactus* tactus)
{
    redde _quaerere(forma_a, situs_a, forma_b, situs_b, margo, memoria,
        FALSUM, tactus);
}

b32
corpora_tactus_tarde (
       constans CorporaForma* forma_a,
       constans CorporaSitus* situs_a,
       constans CorporaForma* forma_b,
       constans CorporaSitus* situs_b,
                         f32  margo,
        CorporaTactusMemoria* memoria,
               CorporaTactus* tactus)
{
    redde _quaerere(forma_a, situs_a, forma_b, situs_b, margo, memoria,
        VERUM, tactus);
}
