/* harena_electio.h - INDEX PERSONARUM harenae: eligere, creare, seponere
 *
 * Status et scriptura; nec fenestram nec pictricem novit. Figuram ipsam
 * vocans pingit (harena_electio_persona), index ad dextram stat.
 * Digitus lineam tangit ut eligat; quid agatur bullae dicunt
 * (harena_tactus.h). Claves et moderamen idem possunt.
 *
 * USUS:
 *   harena_electio_aperire(&e, "build/harena", piscina);
 *   gradu quoque:  si (harena_electio_curare(&e, &ligamina, piscina)
 *                      == HARENA_ELECTIO_INTRAT) e.locus luditur
 *   digito:        harena_electio_tangere(&e, x, y);
 *   post scaenam:  harena_electio_pingere(&e, tabula, piscina);
 */
#ifndef HARENA_ELECTIO_H
#define HARENA_ELECTIO_H

/* <aedilis corpus="lib/harena_electio.c"/> */

#include "latina.h"
#include "harena_personae.h"
#include "harena_tactus.h"
#include "ligamina.h"
#include "piscina.h"
#include "tabula_pixelorum.h"

/* quot lineae simul videantur: index_volvendus.h */
#define HARENA_ELECTIONIS_ORDINES  IX          /* personae servatae */
#define HARENA_ELECTIONIS_FIGURAE  VII         /* dum creatur */

nomen enumeratio {
    HARENA_ELECTIO_INDEX = ZEPHYRUM,   /* servatae, deinde "nova" */
    HARENA_ELECTIO_SEPONENDA,          /* certusne es? */
    HARENA_ELECTIO_CREATIO             /* figura et nomen */
} HarenaElectioModus;

nomen enumeratio {
    HARENA_ELECTIO_SURSUM = ZEPHYRUM,
    HARENA_ELECTIO_DEORSUM,
    HARENA_ELECTIO_PRIOR,              /* sinistrorsum */
    HARENA_ELECTIO_PROXIMA,
    HARENA_ELECTIO_ELIGERE,
    HARENA_ELECTIO_REDIRE,
    HARENA_ELECTIO_SEPONERE,
    HARENA_ELECTIO_EXIRE,
    HARENA_ELECTIONIS_ACTIONES
} HarenaElectioActio;

nomen enumeratio {
    HARENA_ELECTIO_MANET = ZEPHYRUM,
    HARENA_ELECTIO_INTRAT,             /* e.locus */
    HARENA_ELECTIO_EXIT
} HarenaElectioExitus;

nomen structura {
         HarenaPersonae servatae;
     HarenaElectioModus modus;
                    i32 linea;         /* servatae.numerus: nova */
                    i32 persona;       /* dum creatur */
                    i32 titulus;       /* index nominum */
                    i32 ordo_primus;   /* linea summa quae videtur */
                    i32 figura_prima;  /* item in figuris */
                    b32 trahitur;      /* digitus indicem volvit */
                    i32 tracta_ab;     /* linea summa, cum coepit */
                    b32 vetus;         /* creatio loculo veteri figuram
                                        * et nomen dat */
                    i32 locus;         /* electus */
     constans character* monitum;      /* aut NIHIL */
                    b32 tactus;        /* monita pro digitis */
                    i32 tenta;         /* directio baculi */
} HarenaElectio;

/* proxime lusa eligitur; sine servatis creatio statim patet. FALSUM:
 * @radix nimis longa */
b32
harena_electio_aperire (
          HarenaElectio* e,
    constans character* radix,
               Piscina* piscina);

HarenaElectioExitus
harena_electio_agere (
         HarenaElectio* e,
    HarenaElectioActio  actio,
               Piscina* piscina);

/* gradus unus; ligamina harenae. Ictus omnes consumuntur: nullus in
 * ludum manet */
HarenaElectioExitus
harena_electio_curare (
    HarenaElectio* e,
         Ligamina* l,
          Piscina* piscina);

/* digitus in tabula CCCXX x CLXXX */
vacuum
harena_electio_tangere (
    HarenaElectio* e,
              s32  x,
              s32  y);

/* digitus indicem volvit: tetigit ubi (@x, @y) et a tactu @deorsum motus
 * est. Nihil eligitur. @tentus FALSUM cum nemo trahit */
vacuum
harena_electio_trahere (
    HarenaElectio* e,
              b32  tentus,
              s32  x,
              s32  y,
              s32  deorsum);

/* figura spectata; PERSONAE_LUDI: nemo */
i32
harena_electio_persona (
    constans HarenaElectio* e);

HarenaTactusModus
harena_electio_tactus (
    constans HarenaElectio* e);

/* tabula CCCXX x CLXXX; fundum non delet */
vacuum
harena_electio_pingere (
    constans HarenaElectio* e,
           TabulaPixelorum* tabula,
                   Piscina* piscina);

#endif /* HARENA_ELECTIO_H */
