/*
 * corpora_mobile_genus_interna.h - PRIVATUM: corpus dum movetur
 *
 * Genera sola, sine functionibus: corpora.c et corpora_articuli_exacti.c
 * nihil aliud adhibent.
 */

#ifndef CORPORA_MOBILE_GENUS_INTERNA_H
#define CORPORA_MOBILE_GENUS_INTERNA_H

#include "latina.h"
#include "stereometria.h"

/* vector in quattuor numeris (quartus ZEPHYRUM), ut simul tractetur */
nomen structura {
    f32 e[IV];
} Quadruplex;

/* corpus dum movetur. Fixa unum commune habent, ducta suum cuique
 * iunctioni: impulsus ea non mutant */
nomen structura {
               Quadruplex velocitas;
               Quadruplex angularis;
               Quadruplex motus;          /* ab initio gradus */
               Quadruplex rotatio;
                      f32 moles_inversa;
     StereometriaTernaria inversa;        /* in mundo */
    StereometriaQuaternio versio;
} Mobile;

/* elastrum lentum pro subgradu */
nomen structura {
    f32 celeritas;
    f32 moles;
    f32 impulsus;
} Lentor;

#endif /* CORPORA_MOBILE_GENUS_INTERNA_H */
