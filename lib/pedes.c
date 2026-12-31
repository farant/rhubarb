/* pedes.c - vide pedes.h */

#include "pedes.h"
#include "artus.h"
#include <math.h>
#include <string.h>

/* omnia in unitatibus mundi (figura circa II alta) */
#define PASSUS_SOLI     0.25f   /* inter puncta explorata */
#define SURSUM_MAXIMUM  0.65f   /* altius: murus est, non solum */
#define DEORSUM_MAXIMUM 0.75f   /* humilius: praecipitium est */
#define SALTUS_MINIMUS  0.02f
#define PELVIS_SURSUM   0.30f   /* in scalis descendens */
#define PELVIS_DEORSUM  0.60f
#define LONGE           2.0f    /* quadro uno: figura alio translata */
#define PROSPECTUS      0.08f   /* secundae */
#define PES_NIMIUS      40.0f   /* sic non it sed transfertur */
#define PES_CELER       1.5f    /* pes qui sic it volat */
#define ELATUS_TOTUS    0.25f

/* celeritates per secundam */
#define PES_ASCENDIT    28.0f
#define PES_DESCENDIT   18.0f
#define PLANTA_VERTITUR 16.0f
#define PELVIS_SEQUITUR 11.0f
#define CLIVI_BASIS     0.75f   /* ante et post: clivus medius */
#define PONDUS_ORITUR   10.0f
#define PONDUS_OCCIDIT  25.0f

#define PELVIS_MOTA     0.4f    /* pars a pede imo ad summum */
#define PELVIS_IACENS   0.55f   /* pars quietis: figura iacet */

/* pes in positura data, mundi */
nomen structura {
    f32 x;           /* tali */
    f32 z;
    f32 d_x;         /* directio digitorum, unitas */
    f32 d_z;
    f32 calx;        /* a talo secundum eam: negativa */
    f32 digiti;
    f32 elatio;      /* plantae imae supra planitiem */
} Vestigium;

vacuum
pedes_initiare (
    Pedes* p)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
}

interior f32
_finire (
    f32 a,
    f32 minimum,
    f32 maximum)
{
    redde a < minimum ? minimum : a > maximum ? maximum : a;
}

/* pars quam celeritas @c tempore @dt absumit */
interior f32
_pars (
    f32 c,
    f32 dt)
{
    redde 1.0f - (f32)exp(-(f64)(c * dt));
}

interior vacuum
_vestigium_legere (
              constans Sceletus* s,
    constans StereometriaMatrix* matrices,
    constans StereometriaMatrix* locatio,
                            f32  scala,
                            i32  latus,
                      Vestigium* v)
{
          constans f32* e = matrices[s->nodi[SCELETUS_PES + latus]].e;
    StereometriaVector  talus = stereometria_punctum_transformare(
        *locatio, stereometria_vector(e[XII], e[XIII], e[XIV]), NIHIL);
    StereometriaVector retro    = talus;
    StereometriaVector ante     = talus;
                   f32 imum     = 1.0e9f;
                   f32 z_retro  = 1.0e9f;
                   f32 z_ante   = -1.0e9f;
                   f32 longa;
                   i32 k;

    per (k = ZEPHYRUM; k < s->solearum[latus]; k++)
    {
        StereometriaVector q = sceletus_soleam_locare(s, matrices,
            latus, k);

        imum = q.y < imum ? q.y : imum;
        si (q.z < z_retro)
        {
            z_retro  = q.z;
            retro    = q;
        }
        si (q.z > z_ante)
        {
            z_ante  = q.z;
            ante    = q;
        }
    }
    v->x       = talus.x;
    v->z       = talus.z;
    v->d_x     = locatio->e[VIII] / scala;
    v->d_z     = locatio->e[X] / scala;
    v->calx    = 0.0f;
    v->digiti  = 0.0f;
    v->elatio  = 0.0f;
    si (s->solearum[latus] == ZEPHYRUM)
    {
        redde;
    }
    v->elatio = imum * scala;
    retro = stereometria_punctum_transformare(*locatio, retro,
        NIHIL);
    ante = stereometria_punctum_transformare(*locatio, ante,
        NIHIL);
    longa      = (f32)sqrt((f64)((ante.x - retro.x) * (ante.x - retro.x)
        + (ante.z - retro.z) * (ante.z - retro.z)));
    si (longa > 0.02f)
    {
        v->d_x = (ante.x - retro.x) / longa;
        v->d_z = (ante.z - retro.z) / longa;
    }
    v->calx = (retro.x - talus.x) * v->d_x + (retro.z - talus.z)
        * v->d_z;
    v->digiti = (ante.x - talus.x) * v->d_x + (ante.z - talus.z)
        * v->d_z;
}

