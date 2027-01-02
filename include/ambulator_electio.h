/* ambulator_electio.h - INITIUM LUDI: personae servatae, persona nova
 *
 * Status et textus indicis qui ante mundum patet: homo personam
 * servatam eligit, novam creat (figura et nomen), veterem seponit.
 * Persona ipsa et asseclae eius in scaena a vocante pinguntur
 * (ambulator_electio_scaena.h); hic solum dicitur quae spectentur.
 *
 * Ambo indices (personae servatae, figurae) longiores esse possunt quam
 * pagina: fenestra linearum eam quae electa est sequitur, virgula ad
 * dextram dicit ubi sit. Cum loculi omnes pleni sunt, linea ultima id
 * dicit pro "+ New character", et electa monet.
 *
 * Servatum ante hunc indicem factum figuram non nominat: cum primum
 * eligitur, figura et nomen semel quaeruntur, cetera manent.
 *
 * Servatum LAESUM cum eligitur, exemplar novissimum quod legitur
 * offertur (possessiones_exemplar_quaerere): dies, hora, persona. Homo
 * annuit: servatum fit et persona intrat. Negat, aut exemplar nullum
 * est: nihil mutatur, et sine servato nemo intrat. Servatum versionis
 * novioris laesum non est et sic dicitur.
 *
 * In indice linea "Picture" quoque stat, si vocans eam nominat
 * (e.pictura; manet cum index denuo aperitur). Item linea "World", si
 * vocans mundos nominat (e.mundi, e.mundorum, e.mundus): index mundum
 * solum notat, vocans persona intrante eum aperit. Sinistrorsum et
 * dextrorsum MUNDUM mutant; pictura bullam suam habet, ne quis eam
 * invitus simplicem faciat (homo sic errabat 2026-12-31).
 *
 * USUS:
 *   ambulator_electio_aperire(&e, prima, NIHIL);
 *   gradu quoque (LX per secundam):
 *       exitus = ambulator_electio_curare(&e, &ligamina, tempus);
 *       AMBULATOR_ELECTIO_INTRAT: plagula e.via aperienda
 *       AMBULATOR_ELECTIO_HORTUM_INTRAT: eadem, sed in hortum lapidum
 *       (hortus_pictura.h), unde in indicem reditur
 *   post scaenam: ambulator_electio_pingere(&e, tabula, piscina);
 */
#ifndef AMBULATOR_ELECTIO_H
#define AMBULATOR_ELECTIO_H

/* <aedilis corpus="lib/ambulator_electio.c"/> */

#include "latina.h"
#include "ambulator_servata.h"
#include "ligamina.h"
#include "peculium.h"
#include "piscina.h"
#include "tabula_pixelorum.h"

#define AMBULATOR_ELECTIONIS_MUNDI  VIII

/* quot lineae simul videantur */
#define AMBULATOR_ELECTIONIS_ORDINES  VIII    /* personae servatae */
#define AMBULATOR_ELECTIONIS_FIGURAE  VIII    /* figurae, dum creatur */

nomen enumeratio {
    AMBULATOR_ELECTIO_INDEX = ZEPHYRUM,   /* servata, deinde "nova" */
    AMBULATOR_ELECTIO_SEPONENDA,          /* certusne es? */
    AMBULATOR_ELECTIO_CREATIO,            /* figura et nomen */
    AMBULATOR_ELECTIO_REDDENDA            /* laesa: exemplar aperiatur? */
} AmbulatorElectioModus;

nomen enumeratio {
    ELECTIO_ACTIO_SURSUM = ZEPHYRUM,
    ELECTIO_ACTIO_DEORSUM,
    ELECTIO_ACTIO_PRIOR,                  /* sinistrorsum */
    ELECTIO_ACTIO_PROXIMA,
    ELECTIO_ACTIO_ELIGERE,
    ELECTIO_ACTIO_REDIRE,
    ELECTIO_ACTIO_SEPONERE,
    ELECTIO_ACTIO_EXIRE,                  /* in indice: finis ludi */
    ELECTIO_ACTIO_HORTUS,                 /* in indice: lapides eius */
    ELECTIO_ACTIO_MUNDUS,                 /* in indice: proximus */
    ELECTIO_ACTIO_MUNDUS_PRIOR,
    ELECTIO_ACTIO_PICTURA,                /* in indice: qualitas */
    ELECTIO_ACTIONES
} ElectioActio;

