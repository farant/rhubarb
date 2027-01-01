/* probatio_ambulator_viatores.c - viatores prope personam: in dextra
 * eunt, ante personam stant et tabulam assequuntur, nemo salit */

#include "latina.h"
#include "credo.h"
#include "ambulator_viatores.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define U         ORBIS_VIARUM_UNITAS
#define SECUNDAE  1200.0f
#define DT        0.05f
#define LATUS     256
#define CELLAE    1024      /* per latus, quarta pars unitatis */
#define PROCUL    110.0f

nomen structura {
    OrbisViaePunctum  puncta[VI];
            OrbisVia  viae[II];
         OrbisBivium  bivia[III];
           OrbisViae  v;
       TerrenumRegio  regio;
       AmbulatorViae  viae_ludi;
         MundusSolum* solum;
} Campus;

interior f32
_planum (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 5.0f;
}

/* solum planum LATUS x LATUS in altitudine V */
interior MundusSolum*
_solum_planum (
    CredoContextus* c)
{
    MundusSolum* s = (MundusSolum*)piscina_allocare_ordinatum(
        c->piscina, magnitudo(MundusSolum), VIII);
            i32 n = CELLAE * CELLAE;
            i32 k;

    CREDO_NECESSE(s != NIHIL);
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->latitudo  = CELLAE;
    s->altitudo  = CELLAE;
    s->genera    = (i8*)piscina_allocare(c->piscina, n);
    s->altitudines  = (f32*)piscina_allocare_ordinatum(c->piscina,
        n * magnitudo(f32), IV);
    CREDO_NECESSE(s->genera != NIHIL && s->altitudines != NIHIL);
    memset(s->genera, (integer)MUNDUS_SOLUM_GRESSIBILE, n);
    per (k = ZEPHYRUM; k < n; k++)
    {
        s->altitudines[k] = 5.0f;
    }
    redde s;
}

/* via plana ab (30, 60) ad (200, 100), in medio bivium */
interior vacuum
_campum (
    CredoContextus* c,
            Campus* m)
{
    hic_manens constans s32 LOCA[VI][II] = {
        { 30, 60 }, { 70, 64 }, { 110, 80 },
        { 200, 100 }, { 150, 90 }, { 110, 80 }
    };
    s32 k;

    memset(m, ZEPHYRUM, magnitudo(*m));
    per (k = ZEPHYRUM; k < VI; k++)
    {
        m->puncta[k].x = LOCA[k][ZEPHYRUM] * U;
        m->puncta[k].z = LOCA[k][I] * U;
    }
    /* secunda retro iacet: directio viae itineri contraria */
    per (k = ZEPHYRUM; k < II; k++)
    {
        m->viae[k].primum   = k * III;
        m->viae[k].numerus  = III;
        m->viae[k].genus    = ORBIS_VIA_STRATA;
        m->viae[k].caput    = k * II;
        m->viae[k].finis    = I;
    }
    m->bivia[ZEPHYRUM].locus  = ZEPHYRUM;
    m->bivia[I].locus         = -I;
    m->bivia[II].locus        = I;
    m->v.puncta               = m->puncta;
    m->v.punctorum            = VI;
    m->v.viae                 = m->viae;
    m->v.viarum               = II;
    m->v.bivia                = m->bivia;
    m->v.biviorum             = III;

    m->regio = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
    m->regio.fundamentum.altitudo = _planum;
    m->viae_ludi.viae = &m->v;
    m->viae_ludi.finium = II;
    m->viae_ludi.fines[ZEPHYRUM].pondus = C;
    m->viae_ludi.fines[I].pondus = C;
    m->viae_ludi.solum = terrenum_vias_parare(c->piscina, &m->regio,
        &m->v, ZEPHYRUM, ZEPHYRUM, LATUS);
    CREDO_NECESSE(m->viae_ludi.solum != NIHIL);
    m->solum = _solum_planum(c);
    CREDO_NECESSE(m->solum != NIHIL);
}

