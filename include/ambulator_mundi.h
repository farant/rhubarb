/* ambulator_mundi.h - MUNDI COMMUNES: insulae in quibus homo ludit nullum
 * mundum nominans, et locus personae in quaque
 *
 * Insulae duae sunt: VETUS (granitum solum) et NOVA (ex ordine saxorum,
 * orbis_insula.h). Utri homo sine optione detur, linea UNA dicit:
 * AMBULATOR_MUNDUS_ORDINARIUS. Altera per -insula 0|1 petitur.
 *
 * In quaque insula persona locum suum habet (possessiones.locus,
 * possessiones.locus_insulae): qui redit ubi stetit invenitur. Mundus
 * alius (semen, latus nominata) locum nec legit nec scribit.
 *
 * USUS:
 *   m = ambulator_mundus_petitus(optiones.insula);
 *   d = ambulator_mundus_datum(m);           semen, latus, initium
 *   l = ambulator_mundi_locus(m, &possessiones);
 */
#ifndef AMBULATOR_MUNDI_H
#define AMBULATOR_MUNDI_H

/* <aedilis corpus="lib/ambulator_mundi.c"/> */

#include "latina.h"
#include "mundus_solum.h"
#include "possessiones.h"
#include "terrenum.h"

nomen enumeratio {
    AMBULATOR_MUNDUS_ALIUS = 0,      /* nominatus, sine loco servato */
    AMBULATOR_MUNDUS_VETUS,
    AMBULATOR_MUNDUS_NOVUS,
    AMBULATORIS_MUNDI
} AmbulatorMundus;

#define AMBULATOR_MUNDUS_ORDINARIUS  AMBULATOR_MUNDUS_NOVUS

/* -insula non dicta */
#define AMBULATOR_INSULA_TACITA  (-1)

nomen structura {
    s32 semen;
    s32 latus;           /* cellae */
    b32 ex_saxis;        /* -insula I */
    s32 calor;           /* centesimae */
    s32 initium_x;
    s32 initium_z;
    s32 gyrus;
    s32 oppidum;         /* semen oppidi in rupe fluminis; 0: nullum */
} AmbulatorMundusDatum;

/* @insula: optio -insula, aut AMBULATOR_INSULA_TACITA: ordinarius */
AmbulatorMundus
ambulator_mundus_petitus (
    s64 insula);

/* quis mundus communis his numeris sit */
AmbulatorMundus
ambulator_mundus_notus (
    s64 semen,
    s64 latus,
    b32 ex_saxis);

/* NIHIL: ALIUS */
constans AmbulatorMundusDatum*
ambulator_mundus_datum (
    AmbulatorMundus mundus);

/* locus personae in mundo; NIHIL: ALIUS */
PossessionesLocus*
ambulator_mundi_locus (
    AmbulatorMundus  mundus,
       Possessiones* p);

/* locus notus et vere huius mundi est? */
b32
ambulator_mundi_locus_valet (
          AmbulatorMundus  mundus,
    constans Possessiones* p);

/* unitates mundi, gradus. ALIUS: nihil agitur */
vacuum
ambulator_mundi_locum_notare (
    AmbulatorMundus  mundus,
       Possessiones* p,
                f32  x,
                f32  z,
                s32  gyrus,
                b32  oppidum);

/* locus servatus postquam terra mutata est: si nunc sub aqua aut in
 * praerupto est, ad solum siccum planumque proximum movetur; aliter
 * intactus manet. FALSUM: intra AMBULATOR_MUNDI_TUTUM nullum, nihil
 * mutatur. Res positas (saxa, muros) gressus ipse vitat */
#define AMBULATOR_MUNDI_TUTUM  320.0f

b32
ambulator_mundi_solum_tutum (
    constans TerrenumRegio* regio,
                       f32* x,
                       f32* z);

/*
 * ambulator_mundi_locum_liberum - locus proximus ubi corpus stet
 *
 * Servatum ex terra priore nunc in pariete, in domo, in fossa viae aut
 * in aere iacere potest. Locus bonus intactus manet; aliter proximus
 * intra AMBULATOR_MUNDI_LIBERUM quaeritur: primum in solo ipso (via,
 * hortus) unde in octo unitates exiri potest, deinde in quolibet.
 *
 * @solum: tabula gressus circa locum
 * @regio: solum nudum
 * @vetus: VERUM si oppidum nondum stabat: tum tectum super locum
 *         natum locus bonus non est. Praeruptum aut aqua quae ante
 *         oppidum iam ibi erat locum bonum non tollit, nec quidquam
 *         extra terram oppidi
 *
 * Redde: FALSUM si nusquam prope stari potest (@x, @z manent)
 */
#define AMBULATOR_MUNDI_LIBERUM  32.0f

b32
ambulator_mundi_locum_liberum (
      constans MundusSolum* solum,
    constans TerrenumRegio* regio,
                       f32  radius,
                       b32  vetus,
                       f32* x,
                       f32* z);

#endif /* AMBULATOR_MUNDI_H */
