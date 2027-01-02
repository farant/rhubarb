/* probatio_viatores.c - viatores: iter totum, nemo salit, nocte
 * quiescunt, annus sine iunctura redit */

#include "latina.h"
#include "credo.h"
#include "viatores.h"
#include <math.h>
#include <string.h>

#define SECUNDAE  1200.0f
#define HOMINES   XL

/* bivia: 0 A, 1 medium, 2 B, 3 C (pondus 0), 4 D (semita sola) */
nomen structura {
       OrbisVia viae[V];
    OrbisBivium bivia[V];
      OrbisViae orbis;
            f32 longitudines[V];
            s32 pondera[IV];
} Rete;

interior vacuum
_viam (
    Rete* r,
     s32  k,
     s32  caput,
     s32  finis,
     i32  genus,
     f32  longitudo)
{
    r->viae[k].caput    = caput;
    r->viae[k].finis    = finis;
    r->viae[k].genus    = genus;
    r->longitudines[k]  = longitudo;
}

interior vacuum
_rete (
    Rete* r)
{
    s32 k;

    memset(r, ZEPHYRUM, magnitudo(*r));
    _viam(r, 0, 1, 0, (i32)ORBIS_VIA_COMMUNIS, 700.0f);
    _viam(r, 1, 1, 2, (i32)ORBIS_VIA_CALLIS, 900.0f);
    _viam(r, 2, 0, 2, (i32)ORBIS_VIA_STRATA, 2500.0f);
    _viam(r, 3, 1, 3, (i32)ORBIS_VIA_COMMUNIS, 300.0f);
    _viam(r, 4, 0, 4, (i32)ORBIS_VIA_SEMITA, 100.0f);
    per (k = ZEPHYRUM; k < V; k++)
    {
        r->bivia[k].locus = -I;
    }
    r->bivia[0].locus  = 0;
    r->bivia[2].locus  = 1;
    r->bivia[3].locus  = 2;
    r->bivia[4].locus  = 3;
    r->pondera[0]      = C;
    r->pondera[1]      = XL;
    r->pondera[3]      = XL;
    r->orbis.viae      = r->viae;
    r->orbis.viarum    = V;
    r->orbis.bivia     = r->bivia;
    r->orbis.biviorum  = V;
}

interior vacuum
_sectio_itinera (
    CredoContextus* c)
{
        Rete  r;
    Viatores* v;
    Viatores* w;
         s32  k;

    _rete(&r);
    v = viatores_creare(c->piscina, &r.orbis, r.longitudines, r.pondera,
        IV, VII, HOMINES);
    w = viatores_creare(c->piscina, &r.orbis, r.longitudines, r.pondera,
        IV, VII, HOMINES);
    CREDO_NECESSE(v != NIHIL && w != NIHIL);
    CREDO_AEQUALIS_S32(v->viatorum, HOMINES);
    CREDO_AEQUALIS_S32(w->viatorum, HOMINES);
    per (k = ZEPHYRUM; k < v->viatorum; k++)
    {
        constans Viator* a = &v->viatores[k];
            ViatorLocus  l;

        CREDO_VERUM(memcmp(a, &w->viatores[k], magnitudo(*a))
            == ZEPHYRUM);
        /* nec ad finem ponderis 0, nec per semitam; brevissima */
        CREDO_AEQUALIS_S32(a->origo, 0);
        CREDO_AEQUALIS_S32(a->meta, 1);
        CREDO_AEQUALIS_S32(a->viarum, II);
        CREDO_VERUM(fabs((f64)a->longitudo - 1600.0) < 0.01);
        CREDO_VERUM(viatores_locus(v, k, 100.0f, &l));
        CREDO_AEQUALIS_S32(l.via, 0);
        CREDO_AEQUALIS_S32(l.directio, -I);
        CREDO_VERUM(fabs((f64)l.iter - 600.0) < 0.01);
        CREDO_VERUM(viatores_locus(v, k, 800.0f, &l));
        CREDO_AEQUALIS_S32(l.via, 1);
        CREDO_AEQUALIS_S32(l.directio, I);
        CREDO_VERUM(fabs((f64)l.iter - 100.0) < 0.01);
        CREDO_VERUM(viatores_locus(v, k, 9999.0f, &l));
        CREDO_VERUM(fabs((f64)l.iter - 900.0) < 0.01);
    }
}

