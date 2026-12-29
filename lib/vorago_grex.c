/* vorago_grex.c - vide vorago_grex.h */

#include "vorago_grex.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define CELERITAS_AMBULANDI  0.7f
#define CELERITAS_FUGIENDI   2.2f
#define METUS                1.9f     /* metra ultra marginem */
#define VERTENDI             5.0f     /* radiantes per secundam */
#define ERECTIO              8.0f     /* quam cito inclinata redit */
#define EVERSA               0.75f    /* axis y: infra iacet */
#define RECTA                0.96f
#define MARGO_CAMPI          0.88f    /* pars radii */
#define HAERET_MAXIME        XX
#define IACET_MINIME         LXXX     /* gradus */
#define SURGENDI_MAXIME      LX
#define SALTUS               3.4f     /* metra per secundam */

vacuum
vorago_grex_incipere (
               VoragoGrex* g,
    constans VoragoCampus* campus)
{
    i32 k;

    memset(g, ZEPHYRUM, magnitudo(*g));
    sors_seminare(&g->sors, XLI, ZEPHYRUM);
    per (k = ZEPHYRUM; k < campus->numerus
        && g->numerus < VORAGO_OVES_MAXIMAE; k++)
    {
        si (campus->formae[campus->res[k].forma].altera)
        {
            VoragoOvis* o = &g->oves[g->numerus++];

            o->res    = k;
            o->morae  = sors_intra(&g->sors, CCC) + XXX;
        }
    }
}

interior vacuum
_spectare (
    VoragoOvis* o,
           f32  x,
           f32  z)
{
    f32 longitudo = (f32)sqrt((f64)(x * x + z * z));

    si (longitudo > 0.0001f)
    {
        o->x = x / longitudo;
        o->z = z / longitudo;
    }
}

/* quo eat, quam diu */
interior vacuum
_consilium_capere (
                 VoragoGrex* g,
                 VoragoOvis* o,
      constans VoragoCampus* campus,
         StereometriaVector  p,
            constans Fauces* f)
{
    f32 x = p.x - f->x;
    f32 z = p.z - f->z;
    f32 d = f->radius + METUS;

    si (x * x + z * z < d * d)
    {
        si (o->modus != VORAGO_OVIS_FUGIT || o->morae == ZEPHYRUM)
        {
            f32 u = sors_f32(&g->sors) - 0.5f;

            o->modus = VORAGO_OVIS_FUGIT;
            o->morae = XXX;
            _spectare(o, x - z * u, z + x * u);
        }
    }
    alioquin si (o->morae == ZEPHYRUM)
    {
        o->modus = o->modus == VORAGO_OVIS_PASCITUR
            ? VORAGO_OVIS_AMBULAT : VORAGO_OVIS_PASCITUR;
        o->morae = sors_intra(&g->sors, CLXXX) + LXXX;
        /* bis ducere in una vocatione ordinem compilatori relinquit */
        x = sors_f32(&g->sors) - 0.5f;
        z = sors_f32(&g->sors) - 0.5f;
        _spectare(o, x, z);
    }
    d = campus->radius * MARGO_CAMPI;
    si (p.x * p.x + p.z * p.z > d * d && o->x * p.x + o->z * p.z > 0.0f)
    {
        /* ad marginem: secundum eum, paulum introrsum */
        f32 latus = o->x * -p.z + o->z * p.x < 0.0f ? -1.0f : 1.0f;

        _spectare(o, -p.z * latus - p.x * 0.4f,
            p.x * latus - p.z * 0.4f);
    }
}

/* inclinatio corrigitur, facies ad iter vertitur */
interior StereometriaVector
_versionem_petere (
    constans VoragoOvis* o,
     StereometriaVector  sursum,
     StereometriaVector  facies,
                    f32  dt)
{
    StereometriaVector w = stereometria_scalare(stereometria_crux(
        sursum, stereometria_vector(0.0f, 1.0f, 0.0f)), ERECTIO);
    f32 sinus    = facies.z * o->x - facies.x * o->z;
    f32 cosinus  = facies.z * o->z + facies.x * o->x;
    f32 verte    = cosinus < 0.0f ? (sinus < 0.0f ? -1.0f : 1.0f)
        : sinus;

    si (o->modus != VORAGO_OVIS_PASCITUR)
    {
        /* prope finem lente, ne ultra eat */
        verte *= VERTENDI;
        verte = verte * dt > sinus && sinus > 0.0f && cosinus > 0.0f
            ? sinus / dt : verte;
        w.y += verte;
    }
    redde w;
}

interior vacuum
_iacentem_curare (
            VoragoOvis* o,
         CorporaMundus* mundus,
      CorporaManubrium  corpus,
    StereometriaVector  sursum,
                   b32  solum)
{
    StereometriaVector v = corpora_velocitas(mundus, corpus);
    StereometriaVector w = corpora_velocitas_angularis(mundus, corpus);
                   f32 celeritas = stereometria_longitudo(v)
                       + stereometria_longitudo(w) * 0.3f;

    o->haeret = solum && celeritas < 0.5f ? o->haeret + I : ZEPHYRUM;
    si (o->haeret < IACET_MINIME)
    {
        redde;
    }
    o->haeret = ZEPHYRUM;
    si (sursum.y < EVERSA)
    {
        o->modus  = VORAGO_OVIS_SURGIT;
        o->morae  = SURGENDI_MAXIME;
        v.y       += SALTUS;
        (vacuum)corpora_velocitatem_ponere(mundus, corpus, v,
            stereometria_vector(0.0f, 0.0f, 0.0f));
        redde;
    }
    o->modus = VORAGO_OVIS_PASCITUR;
    o->morae = XXX;
}

