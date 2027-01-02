/* probatio_oppidum_rete.c - viae ambulandae oppidi: rete connexum,
 * ianuae et stationes attingibiles, nihil in muro; et iudex ipse vitia
 * videt */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "oppidum.h"
#include "oppidum_clivus.h"
#include "oppidum_rete.h"
#include <string.h>

#define SEMINA XXIV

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
                 Piscina* piscina = piscina_generare_dynamicum("rete",
                     I << XX);
           OppidumClivus  clivus;
                 Oppidum* o = _oppidum(piscina, I, &clivus);
             OppidumRete* r = oppidum_rete_struere(piscina, o);
    OppidumRetisIudicium  e;

    (vacuum)c;
    CREDO_NIHIL(oppidum_rete_struere(NIHIL, o));
    CREDO_NIHIL(oppidum_rete_struere(piscina, NIHIL));
    CREDO_NON_NIHIL(r);
    CREDO_FALSUM(oppidum_rete_iudicare(piscina, o, NIHIL, &e));
    CREDO_FALSUM(oppidum_rete_iudicare(piscina, NIHIL, r, &e));
    CREDO_FALSUM(oppidum_ianuam_locare(o, NIHIL, VERUM, NIHIL));
    CREDO_FALSUM(oppidum_sub_arcu(NIHIL, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM, ZEPHYRUM));
    piscina_destruere(piscina);
}

interior vacuum
_sectio_idem_semen (
    CredoContextus* c)
{
          Piscina* piscina = piscina_generare_dynamicum("rete", I
              << XX);
    OppidumClivus  clivus;
          Oppidum* o = _oppidum(piscina, V, &clivus);
      OppidumRete* a = oppidum_rete_struere(piscina, o);
      OppidumRete* b = oppidum_rete_struere(piscina, o);

    (vacuum)c;
    CREDO_NON_NIHIL(a);
    CREDO_NON_NIHIL(b);
    si (a && b)
    {
        CREDO_AEQUALIS_S32(a->punctorum, b->punctorum);
        CREDO_AEQUALIS_S32(a->iterum, b->iterum);
        CREDO_AEQUALIS_S32(a->ianuarum, b->ianuarum);
        CREDO_AEQUALIS_S32(a->stationum, b->stationum);
        CREDO_VERUM(memcmp(a->puncta, b->puncta,
            (memoriae_index)a->punctorum
                * magnitudo(OppidumRetisPunctum)) == ZEPHYRUM);
        CREDO_VERUM(memcmp(a->stationes, b->stationes,
            (memoriae_index)a->stationum
                * magnitudo(OppidumRetisStatio)) == ZEPHYRUM);
    }
    piscina_destruere(piscina);
}

/* indices intra fines, vicini congrui, par mutuum, solum sub pedibus */
interior vacuum
_formam_probare (
        constans Oppidum* o,
    constans OppidumRete* r)
{
    s32 mali     = ZEPHYRUM;
    s32 altae    = ZEPHYRUM;
    s32 portae   = ZEPHYRUM;
    s32 aurigae  = ZEPHYRUM;
    s32 k;
    s32 i;

    per (k = ZEPHYRUM; k < r->punctorum; k++)
    {
        constans OppidumRetisPunctum* q = &r->puncta[k];
        s32 h = q->y - oppidum_solum(o, q->x, q->z);
        b32 in_area = q->numerus > ZEPHYRUM;

        per (i = ZEPHYRUM; i < q->numerus; i++)
        {
            constans OppidumRetisIter* e =
                &r->itinera[r->vicini[q->primus + i]];

            mali     += e->a != k && e->b != k;
            in_area  = in_area && e->genus == OPPIDUM_ITER_AREA;
        }
        /* area plana supra clivum exstat: altitudo eius ipsa; cetera
         * pavimenta paulum supra solum sunt, numquam infra */
        altae += in_area ? q->y != o->area.y : h < -OPPIDUM_UNITAS / IV
            || h > V * OPPIDUM_UNITAS;
    }
    per (k = ZEPHYRUM; k < r->iterum; k++)
    {
        constans OppidumRetisIter* e = &r->itinera[k];

        mali += e->a < ZEPHYRUM || e->a >= r->punctorum
            || e->b < ZEPHYRUM || e->b >= r->punctorum || e->a == e->b
            || e->longitudo <= ZEPHYRUM;
        portae += e->genus == OPPIDUM_ITER_PORTA && e->caput
            > ZEPHYRUM;
        mali += (e->genus == OPPIDUM_ITER_SCALAE)
            != (e->gradus_altitudo > ZEPHYRUM);
    }
    per (k = ZEPHYRUM; k < r->stationum; k++)
    {
        constans OppidumRetisStatio* s = &r->stationes[k];

        aurigae  += s->genus == OPPIDUM_STATIO_PORTA;
        mali      += s->par >= r->stationum || (s->par >= ZEPHYRUM
            && r->stationes[s->par].par != k);
        mali      += (s->genus == OPPIDUM_STATIO_AREA) != (s->par
            >= ZEPHYRUM);
    }
    CREDO_AEQUALIS_S32(mali, ZEPHYRUM);
    CREDO_AEQUALIS_S32(altae, ZEPHYRUM);
    CREDO_AEQUALIS_S32(portae, IV);
    CREDO_AEQUALIS_S32(aurigae, I);
}

/* puncta viae inferioris quae murum aream retinentem tangunt aut
 * sub area iacent */
