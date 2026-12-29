/* <aedilis corpus="lib/pulvis.c"/> */
/* pulvis.h - PULVIS SUB PEDIBUS: gressus, descensus, ictus, natatio
 * corporis cuiusvis particulas paucas emittunt; genus ex solo
 *
 * Vocans dicit cuius generis solum sit (pulvis_genus_proximum colorem
 * soli in genus vertit; nivem et aquam ipse iudicat) et particulas
 * vivas inter res locatas ponit (pulvis_locare). Umbram non iaciunt.
 *
 * USUS:
 *   pulvis_initiare(&p, piscina);
 *   quoque quadro:
 *     pulvis_corpus_mundi(&persona, &corpus);   (pulvis_mundus.h)
 *     pulvis_curare(&p, &corpus, PULVIS_TERRA, 0.0f, ventus, ms);
 *     n = pulvis_locare(&p, locatae, capacitas);
 */

#ifndef PULVIS_H
#define PULVIS_H

#include "latina.h"
#include "particulae.h"
#include "statua_pictrix.h"

/* genera: terra, harena, saxum, nix, aqua */
#define PULVIS_TERRA    ZEPHYRUM
#define PULVIS_HARENA   I
#define PULVIS_SAXUM    II
#define PULVIS_NIX      III
#define PULVIS_AQUA     IV
#define PULVIS_GENERA   V

/* particulae simul vivae */
#define PULVIS_MAXIMUS  DXII

/* quid corpus agat, quantum pulveris interest */
nomen enumeratio {
    PULVIS_MOTUS_ALIUS = ZEPHYRUM,    /* stat, volat, scandit ... */
    PULVIS_MOTUS_AMBULAT,
    PULVIS_MOTUS_CURRIT,
    PULVIS_MOTUS_ICIT,                /* ictus: nubes una cum incipit */
    PULVIS_MOTUS_NATAT,               /* natat aut in aquam cadit */
    PULVIS_MOTUS_UNDA                 /* unda terrae vehitur: nubes
                                       * perpetua; y undae ipsius */
} PulvisMotus;

/* corpus quale vocans quadro quoque dicit; persona mundi:
 * pulvis_mundus.h */
nomen structura {
            f32 x;
            f32 y;             /* pedes */
            f32 z;
            f32 celeritas_y;
            b32 in_aere;
            b32 in_solo;       /* pedibus suis solum tangit */
    PulvisMotus motus;
} PulvisCorpus;

/* campi lecti a vocante, scripti a bibliotheca sola. @particulae
 * NIHIL: pulvis nullus (structura vacua valet, nihil facit) */
nomen structura {
             Particulae* particulae;
        constans Statua* statuae[PULVIS_GENERA];
     StereometriaMatrix* matrices[PULVIS_GENERA];
                    b32  valet;          /* status prior notus */
                    f32  x;              /* locus quadro priore */
                    f32  z;
                    b32  in_aere;
            PulvisMotus  motus;          /* quadro priore */
                    f32  celeritas_y;    /* in aere ultima */
                    f32  via;            /* a gressu ultimo */
                    i32  picta;          /* quadro ultimo */
                    i32  maxima;
} Pulvis;

/* statuas generum struere et particulas creare. FALSUM si memoria
 * deficit: pulvis nullus manet */
b32
pulvis_initiare (
     Pulvis* p,
    Piscina* piscina);

/* PULVIS_TERRA, _HARENA aut _SAXUM cuius color ad @rgb (sRGB,
 * 0 .. 255) proximus est */
s32
pulvis_genus_proximum (
    constans f32* rgb);

/* quoque quadro: pulvis ex motu corporis gradu ultimo, deinde tempus
 * promotum. @corpus NIHIL: persona abest, nihil emittitur. @genus:
 * solum sub corpore. @ventus: scaenae (flexio herbae). VERUM si
 * particulae vivunt */
b32
pulvis_curare (
                   Pulvis* p,
    constans PulvisCorpus* corpus,
                      s32  genus,
                      f32  aquae_altitudo,
                      f32  ventus,
                      s64  ms);

/* particulae vivae ut locatae. Redde: numerus scriptarum */
i32
pulvis_locare (
          Pulvis* p,
    StatuaLocata* locatae,
             i32  capacitas);

#endif /* PULVIS_H */
