/* harena_descensus.c - vide harena_descensus.h */

#include "harena_descensus.h"
#include "sors.h"
#include <string.h>

#define EXITUS_PROPE  2.4f     /* a medio scalae: iuxta capsam eius;
                                * qui advenit paulo ultra stat */
#define EXITUS_VERSUS 0.5f     /* cosinus: scalam spectat */
#define SCAENAE_ADVENTUS XXX   /* tenebrae initii iam cesserunt */
#define BELLI_PRAEDAE 0.3f     /* pars solita: turres semper necant */
#define BELLI_NUMMI   40       /* solum unum: ultra nihil cadit */
#define DUCIS_NUMMI   VI
#define DUCUM_PER_PUNCTUM  V
#define TURBAE_PRAEDAE 0.08f
#define TURBAE_NUMMI  60
#define TURBAE_PARS   V        /* tot e turba semel docent */


/* ==================================================
 * Initium
 * ================================================== */

i64
harena_descensus_semen (
    i64 semen,
    s32 x,
    s32 z)
{
    i64 locus = ((i64)(i32)x << XXXII) | (i64)(i32)z;
   Sors sors;

    si (locus == ZEPHYRUM)
    {
        redde semen;      /* locus primus semen ipsum servat */
    }
    sors_seminare(&sors, semen, locus);
    redde (i64)sors_proximum(&sors) + I;
}

b32
harena_descensus_creare (
    HarenaDescensus* d,
            Piscina* piscina)
{
    memset(d, ZEPHYRUM, magnitudo(*d));
    d->piscina  = piscina;
    d->saltus   = (HarenaSaltus*)piscina_allocare(piscina,
        magnitudo(HarenaSaltus));
    d->carrus   = (HarenaCarrus*)piscina_allocare(piscina,
        magnitudo(HarenaCarrus));
    d->vorago   = (HarenaVorago*)piscina_allocare_ordinatum(piscina,
        magnitudo(HarenaVorago), VIII);
    d->bellum   = (HarenaBellum*)piscina_allocare_ordinatum(piscina,
        magnitudo(HarenaBellum), VIII);
    d->circus   = (HarenaCircus*)piscina_allocare_ordinatum(piscina,
        magnitudo(HarenaCircus), VIII);
    d->turba    = (HarenaTurba*)piscina_allocare_ordinatum(piscina,
        magnitudo(HarenaTurba), VIII);
    si (d->turba)
    {
        memset(d->turba, ZEPHYRUM, magnitudo(*d->turba));
    }
    d->furtum   = (HarenaFurtum*)piscina_allocare_ordinatum(piscina,
        magnitudo(HarenaFurtum), VIII);
    si (d->furtum)
    {
        memset(d->furtum, ZEPHYRUM, magnitudo(*d->furtum));
    }
    si (d->circus)
    {
        memset(d->circus, ZEPHYRUM, magnitudo(*d->circus));
    }
    si (d->bellum)
    {
        memset(d->bellum, ZEPHYRUM, magnitudo(*d->bellum));
    }
    si (d->vorago)
    {
        memset(d->vorago, ZEPHYRUM, magnitudo(*d->vorago));
    }
    d->dolia     = harena_dolia_creare(piscina);
    d->machinae  = harena_machinae_creare(piscina);
    d->fauces    = harena_fauces_creare(piscina);
    redde d->saltus != NIHIL && d->carrus != NIHIL
        && d->vorago != NIHIL && d->bellum != NIHIL
        && d->circus != NIHIL && d->turba != NIHIL
        && d->furtum != NIHIL
        && d->dolia != NIHIL && d->machinae != NIHIL
        && d->fauces != NIHIL;
}

interior vacuum
_locum_novum (
    HarenaDescensus* d)
{
    d->adventus        = ZEPHYRUM;
    d->post_casum      = ZEPHYRUM;
    d->ad_exitum       = FALSUM;
    d->exitus_petitur  = FALSUM;
    harena_iactus_incipere(&d->iactus);
    harena_elementa_incipere(&d->elementa);
    pugna_ictus_purgare(&d->ictus);
    harena_fauces_vacare(d->fauces);
}

/* artes ictuum: post pugnam ipsam, ante elementa */
interior vacuum
_ictus_agere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores)
{
    pugna_ictus_gradi(&d->ictus, pugna, mores->pugnae, mores->elementa
        ? &d->elementa.leges : NIHIL, PUGNA_DT);
}

b32
harena_descensus_incipere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              i64  semen,
                              i32  athletarum)
{
    harena_ordo_incipere(&d->ordo, semen);
    d->semen             = semen;
    d->socius_exspectat  = FALSUM;
    d->in_bello          = FALSUM;
    d->in_saltu          = FALSUM;
    d->in_carro          = FALSUM;
    d->in_circo          = FALSUM;
    d->in_furto          = FALSUM;
    d->in_voragine       = FALSUM;
    d->in_turba          = FALSUM;
    _locum_novum(d);
    si (!harena_hypogeum_incipere(&d->hypogeum, pugna, mores->pugnae,
        mores->incolarum, athletarum, semen))
    {
        redde FALSUM;
    }
    si (   mores->mercium && !harena_hypogeum_castra_sinere(
        &d->hypogeum, pugna, mores->pugnae, mores->incolarum,
        mores->mercium->castra))
    {
        redde FALSUM;
    }
    harena_merces_incipere(&d->merces, ZEPHYRUM, semen);
    d->hypogeum.gigantis  = mores->gigantis;
    d->hypogeum.truces    = mores->truces;
    redde harena_hypogeum_dolia_dare(&d->hypogeum, d->dolia);
}

