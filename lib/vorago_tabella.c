/* vorago_tabella.c - vide vorago_tabella.h */

#include "vorago_tabella.h"
#include <stdio.h>
#include <string.h>

#define SPATIUM         8
#define CAPUT           30     /* sub titulo tabellae */
#define ALTISSIMA       60
#define COLUMNAE_CAMPORUM  III
#define ACTIONIS_ALTITUDO  40
#define ACTIONIS_Y         96
#define VICTORIAE_Y        134    /* in imo: acervus supra videtur */
#define MORUM_ALTITUDO     24     /* mores: ordo sub actionibus */
#define MORUM_Y            (ACTIONIS_Y + ACTIONIS_ALTITUDO + SPATIUM)
#define PAUSAE_LATITUDO    36
#define PAUSAE_ALTITUDO    24

vacuum
vorago_tempus_scribere (
          i32  gradus,
    character* textus)
{
    i32 decimae = gradus / VI;

    sprintf(textus, "%u:%02u.%u", decimae / DC, decimae % DC / X,
        decimae % X);
}

interior VoragoBulla*
_addere (
         VoragoTabella* t,
                   s32  x,
                   s32  y,
                   s32  latitudo,
                   s32  altitudo,
          VoragoIussum  iussum,
    constans character* textus)
{
    VoragoBulla* b = &t->bullae[t->numerus];

    t->numerus++;
    b->x         = x;
    b->y         = y;
    b->latitudo  = latitudo;
    b->altitudo  = altitudo;
    b->iussum    = iussum;
    sprintf(b->textus, "%.*s", (integer)(VORAGO_BULLAE_TEXTUS - I),
        textus);
    redde b;
}

/* latitudo unius ex @numero bullarum in ordine */
interior s32
_latitudo_bullae (
    i32 numerus)
{
    redde (VORAGO_TABELLAE_LATITUDO - SPATIUM * ((s32)numerus + 1))
        / (s32)numerus;
}

vacuum
vorago_tabellam_electionis (
                    VoragoTabella* t,
    constans character* constans* tituli,
                    constans i32* optima,
                             i32  numerus,
                             i32  campus)
{
    s32 latitudo = _latitudo_bullae(COLUMNAE_CAMPORUM);
    s32 altitudo;
    s32 ordines;
    i32 k;

    numerus = numerus < VORAGO_BULLAE_MAXIMAE ? numerus
        : VORAGO_BULLAE_MAXIMAE;
    memset(t, ZEPHYRUM, magnitudo(*t));
    ordines   = (s32)((numerus + COLUMNAE_CAMPORUM - I)
        / COLUMNAE_CAMPORUM);
    altitudo  = ordines > 0 ? (VORAGO_TABELLAE_ALTITUDO - CAPUT)
        / ordines - SPATIUM : 0;
    altitudo  = altitudo < ALTISSIMA ? altitudo : ALTISSIMA;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
                i32  ordo       = k / COLUMNAE_CAMPORUM;
                i32  in_ordine  = numerus - ordo * COLUMNAE_CAMPORUM;
                s32  margo;
        VoragoBulla* b;

        in_ordine  = in_ordine < COLUMNAE_CAMPORUM ? in_ordine
            : COLUMNAE_CAMPORUM;
        margo      = (VORAGO_TABELLAE_LATITUDO - (s32)in_ordine
            * (latitudo + SPATIUM) + SPATIUM) / 2;
        b = _addere(t, margo + (s32)(k % COLUMNAE_CAMPORUM)
            * (latitudo + SPATIUM), CAPUT + (s32)ordo
            * (altitudo + SPATIUM), latitudo, altitudo,
            VORAGO_IUSSUM_CAMPUS, tituli[k]);
        b->campus = k;
        si (optima[k] > ZEPHYRUM)
        {
            strcpy(b->nota, "Best ");
            vorago_tempus_scribere(optima[k], b->nota + V);
        }
        alioquin
        {
            strcpy(b->nota, "Not done yet");
        }
    }
    t->columnae  = COLUMNAE_CAMPORUM;
    t->cursor    = campus < numerus ? campus : ZEPHYRUM;
}

interior vacuum
_actiones_ponere (
                   VoragoTabella* t,
           constans VoragoIussum* iussa,
    constans character* constans* textus,
                             i32  numerus,
                             s32  y)
{
    s32 latitudo = _latitudo_bullae(III);
    s32 margo = (VORAGO_TABELLAE_LATITUDO - (s32)numerus
        * (latitudo + SPATIUM) + SPATIUM) / 2;
    i32 k;

    memset(t, ZEPHYRUM, magnitudo(*t));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        (vacuum)_addere(t, margo + (s32)k * (latitudo + SPATIUM),
            y, latitudo, ACTIONIS_ALTITUDO, iussa[k],
            textus[k]);
    }
    t->columnae = numerus < III ? numerus : III;
}

