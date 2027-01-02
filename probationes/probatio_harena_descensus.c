/* probatio_harena_descensus.c - descensus unus sine fenestra: sola in
 * ordine, solum a latere, casus, exitus sursum, viaticum */

#include "latina.h"
#include "arcus.h"
#include "telum.h"
#include "credo.h"
#include "gigas_mores.h"
#include "harena_descensus.h"
#include "harena_mores.h"
#include "harena_reditus.h"
#include "piscina.h"
#include "pugna_mores.h"
#include <stdio.h>
#include <string.h>

#define GRADUS_MAXIMI  36000u          /* X minuta */
#define DIMIDIUM       10.0f
#define ITERATIONIS_GRADUS 6000u

nomen structura {
         HarenaDescensus d;
                   Pugna p;
              PugnaMores pugnae;
           HypogeumMores incolarum;
              GigasMores gigantis;
              GigasMores truces;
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
    l->truces            = trux_mores_ordinarii();
    l->mores.pugnae      = &l->pugnae;
    l->mores.incolarum   = &l->incolarum;
    l->mercium           = harena_merces_mores_ordinarii();
    l->mores.gigantis    = &l->gigantis;
    l->mores.truces      = &l->truces;
    l->mores.mercium     = &l->mercium;
    l->mores.saltus_per  = III;
    l->mores.machinae    = LX;
    CREDO_VERUM(harena_descensus_creare(&l->d, _piscina));
    CREDO_VERUM(harena_descensus_incipere(&l->d, &l->p, &l->mores,
        semen, I));
    redde l;
}

/* semen primum quo @profunditas @locus est */
interior i64
_semen_loci (
    constans HarenaDescensusMores* mores,
             HarenaDescensusLocus  locus,
                              s32  profunditas)
{
    i64 semen;

    per (semen = I; semen < M; semen++)
    {
        si (harena_descensus_locus(mores, semen, I, profunditas)
            == locus)
        {
            redde semen;
        }
    }
    CREDO_VERUM(FALSUM);
    redde I;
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

    (vacuum)c;
    /* sine licentia scala muta est */
    per (k = ZEPHYRUM; k < CC; k++)
    {
        l->d.exitus_petitur = VERUM;
        CREDO_AEQUALIS_I32((i32)_gradus(l, _versus(0.0f, -1.0f)),
            (i32)HARENA_DESCENSUS_PERGIT);
    }
    CREDO_FALSUM(l->d.ad_exitum);

    l                  = _ludum_parare(II);
    l->d.exitus_licet  = VERUM;
    /* qui advenit nec monetur nec exit */
    per (k = ZEPHYRUM; k < X; k++)
    {
        l->d.exitus_petitur = VERUM;
        CREDO_AEQUALIS_I32((i32)_gradus(l, _versus(0.0f, 0.0f)),
            (i32)HARENA_DESCENSUS_PERGIT);
        CREDO_FALSUM(l->d.ad_exitum);
    }
    /* scalam premere solum monet; petitio vetus non manet */
    per (k = ZEPHYRUM; k < CC; k++)
    {
        CREDO_AEQUALIS_I32((i32)_gradus(l, _versus(0.0f, -1.0f)),
            (i32)HARENA_DESCENSUS_PERGIT);
    }
    CREDO_VERUM(l->d.ad_exitum);
    CREDO_FALSUM(l->d.exitus_petitur);
    l->p.athletae[ZEPHYRUM].vita  = III;
    l->d.exitus_petitur           = VERUM;
    CREDO_AEQUALIS_I32((i32)_gradus(l, _versus(0.0f, 0.0f)),
        (i32)HARENA_DESCENSUS_FORAS);
    /* vita sua foras fertur */
    harena_hypogeum_viaticum(&l->d.hypogeum, &l->p, &v);
    CREDO_AEQUALIS_S32(v.vita[ZEPHYRUM], (s32)III);

    /* solum quartum: idem */
    l                  = _ludum_parare(II);
    l->d.exitus_licet  = VERUM;
    harena_hypogeum_viaticum(&l->d.hypogeum, &l->p, &v);
    v.profunditas      = IV;
    CREDO_VERUM(harena_descensus_ex_viatico(&l->d, &l->p, &l->mores, II,
        &v));
    per (k = ZEPHYRUM; k < CC; k++)
    {
        (vacuum)_gradus(l, _versus(0.0f, -1.0f));
    }
    CREDO_VERUM(l->d.ad_exitum);
    l->d.exitus_petitur = VERUM;
    CREDO_AEQUALIS_I32((i32)_gradus(l, _versus(0.0f, 0.0f)),
        (i32)HARENA_DESCENSUS_FORAS);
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

/* ex solo septimo in certamen vehiculorum, inde in nonum; glandes viae
 * et praemium loci in peculium eunt, athletae iterum pedibus stant */
interior vacuum
_sectio_circus (
    CredoContextus* c)
{
             Ludus* l       = _ludum_parare(IV);
    HarenaViaticum  v;
     VehiculiMores  vehiculi;
               b32  vectus  = FALSUM;
               s32  ante    = ZEPHYRUM;
               i32  vita    = ZEPHYRUM;
               i32  k;

    (vacuum)c;
    vehiculi_mores_ordinarii(&vehiculi);
    l->mores.vehiculorum  = &vehiculi;
    l->mores.carrus_per   = II;          /* ordo ordinarius: VIII */
    l->mores.circus_per   = II;
    harena_hypogeum_viaticum(&l->d.hypogeum, &l->p, &v);
    v.profunditas        = VII;
    CREDO_VERUM(harena_descensus_ex_viatico(&l->d, &l->p, &l->mores,
        _semen_loci(&l->mores, HARENA_DESCENSUS_CIRCUS, VIII), &v));
    l->d.hypogeum.transitus = I;         /* solum VII ipsum non luditur */
    per (k = ZEPHYRUM; k < GRADUS_MAXIMI
        && harena_descensus_profunditas(&l->d) < IX; k++)
    {
        si (_gradus(l, harena_descensus_automaton(&l->d, &l->p,
            ZEPHYRUM)) == HARENA_DESCENSUS_FRACTUS)
        {
            frange;
        }
        si (l->d.in_circo && !vectus)
        {
            vectus  = VERUM;
            ante    = l->d.merces.peculium.nummi;
            vita    = (i32)l->p.athletae[ZEPHYRUM].vita;
            CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d),
                (s32)VIII);
            CREDO_VERUM(harena_descensus_extra_hypogeum(&l->d));
            CREDO_FALSUM(l->d.in_saltu);
        }
    }
    CREDO_VERUM(vectus);
    CREDO_FALSUM(l->d.in_circo);
    CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d), (s32)IX);
    CREDO_VERUM(l->d.merces.peculium.nummi >= ante
        + (s32)harena_circi_praemium(V));
    CREDO_VERUM((i32)l->p.athletae[ZEPHYRUM].vita >= vita);
    CREDO_FALSUM(l->p.athletae[ZEPHYRUM].alienus);
}

