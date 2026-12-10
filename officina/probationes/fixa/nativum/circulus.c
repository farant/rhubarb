/* circulus.c - fixum lanceatorum (probatio_officina_lanceatores,
 * 'interpretare -nativum'): functiones quae se invicem vocant. Ante
 * M5b II.8 dorsum eas recusabat ("vocat $x interpretatum" - quaeque
 * alteram in opere inveniebat); nunc ut GREX compilantur: membra omnia
 * aut nullum.
 *
 *   fixum_circulus_par / _impar     circulus duorum
 *   fixum_gyrus_a / _b / _c         circulus trium
 *   fixum_vitiosus_a / _b / _c      circulus trium cuius membrum _c
 *                                   setjmp vocat (dorsum id recusat):
 *                                   grex totus interpretatus manet
 *
 * Usus: interpretare -fons <haec plagula> -nativum
 *           fixum_circulus_par 10 */

#include "latina.h"
#include <setjmp.h>

s32
fixum_circulus_par (
    s32 numerus);

s32
fixum_circulus_impar (
    s32 numerus);

s32
fixum_gyrus_a (
    s32 numerus);

s32
fixum_gyrus_b (
    s32 numerus);

s32
fixum_gyrus_c (
    s32 numerus);

s32
fixum_vitiosus_a (
    s32 numerus);

s32
fixum_vitiosus_b (
    s32 numerus);

s32
fixum_vitiosus_c (
    s32 numerus);

s32
fixum_circulus_par (
    s32 numerus)
{
    si (numerus <= ZEPHYRUM)
    {
        redde VERUM;
    }
    redde fixum_circulus_impar(numerus - I);
}

s32
fixum_circulus_impar (
    s32 numerus)
{
    si (numerus <= ZEPHYRUM)
    {
        redde FALSUM;
    }
    redde fixum_circulus_par(numerus - I);
}

s32
fixum_gyrus_a (
    s32 numerus)
{
    si (numerus <= ZEPHYRUM)
    {
        redde XI;
    }
    redde fixum_gyrus_b(numerus - I);
}

s32
fixum_gyrus_b (
    s32 numerus)
{
    si (numerus <= ZEPHYRUM)
    {
        redde XXII;
    }
    redde fixum_gyrus_c(numerus - I);
}

s32
fixum_gyrus_c (
    s32 numerus)
{
    si (numerus <= ZEPHYRUM)
    {
        redde XXXIII;
    }
    redde fixum_gyrus_a(numerus - I);
}

s32
fixum_vitiosus_a (
    s32 numerus)
{
    si (numerus <= ZEPHYRUM)
    {
        redde XI;
    }
    redde fixum_vitiosus_b(numerus - I);
}

s32
fixum_vitiosus_b (
    s32 numerus)
{
    si (numerus <= ZEPHYRUM)
    {
        redde XXII;
    }
    redde fixum_vitiosus_c(numerus - I);
}

s32
fixum_vitiosus_c (
    s32 numerus)
{
    jmp_buf sedes;

    si (setjmp(sedes) != ZEPHYRUM)
    {
        redde -I;
    }
    si (numerus <= ZEPHYRUM)
    {
        redde XXXIII;
    }
    redde fixum_vitiosus_a(numerus - I);
}