interior vacuum
_surgentem_curare (
            VoragoOvis* o,
         CorporaMundus* mundus,
      CorporaManubrium  corpus,
    StereometriaVector  sursum)
{
    StereometriaVector axis = stereometria_crux(sursum,
        stereometria_vector(0.0f, 1.0f, 0.0f));

    si (sursum.y > RECTA)
    {
        o->modus = VORAGO_OVIS_PASCITUR;
        o->morae = LX;
        redde;
    }
    si (o->morae == ZEPHYRUM)
    {
        o->modus = VORAGO_OVIS_VOLVITUR;
        redde;
    }
    si (sursum.y < 0.0f && stereometria_longitudo(axis) < 0.2f)
    {
        /* supina: axis quivis */
        axis = stereometria_vector(1.0f, 0.0f, 0.0f);
    }
    (vacuum)corpora_velocitatem_ponere(mundus, corpus,
        corpora_velocitas(mundus, corpus), stereometria_scalare(
        sursum.y < 0.0f ? stereometria_normalizare(axis) : axis,
        ERECTIO));
}

vacuum
vorago_grex_gradi (
                     VoragoGrex* g,
          constans VoragoCampus* campus,
                  CorporaMundus* mundus,
      constans CorporaManubrium* corpora,
           constans FaucesCibus* cibi,
                constans Fauces* fauces,
                            f32  dt)
{
    i32 k;

    per (k = ZEPHYRUM; k < g->numerus; k++)
    {
                VoragoOvis* o       = &g->oves[k];
          CorporaManubrium  corpus  = corpora[o->res];
              CorporaSitus  s;
        StereometriaVector  sursum;
        StereometriaVector  facies;
        StereometriaVector  v;
                       f32  celeritas;
                       f32  petita;
                       b32  solum;

        si (cibi[o->res].devoratus)
        {
            perge;
        }
        s = corpora_situs(mundus, corpus);
        sursum = stereometria_quaternio_vertere(s.versio,
            stereometria_vector(0.0f, 1.0f, 0.0f));
        solum = !fauces_solum_deest(fauces, s.positio, 0.0f)
            && s.positio.y > -0.2f;
        o->morae -= o->morae > ZEPHYRUM ? I : ZEPHYRUM;
        si (   !solum || (sursum.y < EVERSA
            && o->modus != VORAGO_OVIS_SURGIT))
        {
            si (o->modus != VORAGO_OVIS_VOLVITUR)
            {
                o->modus   = VORAGO_OVIS_VOLVITUR;
                o->haeret  = ZEPHYRUM;
            }
        }
        si (o->modus == VORAGO_OVIS_VOLVITUR)
        {
            _iacentem_curare(o, mundus, corpus, sursum, solum);
            perge;
        }
        si (o->modus == VORAGO_OVIS_SURGIT)
        {
            _surgentem_curare(o, mundus, corpus, sursum);
            perge;
        }
        _consilium_capere(g, o, campus, s.positio, fauces);
        si (o->modus == VORAGO_OVIS_PASCITUR)
        {
            /* corpus quiescere sinitur */
            perge;
        }
        facies = stereometria_quaternio_vertere(s.versio,
            stereometria_vector(0.0f, 0.0f, 1.0f));
        v          = corpora_velocitas(mundus, corpus);
        celeritas  = v.x * facies.x + v.z * facies.z;
        petita     = o->modus == VORAGO_OVIS_FUGIT ? CELERITAS_FUGIENDI
            : CELERITAS_AMBULANDI;
        petita *= facies.x * o->x + facies.z * o->z > 0.3f ? 1.0f
            : 0.25f;
        /* via clausa: alio */
        o->haeret = celeritas < petita * 0.3f ? o->haeret + I
            : ZEPHYRUM;
        si (o->haeret > HAERET_MAXIME)
        {
            f32 latus = sors_casu(&g->sors, I, II) ? 1.0f : -1.0f;

            o->haeret  = ZEPHYRUM;
            o->morae   = XL;
            _spectare(o, -o->x * 0.3f - o->z * latus,
                -o->z * 0.3f + o->x * latus);
        }
        o->via += celeritas > 0.0f ? celeritas * dt : 0.0f;
        /* accelerat, non rapitur */
        petita  = celeritas + (petita - celeritas) * 0.2f;
        v.x     = facies.x * petita;
        v.z     = facies.z * petita;
        (vacuum)corpora_velocitatem_ponere(mundus, corpus, v,
            _versionem_petere(o, sursum, facies, dt));
    }
}

constans VoragoOvis*
vorago_grex_ovis (
    constans VoragoGrex* g,
                    i32  res)
{
    i32 k;

    per (k = ZEPHYRUM; k < g->numerus; k++)
    {
        si (g->oves[k].res == res)
        {
            redde &g->oves[k];
        }
    }
    redde NIHIL;
}