/* ex solo primo in voraginem, inde in tertium; nummi mensae in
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
    l->mores.vorago_per = VI;
    l->mores.saltus_per = ZEPHYRUM;     /* II nihil aliud sit */
    harena_hypogeum_viaticum(&l->d.hypogeum, &l->p, &v);
    v.profunditas        = I;
    CREDO_VERUM(harena_descensus_ex_viatico(&l->d, &l->p, &l->mores, IV,
        &v));
    per (k = ZEPHYRUM; k < GRADUS_MAXIMI
        && harena_descensus_profunditas(&l->d) < III; k++)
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
                (s32)II);
            CREDO_VERUM(harena_descensus_extra_hypogeum(&l->d));
        }
    }
    CREDO_VERUM(devorat);
    CREDO_FALSUM(harena_descensus_extra_hypogeum(&l->d));
    CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d), (s32)III);
    CREDO_VERUM(l->d.merces.peculium.nummi > ante + VI);
    CREDO_VERUM((f32)l->p.athletae[ZEPHYRUM].vita >= vita);
    CREDO_FALSUM(l->p.athletae[ZEPHYRUM].alienus);
    CREDO_VERUM(l->p.athletae[ZEPHYRUM].y > -1.0f);
}

/* furtum: bestiolam habenti, uni lusori; vita et
 * auctus manent, glandes corvi in peculium eunt, solum XV sequitur */