/* an solum secundum (d_x, d_z) gradibus constet: 0 clivus aequus .. 1
 * scalae. In clivo differentiae vicinae pares sunt, in scalis alia
 * nulla, alia magna */
interior f32
_scalas_iudicare (
    PedesSolum  solum,
        vacuum* ctx,
           f32  x,
           f32  z,
           f32  d_x,
           f32  d_z)
{
    f32 minima  = 1.0e9f;
    f32 maxima  = 0.0f;
    f32 prior   = 0.0f;
    b32 adest   = FALSUM;
    s32 k;

    per (k = -II; k <= II; k++)
    {
        f32 a = (f32)k * PASSUS_SOLI;
        f32 y;

        si (!solum(ctx, x + d_x * a, z + d_z * a, VERUM, &y))
        {
            adest = FALSUM;
            perge;
        }
        si (adest)
        {
            f32 d = (f32)fabs((f64)(y - prior));

            /* murus aut praecipitium scalae non sunt */
            si (d < SURSUM_MAXIMUM)
            {
                minima = d < minima ? d : minima;
                maxima = d > maxima ? d : maxima;
            }
        }
        prior = y;
        adest = VERUM;
    }
    redde minima > maxima ? 0.0f
        : _finire((maxima - 1.5f * minima - 0.13f) / 0.12f, 0.0f, 1.0f);
}

/* altitudo in puncto, si pes ibi stare potest */
interior b32
_solum_pedi (
    PedesSolum  solum,
        vacuum* ctx,
           f32  x,
           f32  z,
           b32  gradatim,
           f32  planities,
           f32* y)
{
    redde solum(ctx, x, z, gradatim, y)
        && *y <= planities + SURSUM_MAXIMUM
        && *y >= planities - DEORSUM_MAXIMUM;
}

interior vacuum
_pedem_explorare (
              PedesPes* q,
    constans Vestigium* v,
            PedesSolum  solum,
                vacuum* ctx,
                   f32  planities,
                   f32  dt,
    StereometriaVector* normalis)
{
    f32 lenis = planities;
    f32 summa = -1.0e9f;
    f32 a;
    f32 b;
    f32 g_x = 0.0f;
    f32 g_z = 0.0f;
    f32 y;
    f32 trans;
    f32 a_x = 0.0f;
    f32 a_z = 0.0f;
    i32 k;

    q->scalae  = _scalas_iudicare(solum, ctx, v->x, v->z, v->d_x,
        v->d_z);
    trans      = _scalas_iudicare(solum, ctx, v->x, v->z, v->d_z,
        -v->d_x);
    q->scalae  = trans > q->scalae ? trans : q->scalae;
    si (_solum_pedi(solum, ctx, v->x, v->z, FALSUM, planities, &y))
    {
        lenis = y;
    }
    si (   _solum_pedi(solum, ctx, v->x + 0.2f, v->z, FALSUM, planities,
            &a)
        && _solum_pedi(solum, ctx, v->x - 0.2f, v->z, FALSUM, planities,
            &b))
    {
        g_x = (a - b) / 0.4f;
    }
    si (   _solum_pedi(solum, ctx, v->x, v->z + 0.2f, FALSUM, planities,
            &a)
        && _solum_pedi(solum, ctx, v->x, v->z - 0.2f, FALSUM, planities,
            &b))
    {
        g_z = (a - b) / 0.4f;
    }
    si (q->scalae > 0.0f)
    {
        /* calx, medium, digiti; volans etiam quo mox veniet */
        si (dt > 0.0f)
        {
            a_x  = (v->x - q->x) / dt;
            a_z  = (v->z - q->z) / dt;
            y    = (f32)sqrt((f64)(a_x * a_x + a_z * a_z));
            y    = y < PES_CELER || y > PES_NIMIUS ? 0.0f : PROSPECTUS;
            a_x  *= y;
            a_z  *= y;
        }
        per (k = ZEPHYRUM; k < V; k++)
        {
            f32 l = k == ZEPHYRUM ? v->calx
                : k == I ? (v->calx + v->digiti) * 0.5f : v->digiti;
            f32 t = k < III ? 0.0f : ((f32)k - 2.0f) * 0.5f;

            si (   _solum_pedi(solum, ctx, v->x + v->d_x * l + a_x * t,
                v->z + v->d_z * l + a_z * t, VERUM, planities, &y)
                && y > summa)
            {
                summa = y;
            }
        }
        si (summa > -1.0e8f)
        {
            lenis += (summa - lenis) * q->scalae;
        }
    }
    g_x          *= 1.0f - q->scalae;
    g_z          *= 1.0f - q->scalae;
    normalis->x  = -g_x;
    normalis->y  = 1.0f;
    normalis->z  = -g_z;
    si (q->x != v->x || q->z != v->z || q->y != lenis)
    {
        /* quod clivus non explicat saltus est: non statim monstratur */
        f32 saltus = lenis - q->y - g_x * (v->x - q->x) - g_z * (v->z
            - q->z);

        si ((f32)fabs((f64)saltus) > SALTUS_MINIMUS)
        {
            q->error -= saltus;
        }
    }
    q->x = v->x;
    q->z = v->z;
    q->y = lenis;
}

