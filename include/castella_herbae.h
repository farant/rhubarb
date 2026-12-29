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
#include "castella_statua.h"
#include "piscina.h"
#include "statua.h"

/* laminae per caespitem et frondes per filicem */
#define CASTELLA_HERBAE_LAMINAE  V
/* sortes per lectum: ad tot herbas in lecto uno */
#define CASTELLA_HERBAE_SORTES  VI
/* glebae foliorum per faciem cellulae tectam: ad tot (una semper,
 * altera sorte) */
#define CASTELLA_HERBAE_FOLIA  II
/* gradus lucis glebarum scandentium: materia per gradum */
#define CASTELLA_HERBAE_GRADUS  III
/* ante hanc aetatem nihil crescit */
#define CASTELLA_HERBAE_AETAS_PRIMA  III

nomen structura {
    i32 lecti;       /* loci ubi solum colligitur */
    i32 caespites;
    i32 filices;
    i32 triangula;
    i32 tectae;      /* scandentes: facies cellularum tectae */
    i32 folia;       /* scandentes: glebae foliorum */
    i32 dumi;        /* dumi in acervis */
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
 * castella_herbae_dumi_struere - DUMI (rubi) in acervis ruderum
 * (castella-spec C24: "brambles - the heaps"; officina view.js):
 * statua tertia, gleba una per dumum. In sectionibus acervorum
 * (castella_statua_acervi) ad puncta lateralia, sorte et aetate
 * (nihil ante aetatem V, plene ab XIII).
 *
 * @castellum: non constans: humus castelli legitur ut in pictura
 * @rudera:    ut in castella_statua_murum_addere (0: nulli acervi)
 *
 * Redde: NIHIL si argumentum NIHIL, nulli dumi, aut memoria deficit
 */
Statua*
castella_herbae_dumi_struere (
               Piscina* piscina,
             Castellum* castellum,
                   s32  aetas,
                   s32  rudera,
                   i32  semen,
  CastellaHerbaeNumeri* numeri);

/* ARBORES in muris et acervis (castella-spec C24: "yellow birch -
 * sprouts on the mossy wall"; officina view.js): loca solum, non
 * statuae. Vocans formam betulae luteae cum radicibus grallatoriis
 * ibi ponit (ambulator: formae temporis anni iam genitae). */
#define CASTELLA_HERBAE_ARBORES_MAXIMAE VIII

nomen structura {
    f32 x;          /* in spatio castelli; y pes arboris */
    f32 y;
    f32 z;
    f32 mensura;    /* 0.9 .. 3.6: crescit cum aetate ruinae */
    i32 sors;       /* fortuita arboris (forma, conversio) */
    b32 in_acervo;  /* in acervo ruderum, non in summo muro */
} CastellaHerbaeArbor;

/*
 * castella_herbae_arbores - loca betularum in muris et acervis
 *
 * In lectis summorum fractorum (ut castella_herbae_struere) ab
 * aetate V, sorte 0.012 (dimidia in muris tenuibus); in acervis ab
 * aetate VIII, sorte 0.006 in punctis lateralibus mediis (officina
 * 0.035 et 0.02: nimis multae pro capacitate).
 *
 * @rudera:    ut in castella_statua_murum_addere (0: nullae in
 *             acervis)
 * @arbores:   capacitas locorum
 *
 * Redde: numerus scriptorum (0 si argumentum NIHIL)
 */
s32
castella_herbae_arbores (
                Piscina* piscina,
              Castellum* castellum,
                    s32  aetas,
                    s32  rudera,
                    i32  semen,
    CastellaHerbaeArbor* arbores,
                    s32  capacitas);

/* colorem dumorum ad tempus anni ponere (hieme virgae fuscae
 * manent). Redde: FALSUM si statua NIHIL aut materiam non habet */
b32
castella_herbae_dumorum_tempus (
    Statua* dumi,
       s32  tempus);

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
