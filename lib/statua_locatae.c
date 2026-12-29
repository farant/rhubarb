/* statua_locatae.c - vide statua_locatae.h */

#include "statua_locatae.h"
#include <string.h>

structura StatuaLocatae {
    StatuaLocata* series;
             i32  capacitas;
             i32  numerus;
             i32  maximus;
             i32  omissae;
};

StatuaLocatae*
statua_locatae_creare (
    Piscina* piscina,
        i32  capacitas)
{
    StatuaLocatae* l;

    si (!piscina || capacitas == ZEPHYRUM)
    {
        redde NIHIL;
    }
    l = (StatuaLocatae*)piscina_allocare_ordinatum(piscina,
        magnitudo(StatuaLocatae), VIII);
    si (!l)
    {
        redde NIHIL;
    }
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->series = (StatuaLocata*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)capacitas * magnitudo(StatuaLocata), VIII);
    si (!l->series)
    {
        redde NIHIL;
    }
    l->capacitas = capacitas;
    redde l;
}

vacuum
statua_locatae_vacare (
    StatuaLocatae* l)
{
    si (l)
    {
        l->numerus = ZEPHYRUM;
    }
}

StatuaLocata*
statua_locatae_spatium (
    StatuaLocatae* l,
              i32  petitae,
              i32* concessae)
{
    i32 liberae = l ? l->capacitas - l->numerus : ZEPHYRUM;

    si (petitae < liberae)
    {
        liberae = petitae;
    }
    si (concessae)
    {
        *concessae = liberae;
    }
    redde liberae > ZEPHYRUM ? l->series + l->numerus : NIHIL;
}

i32
statua_locatae_capere (
    StatuaLocatae* l,
              i32  numerus)
{
    si (!l)
    {
        redde ZEPHYRUM;
    }
    si (numerus > l->capacitas - l->numerus)
    {
        numerus = l->capacitas - l->numerus;
    }
    l->numerus += numerus;
    si (l->numerus > l->maximus)
    {
        l->maximus = l->numerus;
    }
    redde numerus;
}

b32
statua_locatae_addere (
            StatuaLocatae* l,
    constans StatuaLocata* locata)
{
    redde statua_locatae_seriem_addere(l, locata, I) == I;
}

i32
statua_locatae_seriem_addere (
            StatuaLocatae* l,
    constans StatuaLocata* series,
                      i32  numerus)
{
    StatuaLocata* spatium;
             i32  concessae;

    si (!l || !series)
    {
        redde ZEPHYRUM;
    }
    spatium     = statua_locatae_spatium(l, numerus, &concessae);
    l->omissae  += numerus - concessae;
    si (!spatium)
    {
        redde ZEPHYRUM;
    }
    memcpy(spatium, series,
        (memoriae_index)concessae * magnitudo(StatuaLocata));
    redde statua_locatae_capere(l, concessae);
}

constans StatuaLocata*
statua_locatae_omnes (
    constans StatuaLocatae* l,
                       i32* numerus)
{
    si (numerus)
    {
        *numerus = l ? l->numerus : ZEPHYRUM;
    }
    redde l ? l->series : NIHIL;
}

vacuum
statua_locatae_numeri (
     constans StatuaLocatae* l,
      StatuaLocatarumNumeri* numeri)
{
    si (!numeri)
    {
        redde;
    }
    memset(numeri, ZEPHYRUM, magnitudo(*numeri));
    si (l)
    {
        numeri->capacitas  = l->capacitas;
        numeri->numerus    = l->numerus;
        numeri->maximus    = l->maximus;
        numeri->omissae    = l->omissae;
    }
}

i32
statua_locatae_parare (
    constans StatuaLocatae* l,
             StatuaPictrix* sp)
{
    i32 fractae = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; l && k < l->numerus; k++)
    {
        si (!statua_pictrix_parare(sp, l->series[k].statua))
        {
            fractae++;
        }
    }
    redde fractae;
}

vacuum
statua_locatae_sphaeras_supplere (
    StatuaLocatae* l,
    StatuaPictrix* sp)
{
    i32 k;

    per (k = ZEPHYRUM; l && k < l->numerus; k++)
    {
        si (!l->series[k].sphaerae)
        {
            l->series[k].sphaerae = statua_pictrix_sphaerae(sp,
                l->series[k].statua);
        }
    }
}

b32
statua_locatae_scaenam_pingere (
       constans StatuaLocatae* l,
                StatuaPictrix* sp,
        constans StatuaOculus* oculus,
                          i32  x,
                          i32  y,
                          i32  latitudo,
                          i32  altitudo,
    constans StatuaPictrixLux* lux,
          StatuaPictrixNumeri* numeri)
{
    redde l && statua_pictrix_scaenam_pingere(sp, l->series, l->numerus,
        oculus, x, y, latitudo, altitudo, lux, numeri);
}

b32
statua_locatae_pingere (
    constans StatuaLocatae* l,
             StatuaPictrix* sp,
     constans StatuaOculus* oculus,
                       i32  latitudo,
                       i32  altitudo,
       StatuaPictrixNumeri* numeri)
{
    redde l && statua_pictrix_pingere(sp, l->series, l->numerus, oculus,
        latitudo, altitudo, numeri);
}