b32
harena_descensus_ex_viatico (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              i64  semen,
          constans HarenaViaticum* viaticum)
{
    redde harena_descensus_incipere(d, pugna, mores, semen,
            viaticum->athletarum)
        && harena_hypogeum_ex_viatico(&d->hypogeum, pugna,
            mores->pugnae, mores->incolarum, viaticum);
}


/* ==================================================
 * Sola pro hypogeo: a latere, vorago
 * ================================================== */

s32
harena_descensus_vita (
         constans HarenaDescensus* d,
    constans HarenaDescensusMores* mores)
{
    redde harena_hypogeum_vita(&d->hypogeum, mores->pugnae);
}

s32
harena_descensus_profunditas (
    constans HarenaDescensus* d)
{
    redde d->in_saltu ? d->saltus->profunditas
        : d->in_carro ? d->carrus->profunditas
        : d->in_circo ? d->circus->profunditas
        : d->in_furto ? d->furtum->profunditas
        : d->in_voragine ? d->vorago->profunditas
        : d->in_bello ? d->bellum->profunditas
        : d->in_turba ? d->turba->profunditas
        : d->hypogeum.solum.profunditas;
}

b32
harena_descensus_commilito_adest (
    constans HarenaDescensus* d)
{
    redde d->in_bello && d->bellum->commilito.adest;
}

b32
harena_descensus_scaena_agitur (
    constans HarenaDescensus* d)
{
    redde d->in_bello && harena_bellum_scaena_agitur(d->bellum);
}

i32
harena_descensus_persona (
    constans HarenaDescensus* d,
                         i32  k,
                         i32  solita)
{
    redde k == I && harena_descensus_commilito_adest(d)
        ? d->bellum->commilito.persona : solita;
}

b32
harena_descensus_oculo_alio (
    constans HarenaDescensus* d)
{
    redde d->in_saltu || d->in_carro || d->in_voragine
        || d->in_circo;
}

b32
harena_descensus_extra_hypogeum (
    constans HarenaDescensus* d)
{
    redde harena_descensus_oculo_alio(d) || d->in_bello || d->in_turba
        || d->in_furto;
}

/* genus cuius intervalla[] hic non ponitur numquam sua sponte venit */
interior HarenaOrdoMores
_mores_ordinis (
    constans HarenaDescensusMores* mores,
                              i32  athletarum)
{
    HarenaOrdoMores m;
                s32 carri = mores->carrus_per;

    memset(&m, ZEPHYRUM, magnitudo(m));
    m.saltus_per = mores->saltus_per;
    m.carrus_per = carri;
    m.athletarum = athletarum;
    /* solis a latere carri partem suam demunt */
    m.intervalla[HARENA_DESCENSUS_SALTUS]   = carri > I
        ? mores->saltus_per * carri / (carri - I)
        : carri == I ? ZEPHYRUM : mores->saltus_per;
    m.intervalla[HARENA_DESCENSUS_CIRCUS]   = mores->vehiculorum
        ? mores->saltus_per * mores->circus_per : ZEPHYRUM;
    m.intervalla[HARENA_DESCENSUS_VORAGO]    = mores->vorago_per;
    m.intervalla[HARENA_DESCENSUS_BELLUM]    = mores->bellum_per;
    m.intervalla[HARENA_DESCENSUS_FURTUM]    = mores->furtum_per;
    m.intervalla[HARENA_DESCENSUS_LUDICRUM]  = mores->ludicrum_per;
    m.intervalla[HARENA_DESCENSUS_TURBA]     = mores->turba_per;
    m.intervalla[HARENA_DESCENSUS_BELLUM_ALTUM] = mores->gigantis
        ? mores->bellum_per : ZEPHYRUM;
    m.asseclae      = mores->asseclae;
    m.puncta        = mores->puncta;
    m.turba_puncta  = mores->turba_puncta;
    redde m;
}

HarenaDescensusLocus
harena_descensus_locus (
    constans HarenaDescensusMores* mores,
                              i64  semen,
                              i32  athletarum,
                              s32  profunditas)
{
      HarenaOrdoMores m = _mores_ordinis(mores, athletarum);
    HarenaOrdoSolorum o;

    harena_ordo_incipere(&o, semen);
    redde harena_ordo_locus(&o, &m, profunditas);
}

interior PugnaMores
_mores_saltus (
         constans HarenaDescensus* d,
    constans HarenaDescensusMores* mores)
{
    PugnaMores m = *mores->pugnae;

    m.vita = harena_descensus_vita(d, mores);
    redde m;
}

/* una ex bestiolis lusoris, eadem cum idem solum rediret */
interior AsseclaForma
_rapuli_forma (
    constans HarenaDescensus* d,
                         s32  profunditas)
{
    constans Peculium* p        = &d->merces.peculium;
                  s32  numerus  = p->res[PECULIUM_ASSECLA];
                 Sors  sors;

    si (numerus <= ZEPHYRUM)
    {
        redde ASSECLA_SIMPLEX;
    }
    numerus = numerus > ASSECLAE_MAXIMUS ? ASSECLAE_MAXIMUS : numerus;
    sors_seminare(&sors, d->semen, (i64)profunditas);
    redde p->formae[sors_intra(&sors, (i32)numerus)];
}

