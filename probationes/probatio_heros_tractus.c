/* probatio_heros_tractus.c - tractus arcus ex corpore cuiusque figurae:
 * per totum tractum et emissionem, stantis ambulantis currentis,
 * bracchia corpus non intrant nec articuli franguntur (motus_iudex) */

#include "credo.h"
#include "heros.h"
#include "heros_cunicula.h"
#include "heros_fungus.h"
#include "heros_motus.h"
#include "heros_procyon.h"
#include "heros_sagittarius.h"
#include "harena_iactus_pictura.h"
#include "heros_tractus.h"
#include "heros_vulpes.h"
#include "motus_acta.h"
#include "motus_iudex.h"
#include "sceletus.h"
#include "statua_mensura.h"
#include <stdio.h>
#include <string.h>

#define FIGURAE    IV
#define TRAHIT     LX       /* quadra */
#define QUADRA     CXX
#define VITIA      LXIV

hic_manens Piscina* piscina_suitae;

nomen Statua* (*Struere)(Piscina* piscina);

hic_manens constans Struere FABRI[FIGURAE] = {
    heros_vulpes, heros_procyon, heros_fungus, heros_cunicula
};
hic_manens constans character* constans TITULI[FIGURAE] = {
    "fox", "raccoon", "mushroom", "rabbit"
};
hic_manens constans character* constans CYCLI[III] = {
    "idle", "walk", "run"
};

interior vacuum
_arcum_ponere (
    constans HerosTractus* t,
                      i32  quadrum,
               HerosArcus* a)
{
    HerosTractusGradus g;

    memset(a, ZEPHYRUM, magnitudo(*a));
    a->tractus   = *t;
    a->intentus  = VERUM;
    a->tendit    = quadrum <= TRAHIT;
    a->tensio    = a->tendit ? (f32)quadrum / (f32)TRAHIT : 0.0f;
    heros_tractus_gradum(t, a->tendit ? a->tensio
        : heros_tractus_emissio(1.0f, (f32)(quadrum - TRAHIT)
            / MOTUS_FREQUENTIA), &g);
    a->manubrium  = stereometria_vector(-t->dextra, t->altum, g.ante);
    a->nervus     = stereometria_vector(-t->dextra, t->altum, g.ante
        + (a->tendit ? g.nervus : HEROS_ARCUS_NERVUS * t->arcus));
    a->ante       = stereometria_vector(0.0f, 0.0f, 1.0f);
}

/* redde: vitia bracchiorum quae cyclus ipse sine arcu non habet */
interior i32
_iudicare (
    constans Sceletus* s,
  constans HerosTractus* t,
    constans character* titulus,
    constans character* figura)
{
          Piscina* p     = piscina_generare_dynamicum("tractus",
              I << XX);
              s32 cyclus = statua_cyclum_invenire(s->statua, titulus,
                  NIHIL);
  HerosSagittarius* h    = (HerosSagittarius*)piscina_allocare(p,
      magnitudo(HerosSagittarius));
      MotusVitium* vitia = (MotusVitium*)piscina_allocare(p,
          (memoriae_index)VITIA * magnitudo(MotusVitium));
        MotusActa acta;
              i32 numerus = ZEPHYRUM;
              i32 n;
              i32 k;

    CREDO_VERUM(cyclus >= ZEPHYRUM);
    memset(h, ZEPHYRUM, magnitudo(*h));
    CREDO_VERUM(motus_acta_parare(&acta, s, titulus, ZEPHYRUM, 1.0f
        / MOTUS_FREQUENTIA, QUADRA, p));
    per (k = ZEPHYRUM; k < QUADRA; k++)
    {
        StereometriaMatrix m[HEROIS_ARTICULI];
              StatuaLocata l;
                HerosArcus a;

        memset(&l, ZEPHYRUM, magnitudo(l));
        statua_positura(s->statua, cyclus, (f32)k / MOTUS_FREQUENTIA,
            m);
        l.statua    = s->statua;
        l.matrices  = m;
        l.locatio   = stereometria_identitas();
        _arcum_ponere(t, k, &a);
        heros_sagittarium_locare(h, &a, (f32)(k + I) / MOTUS_FREQUENTIA,
            &l);
        CREDO_VERUM(motus_acta_addere(&acta, l.matrices));
    }
    CREDO_VERUM(motus_acta_finire(&acta, p));
    n = motus_iudicare(&acta, vitia, VITIA);
    per (k = ZEPHYRUM; k < n; k++)
    {
        character alveus[CCLVI];
              b32 bracchii = vitia[k].genus
                  == (i32)MOTUS_VITIUM_PERFORAT || vitia[k].genus
                  == (i32)MOTUS_VITIUM_OS || (vitia[k].genus
                  == (i32)MOTUS_VITIUM_FINIS && (vitia[k].quid
                  == (i32)SCELETUS_CUBITUS_FLEXIO || vitia[k].quid
                  == (i32)SCELETUS_CUBITUS_POLUS || vitia[k].quid
                  == (i32)SCELETUS_CAPUT_GYRUS));

        si (bracchii)
        {
            numerus++;
            imprimere("  %s %s: %s\n", figura, titulus,
                motus_vitium_describere(&acta, &vitia[k], alveus,
                    CCLVI));
        }
    }
    piscina_destruere(p);
    redde numerus;
}

