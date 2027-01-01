/* probatio_oppidum_munia.c - puteus et pistrinum in omni oppido: loca
 * stant, viae patent, stationes attinguntur, consilium non mutatur */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "oppidum.h"
#include "oppidum_clivus.h"
#include "oppidum_caminus.h"
#include "oppidum_munia.h"
#include "oppidum_munia_statua.h"
#include "oppidum_rete.h"
#include <stdio.h>
#include <string.h>

#define SEMINA     XXIV
#define OPPIDUM_RETIS_PROBATA  D

interior Oppidum*
_oppidum (
          Piscina* piscina,
              i32  semen,
    OppidumClivus* clivus)
{
    OppidumPraecepta praecepta = oppidum_praecepta_ordinaria();

    praecepta.semen  = semen;
    clivus->semen    = semen;
    redde oppidum_struere(piscina, &praecepta, oppidum_clivi_altitudo,
        clivus);
}

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
          Piscina* piscina = piscina_generare_dynamicum("munia", I
              << XX);
    OppidumClivus  clivus;
          Oppidum* o = _oppidum(piscina, I, &clivus);
      OppidumRete* r = oppidum_rete_nudum_struere(piscina, o);
      OppidumPars  pars;

    (vacuum)c;
    CREDO_NIHIL(oppidum_munia_struere(NIHIL, o, r,
        oppidum_munia_formae()));
    CREDO_NIHIL(oppidum_munia_struere(piscina, NIHIL, r,
        oppidum_munia_formae()));
    CREDO_NIHIL(oppidum_munia_struere(piscina, o, NIHIL,
        oppidum_munia_formae()));
    CREDO_NIHIL(oppidum_munia_struere(piscina, o, r, NIHIL));
    CREDO_FALSUM(oppidum_munia_statuas_struere(piscina, NIHIL, NIHIL,
        NIHIL, &pars, &pars));
    CREDO_AEQUALIS_S32(oppidum_munia_iudicare(o, r, NIHIL), ZEPHYRUM);
    oppidum_munia_occupare(o, NIHIL);
    CREDO_AEQUALIS_S32(o->occupatorum, ZEPHYRUM);
    piscina_destruere(piscina);
}

/* locus generis in oppido; NIHIL si abest */
interior constans MuniaLocus*
_locus (
    constans OppidumMunia* m,
                      s32  genus)
{
    s32 k;

    per (k = ZEPHYRUM; k < m->munia->locorum; k++)
    {
        si (m->munia->loci[k].genus == genus)
        {
            redde &m->munia->loci[k];
        }
    }
    redde NIHIL;
}