interior b32
_pro_hypogeo_incipere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas,
             HarenaDescensusLocus  locus)
{
    PugnaMores saltantium = _mores_saltus(d, mores);
           s32 vita[PUGNA_ATHLETAE];
           i32 k;

    /* vires in scala ut in hypogeo crescunt */
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        PugnaAthleta* a = &pugna->athletae[k];

        a->alienus  = FALSUM;    /* vorago eum in scala movit */
        vita[k]     = a->vita;
        a->vita     = (a->vita > ZEPHYRUM ? a->vita : ZEPHYRUM)
            + HARENA_HYPOGEUM_REFECTIO;
    }
    si (   locus == HARENA_DESCENSUS_BELLUM
        || locus == HARENA_DESCENSUS_BELLUM_ALTUM)
    {
        harena_bellum_incipere(d->bellum, pugna, &saltantium, d->semen,
            profunditas);
        d->in_bello = VERUM;
        si (locus == HARENA_DESCENSUS_BELLUM_ALTUM && mores->gigantis)
        {
            harena_bellum_altum_facere(d->bellum, mores->gigantis,
                mores->truces);
            si (d->personarum > ZEPHYRUM)
            {
                harena_bellum_commilitonem_vocare(d->bellum, pugna,
                    &saltantium, d->personarum, d->persona);
            }
        }
    }
    alioquin si (locus == HARENA_DESCENSUS_TURBA)
    {
        harena_turba_incipere(d->turba, pugna, &saltantium,
            mores->gigantis, d->semen, profunditas);
        d->in_turba = VERUM;
    }
    alioquin si (locus == HARENA_DESCENSUS_FURTUM)
    {
        si (pugna->athletarum == I)
        {
            harena_furtum_in_descensum_incipere(d->furtum, pugna,
                &saltantium, d->semen, profunditas,
                _rapuli_forma(d, profunditas));
            d->in_furto = VERUM;
        }
    }
    alioquin si (   locus == HARENA_DESCENSUS_VORAGO
                 || locus == HARENA_DESCENSUS_LUDICRUM)
    {
        d->vorago->ludicra  = locus == HARENA_DESCENSUS_LUDICRUM;
        d->in_voragine = harena_vorago_incipere(d->vorago, pugna,
            &saltantium, d->semen, profunditas);
    }
    alioquin si (locus == HARENA_DESCENSUS_CIRCUS)
    {
        d->in_circo = mores->vehiculorum && harena_circus_incipere(
            d->circus, pugna, &saltantium, mores->vehiculorum, d->semen,
            profunditas, d->piscina);
    }
    alioquin si (locus == HARENA_DESCENSUS_CARRUS)
    {
        d->in_carro = harena_carrus_incipere(d->carrus, pugna,
            &saltantium, d->semen, profunditas, d->piscina);
    }
    alioquin
    {
        d->in_saltu = harena_saltus_incipere(d->saltus, pugna,
            &saltantium, d->semen, profunditas, d->piscina);
    }
    si (harena_descensus_extra_hypogeum(d))
    {
        _locum_novum(d);
        redde VERUM;
    }
    /* scala solita eas iterum dabit */
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        pugna->athletae[k].vita = vita[k];
    }
    redde FALSUM;
}

b32
harena_descensus_in_saltum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas)
{
    redde _pro_hypogeo_incipere(d, pugna, mores, profunditas,
        HARENA_DESCENSUS_SALTUS);
}

b32
harena_descensus_in_carrum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas)
{
    redde _pro_hypogeo_incipere(d, pugna, mores, profunditas,
        HARENA_DESCENSUS_CARRUS);
}

b32
harena_descensus_in_circum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas)
{
    redde _pro_hypogeo_incipere(d, pugna, mores, profunditas,
        HARENA_DESCENSUS_CIRCUS);
}

b32
harena_descensus_in_voraginem (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas)
{
    redde _pro_hypogeo_incipere(d, pugna, mores, profunditas,
        HARENA_DESCENSUS_VORAGO);
}

b32
harena_descensus_in_ludicrum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas)
{
    redde _pro_hypogeo_incipere(d, pugna, mores, profunditas,
        HARENA_DESCENSUS_LUDICRUM);
}

b32
harena_descensus_in_bellum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas)
{
    redde _pro_hypogeo_incipere(d, pugna, mores, profunditas,
        HARENA_DESCENSUS_BELLUM);
}

b32
harena_descensus_in_bellum_altum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas)
{
    redde _pro_hypogeo_incipere(d, pugna, mores, profunditas,
        HARENA_DESCENSUS_BELLUM_ALTUM);
}

b32
harena_descensus_in_turbam (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas)
{
    redde _pro_hypogeo_incipere(d, pugna, mores, profunditas,
        HARENA_DESCENSUS_TURBA);
}

b32
harena_descensus_in_furtum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas)
{
    redde _pro_hypogeo_incipere(d, pugna, mores, profunditas,
        HARENA_DESCENSUS_FURTUM);
}

/* solum proprium quod @profunditas habet, et incipit. Unde quisque
 * veniat nihil refert: scala hypogei et finis soli alius hinc ambo
 * eligunt. FALSUM: hypogeum solitum */
interior b32
_locum_proprium_incipere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas)
{
         HarenaOrdoMores m      = _mores_ordinis(mores,
             pugna->athletarum);
    HarenaDescensusLocus locus  = harena_ordo_locus(&d->ordo, &m,
        profunditas);

    harena_ordo_notare(&d->ordo, &m, profunditas, locus);
    redde locus != HARENA_DESCENSUS_HYPOGEUM
        && (_pro_hypogeo_incipere(d, pugna, mores, profunditas, locus)
        || ((locus == HARENA_DESCENSUS_CARRUS
        || locus == HARENA_DESCENSUS_CIRCUS)
        && _pro_hypogeo_incipere(d, pugna, mores, profunditas,
        HARENA_DESCENSUS_SALTUS)));
}

