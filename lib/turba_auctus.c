/* turba_auctus.c - vide turba_auctus.h */

#include "turba_auctus.h"
#include "arcus.h"
#include "artes.h"
#include "iactus.h"
#include "ictus.h"
#include <string.h>

#define CANDIDATI  (TURBA_AUCTUS_NODORUM * ARTES_NODI + TURBA_AUCTUUM)

nomen structura {
    constans character* titulus;
    constans character* descriptio;
                   i32  summa;       /* quotiens eligi possit */
} VirisForma;

/* index: genus - TURBA_AUCTUS_NODORUM */
hic_manens constans VirisForma VIRES[] = {
    { "Magnet", "lights fly to you from further away", V },
    { "Quick feet", "you run faster", IV },
    { "Heart", "two hearts come back", M },
    { "Shockwave", "every full bar blasts the crowd around you", IV },
    { "Chain reaction", "fallen monsters may blow up", V }
};

nomen structura {
    TurbaAuctus auctus;
            i32 pondus;
} Candidatus;

interior constans VirisForma*
_viris_forma (
    TurbaAuctusGenus genus)
{
    redde &VIRES[(i32)genus - (i32)TURBA_AUCTUS_NODORUM];
}

vacuum
turba_aucta_incipere (
    TurbaAucta* t)
{
    memset(t, ZEPHYRUM, magnitudo(*t));
}

/* nodi primi ordinis semper; superior cum inferior habetur */
interior i32
_nodos_colligere (
    constans TurbaAucta* t,
           constans i32* habiti,
                    i32  telum,
             Candidatus* candidati)
{
    i32 numerus = ZEPHYRUM;
    i32 genus;
    i32 nodus;

    per (genus = ZEPHYRUM; genus < (i32)TURBA_AUCTUS_NODORUM; genus++)
    {
        i32 omnes   = habiti[genus] | t->modi[genus];
        b32 in_manu = genus == (i32)TURBA_AUCTUS_ICTUS
            || genus == telum;

        per (nodus = ZEPHYRUM; nodus < ARTES_NODI; nodus++)
        {
            b32 sequitur = nodus >= IACTUS_RAMI && (omnes
                & IACTUS_VEXILLUM(nodus - IACTUS_RAMI)) != ZEPHYRUM;

            si (   (omnes & IACTUS_VEXILLUM(nodus)) != ZEPHYRUM
                || (nodus >= IACTUS_RAMI && !sequitur))
            {
                perge;
            }
            candidati[numerus].auctus.genus  = (TurbaAuctusGenus)genus;
            candidati[numerus].auctus.nodus  = nodus;
            candidati[numerus].pondus        = (sequitur ? VI : II)
                * (in_manu ? III : I);
            numerus++;
        }
    }
    redde numerus;
}

interior i32
_vires_colligere (
    constans TurbaAucta* t,
                    b32  laesus,
             Candidatus* candidati)
{
    i32 numerus = ZEPHYRUM;
    i32 genus;

    per (genus = (i32)TURBA_AUCTUS_NODORUM; genus < (i32)TURBA_AUCTUUM;
        genus++)
    {
        si (   t->gradus[genus] >= _viris_forma((TurbaAuctusGenus)genus)
                ->summa
            || (genus == (i32)TURBA_AUCTUS_COR && !laesus))
        {
            perge;
        }
        candidati[numerus].auctus.genus  = (TurbaAuctusGenus)genus;
        candidati[numerus].auctus.nodus  = ZEPHYRUM;
        candidati[numerus].pondus        = XII;
        numerus++;
    }
    redde numerus;
}

/* unus secundum pondera; tollitur ne iterum offeratur */
interior b32
_trahere (
     Candidatus* candidati,
            i32  numerus,
           Sors* sors,
    TurbaAuctus* electus)
{
    i32 summa = ZEPHYRUM;
    i32 locus;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        summa += candidati[k].pondus;
    }
    si (summa == ZEPHYRUM)
    {
        redde FALSUM;
    }
    locus = sors_intra(sors, summa);
    per (k = ZEPHYRUM; locus >= candidati[k].pondus; k++)
    {
        locus -= candidati[k].pondus;
    }
    *electus             = candidati[k].auctus;
    candidati[k].pondus  = ZEPHYRUM;
    redde VERUM;
}

i32
turba_auctus_offerre (
    constans TurbaAucta* t,
           constans i32* habiti,
                    i32  telum,
                    b32  laesus,
                   Sors* sors,
            TurbaAuctus* oblati)
{
    Candidatus candidati[CANDIDATI];
           i32 nodorum = _nodos_colligere(t, habiti, telum, candidati);
           i32 omnium  = nodorum + _vires_colligere(t, laesus,
               candidati + nodorum);
           i32 numerus = ZEPHYRUM;

    si (_trahere(candidati, nodorum, sors, &oblati[numerus]))
    {
        numerus++;
    }
    dum (   numerus < TURBA_AUCTUS_OBLATI
         && _trahere(candidati, omnium, sors, &oblati[numerus]))
    {
        numerus++;
    }
    redde numerus;
}

vacuum
turba_auctum_sumere (
              TurbaAucta* t,
    constans TurbaAuctus* a)
{
    si (a->genus < TURBA_AUCTUS_NODORUM)
    {
        t->modi[a->genus] |= IACTUS_VEXILLUM(a->nodus);
    }
    t->gradus[a->genus]++;
}

constans character*
turba_auctus_titulus (
    constans TurbaAuctus* a)
{
    si (a->genus == TURBA_AUCTUS_GLANS)
    {
        redde iactus_modi_titulus((IactusModus)a->nodus);
    }
    si (a->genus == TURBA_AUCTUS_ARCUS)
    {
        redde arcus_modi_titulus((ArcusModus)a->nodus);
    }
    si (a->genus == TURBA_AUCTUS_ICTUS)
    {
        redde ictus_modi_titulus((IctusModus)a->nodus);
    }
    redde _viris_forma(a->genus)->titulus;
}

constans character*
turba_auctus_descriptio (
    constans TurbaAuctus* a)
{
    constans character* textus;
    constans character* finis;

    si (a->genus >= TURBA_AUCTUS_NODORUM)
    {
        redde _viris_forma(a->genus)->descriptio;
    }
    textus = a->genus == TURBA_AUCTUS_GLANS
        ? iactus_modi_descriptio((IactusModus)a->nodus)
        : a->genus == TURBA_AUCTUS_ARCUS
        ? arcus_modi_descriptio((ArcusModus)a->nodus)
        : ictus_modi_descriptio((IctusModus)a->nodus);
    /* "Split: three acorns at once" */
    finis = strstr(textus, ": ");
    redde finis ? finis + II : textus;
}

constans character*
turba_auctus_origo (
    constans TurbaAuctus* a)
{
    hic_manens constans character* constans ORIGINES[] = {
        "Acorn", "Bow", "Strike"
    };

    redde a->genus < TURBA_AUCTUS_NODORUM ? ORIGINES[a->genus]
        : "This floor";
}
