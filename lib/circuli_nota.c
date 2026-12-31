/* circuli_nota.c - vide circuli_nota.h */

#include "circuli_nota.h"

#include <stdio.h>
#include <string.h>

#define VERSIO           I
#define PUNCTA_MAXIMA    999999999

b32
circuli_notam_legere (
    CirculiNota* nota,
         chorda  linea)
{
    character textus[CIRCULI_NOTAE_LITTERAE];
      integer versio;
      integer puncta;
      integer catena;

    nota->puncta = ZEPHYRUM;
    nota->catena = ZEPHYRUM;
    si (   linea.mensura == ZEPHYRUM
        || linea.mensura >= CIRCULI_NOTAE_LITTERAE)
    {
        redde FALSUM;
    }
    memcpy(textus, linea.datum, (size_t)linea.mensura);
    textus[linea.mensura] = '\0';
    si (   sscanf(textus, "%d %d %d", &versio, &puncta, &catena) != III
        || versio != VERSIO || puncta < ZEPHYRUM
        || puncta > PUNCTA_MAXIMA || catena < ZEPHYRUM
        || catena > PUNCTA_MAXIMA)
    {
        redde FALSUM;
    }
    nota->puncta = (s32)puncta;
    nota->catena = (s32)catena;
    redde VERUM;
}

vacuum
circuli_notam_scribere (
    constans CirculiNota* nota,
               character  linea[CIRCULI_NOTAE_LITTERAE])
{
    si (nota->puncta <= ZEPHYRUM && nota->catena <= ZEPHYRUM)
    {
        linea[ZEPHYRUM] = '\0';
        redde;
    }
    sprintf(linea, "%d %d %d", VERSIO, (integer)nota->puncta,
        (integer)nota->catena);
}