/* commilito solo suo manet: infra lusor iterum solus est */
interior vacuum
_commilitonem_dimittere (
    HarenaDescensus* d,
              Pugna* pugna)
{
    si (!harena_descensus_commilito_adest(d))
    {
        redde;
    }
    d->bellum->commilito.adest     = FALSUM;
    d->bellum->commilitonem_habet  = FALSUM;
    pugna->athletarum              = I;
    d->iactus.modi[I]              = ZEPHYRUM;
    d->iactus.arci[I]              = ZEPHYRUM;
    d->ictus.lusores[I].modi       = ZEPHYRUM;
    memset(&d->iactus.voluntates[I], ZEPHYRUM,
        magnitudo(d->iactus.voluntates[I]));
}

/* voluntas et artes athletae I, dum commilito est */
interior vacuum
_commilitonem_agere (
    HarenaDescensus* d,
     constans Pugna* pugna,
      PugnaVoluntas* voluntas)
{
    Commilito* c = &d->bellum->commilito;

    commilito_personam_vitare(c, d->personarum, d->persona);
    d->iactus.modi[I]         = c->artes[COMMILITO_GLANS];
    d->iactus.arci[I]         = c->artes[COMMILITO_ARCUS];
    d->ictus.lusores[I].modi  = c->artes[COMMILITO_ICTUS];
    harena_bellum_commilito_velle(d->bellum, pugna, voluntas,
        &d->iactus.voluntates[I]);
}

/* post tale solum @profunditas: solum proximum, saepius hypogeum */
interior HarenaDescensusEventus
_infra_pergere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas)
{
    HarenaViaticum v;

    _commilitonem_dimittere(d, pugna);
    /* amuleta et corda addita hypogeum interim servavit */
    d->in_bello     = FALSUM;
    d->in_turba     = FALSUM;
    d->in_saltu     = FALSUM;
    d->in_carro     = FALSUM;
    d->in_circo     = FALSUM;
    d->in_furto     = FALSUM;
    d->in_voragine  = FALSUM;
    si (_locum_proprium_incipere(d, pugna, mores, profunditas + I))
    {
        redde HARENA_DESCENSUS_LOCUS_NOVUS;
    }
    harena_hypogeum_viaticum(&d->hypogeum, pugna, &v);
    v.profunditas = profunditas + I;
    _locum_novum(d);
    redde harena_hypogeum_ex_viatico(&d->hypogeum, pugna, mores->pugnae,
        mores->incolarum, &v)
        ? HARENA_DESCENSUS_LOCUS_NOVUS : HARENA_DESCENSUS_FRACTUS;
}

interior HarenaDescensusEventus
_carrum_agere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
           constans PugnaVoluntas* voluntates,
                              b32  petitur)
{
    PugnaMores vehentium = _mores_saltus(d, mores);

    harena_carrus_gradi(d->carrus, pugna, &vehentium, voluntates);
    d->merces.capti = ZEPHYRUM;        /* sono: glandes viae */
    si (mores->mercium && d->carrus->capti > ZEPHYRUM)
    {
        peculium_nummos_addere(&d->merces.peculium,
            (s32)d->carrus->capti);
        d->merces.capti = (s32)d->carrus->capti;
    }
    si (harena_carrus_peractum(d->carrus))
    {
        redde _infra_pergere(d, pugna, mores,
            d->carrus->profunditas);
    }
    si (pugna->exitus == PUGNA_PERDITA)
    {
        d->post_casum++;
        si (d->post_casum > HARENA_DESCENSUS_CASUS && petitur)
        {
            harena_carrus_resurgere(d->carrus, pugna, &vehentium);
            d->post_casum = ZEPHYRUM;
        }
    }
    redde HARENA_DESCENSUS_PERGIT;
}

/* nemo perdit: quo quisque loco venit, eo plures glandes */
interior HarenaDescensusEventus
_circum_agere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
           constans PugnaVoluntas* voluntates)
{
    harena_circus_gradi(d->circus, pugna, mores->vehiculorum,
        voluntates);
    d->merces.capti = ZEPHYRUM;        /* sono: glandes viae */
    si (mores->mercium && d->circus->capti > ZEPHYRUM)
    {
        peculium_nummos_addere(&d->merces.peculium,
            (s32)d->circus->capti);
        d->merces.capti = (s32)d->circus->capti;
    }
    redde harena_circus_peractum(d->circus)
        ? _infra_pergere(d, pugna, mores, d->circus->profunditas)
        : HARENA_DESCENSUS_PERGIT;
}

/* cadere non licet: nemo hic moritur */
interior HarenaDescensusEventus
_voraginem_agere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
           constans PugnaVoluntas* voluntates)
{
    PugnaMores leges = _mores_saltus(d, mores);

    harena_vorago_gradi(d->vorago, pugna, &leges,
        d->vorago->genus == HARENA_CAMERA_OFFICINAE ? mores->truces
        : mores->gigantis, voluntates);
    d->merces.capti = ZEPHYRUM;        /* sono: nummi mensae */
    si (mores->mercium && d->vorago->nummi > ZEPHYRUM)
    {
        peculium_nummos_addere(&d->merces.peculium,
            (s32)d->vorago->nummi);
        d->merces.capti = (s32)d->vorago->nummi;
    }
    si (harena_vorago_peractum(d->vorago))
    {
        s32 profunditas = d->vorago->profunditas;

        harena_vorago_dimittere(d->vorago);
        redde _infra_pergere(d, pugna, mores, profunditas);
    }
    redde HARENA_DESCENSUS_PERGIT;
}

