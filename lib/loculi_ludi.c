/* loculi_ludi.c - vide loculi_ludi.h */

#include "loculi_ludi.h"
#include <stdio.h>
#include <string.h>

b32
loculi_ludi_initiare (
                       LoculiLudi* l,
               constans character* sedes,
      constans LudusServatusForma* forma,
                              i32  numerus)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    si (   numerus       == ZEPHYRUM || numerus > LOCULI_LUDI_MAXIMI
        || strlen(sedes) >= LOCULI_LUDI_SEDES)
    {
        redde FALSUM;
    }
    strcpy(l->sedes, sedes);
    l->forma    = *forma;
    l->numerus  = numerus;
    l->piscina  = piscina_generare_dynamicum("loculi_ludi", IV * M);
    si (!l->piscina)
    {
        redde FALSUM;
    }
    loculi_ludi_inspicere(l);
    redde VERUM;
}

vacuum
loculi_ludi_inspicere (
    LoculiLudi* l)
{
    character via[LOCULI_LUDI_VIA];
          i32 k;

    piscina_vacare(l->piscina);
    l->vacandus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < l->numerus; k++)
    {
        l->notitiae[k] = ludus_servatus_inspicere(loculi_ludi_via(l, k,
            via), &l->forma, l->piscina);
    }
}

constans character*
loculi_ludi_via (
    constans LoculiLudi* l,
                    i32  k,
              character  via[LOCULI_LUDI_VIA])
{
    sprintf(via, "%s/loculus-%u.volumen", l->sedes, k + I);
    redde via;
}

b32
loculi_ludi_licet (
    constans LoculiLudi* l,
                    i32  k)
{
    redde k < l->numerus
        && (l->notitiae[k].status == LUDUS_SERVATUS_VACUUS
            || l->notitiae[k].status == LUDUS_SERVATUS_BONUS);
}

vacuum
loculi_ludi_lineas_addere (
    constans LoculiLudi* l,
              IndexLudi* p,
                    i32  primum)
{
    i32 k;

    per (k = ZEPHYRUM; k < l->numerus; k++)
    {
        constans LudusServatusNotitia* n      = &l->notitiae[k];
                               chorda  summa  = n->index.summa;
                            character  textus[INDEX_LUDI_TEXTUS];

        si (l->vacandus == k + I)
        {
            sprintf(textus, "%u  Empty this one? Once more: yes",
                k + I);
        }
        alioquin si (   n->status == LUDUS_SERVATUS_BONUS
                     && summa.mensura > ZEPHYRUM)
        {
            sprintf(textus, "%u  %.*s", k + I, (integer)(summa.mensura
                < XL ? summa.mensura : XL),
                (constans character*)summa.datum);
        }
        alioquin
        {
            sprintf(textus, "%u  %.40s", k + I,
                loculi_ludi_status_verba(n->status));
        }
        (vacuum)index_ludi_bullam(p, primum + k, textus);
    }
}

b32
loculi_ludi_vacare (
    LoculiLudi* l,
           i32  k)
{
    character via[LOCULI_LUDI_VIA];
          b32 factum;

    si (   k                     >= l->numerus
        || l->notitiae[k].status == LUDUS_SERVATUS_VACUUS
        || l->notitiae[k].status == LUDUS_SERVATUS_OCCUPATUS)
    {
        l->vacandus = ZEPHYRUM;
        redde FALSUM;
    }
    si (l->vacandus != k + I)
    {
        l->vacandus = k + I;
        redde FALSUM;
    }
    factum = ludus_servatus_seponere(loculi_ludi_via(l, k, via),
        l->piscina, NIHIL);
    loculi_ludi_inspicere(l);
    redde factum;
}

constans character*
loculi_ludi_status_verba (
    LudusServatusStatus status)
{
    commutatio (status)
    {
        casus LUDUS_SERVATUS_VACUUS:
            redde "New game";
        casus LUDUS_SERVATUS_BONUS:
            redde "Saved game";
        casus LUDUS_SERVATUS_OCCUPATUS:
            redde "In use by another copy";
        casus LUDUS_SERVATUS_NOVIOR:
            redde "Saved by a newer version";
        casus LUDUS_SERVATUS_ALIENUS:
            redde "Belongs to another game";
        casus LUDUS_SERVATUS_LAESUS:
            redde "Damaged";
        casus LUDUS_SERVATUS_INACCESSUS:
        ordinarius:
            redde "Cannot be read or written";
    }
}

vacuum
loculi_ludi_claudere (
    LoculiLudi* l)
{
    si (l->piscina)
    {
        piscina_destruere(l->piscina);
    }
    memset(l, ZEPHYRUM, magnitudo(*l));
}
