/* terrenum_hedera.h - HEDERA et MUSCUS in parietibus tofi
 *
 * Tofus porosus est: radices in eo haerent. Hedera a pede parietis
 * scandit ubi imum vallis clausum et umbrosum est (terrenum_situs);
 * in rupe aperta et sicca nulla. Muscus gradus humidos prope pedem
 * tegit.
 *
 * Folia sedes in rete MUNDI habent, ergo tesserae vicinae congruunt.
 * Rupes ipsa et gressus non mutantur.
 */
#ifndef TERRENUM_HEDERA_H
#define TERRENUM_HEDERA_H

/* <aedilis corpus="lib/terrenum_hedera.c"/> */

#include "latina.h"
#include "piscina.h"
#include "terrenum.h"
#include "terrenum_moles.h"
#include "terrenum_umor.h"

/*
 * terrenum_hederam_struere - hederam et muscum tofi unius tesserae
 *
 * @moles:  reticulum tesserae (terrenum_molem_struere cum tofo)
 * @aperturae: viae ostiorum (NIHIL et 0: nullae): ibi, et in facie
 *         pro eis praecisa, nullum folium
 * @exitus: triangula ADDUNTUR eis quae iam habet (vacuus: memset 0)
 *
 * Redde: FALSUM si argumentum NIHIL aut memoria deficit; quae exitus
 * iam habebat manent
 */
b32
terrenum_hederam_struere (
             constans TerrenumRegio* regio,
    constans TerrenumMolesReticulum* moles,
          constans TerrenumApertura* aperturae,
                                i32  aperturarum,
                                i32  semen,
                            Piscina* piscina,
                       TerrenumUmor* exitus);

#endif /* TERRENUM_HEDERA_H */