/* nemo cadit; corvus cuique rei glandes dat */
interior HarenaDescensusEventus
_furtum_agere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
           constans PugnaVoluntas* voluntates)
{
    PugnaMores leges = _mores_saltus(d, mores);

    harena_furtum_gradi(d->furtum, pugna, &leges, voluntates);
    d->merces.capti = ZEPHYRUM;        /* sono: glandes corvi */
    si (mores->mercium && d->furtum->eventus.reddita >= ZEPHYRUM)
    {
        peculium_nummos_addere(&d->merces.peculium,
            (s32)FURTI_PRAEMIUM);
        d->merces.capti = (s32)FURTI_PRAEMIUM;
    }
    si (!harena_furtum_peractum(d->furtum))
    {
        redde HARENA_DESCENSUS_PERGIT;
    }
    pugna->exitus                      = PUGNA_PUGNATUR;
    pugna->athletae[ZEPHYRUM].alienus  = FALSUM;
    si (d->socius_exspectat)
    {
        d->socius_exspectat  = FALSUM;
        pugna->athletarum    = II;
        pugna_athletam_erigere(pugna, mores->pugnae, I, 0.0f);
    }
    redde _infra_pergere(d, pugna, mores, d->furtum->profunditas);
}

/* mundus stat dum eligitur aut scaena agitur: nihil novi pingitur aut sonat */
interior vacuum
_eventus_vacare (
    HarenaDescensus* d,
              Pugna* pugna)
{
    pugna->eventuum              = ZEPHYRUM;
    d->iactus.missilia.eventuum  = ZEPHYRUM;
    d->ictus.eventuum            = ZEPHYRUM;
    d->merces.capti              = ZEPHYRUM;
    d->merces.emit               = FALSUM;
    d->merces.negat              = FALSUM;
    pugna_elementa_eventus_vacare(&d->elementa.leges);
}

/* potentiae lusoris ut in hypogeo, 'facie' pro hypogeo data */
interior HarenaDescensusEventus
_bellum_agere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
           constans PugnaVoluntas* voluntates,
                              b32  petitur)
{
      HarenaBellum* b      = d->bellum;
        PugnaMores  leges  = _mores_saltus(d, mores);
      PugnaAthleta  priores[PUGNA_ATHLETAE];
 HarenaMercesMores  mercium;

    si (harena_bellum_scaena_agitur(b))
    {
        harena_bellum_scaenam_gradi(b, pugna, &leges,
            voluntates[ZEPHYRUM].ictus || voluntates[ZEPHYRUM].saltus
            || d->iactus.voluntates[ZEPHYRUM].iacit,
            voluntates[ZEPHYRUM].fuga);
        /* monita ab initio campi numerantur, non scaenae */
        d->adventus = d->adventus > SCAENAE_ADVENTUS ? SCAENAE_ADVENTUS
            : d->adventus;
        _eventus_vacare(d, pugna);
        redde HARENA_DESCENSUS_PERGIT;
    }
    b->facies.vita_addita  = d->hypogeum.vita_addita;
    b->facies.amuleta      = d->hypogeum.amuleta;
    memcpy(priores, pugna->athletae, magnitudo(priores));
    si (mores->mercium)
    {
        mercium              = *mores->mercium;
        mercium.praeda.pars  *= b->nummi < BELLI_NUMMI ? BELLI_PRAEDAE
            : 0.0f;
        harena_merces_ante(&d->merces, &mercium, &b->facies, pugna);
    }
    harena_bellum_gradi(b, pugna, &leges, voluntates);
    si (mores->mercium && b->victus)
    {
        constans Gigas* g = &b->duces[b->victus - I];

        praeda_spargere(&d->merces.praeda,
            pugna->creaturae[g->index].x, 0.0f,
            pugna->creaturae[g->index].z, DUCIS_NUMMI);
        /* duces minores: quintus quisque ut dominus docet */
        si (b->victi % DUCUM_PER_PUNCTUM == ZEPHYRUM)
        {
            d->merces.victi[g->genus == GIGAS_TRUX ? EXPERIENTIA_TRUX
                : EXPERIENTIA_GIGAS]++;
        }
    }
    si (mores->mercium)
    {
        harena_merces_post(&d->merces, &mercium, &b->facies, pugna,
            mores->pugnae, voluntates, priores, PUGNA_DT);
        b->nummi += d->merces.capti;
    }
    _ictus_agere(d, pugna, mores);
    si (mores->iactus)
    {
        harena_iactus_gradi(&d->iactus, mores->iactus, &b->facies,
            pugna, mores->pugnae, mores->incolarum, PUGNA_DT);
    }
    si (mores->elementa)
    {
        harena_elementa_gradi(&d->elementa, mores->elementa, &b->facies,
            mores->iactus ? &d->iactus.missilia : NIHIL, pugna,
            mores->pugnae, PUGNA_DT);
    }
    si (harena_bellum_peractum(b))
    {
        redde _infra_pergere(d, pugna, mores, b->profunditas);
    }
    si (pugna->exitus == PUGNA_PERDITA)
    {
        d->post_casum++;
        si (d->post_casum > HARENA_DESCENSUS_CASUS && petitur)
        {
            harena_bellum_resurgere(b, pugna, &leges);
            d->post_casum = ZEPHYRUM;
        }
    }
    redde HARENA_DESCENSUS_PERGIT;
}

