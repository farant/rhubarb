/* census.c - fixum census nativi (officina/census_nativus.sh -fons,
 * probatio_officina_lanceatores 'census nativus'): undecim functiones
 * quarum sententia et causa radicalis notae sunt.
 *
 *   fixum_census_planum    compilata
 *   fixum_census_duplex    compilata (vocat planum)
 *   fixum_census_par       compilata (grex cum impari; ante M5b II.8
 *   fixum_census_impar     compilata  'recursio mutua' erant)
 *   fixum_census_vocans    compilata (vocat par)
 *   fixum_census_hospes    recusata: vocatum absens (functio
 *                          declarata, nusquam definita, sine
 *                          aedificato)
 *   fixum_census_gyrus_a   grex recusatus: membrum _b vocatum absens
 *   fixum_census_gyrus_b   vocat -> radix 'vocatum absens', NON
 *                          'recursio mutua'
 *   fixum_census_rota_a    grex recusatus: membrum _b setjmp vocat ->
 *   fixum_census_rota_b    radix 'dorsum: aedificatum interpretis
 *                          solius'
 *
 *   fixum_census_catena    recusata quia hospes recusata -> radix
 *                          vocatae (vocatum absens), non textus dorsi
 *
 * V compilatae ex XI. */

#include "latina.h"
#include <setjmp.h>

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
fixum_census_gyrus_a (
    s32 numerus);

s32
fixum_census_gyrus_b (
    s32 numerus);

s32
fixum_census_rota_a (
    s32 numerus);

s32
fixum_census_rota_b (
    s32 numerus);

s32
fixum_census_catena (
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

s32
fixum_census_gyrus_a (
    s32 numerus)
{
    si (numerus <= ZEPHYRUM)
    {
        redde I;
    }
    redde fixum_census_gyrus_b(numerus - I);
}

s32
fixum_census_gyrus_b (
    s32 numerus)
{
    si (numerus <= ZEPHYRUM)
    {
        redde census_hospes_absens(numerus);
    }
    redde fixum_census_gyrus_a(numerus - I);
}

s32
fixum_census_rota_a (
    s32 numerus)
{
    si (numerus <= ZEPHYRUM)
    {
        redde I;
    }
    redde fixum_census_rota_b(numerus - I);
}

s32
fixum_census_rota_b (
    s32 numerus)
{
    jmp_buf sedes;

    si (setjmp(sedes) != ZEPHYRUM)
    {
        redde -I;
    }
    redde fixum_census_rota_a(numerus - I);
}

s32
fixum_census_catena (
    s32 numerus)
{
    redde fixum_census_hospes(numerus) + I;
}
