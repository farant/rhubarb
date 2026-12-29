/* asseclae_pictura.h - PICTURA ASSECLARUM: bestiolae comites in
 * quolibet ludo
 *
 * Formae ex codice semel struuntur; plagulam GLB pro iis accipere
 * possunt (asseclae_picturam_vestire): facies mutatur, leges non.
 * Regulae in asseclae.h sunt; hic nihil decernitur.
 *
 * USUS:
 *   (vacuum)asseclae_picturam_struere(&p, piscina);
 *   (vacuum)asseclae_picturam_vestire(&p, piscina, forma, statua);
 *   quoque quadro, unicuique k:
 *       asseclam_locare(&p, index, k, &comites[k], mundi);
 */
#ifndef ASSECLAE_PICTURA_H
#define ASSECLAE_PICTURA_H

/* <aedilis corpus="lib/asseclae_pictura.c"/> */

#include "latina.h"
#include "asseclae.h"
#include "forma_locanda.h"
#include "piscina.h"
#include "statua.h"
#include "statua_locatae.h"
#include "stereometria.h"

#define ASSECLAE_MOTUS  IV       /* quies, gressus, saltus, reditus */

/* cuiusque comitis, si statua eius ex plagula est et cyclos habet */
nomen structura {
    StereometriaMatrix* matrices;
                   i32  motus;
                   f32  tempus;       /* in cyclo, hoc quadro */
                   i32  prior;
                   f32  tempus_prius;
                   f32  ab;           /* mundi: motus incepit */
                   b32  resilit;      /* ab hoste in locum suum */
                   f32  resilit_ab;   /* mundi */
    StereometriaVector  saltus;       /* ubi saliens picta est */
    StereometriaVector  locus;        /* ubi hoc quadro pingitur */
} AsseclaePositura;

nomen structura {
    FormaLocanda  comes[ASSECLAE_FORMAE][II];    /* gressus alternus */
    FormaLocanda  simulacra[ASSECLAE_FORMAE];    /* stantes: venales */
             s32  cycli[ASSECLAE_FORMAE][ASSECLAE_MOTUS];
             b32  vivit[ASSECLAE_FORMAE];        /* cyclos habet */
AsseclaePositura  positurae[ASSECLAE_MAXIMUS];
             i32  capacitas;                     /* matrices cuiusque */
} AsseclaePictura;

/* FALSUM: memoria deest */
b32
asseclae_picturam_struere (
    AsseclaePictura* p,
            Piscina* piscina);

/* via plagulae formae, quae abesse potest: statuae/pet-....glb */
constans character*
asseclae_statuae_via (
    AsseclaForma forma);

/* statua (frons +z) ad altitudinem comitis redacta et in imo posita.
 * FALSUM, nihil mutato: statua sine corpore aut memoria deest */
b32
asseclae_picturam_vestire (
    AsseclaePictura* pictura,
            Piscina* piscina,
       AsseclaForma  forma,
             Statua* statua);

/* simulacrum stans spirat, si cyclos habet */
vacuum
asseclae_simulacrum_movere (
    AsseclaePictura* p,
       AsseclaForma  forma,
                f32  mundi);

/* @k: ordo eius, semper idem; @mundi: secundae */
vacuum
asseclam_locare (
     AsseclaePictura* p,
       StatuaLocatae* index,
                 i32  k,
    constans Assecla* c,
                 f32  mundi);

#endif /* ASSECLAE_PICTURA_H */