interior vacuum
_sectio_tempus (
    CredoContextus* c)
{
        Rete  r;
    Viatores* v;
         s32  k;

    _rete(&r);
    v = viatores_creare(c->piscina, &r.orbis, r.longitudines, r.pondera,
        IV, VII, HOMINES);
    CREDO_NECESSE(v != NIHIL);
    per (k = ZEPHYRUM; k < v->viatorum; k++)
    {
        ViatorIter prior;
        ViatorIter i;
               f32 celeritas = v->viatores[k].celeritas * SECUNDAE
                   / 24.0f;
               f32 maximus  = 0.0f;
               f32 nox      = 0.0f;
               b32 origo    = FALSUM;
               b32 meta     = FALSUM;
               s32 n;

        CREDO_NECESSE(viatores_iter(v, k, 0.0f, SECUNDAE, XII, &prior));
        /* annus et dies unus, per partes decimas horae */
        per (n = I; n <= (XII + I) * 240; n++)
        {
            f32 t = (f32)n * 0.1f;
            f32 h = (f32)fmod((f64)t, 24.0);
            f32 d;

            CREDO_NECESSE(viatores_iter(v, k, t, SECUNDAE, XII, &i));
            d = (f32)fabs((f64)(i.progressus
                - prior.progressus));
            maximus = d > maximus ? d : maximus;
            si (   h < VIATORES_ORTUS - 0.2f
                || h > VIATORES_OCCASUS + 0.2f)
            {
                nox = d > nox ? d : nox;
                CREDO_VERUM(i.status != (i32)VIATOR_AMBULAT);
            }
            origo  = origo || i.progressus <= 0.0f;
            meta   = meta || i.progressus >= 1599.99f;
            si (i.status == (i32)VIATOR_MORATUR)
            {
                /* horae verae, noctibus numeratis, ab adventu */
                CREDO_VERUM(i.mora >= -0.001f && i.mora
                    <= i.mora_tota + 0.01f);
                si (   prior.status   == (i32)VIATOR_MORATUR
                    && prior.directio == i.directio)
                {
                    CREDO_VERUM(fabs((f64)(i.mora - prior.mora)
                        - 0.1) < 0.002);
                    CREDO_VERUM(fabs((f64)(i.mora_tota
                        - prior.mora_tota)) < 0.002);
                }
                alioquin
                {
                    CREDO_VERUM(i.mora < 0.11f);
                }
            }
            alioquin si (prior.status == (i32)VIATOR_MORATUR)
            {
                CREDO_VERUM(prior.mora_tota - prior.mora < 0.11f);
            }
            prior  = i;
        }
        CREDO_VERUM(maximus <= celeritas * 0.1f + 0.5f);
        CREDO_VERUM(maximus >= celeritas * 0.1f - 0.5f);
        CREDO_VERUM(nox < 0.01f);
        CREDO_VERUM(origo);
        CREDO_VERUM(meta);
    }
}

/* tarde ambulanti iter nimis longum est: partem it, numquam labitur */
interior vacuum
_sectio_stationes (
    CredoContextus* c)
{
        Rete  r;
    Viatores* v;
         s32  k;

    _rete(&r);
    v = viatores_creare(c->piscina, &r.orbis, r.longitudines, r.pondera,
        IV, VII, HOMINES);
    CREDO_NECESSE(v != NIHIL);
    per (k = ZEPHYRUM; k < v->viatorum; k++)
    {
        ViatorIter prior;
        ViatorIter i;
               f32 minimus  = 9999.0f;
               f32 summus   = 0.0f;
               f32 maximus  = 0.0f;
               s32 n;

        /* X unitates in hora: dimidio anno minus quam 1600 */
        v->viatores[k].celeritas = 0.2f;
        CREDO_NECESSE(viatores_iter(v, k, 0.0f, SECUNDAE, XII, &prior));
        per (n = I; n <= (XII + I) * 240; n++)
        {
            f32 d;

            CREDO_NECESSE(viatores_iter(v, k, (f32)n * 0.1f, SECUNDAE,
                XII, &i));
            d = (f32)fabs((f64)(i.progressus
                - prior.progressus));
            maximus  = d > maximus ? d : maximus;
            minimus  = i.progressus < minimus ? i.progressus : minimus;
            summus   = i.progressus > summus ? i.progressus : summus;
            prior    = i;
        }
        CREDO_VERUM(maximus < 1.05f);
        CREDO_VERUM(minimus >= 0.0f && summus <= 1600.0f);
        CREDO_VERUM(summus - minimus > 740.0f);
    }
}

