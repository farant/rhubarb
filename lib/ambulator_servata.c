/* ambulator_servata.c - vide ambulator_servata.h */

#include "ambulator_servata.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

#define NOMINIS_MENSURA  XXXII     /* "persona-32.volumen", ".prior-1" */

/* loculus @k (0: prima ipsa) */
interior vacuum
_viam_facere (
    constans character* prima,
                   i32  k,
             character  via[AMBULATOR_SERVATORUM_VIA])
{
    i32 finis = (i32)strlen(prima);

    strcpy(via, prima);
    si (k == ZEPHYRUM)
    {
        redde;
    }
    dum (   finis > ZEPHYRUM && prima[finis - I] != '/'
         && prima[finis - I] != '\\')
    {
        finis--;
    }
    sprintf(via + finis, "persona-%u.volumen", (insignatus integer)(k
        + I));
}

b32
ambulator_servata_legere (
      AmbulatorServata* s,
    constans character* prima)
{
    character basis[AMBULATOR_SERVATORUM_VIA];
          s64 tempus = ZEPHYRUM;
          i32 k;

    basis[ZEPHYRUM] = '\0';
    si (strlen(prima) + NOMINIS_MENSURA < LUDUS_SERVATUS_VIA_MAXIMA)
    {
        strcpy(basis, prima);
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    si (!basis[ZEPHYRUM])
    {
        redde FALSUM;
    }
    strcpy(s->prima, basis);
    s->novissimum = AMBULATOR_SERVATA_MAXIMA;
    per (k = ZEPHYRUM; k < AMBULATOR_SERVATA_MAXIMA; k++)
    {
        AmbulatorServatum* q = &s->servata[s->numerus];

        _viam_facere(basis, k, q->via);
        possessiones_inspicere(q->via, &q->visum);
        si (q->visum.status == LUDUS_SERVATUS_VACUUS)
        {
            si (!s->libera[ZEPHYRUM])
            {
                strcpy(s->libera, q->via);
            }
            perge;
        }
        si (   q->visum.status == LUDUS_SERVATUS_BONUS
            && (s->novissimum == AMBULATOR_SERVATA_MAXIMA
            || q->visum.tempus > tempus))
        {
            s->novissimum  = s->numerus;
            tempus         = q->visum.tempus;
        }
        s->numerus++;
    }
    si (s->novissimum == AMBULATOR_SERVATA_MAXIMA)
    {
        s->novissimum = s->numerus;
    }
    redde VERUM;
}

i32
ambulator_servatum_invenire (
    constans AmbulatorServata* s,
           constans character* via)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        si (strcmp(s->servata[k].via, via) == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde s->numerus;
}

b32
ambulator_servatum_seponere (
    AmbulatorServata* s,
                 i32  index,
             Piscina* piscina)
{
    PossessionesConspectus nunc;
                       b32 factum;

    si (index >= s->numerus)
    {
        redde FALSUM;
    }
    /* fortasse interim ab alio ludo aperta est */
    possessiones_inspicere(s->servata[index].via, &nunc);
    factum = nunc.status != LUDUS_SERVATUS_OCCUPATUS
        && ludus_servatus_seponere(s->servata[index].via, piscina,
        NIHIL);
    (vacuum)ambulator_servata_legere(s, s->prima);
    redde factum;
}

b32
ambulator_servata_prima_seposita (
    constans character* prima)
{
    character via[AMBULATOR_SERVATORUM_VIA];

    si (   strlen(prima) + NOMINIS_MENSURA >= AMBULATOR_SERVATORUM_VIA
        || filum_existit(prima))
    {
        redde FALSUM;
    }
    /* transitus: translatio ipsa interrupta est, iterum temptetur */
    sprintf(via, "%s.transitus", prima);
    si (filum_existit(via))
    {
        redde FALSUM;
    }
    sprintf(via, "%s.prior-1", prima);
    redde filum_existit(via);
}
