/* <aedilis corpus="lib/ludus_servatus.c"/> */
/* ludus_servatus.h - LUDUS SERVATUS: progressus lusoris in plagula sua
 *
 * Plagula UNA per ludum servatum. Tenet stratum PROGRESSUS tabulae
 * communis (constitutio.h) cum historia sua: editiones hominis
 * (MANUS) alibi sunt, ergo revocatio earum progressum non tangit.
 * Quot loculi sint, ubi iaceant et quid servetur, ludus dicit.
 *
 * USUS:
 *   s = ludus_servatus_aperire(via, &forma, tabula, piscina, &nota);
 *   grex = ludus_servatus_gregem_incipere(s, "", tempus, piscina);
 *   constitutio_grex_ponere(grex, "ludus.nummi", ...);
 *   ludus_servatus_committere(s, grex, &index, &causa);
 *   ludus_servatus_claudere(s);
 *
 * SALUS: scriptio quaeque transactio una est (acta et index simul,
 * usque ad discum). Interitus processus, defectus potentiae aut discus
 * plenus servatum prius integrum relinquit. Plagula nova sub nomine
 * alio perficitur, deinde nominatur: semifacta numquam conspicitur.
 *
 * DAMNUM: apertura structuram et catenam actorum probat; plagula laesa
 * recusatur, NON emendatur nec deletur (ludus_servatus_seponere).
 * Plagula versionis novioris recusatur, contento non mutato.
 *
 * SERA: via ".sera" processui tenetur; mortuo processu abit. Ludus
 * alter eandem plagulam OCCUPATAM invenit.
 *
 * ADDITAMENTUM ABSENS: progressus eius seponitur, non deletur, et cum
 * additamento redit (constitutio_acta_suspensa). Additamenta ergo ANTE
 * aperturam instituantur. */

#ifndef LUDUS_SERVATUS_H
#define LUDUS_SERVATUS_H

#include "latina.h"
#include "chorda.h"
#include "constitutio.h"
#include "constitutio_acta.h"
#include "piscina.h"
#include "volumen.h"

#define LUDUS_SERVATUS_VIA_MAXIMA  1000u   /* sine fine */

nomen structura LudusServatus LudusServatus;   /* opacum */

nomen enumeratio {
    LUDUS_SERVATUS_VACUUS = ZEPHYRUM,  /* plagula nulla */
    LUDUS_SERVATUS_BONUS,
    LUDUS_SERVATUS_OCCUPATUS,          /* ludus alter eam tenet */
    LUDUS_SERVATUS_NOVIOR,             /* a versione noviore scripta */
    LUDUS_SERVATUS_ALIENUS,            /* ludi alius */
    LUDUS_SERVATUS_LAESUS,
    LUDUS_SERVATUS_INACCESSUS          /* scribi aut aperiri non
                                        * potest (discus plenus,
                                        * directorium clausum):
                                        * fortasse sana est */
} LudusServatusStatus;

nomen structura {
                  constans character* ludus;    /* "saltator" */
                                 i32  versio;   /* datorum ludi, ab I */
    constans ConstitutioActaOptiones* optiones; /* NIHIL licet */
} LudusServatusForma;

/* quod index loculorum ostendit; textus sine lineis novis */
nomen structura {
    chorda campus;       /* nomen campi praesentis; vacuum licet */
    chorda sigillum;     /* contenti eius (hex aut quidlibet) */
    chorda summa;        /* linea una pro homine */
       s64 tempus;       /* ms ab epocha */
} LudusServatusIndex;

nomen structura {
    LudusServatusStatus status;
     LudusServatusIndex index;      /* solum si BONUS */
                    i32 versio;     /* datorum, si notus */
} LudusServatusNotitia;


/* ==================================================
 * Vita
 * ================================================== */

/* quid in via sit, nihil creans praeter seram. Textus in piscina.
 * Via quam processus hic apertam tenet: OCCUPATUS */
LudusServatusNotitia
ludus_servatus_inspicere (
              constans character* via,
     constans LudusServatusForma* forma,
                         Piscina* piscina);

/* aperire, aut si VACUUS creare (directorium quoque), et progressum in
 * tabulam ponere. NIHIL: vide notitiam. Notitia statum ANTE dicit:
 * VACUUS = ludus novus */
LudusServatus*
ludus_servatus_aperire (
              constans character* via,
     constans LudusServatusForma* forma,
                     Constitutio* tabula,
                         Piscina* piscina,
            LudusServatusNotitia* notitia);

/* progressus e tabula abit; NIHIL tolerat */
vacuum
ludus_servatus_claudere (
    LudusServatus* s);

/* plagulam (laesam, aut ludo novo cessuram) seponere: in viam liberam
 * "VIA.prior-N" movetur, numquam deletur. VERUM etiam si nulla
 * erat; @nova (NIHIL licet): quo mota sit */
b32
ludus_servatus_seponere (
    constans character* via,
               Piscina* piscina,
                chorda* nova);


/* ==================================================
 * Scribere
 * ================================================== */

/* grex strati PROGRESSUS. @additamentum: cuius nomine; "" ludi */
ConstitutioGrex*
ludus_servatus_gregem_incipere (
          LudusServatus* s,
     constans character* additamentum,
                    s64  tempus,
                Piscina* piscina);

/* gregem (vacuus licet: index solus) et indicem scribere: omnia aut
 * nihil. FALSUM: plagula et tabula manent ut ante, iterum temptari
 * licet */
b32
ludus_servatus_committere (
                  LudusServatus* s,
                ConstitutioGrex* grex,
    constans LudusServatusIndex* index,
               ConstitutioCausa* causa);


/* ==================================================
 * Lectio
 * ================================================== */

nomen enumeratio {
    LUDUS_SERVATUS_CAMPUS_NOVUS = ZEPHYRUM,  /* hic nondum lusus */
    LUDUS_SERVATUS_CAMPUS_IDEM,
    LUDUS_SERVATUS_CAMPUS_MUTATUS
} LudusServatusCampus;

/* estne campus idem quo hic ultimo servatum est? Campus quisque suum
 * sigillum tenet */
LudusServatusCampus
ludus_servatus_campum_conferre (
    LudusServatus* s,
           chorda  campus,
           chorda  sigillum);

/* historia, suspensa */
ConstitutioActa*
ludus_servatus_acta (
    LudusServatus* s);

Volumen*
ludus_servatus_volumen (
    LudusServatus* s);

#endif /* LUDUS_SERVATUS_H */