interior s32
_ad_murum_areae (
        constans Oppidum* o,
    constans OppidumRete* r)
{
    constans OppidumArea* a = &o->area;
                     s32  n = ZEPHYRUM;
                     s32  k;

    per (k = ZEPHYRUM; a->adest && k < r->punctorum; k++)
    {
        constans OppidumRetisPunctum* q = &r->puncta[k];
                                 s32  linea;

        si (   q->y >= a->y - OPPIDUM_UNITAS || q->x <= a->x[III]
            || q->x >= a->x[II] || q->z < a->z[ZEPHYRUM])
        {
            perge;
        }
        linea = a->z[III] + (a->z[II] - a->z[III]) * (q->x - a->x[III])
            / (a->x[II] - a->x[III]);
        n += q->z < linea || oppidum_a_segmento(q->x, q->z, a->x[III],
            a->z[III], a->x[II], a->z[II]) < 29 ? I : ZEPHYRUM;
    }
    redde n;
}

/* oppidum supra rupem viam angustiorem habet: murus areae linea mediam
 * viae premit. Hic area ad viam promovetur */
interior vacuum
_sectio_murus_areae (
    CredoContextus* c)
{
    Piscina* piscina  = piscina_generare_dynamicum("rete", I << XX);
        s32  premit   = ZEPHYRUM;
        i32  k;

    (vacuum)c;
    per (k = I; k <= XX; k++)
    {
        OppidumClivus  clivus;
              Oppidum* o = _oppidum(piscina, k, &clivus);
          OppidumRete* r;

        si (!o || !o->area.adest)
        {
            perge;
        }
        r               = oppidum_rete_struere(piscina, o);
        o->area.z[II]   += OPPIDUM_UNITAS * III / II;
        o->area.z[III]  += OPPIDUM_UNITAS * III / II;
        premit          += r ? _ad_murum_areae(o, r) : ZEPHYRUM;
        r               = oppidum_rete_struere(piscina, o);
        CREDO_NON_NIHIL(r);
        si (r)
        {
            CREDO_AEQUALIS_S32(_ad_murum_areae(o, r), ZEPHYRUM);
        }
    }
    /* sine motu linea mediam murum tangeret */
    CREDO_VERUM(premit > ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_semina (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("rete", I << XX);
        i32  k;

    (vacuum)c;
    per (k = I; k <= SEMINA; k++)
    {
              PiscinaNotatio  ante = piscina_notare(piscina);
               OppidumClivus  clivus;
        OppidumRetisIudicium  e;
                     Oppidum* o = _oppidum(piscina, k, &clivus);
                 OppidumRete* r = oppidum_rete_struere(piscina, o);

        CREDO_NON_NIHIL(r);
        si (r && oppidum_rete_iudicare(piscina, o, r, &e))
        {
            CREDO_AEQUALIS_S32(e.disiuncta, ZEPHYRUM);
            CREDO_AEQUALIS_S32(e.turres_clausae, ZEPHYRUM);
            CREDO_AEQUALIS_S32(e.ianuae_clausae, ZEPHYRUM);
            CREDO_AEQUALIS_S32(e.in_muro, ZEPHYRUM);
            CREDO_AEQUALIS_S32(e.stationes_malae, ZEPHYRUM);
            CREDO_VERUM(r->ianuarum > XXX);
            CREDO_VERUM(r->stationum > XXX);
            _formam_probare(o, r);
        }
        piscina_reficere(piscina, ante);
    }
    piscina_destruere(piscina);
}

/* iudex vitia inserta videt */
interior vacuum
_sectio_iudex (
    CredoContextus* c)
{
                 Piscina* piscina = piscina_generare_dynamicum("rete",
                     I << XX);
           OppidumClivus  clivus;
                 Oppidum* o = _oppidum(piscina, II, &clivus);
             OppidumRete* r = oppidum_rete_struere(piscina, o);
    OppidumRetisIudicium  e;
                     s32  numerus;
                     s32  x;
                     s32  k;

    (vacuum)c;
    CREDO_NON_NIHIL(r);
    si (!r)
    {
        piscina_destruere(piscina);
        redde;
    }
    /* punctum in medio aedificio */
    x               = r->puncta[X].x;
    r->puncta[X].x  = (o->aedificia[ZEPHYRUM].x[ZEPHYRUM]
        + o->aedificia[ZEPHYRUM].x[II]) / II;
    k               = r->puncta[X].z;
    r->puncta[X].z  = (o->aedificia[ZEPHYRUM].z[ZEPHYRUM]
        + o->aedificia[ZEPHYRUM].z[II]) / II;
    CREDO_VERUM(oppidum_rete_iudicare(piscina, o, r, &e));
    CREDO_VERUM(e.in_muro > ZEPHYRUM);
    r->puncta[X].x = x;
    r->puncta[X].z = k;
    /* rete sine vicinis disiunctum est */
    numerus = r->puncta[r->itinera[ZEPHYRUM].a].numerus;
    per (k = ZEPHYRUM; k < r->punctorum; k++)
    {
        r->puncta[k].numerus = ZEPHYRUM;
    }
    CREDO_VERUM(numerus > ZEPHYRUM);
    CREDO_VERUM(oppidum_rete_iudicare(piscina, o, r, &e));
    CREDO_VERUM(e.disiuncta > ZEPHYRUM);
    CREDO_AEQUALIS_S32(e.turres_clausae, I);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "idem_semen", _sectio_idem_semen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semina", _sectio_semina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iudex", _sectio_iudex, NIHIL, NIHIL, NIHIL, NIHIL },
    { "murus_areae", _sectio_murus_areae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("oppidum_rete", SECTIONES);
}
