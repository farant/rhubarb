/* harena_reditus.c - vide harena_reditus.h */

#include "harena_reditus.h"
#include "asseclae.h"
#include "harena_hypogeum.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPUT       "harena-cursus-1"
#define NUMERI      (XI + HARENA_ORDO_GENERA + PECULIUM_RES \
    + ASSECLAE_MAXIMUS)
#define SOLUM_ALTISSIMUM  10000
#define BASIS_SUMMAE  16777619u

interior HarenaDescensusLocus
_locus (
    constans HarenaDescensus* d)
{
    redde d->in_saltu ? HARENA_DESCENSUS_SALTUS
        : d->in_carro ? HARENA_DESCENSUS_CARRUS
        : d->in_circo ? HARENA_DESCENSUS_CIRCUS
        : d->in_furto ? HARENA_DESCENSUS_FURTUM
        : d->in_voragine ? (d->vorago->ludicra
            ? HARENA_DESCENSUS_LUDICRUM : HARENA_DESCENSUS_VORAGO)
        : d->in_bello ? (d->bellum->altum
            ? HARENA_DESCENSUS_BELLUM_ALTUM : HARENA_DESCENSUS_BELLUM)
        : d->in_turba ? HARENA_DESCENSUS_TURBA
        : HARENA_DESCENSUS_HYPOGEUM;
}

vacuum
harena_reditus_capere (
             HarenaReditus* r,
    constans HarenaDescensus* d,
              constans Pugna* pugna,
                         i32  persona)
{
    s32 vita = pugna->athletae[ZEPHYRUM].vita;

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->semen        = (i32)d->semen;
    r->persona      = persona;
    r->profunditas  = harena_descensus_profunditas(d);
    r->locus        = _locus(d);
    r->vita         = vita > HARENA_HYPOGEUM_REFECTIO
        ? vita - HARENA_HYPOGEUM_REFECTIO : ZEPHYRUM;
    r->vita_addita  = d->hypogeum.vita_addita;
    r->amuleta      = d->hypogeum.amuleta;
    r->ordo         = d->ordo;
    r->peculium     = d->merces.peculium;
}

interior b32
_locum_incipere (
         constans HarenaReditus* r,
                HarenaDescensus* d,
                          Pugna* pugna,
  constans HarenaDescensusMores* mores)
{
    commutatio (r->locus)
    {
        casus HARENA_DESCENSUS_SALTUS:
            redde harena_descensus_in_saltum(d, pugna, mores,
                r->profunditas);
        casus HARENA_DESCENSUS_CARRUS:
            redde harena_descensus_in_carrum(d, pugna, mores,
                r->profunditas);
        casus HARENA_DESCENSUS_CIRCUS:
            redde harena_descensus_in_circum(d, pugna, mores,
                r->profunditas);
        casus HARENA_DESCENSUS_FURTUM:
            redde harena_descensus_in_furtum(d, pugna, mores,
                r->profunditas);
        casus HARENA_DESCENSUS_VORAGO:
            redde harena_descensus_in_voraginem(d, pugna, mores,
                r->profunditas);
        casus HARENA_DESCENSUS_LUDICRUM:
            redde harena_descensus_in_ludicrum(d, pugna, mores,
                r->profunditas);
        casus HARENA_DESCENSUS_BELLUM:
            redde harena_descensus_in_bellum(d, pugna, mores,
                r->profunditas);
        casus HARENA_DESCENSUS_BELLUM_ALTUM:
            redde harena_descensus_in_bellum_altum(d, pugna, mores,
                r->profunditas);
        casus HARENA_DESCENSUS_TURBA:
            redde harena_descensus_in_turbam(d, pugna, mores,
                r->profunditas);
        casus HARENA_DESCENSUS_HYPOGEUM:
        ordinarius:
            redde FALSUM;
    }
}

b32
harena_reditus_agere (
         constans HarenaReditus* r,
                HarenaDescensus* d,
                          Pugna* pugna,
  constans HarenaDescensusMores* mores)
{
    HarenaViaticum v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.profunditas     = r->profunditas;
    v.athletarum      = I;
    v.vita[ZEPHYRUM]  = r->vita;
    v.vita_addita     = r->vita_addita;
    v.amuleta         = r->amuleta;
    /* hypogeum semper struitur: corda et amuleta tenet etiam cum solum
     * aliud luditur */
    si (!harena_descensus_ex_viatico(d, pugna, mores, (i64)r->semen,
        &v))
    {
        redde FALSUM;
    }
    d->ordo             = r->ordo;
    d->merces.peculium  = r->peculium;
    si (r->locus != HARENA_DESCENSUS_HYPOGEUM)
    {
        /* solum illud refectionem ipsum dabit */
        pugna->athletae[ZEPHYRUM].vita = r->vita;
        si (!_locum_incipere(r, d, pugna, mores))
        {
            redde harena_hypogeum_ex_viatico(&d->hypogeum, pugna,
                mores->pugnae, mores->incolarum, &v);
        }
    }
    redde VERUM;
}