/* pondus, translatio, saltus figurae; VERUM: status ab initio */
interior b32
_figuram_sequi (
    Pedes* p,
      f32  x,
      f32  y,
      f32  z,
      b32  in_solo,
      f32  dt)
{
    b32 nova = !p->notum || (f32)fabs((f64)(x - p->x))
        + (f32)fabs((f64)(z - p->z)) + (f32)fabs((f64)(y - p->y))
            > LONGE;

    si (nova)
    {
        pedes_initiare(p);
        p->notum   = VERUM;
        p->pondus  = in_solo ? 1.0f : 0.0f;
        p->pelvis  = y;
    }
    alioquin
    {
        p->pondus += ((in_solo ? 1.0f : 0.0f) - p->pondus)
            * _pars(in_solo ? PONDUS_ORITUR : PONDUS_OCCIDIT, dt);
        si (!in_solo)
        {
            p->pelvis += y - p->y;
        }
    }
    p->x = x;
    p->y = y;
    p->z = z;
    redde nova;
}

b32
pedes_aptare (
                       Pedes* p,
           constans Sceletus* s,
          StereometriaMatrix* matrices,
 constans StereometriaMatrix* locatio,
                  PedesSolum  solum,
                      vacuum* ctx,
                         b32  in_solo,
                         f32  dt)
{
    constans f32* e = locatio->e;
             f32  scala = (f32)sqrt((f64)(e[IV] * e[IV] + e[V] * e[V]
                 + e[VI] * e[VI]));
                   f32 v_x = 0.0f;
                   f32 v_z = 0.0f;
                   f32 altitudines[SCELETUS_LATERA];
                   f32 imum;
                   f32 summum;
                   f32 meta;
                   f32 mota;
                   b32 nova;
                   i32 k;
    StereometriaVector normales[SCELETUS_LATERA];

    dt = _finire(dt, 0.0f, 0.1f);
    si (   s->nodi[SCELETUS_PES] < ZEPHYRUM
        || s->nodi[SCELETUS_PES_DEXTER] < ZEPHYRUM
        || s->nodi[SCELETUS_CRUS] < ZEPHYRUM || !(scala > 1.0e-6f)
        || e[V] < 0.999f * scala)
    {
        p->notum = FALSUM;
        redde FALSUM;
    }
    /* figura iacens aut volutata pedibus non nititur */
    in_solo = in_solo && matrices[s->nodi[SCELETUS_CRUS]].e[XIII]
        > PELVIS_IACENS * s->quies[s->nodi[SCELETUS_CRUS]].e[XIII];
    si (p->notum && dt > 0.0f)
    {
        v_x = (e[XII] - p->x) / dt;
        v_z = (e[XIV] - p->z) / dt;
    }
    mota  = _finire(((f32)sqrt((f64)(v_x * v_x + v_z * v_z)) - 0.3f)
        / 1.5f, 0.0f, 1.0f);
    nova  = _figuram_sequi(p, e[XII], e[XIII], e[XIV], in_solo, dt);
    si (p->pondus < 0.01f && !in_solo)
    {
        /* solum iterum tactum pedes ibi inveniet ubi est */
        p->notum = FALSUM;
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < SCELETUS_LATERA; k++)
    {
                  PedesPes* q = &p->pes[k];
                 Vestigium  v;
        StereometriaVector  n;
                       f32  tactus;

        _vestigium_legere(s, matrices, locatio, scala, k, &v);
        _pedem_explorare(q, &v, solum, ctx, e[XIII], nova ? 0.0f
            : dt, &n);
        si (nova)
        {
            q->error     = 0.0f;
            q->normalis  = stereometria_vector(0.0f, 1.0f, 0.0f);
        }
        q->error -= q->error * _pars(q->error < 0.0f ? PES_ASCENDIT
            : PES_DESCENDIT, dt);
        /* planta in aere paulatim ut cyclus vult */
        tactus  = 1.0f - _finire(v.elatio / ELATUS_TOTUS, 0.0f, 1.0f);
        n.x     *= tactus;
        n.z     *= tactus;
        q->normalis = stereometria_addere(q->normalis,
            stereometria_scalare(stereometria_subtrahere(n,
                q->normalis), nova ? 1.0f
                : _pars(PLANTA_VERTITUR, dt)));
        altitudines[k] = _finire(q->y + q->error - e[XIII],
            -DEORSUM_MAXIMUM, SURSUM_MAXIMUM);
        /* mundi in figuram */
        normales[k].x = (q->normalis.x * e[ZEPHYRUM] + q->normalis.y
            * e[I] + q->normalis.z * e[II]) / scala;
        normales[k].y = (q->normalis.x * e[IV] + q->normalis.y * e[V]
            + q->normalis.z * e[VI]) / scala;
        normales[k].z = (q->normalis.x * e[VIII] + q->normalis.y * e[IX]
            + q->normalis.z * e[X]) / scala;
    }
    imum    = altitudines[ZEPHYRUM] < altitudines[I]
        ? altitudines[ZEPHYRUM] : altitudines[I];
    summum  = altitudines[ZEPHYRUM] < altitudines[I] ? altitudines[I]
        : altitudines[ZEPHYRUM];
    meta    = e[XIII] + imum + (summum - imum) * PELVIS_MOTA * mota;
    /* pelvis clivo MEDIO fertur: per scalas aequabiliter, non per
     * gradus */
    si (!nova)
    {
        f32 longa = (f32)sqrt((f64)(v_x * v_x + v_z * v_z));
        f32 a;
        f32 b;

        si (longa > 0.3f)
        {
            f32 x = v_x / longa * CLIVI_BASIS;
            f32 z = v_z / longa * CLIVI_BASIS;

            si (   solum(ctx, e[XII] + x, e[XIV] + z, FALSUM, &a)
                && solum(ctx, e[XII] - x, e[XIV] - z, FALSUM, &b)
                && (f32)fabs((f64)(a - b)) < 3.0f * CLIVI_BASIS)
            {
                p->pelvis += (a - b) / (2.0f * CLIVI_BASIS) * longa
                    * dt;
            }
        }
    }
    p->pelvis = nova ? meta : p->pelvis + (meta - p->pelvis)
        * _pars(PELVIS_SEQUITUR, dt);
    p->pelvis = _finire(p->pelvis, e[XIII] - PELVIS_DEORSUM, e[XIII]
        + PELVIS_SURSUM);
    per (k = ZEPHYRUM; k < SCELETUS_LATERA; k++)
    {
        altitudines[k] /= scala;
    }
    artus_pedes_ponere(s, matrices, altitudines, (p->pelvis - e[XIII])
        / scala, normales, p->pondus);
    redde VERUM;
}
