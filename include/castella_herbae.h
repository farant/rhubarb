/*
 * castella_herbae.h - herbae in summis muris fractis castelli
 * (castella-spec C24: "turf, ferns - broken tops, after dust has
 * gathered"; officina growth.js `beds`, view.js)
 *
 * LECTUS est locus ubi solum colligitur: summa cellula stans columnae
 * muri (stratum medium), si murus ibi saltem tres ordines sub summo
 * suo pristino fractus est et supra humum stat. In quoque lecto ad
 * sex caespites aut filices nascuntur, sorte et aetate ruinae (ante
 * aetatem III nihil, ab aetate VIII plene). Filices in muris quorum
 * facies exterior a sole aversa est (septentrio est -z).
 *
 * Statua in spatio castelli est, ut statuae murorum
 * (castella_statua.h): y = Murus.basis + ordo. Eadem locatio eam in
 * mundum ponit. Duae materiae (caespes, filix), bilaterales, tremulae
 * (vento leviter moventur), nivem accipiunt.
 *
 * SCANDENTES (castella-spec C24: "climbers - start at the foot,
 * spread up and sideways, only on stretches that suit them"; officina
 * growth.js `creep`): statua ALTERA, folia plana (duo triangula
 * quodque) in faciebus muri. Planta ad pedem muri oritur, per
 * aetates sursum et in latera serpit, in faciebus umbrosis citius,
 * et solum in tractibus qui ei placent. In statu muri PRAESENTI
 * crescit (officina per status omnium aetatum: lapis qui postea
 * cecidit ibi plantam secum tulit; hic numquam eam tulit).
 *
 * TEMPUS ANNI: colores materiarum per tempus mutantur
 * (castella_herbae_tempus, castella_herbae_scandentium_tempus);
 * scandentes autumno rubent, hieme nudae sunt (non pinguntur).
 * Statuae aestate natae sunt.
 *
 * Eadem argumenta, statua eadem octetim.
 */

#ifndef CASTELLA_HERBAE_H
#define CASTELLA_HERBAE_H

/* <aedilis corpus="lib/castella_herbae.c"/> */

#include "latina.h"
#include "castella.h"
#include "piscina.h"
#include "statua.h"

/* laminae per caespitem et frondes per filicem */
#define CASTELLA_HERBAE_LAMINAE  V
/* sortes per lectum: ad tot herbas in lecto uno */
#define CASTELLA_HERBAE_SORTES  VI
/* folia per faciem cellulae tectam */
#define CASTELLA_HERBAE_FOLIA  III
/* ante hanc aetatem nihil crescit */
#define CASTELLA_HERBAE_AETAS_PRIMA  III

nomen structura {
    i32 lecti;       /* loci ubi solum colligitur */
    i32 caespites;
    i32 filices;
    i32 triangula;
    i32 tectae;      /* scandentes: facies cellularum tectae */
    i32 folia;       /* scandentes: folia */
} CastellaHerbaeNumeri;

/*
 * castella_herbae_struere - herbas summorum fractorum ut statuam
 *
 * @castellum: muri iam ad aetatem ruti (muri_aetatem_agere)
 * @aetas:     aetas ruinae, 0 .. MURI_AETATES
 * @semen:     semen situs
 * @numeri:    NIHIL licet; etiam cum redditur NIHIL impletur
 *
 * Redde: NIHIL si argumentum NIHIL, nihil crescit, aut memoria
 *        deficit
 */
Statua*
castella_herbae_struere (
               Piscina* piscina,
    constans Castellum* castellum,
                   s32  aetas,
                   i32  semen,
  CastellaHerbaeNumeri* numeri);

/*
 * castella_herbae_scandentes_struere - scandentes ut statuam
 *
 * Argumenta ut castella_herbae_struere. In numeris 'tectae',
 * 'folia' et 'triangula' implentur.
 *
 * Redde: NIHIL si argumentum NIHIL, nihil crescit (aetas minor II,
 *        nullus tractus placet), aut memoria deficit
 */
Statua*
castella_herbae_scandentes_struere (
               Piscina* piscina,
    constans Castellum* castellum,
                   s32  aetas,
                   i32  semen,
  CastellaHerbaeNumeri* numeri);

/*
 * castella_herbae_tempus - colores herbarum summorum (statua a
 * castella_herbae_struere) ad tempus anni ponere
 *
 * @tempus: 0 ver, I aestas, II autumnus, III hiems (aliud ut aestas)
 *
 * Redde: FALSUM si statua NIHIL aut duas materias non habet
 */
b32
castella_herbae_tempus (
    Statua* herbae,
       s32  tempus);

/*
 * castella_herbae_scandentium_tempus - colorem scandentium (statua a
 * castella_herbae_scandentes_struere) ad tempus anni ponere
 *
 * Redde: VERUM si statua pingenda est; FALSUM hieme (nudae), aut si
 *        statua NIHIL aut materiam non habet
 */
b32
castella_herbae_scandentium_tempus (
    Statua* scandentes,
       s32  tempus);

#endif /* CASTELLA_HERBAE_H */
