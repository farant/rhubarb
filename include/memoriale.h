/* memoriale.h - MEMORIALE: cursus ludi scriptus, ut postea relegatur,
 * denuo agatur aut nova camera spectetur
 *
 * Commentarius (commentarius.h) dicit QUAMDIU quadrum duraverit;
 * memoriale dicit QUID in eo factum sit: claves, mus, moderamen ut a
 * machina venerunt (ante omnem interpretationem), tempus gradus
 * cuiusque, via personae et oculi, spatia, momenta, res circum.
 * Numerus quadri commentarii inscribitur: eadem linea temporis.
 *
 * DIRECTORIUM UNUM PER CURSUM:
 *   SEDES/memoriale-AAAAMMDD-HHMMSS-LUDUS-XXXX/
 *     acta.txt            textus, linea per rem (infra)
 *     servatum.volumen    exemplar servati ante cursum (aut nullum)
 *     signa.txt           signa hominis; VACUA donec signum ponitur.
 *                         Cursus signatus numquam sponte deletur
 *
 * LINEAE acta.txt (numeri integri soli; ordo linearum ordo rerum est):
 *   memoriale 1 LUDUS DIES       prima
 *   c TITULUS TEXTUS             caput aut res circum (mutatio sola)
 *   t N TITULUS                  titulus numeri N, semel
 *   g MS                         GRADUS: omnia post hanc lineam ad eum
 *                                pertinent; eventa ante eam ab eo
 *                                leguntur
 *   q GRADUS QUADRUM MS          semel per secundam: numerus gradus,
 *                                quadrum commentarii, ms ab initio
 *   e GENUS TEMPUS ...           eventus fenestrae
 *   m SEDES GENUS TEMPUS BULLAE SX SY DX DY TS TD   moderamen
 *   n N A B C ...                mensurae tituli N
 *   s N 1|0                      spatium aperitur, clauditur
 *   i N VALOR                    momentum
 *   o N K                        opus K-tum functionis N messum est
 *   f TEXTUS                     friatio status
 *   b TEXTUS                     signum hominis
 *   a NUMERUS                    lineae amissae (discus haesit)
 *   finis GRADUS MS              ultima; deest si ludus cecidit
 *
 * REGULAE:
 *   R1. Dominus solus vocat. In quadro memoria sola tangitur: discum
 *       operarius unus scribit (opifices.h), opus unum simul.
 *   R2. Nihil ludo redditur: memoriale status ludi non mutat.
 *   R3. Discus tardus aut plenus ludum non sistit: lineae amittuntur
 *       et numerantur.
 *   R4. NIHIL ubique toleratur: sine memoriali nihil fit.
 *
 * USUS:
 *   m = memoriale_creare(&optiones, piscina);
 *   memoriale_incipere(m, via_servati);      ANTE servatum apertum
 *   ... quoque gradu:
 *       memoriale_gradus(m, ms);
 *       memoriale_spatium(m, "in aere", in_aere);
 *       memoriale_curare(m);
 *   memoriale_finire(m);
 *   memoriale_destruere(m);
 */

#ifndef MEMORIALE_H
#define MEMORIALE_H

/* <aedilis corpus="lib/memoriale.c"/> */

#include "latina.h"
#include "eventus.h"
#include "moderamen.h"
#include "opifices.h"
#include "piscina.h"

#define MEMORIALIS_VIA          DXII
#define MEMORIALIS_TITULI       CXXVIII
#define MEMORIALIS_MENSURAE     XVI      /* numeri per lineam */
/* fines ordinarii */
#define MEMORIALIA_SERVATA      XL
#define MEMORIALIUM_OCTETI_MAXIMI  2000000000u
#define MEMORIALIS_OCTETI_MAXIMI   (CCLVI * MXXIV * MXXIV)

nomen structura Memoriale Memoriale;

