/* castella_herbae.c - herbae in summis muris fractis; vide caput */

#include "castella_herbae.h"
#include "fixus.h"
#include "muri.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define DUO_PI          6.2831853f
#define SEMEN_HERBARUM  0x48455242U
/* quot ordines sub summo pristino murus fractus esse debeat */
#define FRACTURA        III
/* herba in caemento paulum sedet */
#define MERSIO          0.12f
/* quota pars lectorum aetate plena herbam ferat (per sortem) */
#define COPIA           0.7f
#define SORTES_LECTI    CASTELLA_HERBAE_SORTES

/* fortuitum [0, 1) */
interior f32
_sors (
    i32 a,
    i32 b,
    i32 s)
{
    redde (f32)(fixus_dispersio(a, b, s) >> XVI) / 65536.0f;
}

/* quanta pars herbarum aetate crescat: 0 ante aetatem primam, I ab
 * aetate VIII */
interior f32
_vigor_aetatis (
    s32 aetas)
{
    f32 v;

    si (aetas < CASTELLA_HERBAE_AETAS_PRIMA)
    {
        redde 0.0f;
    }
    v = (f32)(aetas - CASTELLA_HERBAE_AETAS_PRIMA + I) / 6.0f;
    redde v > 1.0f ? 1.0f : v;
}

/* ordo lecti columnae k, aut -I: summa cellula media stans, si murus
 * ibi satis fractus est et supra humum */
interior s32
_lectus (
    constans Murus* m,
               s32  k)
{
    s32 h;

    per (h = m->ordines - I; h >= ZEPHYRUM; h--)
    {
        constans MuriLocus* p = &m->locus[h & I][k];
                        i8  status;

        si (h >= p->summum)
        {
            perge;
        }
        status = m->status[muri_cellula(m, h, k, I)];
        si (status == MURI_STANS || status == MURI_SEPULTA)
        {
            si (h < p->summum - FRACTURA && h >= p->humus)
            {
                redde h;
            }
            redde -I;
        }
    }
    redde -I;
}

/* caespes aut filix: laminae circa punctum */
interior vacuum
_herbam_addere (
    StatuaStructor* s,
               s32  materia,
               b32  filix,
               f32  x,
               f32  y,
               f32  z,
               f32  mensura,
               i32  sors)
{
    StereometriaVector medium = stereometria_vector(x, y, z);
                   s32 q;

    per (q = ZEPHYRUM; q < CASTELLA_HERBAE_LAMINAE; q++)
    {
        i32 sors_laminae = fixus_dispersio(sors, (i32)q,
            SEMEN_HERBARUM);
        f32 angulus = DUO_PI * ((f32)q + _sors(sors_laminae, I,
            SEMEN_HERBARUM)) / (f32)CASTELLA_HERBAE_LAMINAE;
        f32 alta  = mensura * (filix ? 0.60f : 0.55f)
            * (0.7f + 0.6f * _sors(sors_laminae, II, SEMEN_HERBARUM));
        f32 lata  = (filix ? 0.13f : 0.075f)
            * (0.8f + 0.4f * _sors(sors_laminae, III, SEMEN_HERBARUM));
        /* filix late arcuatur, caespes paene rectus stat */
        f32 foras = alta * (filix ? 0.9f : 0.15f + 0.4f
            * _sors(sors_laminae, IV, SEMEN_HERBARUM));
        f32 d_x = (f32)cos((f64)angulus);
        f32 d_z = (f32)sin((f64)angulus);

        statua_structor_triangulum(s, materia,
            stereometria_vector(x - d_z * lata, y - MERSIO,
                z + d_x * lata),
            stereometria_vector(x + d_z * lata, y - MERSIO,
                z - d_x * lata),
            stereometria_vector(x + d_x * foras,
                y + alta * (filix ? 0.6f : 1.0f), z + d_z * foras),
            medium, NIHIL);
    }
}

Statua*
castella_herbae_struere (
               Piscina* piscina,
    constans Castellum* castellum,
                   s32  aetas,
                   i32  semen,
  CastellaHerbaeNumeri* numeri)
{
    CastellaHerbaeNumeri  n;
          StatuaStructor* s;
                     f32  vigor = _vigor_aetatis(aetas);
                     s32  caespes;
                     s32  filix;
                     s32  i;

    memset(&n, ZEPHYRUM, magnitudo(n));
    si (numeri)
    {
        *numeri = n;
    }
    si (!piscina || !castellum || !(vigor > 0.0f))
    {
        redde NIHIL;
    }
    s = statua_structor_creare(piscina);
    si (!s)
    {
        redde NIHIL;
    }
    caespes  = statua_structor_materia(s, 118.0f, 132.0f, 62.0f, VERUM);
    filix    = statua_structor_materia(s, 58.0f, 104.0f, 50.0f, VERUM);
    si (   caespes < ZEPHYRUM || filix < ZEPHYRUM
        || !statua_structor_materiam_ventilare(s, caespes, 0.0f, 1.0f)
        || !statua_structor_materiam_ventilare(s, filix, 0.0f, 1.0f))
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < castellum->opera_numerus; i++)
    {
        constans Murus* m = castellum->opera[i].murus;
                   s32  k;

        si (!m || !m->via || !m->status)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
                           s32  h = _lectus(m, k);
            constans MuriLocus* p;
                           f32  crassitudo;
                           f32  umor;
                           i32  sors;
                           s32  q;

            si (h < ZEPHYRUM)
            {
                perge;
            }
            n.lecti++;
            p           = &m->locus[h & I][k];
            crassitudo  = (f32)m->via->segmenta[p->segmentum]
                .crassitudo;
            /* facies exterior a sole aversa: 0 aprica .. I umbrosa
             * (n intro monstrat; septentrio -z) */
            umor  = 0.5f + 0.5f * (f32)p->n_z;
            sors  = fixus_dispersio((i32)(i * 9000 + h * 300),
                (i32)k, semen ^ SEMEN_HERBARUM);
            per (q = ZEPHYRUM; q < SORTES_LECTI; q++)
            {
                i32 sors_herbae = fixus_dispersio(sors, (i32)q,
                    SEMEN_HERBARUM);
                f32 altum;
                f32 secundum;
                b32 est_filix;

                si (_sors(sors_herbae, I, SEMEN_HERBARUM)
                    >= COPIA * vigor)
                {
                    perge;
                }
                altum     = crassitudo * (0.25f + 0.5f
                    * _sors(sors_herbae, II, SEMEN_HERBARUM));
                secundum  = (_sors(sors_herbae, III, SEMEN_HERBARUM)
                    - 0.5f) * (f32)m->passus;
                est_filix = umor > 0.6f && q % II == I;
                _herbam_addere(s, est_filix ? filix : caespes,
                    est_filix,
                    (f32)p->x + (f32)p->n_x * altum
                        - (f32)p->n_z * secundum,
                    (f32)(m->basis + h + I),
                    (f32)p->z + (f32)p->n_z * altum
                        + (f32)p->n_x * secundum,
                    0.8f + 0.6f * _sors(sors_herbae, IV,
                        SEMEN_HERBARUM),
                    sors_herbae);
                si (est_filix)
                {
                    n.filices++;
                }
                alioquin
                {
                    n.caespites++;
                }
            }
        }
    }
    n.triangula = statua_structor_triangula(s);
    si (numeri)
    {
        *numeri = n;
    }
    si (n.triangula == ZEPHYRUM)
    {
        redde NIHIL;
    }
    redde statua_structor_finire(s);
}
