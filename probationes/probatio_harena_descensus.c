/* probatio_harena_descensus.c - descensus unus sine fenestra: sola in
 * ordine, solum a latere, casus, exitus sursum, viaticum */

#include "latina.h"
#include "credo.h"
#include "gigas_mores.h"
#include "harena_descensus.h"
#include "piscina.h"
#include "pugna_mores.h"
#include <string.h>

#define GRADUS_MAXIMI  36000u          /* X minuta */
#define DIMIDIUM       10.0f

nomen structura {
         HarenaDescensus d;
                   Pugna p;
              PugnaMores pugnae;
           HypogeumMores incolarum;
              GigasMores gigantis;
       HarenaMercesMores mercium;
    HarenaDescensusMores mores;
} Ludus;

hic_manens Piscina* _piscina;
hic_manens Ludus    _ludus;            /* magnus: non in acervo */

interior vacuum
_parare (
    CredoContextus* c)
{
    (vacuum)c;
    _piscina = piscina_generare_dynamicum("descensus", CDXCIX * M);
    memset(&_ludus, ZEPHYRUM, magnitudo(_ludus));
}

interior vacuum
_purgare (
    CredoContextus* c)
{
    (vacuum)c;
    piscina_destruere(_piscina);
}

interior Ludus*
_ludum_parare (
    i64 semen)
{
    Ludus* l = &_ludus;

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->pugnae            = pugna_mores_ordinarii();
    l->incolarum         = hypogeum_mores_ordinarii();
    l->gigantis          = gigas_mores_ordinarii();
    l->mores.pugnae      = &l->pugnae;
    l->mores.incolarum   = &l->incolarum;
    l->mercium           = harena_merces_mores_ordinarii();
    l->mores.gigantis    = &l->gigantis;
    l->mores.mercium     = &l->mercium;
    l->mores.saltus_per  = III;
    CREDO_VERUM(harena_descensus_creare(&l->d, _piscina));
    CREDO_VERUM(harena_descensus_incipere(&l->d, &l->p, &l->mores,
        semen, I));
    redde l;
}

interior HarenaDescensusEventus
_gradus (
            Ludus* l,
    PugnaVoluntas  v)
{
    PugnaVoluntas voluntates[PUGNA_ATHLETAE];

    memset(voluntates, ZEPHYRUM, magnitudo(voluntates));
    voluntates[ZEPHYRUM] = v;
    redde harena_descensus_gradi(&l->d, &l->p, &l->mores, voluntates,
        DIMIDIUM);
}

interior PugnaVoluntas
_versus (
    f32 x,
    f32 z)
{
    PugnaVoluntas v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.x = x;
    v.z = z;
    redde v;
}

/* machina sola descendit: castellum, solum a latere, gigas */
interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    Ludus* l         = _ludum_parare(I);
      b32  a_latere  = FALSUM;
      s32  prior     = I;
      s32  profunda  = I;
      i32  k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < GRADUS_MAXIMI && profunda < III; k++)
    {
        HarenaDescensusEventus e = _gradus(l,
            harena_descensus_automaton(&l->d, &l->p, ZEPHYRUM));

        si (   e == HARENA_DESCENSUS_FRACTUS
            || e == HARENA_DESCENSUS_FORAS)
        {
            frange;
        }
        a_latere = a_latere || l->d.in_saltu;
        profunda = harena_descensus_profunditas(&l->d);
        si (e == HARENA_DESCENSUS_LOCUS_NOVUS && profunda != prior)
        {
            CREDO_AEQUALIS_S32(profunda, prior + I);
            CREDO_AEQUALIS_I32(l->d.adventus, ZEPHYRUM);
            prior = profunda;
        }
    }
    CREDO_AEQUALIS_S32(profunda, (s32)III);
    CREDO_VERUM(a_latere);
    CREDO_FALSUM(l->d.in_saltu);
}

