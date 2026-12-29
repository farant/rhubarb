/* hypogeum_castra.c - vide hypogeum_castra.h */

#include "hypogeum_castra.h"
#include "sors.h"

#define SERIES_CASTRORUM 0xCA57AULL

/* angulus (+x, -z) ab oculo ludi remotus est: nihil ibi celatur */
hic_manens constans HypogeumCastraLocus RES[HYPOGEUM_CASTRA_RES] = {
    { 4.3f, -4.3f, 2.2f },
    { 2.75f, -2.75f, 0.8f },
    { 4.5f, -1.9f, 0.7f },
    { 1.9f, -4.5f, 0.8f }
};

hic_manens constans HypogeumCastraLocus
    MERCES[HYPOGEUM_CASTRA_MERCES] = {
    { 0.0f, -3.0f, 0.0f },
    { 1.5f, -1.5f, 0.0f },
    { 3.0f, 0.0f, 0.0f }
};

/* aulae partem mutare muros mutaret */
interior b32
_licet (
    constans Hypogeum* solum,
                  s32  cubiculum)
{
    s32 k;

    si (solum->cubicula[cubiculum].munus != HYPOGEUM_COMMUNE)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < solum->ostiorum; k++)
    {
        constans HypogeumOstium* o = &solum->ostia[k];

        si (o->amplum && (o->a == cubiculum || o->b == cubiculum))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

s32
hypogeum_castra_ponere (
    Hypogeum* solum,
         s32  centesimae)
{
    Sors basis;
    Sors sors;
     s32 idonea[HYPOGEUM_CUBICULA_MAXIMA];
     i32 numerus = ZEPHYRUM;
     s32 k;

    sors_seminare(&basis, (i64)solum->semen, SERIES_CASTRORUM);
    sors = sors_derivare(&basis, (i64)(i32)solum->profunditas);
    si ((s32)sors_intra(&sors, C) >= centesimae)
    {
        redde HYPOGEUM_ABEST;
    }
    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        si (_licet(solum, k))
        {
            idonea[numerus++] = k;
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde HYPOGEUM_ABEST;
    }
    k                               = idonea[sors_intra(&sors,
        numerus)];
    solum->cubicula[k].munus        = HYPOGEUM_CASTRA;
    solum->cubicula[k].forma        = HYPOGEUM_PLANA;
    solum->cubicula[k].varietas     = ZEPHYRUM;
    solum->cubicula[k].dolia        = ZEPHYRUM;
    solum->cubicula[k].dolii_locus  = ZEPHYRUM;
    redde k;
}

s32
hypogeum_castra_cubiculum (
    constans Hypogeum* solum)
{
    s32 k;

    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        si (solum->cubicula[k].munus == HYPOGEUM_CASTRA)
        {
            redde k;
        }
    }
    redde HYPOGEUM_ABEST;
}

HypogeumCastraLocus
hypogeum_castra_locus (
    HypogeumCastraRes res)
{
    redde RES[(i32)res < HYPOGEUM_CASTRA_RES ? (i32)res : ZEPHYRUM];
}

HypogeumCastraLocus
hypogeum_castra_merx (
    i32 index)
{
    redde MERCES[index < HYPOGEUM_CASTRA_MERCES ? index : ZEPHYRUM];
}