interior vacuum
_sectio_furtum (
    CredoContextus* c)
{
             Ludus* l      = _ludum_parare(IV);
    HarenaViaticum  v;
               b32  furatus  = FALSUM;
               s32  ante     = ZEPHYRUM;
               s32  vita     = ZEPHYRUM;
               i64  semen;
               s32  k;

    (vacuum)c;
    l->mores.furtum_per = XVIII;
    l->mores.carrus_per = II;
    l->mores.asseclae = I;
    semen = _semen_loci(&l->mores, HARENA_DESCENSUS_FURTUM, XIV);
    per (k = I; k < XL; k++)
    {
        CREDO_VERUM((harena_descensus_locus(&l->mores, semen, I, k)
            == HARENA_DESCENSUS_CARRUS) == (k % VI == V));
        CREDO_VERUM(harena_descensus_locus(&l->mores, semen, II, k)
            != HARENA_DESCENSUS_FURTUM);
    }
    l->mores.asseclae = ZEPHYRUM;
    CREDO_VERUM(harena_descensus_locus(&l->mores, semen, I, XIV)
        != HARENA_DESCENSUS_FURTUM);
    l->mores.asseclae    = I;
    l->mores.furtum_per  = ZEPHYRUM;
    CREDO_VERUM(harena_descensus_locus(&l->mores, semen, I, XIV)
        != HARENA_DESCENSUS_FURTUM);
    l->mores.furtum_per  = XVIII;

    harena_hypogeum_viaticum(&l->d.hypogeum, &l->p, &v);
    v.profunditas = XIII;
    CREDO_VERUM(harena_descensus_ex_viatico(&l->d, &l->p, &l->mores,
        semen, &v));
    l->d.merces.peculium.res[PECULIUM_ASSECLA]  = II;
    l->d.merces.peculium.formae[ZEPHYRUM]       = ASSECLA_FLOS;
    l->d.merces.peculium.formae[I]              = ASSECLA_FLOS;
    per (k = ZEPHYRUM; k < (s32)GRADUS_MAXIMI
        && harena_descensus_profunditas(&l->d) < XV; k++)
    {
        si (_gradus(l, harena_descensus_automaton(&l->d, &l->p,
            ZEPHYRUM)) == HARENA_DESCENSUS_FRACTUS)
        {
            frange;
        }
        si (l->d.in_furto && !furatus)
        {
            furatus  = VERUM;
            ante     = l->d.merces.peculium.nummi;
            vita     = l->p.athletae[ZEPHYRUM].vita;
            CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d),
                (s32)XIV);
            CREDO_AEQUALIS_I32((i32)l->d.furtum->forma,
                (i32)ASSECLA_FLOS);
            CREDO_VERUM(harena_descensus_extra_hypogeum(&l->d));
            CREDO_FALSUM(harena_descensus_oculo_alio(&l->d));
        }
    }
    CREDO_VERUM(furatus);
    CREDO_FALSUM(l->d.in_furto);
    CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d), (s32)XV);
    CREDO_VERUM(l->d.merces.peculium.nummi >= ante
        + (s32)(FURTI_RES * FURTI_PRAEMIUM));
    CREDO_VERUM(l->p.athletae[ZEPHYRUM].vita >= vita);
    CREDO_FALSUM(l->p.athletae[ZEPHYRUM].alienus);
    CREDO_AEQUALIS_I32((i32)l->p.exitus, (i32)PUGNA_PUGNATUR);

    /* socius in furto exspectat, solo proximo adest */
    CREDO_VERUM(harena_descensus_in_furtum(&l->d, &l->p, &l->mores,
        XXXII));
    CREDO_VERUM(l->d.in_furto);
    harena_descensus_socium_ponere(&l->d, &l->p, &l->mores, VERUM);
    CREDO_AEQUALIS_I32(l->p.athletarum, I);
    l->p.exitus         = PUGNA_VICTA;
    l->d.furtum->finis  = FURTI_FINIS;
    CREDO_AEQUALIS_I32((i32)_gradus(l, _versus(0.0f, 0.0f)),
        (i32)HARENA_DESCENSUS_LOCUS_NOVUS);
    CREDO_FALSUM(l->d.in_furto);
    CREDO_AEQUALIS_I32(l->p.athletarum, II);
    CREDO_MAIOR_I32((i32)l->p.athletae[I].vita, ZEPHYRUM);

    /* duo ludunt: solum XIV quod sine furto esset */
    (vacuum)harena_descensus_in_furtum(&l->d, &l->p, &l->mores, XIV);
    CREDO_FALSUM(l->d.in_furto);
}

/* quis locus in quoque solo sit, cum mores ordinarii OMNES valent:
 * quem harena_descensus_locus dicit, undecumque venitur (vorago scalam
 * hypogei non habet) */
interior vacuum
_sectio_ordo (
    CredoContextus* c)
{
    HarenaMores visus = harena_mores_ordinarii();
  VehiculiMores vehiculi;
            i64 semen;

    (vacuum)c;
    vehiculi_mores_ordinarii(&vehiculi);
    per (semen = I; semen <= X; semen++)
    {
        Ludus* l = _ludum_parare(semen);
          i32  k;

        l->mores.vehiculorum   = &vehiculi;
        l->mores.circus_per    = visus.circus_per;
        l->mores.saltus_per    = visus.saltus_per;
        l->mores.carrus_per    = visus.carrus_per;
        l->mores.vorago_per    = visus.vorago_per;
        l->mores.bellum_per    = visus.bellum_per;
        l->mores.furtum_per    = visus.furtum_per;
        l->mores.ludicrum_per  = visus.ludicrum_per;
        l->mores.turba_per     = visus.turba_per;
        l->mores.turba_puncta  = visus.turba_puncta;
        l->mores.asseclae      = (s32)(semen % IV);
        l->mores.puncta        = semen % II ? XX : ZEPHYRUM;
        per (k = ZEPHYRUM; k < CD
            && harena_descensus_profunditas(&l->d) < XIX; k++)
        {
            s32 solum = harena_descensus_profunditas(&l->d);

            HarenaDescensusLocus locus = harena_descensus_locus(
                &l->mores, semen, I, solum);

            CREDO_AEQUALIS_S32((s32)l->d.in_carro,
                (s32)(solum % VI == V));
            CREDO_VERUM(l->d.in_carro
                == (locus == HARENA_DESCENSUS_CARRUS));
            CREDO_VERUM(l->d.in_voragine
                == (locus == HARENA_DESCENSUS_VORAGO
                || locus == HARENA_DESCENSUS_LUDICRUM));
            CREDO_VERUM(!l->d.in_voragine
                || (l->d.vorago->genus == HARENA_CAMERA_LUDI)
                == (locus == HARENA_DESCENSUS_LUDICRUM));
            CREDO_VERUM(l->d.in_saltu
                == (locus == HARENA_DESCENSUS_SALTUS));
            CREDO_VERUM(l->d.in_circo
                == (locus == HARENA_DESCENSUS_CIRCUS));
            CREDO_VERUM(l->d.in_bello
                == (locus == HARENA_DESCENSUS_BELLUM
                || locus == HARENA_DESCENSUS_BELLUM_ALTUM));
            CREDO_VERUM(!l->d.in_bello || l->d.bellum->altum
                == (locus == HARENA_DESCENSUS_BELLUM_ALTUM));
            CREDO_VERUM(l->d.in_furto
                == (locus == HARENA_DESCENSUS_FURTUM));
            CREDO_VERUM(l->d.in_turba
                == (locus == HARENA_DESCENSUS_TURBA));
            CREDO_VERUM(l->d.in_voragine || l->d.in_furto
                || !l->p.athletae[ZEPHYRUM].alienus);
            /* finis cuiusque loci cogitur */
            l->p.exitus             = PUGNA_PUGNATUR;
            l->d.carrus->finis      = CD;
            l->d.saltus->finis      = CD;
            l->d.vorago->descendit  = CD;
            l->d.bellum->finis      = CD;
            l->d.circus->finis      = CD;
            l->d.furtum->finis      = CD;
            l->d.turba->finis       = CD;
            si (!harena_descensus_extra_hypogeum(&l->d))
            {
                l->d.hypogeum.transitus = I;
            }
            (vacuum)_gradus(l, harena_descensus_automaton(&l->d, &l->p,
                ZEPHYRUM));
            CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d),
                solum + I);
        }
        CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d),
            (s32)XIX);
    }
}

