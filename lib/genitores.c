/* genitores.c - index genitorum ludi: vide genitores.h */
#include "genitores.h"
#include <string.h>

vacuum
genitores_initiare (
    Genitores* index)
{
    si (index)
    {
        memset(index, ZEPHYRUM, magnitudo(*index));
    }
}

b32
genitores_addere (
           Genitores* index,
    constans Genitor* genitor)
{
    si (   !index || !genitor || !genitor->titulus
        || index->numerus >= GENITORES_MAXIMI
        || genitores_invenire(index, genitor->titulus))
    {
        redde FALSUM;
    }
    index->genitores[index->numerus++] = genitor;
    redde VERUM;
}

i32
genitores_numerus (
    constans Genitores* index)
{
    redde index ? index->numerus : ZEPHYRUM;
}

constans Genitor*
genitores_obtinere (
    constans Genitores* index,
                   i32  locus)
{
    redde index && locus < index->numerus
        ? index->genitores[locus] : NIHIL;
}

constans Genitor*
genitores_invenire (
    constans Genitores* index,
    constans character* titulus)
{
    i32 k;

    si (!index || !titulus)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < index->numerus; k++)
    {
        si (strcmp(index->genitores[k]->titulus, titulus) == ZEPHYRUM)
        {
            redde index->genitores[k];
        }
    }
    redde NIHIL;
}