nomen enumeratio {
    AMBULATOR_ELECTIO_MANET = ZEPHYRUM,
    AMBULATOR_ELECTIO_INTRAT,
    AMBULATOR_ELECTIO_PICTURAM_MUTAT,     /* pictura plena aut simplex:
                                           * vocans mutat */
    AMBULATOR_ELECTIO_HORTUM_INTRAT,      /* e.via; hortus lapidum */
    AMBULATOR_ELECTIO_EXIT
} AmbulatorElectioExitus;

nomen structura {
          AmbulatorServata servata;
     AmbulatorElectioModus modus;
                       i32 electa;        /* linea; servata.numerus:
                                           * persona nova */
                       i32 persona;       /* dum creatur */
                       i32 titulus;       /* index nominum */
                       i32 ordo_primus;   /* linea summa quae videtur */
                       i32 figura_prima;  /* item in figuris */
                       b32 trahitur;      /* digitus indicem volvit */
                       i32 tracta_ab;     /* linea summa, cum coepit */
                       b32 vetus;         /* creatio servato veteri
                                           * figuram dat */
        constans character* monitum;      /* aut NIHIL */
                 character  via[AMBULATOR_SERVATORUM_VIA];
      PossessionesExemplar  exemplar;      /* REDDENDA: quod offertur */
                       b32  per_moderamen; /* monita: bullae */
                       b32  per_digitum;   /* vocans ponit: bullae in
                                            * vitro monita sunt */
        constans character* pictura;      /* qualitas picturae, a
                                           * vocante data; in indice
                                           * mutatur; NIHIL: tacetur */
        constans character* mundi[AMBULATOR_ELECTIONIS_MUNDI];
                       i32  mundorum;     /* ZEPHYRUM: tacetur */
                       i32  mundus;       /* electus */
    /* directio tenta repetitur */
                       i32 tenta;
                       i32 tenta_gradus;
} AmbulatorElectio;

/* @via: servatum modo relictum, quod eligitur; NIHIL: novissimum. Ambae
 * viae ex ipso @e esse possunt. Sine servatis creatio statim patet.
 * FALSUM: via nimis longa */
b32
ambulator_electio_aperire (
      AmbulatorElectio* e,
    constans character* prima,
    constans character* via);

AmbulatorElectioExitus
ambulator_electio_agere (
    AmbulatorElectio* e,
        ElectioActio  actio,
                 s64  tempus);

/* gradus unus: claves et bullae in actiones. Ligamina harenae
 * (harena_ligamina_initiare) */
AmbulatorElectioExitus
ambulator_electio_curare (
    AmbulatorElectio* e,
            Ligamina* l,
                 s64  tempus);

/* digitus tabulam (CCCXX x CLXXX) ibi tetigit: lineam, figuram, nomen */
vacuum
ambulator_electio_tangere (
    AmbulatorElectio* e,
                 s32  x,
                 s32  y);

/* digitus indicem volvit: tetigit ubi (@x, @y) et a tactu @deorsum motus
 * est. Nihil eligitur. @tentus FALSUM cum nemo trahit */
vacuum
ambulator_electio_trahere (
    AmbulatorElectio* e,
                 b32  tentus,
                 s32  x,
                 s32  y,
                 s32  deorsum);

/* index figurae quae nunc spectatur (personae_ludi.h); PERSONAE_LUDI:
 * nemo */
i32
ambulator_electio_persona (
    constans AmbulatorElectio* e);

/* asseclae spectatae; NIHIL: nullae */
constans Peculium*
ambulator_electio_peculium (
    constans AmbulatorElectio* e);

/* nomen servati quod homo legit */
constans character*
ambulator_electio_titulus (
    constans AmbulatorServatum* s);

/* tabula CCCXX x CLXXX; fundum non delet */
vacuum
ambulator_electio_pingere (
    constans AmbulatorElectio* e,
              TabulaPixelorum* tabula,
                      Piscina* piscina);

#endif /* AMBULATOR_ELECTIO_H */