interior vacuum
_sectio_figurae (
    CredoContextus* ctx)
{
    i32 f;
    i32 k;

    (vacuum)ctx;
    per (f = ZEPHYRUM; f < FIGURAE; f++)
    {
             Statua* statua = FABRI[f](piscina_suitae);
             chorda  tituli[HEROIS_ARTICULI];
           Sceletus  s;
       HerosTractus  t;

        CREDO_NON_NIHIL(statua);
        CREDO_VERUM(heros_motus_addere(statua, piscina_suitae));
        per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
        {
            tituli[k] = chorda_ex_literis(heros_articuli_titulus(k),
                piscina_suitae);
        }
        CREDO_VERUM(sceletus_legere(&s, statua, tituli,
            piscina_suitae));
        CREDO_VERUM(heros_tractum_metiri(&t, statua, 1.0f));
        CREDO_VERUM(t.valet);
        imprimere("  %s: via %.2f vitium %.3f polus %.1f %.1f %.1f\n",
            TITULI[f], (f64)t.via, (f64)t.vitium, (f64)t.poli[I].x,
            (f64)t.poli[I].y, (f64)t.poli[I].z);
        CREDO_VERUM(t.via > 0.3f);
        /* summa per omnia puncta omnium stadiorum: fere nihil */
        CREDO_VERUM(t.vitium < 0.06f);
        per (k = ZEPHYRUM; k < III; k++)
        {
            CREDO_AEQUALIS_I32(_iudicare(&s, &t, CYCLI[k], TITULI[f]),
                ZEPHYRUM);
        }
    }
}

interior vacuum
_sectio_aliena (
    CredoContextus* ctx)
{
          HerosTractus  t;
          HerosTractus  u;
                Statua* s = heros_vulpes(piscina_suitae);
    HerosTractusGradus  g;

    (vacuum)ctx;
    CREDO_GRADUS("figura aliena: nihil");
    CREDO_FALSUM(heros_tractum_metiri(&t, NIHIL, 1.0f));
    CREDO_FALSUM(t.valet);
    CREDO_GRADUS("eadem figura maior: eadem forma, maior");
    CREDO_VERUM(heros_motus_addere(s, piscina_suitae));
    CREDO_VERUM(heros_tractum_metiri(&t, s, 1.0f));
    CREDO_VERUM(heros_tractum_metiri(&u, s, 1.2f));
    CREDO_VERUM(u.altum > t.altum);
    CREDO_GRADUS("nervus: laxus in arcu, plenus per viam totam");
    heros_tractus_gradum(&t, -1.0f, &g);
    CREDO_VERUM(g.nervus == HEROS_ARCUS_NERVUS * t.arcus);
    heros_tractus_gradum(&t, 2.0f, &g);
    CREDO_VERUM(g.nervus < HEROS_ARCUS_NERVUS * t.arcus - t.via
        + 0.001f);
}

/* laesus albus fulget: statua alia, forma eadem. Iterum mensus ludus
 * ter decimam secundae partem stabat */
interior vacuum
_sectio_alba (
    CredoContextus* ctx)
{
                 Statua* s = heros_vulpes(piscina_suitae);
                 Statua  alba;
                 Statua  alia;
    HarenaIactusPictura* p = harena_iactus_pictura_creare(
        piscina_suitae);
           HarenaIactus* i = (HarenaIactus*)piscina_allocare(
               piscina_suitae, magnitudo(HarenaIactus));
             HerosArcus a;
                    f32 locus[III];

    (vacuum)ctx;
    CREDO_NON_NIHIL(p);
    CREDO_NON_NIHIL(i);
    CREDO_VERUM(heros_motus_addere(s, piscina_suitae));
    memset(i, ZEPHYRUM, magnitudo(*i));
    i->agitur                         = VERUM;
    i->lusores[ZEPHYRUM].gerit        = VERUM;
    i->lusores[ZEPHYRUM].manus.telum  = TELUM_ARCUS;
    harena_iactus_picturam_figurae(p, ZEPHYRUM, s, 1.0f);
    a = harena_iactus_arcum_invenire(p, i, ZEPHYRUM, 0.0f);
    CREDO_VERUM(a.tractus.valet);
    CREDO_GRADUS("forma eadem: non metitur (mensa nihil valeret)");
    alba          = *s;
    alba.nodorum  = ZEPHYRUM;
    harena_iactus_picturam_figurae(p, ZEPHYRUM, &alba, 1.0f);
    a = harena_iactus_arcum_invenire(p, i, ZEPHYRUM, 0.0f);
    CREDO_VERUM(a.tractus.valet);
    CREDO_GRADUS("forma alia: metitur");
    alia             = alba;
    alia.positiones  = locus;
    harena_iactus_picturam_figurae(p, ZEPHYRUM, &alia, 1.0f);
    a = harena_iactus_arcum_invenire(p, i, ZEPHYRUM, 0.0f);
    CREDO_FALSUM(a.tractus.valet);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "figurae", _sectio_figurae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aliena", _sectio_aliena, NIHIL, NIHIL, NIHIL, NIHIL },
    { "alba", _sectio_alba, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum(
        "probatio_heros_tractus", I << XXII);
    exitus          = credo_suitam_currere("heros_tractus", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
