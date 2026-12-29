/*
 * auscultator.h - auscultator: portus localis rogationum pro programmate
 * quod quadra pingit (ambulator)
 *
 * Programma currens in 127.0.0.1 TANTUM auscultat (numquam in rete),
 * portu a systemate electo; numerum portus (linea I) et processus
 * (linea II) SEMEL in plagulam scribit.
 * Alius processus (instrumentum, Claudius per ssh) lineam unam mittit
 * et responsum textuale accipit; deinde connexio clauditur.
 *
 * SINE STAMINIBUS: vocans semel per quadrum auscultator_rogatum vocat,
 * quod numquam exspectat. Si linea adest, vocans respondet
 * (auscultator_respondere). Una rogatio simul tractatur.
 *
 * Bibliotheca verba rogationum NON novit: lineam tradit, responsum
 * mittit. Quid "locus" aut "status" significent, vocantis est.
 *
 * LIMITES: linea ad AUSCULTATOR_LINEA_MAXIMA - 1 litteras; responsum
 * breve esse debet (missio in filo principali fit; alveus socketi
 * localis responsa parva sine mora capit).
 */

#ifndef AUSCULTATOR_H
#define AUSCULTATOR_H

/* <aedilis corpus="lib/auscultator.c"/> */

#include "latina.h"

/* longitudo maxima lineae rogationis, cum fine */
#define AUSCULTATOR_LINEA_MAXIMA  DXII

/* quot vocationes auscultator_rogatum connexio tacens toleratur
 * antequam abicitur (ad LX quadra per secundam: circa V secundae) */
#define AUSCULTATOR_PATIENTIA     CCC

nomen structura Auscultator Auscultator;

/* Quis plagulam nunc tenet: pid processus qui VIVIT et cuius portus
 * respondet; ZEPHYRUM si nemo (plagula deest, vetus est, aut processus
 * eius ruit). Qui auscultatorem alterius non vult obruere ANTE
 * auscultator_creare rogat: creatio ipsa plagulam semper rescribit.
 * Duo simul incipientes ambo ZEPHYRUM videre possunt. Mora: usque ad
 * secundam, et in POSIX 'ps' semel vocatur. */
s32
auscultator_tenens (
    constans character* via_portus);

/* Auscultatorem creare: in 127.0.0.1 portu libero auscultat et numerum
 * portus in plagulam via_portus scribit (directorium creatur si
 * deest). NIHIL si portus aperiri aut plagula scribi non potest. */
Auscultator*
auscultator_creare (
    constans character* via_portus);

/* portus in quo auscultatur */
i32
auscultator_portus (
    constans Auscultator* auscultator);

/* Semel per quadrum: VERUM si linea rogationis integra adest; tunc in
 * 'linea' ponitur (sine fine lineae, NUL terminata; capacitas saltem
 * AUSCULTATOR_LINEA_MAXIMA) et vocans auscultator_respondere vocare
 * DEBET. Numquam exspectat. Connexio quae nimis diu tacet, quae
 * lineam nimis longam mittit, aut quae clauditur, abicitur. */
b32
auscultator_rogatum (
    Auscultator* auscultator,
      character* linea,
            i32  capacitas);

/* Responsum (literae C) rogationi ultimae mittere et connexionem
 * claudere. Sine rogatione pendente nihil facit. */
vacuum
auscultator_respondere (
            Auscultator* auscultator,
     constans character* responsum);

/* Auscultatorem claudere; plagula portus deletur si adhuc portum
 * HUIUS auscultatoris tenet (alius processus eam rescribere potuit) */
vacuum
auscultator_destruere (
    Auscultator* auscultator);

/* PARS ROGANTIS: portum ex plagula legere, lineam mittere, responsum
 * totum in 'responsum' (NUL terminatum) legere. Reddit numerum
 * litterarum responsi, aut -I si plagula deest, nemo auscultat,
 * responsum capacitatem excedit, aut mora (V secundae) transit. */
s32
auscultator_rogare (
    constans character* via_portus,
    constans character* linea,
             character* responsum,
                   i32  capacitas);

#endif /* AUSCULTATOR_H */
