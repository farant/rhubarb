/* harena_dolia.h - DOLIA SOLI: corpora rigida quae ardent et explodunt
 *
 * Capsae soli (muri, sola, moles) corpora FIXA fiunt, dolia MOBILIA.
 * Fomes et catena ex ignis.h, vis ex corpora_vis.h: muri eam sistunt,
 * dolia vicina ab ea et accenduntur et pelluntur. Athletae et creaturae
 * metae sunt: laeduntur, non a corporibus moventur.
 *
 * STATUS (HarenaDolium) apud vocantem est; hic corpora sola tenentur.
 * Mundus stat donec vis dolium movet: solum quod nemo accendit nihil
 * constat, et dolia loco consilii ad unguem manent.
 *
 * Memoria semel petitur (harena_dolia_creare); solum novum et gradus
 * nihil allocant.
 *
 * USUS:
 *   dolia = harena_dolia_creare(piscina);
 *   solo novo: harena_dolia_struere(dolia, capsae, capsarum, series,
 *       numerus);
 *   quoque gradu: quot = harena_dolia_gradi(dolia, series, numerus,
 *       capsae, radius, catena, &pugna);
 *     harena_dolia_explosio(dolia, k) ... harena_dolia_tactus(dolia, j)
 */
#ifndef HARENA_DOLIA_H
#define HARENA_DOLIA_H

/* <aedilis corpus="lib/harena_dolia.c"/> */

#include "latina.h"
#include "collisio.h"
#include "corpora.h"
#include "explosio.h"
#include "piscina.h"
#include "pugna.h"
#include "stereometria.h"

#define HARENA_DOLIA_MAXIMA    36       /* in solo toto */
#define HARENA_DOLIA_CAPSAE    192
/* quot corpora et articulos hospes (harena_machinae.h) addere possit */
#define HARENA_DOLIA_HOSPITES  72
#define HARENA_DOLIA_ARTICULI  48
#define HARENA_DOLII_DIMIDIUM  0.5f     /* latus et altitudo: I */

nomen enumeratio {
    HARENA_DOLIUM_STAT = ZEPHYRUM,
    HARENA_DOLIUM_ARDET,
    HARENA_DOLIUM_CADIT,          /* in fauces: harena_fauces.h */
    HARENA_DOLIUM_ABEST
} HarenaDoliiStatus;

nomen structura {
                  f32 x;
                  f32 z;
                  s32 cubiculum;
    HarenaDoliiStatus status;
                  s32 mora;       /* gradus residui dum ardet */
                  i32 capsa;
                  b32 motum;      /* vis id e loco suo movit */
         CorporaSitus situs;      /* medium; legendus si motum */
} HarenaDolium;

nomen structura {
    i32 dolium;
    f32 x;
    f32 z;
    i32 primus;                   /* tactus, vide infra */
    i32 tactorum;
} HarenaDoliiExplosio;

nomen structura HarenaDolia HarenaDolia;

/* NIHIL si memoria deficit */
HarenaDolia*
harena_dolia_creare (
    Piscina* piscina);

/* corpora soli novi; vetera abeunt. Capsae doliorum ex serie doliorum
 * sciuntur. FALSUM: capacitas aut forma defuit */
b32
harena_dolia_struere (
               HarenaDolia* dolia,
    constans CollisioCapsa* capsae,
                       i32  capsarum,
              HarenaDolium* series,
                       i32  numerus);

/* HOSPES: res aliae in eodem mundo, ut muri semel stent et vis dolii eas
 * quoque pellat. Ad summum HARENA_DOLIA_HOSPITES corpora,
 * HARENA_DOLIA_ARTICULI articuli */
CorporaMundus*
harena_dolia_mundus (
    HarenaDolia* dolia);

/* quotiens solum structum sit: corpora hospitis tum abierunt */
i32
harena_dolia_structa (
    constans HarenaDolia* dolia);

/* mundus gradu proximo currere debet */
vacuum
harena_dolia_agitare (
    HarenaDolia* dolia);

/* porta aperta, rudera sublata */
vacuum
harena_dolia_capsam_tollere (
    HarenaDolia* dolia,
            i32  capsa);

/* forma dolii, ut mundus alius eam habeat */
constans CorporaConvexum*
harena_dolia_solidum (
    constans HarenaDolia* dolia);

/* corpus dolii in mundum alium transit; status CADIT, situs manet */
vacuum
harena_dolia_demittere (
     HarenaDolia* dolia,
    HarenaDolium* series,
             i32  index);

/* redit in @situs, stans; capsa sequitur */
b32
harena_dolia_reponere (
              HarenaDolia* dolia,
             HarenaDolium* series,
                      i32  index,
            CollisioCapsa* capsae,
    constans CorporaSitus* situs);

/* Gradus unus: corpora mota, mora, explosiones, catena. Status in
 * @series scribitur, capsae doliorum motorum sequuntur. Pugna legitur
 * tantum: vocans laedit. Redde: quot exploserint */
i32
harena_dolia_gradi (
         HarenaDolia* dolia,
        HarenaDolium* series,
                 i32  numerus,
       CollisioCapsa* capsae,
                 f32  radius,
                 i32  catena,
      constans Pugna* pugna);

/* gradus ultimi */
constans HarenaDoliiExplosio*
harena_dolia_explosio (
    constans HarenaDolia* dolia,
                     i32  index);

constans ExplosioTactus*
harena_dolia_tactus (
    constans HarenaDolia* dolia,
                     i32  index);

#endif /* HARENA_DOLIA_H */