/* ex solo VI in bellum descenditur; idem dicit harena_descensus_locus,
 * ex quo -solum N recta incipit */
interior vacuum
_sectio_bellum (
    CredoContextus* c)
{
             Ludus* l       = _ludum_parare(IV);
    HarenaViaticum  v;
               i64  semen;
               i32  k;

    (vacuum)c;
    l->mores.carrus_per = II;
    l->mores.vorago_per = VI;
    l->mores.bellum_per = VI;
    semen = _semen_loci(&l->mores, HARENA_DESCENSUS_BELLUM, VII);
    CREDO_AEQUALIS_I32((i32)harena_descensus_locus(&l->mores, semen, I,
        I), (i32)HARENA_DESCENSUS_HYPOGEUM);
    CREDO_AEQUALIS_I32((i32)harena_descensus_locus(&l->mores, semen, I,
        V), (i32)HARENA_DESCENSUS_CARRUS);
    CREDO_AEQUALIS_I32((i32)harena_descensus_locus(&l->mores, semen, I,
        VI), (i32)HARENA_DESCENSUS_HYPOGEUM);
    harena_hypogeum_viaticum(&l->d.hypogeum, &l->p, &v);
    v.profunditas = VI;
    CREDO_VERUM(harena_descensus_ex_viatico(&l->d, &l->p, &l->mores,
        semen, &v));
    per (k = ZEPHYRUM; k < GRADUS_MAXIMI
        && harena_descensus_profunditas(&l->d) < VII; k++)
    {
        l->p.athletae[ZEPHYRUM].vita = C;       /* trux non probatur */
        si (_gradus(l, harena_descensus_automaton(&l->d, &l->p,
            ZEPHYRUM)) == HARENA_DESCENSUS_FRACTUS)
        {
            frange;
        }
    }
    CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d), (s32)VII);
    CREDO_VERUM(l->d.in_bello);
    CREDO_VERUM(harena_descensus_extra_hypogeum(&l->d));
}

