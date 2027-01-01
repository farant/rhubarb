/* artes.h - ARTES glandis et arcus: arbores quarum nodos lusor punctis
 * emit, series servatae cum titulis, liber concursuum inventorum
 *
 * Regulae solae: neque pictura neque locus neque lima. Structura Artes
 * sine indicibus est: tuto copiatur, ergo una ex rebus personae est
 * quae inter mundum et hypogeum transeunt.
 *
 * ARBOR. Rami IACTUS_RAMI, in quoque ARTES_ORDINES nodi; nodus modus
 * iactus est (iactus.h) idemque numerus. Nodus superior inferiorem
 * eiusdem rami poscit. Omnia gratis redduntur, quandocumque.
 *
 * ARBOR ALTERA. Arcus (arcus.h) arborem suam habet, eiusdem formae.
 * Quidquid 'lusor' vocatur arborem elegit: numerus lusoris glandis eius
 * est, ARTES_ARCUS(lusor) arcus. Puncta non dividuntur: quisque lusor
 * in quaque arbore omnia impendit, ergo qui arcum temptat nihil
 * glandis amittit. Tertia, ARTES_ICTUS(lusor), ictuum comminus est
 * (ictus.h).
 *
 * SERVATAE. Series nodorum cum titulo ex verbis duobus, ut sine
 * clavibus (moderamine solo) nominari possit. Titulus primus ex nodis
 * ipsis fit. Arbores lusoris omnes tenet; quae vacua servata est
 * revocando non tangitur.
 *
 * LIBER. Concursus quos lusor invenit; ceteri indicium solum dant.
 *
 * USUS:
 *   artes_incipere(&a);
 *   exitus = artes_mutare(&a, ZEPHYRUM, IACTUS_FRIGIDA);
 *   iactus.modi[k] = a.nodi[k];
 *   artes_scribere(&a, linea);  ...  artes_legere(&a, linea);
 */
#ifndef ARTES_H
#define ARTES_H

/* <aedilis corpus="lib/artes.c"/> */

#include "latina.h"
#include "arcus.h"
#include "iactus.h"
#include "ictus.h"
#include "telum.h"

#define ARTES_ORDINES    III
#define ARTES_NODI       XXI
#define ARTES_LUSORES    II
#define ARTES_GENERA     III        /* glandis, arcus, ictuum */
#define ARTES_ARBORES    (ARTES_GENERA * ARTES_LUSORES)
#define ARTES_ARCUS(lusor)  ((lusor) + ARTES_LUSORES)
#define ARTES_ICTUS(lusor)  ((lusor) + II * ARTES_LUSORES)
#define ARTES_PUNCTA     I          /* initio; vide experientia.h */
#define ARTES_PUNCTA_ARBORIS  XXVIII    /* arbor tota */
#define ARTES_PUNCTA_SUMMA  (ARTES_GENERA * ARTES_PUNCTA_ARBORIS)
#define ARTES_SERVATAE   VIII
#define ARTES_VERBA      XVI        /* tituli: quot prima, quot altera */
#define ARTES_TITULUS_MAXIMUS  XXXII
#define ARTES_LINEA_MAXIMA     CCLVI

nomen structura {
    i32 nodi;                       /* vexilla; omnia 0: sedes
                                     * vacua */
    i32 arci;
    i32 ictus;
    i32 primum;                     /* verba tituli */
    i32 alterum;
} ArtesServata;

nomen structura {
             s32 initium;           /* puncta gratis data */
             s32 merita;            /* puncta parta: gradus ultra I */
             s32 experientia;       /* in gradum proximum iam collecta
                                     * (experientia.h); lineae artium
                                     * eam non tenent */
             i32 nodi[ARTES_ARBORES];
    ArtesServata servatae[ARTES_SERVATAE];
             i32 inventa;           /* vexilla ArtesConcursus */
             i32 tela[ARTES_LUSORES];   /* Telum (telum.h) in manu */
             i32 redditae;          /* vexilla lusorum quibus omnia
                                     * puncta reddita sunt; emptio
                                     * prima delet */
} Artes;

nomen enumeratio {
    ARTES_ADDITA = ZEPHYRUM,
    ARTES_ABLATA,                   /* cum superioribus */
    ARTES_PAUPER,                   /* puncta non sufficiunt */
    ARTES_CLAUSA                    /* inferior deest */
} ArtesExitus;

nomen enumeratio {
    ARTES_CONCURSUS_VAPOR = ZEPHYRUM,
    ARTES_CONCURSUS_FLAGRAT,
    ARTES_CONCURSUS_CONDUCIT,
    ARTES_CONCURSUS_EXSTINGUIT,
    ARTES_CONCURSUS_FRANGIT,
    ARTES_CONCURSUS_RUINA,          /* tres fractae intra secundam */
    ARTES_CONCURSUS_CATENA,         /* fulmen quattuor tangit */
    ARTES_CONCURSUS_TRIAS,          /* tria elementa in glande una */
    ARTES_CONCURSUS_HORTUS,         /* turris elementum iacit */
    ARTES_CONCURSUS_PROGENIES,      /* turris turrem gignit */
    ARTES_CONCURSUS_PILA,           /* quater crevit et tangit */
    ARTES_CONCURSUS_IN_AERE,        /* volantem tangit */
    ARTES_CONCURSUS_RECEPTAE,       /* tres captae intra secundam */
    ARTES_CONCURSUS_AMBAE_VIAE,     /* glacies et ignis relicta */
    ARTES_CONCURSUUM
} ArtesConcursus;

