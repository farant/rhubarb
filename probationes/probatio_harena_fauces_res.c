/* probatio_harena_fauces_res.c - "Hungry hole" via tota: emitur aut
 * apud dominum victum invenitur, H aut baculo sinistro presso agit,
 * summa II, servatur et ex plagula iterum agit */

#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "gigas_mores.h"
#include "harena_descensus.h"
#include "harena_fauces.h"
#include "harena_fenestra.h"
#include "piscina.h"
#include "possessiones.h"
#include "pugna_mores.h"
#include <stdio.h>
#include <string.h>

#define DIMIDIUM     10.0f
#define GRADUS_USUS  900u
#define SEMINA       CD

nomen structura {
         HarenaDescensus d;
                   Pugna p;
              PugnaMores pugnae;
           HypogeumMores incolarum;
              GigasMores gigantis;
              GigasMores truces;
       HarenaMercesMores mercium;
       HarenaFaucesMores fauces;
    HarenaDescensusMores mores;
           PugnaVoluntas voluntates[PUGNA_ATHLETAE];
                Ligamina ligamina;
} Ludus;

hic_manens Ludus _ludus;

interior Ludus*
_parare (
    CredoContextus* c)
{
    Ludus* l = &_ludus;

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->pugnae           = pugna_mores_ordinarii();
    l->incolarum        = hypogeum_mores_ordinarii();
    l->gigantis         = gigas_mores_ordinarii();
    l->truces           = trux_mores_ordinarii();
    l->mercium          = harena_merces_mores_ordinarii();
    l->mercium.castra   = C;
    l->fauces           = harena_fauces_mores_ordinarii();
    l->mores.pugnae     = &l->pugnae;
    l->mores.incolarum  = &l->incolarum;
    l->mores.gigantis   = &l->gigantis;
    l->mores.truces     = &l->truces;
    l->mores.mercium    = &l->mercium;
    l->mores.fauces     = &l->fauces;
    CREDO_NECESSE(harena_descensus_creare(&l->d, c->piscina));
    CREDO_NECESSE(harena_ligamina_initiare(&l->ligamina));
    redde l;
}

interior vacuum
_gradus (
    Ludus* l,
      i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        (vacuum)harena_descensus_gradi(&l->d, &l->p, &l->mores,
            l->voluntates, DIMIDIUM);
    }
}

/* clavis aut bulla per tabulam ligaminum veram ad petitionem; deinde
 * soluta. Redde: lusor foramen est? */
interior b32
_premere (
    Ludus* l,
      b32  per_baculum)
{
    b32 est;

    si (per_baculum)
    {
        ModeramenNotitia n;

        memset(&n, ZEPHYRUM, magnitudo(n));
        n.genus          = MODERAMEN_NOTITIA_MUTATA;
        n.lectio.bullae  = (i32)I << MODERAMEN_BULLA_BACULUS_SINISTER;
        ligamina_notitiam_accipere(&l->ligamina, &n);
        n.lectio.bullae  = ZEPHYRUM;
        ligamina_notitiam_accipere(&l->ligamina, &n);
    }
    alioquin
    {
        Eventus e;

        memset(&e, ZEPHYRUM, magnitudo(e));
        e.genus                = EVENTUS_CLAVIS_DEPRESSUS;
        e.datum.clavis.clavis  = (clavis_t)'h';
        e.datum.clavis.runa    = (s32)'h';
        (vacuum)ligamina_eventum_accipere(&l->ligamina, &e);
        e.genus = EVENTUS_CLAVIS_LIBERATUS;
        (vacuum)ligamina_eventum_accipere(&l->ligamina, &e);
    }
    l->d.fauces->petunt[ZEPHYRUM] = ligamina_ictum(&l->ligamina,
        HARENA_ACTIO_FAUCES);
    CREDO_VERUM(l->d.fauces->petunt[ZEPHYRUM]);
    _gradus(l, I);
    est = harena_fauces_lusor(l->d.fauces) == ZEPHYRUM;
    l->d.fauces->petunt[ZEPHYRUM] = ligamina_ictum(&l->ligamina,
        HARENA_ACTIO_FAUCES);
    CREDO_FALSUM(l->d.fauces->petunt[ZEPHYRUM]);
    _gradus(l, I);
    redde est;
}