/* ==================================================
 * Textus: caput, numeri, summa
 * ================================================== */

/* ordo numerorum hic solus scribitur: lectio et scriptio eundem
 * percurrunt */
interior i32
_numeros (
    constans HarenaReditus* r,
                       s32* n)
{
    i32 j = ZEPHYRUM;
    i32 k;

    n[j++]  = (s32)r->semen;
    n[j++]  = (s32)r->persona;
    n[j++]  = r->profunditas;
    n[j++]  = (s32)r->locus;
    n[j++]  = r->vita;
    n[j++]  = r->vita_addita;
    n[j++]  = r->amuleta;
    n[j++]  = r->ordo.usque;
    n[j++]  = (s32)r->ordo.vices;
    n[j++]  = (s32)r->ordo.prior;
    n[j++]  = r->peculium.nummi;
    per (k = ZEPHYRUM; k < HARENA_ORDO_GENERA; k++)
    {
        n[j++] = (s32)r->ordo.visa[k];
    }
    per (k = ZEPHYRUM; k < PECULIUM_RES; k++)
    {
        n[j++] = r->peculium.res[k];
    }
    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS; k++)
    {
        n[j++] = (s32)r->peculium.formae[k];
    }
    redde j;
}

interior i32
_summa (
    constans s32* n)
{
    i32 summa = NUMERI;
    i32 k;

    per (k = ZEPHYRUM; k < NUMERI; k++)
    {
        summa = (summa ^ (i32)n[k]) * BASIS_SUMMAE;
    }
    redde summa;
}

vacuum
harena_reditus_scribere (
    constans HarenaReditus* r,
                 character* textus)
{
    s32 n[NUMERI];
    i32 k;

    (vacuum)_numeros(r, n);
    textus += sprintf(textus, "%s", CAPUT);
    per (k = ZEPHYRUM; k < NUMERI; k++)
    {
        textus += sprintf(textus, " %ld", (longus)n[k]);
    }
    sprintf(textus, " %lu\n", (insignatus longus)_summa(n));
}

interior b32
_sanus (
    constans HarenaReditus* r)
{
    b32 sanus = r->semen > ZEPHYRUM && r->profunditas > ZEPHYRUM
        && r->profunditas < SOLUM_ALTISSIMUM
        && r->locus < (HarenaDescensusLocus)HARENA_ORDO_GENERA
        && r->ordo.prior < (HarenaDescensusLocus)HARENA_ORDO_GENERA
        && r->vita >= ZEPHYRUM && r->vita_addita >= ZEPHYRUM
        && r->amuleta >= ZEPHYRUM && r->peculium.nummi >= ZEPHYRUM
        && r->peculium.nummi <= PECULIUM_SUMMA;
    i32 k;

    per (k = ZEPHYRUM; k < PECULIUM_RES; k++)
    {
        sanus = sanus && r->peculium.res[k] >= ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS; k++)
    {
        sanus = sanus && r->peculium.formae[k] < ASSECLAE_FORMAE;
    }
    redde sanus;
}

b32
harena_reditus_legere (
         HarenaReditus* r,
    constans character* textus)
{
          s32  n[NUMERI];
    character* finis;
          i32  j = ZEPHYRUM;
          i32  k;
insignatus longus summa;

    memset(r, ZEPHYRUM, magnitudo(*r));
    si (strncmp(textus, CAPUT " ", magnitudo(CAPUT)) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    textus += magnitudo(CAPUT);
    per (k = ZEPHYRUM; k < NUMERI; k++)
    {
        n[k] = (s32)strtol(textus, &finis, X);
        si (finis == textus)
        {
            redde FALSUM;
        }
        textus = finis;
    }
    summa = strtoul(textus, &finis, X);
    si (finis == textus || *finis != '\n' || summa
        != (insignatus longus)_summa(n))
    {
        redde FALSUM;
    }
    r->semen           = (i32)n[j++];
    r->persona         = (i32)n[j++];
    r->profunditas     = n[j++];
    r->locus           = (HarenaDescensusLocus)n[j++];
    r->vita            = n[j++];
    r->vita_addita     = n[j++];
    r->amuleta         = n[j++];
    r->ordo.semen      = (i64)r->semen;
    r->ordo.usque      = n[j++];
    r->ordo.vices      = (i32)n[j++];
    r->ordo.prior      = (HarenaDescensusLocus)n[j++];
    r->peculium.nummi  = n[j++];
    per (k = ZEPHYRUM; k < HARENA_ORDO_GENERA; k++)
    {
        r->ordo.visa[k] = (i32)n[j++];
    }
    per (k = ZEPHYRUM; k < PECULIUM_RES; k++)
    {
        r->peculium.res[k] = n[j++];
    }
    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS; k++)
    {
        r->peculium.formae[k] = (AsseclaForma)n[j++];
    }
    redde _sanus(r);
}