/* solum XIII: commilito adest, decem duces, deinde lusor infra solus */
interior vacuum
_sectio_bellum_altum (
    CredoContextus* c)
{
                 Ludus* l        = _ludum_parare(IV);
     HarenaIactusMores  iactuum  = harena_iactus_mores_ordinarii();
            GigasMores  lapidei  = gigas_mores_ordinarii();
            GigasMores  truces   = trux_mores_ordinarii();
        HarenaViaticum  v;
                   i32  maxima   = ZEPHYRUM;
                   i32  k;
                   i32  j;

    (vacuum)c;
    l->mores.bellum_per  = VI;
    l->mores.iactus      = &iactuum;
    l->mores.gigantis    = &lapidei;
    l->mores.truces      = &truces;
    l->d.persona         = II;
    l->d.personarum      = VII;
    harena_hypogeum_viaticum(&l->d.hypogeum, &l->p, &v);
    v.profunditas = XII;
    CREDO_VERUM(harena_descensus_ex_viatico(&l->d, &l->p, &l->mores, IV,
        &v));
    CREDO_VERUM(harena_descensus_in_bellum_altum(&l->d, &l->p,
        &l->mores, (s32)XIII));
    CREDO_VERUM(l->d.bellum->altum);
    CREDO_VERUM(harena_descensus_commilito_adest(&l->d));
    CREDO_AEQUALIS_I32(l->p.athletarum, II);
    CREDO_VERUM(harena_descensus_persona(&l->d, I, II) != II);
    CREDO_AEQUALIS_I32(harena_descensus_persona(&l->d, ZEPHYRUM, II),
        II);
    per (k = ZEPHYRUM; k < GRADUS_MAXIMI
        && harena_descensus_profunditas(&l->d) < XIV; k++)
    {
        l->p.athletae[ZEPHYRUM].vita = C;
        per (j = ZEPHYRUM; l->d.in_bello && j < HARENA_BELLI_DUCES; j++)
        {
            Gigas* g = &l->d.bellum->duces[j];

            g->vita -= g->adest && !g->ducitur && g->vita > I
                && k % X == ZEPHYRUM ? (s32)I : (s32)ZEPHYRUM;
        }
        maxima = pugna_vivae(&l->p) > maxima ? pugna_vivae(&l->p)
            : maxima;
        si (_gradus(l, harena_descensus_automaton(&l->d, &l->p,
            ZEPHYRUM)) == HARENA_DESCENSUS_FRACTUS)
        {
            frange;
        }
    }
    printf("\n  bellum altum: gradus %u, victi %u, vivae %u\n", k,
        l->d.bellum->victi, maxima);
    CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d), (s32)XIV);
    CREDO_AEQUALIS_I32(l->d.bellum->victi, HARENA_BELLI_VINCENDI);
    CREDO_VERUM(maxima < PUGNA_CREATURAE);
    CREDO_AEQUALIS_I32(l->p.athletarum, I);
    CREDO_FALSUM(harena_descensus_commilito_adest(&l->d));
    CREDO_AEQUALIS_I32(l->d.iactus.modi[I], ZEPHYRUM);
}

/* turba: casus quisque semel, et fonte suo, docet */
interior vacuum
_sectio_turba_docet (
    CredoContextus* c)
{
    Ludus* l = _ludum_parare(III);
      i32  k;

    (vacuum)c;
    CREDO_VERUM(harena_descensus_in_turbam(&l->d, &l->p, &l->mores, X));
    per (k = ZEPHYRUM; k < XX * CD && l->d.in_turba; k++)
    {
        l->p.athletae[ZEPHYRUM].vita = C;
        si (_gradus(l, harena_descensus_automaton(&l->d, &l->p,
            ZEPHYRUM)) == HARENA_DESCENSUS_FRACTUS)
        {
            frange;
        }
    }
    CREDO_VERUM(l->d.merces.victi[EXPERIENTIA_TURBA] > L);
    CREDO_AEQUALIS_I32(l->d.merces.victi[EXPERIENTIA_TURBA],
        l->d.turba->victi / V);
    CREDO_AEQUALIS_I32(l->d.merces.victi[EXPERIENTIA_LIMAX]
        + l->d.merces.victi[EXPERIENTIA_SPORA], ZEPHYRUM);
}

/* glans: copia, refectio, petitio, dolia; sine numeris eius nihil */
interior vacuum
_sectio_iactus (
    CredoContextus* c)
{
                 Ludus* l        = _ludum_parare(II);
     HarenaIactusMores  iactuum  = harena_iactus_mores_ordinarii();
     HarenaIactusLusor* m        = &l->d.iactus.lusores[ZEPHYRUM];
        IactusVoluntas* v        = &l->d.iactus.voluntates[ZEPHYRUM];
         PugnaVoluntas  stat     = _versus(0.0f, 0.0f);
                   i32  k;
                   i32  volant = ZEPHYRUM;
                   f32  x;

    (vacuum)c;
    v->x      = 0.5f;
    v->iacit  = VERUM;
    CREDO_GRADUS("sine numeris nemo iacit");
    (vacuum)_gradus(l, stat);
    CREDO_FALSUM(l->d.iactus.agitur);

    CREDO_GRADUS("bulla tenta: copia exit, una post alteram redit");
    l->mores.iactus = &iactuum;
    (vacuum)_gradus(l, stat);
    CREDO_AEQUALIS_S32(m->manus.glandes, (s32)II);
    CREDO_VERUM(m->viarum == I && m->viae[ZEPHYRUM].cadit);
    CREDO_VERUM(l->p.athletae[ZEPHYRUM].ante_x > 0.99f);
    per (k = ZEPHYRUM; k < XL; k++)
    {
        (vacuum)_gradus(l, stat);
    }
    CREDO_AEQUALIS_S32(m->manus.glandes, (s32)ZEPHYRUM);
    CREDO_VERUM(m->manus.refectio > 0.4f);
    v->iacit = FALSUM;
    per (k = ZEPHYRUM; k < 72u; k++)
    {
        (vacuum)_gradus(l, stat);
    }
    CREDO_AEQUALIS_S32(m->manus.glandes, (s32)I);

    CREDO_GRADUS("athleta interim suo itinere it");
    x = l->p.athletae[ZEPHYRUM].x;
    per (k = ZEPHYRUM; k < X; k++)
    {
        (vacuum)_gradus(l, _versus(-1.0f, 0.0f));
    }
    CREDO_VERUM(l->p.athletae[ZEPHYRUM].x < x - 0.3f);

    CREDO_GRADUS("modi in ludo ipso mutantur");
    iactuum.modi[IACTUS_FINDE]  = VERUM;
    v->iacit                    = VERUM;
    (vacuum)_gradus(l, stat);
    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        volant += l->d.iactus.missilia.volantia[k].adest ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(volant, III);

    CREDO_GRADUS("dolium accenditur");
    l->d.hypogeum.doliorum                = I;
    l->d.hypogeum.dolia[ZEPHYRUM].x       = 50.0f;
    l->d.hypogeum.dolia[ZEPHYRUM].z       = 50.0f;
    l->d.hypogeum.dolia[ZEPHYRUM].status  = HARENA_DOLIUM_STAT;
    harena_hypogeum_dolia_accendere(&l->d.hypogeum, &l->p,
        &l->incolarum, 53.0f, 50.0f, 1.0f);
    CREDO_AEQUALIS_I32((i32)l->d.hypogeum.dolia[ZEPHYRUM].status,
        (i32)HARENA_DOLIUM_STAT);
    harena_hypogeum_dolia_accendere(&l->d.hypogeum, &l->p,
        &l->incolarum, 51.0f, 50.0f, 1.0f);
    CREDO_AEQUALIS_I32((i32)l->d.hypogeum.dolia[ZEPHYRUM].status,
        (i32)HARENA_DOLIUM_ARDET);
}

