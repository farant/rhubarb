/* census.c - fixum census nativi (officina/census_nativus.sh -fons,
 * probatio_officina_lanceatores 'census nativus'): sex functiones
 * quarum sententia et causa radicalis notae sunt.
 *
 *   fixum_census_planum    compilata
 *   fixum_census_duplex    compilata (vocat planum)
 *   fixum_census_par       recusata: recursio mutua
 *   fixum_census_impar     recusata: recursio mutua
 *   fixum_census_vocans    recusata quia par recusata -> radix
 *                          recursio mutua
 *   fixum_census_hospes    recusata: vocatum absens (functio
 *                          declarata, nusquam definita, sine
 *                          aedificato)
 *
 * II compilatae ex VI. M5b II.8 (greges recursionis) sententias paris
 * mutabit - tunc haec tabula et probatio cum ea. */

#include "latina.h"

s32
fixum_census_planum (
    s32 numerus);

s32
fixum_census_duplex (
    s32 numerus);

s32
fixum_census_par (
    s32 numerus);

s32
fixum_census_impar (
    s32 numerus);

s32
fixum_census_vocans (
    s32 numerus);

s32
fixum_census_hospes (
    s32 numerus);

s32
census_hospes_absens (
    s32 numerus);

s32
fixum_census_planum (
    s32 numerus)
{
    redde numerus + I;
}

s32
fixum_census_duplex (
    s32 numerus)
{
    redde fixum_census_planum(numerus) * II;
}

s32
fixum_census_par (
    s32 numerus)
{
    si (numerus == ZEPHYRUM)
    {
        redde VERUM;
    }
    redde fixum_census_impar(numerus - I);
}

s32
fixum_census_impar (
    s32 numerus)
{
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    redde fixum_census_par(numerus - I);
}

s32
fixum_census_vocans (
    s32 numerus)
{
    redde fixum_census_par(numerus) + I;
}

s32
fixum_census_hospes (
    s32 numerus)
{
    redde census_hospes_absens(numerus);
}
