/* mores_ludi.h - MORES LUDI: quod homo in indice eligit et ludus
 * meminit (sonus, musica, visio plena, et quae ludus ipse addit)
 *
 * Tabula communis (constitutio.h) sua, plagula una per ludum. Tres
 * mores cuique ludo dantur; ludus suos per ConstitutioMos addit, linea
 * una per morem. DESCRIPTIO MORIS LINEA INDICIS EST: brevis sit
 * ("Camera speed").
 *
 * PROBATIO viam non dat: tunc nihil legitur, nihil scribitur, omnes
 * praestituti valent (cursus_ludi_homo).
 *
 * Structurae (communes et ludi) semper praesentem valorem tenent;
 * mutatio statim valet et statim scribitur.
 *
 * USUS:
 *   mores_ludi_aperire(&m, via, MEI, n, &mei, piscina);
 *   index_ludi_incipere(&p, "Settings", IUSSUM_REDI);
 *   mores_ludi_lineas_addere(&m, &p, IUSSUM_MORUM);
 *   e = index_ludi_curare(...);
 *   si (mores_ludi_mutare(&m, e, IUSSUM_MORUM, tempus))
 *       paginam denuo implere, sonum aptare ...
 *   mores_ludi_claudere(&m);
 */

#ifndef MORES_LUDI_H
#define MORES_LUDI_H

/* <aedilis corpus="lib/mores_ludi.c"/> */

#include "latina.h"
#include "constitutio.h"
#include "constitutio_acta.h"
#include "constitutio_mores.h"
#include "constitutio_tabella.h"
#include "index_ludi.h"
#include "piscina.h"
#include "volumen.h"

#define MORES_LUDI_PLENUM  X     /* sonus et musica: 0 .. X */

nomen structura {
    i32 sonus;
    i32 musica;
    b32 plena_visio;
} MoresLudiCommunes;

/* campi legendi. Loco maneat dum aperta: tabula in eam scribit */
nomen structura {
     MoresLudiCommunes  communes;
           Constitutio* tabula;
               Volumen* volumen;    /* NIHIL: non meminit */
       ConstitutioActa* acta;
    ConstitutioTabella  tabella;    /* lineae, ordine declarationis */
               Piscina* piscina;
               Piscina* mutationis; /* mutationis unius */
      ConstitutioCausa  causa;      /* si quid recusatum est */
} MoresLudi;

/* @via: plagula ("" aut NIHIL: probatio); directorium creatur. @mei,
 * @sedes: mores ludi, structura iam praestitutis impleta (NIHIL et
 * ZEPHYRUM licet). FALSUM: tabula ludi prava, vide causam. Plagula
 * quae aperiri non potest ludum non sistit: acta NIHIL, causa dicit */
b32
mores_ludi_aperire (
                  MoresLudi* m,
         constans character* via,
    constans ConstitutioMos* mei,
                        i32  numerus,
                     vacuum* sedes,
                    Piscina* piscina);

/* linea valoris una per morem; iussa @primum, @primum + I ... */
vacuum
mores_ludi_lineas_addere (
    MoresLudi* m,
    IndexLudi* p,
          i32  primum);

/* si eventus morem tangit eum mutare et scribere. VERUM: mutatus est.
 * @tempus: ms ab epocha */
b32
mores_ludi_mutare (
       MoresLudi* m,
    IndexEventus  e,
             i32  primum,
             s64  tempus);

/* 0 .. 1 pro sono */
f32
mores_ludi_lucrum (
    i32 gradus);

vacuum
mores_ludi_claudere (
    MoresLudi* m);

#endif /* MORES_LUDI_H */
