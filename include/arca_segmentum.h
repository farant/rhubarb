/* arca_segmentum.h - TEXTUS PLANUS segmenti arcae (arca-spec II.6;
 * arca-plan-2 T1): acta N..M voluminis unius et index massarum quae
 * cum eis advenerunt. Purum: nec volumen nec situlam tangit.
 *
 * Lineae JSON, clavibus ORDINE FIXO, numeris omnibus ut chordis
 * decimalibus, '\n' post quamque lineam:
 *
 *   {"arca":"segmentum","forma":"1","replica":R,"incarnatio":I,
 *    "k":k,"ab":N,"ad":M,"massae_ab":B0,"massae_ad":B}      (linea una)
 *   {"seq":..,"momentum":..,"genus":..,"datum":..,"hora":..,
 *    "machina":..,"replica":..,"basis_hora":..,"basis_machina":..,
 *    "basis_replica":..,"seq_originis":..}             (una per actum)
 *   {"massae":[{"sigillum":hex,"mensura":n},...]}        (linea ultima)
 *
 * TERMINI: acta seq ab..ad INCLUSIVE tenet (ad = ab - 1: nulla acta);
 * massae ordinis > massae_ab usque ad massae_ad INCLUSIVE (ordo =
 * rowid tabulae massarum). Actum sine basi: basis_hora "0", ceterae
 * vacuae.
 *
 * CHORDAE: lex evasionis UNA - '"' ut \", '\' ut \\, octeti infra
 * 0x20 et 0x7f ut \u00xx (hex minusculum); ceteri octeti (etiam
 * >= 0x80, etiam UTF-8 non validum) ipsi. Lector alias evasiones
 * RECUSAT - eadem acta eundem textum dant, octetim.
 * NUMERI: decimales sine signo, sine zephyro praevio ("0" ipsum
 * licet).
 *
 * Lector STRICTUS: claves exactae ordine exacto, forma "1", acta seq
 * ab ad ad singillatim crescente, linea massarum ultima, nihil post
 * eam. */
#ifndef ARCA_SEGMENTUM_H
#define ARCA_SEGMENTUM_H

/* <aedilis corpus="lib/arca_segmentum.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "xar.h"
#include "volumen.h"

#define ARCA_SEGMENTI_ACTA_MAXIMA    10000
#define ARCA_SEGMENTI_OCTETI_MAXIMI  (VIII * MXXIV * MXXIV)

nomen structura {
    chorda replica;        /* voluminis sigillati */
    chorda incarnatio;
       i32 k;              /* numerus segmenti, ab I */
       s64 ab;             /* seq actus primi */
       s64 ad;             /* seq actus ultimi (ab - 1: nulla) */
       s64 massae_ab;      /* ordo massae ante primam (exclusivus) */
       s64 massae_ad;      /* ordo massae ultimae */
} ArcaSegmentiCaput;

nomen structura {
    chorda sigillum;       /* LXIV hex minuscula */
       i64 mensura;        /* octeti contenti */
} ArcaMassaNota;

/* textus segmenti. acta: Xar de VolumenActum (seq ab..ad ordine);
 * massae: Xar de ArcaMassaNota (ordine tabulae); utrumque NIHIL =
 * vacuum. Vacua si caput et acta non congruunt aut sigillum malum. */
chorda
arca_segmentum_scribere (
    constans ArcaSegmentiCaput* caput,
                  constans Xar* acta,
                  constans Xar* massae,
                       Piscina* piscina);

/* lectio stricta. FALSUM = recusatum (exitus indefiniti). Chordae
 * exituum in piscina vivunt. acta et massae numquam NIHIL in
 * successu (Xar vacuum si nulla). */
b32
arca_segmentum_legere (
               chorda   textus,
    ArcaSegmentiCaput*  caput,
                  Xar** acta,
                  Xar** massae,
              Piscina*  piscina);

/* octeti quos linea huius actus in textu occupabit ('\n' inclusa) -
 * sigillator eo fines segmenti (ARCA_SEGMENTI_OCTETI_MAXIMI)
 * metitur sine scriptura */
i32
arca_segmentum_actum_metiri (
    constans VolumenActum* actum);

#endif /* ARCA_SEGMENTUM_H */
