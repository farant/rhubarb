/*
 * rogationes.h - ROGATIONES LUDI CURRENTIS: verba, quibus ludus per
 * portum localem (auscultator.h) respondet
 *
 * Ludus verba sua in indice dat, et iussa si vult; bibliotheca
 * lineam distribuit, tabulam communem ipsa legit
 * (constitutio_rogatio.h), verbo ignoto indicem verborum reddit.
 * ORDO: iussa, verba ludi, tabula communis.
 *
 * ANSA: ludus semel per quadrum rogationes_curare vocat, quod numquam
 * exspectat. Portus ipse in 127.0.0.1 tantum auscultat.
 *
 * USUS:
 *   hic constans RogatioVerbum VERBA[] = {
 *       { "status", FALSUM, "status", _statum_respondere } };
 *   forma.verba    = VERBA;
 *   forma.verborum = I;
 *   forma.tabula   = tabula;
 *   forma.datum    = &ludus;
 *   rogationes_aperire(&r, &forma, "build/ludus.portus");
 *   quoque quadro: rogationes_curare(&r);
 *   rogationes_claudere(&r);
 */

#ifndef ROGATIONES_H
#define ROGATIONES_H

/* <aedilis corpus="lib/rogationes.c"/> */

#include "latina.h"
#include "auscultator.h"
#include "constitutio.h"

/* capacitas responsi, cum fine: tabula ambulatoris tota (verbum
 * "valores") cum numeris pugnae 4096 characteres excedit */
#define ROGATIONES_RESPONSUM  16384

/* responsum in @responsum scribit (iam vacuum est). @argumentum: quod
 * post verbum et spatium sequitur, "" si verbum argumentum non habet */
nomen vacuum (*RogatioResponsor)(
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas);

/* linea tota. FALSUM: aliena est, responsum non tactum */
nomen b32 (*RogatioIussum)(
                vacuum* datum,
    constans character* linea,
             character* responsum,
                   i32  capacitas);

nomen structura {
    constans character* verbum;       /* "imago" */
                   b32  argumentum;   /* VERUM: "imago X"; aliter
                                       * verbum solum */
    constans character* forma;        /* pro auxilio: "imago NOMEN" */
      RogatioResponsor  responsor;
} RogatioVerbum;

/* textus et index vivere debent dum rogationes apertae sunt */
nomen structura {
    constans RogatioVerbum* verba;
                       i32  verborum;
             RogatioIussum  iussum;     /* NIHIL: nulla iussa */
        constans character* iussa;      /* auxilii linea ultima */
               Constitutio* tabula;     /* NIHIL: nulla */
                    vacuum* datum;      /* responsoribus et iussis */
} RogationesForma;

nomen structura {
    RogationesForma  forma;
        Auscultator* auscultator;       /* NIHIL: portus clausus */
} Rogationes;

/* Portum aperire et numerum eius in @via scribere. Redde: ZEPHYRUM,
 * aut pid processus qui @via iam tenet (tunc clausus manet et prior
 * suas servat). Portus qui aperiri nequit quoque clausus manet:
 * ludus sine eo currit. */
s32
rogationes_aperire (
                  Rogationes* r,
    constans RogationesForma* forma,
          constans character* via);

/* semel per quadrum: si linea adest, respondet. Clausus: nihil */
vacuum
rogationes_curare (
    Rogationes* r);

vacuum
rogationes_claudere (
    Rogationes* r);

/* distributio sola, sine portu. @capacitas saltem
 * ROGATIONES_RESPONSUM */
vacuum
rogationes_respondere (
    constans RogationesForma* forma,
          constans character* linea,
                   character* responsum,
                         i32  capacitas);

#endif /* ROGATIONES_H */