vacuum
vorago_tabellam_victoriae (
    VoragoTabella* t,
              b32  sequens)
{
    hic_manens constans VoragoIussum IUSSA[] = {
        VORAGO_IUSSUM_PROXIMUS, VORAGO_IUSSUM_ITERUM,
        VORAGO_IUSSUM_ELECTIO
    };
    hic_manens constans character* constans TEXTUS[] = {
        "Next level", "Play again", "All levels"
    };

    _actiones_ponere(t, sequens ? IUSSA : IUSSA + I,
        sequens ? TEXTUS : TEXTUS + I, sequens ? III : II,
        VICTORIAE_Y);
}

vacuum
vorago_tabellam_pausae (
    VoragoTabella* t,
              b32  umbra,
              i32  volumen)
{
    hic_manens constans VoragoIussum IUSSA[] = {
        VORAGO_IUSSUM_PERGE, VORAGO_IUSSUM_ITERUM, VORAGO_IUSSUM_ELECTIO
    };
    hic_manens constans character* constans TEXTUS[] = {
        "Go on", "Start again", "All levels"
    };
    hic_manens constans character* constans VOLUMINA[] = {
        "Sound: off", "Sound: low", "Sound: middle", "Sound: full"
    };

    _actiones_ponere(t, IUSSA, TEXTUS, III, ACTIONIS_Y);
    (vacuum)_addere(t, SPATIUM, MORUM_Y, _latitudo_bullae(III),
        MORUM_ALTITUDO, VORAGO_IUSSUM_UMBRA,
        umbra ? "Ghost: on" : "Ghost: off");
    (vacuum)_addere(t, SPATIUM + _latitudo_bullae(III) + SPATIUM,
        MORUM_Y, _latitudo_bullae(III), MORUM_ALTITUDO,
        VORAGO_IUSSUM_SONUS, VOLUMINA[volumen <= III ? volumen : III]);
}

vacuum
vorago_tabellam_reddendi (
    VoragoTabella* t)
{
    hic_manens constans VoragoIussum IUSSA[] = {
        VORAGO_IUSSUM_REDDE, VORAGO_IUSSUM_NEGA
    };
    hic_manens constans character* constans TEXTUS[] = {
        "Yes, open it", "No"
    };

    _actiones_ponere(t, IUSSA, TEXTUS, II, VICTORIAE_Y);
}

vacuum
vorago_tabellam_ludi (
    VoragoTabella* t)
{
    memset(t, ZEPHYRUM, magnitudo(*t));
    (vacuum)_addere(t, VORAGO_TABELLAE_LATITUDO - PAUSAE_LATITUDO - 4,
        4, PAUSAE_LATITUDO, PAUSAE_ALTITUDO, VORAGO_IUSSUM_PAUSA,
        "Pause");
    t->columnae  = I;
    t->cursor    = t->numerus;
}

vacuum
vorago_tabellam_movere (
    VoragoTabella* t,
              s32  dextrorsum,
              s32  deorsum)
{
    s32 columnae  = (s32)t->columnae;
    s32 cursor    = (s32)t->cursor;
    s32 numerus   = (s32)t->numerus;

    si (cursor >= numerus)
    {
        redde;
    }
    si (   dextrorsum > 0 && cursor + 1 < numerus
        && cursor % columnae < columnae - 1)
    {
        cursor++;
    }
    si (dextrorsum < 0 && cursor % columnae > 0)
    {
        cursor--;
    }
    si (   deorsum > 0
        && cursor / columnae < (numerus - 1) / columnae)
    {
        cursor += columnae;
        cursor = cursor < numerus ? cursor : numerus - 1;
    }
    si (deorsum < 0 && cursor >= columnae)
    {
        cursor -= columnae;
    }
    t->cursor = (i32)cursor;
}

i32
vorago_tabellae_sub (
    constans VoragoTabella* t,
                       s32  x,
                       s32  y)
{
    i32 k;

    per (k = ZEPHYRUM; k < t->numerus; k++)
    {
        constans VoragoBulla* b = &t->bullae[k];

        si (   x >= b->x && x < b->x + b->latitudo && y >= b->y
            && y < b->y + b->altitudo)
        {
            redde k;
        }
    }
    redde t->numerus;
}

vacuum
vorago_tabellam_premere (
    VoragoTabella* t,
              s32  x,
              s32  y)
{
    i32 k = vorago_tabellae_sub(t, x, y);

    t->pressa = k < t->numerus ? k + I : ZEPHYRUM;
    si (t->pressa && t->cursor < t->numerus)
    {
        t->cursor = k;
    }
}

constans VoragoBulla*
vorago_tabellam_solvere (
    VoragoTabella* t,
              s32  x,
              s32  y)
{
    i32 k      = vorago_tabellae_sub(t, x, y);
    b32 eadem  = t->pressa && t->pressa == k + I;

    t->pressa = ZEPHYRUM;
    redde eadem ? &t->bullae[k] : NIHIL;
}

constans VoragoBulla*
vorago_tabellae_electa (
    constans VoragoTabella* t)
{
    redde t->cursor < t->numerus ? &t->bullae[t->cursor] : NIHIL;
}
