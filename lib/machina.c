/*
 * machina.c - Identitas machinae: pars PORTABILIS (vide machina.h)
 *
 * Nucleus purus (fons -> XVI litterae hex) et identitas persistens in
 * plagula. Fons platformae et nota in variantibus sunt
 * (machina_posix.c, machina_windows.c), per conventionem aedilis.
 */

#include "machina.h"
#include "sigillum.h"
#include "filum.h"
#include "moneta.h"

#include <stdio.h>
#include <string.h>


/* ============================================================
 * Nucleus purus
 * ============================================================ */

chorda
machina_identitas_ex_fonte (
    constans chorda  fons,
            Piscina* piscina)
{
     Sigillum sigillum;
    character hex[SIGILLUM_HEX_MENSURA];
       chorda vacua;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;

    si (   piscina      == NIHIL || fons.datum == NIHIL
        || fons.mensura == ZEPHYRUM)
    {
        redde vacua;
    }

    sigillum = sigillum_computare(fons.datum,
        (memoriae_index)fons.mensura);
    sigillum_hex(&sigillum, hex);

    /* Truncatio: LXIV litterae in tabulis legi non possunt, XVI
     * possunt, et LXIV bita machinis paucis abunde sufficiunt */
    hex[MACHINA_IDENTITAS_LONGITUDO] = '\0';

    redde chorda_ex_literis(hex, piscina);
}


/* ============================================================
 * Identitas persistens (fons ubi systema nullum praebet)
 * ============================================================ */

/* Plagulam novam sub sera scribere: XVI octeti fortuiti ut XXXII
 * litterae hex, in 'via.novum' modo 0600, deinde renominatio - lector
 * numquam plagulam semiscriptam videt. FALSUM si fortuita absunt aut
 * scriptura deficit (nihil in 'via' relinquitur). */
interior b32
_plagulam_identitatis_scribere (
    constans character* via,
    constans character* via_nova)
{
    constans character* digiti = "0123456789abcdef";
                    i8  octeti[XVI];
             character  hex[XXXIII];
                chorda  contentum;
                   i32  i;

    si (!moneta_octeti_fortuiti(octeti, (i32)XVI))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < (i32)XVI; i++)
    {
        hex[i * II]      = digiti[(octeti[i] >> IV) & 0xF];
        hex[i * II + I]  = digiti[octeti[i] & 0xF];
    }
    hex[XXXII] = '\0';
    /* firmiter (write + fsync) ANTE renominationem: alioquin post
     * defectum potentiae plagula vacua sub nomine vero manere potest
     * (allocatio dilata ext4/f2fs), quae ut 'curta' in aeternum
     * recusaretur (recensio 2026-10-23). Reliquiae .novum prius
     * deletae, quia firmiter APPENDIT. */
    contentum.datum    = (i8*)hex;
    contentum.mensura  = (i32)XXXII;
    (vacuum)filum_delere(via_nova);
    si (   !filum_appendere_firmiter(via_nova, contentum)
        || !filum_modum_ponere(via_nova, 0600)
        || !filum_movere(via_nova, via))
    {
        (vacuum)filum_delere(via_nova);
        redde FALSUM;
    }
    redde VERUM;
}

chorda
machina_identitas_ex_plagula (
    constans character* via,
               Piscina* piscina)
{
        chorda  vacua;
        chorda  contentum;
     character  via_serae[DXII];
     character  via_nova[DXII];
     FilumSera* sera;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    si (via == NIHIL || piscina == NIHIL || strlen(via) + VII > DXII)
    {
        redde vacua;
    }
    sprintf(via_serae, "%s.sera", via);
    sprintf(via_nova, "%s.novum", via);

    /* sera per totam seriem EXISTIT -> SCRIBERE -> LEGERE: duo
     * processus simul incipientes identitatem unam vident */
    sera = filum_seram_capere(via_serae, (i32)MM, piscina);
    si (sera == NIHIL)
    {
        redde vacua;
    }
    si (   !filum_existit(via) && !_plagulam_identitatis_scribere(via,
            via_nova))
    {
        filum_seram_liberare(sera);
        redde vacua;
    }
    contentum = filum_legere_totum(via, piscina);
    filum_seram_liberare(sera);

    /* curta: recusatio, numquam rescriptio (RECUSAT supra) */
    si (contentum.mensura < (i32)XVI)
    {
        redde vacua;
    }
    redde machina_identitas_ex_fonte(contentum, piscina);
}
