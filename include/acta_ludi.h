/* <aedilis corpus="lib/acta_ludi.c"/> */
/* acta_ludi.h - ACTA LUDI: quid lusor gradu quoque voluerit, inscriptum
 * et iterandum
 *
 * Ludus qui GRADIBUS AEQUIS currit (gradus_aequi, horologium_ludi.h) ex
 * voluntatibus eisdem statum eundem facit: acta ergo ludum totum
 * iterant, sine lusore. Voluntas gradus: axes in centesimis
 * (-100 .. 100) et actiones ut bita, index ludi ipsius.
 *
 * TEXTUS: linea una dum voluntas eadem manet
 *   GRADUS AXIS... [actio]...
 *   90 100
 *   14 100 saltus
 *   ! move tabula_a 42 3
 * '#' commentum. '!': IUSSUM ludi ante gradum sequentem; quid
 * significet ludus scit. Quod legi nequit recusatur, linea nominata.
 *
 * PURUM: nec plagulas nec fenestram tangit
 *
 * USUS:
 *   acta_ludi_creare(&acta, &forma, M, piscina);
 *   inscribere, gradu quoque: acta_ludi_addere(&acta, &voluntas);
 *       in fine: textus = acta_ludi_scribere(&acta, piscina);
 *   iterare: acta_ludi_legere(&acta, textus, &linea_prava);
 *       gradu quoque: acta_ludi_proxima(&acta, &voluntas);
 */

#ifndef ACTA_LUDI_H
#define ACTA_LUDI_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"

#define ACTA_LUDI_AXES      VIII
#define ACTA_LUDI_ACTIONES  XXXII
/* summa graduum in linea una */
#define ACTA_LUDI_GRADUS_MAXIMI  1000000u
#define ACTA_LUDI_LINEA          540

nomen structura {
                            i32 axium;      /* 0 .. ACTA_LUDI_AXES */
    constans character* constans* actiones;  /* NIHIL finiti;
                                             * index = bitum */
} ActaLudiForma;

nomen structura {
    s32 axes[ACTA_LUDI_AXES];
    i32 actiones;            /* I << index */
} ActaLudiVoluntas;

nomen structura {
       ActaLudiVoluntas  voluntas;
                    i32  gradus;
     constans character* iussum;       /* NIHIL: voluntas */
} ActumLudi;

nomen structura {
          Piscina* piscina;
    ActaLudiForma  forma;
        ActumLudi* acta;
              i32  numerus;
              i32  capacitas;
              i32  gradus;       /* summa */
              i32  lecta;        /* interna: ubi lector sit */
              i32  peracta;
} ActaLudi;

/* @capacitas: quot lineae. FALSUM si forma prava aut memoria deest */
b32
acta_ludi_creare (
                  ActaLudi* acta,
    constans ActaLudiForma* forma,
                       i32  capacitas,
                   Piscina* piscina);

/* axis [-1, 1] ad centesimas, qualis inscribitur: ludus inscribens
 * HUNC valorem ipse quoque adhibet, ne iteratio differat */
s32
acta_ludi_centesimae (
    f32 x);

/* gradum unum addere. FALSUM si plena */
b32
acta_ludi_addere (
                     ActaLudi* acta,
    constans ActaLudiVoluntas* voluntas);

/* iussum ante gradum proximum addere (linea una, copiatur). FALSUM si
 * plena, longius aut lineam novam continet */
b32
acta_ludi_iussum_addere (
              ActaLudi* acta,
    constans character* linea);

/* iussum proximum ante gradum sequentem, aut NIHIL. Vocans omnia haurit
 * antequam voluntatem petit */
constans character*
acta_ludi_iussum (
    ActaLudi* acta);

/* voluntas gradus proximi, iussis nondum haustis praeteritis; FALSUM
 * (et quies) post finem */
b32
acta_ludi_proxima (
            ActaLudi* acta,
    ActaLudiVoluntas* voluntas);

/* acta prioria textu mutare, lector ad initium. @linea_prava: prima
 * quae legi nequit (aut capacitatem excedit), si FALSUM */
b32
acta_ludi_legere (
    ActaLudi* acta,
      chorda  textus,
         i32* linea_prava);

/* mensura ZEPHYRUM si acta vacua sunt aut memoria deest */
chorda
acta_ludi_scribere (
    constans ActaLudi* acta,
              Piscina* piscina);

#endif /* ACTA_LUDI_H */