nomen structura {
    constans character* ludus;          /* "ambulator" */
    constans character* directorium;    /* SEDES; creatur si deest */
                   i32  servanda;       /* cursus non signati, cum novo;
                                         * 0: MEMORIALIA_SERVATA */
                   i32  octeti_omnium;  /* non signatorum; 0: finis
                                         * ordinarius */
                   i32  octeti_cursus;  /* acta unius; 0: ordinarius */
} MemorialisOptiones;

/* nihil adhuc scribitur. NIHIL: memoria aut directorium deest */
Memoriale*
memoriale_creare (
    constans MemorialisOptiones* optiones,
                        Piscina* piscina);

/* finit quod currit, operarium dimittit */
vacuum
memoriale_destruere (
    Memoriale* m);

/* CURSUS NOVUS (prior finitur): vetera non signata delentur, servatum
 * @via_servati (NIHIL licet) transcribitur - nondum ergo apertum sit.
 * In quadro ludi ne vocetur: discum tangit.
 * FALSUM: plagula creari non potest, nihil scribitur */
b32
memoriale_incipere (
             Memoriale* m,
    constans character* via_servati);

/* quae pendent scribere et claudere; discum exspectat */
vacuum
memoriale_finire (
    Memoriale* m);

/* cursus nunc scribitur */
b32
memoriale_currit (
    constans Memoriale* m);

/* directorium cursus, aut NIHIL */
constans character*
memoriale_via (
    constans Memoriale* m);

/* gradus huius cursus, et ms eorum summa */
i32
memoriale_gradus_numerus (
    constans Memoriale* m);

s64
memoriale_ms (
    constans Memoriale* m);


/* ==================================================
 * Notare
 * ================================================== */

/* gradus incipit, @ms longus */
vacuum
memoriale_gradus (
    Memoriale* m,
          s64  ms);

/* quadrum commentarii quod nunc agitur: semel per secundam scribitur */
vacuum
memoriale_quadrum (
    Memoriale* m,
          i32  quadrum);

vacuum
memoriale_eventum (
           Memoriale* m,
    constans Eventus* e);

vacuum
memoriale_moderamen (
                     Memoriale* m,
     constans ModeramenNotitia* notitia);

/* res circum: scribitur solum si mutata est. @textus NIHIL: "" */
vacuum
memoriale_rem (
             Memoriale* m,
    constans character* titulus,
    constans character* textus);

vacuum
memoriale_rem_numeri (
             Memoriale* m,
    constans character* titulus,
                   s64  valor);

/* ad MEMORIALIS_MENSURAE numeros; quotiens, vocans eligit */
vacuum
memoriale_mensuras (
             Memoriale* m,
    constans character* titulus,
          constans s32* valores,
                   i32  numerus);

/* spatium: mutatio sola scribitur, initio clausum est */
vacuum
memoriale_spatium (
             Memoriale* m,
    constans character* titulus,
                   b32  apertum);

vacuum
memoriale_momentum (
             Memoriale* m,
    constans character* titulus,
                   s32  valor);

/* opera a @o messa post vocationem ultimam (opifices_messem_haurire).
 * @ordo titulum ordinis dat: "terra" */
vacuum
memoriale_messes (
             Memoriale* m,
              Opifices* o,
    constans character* ordo);

vacuum
memoriale_friationem (
             Memoriale* m,
    constans character* textus);

/* SIGNUM hominis ("mirum erat"): cursus hic servabitur */
vacuum
memoriale_signum (
             Memoriale* m,
    constans character* causa);

/* semel per gradum, post omnia: partem plenam operario tradit */
vacuum
memoriale_curare (
    Memoriale* m);

nomen structura {
    i32 octeti;          /* in acta scripti aut operario traditi */
    i32 lineae;
    i32 amissae;
    i32 signa;
    b32 plenum;          /* finis octetorum: nihil amplius scribitur */
    b32 fractum;         /* discus scripturam recusavit */
} MemorialisNumeri;

vacuum
memoriale_numeri (
    constans Memoriale* m,
      MemorialisNumeri* numeri);

#endif /* MEMORIALE_H */