interior vacuum
_sectio_gradus (
    CredoContextus* c)
{
               Campus  m;
    AmbulatorViatores* v = (AmbulatorViatores*)
        piscina_allocare_ordinatum(c->piscina,
            magnitudo(AmbulatorViatores), XVI);
                  f32 prior_x[XII];
                  f32 prior_z[XII];
                  b32 visi[XII];
                  f32 maximus  = 0.0f;
                  s32 dextri   = ZEPHYRUM;
                  s32 omnes    = ZEPHYRUM;
                  s32 n;
                  s32 k;

    CREDO_NECESSE(v != NIHIL);
    _campum(c, &m);
    CREDO_NECESSE(ambulator_viatores_parare(v, c->piscina,
        &m.viae_ludi, III, XII));
    CREDO_AEQUALIS_S32(v->viatores->viatorum, XII);
    memset(visi, ZEPHYRUM, magnitudo(visi));
    per (n = ZEPHYRUM; n < 12000; n++)
    {
        f32 t = 8.0f + (f32)n * DT * 24.0f / SECUNDAE;

        (vacuum)ambulator_viatores_gradui(v, m.solum, t, SECUNDAE, XII,
            PROCUL, 5.0f, PROCUL + XXX, DT);
        per (k = ZEPHYRUM; k < XII; k++)
        {
            constans AmbulatorViatorVisus* q = &v->visus[k];

            si (q->videtur && visi[k])
            {
                f32 d_x  = q->x - prior_x[k];
                f32 d_z  = q->z - prior_z[k];
                f32 d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

                maximus = d > maximus ? d : maximus;
                si (d > 0.02f)
                {
                    /* via media: z = 60 .. 100 crescens cum x; dextra
                     * eunti versus +x est +z */
                    f32 media = q->x < 70.0f
                        ? 60.0f + (q->x - 30.0f) * 0.1f
                        : q->x < 110.0f ? 64.0f + (q->x - 70.0f) * 0.4f
                        : q->x < 150.0f ? 80.0f + (q->x - 110.0f)
                            * 0.25f : 90.0f + (q->x - 150.0f) * 0.2f;

                    omnes++;
                    dextri += (q->z - media) * d_x
                        > 0.0f ? I : ZEPHYRUM;
                }
            }
            prior_x[k]  = q->x;
            prior_z[k]  = q->z;
            visi[k]     = q->videtur;
        }
    }
    /* flexus viae et latus mutatum paulum addunt */
    imprimere("maximus %.3f, dextri %d ex %d\n", (f64)maximus, dextri,
        omnes);
    CREDO_VERUM(maximus < 0.35f);
    CREDO_VERUM(omnes > 1000);
    CREDO_VERUM((f64)dextri > (f64)omnes * 0.9);
}

interior vacuum
_sectio_obstat (
    CredoContextus* c)
{
                  Campus  m;
       AmbulatorViatores* v = (AmbulatorViatores*)
           piscina_allocare_ordinatum(c->piscina,
               magnitudo(AmbulatorViatores), XVI);
              ViatorIter  iter;
                     f32  t = 0.0f;
                     f32  x;
                     f32  z;
                     f32  d_x;
                     f32  d_z;
                     f32  moratus;
                     s32  k = ZEPHYRUM;
                     s32  n;
    AmbulatorViatorVisus* q;

    CREDO_NECESSE(v != NIHIL);
    _campum(c, &m);
    CREDO_NECESSE(ambulator_viatores_parare(v, c->piscina,
        &m.viae_ludi, III, I));
    q = &v->visus[ZEPHYRUM];
    /* hora qua in media via ambulat */
    per (n = ZEPHYRUM; n < 28800; n++)
    {
        t = (f32)n * 0.01f;
        si (   viatores_iter(v->viatores, k, t, SECUNDAE, XII, &iter)
            && iter.status == (i32)VIATOR_AMBULAT
            && (f32)fmod((f64)t, 24.0) < 14.0f
            && iter.progressus > 60.0f && iter.progressus < 80.0f)
        {
            frange;
        }
    }
    CREDO_NECESSE(n < 28800);
    CREDO_VERUM(ambulator_viatores_gradui(v, m.solum, t, SECUNDAE, XII,
        PROCUL, 5.0f, PROCUL, DT));
    /* persona unitate una et dimidia ante eum stat */
    d_x  = (f32)sin((f64)q->angulus);
    d_z  = (f32)cos((f64)q->angulus);
    x    = q->x + d_x * 1.5f;
    z    = q->z + d_z * 1.5f;
    per (n = ZEPHYRUM; n < 200; n++)
    {
        t += DT * 24.0f / SECUNDAE;
        CREDO_VERUM(ambulator_viatores_gradui(v, m.solum, t, SECUNDAE,
            XII, x, 5.0f, z, DT));
        CREDO_VERUM((q->x - x) * (q->x - x) + (q->z - z) * (q->z - z)
            > 1.0f);
    }
    moratus = q->mora;
    imprimere("moratus %.2f, celeritas %.2f\n", (f64)moratus,
        (f64)v->viatores->viatores[k].celeritas);
    CREDO_VERUM(moratus > 7.0f);
    /* abit persona: viator tabulam assequitur, sine saltu */
    per (n = ZEPHYRUM; n < 1200; n++)
    {
        f32 a = q->x;
        f32 b = q->z;

        t += DT * 24.0f / SECUNDAE;
        si (!ambulator_viatores_gradui(v, m.solum, t, SECUNDAE, XII,
            x, 5.0f, z + 40.0f, DT))
        {
            frange;
        }
        CREDO_VERUM((q->x - a) * (q->x - a) + (q->z - b) * (q->z - b)
            < 0.09f);
    }
    CREDO_VERUM(q->mora < 0.5f);
}

