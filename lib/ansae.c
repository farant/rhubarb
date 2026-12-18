/* ansae.c - vide include/ansae.h
 *
 * Ansa = generatio << XVI | index. Catena liberorum per 'proximus':
 * locus solutus in CAUDAM non it sed in caput, ergo mox iterum datur
 * - generatio eum a priore distinguit. Generatio post 65535 ad I
 * redit: ansa vetus post tot cyclos eiusdem loci falso valere
 * posset, quod accipimus.
 */
#include "ansae.h"
#include <string.h>

#define BITI_INDICIS      XVI
#define LARVA_INDICIS     0xFFFFu
#define GENERATIO_MAXIMA  0xFFFFu

b32
ansae_initiare (
      Ansae* ansae,
    Piscina* piscina,
        i32  capacitas)
{
    i32 k;

    si (!ansae)
    {
        redde FALSUM;
    }
    memset(ansae, ZEPHYRUM, magnitudo(*ansae));
    ansae->liber = -1;
    si (   !piscina || capacitas == ZEPHYRUM
        || capacitas > ANSAE_CAPACITAS_MAXIMA)
    {
        redde FALSUM;
    }
    ansae->loci = (AnsaeLocus*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)capacitas * magnitudo(AnsaeLocus), VIII);
    si (!ansae->loci)
    {
        redde FALSUM;
    }
    memset(ansae->loci, ZEPHYRUM,
        (memoriae_index)capacitas * magnitudo(AnsaeLocus));
    per (k = ZEPHYRUM; k < capacitas; k++)
    {
        ansae->loci[k].generatio  = I;
        ansae->loci[k].proximus   = k + I < capacitas
            ? (s32)(k + I) : -1;
    }
    ansae->capacitas  = capacitas;
    ansae->liber      = ZEPHYRUM;
    redde VERUM;
}

i32
ansae_capere (
                 Ansae* ansae,
    constans character* titulus)
{
    AnsaeLocus* locus;
           i32  index;
           i32  longitudo;

    si (!ansae || !ansae->loci || ansae->liber < 0)
    {
        redde ZEPHYRUM;
    }
    si (!titulus)
    {
        titulus = "(sine titulo)";
    }
    index         = (i32)ansae->liber;
    locus         = &ansae->loci[index];
    ansae->liber  = locus->proximus;
    longitudo     = (i32)strlen(titulus);
    si (longitudo > ANSAE_TITULUS_MAXIMUS - I)
    {
        longitudo = ANSAE_TITULUS_MAXIMUS - I;
    }
    memcpy(locus->titulus, titulus, longitudo);
    locus->titulus[longitudo]  = '\0';
    locus->vivus               = VERUM;
    locus->proximus            = -1;
    ansae->vivae++;
    redde (locus->generatio << BITI_INDICIS) | index;
}

s32
ansae_index (
    constans Ansae* ansae,
               i32  ansa)
{
    i32 index = ansa & LARVA_INDICIS;

    si (   !ansae || !ansae->loci || ansa == ZEPHYRUM
        || index                        >= ansae->capacitas
        || !ansae->loci[index].vivus
        || ansae->loci[index].generatio != (ansa >> BITI_INDICIS))
    {
        redde -1;
    }
    redde (s32)index;
}

b32
ansae_solvere (
    Ansae* ansae,
      i32  ansa)
{
    AnsaeLocus* locus;
           s32  index = ansae_index(ansae, ansa);

    si (index < 0)
    {
        redde FALSUM;
    }
    locus         = &ansae->loci[index];
    locus->vivus  = FALSUM;
    locus->generatio  = locus->generatio >= GENERATIO_MAXIMA
        ? I : locus->generatio + I;
    locus->proximus  = ansae->liber;
    ansae->liber     = index;
    ansae->vivae--;
    redde VERUM;
}

i32
ansae_vivae (
    constans Ansae* ansae)
{
    redde ansae ? ansae->vivae : ZEPHYRUM;
}

i32
ansae_viva (
    constans Ansae* ansae,
               i32  numerus)
{
    i32 k;

    si (!ansae || !ansae->loci)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < ansae->capacitas; k++)
    {
        si (!ansae->loci[k].vivus)
        {
            perge;
        }
        si (numerus == ZEPHYRUM)
        {
            redde (ansae->loci[k].generatio << BITI_INDICIS) | k;
        }
        numerus--;
    }
    redde ZEPHYRUM;
}

constans character*
ansae_titulus (
    constans Ansae* ansae,
               i32  ansa)
{
    s32 index = ansae_index(ansae, ansa);

    redde index < 0 ? "" : ansae->loci[index].titulus;
}
