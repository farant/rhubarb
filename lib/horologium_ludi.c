/* horologium_ludi.c - vide include/horologium_ludi.h et
 * lib/horologium_ludi.worklog.md */
#include "horologium_ludi.h"
#include "fenestra_tempus.h"
#include <string.h>

vacuum
horologium_ludi_initiare (
          HorologiumLudi* h,
    constans PassusFixus* passus,
                     s64  mora,
      HorologiumLudiFons  fons)
{
    si (!h)
    {
        redde;
    }
    memset(h, ZEPHYRUM, magnitudo(*h));
    h->fons = fons ? fons : fenestra_tempus_ms;
    h->mora = mora;
    si (passus && passus->activus)
    {
        h->passus  = *passus;
        h->genus   = HOROLOGIUM_LUDI_FIXUM;
    }
    h->initium       = h->fons();
    h->ludi_initium  = h->genus == HOROLOGIUM_LUDI_FIXUM
        ? h->passus.nunc : h->initium;
}

vacuum
horologium_ludi_fingere (
    HorologiumLudi* h)
{
    h->genus   = HOROLOGIUM_LUDI_FICTUM;
    h->fictum  = HOROLOGIUM_LUDI_FICTI_INITIUM;
}

vacuum
horologium_ludi_fictum_promovere (
    HorologiumLudi* h)
{
    h->fictum += h->mora;
}

vacuum
horologium_ludi_tenere (
    HorologiumLudi* h)
{
    h->tentum = VERUM;
}

/* tempus generis sui, numquam tentum */
interior s64
_currens (
    constans HorologiumLudi* h)
{
    commutatio (h->genus)
    {
    casus HOROLOGIUM_LUDI_FIXUM:
        redde h->passus.nunc;
    casus HOROLOGIUM_LUDI_FICTUM:
        redde h->fictum;
    casus HOROLOGIUM_LUDI_VERUM:
    ordinarius:
        redde h->fons();
    }
}

s64
horologium_ludi_nunc (
    constans HorologiumLudi* h)
{
    redde h->tentum && h->genus == HOROLOGIUM_LUDI_VERUM ? h->prius
        : _currens(h);
}

s64
horologium_ludi_transacta (
    constans HorologiumLudi* h)
{
    redde h->fons() - h->initium;
}

vacuum
horologium_ludi_incipere (
    HorologiumLudi* h,
               s64  secundae)
{
    h->prius = _currens(h);
    si (h->genus == HOROLOGIUM_LUDI_VERUM)
    {
        /* quadrum primum moram non exspectat */
        h->prius    -= h->mora;
        h->debitum  = h->prius + h->mora;
    }
    h->finis = secundae > ZEPHYRUM ? h->prius + secundae * (s64)M
        : ZEPHYRUM;
}

b32
horologium_ludi_finitum (
    constans HorologiumLudi* h)
{
    redde (h->finis != ZEPHYRUM
           && _currens(h) >= h->finis)
        || passus_fixus_finitum(&h->passus);
}

s64
horologium_ludi_mora (
    constans HorologiumLudi* h)
{
    s64 nunc;

    si (h->genus != HOROLOGIUM_LUDI_VERUM)
    {
        redde ZEPHYRUM;
    }
    nunc = h->fons();
    redde nunc >= h->debitum ? (s64)ZEPHYRUM : h->debitum - nunc;
}

b32
horologium_ludi_quadrum (
    HorologiumLudi* h,
               s64* transacta)
{
    s64 nunc;

    si (h->genus == HOROLOGIUM_LUDI_FIXUM)
    {
        (vacuum)passus_fixus_promovere(&h->passus);
    }
    nunc = _currens(h);
    si (   h->genus == HOROLOGIUM_LUDI_VERUM
        && nunc < h->debitum)
    {
        redde FALSUM;
    }
    h->debitum  = (nunc - h->debitum < h->mora ? h->debitum : nunc)
        + h->mora;
    *transacta  = nunc - h->prius;
    h->prius    = nunc;
    redde VERUM;
}

vacuum
gradus_aequi_initiare (
    GradusAequi* g,
            i32  per_secundam,
            i32  maximi)
{
    g->per_secundam  = per_secundam;
    g->maximi        = maximi;
    g->reliquum      = ZEPHYRUM;
}

i32
gradus_aequi_quot (
    GradusAequi* g,
            s64  ms)
{
    s64 gradus;

    g->reliquum  += ms * (s64)g->per_secundam;
    gradus       = g->reliquum / (s64)M;
    si (gradus > (s64)g->maximi)
    {
        g->reliquum = ZEPHYRUM;
        redde g->maximi;
    }
    g->reliquum -= gradus * (s64)M;
    redde (i32)gradus;
}

f32
gradus_aequi_pars (
    constans GradusAequi* g)
{
    redde (f32)g->reliquum / 1000.0f;
}

vacuum
quadrorum_census_addere (
    QuadrorumCensus* census,
                s64  ms,
                s64  praesentationis)
{
    census->quadra++;
    census->ms                  += ms;
    census->ms_praesentationis  += praesentationis;
    si (ms > census->ms_maximum)
    {
        census->ms_maximum       = ms;
        census->quadrum_maximum  = census->quadra;
    }
}

f64
quadrorum_census_medium (
    constans QuadrorumCensus* census)
{
    redde census->quadra > ZEPHYRUM
        ? (f64)census->ms / (f64)census->quadra : 0.0;
}

f64
quadrorum_census_medium_praesentationis (
    constans QuadrorumCensus* census)
{
    redde census->quadra > ZEPHYRUM
        ? (f64)census->ms_praesentationis / (f64)census->quadra : 0.0;
}

vacuum
quadrorum_caudam_addere (
    QuadrorumCauda* cauda,
               s64  nunc)
{
    cauda->fines[cauda->numerus % (QUADRORUM_CAUDA + I)] = nunc;
    cauda->numerus++;
}

f64
quadrorum_cauda_medium (
    constans QuadrorumCauda* cauda)
{
    i32 spatia;
    i32 ultimus;

    si (cauda->numerus < II)
    {
        redde 0.0;
    }
    ultimus  = cauda->numerus - I;
    spatia   = ultimus < QUADRORUM_CAUDA ? ultimus : QUADRORUM_CAUDA;
    redde (f64)(cauda->fines[ultimus % (QUADRORUM_CAUDA + I)]
        - cauda->fines[(ultimus - spatia) % (QUADRORUM_CAUDA + I)])
        / (f64)spatia;
}

vacuum
quadrorum_tardos_addere (
    QuadrorumTardi* tardi,
               s64  nunc)
{
    s64 ms;

    si (!tardi)
    {
        redde;
    }
    si (tardi->fines == ZEPHYRUM)
    {
        tardi->initium  = nunc;
        tardi->prius    = nunc;
    }
    ms            = nunc - tardi->prius;
    tardi->prius  = nunc;
    tardi->fines++;
    si (nunc - tardi->initium <= QUADRORUM_TARDORUM_MORA)
    {
        redde;
    }
    tardi->quadra++;
    tardi->tarda      += ms > QUADRUM_TARDUM ? I : ZEPHYRUM;
    tardi->haerentia  += ms > QUADRUM_HAERENS ? I : ZEPHYRUM;
    si (ms > tardi->ms_maximum)
    {
        tardi->ms_maximum = ms;
    }
}