interior i32
_volantia (
    constans Ludus* l)
{
    i32 volant = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        volant += l->d.iactus.missilia.volantia[k].adest ? I : ZEPHYRUM;
    }
    redde volant;
}

/* arcus: tenta tendit, soluta mittit; modi arcus ei soli prosunt */
interior vacuum
_sectio_arcus (
    CredoContextus* c)
{
                Ludus* l        = _ludum_parare(II);
    HarenaIactusMores  iactuum  = harena_iactus_mores_ordinarii();
           TelumManus* m        = &l->d.iactus.lusores[ZEPHYRUM].manus;
       IactusVoluntas* v        = &l->d.iactus.voluntates[ZEPHYRUM];
        PugnaVoluntas  stat     = _versus(0.0f, 0.0f);
                  i32  k;

    (vacuum)c;
    l->mores.iactus  = &iactuum;
    v->telum         = (i32)TELUM_ARCUS;
    v->x             = 1.0f;
    v->iacit         = VERUM;

    CREDO_GRADUS("tentus tendit, nihil emittit, glandes manent");
    per (k = ZEPHYRUM; k < CC && m->tensio < 1.0f; k++)
    {
        (vacuum)_gradus(l, stat);
    }
    CREDO_VERUM(k > V && k < CC);
    CREDO_AEQUALIS_I32(_volantia(l), ZEPHYRUM);

    CREDO_GRADUS("solutus sagittam unam rectam mittit");
    v->iacit = FALSUM;
    (vacuum)_gradus(l, stat);
    CREDO_AEQUALIS_I32(_volantia(l), I);
    CREDO_VERUM(m->tensio < 0.01f);

    CREDO_GRADUS("modi glandis arcum non tangunt, arcus tangunt");
    l->d.iactus.modi[ZEPHYRUM] = IACTUS_VEXILLUM(IACTUS_FINDE);
    l->d.iactus.arci[ZEPHYRUM] = IACTUS_VEXILLUM(ARCUS_EXPANDE);
    missilia_incipere(&l->d.iactus.missilia);
    v->iacit = VERUM;
    per (k = ZEPHYRUM; k < CC && m->tensio < 1.0f; k++)
    {
        (vacuum)_gradus(l, stat);
    }
    v->iacit = FALSUM;
    (vacuum)_gradus(l, stat);
    CREDO_MAIOR_I32(_volantia(l), III);

    CREDO_GRADUS("cum arcu tento in aquam: nihil emittitur, arcus laxatur");
    missilia_incipere(&l->d.iactus.missilia);
    v->iacit = VERUM;
    per (k = ZEPHYRUM; k < CC && m->tensio < 1.0f; k++)
    {
        (vacuum)_gradus(l, stat);
    }
    CREDO_VERUM(m->tendit);
    l->d.hypogeum.solum.profunditas = III;          /* cisterna */
    CREDO_VERUM(harena_hypogeum_aquosum(&l->d.hypogeum));
    l->p.athletae[ZEPHYRUM].y = HARENA_HYPOGEUM_NATANS;
    (vacuum)_gradus(l, stat);
    CREDO_VERUM(l->p.athletae[ZEPHYRUM].natat);
    CREDO_FALSUM(m->tendit);
    CREDO_AEQUALIS_I32(_volantia(l), ZEPHYRUM);
    l->p.athletae[ZEPHYRUM].y = HARENA_HYPOGEUM_NATANS;
    (vacuum)_gradus(l, stat);
    CREDO_AEQUALIS_I32(_volantia(l), ZEPHYRUM);
}