/* modi in turba electi modis cuiusque adduntur; vocans suos ante gradum
 * reponit */
interior vacuum
_auctus_addere (
    HarenaDescensus* d)
{
    constans i32* modi = d->turba->aucta.modi;
             i32  k;

    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        d->iactus.modi[k]         |= modi[TURBA_AUCTUS_GLANS];
        d->iactus.arci[k]         |= modi[TURBA_AUCTUS_ARCUS];
        d->ictus.lusores[k].modi  |= modi[TURBA_AUCTUS_ICTUS];
    }
}

interior HarenaDescensusEventus
_turbam_agere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
           constans PugnaVoluntas* voluntates,
                              b32  petitur)
{
       HarenaTurba* t      = d->turba;
        PugnaMores  leges  = _mores_saltus(d, mores);
      PugnaAthleta  priores[PUGNA_ATHLETAE];
 HarenaMercesMores  mercium;
               i32  habiti[TURBA_AUCTUS_NODORUM];

    si (t->eligit)
    {
        harena_turba_eligere(t, pugna, &leges, voluntates);
        _eventus_vacare(d, pugna);
        redde HARENA_DESCENSUS_PERGIT;
    }
    habiti[TURBA_AUCTUS_GLANS]  = d->iactus.modi[ZEPHYRUM];
    habiti[TURBA_AUCTUS_ARCUS]  = d->iactus.arci[ZEPHYRUM];
    habiti[TURBA_AUCTUS_ICTUS]  = d->ictus.lusores[ZEPHYRUM].modi;
    t->facies.vita_addita       = d->hypogeum.vita_addita;
    t->facies.amuleta           = d->hypogeum.amuleta;
    memcpy(priores, pugna->athletae, magnitudo(priores));
    si (mores->mercium)
    {
        mercium              = *mores->mercium;
        mercium.praeda.pars  *= t->nummi < TURBAE_NUMMI
            ? TURBAE_PRAEDAE : 0.0f;
        harena_merces_ante(&d->merces, &mercium, &t->facies, pugna);
    }
    harena_turba_gradi(t, pugna, &leges, voluntates);
    si (mores->mercium)
    {
        harena_merces_post(&d->merces, &mercium, &t->facies, pugna,
            mores->pugnae, voluntates, priores, PUGNA_DT);
        t->nummi += d->merces.capti;
        si (t->gigas_victus)
        {
            d->merces.victi[EXPERIENTIA_GIGAS]++;
            praeda_spargere(&d->merces.praeda, t->scala_x, 0.0f,
                t->scala_z, mores->mercium->gigantis);
        }
    }
    _ictus_agere(d, pugna, mores);
    si (mores->iactus)
    {
        harena_iactus_gradi(&d->iactus, mores->iactus, &t->facies,
            pugna, mores->pugnae, mores->incolarum, PUGNA_DT);
    }
    si (mores->elementa)
    {
        harena_elementa_gradi(&d->elementa, mores->elementa, &t->facies,
            mores->iactus ? &d->iactus.missilia : NIHIL, pugna,
            mores->pugnae, PUGNA_DT);
    }
    harena_turba_post(t, pugna, &leges, habiti,
        d->iactus.voluntates[ZEPHYRUM].telum
            ? (i32)TURBA_AUCTUS_ARCUS : (i32)TURBA_AUCTUS_GLANS);
    si (harena_turba_peractum(t))
    {
        redde _infra_pergere(d, pugna, mores, t->profunditas);
    }
    si (pugna->exitus == PUGNA_PERDITA)
    {
        d->post_casum++;
        si (d->post_casum > HARENA_DESCENSUS_CASUS && petitur)
        {
            harena_turba_resurgere(t, pugna, &leges);
            d->post_casum = ZEPHYRUM;
        }
    }
    redde HARENA_DESCENSUS_PERGIT;
}

interior HarenaDescensusEventus
_saltum_agere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
           constans PugnaVoluntas* voluntates,
                              f32  dimidium,
                              b32  petitur)
{
    PugnaMores saltantium = _mores_saltus(d, mores);

    harena_saltus_gradi(d->saltus, pugna, &saltantium, voluntates,
        dimidium);
    si (harena_saltus_peractum(d->saltus))
    {
        redde _infra_pergere(d, pugna, mores,
            d->saltus->profunditas);
    }
    si (pugna->exitus == PUGNA_PERDITA)
    {
        d->post_casum++;
        si (d->post_casum > HARENA_DESCENSUS_CASUS && petitur)
        {
            harena_saltus_resurgere(d->saltus, pugna, &saltantium);
            d->post_casum = ZEPHYRUM;
        }
    }
    redde HARENA_DESCENSUS_PERGIT;
}


/* ==================================================
 * Hypogeum
 * ================================================== */

/* scala sursum in quolibet solo foras ducit, sed petita tantum: qui
 * iuxta eam pugnat invitus non exit */