interior vacuum
_sectio_exitus (
    CredoContextus* c)
{
             Ludus* l = _ludum_parare(II);
    HarenaViaticum  v;
               i32  k;
               i32  foras = ZEPHYRUM;

    (vacuum)c;
    /* sine licentia scala muta est */
    per (k = ZEPHYRUM; k < CC; k++)
    {
        CREDO_AEQUALIS_I32((i32)_gradus(l, _versus(0.0f, -1.0f)),
            (i32)HARENA_DESCENSUS_PERGIT);
    }
    CREDO_FALSUM(l->d.ad_exitum);

    l                  = _ludum_parare(II);
    l->d.exitus_licet  = VERUM;
    /* iuxta stare non sufficit */
    per (k = ZEPHYRUM; k < CC; k++)
    {
        CREDO_AEQUALIS_I32((i32)_gradus(l, _versus(0.0f, 0.0f)),
            (i32)HARENA_DESCENSUS_PERGIT);
    }
    CREDO_VERUM(l->d.ad_exitum);
    CREDO_AEQUALIS_I32(l->d.exitus, ZEPHYRUM);
    l->p.athletae[ZEPHYRUM].vita = III;
    per (k = I; k < CC && foras == ZEPHYRUM; k++)
    {
        si (_gradus(l, _versus(0.0f, -1.0f)) == HARENA_DESCENSUS_FORAS)
        {
            foras = k;
        }
    }
    CREDO_MAIOR_AUT_AEQUALIS_I32(foras, HARENA_DESCENSUS_EXITUS);
    CREDO_MINOR_I32(foras, C);
    /* vita sua foras fertur */
    harena_hypogeum_viaticum(&l->d.hypogeum, &l->p, &v);
    CREDO_AEQUALIS_S32(v.vita[ZEPHYRUM], (s32)III);

    /* solum secundum: scala sursum non ducit */
    l                  = _ludum_parare(II);
    l->d.exitus_licet  = VERUM;
    harena_hypogeum_viaticum(&l->d.hypogeum, &l->p, &v);
    v.profunditas      = IV;
    CREDO_VERUM(harena_descensus_ex_viatico(&l->d, &l->p, &l->mores, II,
        &v));
    per (k = ZEPHYRUM; k < CC; k++)
    {
        CREDO_INAEQUALITAS_I32((i32)_gradus(l, _versus(0.0f, -1.0f)),
            (i32)HARENA_DESCENSUS_FORAS);
    }
}

interior vacuum
_sectio_casus (
    CredoContextus* c)
{
            Ludus* l = _ludum_parare(III);
    PugnaVoluntas  v = _versus(0.0f, 0.0f);
              i32  k;

    (vacuum)c;
    l->p.athletae[ZEPHYRUM].vita   = ZEPHYRUM;
    l->p.athletae[ZEPHYRUM].actus  = PUGNA_IACET;
    l->p.exitus                    = PUGNA_PERDITA;
    v.ictus                        = VERUM;
    /* ictus tentus aut nimis citus non resuscitat */
    per (k = ZEPHYRUM; k < C; k++)
    {
        CREDO_AEQUALIS_I32((i32)_gradus(l, v),
            (i32)HARENA_DESCENSUS_PERGIT);
    }
    v.ictus = FALSUM;
    (vacuum)_gradus(l, v);
    l->p.athletae[ZEPHYRUM].prior_ictus  = FALSUM;
    v.ictus                              = VERUM;
    CREDO_AEQUALIS_I32((i32)_gradus(l, v),
        (i32)HARENA_DESCENSUS_LOCUS_NOVUS);
    CREDO_AEQUALIS_I32((i32)l->p.exitus, (i32)PUGNA_PUGNATUR);
    CREDO_AEQUALIS_S32(l->p.athletae[ZEPHYRUM].vita, l->pugnae.vita);
}

/* mundus unus, loci multi: hypogea diversa, eadem cum rediris */
interior vacuum
_sectio_semen (
    CredoContextus* c)
{
    i64 a = harena_descensus_semen(V, I, II);

    (vacuum)c;
    CREDO_VERUM(harena_descensus_semen(V, ZEPHYRUM, ZEPHYRUM) == V);
    CREDO_VERUM(a == harena_descensus_semen(V, I, II));
    CREDO_VERUM(a != harena_descensus_semen(V, II, I));
    CREDO_VERUM(a != harena_descensus_semen(V, -I, II));
    CREDO_VERUM(a != harena_descensus_semen(VI, I, II));
}

/* ex solo quarto in carrum, inde in sextum; glandes viae in
 * peculium communem eunt */
