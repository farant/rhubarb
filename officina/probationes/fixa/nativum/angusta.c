/* angusta.c - fixum lanceatorum (probatio_officina_lanceatores,
 * 'interpretare -nativum'): comparationes et incrementa super typos
 * VIII et XVI bitorum, ut C ea scribit. Ante M5b II.7 dorsum functionem
 * recusabat ("operatio aequalis nondum nativa"); nunc compilatur et
 * idem reddit ac interpretata.
 *
 * Fructus = signa bitorum condicionum quae tenent.
 *
 * Usus: interpretare -fons <haec plagula> -nativum fixum_angusta 255 */

#include "latina.h"

s32
fixum_angusta (
    s32 semen);

s32
fixum_angusta (
    s32 semen)
{
     s8 parvus             = (s8)semen;
     i8 octetus            = (i8)semen;
    s16 curtus             = (s16)(semen * CCLVII);
    i16 insignatus_curtus  = (i16)(semen * CCLVII);
    s32 summa              = ZEPHYRUM;

    si (parvus == -I)
    {
        summa += I;
    }
    si (parvus < ZEPHYRUM)
    {
        summa += II;
    }
    si (octetus > CC)
    {
        summa += IV;
    }
    octetus++;
    si (octetus == ZEPHYRUM)
    {
        summa += VIII;
    }
    parvus--;
    si (parvus == -II)
    {
        summa += XVI;
    }
    si (curtus < ZEPHYRUM)
    {
        summa += XXXII;
    }
    si (insignatus_curtus >= curtus)
    {
        summa += LXIV;
    }
    si (!octetus)
    {
        summa += CXXVIII;
    }
    curtus++;
    si (curtus == ZEPHYRUM)
    {
        summa += CCLVI;
    }
    redde summa;
}
