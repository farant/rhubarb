/* terrenum_tofi_solum.h - TOFUS plantas regit
 *
 * Petra porosa aquam bibit: tabulae supra siccae, imae valles clausae
 * frigidae, umbrosae, udae. Ibi fagus infra solitam altitudinem
 * crescit, cum corylo, hedera, filicibus.
 */
#ifndef TERRENUM_TOFI_SOLUM_H
#define TERRENUM_TOFI_SOLUM_H

/* <aedilis corpus="lib/terrenum_tofi_solum.c"/> */

#include "latina.h"
#include "terrenum.h"
#include "terrenum_tofi_loca.h"
#include "terrenum_tofus.h"

/* transitus ad confinium, unitates utrimque */
#define TERRENUM_TOFI_SOLUM  10.0f

/* 0 petra alia .. 1 tofus. @datum: constans TerrenumTofus* */
f32
terrenum_tofi_quota (
    constans vacuum* datum,
                f32  x,
                f32  y,
                f32  z);

/* tofus plantas REGIONIS regere incipit; vivat et immutatus maneat
 * dum regio (aut transcriptio eius) vivit. NIHIL: tofus nihil mutat,
 * ut initio */
vacuum
terrenum_tofi_regioni_dare (
    constans TerrenumTofus* tofus,
             TerrenumRegio* regio);

/* rivi loci semel computati */
nomen structura {
    TerrenumTofiFons puncta[TERRENUM_TOFI_RIVI
        * TERRENUM_TOFI_RIVI_PUNCTA];
                 i32 numerus;
} TerrenumTofiFontes;

/* 0 siccum .. 1 udum: late circa fontem ipsum, anguste iuxta rivum.
 * @datum: constans TerrenumTofiFontes* */
f32
terrenum_tofi_udum (
    constans vacuum* datum,
                f32  x,
                f32  y,
                f32  z);

/* fontes loci terram circa se udam faciunt; post
 * terrenum_tofi_regioni_dare. 'exitus' vivat dum regio vivit. Locus
 * sine rivis nihil mutat */
vacuum
terrenum_tofi_fontes_dare (
    constans TerrenumTofiLocus* locus,
                 TerrenumRegio* regio,
            TerrenumTofiFontes* exitus);

#endif /* TERRENUM_TOFI_SOLUM_H */
