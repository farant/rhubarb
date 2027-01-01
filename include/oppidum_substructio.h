/* oppidum_substructio.h - MURUS SUSTINENS sub serie domorum ima, ubi
 * ora rupis domus non iam portat (exemplaria: Asisium, Urbinum)
 *
 * Consilium oppidi factum legitur, non mutatur. Ubi solum ante frontem
 * domus abrupte cadit, frons in CAMPOS dividitur; inter campos PILAE
 * stant, super campos altos ARCUS. Facies omnes ad rupem INCLINANT:
 * octava pars altitudinis.
 *
 *      domus | limen
 *      ------+--.          summum campi: II strata facierum,
 *            |  |          TERGUM (muro proximum) et FRONS
 *            |  /  arcus
 *            | |   pila
 *       rupes| |
 *
 * Unitates et axes ut oppidum.h; normales partes ex 1024. Numeri
 * integri: consilium idem, substructio eadem.
 */
#ifndef OPPIDUM_SUBSTRUCTIO_H
#define OPPIDUM_SUBSTRUCTIO_H

/* <aedilis corpus="lib/oppidum_substructio.c"/> */

#include "latina.h"
#include "oppidum.h"
#include "piscina.h"
#include "statua_structor.h"

#define OPPIDUM_SUBSTRUCTIONIS_PILAE   LXIV
#define OPPIDUM_SUBSTRUCTIONIS_CAMPI   LXIV

nomen structura {
    s32 x;               /* in fronte domorum */
    s32 z;
    s32 n_x;              /* foras */
    s32 n_z;
    s32 summum;
    s32 imum;            /* infra solum ad pedem */
} OppidumPila;

/* inter pilas a (sinistram) et b; a, b: indices */
nomen structura {
    s32 a;
    s32 b;
    s32 aedificium;
    s32 summum;
    s32 imum;
    b32 arcus;
    s32 ortus;           /* arcus: unde curvatur; radius ad pilas */
    s32 radius;
    b32 inferior;        /* arcus alter, summo ad zonam */
    b32 angularis;       /* ad angulum speculae: pila oblique stat, ergo
                          * arcus crura sua habet et latior est quam
                          * intervallum pilarum in fronte domorum */
} OppidumCampus;

nomen structura {
              s32 pilarum;
      OppidumPila pilae[OPPIDUM_SUBSTRUCTIONIS_PILAE];
              s32 camporum;
    OppidumCampus campi[OPPIDUM_SUBSTRUCTIONIS_CAMPI];
              s32 zona;      /* summum ordinis inferioris, ubique idem */
} OppidumSubstructio;

enumeratio {
    OPPIDUM_SUBSTRUCTIO_TERGUM = 0,
    OPPIDUM_SUBSTRUCTIO_FRONS,
    OPPIDUM_SUBSTRUCTIO_PILA
};

/* quantum facies @facies ad altitudinem @y a fronte domorum distet */
s32
oppidum_substructionis_foras (
    s32 summum,
    s32 y,
    s32 facies);

/* medium campi et directio (longitudo 1024) in fronte muri ad
 * altitudinem @y: ubi cunei arcus ponuntur. Redde: latitudo frontis
 * ibi */
s32
oppidum_campi_frons (
    constans OppidumSubstructio* m,
         constans OppidumCampus* c,
                            s32  y,
                            s32* medium,
                            s32* directio);

/* unde arcus ordinis inferioris curvetur (c->inferior) */
s32
oppidum_campi_ortus_inferior (
    constans OppidumSubstructio* m,
         constans OppidumCampus* c);

/* Redde: NIHIL si argumentum NIHIL aut memoria deficit. Rupes ubique
 * satis lata: camporum ZEPHYRUM */
OppidumSubstructio*
oppidum_substruere (
             Piscina* piscina,
    constans Oppidum* o);

/* triangula in @s addere, unitates mundi, axes oppidi; coordinatae
 * texturae ut operis (oppidum_materia.h) */
vacuum
oppidum_substructionem_pingere (
                 StatuaStructor* s,
                            s32  materia,
    constans OppidumSubstructio* m);

#endif /* OPPIDUM_SUBSTRUCTIO_H */