/* dolium frigidum: creatura iuxta non laeditur sed riget, glacies in
 * solo manet; ictus sequens frangit */
interior vacuum
_sectio_frigus (
    CredoContextus* c)
{
    HarenaElementaMores  frigus  = harena_elementa_mores_ordinarii();
                  Ludus* l       = NIHIL;
          PugnaElementa* e;
           HarenaDolium* d;
                    i64  semen;
                    i32  index;
                    i32  k;

    (vacuum)c;
    per (semen = I; semen < C; semen++)
    {
        l = _ludum_parare(semen);
        si (l->d.hypogeum.doliorum > ZEPHYRUM)
        {
            frange;
        }
    }
    CREDO_MAIOR_I32(l->d.hypogeum.doliorum, ZEPHYRUM);
    si (l->d.hypogeum.doliorum == ZEPHYRUM)
    {
        redde;
    }
    e                  = &l->d.elementa.leges;
    d                  = &l->d.hypogeum.dolia[ZEPHYRUM];
    l->mores.elementa  = &frigus;
    frigus.dolia       = VERUM;
    index = pugna_creaturam_addere(&l->p, &l->pugnae, PUGNA_LIMAX, 1.0f,
        d->x + 0.9f, d->z);
    l->p.creaturae[index].vita    = C;
    l->p.creaturae[index].dormit  = VERUM;
    CREDO_GRADUS("explodit: riget, vita integra, macula iacet");
    harena_hypogeum_dolia_accendere(&l->d.hypogeum, &l->p,
        &l->incolarum, d->x, d->z, 0.5f);
    per (k = ZEPHYRUM; k < 300u && !pugna_elementa_riget(e, &l->p,
        index); k++)
    {
        (vacuum)_gradus(l, _versus(0.0f, 0.0f));
    }
    CREDO_VERUM(pugna_elementa_riget(e, &l->p, index));
    CREDO_VERUM(e->maculae[ZEPHYRUM].adest);
    CREDO_AEQUALIS_S32(l->p.creaturae[index].vita, (s32)C);

    CREDO_GRADUS("ictus frangit");
    (vacuum)pugna_creaturam_percutere(&l->p, &l->pugnae, index, I, 1.0f,
        0.0f, 2.0f);
    (vacuum)_gradus(l, _versus(0.0f, 0.0f));
    CREDO_FALSUM(pugna_elementa_riget(e, &l->p, index));
    CREDO_AEQUALIS_S32(l->p.creaturae[index].vita, (s32)C - (s32)I
        - pugna_elementa_forma(PUGNA_ELEMENTUM_FRIGUS)
        ->fracturae_damnum);
}

/* cursus idem bis, dolia per iter accensa: signatura quoque gradu
 * eadem, etsi mundus corporum iam per alia sola usus est */
interior vacuum
_sectio_dolia (
    CredoContextus* c)
{
               i32* signaturae   = (i32*)piscina_allocare(_piscina,
                   ITERATIONIS_GRADUS * magnitudo(i32));
                i32 explosiones  = ZEPHYRUM;
                i32 discrepant   = ZEPHYRUM;
                i32 cursus;
                i32 j;
                i32 k;

    (vacuum)c;
    CREDO_NECESSE(signaturae != NIHIL);
    CREDO_GRADUS("dolia: cursus iteratus idem dat");
    per (cursus = ZEPHYRUM; cursus < II; cursus++)
    {
        Ludus* l = _ludum_parare(III);

        si (cursus == I)
        {
            CREDO_VERUM(harena_descensus_incipere(&l->d, &l->p,
                &l->mores, IV, I));
            CREDO_VERUM(harena_descensus_incipere(&l->d, &l->p,
                &l->mores, III, I));
        }
        per (k = ZEPHYRUM; k < ITERATIONIS_GRADUS; k++)
        {
            HarenaHypogeum* h = &l->d.hypogeum;

            si (k % L == ZEPHYRUM && h->doliorum > ZEPHYRUM)
            {
                constans HarenaDolium* d = &h->dolia[k / L
                    % h->doliorum];

                harena_hypogeum_dolia_accendere(h, &l->p, &l->incolarum,
                    d->x, d->z, 0.5f);
            }
            (vacuum)_gradus(l, harena_descensus_automaton(&l->d, &l->p,
                ZEPHYRUM));
            per (j = ZEPHYRUM; j < l->p.eventuum; j++)
            {
                explosiones += l->p.eventus[j].genus
                    == PUGNA_EVENTUS_EXPLODIT ? I : ZEPHYRUM;
            }
            si (cursus == ZEPHYRUM)
            {
                signaturae[k] = pugna_signatura(&l->p);
            }
            alioquin
            {
                discrepant += signaturae[k] != pugna_signatura(&l->p);
            }
        }
        imprimere("dolia: explosiones %u, profunditas %d, signatura"
            " %08x\n", explosiones, l->d.hypogeum.solum.profunditas,
            pugna_signatura(&l->p));
    }
    CREDO_MAIOR_I32(explosiones, X);
    CREDO_AEQUALIS_I32(discrepant, ZEPHYRUM);
}