/* lusor in locum planum et liberum extra castra; hostes absunt */
interior b32
_in_campum (
    Ludus* l)
{
    HarenaHypogeum* h = &l->d.hypogeum;
               s32  c;
               i32  k;

    h->incolae.numerus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        l->p.creaturae[k].adest = FALSUM;
    }
    per (c = ZEPHYRUM; c < h->solum.cubiculorum; c++)
    {
        f32 x;
        f32 z;

        harena_hypogeum_medium(h, c, &x, &z);
        si (   h->solum.cubicula[c].munus == HYPOGEUM_COMMUNE
            && harena_fauces_licet(h, x, z, 2.0f))
        {
            PugnaAthleta* a = &l->p.athletae[ZEPHYRUM];

            a->x        = x;
            a->y        = 0.0f;
            a->z        = z;
            a->in_solo  = VERUM;
            a->actus    = PUGNA_LIBER;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* solum cum castris ubi res venit; index mercis */
interior s32
_tabernam_quaerere (
    Ludus* l)
{
    i64 semen;
    i32 k;

    per (semen = I; semen < SEMINA; semen++)
    {
        CREDO_NECESSE(harena_descensus_incipere(&l->d, &l->p, &l->mores,
            semen, I));
        _gradus(l, I);
        si (l->d.merces.cubiculum == HYPOGEUM_ABEST)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
        {
            si (l->d.merces.taberna.merx[k] == PECULIUM_FAUCES)
            {
                redde (s32)k;
            }
        }
    }
    redde -(s32)I;
}

interior vacuum
_sectio_emitur (
    CredoContextus* c)
{
            Ludus* l        = _parare(c);
         Peculium* p        = &l->d.merces.peculium;
              s32  pretium  = l->mercium.peculium
                  .pretium[PECULIUM_FAUCES];
              s32  merx;
              f32  x;
              f32  z;

    CREDO_GRADUS("in taberna vera ictu emitur");
    merx = _tabernam_quaerere(l);
    CREDO_NECESSE(merx >= ZEPHYRUM);
    CREDO_NECESSE(_in_campum(l));
    CREDO_FALSUM(_premere(l, FALSUM));
    CREDO_VERUM(p->res[PECULIUM_FAUCES] == ZEPHYRUM);
    peculium_nummos_addere(p, pretium + (s32)III);
    harena_hypogeum_in_cubiculo(&l->d.hypogeum, &l->p,
        l->d.merces.cubiculum);
    harena_merces_locus(&l->d.merces, &l->d.hypogeum, (i32)merx, &x,
        &z);
    l->p.athletae[ZEPHYRUM].x = x;
    l->p.athletae[ZEPHYRUM].z = z;
    _gradus(l, II);
    CREDO_AEQUALIS_S32(l->d.merces.ad_mercem, merx);
    l->voluntates[ZEPHYRUM].ictus = VERUM;
    _gradus(l, I);
    l->voluntates[ZEPHYRUM].ictus = FALSUM;
    CREDO_AEQUALIS_S32(p->res[PECULIUM_FAUCES], (s32)I);
    CREDO_AEQUALIS_S32(p->nummi, (s32)III);
    _gradus(l, XL);

    CREDO_GRADUS("in castris ipsis non aperitur, usus manet");
    CREDO_FALSUM(_premere(l, FALSUM));
    CREDO_AEQUALIS_I32(l->d.fauces->usus[ZEPHYRUM], ZEPHYRUM);

    CREDO_GRADUS("H: semel in hoc solo");
    CREDO_NECESSE(_in_campum(l));
    CREDO_VERUM(_premere(l, FALSUM));
    _gradus(l, GRADUS_USUS);
    CREDO_AEQUALIS_I32(harena_fauces_lusor(l->d.fauces),
        HARENA_FAUCES_NEMO);
    CREDO_FALSUM(_premere(l, FALSUM));
    CREDO_FALSUM(_premere(l, VERUM));
}

interior vacuum
_sectio_invenitur (
    CredoContextus* c)
{
       Ludus* l = _parare(c);
    Peculium* p = &l->d.merces.peculium;
         i32  k;

    CREDO_GRADUS("dominus victus relinquit; summa duae sunt");
    l->mercium.faucium = C;
    CREDO_NECESSE(harena_descensus_incipere(&l->d, &l->p, &l->mores, V,
        I));
    _gradus(l, I);
    CREDO_NECESSE(_in_campum(l));
    per (k = I; k <= III; k++)
    {
        l->d.hypogeum.gigantes.numerus  = I;
        l->d.hypogeum.gigas_victus      = VERUM;
        l->d.merces.gigas               = FALSUM;
        _gradus(l, II);
        CREDO_AEQUALIS_S32(p->res[PECULIUM_FAUCES], (s32)(k < II ? k
            : II));
    }
    l->d.hypogeum.gigantes.numerus = ZEPHYRUM;

    CREDO_GRADUS("summa habita nulla taberna eam offert");
    per (k = I; k <= M; k++)
    {
        Taberna t;
            i32 j;

        peculium_tabernam_struere(p, &l->mercium.peculium, VII, (s32)k,
            &t);
        per (j = ZEPHYRUM; j < PECULIUM_MERCES; j++)
        {
            CREDO_FALSUM(t.merx[j] == PECULIUM_FAUCES);
        }
    }

    CREDO_GRADUS("baculus sinister pressus: bis, non ter");
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_NECESSE(_in_campum(l));
        CREDO_VERUM(_premere(l, VERUM) == (k < II));
        _gradus(l, GRADUS_USUS);
    }
    CREDO_AEQUALIS_I32(l->d.fauces->usus[ZEPHYRUM], II);
    CREDO_AEQUALIS_S32(p->res[PECULIUM_FAUCES], (s32)II);
}

interior vacuum
_sectio_servatur (
    CredoContextus* c)
{
                   Ludus* l = _parare(c);
               character  via[DXII];
            Possessiones  data;
            Possessiones  lecta;
     LudusServatusStatus  status;
    PossessionesServatae* s;

    CREDO_GRADUS("duae in plagulam et ex plagula in descensum novum");
    sprintf(via, "%.300s/lusor.volumen", credo_area(c));
    possessiones_incipere(&data);
    CREDO_VERUM(peculium_invenire(&data.peculium, &l->mercium.peculium,
        PECULIUM_FAUCES));
    CREDO_VERUM(peculium_invenire(&data.peculium, &l->mercium.peculium,
        PECULIUM_FAUCES));
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_S32(lecta.peculium.res[PECULIUM_FAUCES], ZEPHYRUM);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)M));
    possessiones_claudere(s);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_S32(lecta.peculium.res[PECULIUM_FAUCES], (s32)II);
    possessiones_claudere(s);

    CREDO_NECESSE(harena_descensus_incipere(&l->d, &l->p, &l->mores, V,
        I));
    l->d.merces.peculium = lecta.peculium;
    _gradus(l, I);
    CREDO_NECESSE(_in_campum(l));
    CREDO_AEQUALIS_I32(harena_fauces_residui(l->d.fauces,
        l->d.merces.peculium.res[PECULIUM_FAUCES], ZEPHYRUM), II);
    CREDO_VERUM(_premere(l, FALSUM));
    CREDO_AEQUALIS_I32(harena_fauces_residui(l->d.fauces,
        l->d.merces.peculium.res[PECULIUM_FAUCES], ZEPHYRUM), I);
    CREDO_AEQUALIS_I32(harena_fauces_residui(l->d.fauces,
        l->d.merces.peculium.res[PECULIUM_FAUCES], I), II);
    /* uti non consumit: servatum idem manet */
    CREDO_AEQUALIS_S32(l->d.merces.peculium.res[PECULIUM_FAUCES],
        (s32)II);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "emitur", _sectio_emitur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "invenitur", _sectio_invenitur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "servatur", _sectio_servatur, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_fauces_res", SECTIONES);
}