/* hospitium: et itinere longiore quam annus sinit finis ipse tangitur,
 * mora satis longa, medium eius suo tempore */
interior vacuum
_sectio_hospitium (
    CredoContextus* c)
{
        Rete  r;
    Viatores* v;
         s32  modus;

    _rete(&r);
    v = viatores_creare(c->piscina, &r.orbis, r.longitudines, r.pondera,
        IV, VII, HOMINES);
    CREDO_NECESSE(v != NIHIL);
    per (modus = ZEPHYRUM; modus < IV; modus++)
    {
               s32 finis = modus % II;
        ViatorIter i;

        /* lentus viam totam non conficit */
        v->viatores[ZEPHYRUM].celeritas = modus < II ? 0.8f : 0.1f;
        CREDO_VERUM(viatores_hospitium_dare(v, ZEPHYRUM, finis, 13.0f,
            0.5f));
        /* medius annus: hora 144 */
        CREDO_NECESSE(viatores_iter(v, ZEPHYRUM, 144.0f, SECUNDAE, XII,
            &i));
        CREDO_VERUM(i.status   == (i32)VIATOR_MORATUR);
        CREDO_VERUM(i.directio == (finis ? I : -I));
        CREDO_VERUM(i.mora_tota >= 13.0f);
        CREDO_VERUM(i.mora > 0.0f && i.mora < i.mora_tota);
        CREDO_VERUM(fabs((f64)(i.progressus - (finis
            ? v->viatores[ZEPHYRUM].longitudo : 0.0f))) < 0.1);
    }
    CREDO_FALSUM(viatores_hospitium_dare(v, -I, I, 13.0f, 0.5f));
    CREDO_FALSUM(viatores_hospitium_dare(v, ZEPHYRUM, II, 13.0f, 0.5f));
    CREDO_FALSUM(viatores_hospitium_dare(v, ZEPHYRUM, I, 0.0f, 0.5f));
    CREDO_FALSUM(viatores_hospitium_dare(v, ZEPHYRUM, I, 13.0f, 1.5f));
    CREDO_FALSUM(viatores_hospitium_dare(NIHIL, ZEPHYRUM, I, 13.0f,
        0.5f));
}

interior vacuum
_sectio_prava (
    CredoContextus* c)
{
           Rete  r;
       Viatores* v;
     ViatorIter  i;
    ViatorLocus  l;

    _rete(&r);
    CREDO_NIHIL(viatores_creare(NIHIL, &r.orbis, r.longitudines,
        r.pondera, IV, I, X));
    CREDO_NIHIL(viatores_creare(c->piscina, NIHIL, r.longitudines,
        r.pondera, IV, I, X));
    v = viatores_creare(c->piscina, &r.orbis, r.longitudines, r.pondera,
        I, I, X);
    CREDO_NECESSE(v != NIHIL);
    CREDO_AEQUALIS_S32(v->viatorum, ZEPHYRUM);
    CREDO_FALSUM(viatores_iter(v, 0, 1.0f, SECUNDAE, XII, &i));
    CREDO_FALSUM(viatores_locus(v, 0, 1.0f, &l));
    v = viatores_creare(c->piscina, &r.orbis, r.longitudines, r.pondera,
        IV, I, 9999);
    CREDO_NECESSE(v != NIHIL);
    CREDO_AEQUALIS_S32(v->viatorum, (s32)VIATORES_MAXIMI);
    CREDO_FALSUM(viatores_iter(v, 0, -1.0f, SECUNDAE, XII, &i));
    CREDO_FALSUM(viatores_iter(v, 0, 1.0f, 0.0f, XII, &i));
    CREDO_FALSUM(viatores_iter(v, 0, 1.0f, SECUNDAE, 0, &i));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "itinera", _sectio_itinera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempus", _sectio_tempus, NIHIL, NIHIL, NIHIL, NIHIL },
        { "stationes", _sectio_stationes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "hospitium", _sectio_hospitium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "prava", _sectio_prava, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("viatores", SECTIONES);
}