/* quodque genus soli: captum, scriptum, lectum, iterum inceptum idem
 * est, et infra idem ordo sequitur */
interior vacuum
_sectio_reditus (
    CredoContextus* c)
{
    hic_manens constans HarenaDescensusLocus LOCI[] = {
        HARENA_DESCENSUS_HYPOGEUM, HARENA_DESCENSUS_SALTUS,
        HARENA_DESCENSUS_CARRUS, HARENA_DESCENSUS_VORAGO,
        HARENA_DESCENSUS_BELLUM, HARENA_DESCENSUS_TURBA
    };
    character textus[HARENA_REDITUS_TEXTUS];
    character iterum[HARENA_REDITUS_TEXTUS];
          i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < (i32)(magnitudo(LOCI)
        / magnitudo(LOCI[ZEPHYRUM])); k++)
    {
                Ludus* l = _ludum_parare(VII);
        HarenaReditus  r;
        HarenaReditus  lectus;
                  i32  signatura;
                  i32  j;

        l->d.merces.peculium.nummi            = XLII;
        l->d.merces.peculium.res[PECULIUM_PINNA] = I;
        l->d.hypogeum.vita_addita             = II;
        l->d.hypogeum.amuleta                 = I;
        l->p.athletae[ZEPHYRUM].vita          = III;
        harena_reditus_capere(&r, &l->d, &l->p, IV);
        r.locus        = LOCI[k];
        r.profunditas  = V;
        r.ordo.usque   = V;
        CREDO_VERUM(harena_reditus_agere(&r, &l->d, &l->p, &l->mores));
        CREDO_AEQUALIS_S32(harena_descensus_profunditas(&l->d), V);
        CREDO_AEQUALIS_S32(l->p.athletae[ZEPHYRUM].vita, III);
        harena_reditus_capere(&r, &l->d, &l->p, IV);
        CREDO_VERUM(r.locus == LOCI[k]);
        CREDO_AEQUALIS_S32(r.vita_addita, II);
        CREDO_AEQUALIS_S32(r.amuleta, I);
        harena_reditus_scribere(&r, textus);
        CREDO_VERUM(strlen(textus) < magnitudo(textus));
        per (j = ZEPHYRUM; j < LX; j++)
        {
            (vacuum)_gradus(l, _versus(1.0f, 0.0f));
        }
        signatura = pugna_signatura(&l->p);

        l = _ludum_parare(XCIX);       /* ludus alius, processus novus */
        CREDO_VERUM(harena_reditus_legere(&lectus, textus));
        CREDO_AEQUALIS_I32(lectus.persona, IV);
        CREDO_VERUM(harena_reditus_agere(&lectus, &l->d, &l->p,
            &l->mores));
        harena_reditus_capere(&lectus, &l->d, &l->p, IV);
        harena_reditus_scribere(&lectus, iterum);
        CREDO_VERUM(strcmp(textus, iterum) == ZEPHYRUM);
        CREDO_AEQUALIS_S32(l->d.merces.peculium.nummi, XLII);
        per (j = ZEPHYRUM; j < LX; j++)
        {
            (vacuum)_gradus(l, _versus(1.0f, 0.0f));
        }
        imprimere("reditus: locus %u signaturae %08x %08x\n",
            (i32)LOCI[k], signatura, pugna_signatura(&l->p));
    }
    CREDO_GRADUS("textus laesus numquam valet");
    {
        HarenaReditus r;

        textus[strlen(textus) - III] ^= I;
        CREDO_FALSUM(harena_reditus_legere(&r, textus));
        iterum[strlen(iterum) / II] = '\0';
        CREDO_FALSUM(harena_reditus_legere(&r, iterum));
        CREDO_FALSUM(harena_reditus_legere(&r, ""));
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "reditus", _sectio_reditus, _parare, _purgare, NIHIL, NIHIL },
    { "dolia", _sectio_dolia, _parare, _purgare, NIHIL, NIHIL },
    { "frigus", _sectio_frigus, _parare, _purgare, NIHIL, NIHIL },
    { "arcus", _sectio_arcus, _parare, _purgare, NIHIL, NIHIL },
    { "iactus", _sectio_iactus, _parare, _purgare, NIHIL, NIHIL },
    { "carrus", _sectio_carrus, _parare, _purgare, NIHIL, NIHIL },
    { "circus", _sectio_circus, _parare, _purgare, NIHIL, NIHIL },
    { "furtum", _sectio_furtum, _parare, _purgare, NIHIL, NIHIL },
    { "vorago", _sectio_vorago, _parare, _purgare, NIHIL, NIHIL },
    { "ordo", _sectio_ordo, _parare, _purgare, NIHIL, NIHIL },
    { "bellum", _sectio_bellum, _parare, _purgare, NIHIL, NIHIL },
    { "turba docet", _sectio_turba_docet, _parare, _purgare, NIHIL,
      NIHIL },
    { "bellum_altum", _sectio_bellum_altum, _parare, _purgare, NIHIL,
        NIHIL },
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
