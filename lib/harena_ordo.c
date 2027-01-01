/* harena_ordo.c - vide harena_ordo.h */

#include "harena_ordo.h"
#include "harena_carrus.h"
#include "sors.h"
#include <string.h>

#define GIGANTIS     III       /* tertium quodque solum gigantis est */
#define SERIES       0x4f52444fu
#define PONDUS       720       /* per intervallum */
#define SOLITI_PER   XII       /* hypogeum solitum inter vices */
#define AETAS_SUMMA  VI        /* vices; nondum visum: tot */
#define PAUCAE       II        /* bestiolae: rapulum statim venit */

/* vicibus: qui idem valent numquam continui sunt */
nomen enumeratio {
    FAMILIA_NULLA = ZEPHYRUM,          /* locus fixus */
    FAMILIA_SOLITA,
    FAMILIA_SALTUS,
    FAMILIA_VORAGO,
    FAMILIA_BELLUM,
    FAMILIA_CIRCUS,
    FAMILIA_FURTUM,
    FAMILIA_TURBA,
    FAMILIAE
} Familia;

/* ordine HarenaDescensusLocus */
hic_manens constans structura {
                 Familia familia;
                     s32 primum;       /* solum: prius numquam */
    HarenaDescensusLocus post;         /* hoc in descensu iam visum esse
                                        * debet; HYPOGEUM: nihil */
} TABULA[HARENA_ORDO_GENERA] = {
    { FAMILIA_SOLITA, VII, HARENA_DESCENSUS_HYPOGEUM },   /* HYPOGEUM */
    { FAMILIA_SALTUS, II, HARENA_DESCENSUS_HYPOGEUM },    /* SALTUS */
    { FAMILIA_NULLA, ZEPHYRUM, HARENA_DESCENSUS_HYPOGEUM }, /* CARRUS */
    { FAMILIA_VORAGO, II, HARENA_DESCENSUS_HYPOGEUM },    /* VORAGO */
    { FAMILIA_BELLUM, VII, HARENA_DESCENSUS_HYPOGEUM },   /* BELLUM */
    { FAMILIA_CIRCUS, IV, HARENA_DESCENSUS_HYPOGEUM },    /* CIRCUS */
    { FAMILIA_FURTUM, II, HARENA_DESCENSUS_HYPOGEUM },    /* FURTUM */
    { FAMILIA_TURBA, II, HARENA_DESCENSUS_HYPOGEUM },     /* TURBA */
    { FAMILIA_VORAGO, IV, HARENA_DESCENSUS_HYPOGEUM },   /* LUDICRUM */
    { FAMILIA_BELLUM, X, HARENA_DESCENSUS_BELLUM }   /* BELLUM_ALTUM */
};

b32
harena_ordo_vicis_est (
    constans HarenaOrdoMores* mores,
                         s32  profunditas)
{
    redde profunditas > I && profunditas % GIGANTIS != ZEPHYRUM
        && !harena_carrus_solum_est(mores->saltus_per,
        mores->carrus_per, profunditas);
}

interior s32
_intervallum (
    constans HarenaOrdoMores* mores,
                         i32  locus)
{
    redde locus == HARENA_DESCENSUS_HYPOGEUM ? SOLITI_PER
        : mores->intervalla[locus];
}

interior b32
_licet (
         constans HarenaOrdoSolorum* o,
           constans HarenaOrdoMores* mores,
                                i32  locus,
                                s32  profunditas)
{
    si (   TABULA[locus].familia      == FAMILIA_NULLA
        || _intervallum(mores, locus) <= ZEPHYRUM
        || profunditas < TABULA[locus].primum
        || (TABULA[locus].post != HARENA_DESCENSUS_HYPOGEUM
        && !o->visa[TABULA[locus].post]))
    {
        redde FALSUM;
    }
    si (locus == HARENA_DESCENSUS_FURTUM)
    {
        redde mores->athletarum == I && mores->asseclae > ZEPHYRUM;
    }
    redde locus != HARENA_DESCENSUS_TURBA
        || mores->puncta >= mores->turba_puncta;
}

/* rapulum nondum visum, bestiolae paucae: in vice prima aut altera */
interior b32
_rapulum_festinat (
         constans HarenaOrdoSolorum* o,
           constans HarenaOrdoMores* mores,
                                s32  profunditas,
                               Sors* sors)
{
    redde _licet(o, mores, HARENA_DESCENSUS_FURTUM, profunditas)
        && !o->visa[HARENA_DESCENSUS_FURTUM]
        && mores->asseclae <= PAUCAE
        && (o->vices > ZEPHYRUM || sors_intra(sors, II));
}