interior b32
_exitum_curare (
    HarenaDescensus* d,
     constans Pugna* pugna)
{
    b32 petitur = d->exitus_petitur;
    f32 x;
    f32 z;
    i32 k;

    d->ad_exitum       = FALSUM;
    d->exitus_petitur  = FALSUM;
    si (   !d->exitus_licet || d->hypogeum.transitus > ZEPHYRUM
        || pugna->exitus != PUGNA_PUGNATUR)
    {
        redde FALSUM;
    }
    harena_hypogeum_medium(&d->hypogeum, d->hypogeum.solum.scala, &x,
        &z);
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a      = &pugna->athletae[k];
                          f32  d_x    = x - a->x;
                          f32  d_z    = z - a->z;
                          f32  longe  = d_x * d_x + d_z * d_z;
                          f32  versus = d_x * a->ante_x
                              + d_z * a->ante_z;

        /* versus > cos * distantia, radice omissa */
        si (   a->actus != PUGNA_IACET
            && longe < EXITUS_PROPE * EXITUS_PROPE && versus > 0.0f
            && versus * versus > EXITUS_VERSUS * EXITUS_VERSUS * longe)
        {
            d->ad_exitum = VERUM;
        }
    }
    redde petitur && d->ad_exitum;
}

interior HarenaDescensusEventus
_hypogeum_agere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
           constans PugnaVoluntas* datae,
                              b32  petitur)
{
    HarenaHypogeum* h            = &d->hypogeum;
     PugnaVoluntas  voluntates[PUGNA_ATHLETAE];
               s32  profunditas  = h->solum.profunditas;
      PugnaAthleta  priores[PUGNA_ATHLETAE];
     HypogeumMores  incolarum    = harena_elementa_incolae(
         mores->elementa, mores->incolarum);
               i32 k;

    si (   h->transitus == I
        && _locum_proprium_incipere(d, pugna, mores, profunditas + I))
    {
        /* hypogeum in fine scalae exspectat */
        redde HARENA_DESCENSUS_LOCUS_NOVUS;
    }
    memcpy(voluntates, datae, magnitudo(voluntates));
    si (mores->fauces)
    {
        si (d->exitus_petitur)
        {
            harena_fauces_finire(d->fauces, mores->fauces, h, pugna,
                mores->pugnae);
        }
        harena_fauces_ante(d->fauces, mores->fauces, h, pugna,
            mores->pugnae, d->merces.peculium.res[PECULIUM_FAUCES],
            voluntates);
        si (harena_fauces_lusor(d->fauces) != HARENA_FAUCES_NEMO)
        {
            d->iactus.voluntates[d->fauces->lusor].iacit = FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        /* natans manus non vacuas habet */
        si (pugna->athletae[k].natat)
        {
            d->iactus.voluntates[k].iacit = FALSUM;
        }
    }
    memcpy(priores, pugna->athletae, magnitudo(priores));
    si (mores->mercium)
    {
        h->castra = mores->mercium->castra;
        harena_merces_ante(&d->merces, mores->mercium, h, pugna);
    }
    harena_machinae_ante(d->machinae, mores->machinae, h, pugna);
    harena_hypogeum_gradi(h, pugna, mores->pugnae, &incolarum,
        voluntates, PUGNA_DT);
    si (mores->fauces && h->solum.profunditas == profunditas)
    {
        harena_fauces_post(d->fauces, mores->fauces, h, pugna,
            mores->pugnae, PUGNA_DT);
    }
    si (mores->mercium)
    {
        harena_merces_post(&d->merces, mores->mercium, h, pugna,
            mores->pugnae, voluntates, priores, PUGNA_DT);
    }
    si (h->solum.profunditas == profunditas)
    {
        _ictus_agere(d, pugna, mores);
    }
    si (mores->iactus && h->solum.profunditas == profunditas)
    {
        harena_iactus_gradi(&d->iactus, mores->iactus, h, pugna,
            mores->pugnae, mores->incolarum, PUGNA_DT);
    }
    harena_machinae_post(d->machinae, mores->machinae, h, pugna,
        mores->pugnae, &incolarum, priores,
        mores->iactus ? &d->iactus.missilia : NIHIL,
        mores->elementa ? &d->elementa.leges : NIHIL);
    si (mores->elementa && h->solum.profunditas == profunditas)
    {
        /* post damna omnia: ictus quilibet rigentem frangit */
        harena_elementa_gradi(&d->elementa, mores->elementa, h,
            mores->iactus ? &d->iactus.missilia : NIHIL, pugna,
            mores->pugnae, PUGNA_DT);
    }
    si (h->solum.profunditas != profunditas)
    {
        _locum_novum(d);
        redde HARENA_DESCENSUS_LOCUS_NOVUS;
    }
    si (_exitum_curare(d, pugna))
    {
        redde HARENA_DESCENSUS_FORAS;
    }
    si (pugna->exitus != PUGNA_PERDITA)
    {
        redde HARENA_DESCENSUS_PERGIT;
    }
    d->post_casum++;
    si (d->post_casum <= HARENA_DESCENSUS_CASUS || !petitur)
    {
        redde HARENA_DESCENSUS_PERGIT;
    }
    si (!harena_hypogeum_resurgere(h, pugna, mores->pugnae,
        mores->incolarum))
    {
        redde HARENA_DESCENSUS_FRACTUS;
    }
    si (mores->mercium)
    {
        harena_merces_cadere(&d->merces, mores->mercium);
    }
    /* idem ictus in pugna nova non ferit */
    pugna->athletae[ZEPHYRUM].prior_ictus  = VERUM;
    pugna->athletae[I].prior_ictus         = VERUM;
    _locum_novum(d);
    redde HARENA_DESCENSUS_LOCUS_NOVUS;
}

interior HarenaDescensusEventus
_locum_agere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
           constans PugnaVoluntas* voluntates,
                              f32  dimidium)
{
              b32 petitur = FALSUM;    /* ab ullo, ictu novo */
    PugnaVoluntas cum_commilitone[PUGNA_ATHLETAE];
              i32 k;

    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        petitur = petitur || (voluntates[k].ictus
            && !pugna->athletae[k].prior_ictus);
    }
    si (harena_descensus_commilito_adest(d))
    {
        memcpy(cum_commilitone, voluntates, magnitudo(cum_commilitone));
        _commilitonem_agere(d, pugna, &cum_commilitone[I]);
        voluntates = cum_commilitone;
    }
    d->adventus++;
    si (d->in_turba)
    {
        _auctus_addere(d);
    }
    pugna_ictus_ante(&d->ictus, pugna);
    si (mores->fauces && harena_descensus_extra_hypogeum(d))
    {
        harena_fauces_recusare(d->fauces, pugna->athletarum);
    }
    si (d->in_carro)
    {
        redde _carrum_agere(d, pugna, mores, voluntates, petitur);
    }
    si (d->in_furto)
    {
        redde _furtum_agere(d, pugna, mores, voluntates);
    }
    si (d->in_circo)
    {
        redde _circum_agere(d, pugna, mores, voluntates);
    }
    si (d->in_bello)
    {
        redde _bellum_agere(d, pugna, mores, voluntates, petitur);
    }
    si (d->in_turba)
    {
        redde _turbam_agere(d, pugna, mores, voluntates, petitur);
    }
    si (d->in_voragine)
    {
        redde _voraginem_agere(d, pugna, mores, voluntates);
    }
    redde d->in_saltu
        ? _saltum_agere(d, pugna, mores, voluntates, dimidium, petitur)
        : _hypogeum_agere(d, pugna, mores, voluntates, petitur);
}

