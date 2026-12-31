/* ignis.c - vide ignis.h */

#include "ignis.h"
#include "corpora_forma.h"
#include <string.h>

#define LATERA    XVI

IgnisMores
ignis_mores_ordinarii (vacuum)
{
    IgnisMores m;
    CorporaVis v = corpora_vis_ordinaria(stereometria_vector(0.0f, 0.0f,
        0.0f), 3.5f, 700.0f);

    m.mora              = CXX;
    m.mora_catenae      = X;
    m.mora_remota       = ZEPHYRUM;
    m.limen             = 0.3f;
    m.radius            = v.radius;
    m.impulsus          = v.impulsus;
    m.margo             = v.margo;
    m.sursum            = v.sursum;
    m.celeritas_maxima  = v.celeritas_maxima;
    redde m;
}

IgnisDolium
ignis_dolium_ordinarium (
    f32 radius,
    f32 altitudo)
{
    IgnisDolium d;

    d.radius     = radius;
    d.altitudo   = altitudo;
    d.densitas   = 95.0f;
    d.frictio    = 0.6f;
    d.volutatio  = 0.15f * radius;
    redde d;
}

b32
ignis_dolium_struere (
    constans IgnisDolium* dolium,
         CorporaConvexum* solidum,
          CorporaMateria* materia)
{
    /* sinus et cosinus computati, non ex math.h */
    hic_manens constans f32 COS[LATERA] = {
        0.980785f, 0.831470f, 0.555570f, 0.195090f,
        -0.195090f, -0.555570f, -0.831470f, -0.980785f,
        -0.980785f, -0.831470f, -0.555570f, -0.195090f,
        0.195090f, 0.555570f, 0.831470f, 0.980785f
    };
    StereometriaVector puncta[LATERA * II];
                   i32 k;

    per (k = ZEPHYRUM; k < LATERA; k++)
    {
        f32 x = COS[k] * dolium->radius;
        f32 z = COS[(k + XII) % LATERA] * dolium->radius;

        puncta[k]          = stereometria_vector(x,
            dolium->altitudo * 0.5f, z);
        puncta[k + LATERA] = stereometria_vector(x,
            -dolium->altitudo * 0.5f, z);
    }
    *materia            = corpora_materia_ordinaria();
    materia->densitas   = dolium->densitas;
    materia->frictio    = dolium->frictio;
    materia->volutatio  = dolium->volutatio;
    redde corpora_convexum_struere(puncta, LATERA * II, solidum)
        == CORPORA_CONVEXUM_BONUM;
}

vacuum
ignis_ponere (
               Ignis* ignis,
    CorporaManubrium  corpus)
{
    memset(ignis, ZEPHYRUM, magnitudo(*ignis));
    ignis->corpus = corpus;
}

b32
ignis_accendere (
    Ignis* ignis,
      i32  mora)
{
    mora = mora == ZEPHYRUM ? I : mora;
    si (ignis->status == IGNIS_ABEST)
    {
        redde FALSUM;
    }
    si (ignis->status == IGNIS_STAT)
    {
        ignis->status     = IGNIS_ARDET;
        ignis->mora       = mora;
        ignis->mora_tota  = mora;
    }
    alioquin si (mora < ignis->mora)
    {
        ignis->mora = mora;
    }
    redde VERUM;
}

f32
ignis_pars (
    constans Ignis* ignis)
{
    si (ignis->status != IGNIS_ARDET || ignis->mora_tota == ZEPHYRUM)
    {
        redde 0.0f;
    }
    redde 1.0f - (f32)ignis->mora / (f32)ignis->mora_tota;
}

/* debilius tactum tardius explodit: interim volvitur */
interior i32
_mora_vicini (
    constans IgnisMores* mores,
                    f32  pars)
{
    i32 addita;

    si (   mores->mora_remota <= mores->mora_catenae
        || mores->limen       >= 1.0f)
    {
        redde mores->mora_catenae;
    }
    addita = mores->mora_remota - mores->mora_catenae;
    redde mores->mora_catenae + (i32)((f32)addita * (1.0f - pars)
        / (1.0f - mores->limen));
}

/* ante effusionem: non ex serie tactorum, quae plena esse potest */
interior vacuum
_vicinas_accendere (
                   Ignis* ignes,
                     i32  numerus,
  constans CorporaMundus* mundus,
     constans IgnisMores* mores,
     constans CorporaVis* vis)
{
    CorporaVisTactus t;
                 i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   ignes[k].status != IGNIS_ABEST
            && corpora_vis_tangit(mundus, vis, ignes[k].corpus, &t)
            && t.pars          >= mores->limen)
        {
            (vacuum)ignis_accendere(&ignes[k],
                _mora_vicini(mores, t.pars));
        }
    }
}

i32
ignes_gradi (
                  Ignis* ignes,
                    i32  numerus,
          CorporaMundus* mundus,
    constans IgnisMores* mores,
   constans CorporaMeta* metae,
                    i32  metarum,
       CorporaVisTactus* tacti,
                    i32  capacitas,
          IgnisExplosio* explosiones)
{
    i32 scripti  = ZEPHYRUM;
    i32 quot     = ZEPHYRUM;
    i32 k;

    si (!ignes || !mundus || !mores || !explosiones)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (!corpora_vivit(mundus, ignes[k].corpus))
        {
            ignes[k].status = IGNIS_ABEST;
        }
        si (ignes[k].status == IGNIS_ARDET && ignes[k].mora > ZEPHYRUM)
        {
            ignes[k].mora--;
        }
    }
    /* accensa hoc gradu moram >= I habent: circulus unus satis est */
    per (k = ZEPHYRUM; k < numerus; k++)
    {
           IgnisExplosio* e;
            CorporaSitus  situs;
              CorporaVis  vis;
                     i32  omnes;

        si (ignes[k].status != IGNIS_ARDET || ignes[k].mora > ZEPHYRUM)
        {
            perge;
        }
        e      = &explosiones[quot++];
        situs  = corpora_situs(mundus, ignes[k].corpus);
        vis     = corpora_vis_ordinaria(corpora_situs_punctum(&situs,
            corpora_moles(mundus, ignes[k].corpus).centrum),
            mores->radius, mores->impulsus);
        vis.margo             = mores->margo;
        vis.sursum            = mores->sursum;
        vis.celeritas_maxima  = mores->celeritas_maxima;
        ignes[k].status       = IGNIS_ABEST;
        (vacuum)corpora_tollere(mundus, ignes[k].corpus);
        _vicinas_accendere(ignes, numerus, mundus, mores, &vis);
        omnes = corpora_vim_effundere(mundus, &vis, metae, metarum,
            tacti ? tacti + scripti : NIHIL, capacitas - scripti);
        e->ignis   = k;
        e->locus   = vis.locus;
        e->primus  = scripti;
        e->tactorum  = omnes < capacitas - scripti ? omnes
            : capacitas - scripti;
        e->omissi  = omnes - e->tactorum;
        scripti    += e->tactorum;
    }
    redde quot;
}