/* nodi nulli; tres series exempli gratia iam servatae */
vacuum
artes_incipere (
    Artes* a);

/* quot habeantur; quisque lusor tot habet, in OMNES arbores suas */
s32
artes_puncta (
    constans Artes* a);

/* puncta gratis: numerus mutari potest, deinde artes_conciliare. VERUM:
 * nodi alicuius mutati sunt */
b32
artes_initium_ponere (
    Artes* a,
      s32  initium);

/* lusor qui plus impendit quam habet omnia puncta recipit, arboribus
 * vacatis, et in 'redditae' notatur. POST lineas omnes lectas: puncta
 * olim in arbore quaque tota erant. VERUM: aliquis recepit */
b32
artes_conciliare (
    Artes* a);

/* punctum lusori utrique; FALSUM si arbores omnes iam emi possunt */
b32
artes_punctum_addere (
    Artes* a);

s32
artes_pretium (
    i32 nodus);

/* summa pretiorum */
s32
artes_sumptus (
    i32 nodi);

/* puncta in arbores omnes @lusoris (ZEPHYRUM aut I) impensa: quam
 * validus sit */
s32
artes_impensa (
    constans Artes* a,
               i32  lusor);

/* puncta nondum impensa: eadem in arboribus omnibus lusoris eiusdem.
 * @lusor: numerus arboris quilibet */
s32
artes_residua (
    constans Artes* a,
               i32  lusor);

b32
artes_habet (
    constans Artes* a,
               i32  lusor,
               i32  nodus);

/* quid artes_mutare faceret, nihil mutando */
ArtesExitus
artes_iudicare (
    constans Artes* a,
               i32  lusor,
               i32  nodus);

/* nodus emitur aut, si habetur, redditur */
ArtesExitus
artes_mutare (
    Artes* a,
      i32  lusor,
      i32  nodus);

vacuum
artes_reddere_omnes (
    Artes* a,
      i32  lusor);

/* nodi quicumque: sine inferiore aut ultra puncta omittuntur. Redde
 * vexilla quae manent */
i32
artes_ponere (
    Artes* a,
      i32  lusor,
      i32  nodi);

/* telum proximum, aut  prius, lusori in manum */
vacuum
artes_telum_mutare (
    Artes* a,
      i32  lusor,
      b32  retro);

/* arbores lusoris in sedem; vacuae sedem vacant. Titulus sedis occupatae
 * manet */
vacuum
artes_servare (
    Artes* a,
      i32  lusor,
      i32  sedes);

/* sedes aliquid tenet? */
b32
artes_servata_plena (
    constans ArtesServata* s);

/* arbores omnes pro servata mutantur, quatenus puncta sufficiunt.
 * FALSUM: sedes vacua */
b32
artes_revocare (
    Artes* a,
      i32  lusor,
      i32  sedes);

/* verbum primum per @primum gradus, alterum per @alterum */
vacuum
artes_titulum_mutare (
    Artes* a,
      i32  sedes,
      s32  primum,
      s32  alterum);

/* "Frosty Cannon"; @titulus ARTES_TITULUS_MAXIMUS capit. Vacua: "" */
vacuum
artes_titulus (
    constans Artes* a,
               i32  sedes,
         character* titulus);

/* VERUM si novum est */
b32
artes_invenire (
             Artes* a,
    ArtesConcursus  concursus);

b32
artes_inventum (
    constans Artes* a,
    ArtesConcursus  concursus);

/* Anglice: "Steam burst" */
constans character*
artes_concursus_titulus (
    ArtesConcursus concursus);

/* quid fiat: inventis */
constans character*
artes_concursus_descriptio (
    ArtesConcursus concursus);

/* ex quibus fiat: nondum inventis */
constans character*
artes_concursus_indicium (
    ArtesConcursus concursus);

/* linea una sine fine lineae; ARTES_LINEA_MAXIMA capit. Arcum NON tenet:
 * aedificationes quae arcum nesciunt lineam eandem legunt */
vacuum
artes_scribere (
    constans Artes* a,
         character* linea);

/* linea prava aut versionis alienae: FALSUM, @a intacta. Nodi leguntur
 * etiam si puncta non sufficiunt: vide artes_conciliare */
b32
artes_legere (
                 Artes* a,
    constans character* linea);

/* linea altera: arbores arcus, arcus in servatis, tela in manu */
vacuum
artes_arcum_scribere (
    constans Artes* a,
         character* linea);

/* POST artes_legere, quae arbores arcus vacuat et puncta ponit. Linea
 * prava aut versionis alienae: FALSUM, @a intacta */
b32
artes_arcum_legere (
                 Artes* a,
    constans character* linea);

/* linea tertia: arbores ictuum, ictus in servatis. Eadem lege ac linea
 * arcus: POST artes_legere */
vacuum
artes_ictus_scribere (
    constans Artes* a,
         character* linea);

b32
artes_ictus_legere (
                 Artes* a,
    constans character* linea);

#endif /* ARTES_H */