interior vacuum
_sectio_semina (
    CredoContextus* c)
{
    Piscina* piscina   = piscina_generare_dynamicum("munia", I << XX);
        s32  sedium    = ZEPHYRUM;
        s32  partes    = ZEPHYRUM;
        s32  alvei     = ZEPHYRUM;
        s32  pistrina  = ZEPHYRUM;
        i32  k;
        s32  i;

    (vacuum)c;
    per (k = I; k <= SEMINA; k++)
    {
        PiscinaNotatio  ante = piscina_notare(piscina);
         OppidumClivus  clivus;
               Oppidum* o = _oppidum(piscina, k, &clivus);
           OppidumRete* r = oppidum_rete_nudum_struere(piscina, o);
          OppidumMunia* m = oppidum_munia_struere(piscina, o, r,
              oppidum_munia_formae());

        CREDO_NON_NIHIL(m);
        si (m)
        {
            constans MuniaLocus* l = _locus(m, MUNIA_PISTRINUM);

            imprimere("  semen %d: sedes %d, pistrinum: aedificium %d, "
                "ab area %d, partes %d, vitia %d\n", (integer)k,
                (integer)m->sedium, l ? (integer)m->aedificia[l->sedes]
                : -1, l ? (integer)(m->sedes[l->sedes].distantiae[
                MUNIA_AB_AREA] / OPPIDUM_UNITAS) : -1, l ? (integer)
                l->partium : 0, (integer)oppidum_munia_iudicare(o, r,
                m));
            CREDO_NON_NIHIL(_locus(m, MUNIA_PUTEUS));
            /* ubi furno locus non est, panis aliunde venit */
            CREDO_VERUM(m->munia->aliunde[MUNIA_RES_PANIS] == !l);
            pistrina += l != NIHIL;
            CREDO_AEQUALIS_S32(oppidum_munia_iudicare(o, r, m),
                ZEPHYRUM);
            CREDO_VERUM(m->domuum > XX);
            sedium += m->sedium;
            partes += l ? l->partium : ZEPHYRUM;
            per (i = ZEPHYRUM; i < m->rerum; i++)
            {
                alvei += m->res[i].positura.genus == MUNIA_PARS_ALVEUS;
            }
            oppidum_munia_occupare(o, m);
            CREDO_VERUM(o->occupatorum >= (l ? III : I));
            si (l)
            {
                OppidumCaminus fumarium;

                /* pistrinum semper caminum habet, supra tectum */
                CREDO_VERUM(oppidum_caminum_locare(
                    &o->aedificia[m->aedificia[l->sedes]], &fumarium));
                CREDO_VERUM(fumarium.os > fumarium.pes);
            }
        }
        piscina_reficere(piscina, ante);
    }
    imprimere("  sedes %d, partes pistrinorum %d, alvei %d\n",
        (integer)sedium, (integer)partes, (integer)alvei);
    /* pleraque pistrina omnes partes capiunt */
    CREDO_VERUM(pistrina >= SEMINA - I);
    CREDO_VERUM(partes >= VIII * pistrina);
    CREDO_VERUM(alvei >= SEMINA * III / IV);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_statuae (
    CredoContextus* c)
{
          Piscina* piscina = piscina_generare_dynamicum("munia", I
              << XX);
    OppidumClivus  clivus;
          Oppidum* o = _oppidum(piscina, I, &clivus);
      OppidumRete* r = oppidum_rete_nudum_struere(piscina, o);
     OppidumMunia* m = oppidum_munia_struere(piscina, o, r,
         oppidum_munia_formae());
      OppidumPars fixae;
      OppidumPars vivae;

    (vacuum)c;
    CREDO_VERUM(oppidum_munia_statuas_struere(piscina, m, NIHIL, NIHIL,
        &fixae, &vivae));
    CREDO_NON_NIHIL(fixae.pictura);
    CREDO_NON_NIHIL(fixae.gressus);
    CREDO_NON_NIHIL(vivae.pictura);
    CREDO_NIHIL(vivae.gressus);
    CREDO_VERUM(fixae.triangula > M && fixae.triangula < XII * M);
    imprimere("  triangula %u + %u\n", (insignatus integer)
        fixae.triangula, (insignatus integer)vivae.triangula);
    piscina_destruere(piscina);
}

/* chors extra portam: solum sub ea planum calcatumque; via manet */
interior vacuum
_sectio_chors (
    CredoContextus* c)
{
    Piscina* piscina  = piscina_generare_dynamicum("munia", I << XX);
        s32  chortes  = ZEPHYRUM;
        s32  prava    = ZEPHYRUM;
        s32  motae    = ZEPHYRUM;
        i32  k;

    (vacuum)c;
    per (k = I; k <= SEMINA; k++)
    {
        PiscinaNotatio  ante = piscina_notare(piscina);
         OppidumClivus  clivus;
               Oppidum* o = _oppidum(piscina, k, &clivus);
           OppidumRete* r = oppidum_rete_nudum_struere(piscina, o);
          OppidumMunia* m = oppidum_munia_struere(piscina, o, r,
              oppidum_munia_formae());
        constans MuniaLocus* l = m ? _locus(m, MUNIA_CHORS) : NIHIL;

        si (l)
        {
            constans MuniaSedes* s = &m->sedes[l->sedes];
                            s32  altitudines[OPPIDUM_RETIS_PROBATA];
                            s32  i;
                            s32  t;
                            s32  d;

            per (i = ZEPHYRUM; i < r->punctorum && i
                 < OPPIDUM_RETIS_PROBATA; i++)
            {
                altitudines[i] = oppidum_solum(o, r->puncta[i].x,
                    r->puncta[i].z);
            }
            oppidum_munia_occupare(o, m);
            per (i = ZEPHYRUM; i < r->punctorum && i
                 < OPPIDUM_RETIS_PROBATA; i++)
            {
                motae += altitudines[i] != oppidum_solum(o,
                    r->puncta[i].x, r->puncta[i].z);
            }
            per (t = LXIV; t <= s->longitudo - LXIV; t += LXIV)
            {
                per (d = LXIV; d <= s->profunditas - LXIV; d += LXIV)
                {
                    s32 x;
                    s32 z;

                    munia_ad_mundum(s, t, d, &x, &z);
                    prava += oppidum_solum(o, x, z) < s->y - II
                        || oppidum_solum(o, x, z) > s->y + II;
                    prava += oppidum_tritum(o, x, z) == ZEPHYRUM;
                }
            }
            chortes++;
        }
        piscina_reficere(piscina, ante);
    }
    imprimere("  chortes %d, prava %d, puncta mota %d\n",
        (integer)chortes, (integer)prava, (integer)motae);
    CREDO_VERUM(chortes >= SEMINA * III / IV);
    CREDO_AEQUALIS_S32(prava, ZEPHYRUM);
    CREDO_AEQUALIS_S32(motae, ZEPHYRUM);
    piscina_destruere(piscina);
}

/* via aliena recta: punctum et directio, longitudo MUNIA_DIRECTIO */
interior s32
_a_recta (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    constans MuniaSedes* q = (constans MuniaSedes*)datum;
                    s32  d = ((x - q->x) * q->d_x + (z - q->z) * q->d_z)
                        / MUNIA_DIRECTIO;

    redde (d < ZEPHYRUM ? -d : d) - II * LXIV;
}

/* via insulae per chortem ducta: chors alibi ponitur aut nusquam */
interior vacuum
_sectio_alienae (
    CredoContextus* c)
{
    Piscina* piscina  = piscina_generare_dynamicum("munia", I << XX);
        s32  motae    = ZEPHYRUM;
        s32  in_via   = ZEPHYRUM;
        i32  k;

    (vacuum)c;
    per (k = I; k <= SEMINA; k++)
    {
        PiscinaNotatio  ante = piscina_notare(piscina);
         OppidumClivus  clivus;
               Oppidum* o = _oppidum(piscina, k, &clivus);
           OppidumRete* r = oppidum_rete_nudum_struere(piscina, o);
          OppidumMunia* m = oppidum_munia_struere(piscina, o, r,
              oppidum_munia_formae());
        constans MuniaLocus* l = m ? _locus(m, MUNIA_CHORS) : NIHIL;

        CREDO_AEQUALIS_S32(oppidum_ab_alienis(o, ZEPHYRUM, ZEPHYRUM),
            OPPIDUM_ALIENAE_PROCUL);
        si (l)
        {
            MuniaSedes via = m->sedes[l->sedes];
                   s32 t;
                   s32 d;

            munia_ad_mundum(&m->sedes[l->sedes], via.longitudo / II,
                via.profunditas / II, &via.x, &via.z);
            o->alienae          = _a_recta;
            o->alienarum_datum  = &via;
            m = oppidum_munia_struere(piscina, o, r,
                oppidum_munia_formae());
            l = m ? _locus(m, MUNIA_CHORS) : NIHIL;
            per (t = ZEPHYRUM; l && t <= m->sedes[l->sedes].longitudo;
                 t += LXIV)
            {
                per (d = ZEPHYRUM; d <= m->sedes[l->sedes].profunditas;
                     d += LXIV)
                {
                    s32 x;
                    s32 z;

                    munia_ad_mundum(&m->sedes[l->sedes], t, d, &x, &z);
                    in_via += _a_recta(&via, x, z) < II * LXIV;
                }
            }
            motae++;
        }
        piscina_reficere(piscina, ante);
    }
    CREDO_VERUM(motae > ZEPHYRUM);
    CREDO_AEQUALIS_S32(in_via, ZEPHYRUM);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semina", _sectio_semina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "chors", _sectio_chors, NIHIL, NIHIL, NIHIL, NIHIL },
    { "alienae", _sectio_alienae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statuae", _sectio_statuae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("oppidum_munia", SECTIONES);
}
