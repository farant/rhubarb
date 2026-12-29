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
#include "corpora_vector_interna.h"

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
        axis = _vector(1.0f, 0.0f, 0.0f);
    }
    alioquin si (fabs((f64)u.y) <= fabs((f64)u.z))
    {
        axis = _vector(0.0f, 1.0f, 0.0f);
    }
    alioquin
    {
        axis = _vector(0.0f, 0.0f, 1.0f);
    }
    redde stereometria_normalizare(_crux(u, axis));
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
    StereometriaVector r    = _subtrahere(p, q);
                   f32 u_u  = _productum(u, u);
                   f32 v_v  = _productum(v, v);
                   f32 u_v  = _productum(u, v);
                   f32 u_r  = _productum(u, r);
                   f32 v_r  = _productum(v, r);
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
    n          = _subtrahere(b, a);
    distantia  = stereometria_longitudo(n);
    si (distantia - radius_p - radius_q > margo)
    {
        redde;
    }
    u_u  = _productum(u, u);
    v_v  = _productum(v, v);
    c    = _crux(u, v);
    si (distantia > 1.0e-6f * (radius_p + radius_q))
    {
        n = _scalare(n, 1.0f / distantia);
        /* segmenta interiora fere se secantia: differentia parva
         * directionem male dat, productum directionum bene */
        si (   distantia < 0.01f * (radius_p + radius_q) && s > 0.0f
            && s < 1.0f && t > 0.0f && t < 1.0f
            && _productum(c, c) > PARALLELUM * u_u * v_v)
        {
            StereometriaVector m = stereometria_normalizare(c);

            n = _productum(m, n) < 0.0f ? _scalare(m, -1.0f) : m;
        }
    }
    alioquin
    {
        /* media segmenta se secant: normalis certa eligitur */
        distantia = 0.0f;
        si (   u_u > 0.0f && v_v > 0.0f
            && _productum(c, c) > PARALLELUM * u_u * v_v)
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
            n = _vector(0.0f, 1.0f, 0.0f);
        }
        si (_productum(n, _subtrahere(
            _secundum(q, v, 0.5f), _secundum(p, u, 0.5f))) < 0.0f)
        {
            n = _scalare(n, -1.0f);
        }
    }
    f->normalis = n;
    /* capsulae fere parallelae iuxta: duo puncta in finibus partis
     * communis */
    si (   u_u > 0.0f && v_v > 0.0f
        && _productum(c, c) <= PARALLELUM * u_u * v_v)
    {
        f32 t_q = _productum(_subtrahere(q, p),
            u) / u_u;
        f32 t_v            = t_q + _productum(v, u) / u_u;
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
                t = _artare(_productum(
                    _subtrahere(a, q), v) / v_v);
                b = _secundum(q, v, t);
                spatium = _productum(n,
                    _subtrahere(b, a)) - radius_p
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
    redde _crux(_subtrahere(finis, *initium),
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
        si (_productum(m, _subtrahere(p,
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
        a = _productum(m, _subtrahere(p,
            initium));
        d = _productum(m, u);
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
    numerus = _productum(u, u) > 0.0f ? II : I;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector s = _secundum(p, u, fines[k]);
                       f32 altitudo = _productum(n, s)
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
        f32 a = _productum(c->facies[i].normalis, p)
            - c->facies[i].distantia;
        f32 d = _productum(c->facies[i].normalis, u);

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
    StereometriaVector q = _addere(p, u);
    StereometriaVector normalis_costae;
              Iudicium facies;
              Iudicium costa;
                   i32 i;
                   i32 k;

    facies.separatio  = -MARGO_MAXIMA;
    facies.index      = ZEPHYRUM;
    costa             = facies;
    normalis_costae   = _vector(0.0f, 0.0f, 0.0f);
    per (i = ZEPHYRUM; i < c->facierum; i++)
    {
        f32 a = _productum(c->facies[i].normalis, p);
        f32 b = _productum(c->facies[i].normalis, q);

        a = (a < b ? a : b) - c->facies[i].distantia;
        si (a > facies.separatio)
        {
            facies.separatio  = a;
            facies.index      = i;
        }
    }
    per (i = ZEPHYRUM; i < c->costarum
        && _productum(u, u) > 0.0f; i++)
    {
        StereometriaVector a = c->anguli[c->costae[i].a];
        StereometriaVector e = _subtrahere(
            c->anguli[c->costae[i].b], a);
        StereometriaVector m    = _crux(u, e);
                       f32 m_m  = _productum(m, m);
                       f32 finis;
                       f32 separatio;

        si (m_m <= COSTAE_PARALLELAE * _productum(u, u)
            * _productum(e, e))
        {
            perge;
        }
        m = _scalare(m, 1.0f / (f32)sqrt((f64)m_m));
        si (_productum(m, _subtrahere(a,
            c->medium)) < 0.0f)
        {
            m = _scalare(m, -1.0f);
        }
        finis      = _productum(m, a);
        separatio  = _productum(m, p) - finis;
        si (separatio <= costa.separatio)
        {
            perge;
        }
        /* costa extrema esse debet secundum m */
        per (k = ZEPHYRUM; k < c->angulorum; k++)
        {
            si (_productum(m, c->anguli[k]) > finis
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
        StereometriaVector e = _subtrahere(
            c->anguli[c->costae[costa.index].b], a);
                       f32 s;
                       f32 t;

        _segmenta_proxima(p, u, a, e, &s, &t);
        f->normalis = _scalare(normalis_costae, -1.0f);
        _punctum_ponere(f, _secundum(_secundum(p, u, s),
            normalis_costae, -(costa.separatio + radius) * 0.5f),
            costa.separatio - radius, VESTIGIUM_ROTUNDI_COSTA
            | costa.index);
        redde;
    }
    f->normalis = _scalare(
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
                       b32 finis  = _productum(n, u) < 0.0f;

        _punctum_ponere(f, _secundum(finis ? q : p, n,
            -(facies.separatio + radius) * 0.5f),
            facies.separatio - radius, VESTIGIUM_ROTUNDI_FACIES
            | (facies.index << VIII) | (finis ? I : ZEPHYRUM));
    }
}

/* segmentum p + u contra costam @i: quadratum distantiae */
interior f32
_ad_costam (
    constans CorporaConvexum* c,
                         i32  i,
          StereometriaVector  p,
          StereometriaVector  u,
          StereometriaVector* proximum,
          StereometriaVector* normalis)
{
    StereometriaVector a = c->anguli[c->costae[i].a];
    StereometriaVector e = _subtrahere(c->anguli[c->costae[i].b], a);
                   f32 s;
                   f32 t;

    _segmenta_proxima(p, u, a, e, &s, &t);
    *proximum = _secundum(p, u, s);
    *normalis = _subtrahere(*proximum, _secundum(a, e, t));
    redde _productum(*normalis, *normalis);
}

/* Costae quae segmento proximae esse possunt, ordine suo.
 *
 * Directio quaevis unitaria distantiae limitem inferiorem dat: imum
 * segmenti minus summum costae. Directio bona ex costa optima iam
 * inventa sumitur; costae cuius limes distantiam iam inventam superat
 * omittuntur. @minimum: quadratum distantiae per facies inventae */
interior i32
_costas_proximas (
    constans CorporaConvexum* c,
          StereometriaVector  p,
          StereometriaVector  u,
                         f32  minimum,
                          i8* electae)
{
    StereometriaVector n = _subtrahere(_secundum(p, u, 0.5f),
        c->medium);
                   f32 altitudines[CORPORA_ANGULI_MAXIMI];
                   f32 laxitas = LIMINIS_MARGO * c->mensura;
                   f32 imum;
                   f32 limes;
                   i32 numerus;
                   i32 circuitus;
                   i32 i;

    imum = 0.0f;
    per (circuitus = ZEPHYRUM; circuitus < III; circuitus++)
    {
                       f32 longitudo = (f32)sqrt((f64)_productum(n, n));
                       f32 optimus = MARGO_MAXIMA;
                       i32 optima = ZEPHYRUM;
        StereometriaVector proximum;
        StereometriaVector normalis;
                       f32 quadratum;

        si (!(longitudo > 1.0e-6f * c->mensura))
        {
            per (i = ZEPHYRUM; i < c->costarum; i++)
            {
                electae[i] = (i8)i;
            }
            redde c->costarum;
        }
        n      = _scalare(n, 1.0f / longitudo);
        limes  = _productum(n, u);
        imum   = _productum(n, p) + (limes < 0.0f ? limes : 0.0f);
        per (i = ZEPHYRUM; i < c->angulorum; i++)
        {
            altitudines[i] = _productum(n, c->anguli[i]);
        }
        si (circuitus == II)
        {
            frange;
        }
        per (i = ZEPHYRUM; i < c->costarum; i++)
        {
            f32 a = altitudines[c->costae[i].a];
            f32 b = altitudines[c->costae[i].b];

            limes = imum - (a > b ? a : b);
            si (limes < optimus)
            {
                optimus  = limes;
                optima   = i;
            }
        }
        quadratum  = _ad_costam(c, optima, p, u, &proximum, &normalis);
        minimum    = quadratum < minimum ? quadratum : minimum;
        n          = normalis;
    }
    limes    = (f32)sqrt((f64)minimum) + laxitas;
    numerus  = ZEPHYRUM;
    per (i = ZEPHYRUM; i < c->costarum; i++)
    {
        f32 a = altitudines[c->costae[i].a];
        f32 b = altitudines[c->costae[i].b];

        si (imum - (a > b ? a : b) <= limes)
        {
            electae[numerus++] = (i8)i;
        }
    }
    redde numerus;
}

/* normalis a rotundo ad convexum */
interior vacuum
_rotundum_convexum (
    constans CorporaConvexum* c,
          StereometriaVector  p,
          StereometriaVector  u,
                         f32  radius,
                         f32  margo,
                         b32  tarde,
                     Fructus* f)
{
                    i8 electae[CORPORA_COSTAE_MAXIMAE];
                   i32 numerus;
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
                : _addere(p, u);

            d = _productum(c->facies[i].normalis, s)
                - c->facies[i].distantia;
            si (   d > 0.0f && d * d < minimum
                && _supra_faciem(c, i, s))
            {
                minimum   = d * d;
                proximum  = s;
                normalis   = _scalare(
                    c->facies[i].normalis, d);
                vestigium  = VESTIGIUM_ROTUNDI_FACIES | (i << VIII) | k;
            }
        }
    }
    si (tarde)
    {
        per (i = ZEPHYRUM; i < c->costarum; i++)
        {
            electae[i] = (i8)i;
        }
        numerus = c->costarum;
    }
    alioquin
    {
        numerus = _costas_proximas(c, p, u, minimum, electae);
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector s;
        StereometriaVector r;

        i = (i32)electae[k];
        d = _ad_costam(c, i, p, u, &s, &r);
        si (d < minimum)
        {
            minimum    = d;
            proximum   = s;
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
    normalis = _scalare(normalis, 1.0f / d);
    /* capsula in facie fere iacens: duo puncta */
    facies = ZEPHYRUM;
    per (i = I; i < c->facierum; i++)
    {
        si (_productum(c->facies[i].normalis, normalis)
            > _productum(c->facies[facies].normalis,
            normalis))
        {
            facies = i;
        }
    }
    {
        StereometriaVector n    = c->facies[facies].normalis;
                       f32 u_n  = _productum(u, n);
                       f32 u_u  = _productum(u, u);
                       f32 imum = _productum(n, p)
                           + (u_n < 0.0f ? u_n : 0.0f)
                           - c->facies[facies].distantia;

        /* normalis faciei fere aeque bene separare debet: caput ultra
         * oram demissum id vetat */
        si (   imum >= d - PRAELATIO * c->mensura
            && u_u > 0.0f
            && u_n * u_n < IACENS_SINUS * IACENS_SINUS * u_u
            && _productum(n, normalis) > IACENS_COSINUS)
        {
            f->normalis = _scalare(n, -1.0f);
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
    f->normalis = _scalare(normalis, -1.0f);
    _punctum_ponere(f, _secundum(proximum, normalis, -(d + radius)
        * 0.5f), d - radius, vestigium);
}


/* ==================================================
 * CONVEXUM CUM CONVEXO
 * ================================================== */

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
        StereometriaVector p = _vertere(situs->versio, c->anguli[i]);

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
        s->normales[i]    = _vertere(situs->versio, facies->normalis);
        s->distantiae[i]  += _productum(s->normales[i], situs->positio);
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
    minimum   = _productum(*n, p[ZEPHYRUM]);
    per (k = I; k < numerus; k++)
    {
        f32 d = _productum(*n, p[k]);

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

    q_prima   = _productum(b->normales[q->facies[ZEPHYRUM]], *e);
    q_altera  = _productum(b->normales[q->facies[I]], *e);
    si (!(q_prima * q_altera < 0.0f))
    {
        redde FALSUM;
    }
    p_prima   = _productum(a->normales[p->facies[ZEPHYRUM]], *g);
    p_altera  = _productum(a->normales[p->facies[I]], *g);
    si (!(p_prima * p_altera < 0.0f) || !(q_prima * p_altera < 0.0f))
    {
        redde FALSUM;
    }
    m    = _crux(*e, *g);
    m_m  = _productum(m, m);
    si (m_m <= COSTAE_PARALLELAE * _productum(*e, *e)
        * _productum(*g, *g))
    {
        redde FALSUM;
    }
    m = _scalare(m, 1.0f / (f32)sqrt((f64)m_m));
    si (_productum(m, _subtrahere(
        a->anguli[p->a], a->medium)) < 0.0f)
    {
        m = _scalare(m, -1.0f);
    }
    *axis       = m;
    *separatio  = _productum(m, _subtrahere(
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
    ad       = _subtrahere(alterum->medium, s->medium);
    infimus  = ZEPHYRUM;
    minimum  = _productum(ad, alterum->anguli[ZEPHYRUM]);
    per (i = I; i < alterum->forma->angulorum; i++)
    {
        separatio = _productum(ad, alterum->anguli[i]);
        si (separatio < minimum)
        {
            minimum = separatio;
            infimus = i;
        }
    }
    testis         = &alterum->anguli[infimus];
    optima->index  = ZEPHYRUM;
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        limites->primi[i] = _productum(s->normales[i], *testis)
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
        f32 limes = _productum(s->normales[i], *testis)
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
        si (_productum(n, alterum->normales[i])
            < _productum(n, alterum->normales[index]))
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
        a     = _productum(m, _subtrahere(
            prius[ZEPHYRUM].locus, initium));
        per (i = ZEPHYRUM; i < numerus; i++)
        {
            i32 sequens = i + I == numerus ? ZEPHYRUM : i + I;
            f32 b = _productum(m, _subtrahere(
                prius[sequens].locus, initium));

            si (a <= 0.0f && novi < ANGULI_INCISI)
            {
                novum[novi++] = prius[i];
            }
            si (((a <= 0.0f) != (b <= 0.0f)) && novi < ANGULI_INCISI)
            {
                novum[novi].locus = _secundum(prius[i].locus,
                    _subtrahere(prius[sequens].locus,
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
                     f32  altitudo = _productum(n, p->locus)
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
            si (_productum(n, alterum->anguli[i])
                < _productum(n, alterum->anguli[extremus]))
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
        || memoria->a    >= a->forma->costarum
        || memoria->b    >= b->forma->costarum)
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
    redde _separatio_costarum(a, memoria->a, &e, b, memoria->b, &g,
        axis,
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
        f->normalis = _scalare(b->normales[electa.a],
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
    r            = _subtrahere(q, p);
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
    axis        = _vector(0.0f, 1.0f, 0.0f);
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
    costa_a = ZEPHYRUM;
    costa_b = ZEPHYRUM;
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
    redde _productum(n, _crux(
        _subtrahere(b, a), _subtrahere(p, a)));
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
        StereometriaVector r = _subtrahere(
            f->puncta[i].locus, f->puncta[q[ZEPHYRUM]].locus);

        si (_productum(r, r) > maxima)
        {
            maxima  = _productum(r, r);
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
    f.normalis  = _vector(0.0f, 1.0f, 0.0f);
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
            ? _vector(0.0f, 0.0f, 0.0f)
            : _vertere(relativus.versio,
            _subtrahere(forma_a->b, forma_a->a));
        si (forma_b->genus == CORPORA_CONVEXUM)
        {
            _rotundum_convexum(forma_b->convexum, p, u,
                forma_a->radius, margo, tarde, &f);
        }
        alioquin
        {
            _rotunda(p, u, forma_a->radius, forma_b->a,
                forma_b->genus == CORPORA_SPHAERA
                ? _vector(0.0f, 0.0f, 0.0f)
                : _subtrahere(forma_b->b, forma_b->a),
                forma_b->radius, margo, &f);
        }
    }
    si (f.numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    _minuere(&f);
    tactus->normalis = _vertere(basis->versio,
        versa ? _scalare(f.normalis, -1.0f) : f.normalis);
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

/* quam longe forma secundum @directionem mundi pateat */
interior f32
_extremum (
    constans CorporaForma* forma,
    constans CorporaSitus* situs,
       StereometriaVector  directio)
{
    StereometriaVector d = _vertere(stereometria_quaternio_coniugare(
        situs->versio), directio);
                   f32 summa = _productum(directio, situs->positio);
                   f32 a;
                   f32 b;

    si (forma->genus == CORPORA_CONVEXUM)
    {
        redde summa + _productum(d, forma->convexum->anguli[
            corpora_convexum_extremus(forma->convexum, d)]);
    }
    a = _productum(d, forma->a);
    b = _productum(d, forma->b);
    redde summa + (a > b ? a : b) + forma->radius;
}

f32
corpora_tactus_separatio (
    constans CorporaForma* forma_a,
    constans CorporaSitus* situs_a,
    constans CorporaForma* forma_b,
    constans CorporaSitus* situs_b,
       StereometriaVector* normalis)
{
          CorporaSitus relativus;
               Solidum a;
               Solidum b;
              Iudicium facies_a;
              Iudicium facies_b;
               Limites limites;
    StereometriaVector n;
    StereometriaVector e;
    StereometriaVector g;
    StereometriaVector m;
                   f32 maxima;
                   f32 separatio;
                   i32 i;
                   i32 k;

    si (   forma_a->genus != CORPORA_CONVEXUM
        || forma_b->genus != CORPORA_CONVEXUM)
    {
        CorporaTactus tactus;

        si (!corpora_tactus_quaerere(forma_a, situs_a, forma_b, situs_b,
            MARGO_MAXIMA, NIHIL, &tactus))
        {
            *normalis = _vector(0.0f, 1.0f, 0.0f);
            redde 0.0f;
        }
        /* axis quilibet limitem inferiorem dat: extrema ambarum
         * secundum eum */
        *normalis = tactus.normalis;
        redde -_extremum(forma_b, situs_b, _scalare(tactus.normalis,
            -1.0f)) - _extremum(forma_a, situs_a, tactus.normalis);
    }
    relativus = corpora_situs_relativus(situs_a, situs_b);
    _solidum_parare(forma_a->convexum, NIHIL, &a);
    _solidum_parare(forma_b->convexum, &relativus, &b);
    per (i = ZEPHYRUM; i < a.forma->facierum; i++)
    {
        _faciem_parare(NIHIL, &a, i);
    }
    per (i = ZEPHYRUM; i < b.forma->facierum; i++)
    {
        _faciem_parare(&relativus, &b, i);
    }
    _facies_iudicare(&a, &b, FALSUM, &limites, &facies_a);
    _facies_iudicare(&b, &a, FALSUM, &limites, &facies_b);
    n       = a.normales[facies_a.index];
    maxima  = facies_a.separatio;
    si (facies_b.separatio > maxima)
    {
        n       = _scalare(b.normales[facies_b.index], -1.0f);
        maxima  = facies_b.separatio;
    }
    per (i = ZEPHYRUM; i < a.forma->costarum; i++)
    {
        e = _costa(&a, i);
        per (k = ZEPHYRUM; k < b.forma->costarum; k++)
        {
            g = _costa(&b, k);
            si (   _separatio_costarum(&a, i, &e, &b, k, &g, &m,
                &separatio) && separatio > maxima)
            {
                maxima  = separatio;
                n       = m;
            }
        }
    }
    *normalis = _vertere(situs_a->versio, n);
    redde maxima;
}
