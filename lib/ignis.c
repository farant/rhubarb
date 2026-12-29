/* ignis.c - vide ignis.h */

#include "ignis.h"
#include <string.h>

IgnisMores
ignis_mores_ordinarii (vacuum)
{
    IgnisMores m;
    CorporaVis v = corpora_vis_ordinaria(stereometria_vector(0.0f, 0.0f,
        0.0f), 3.5f, 700.0f);

    m.mora              = CXX;
    m.mora_catenae      = X;
    m.limen             = 0.3f;
    m.radius            = v.radius;
    m.impulsus          = v.impulsus;
    m.margo             = v.margo;
    m.sursum            = v.sursum;
    m.celeritas_maxima  = v.celeritas_maxima;
    redde m;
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
            (vacuum)ignis_accendere(&ignes[k], mores->mora_catenae);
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
