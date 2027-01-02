/* fenestra_ios.h - inter lib/introitus_ios.m et lib/fenestra_ios.m
 * solum: quid systema de scaena dicat; et limen, quod pictrix tollit.
 * Ludi fenestra.h includunt. */

#ifndef FENESTRA_IOS_H
#define FENESTRA_IOS_H

#include "latina.h"

nomen enumeratio {
    FENESTRA_IOS_ACTIVA = ZEPHYRUM,  /* in fronte, tactus accipit */
    FENESTRA_IOS_INACTIVA,           /* adhuc videtur */
    FENESTRA_IOS_IN_TERGO            /* machina graphica vetita est */
} FenestraIosVita;

/* @scaena: UIWindowScene* (non retenta), NIHIL cum solvitur */
vacuum
fenestra_ios_scaenam_ponere (
    vacuum* scaena);

vacuum
fenestra_ios_vitam_ponere (
    FenestraIosVita vita);

/* LIMEN (tools/ios/Limen.storyboard, si applicatio id habet): super
 * ludum stat donec quadrum primum in vitro est, ut inter picturam
 * systematis et ludum nihil nigri sit */
vacuum
fenestra_ios_limen_ponere (
    vacuum);

/* iterum vocata nihil agit */
vacuum
fenestra_ios_limen_tollere (
    vacuum);

#endif /* FENESTRA_IOS_H */