/* vicis: familia ponderata, in ea genus quod diutissime abest */
interior HarenaDescensusLocus
_vicem_eligere (
         constans HarenaOrdoSolorum* o,
           constans HarenaOrdoMores* mores,
                                s32  profunditas)
{
     i32 pondera[FAMILIAE];
     i32 visae[FAMILIAE];
     s32 pers[FAMILIAE];
     i32 summa   = ZEPHYRUM;
     i32 electa  = ZEPHYRUM;
     i32 locus   = HARENA_DESCENSUS_HYPOGEUM;
     i32 pares   = ZEPHYRUM;
     i32 casus_unus;
     i32 k;
    Sors sors;

    memset(pondera, ZEPHYRUM, magnitudo(pondera));
    memset(visae, ZEPHYRUM, magnitudo(visae));
    memset(pers, ZEPHYRUM, magnitudo(pers));
    sors_seminare(&sors, o->semen ^ SERIES, (i64)(i32)profunditas);
    si (_rapulum_festinat(o, mores, profunditas, &sors))
    {
        redde HARENA_DESCENSUS_FURTUM;
    }
    per (k = ZEPHYRUM; k < HARENA_ORDO_GENERA; k++)
    {
        i32 f = (i32)TABULA[k].familia;
        s32 p = _intervallum(mores, k);

        visae[f] = o->visa[k] > visae[f] ? o->visa[k] : visae[f];
        si (   _licet(o, mores, k, profunditas)
            && (!pers[f] || p < pers[f]))
        {
            pers[f] = p;
        }
    }
    per (k = ZEPHYRUM; k < FAMILIAE; k++)
    {
        i32 aetas = visae[k] ? o->vices + I - visae[k] : AETAS_SUMMA;

        aetas = aetas > AETAS_SUMMA ? AETAS_SUMMA : aetas;
        si (pers[k] > ZEPHYRUM)
        {
            /* vicis proxima: aetas I, pondus nullum */
            pondera[k] = (aetas - I) * (aetas - I) * PONDUS
                / (i32)pers[k];
        }
        summa += pondera[k];
    }
    si (summa == ZEPHYRUM)
    {
        redde HARENA_DESCENSUS_HYPOGEUM;
    }
    casus_unus = sors_intra(&sors, summa);
    dum (casus_unus >= pondera[electa])
    {
        casus_unus -= pondera[electa];
        electa++;
    }
    per (k = ZEPHYRUM; k < HARENA_ORDO_GENERA; k++)
    {
        si (   (i32)TABULA[k].familia != electa
            || !_licet(o, mores, k, profunditas))
        {
            perge;
        }
        si (!pares || o->visa[k] < o->visa[locus])
        {
            pares = I;
            locus = k;
        }
        alioquin si (o->visa[k] == o->visa[locus])
        {
            pares++;                   /* ambo nondum visa: semen */
            locus = sors_intra(&sors, pares) ? locus : k;
        }
    }
    redde (HarenaDescensusLocus)locus;
}

interior HarenaDescensusLocus
_eligere (
         constans HarenaOrdoSolorum* o,
           constans HarenaOrdoMores* mores,
                                s32  profunditas)
{
    si (harena_ordo_vicis_est(mores, profunditas))
    {
        redde _vicem_eligere(o, mores, profunditas);
    }
    redde harena_carrus_solum_est(mores->saltus_per, mores->carrus_per,
        profunditas)
        ? HARENA_DESCENSUS_CARRUS : HARENA_DESCENSUS_HYPOGEUM;
}

interior vacuum
_scribere (
                  HarenaOrdoSolorum* o,
           constans HarenaOrdoMores* mores,
                                s32  profunditas,
               HarenaDescensusLocus  locus)
{
    o->usque = profunditas;
    si (harena_ordo_vicis_est(mores, profunditas))
    {
        o->vices++;
        o->visa[locus]  = o->vices;
        o->prior        = locus;
    }
}

/* usque ad solum quod ante @profunditas est */
interior vacuum
_implere (
                  HarenaOrdoSolorum* o,
           constans HarenaOrdoMores* mores,
                                s32  profunditas)
{
    si (profunditas <= o->usque)
    {
        harena_ordo_incipere(o, o->semen);     /* sursum reditum est */
    }
    dum (o->usque + I < profunditas)
    {
        _scribere(o, mores, o->usque + I,
            _eligere(o, mores, o->usque + I));
    }
}

vacuum
harena_ordo_incipere (
    HarenaOrdoSolorum* o,
                  i64  semen)
{
    memset(o, ZEPHYRUM, magnitudo(*o));
    o->semen = semen;
}

HarenaDescensusLocus
harena_ordo_locus (
         constans HarenaOrdoSolorum* o,
           constans HarenaOrdoMores* mores,
                                s32  profunditas)
{
    HarenaOrdoSolorum fictus = *o;

    _implere(&fictus, mores, profunditas);
    redde _eligere(&fictus, mores, profunditas);
}

vacuum
harena_ordo_notare (
                  HarenaOrdoSolorum* o,
           constans HarenaOrdoMores* mores,
                                s32  profunditas,
               HarenaDescensusLocus  locus)
{
    _implere(o, mores, profunditas);
    _scribere(o, mores, profunditas, locus);
}