/* toto anno: qui simul in fine stant, numquam eodem loco stant */
interior vacuum
_sectio_mansiones (
    CredoContextus* c)
{
               Campus  m;
    AmbulatorViatores* v = (AmbulatorViatores*)
        piscina_allocare_ordinatum(c->piscina,
            magnitudo(AmbulatorViatores), XVI);
                  f32 minima  = 1000.0f;
                  s32 paria   = ZEPHYRUM;
                  s32 h;
                  s32 k;
                  s32 j;

    CREDO_NECESSE(v != NIHIL);
    _campum(c, &m);
    CREDO_NECESSE(ambulator_viatores_parare(v, c->piscina,
        &m.viae_ludi, III, XLVIII));
    CREDO_AEQUALIS_S32(v->viatores->viatorum, XLVIII);
    per (h = ZEPHYRUM; h < 288; h++)
    {
        b32 stat[XLVIII];

        per (k = ZEPHYRUM; k < XLVIII; k++)
        {
            v->visus[k].videtur  = FALSUM;
            v->visus[k].mora     = 0.0f;
        }
        per (k = ZEPHYRUM; k < XVI; k++)
        {
            (vacuum)ambulator_viatores_gradui(v, m.solum, (f32)h,
                SECUNDAE, XII, PROCUL, 5.0f, PROCUL, 0.0001f);
        }
        per (k = ZEPHYRUM; k < XLVIII; k++)
        {
            ViatorIter iter;

            stat[k] = v->visus[k].videtur
                && viatores_iter(v->viatores, k, (f32)h, SECUNDAE, XII,
                    &iter) && iter.status == (i32)VIATOR_MORATUR;
            per (j = ZEPHYRUM; stat[k] && j < k; j++)
            {
                f32 d_x  = v->visus[j].x - v->visus[k].x;
                f32 d_z  = v->visus[j].z - v->visus[k].z;
                f32 d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

                si (stat[j])
                {
                    paria++;
                    minima = d < minima ? d : minima;
                }
            }
        }
    }
    imprimere("paria %d, minima %.3f\n", paria, (f64)minima);
    CREDO_VERUM(paria > 100);
    CREDO_VERUM(minima > 0.9f);
}

interior vacuum
_sectio_tempus (
    CredoContextus* c)
{
    AmbulatorViatores v;

    (vacuum)c;
    /* media nocte dies nondum mutatus est: tempus continuum */
    CREDO_VERUM(fabs((f64)(ambulator_viatorum_tempus(ZEPHYRUM, I, III,
        23.9f) - 47.9f)) < 0.001);
    CREDO_VERUM(fabs((f64)(ambulator_viatorum_tempus(ZEPHYRUM, I, III,
        0.1f) - 48.1f)) < 0.001);
    CREDO_VERUM(fabs((f64)(ambulator_viatorum_tempus(ZEPHYRUM, II, III,
        5.0f) - 53.0f)) < 0.001);
    CREDO_VERUM(fabs((f64)(ambulator_viatorum_tempus(II, ZEPHYRUM, III,
        6.0f) - 150.0f)) < 0.001);
    CREDO_FALSUM(ambulator_viatores_parare(&v, NIHIL, NIHIL, I, X));
    CREDO_FALSUM(ambulator_viatores_gradui(&v, NIHIL, 1.0f, 1.0f, I,
        0.0f, 0.0f, 0.0f, DT));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "gradus", _sectio_gradus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "obstat", _sectio_obstat, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mansiones", _sectio_mansiones, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempus", _sectio_tempus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_viatores", SECTIONES);
}
