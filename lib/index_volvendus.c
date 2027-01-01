/* index_volvendus.c - vide index_volvendus.h */

#include "index_volvendus.h"

interior i32
_maxima (
    i32 visae,
    i32 omnes)
{
    redde omnes > visae ? omnes - visae : ZEPHYRUM;
}

i32
index_volvendus_sequi (
    i32 prima,
    i32 electa,
    i32 visae,
    i32 omnes)
{
    i32 maxima = _maxima(visae, omnes);

    si (electa < prima)
    {
        prima = electa;
    }
    si (electa >= prima + visae)
    {
        prima = electa + I - visae;
    }
    redde prima < maxima ? prima : maxima;
}

i32
index_volvendus_trahere (
    i32 ante,
    s32 deorsum,
    i32 spatium,
    i32 visae,
    i32 omnes)
{
    s32 maxima  = (s32)_maxima(visae, omnes);
    s32 medium  = (s32)(spatium / II);
    s32 lineae;
    s32 prima;

    si (spatium == ZEPHYRUM)
    {
        redde ante;
    }
    /* ad lineam proximam, in utramque partem aeque */
    lineae = deorsum < ZEPHYRUM
        ? (medium - deorsum) / (s32)spatium
        : -((medium + deorsum) / (s32)spatium);
    prima = (s32)ante + lineae;
    si (prima < ZEPHYRUM)
    {
        prima = ZEPHYRUM;
    }
    redde (i32)(prima < maxima ? prima : maxima);
}

b32
index_volvendus_virgula (
     i32  prima,
     i32  visae,
     i32  omnes,
     i32  alta,
     i32* y,
     i32* altitudo)
{
    si (omnes <= visae)
    {
        redde FALSUM;
    }
    /* finis ex fine: in linea ultima virgula imum tangit */
    *y         = alta * prima / omnes;
    *altitudo  = alta * (prima + visae) / omnes - *y;
    redde VERUM;
}