interior vacuum
_sectio_carrus (
    CredoContextus* c)
{
             Ludus* l       = _ludum_parare(IV);
    HarenaViaticum  v;
               b32  vectus  = FALSUM;
               s32  ante    = ZEPHYRUM;
               s32  post    = ZEPHYRUM;
               i32  summa   = ZEPHYRUM;
               i32  k;

    (vacuum)c;
    l->mores.carrus_per  = II;
    harena_hypogeum_viaticum(&l->d.hypogeum, &l->p, &v);
    v.profunditas        = IV;
    CREDO_VERUM(harena_descensus_ex_viatico(&l->d, &l->p, &l->mores, IV,
        &v));
    per (k = ZEPHYRUM; k < GRADUS_MAXIMI
        && harena_descensus_profunditas(&l->d) < VI; k++)
    {
        si (_gradus(l, harena_descensus_automaton(&l->d, &l->p,
            ZEPHYRUM)) == HARENA_DESCENSUS_FRACTUS)
        {
            frange;
        }
        si (l->d.in_carro && !vectus)
        {
            vectus  = VERUM;
            ante    = l->d.merces.peculium.nummi;
            CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d),
                (s32)V);
        }
        si (l->d.in_carro)
        {
            CREDO_FALSUM(l->d.in_saltu);
            summa  = l->d.carrus->summa;
            post   = l->d.merces.peculium.nummi;
        }
    }
    CREDO_VERUM(vectus);
    CREDO_FALSUM(l->d.in_carro);
    CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d), (s32)VI);
    CREDO_MAIOR_I32(summa, X);
    CREDO_AEQUALIS_S32(post, ante + (s32)summa);

    /* sine mercibus glandes nihil addunt, solum manet */
    l->mores.mercium = NIHIL;
    CREDO_VERUM(harena_descensus_in_carrum(&l->d, &l->p, &l->mores, V));
    CREDO_VERUM(l->d.in_carro);
    ante = l->d.merces.peculium.nummi;
    per (k = ZEPHYRUM; k < CD; k++)
    {
        (vacuum)_gradus(l, harena_descensus_automaton(&l->d, &l->p,
            ZEPHYRUM));
    }
    CREDO_AEQUALIS_S32(l->d.merces.peculium.nummi, ante);
}

/* ex solo tertio in voraginem, inde in quintum; nummi mensae in
 * peculium eunt, vita manet */
interior vacuum
_sectio_vorago (
    CredoContextus* c)
{
             Ludus* l        = _ludum_parare(IV);
    HarenaViaticum  v;
               b32  devorat  = FALSUM;
               s32  ante     = ZEPHYRUM;
               f32  vita     = 0.0f;
               i32  k;

    (vacuum)c;
    l->mores.vorago_per  = VI;
    harena_hypogeum_viaticum(&l->d.hypogeum, &l->p, &v);
    v.profunditas        = III;
    CREDO_VERUM(harena_descensus_ex_viatico(&l->d, &l->p, &l->mores, IV,
        &v));
    per (k = ZEPHYRUM; k < GRADUS_MAXIMI
        && harena_descensus_profunditas(&l->d) < V; k++)
    {
        si (_gradus(l, harena_descensus_automaton(&l->d, &l->p,
            ZEPHYRUM)) == HARENA_DESCENSUS_FRACTUS)
        {
            frange;
        }
        si (l->d.in_voragine && !devorat)
        {
            devorat  = VERUM;
            ante     = l->d.merces.peculium.nummi;
            vita     = (f32)l->p.athletae[ZEPHYRUM].vita;
            CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d),
                (s32)IV);
            CREDO_VERUM(harena_descensus_extra_hypogeum(&l->d));
        }
    }
    CREDO_VERUM(devorat);
    CREDO_FALSUM(harena_descensus_extra_hypogeum(&l->d));
    CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d), (s32)V);
    CREDO_VERUM(l->d.merces.peculium.nummi > ante + VI);
    CREDO_VERUM((f32)l->p.athletae[ZEPHYRUM].vita >= vita);
    CREDO_FALSUM(l->p.athletae[ZEPHYRUM].alienus);
    CREDO_VERUM(l->p.athletae[ZEPHYRUM].y > -1.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "carrus", _sectio_carrus, _parare, _purgare, NIHIL, NIHIL },
    { "vorago", _sectio_vorago, _parare, _purgare, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, _parare, _purgare, NIHIL, NIHIL },
    { "exitus", _sectio_exitus, _parare, _purgare, NIHIL, NIHIL },
    { "casus", _sectio_casus, _parare, _purgare, NIHIL, NIHIL },
    { "semen", _sectio_semen, _parare, _purgare, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("harena_descensus", SECTIONES);
}