HarenaDescensusEventus
harena_descensus_gradi (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
           constans PugnaVoluntas* voluntates,
                              f32  dimidium)
{
                      b32 turba = d->in_turba;
                      i32 prius = turba ? d->turba->victi : ZEPHYRUM;
                      b32 docet = d->in_bello
                          || !harena_descensus_extra_hypogeum(d);
   HarenaDescensusEventus eventus = _locum_agere(d, pugna, mores,
       voluntates, dimidium);

    /* post damna omnia. In circo et saltu limaces redeunt: nihil
     * docent */
    si (turba && eventus == HARENA_DESCENSUS_PERGIT)
    {
        si (d->turba->victi > prius)
        {
            d->merces.victi[EXPERIENTIA_TURBA] +=
                d->turba->victi / TURBAE_PARS - prius / TURBAE_PARS;
        }
    }
    alioquin si (docet && eventus == HARENA_DESCENSUS_PERGIT)
    {
        experientia_victos_numerare(pugna, d->merces.victi);
    }
    redde eventus;
}

vacuum
harena_descensus_socium_ponere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              b32  adest)
{
    PugnaMores saltantium;

    si (!harena_descensus_extra_hypogeum(d))
    {
        harena_hypogeum_socium_ponere(&d->hypogeum, pugna,
            mores->pugnae, adest);
        redde;
    }
    si (d->in_furto)
    {
        d->socius_exspectat = adest;   /* solo proximo accedit */
        redde;
    }
    saltantium = _mores_saltus(d, mores);
    si (d->in_bello)
    {
        harena_bellum_socium_ponere(d->bellum, pugna, &saltantium,
            adest);
        redde;
    }
    si (d->in_turba)
    {
        harena_turba_socium_ponere(d->turba, pugna, &saltantium, adest);
        redde;
    }
    si (d->in_voragine)
    {
        harena_vorago_socium_ponere(d->vorago, pugna, &saltantium,
            adest);
        redde;
    }
    si (d->in_circo)
    {
        harena_circus_socium_ponere(d->circus, pugna, &saltantium,
            adest);
        redde;
    }
    si (d->in_carro)
    {
        harena_carrus_socium_ponere(d->carrus, pugna, &saltantium,
            adest);
        redde;
    }
    harena_saltus_socium_ponere(d->saltus, pugna, &saltantium, adest);
}

PugnaVoluntas
harena_descensus_automaton (
    constans HarenaDescensus* d,
              constans Pugna* pugna,
                         i32  athleta)
{
    PugnaVoluntas v;

    si (d->in_furto)
    {
        redde harena_furtum_automaton(d->furtum, pugna);
    }
    si (d->in_circo)
    {
        redde harena_circus_automaton(d->circus, athleta);
    }
    si (d->in_carro)
    {
        redde harena_carrus_automaton(d->carrus, athleta);
    }
    si (d->in_bello)
    {
        redde harena_bellum_automaton(d->bellum, pugna, athleta);
    }
    si (d->in_turba)
    {
        redde harena_turba_automaton(d->turba, pugna, athleta);
    }
    si (d->in_voragine)
    {
        redde harena_vorago_automaton(d->vorago, pugna, athleta);
    }
    si (d->in_saltu)
    {
        redde harena_saltus_automaton(d->saltus);
    }
    v = harena_hypogeum_automaton(&d->hypogeum, pugna, athleta);
    si (harena_fauces_lusor(d->fauces) == athleta)
    {
        redde harena_fauces_automaton(d->fauces, &d->hypogeum, pugna);
    }
    si (pugna->exitus == PUGNA_PERDITA)
    {
        /* post casum surgit: ictus novus */
        v.ictus = d->post_casum > HARENA_DESCENSUS_CASUS;
    }
    redde v;
}
