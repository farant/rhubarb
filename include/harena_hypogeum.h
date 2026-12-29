/* harena_hypogeum.h - LUDUS PER SOLA: consilium soli (hypogeum.h) in
 * certamen (pugna.h) vertitur, sine pictura
 *
 * Lusor a scala incipit, clavem quaerit, portam aperit, trochleam in
 * cubiculo ultimo movet: haec rudera a scala cubiculi demersi tollit,
 * qua ad solum inferius descenditur. Pugna ipsa nihil de solo scit:
 * hic capsae ponuntur, creaturae per cubicula adduntur et excitantur,
 * res tanguntur.
 *
 * INCOLAE. Solum ea quae prope sunt in pugna adsunt (pugna paucas
 * tenet): cubiculum lusoris et per ostia vicina. Dormiunt donec lusor
 * intrat aut eas ferit; deserta iterum dormiunt.
 *
 * QUID MANEAT. Descendens vitam servat et HARENA_HYPOGEUM_REFECTIO
 * accipit; clavis solo suo servit. Qui cadit, a scala eiusdem soli
 * resurgit: cubicula visa, clavis, porta, trochlea manent, incolae
 * iterum distribuuntur.
 *
 * PROFUNDITAS. Solum quodque inferius plures incolas habet: vide
 * harena_hypogeum_mores_profundi.
 *
 * CUBICULA ADDITA voluntaria sunt. SACELLUM: ara semel omnes sanat.
 * THESAURUS: arca custodibus victis cor unum addit, usque ad finem
 * cursus. SALTUS: merces amuletum est, quod cadentem semel erigit.
 *
 * HIATUS. Qui infra labitur cor unum perdit et in locum ultimum tutum
 * redit. Creaturae in hiatum non cadunt. In CISTERNA hiatus aqua est:
 * qui incidit natat (sine ictu et fuga, sed intactus, et paulum post
 * exitum), nihil perdit, et contra oram humilem pergens ipse ascendit;
 * saltus ex aqua quoque licet.
 * Capsae omnes hic tenentur (pugna eas per PugnaTerra legit): series
 * pugnae non sufficit.
 *
 * DOLIA. Ictus aut impressio dolium accendit; post moram explodit,
 * creaturas laedit (et athletas, si mores volunt), dolia vicina brevi
 * post se accendit et pellit. Muri vim sistunt. Numeri in
 * HypogeumMores. Corpora eorum in HarenaDolia sunt (harena_dolia.h),
 * quae vocans dat; sine eis dolia stant, sed non accenduntur.
 *
 * SOLA ALIA. Si alia_per N > 0, solum N-um quodque ab alia_prima (nisi
 * aulam habeat: illa vincit) hic non struitur:
 * post scalam 'exspectat' fit et gradus nihil agit. Vocans viaticum
 * legit, ludum suum agit, harena_hypogeum_ex_viatico redit.
 *
 * Origo mundi in medio soli est: x = x soli - HYPOGEUM_COLUMNAE * VI.
 * Eadem data eundem cursum dant. Status copiari potest, sed corpora
 * doliorum communia manent: copia sola legatur, non agatur.
 *
 * DUO: qui cecidit surgit cum alter secundas duas iuxta eum stat;
 * longius quam HARENA_HYPOGEUM_DISTANTIA non discedunt (qui abit
 * sistitur, nemo trahitur); uno in scala ambo descendunt.
 *
 * USUS:
 *   harena_hypogeum_incipere(&h, &pugna, &mores, &incolarum, I, semen);
 *   quoque gradu: harena_hypogeum_gradi(&h, &pugna, &mores, &incolarum,
 *       voluntates, PUGNA_DT);
 *   post casum: harena_hypogeum_resurgere(&h, &pugna, &mores,
 *       &incolarum);
 */
#ifndef HARENA_HYPOGEUM_H
#define HARENA_HYPOGEUM_H

/* <aedilis corpus="lib/harena_hypogeum.c"/> */

#include "latina.h"
#include "gigantes.h"
#include "gigas.h"
#include "collisio.h"
#include "harena_dolia.h"
#include "hypogeum.h"
#include "hypogeum_partes.h"
#include "pugna.h"

#define HARENA_HYPOGEUM_LATUS      12.0f   /* cubiculi */
#define HARENA_HYPOGEUM_OSTIUM     3.0f    /* latitudo ostii */
#define HARENA_HYPOGEUM_MURUS      1.0f    /* crassitudo */
#define HARENA_HYPOGEUM_MURI       31      /* latera omnia craticulae */
#define HARENA_HYPOGEUM_REFECTIO   II      /* vita descendenti data */
#define HARENA_HYPOGEUM_TRANSITUS  36      /* gradus descensus */
#define HARENA_HYPOGEUM_DISTANTIA  20.0f   /* duorum, maxima */
#define HARENA_HYPOGEUM_LEVATIO    2.0f    /* secundae */
#define HARENA_HYPOGEUM_NULLUM     (-1)
#define HARENA_HYPOGEUM_CAPSAE     HARENA_DOLIA_CAPSAE
#define HARENA_HYPOGEUM_CELLAE     1728    /* XLVIII x XXXVI unitates */
#define HARENA_HYPOGEUM_CORDA      5       /* addita, maxima */
#define HARENA_HYPOGEUM_AMULETA    3
#define HARENA_HYPOGEUM_DOLIA      HARENA_DOLIA_MAXIMA
#define HARENA_HYPOGEUM_NUNTIUS    3.0f    /* secundae */

/* quid modo factum sit, lusori dicendum */
nomen enumeratio {
    HARENA_NUNTIUS_NULLUS = ZEPHYRUM,
    HARENA_NUNTIUS_SACELLUM,
    HARENA_NUNTIUS_ARCA,
    HARENA_NUNTIUS_AMULETUM,
    HARENA_NUNTIUS_SERVATUS,
    HARENA_NUNTIUS_GIGAS
} HarenaNuntius;

/* quod inter sola portatur */
nomen structura {
    s32 profunditas;              /* soli quod incipitur */
    i32 athletarum;
    s32 vita[PUGNA_ATHLETAE];
    s32 vita_addita;              /* corda maxima ultra mores */
    s32 amuleta;
} HarenaViaticum;

/* themata per sola vertuntur: cella, cisterna, caverna */
#define HARENA_HYPOGEUM_THEMATA  III
#define HARENA_HYPOGEUM_CISTERNA I
#define HARENA_HYPOGEUM_PALLIA   VI       /* themata, colore bis */
/* cisterna: superficies aquae (PARTES_AQUAE_LIBRA) et pedes natantis,
 * paulo altius quam in mundo ambulatoris, ut desuper videatur */
#define HARENA_HYPOGEUM_AQUA     (-0.4f)
#define HARENA_HYPOGEUM_NATANS   (HARENA_HYPOGEUM_AQUA - 0.85f)

nomen structura {
    b32 adest;                    /* cubiculum saltem unum tangit */
    b32 secundum_x;
    f32 x;                        /* medium, in mundo */
    f32 z;
    s32 a;                        /* cubiculum versus -; NULLUM */
    s32 b;                        /* versus + */
    b32 ostium;
    b32 porta;
    b32 amplum;                   /* murus deest: aula una */
} HarenaMurus;

nomen structura {
    i32 id;                       /* creaturae in pugna; 0: abest */
    b32 victa;
} HarenaIncola;

nomen structura {
           Hypogeum  solum;
    HypogeumIncolae  incolae;
       HarenaIncola  status[HYPOGEUM_INCOLAE_MAXIMI];
                i64  semen;
                s32  descensus;
                b32  visa[HYPOGEUM_CUBICULA_MAXIMA];
                s32  cubiculum;    /* lusoris primi; ultimum notum */
                s32  cubiculum_socii;  /* secundi; NULLUM si abest */
                f32  levatio;      /* secundae ex quo alter levatur */
                b32  clavis;       /* capta */
                b32  porta;        /* aperta */
                i32  portae_capsa;
                f32  portae_tempus;    /* secundae ex quo aperta */
                b32  obstat;       /* ad portam sine clave stat */
                b32  trochlea;     /* mota: rudera sublata */
                i32  ruderum_capsa;
                f32  trochleae_tempus; /* secundae ex quo mota */
                b32  ruderibus;    /* ad scalam obrutam stat */
                i32  transitus;    /* gradus descensus residui */
      CollisioCapsa  capsae[HARENA_HYPOGEUM_CAPSAE];
                i32  capsarum;
                 i8  cellae[HARENA_HYPOGEUM_CELLAE]; /* I: libera */
         PugnaTerra  terra;
                f32  tutus[PUGNA_ATHLETAE][III];
                s32  vita_addita;
                s32  amuleta;
                b32  sacellum;     /* iam sanavit */
                b32  thesaurus;    /* arca aperta */
                b32  merces;       /* capta */
                b32  ad_sacellum;  /* ad aram adhuc plenam stat */
                b32  custodes;     /* ad arcam stat, custodes vivunt */
      HarenaNuntius  nuntius;
                f32  nuntii_tempus;
       HarenaDolium  dolia[HARENA_HYPOGEUM_DOLIA];
                i32  doliorum;
                f32  dolii_radius; /* pictori: quo vis perveniat */
        HarenaDolia* corpora_doliorum;  /* harena_hypogeum_dolia_dare */
                i32  alia_per;     /* vocans ponit; 0: numquam */
                s32  alia_prima;   /* vocans ponit; ab hoc solo */
                s32  castra;       /* vocans ponit: quot sola ex C
                                   * mercatorem habeant; 0: nullum */
                b32 exspectat;    /* solum aliud a vocante agitur */
                /* vocans ponit post incipere; NIHIL: arena incolas
                 * solitos habet */
constans GigasMores* gigantis;
constans GigasMores* truces;       /* idem; NIHIL: lapideus semper */
           Gigantes  gigantes;     /* aulae trochleae custodes */
                b32  gigas_victus; /* omnes huius soli victi */
                i32  gigas_athletarum;
                b32  ad_gigantem;  /* ad trochleam, custos vivit */
} HarenaHypogeum;

/* quot truces aulam soli custodiant: ZEPHYRUM (gigas lapideus) in
 * arena prima, deinde unus, duo, tres */
i32
harena_hypogeum_trucum (
    s32 profunditas);

/* mores custodum soli praesentis; NIHIL: nulli */
constans GigasMores*
harena_hypogeum_custodis_mores (
    constans HarenaHypogeum* h);

/* mores ad profunditatem aucti: solo pari plures limaces, impari
 * plures sporae, usque ad fines hypogei */
HypogeumMores
harena_hypogeum_mores_profundi (
    constans HypogeumMores* mores,
                       s32  profunditas);

/* solum primum. FALSUM: solum strui non potest */
b32
harena_hypogeum_incipere (
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum,
                       i32  athletarum,
                       i64  semen);

/* lusor secundus accedit (iuxta primum) aut abit */
vacuum
harena_hypogeum_socium_ponere (
         HarenaHypogeum* h,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    b32  adest);

/* pallium soli, 0 .. HARENA_HYPOGEUM_PALLIA - 1; thema eius
 * residuum per HARENA_HYPOGEUM_THEMATA */
i32
harena_hypogeum_pallium (
    constans HarenaHypogeum* h);

/* VERUM: solum in lacu stat (cisterna) */
b32
harena_hypogeum_aquosum (
    constans HarenaHypogeum* h);

/* corda maxima: mores et addita */
s32
harena_hypogeum_vita (
    constans HarenaHypogeum* h,
        constans PugnaMores* mores);

/* locus mercedis in SALTU, in mundo; FALSUM: solum saltum non habet */
b32
harena_hypogeum_merces (
    constans HarenaHypogeum* h,
                        f32* x,
                        f32* y,
                        f32* z);

/* quid secum ferant. Si exspectat, profunditas soli alterius est */
vacuum
harena_hypogeum_viaticum (
    constans HarenaHypogeum* h,
             constans Pugna* pugna,
             HarenaViaticum* exitus);

/* omnes athletae iuxta ostium primum cubiculi ponuntur: spectaculis et
 * probationibus */
vacuum
harena_hypogeum_in_cubiculo (
    HarenaHypogeum* h,
             Pugna* pugna,
               s32  cubiculum);

/* solum novum ex viatico; HARENA_HYPOGEUM_REFECTIO hic datur */
b32
harena_hypogeum_ex_viatico (
             HarenaHypogeum* h,
                      Pugna* pugna,
        constans PugnaMores* mores,
     constans HypogeumMores* incolarum,
    constans HarenaViaticum* viaticum);

/* mercatores ex hoc solo inclusive: solum idem iterum struitur, quia
 * harena_hypogeum_incipere sine eis struit. @centesimae: vide 'castra' */
b32
harena_hypogeum_castra_sinere (
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum,
                       s32  centesimae);

/* post casum: solum idem, incolae novi, vita plena */
b32
harena_hypogeum_resurgere (
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum);

/* gradus unus, pugna inclusa; pugna nova est cum profunditas crescit */
vacuum
harena_hypogeum_gradi (
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum,
    constans PugnaVoluntas* voluntates,
                       f32  dt);

/* post incipere: corpora doliorum huic solo et omnibus sequentibus.
 * FALSUM: solum non capiunt */
b32
harena_hypogeum_dolia_dare (
    HarenaHypogeum* h,
       HarenaDolia* corpora);

/* dolia intra @radium loci accenduntur, ut ab ictu */
vacuum
harena_hypogeum_dolia_accendere (
            HarenaHypogeum* h,
                     Pugna* pugna,
    constans HypogeumMores* incolarum,
                       f32  x,
                       f32  z,
                       f32  radius);

/* dolium @index in fauces cadit (harena_fauces.h), aut in @situs redit,
 * aut devoratum sine vi abest */
vacuum
harena_hypogeum_dolium_demittere (
    HarenaHypogeum* h,
               i32  index);

b32
harena_hypogeum_dolium_reponere (
           HarenaHypogeum* h,
                      i32  index,
    constans CorporaSitus* situs);

/* res in solo stans, quam vocans regit (harena_machinae.h): capsa a
 * solo fundata ad @summum, @fixa etiam viis automati obstat. Solum
 * iterum structum eam perdit. Redde: index, aut HARENA_HYPOGEUM_CAPSAE
 * si plenum est */
i32
harena_hypogeum_rem_addere (
    HarenaHypogeum* h,
               f32  x,
               f32  z,
               f32  latitudo,
               f32  profunditas,
               f32  summum,
               b32  fixa);

/* summum rei mutare; qui in ea stant vocanti curandi sunt */
vacuum
harena_hypogeum_rem_movere (
    HarenaHypogeum* h,
               i32  index,
               f32  summum);

/* cubiculum ad locum mundi, muris @margo ablatis; NULLUM licet */
s32
harena_hypogeum_cubiculum (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z,
                        f32  margo);

/* medium cubiculi in mundo */
vacuum
harena_hypogeum_medium (
    constans HarenaHypogeum* h,
                        s32  cubiculum,
                        f32* x,
                        f32* z);

/* aula custodis tota in mundo: XII x XXIV, a solo
 * HYPOGEUM_ARENAE_MAGNAE XXIV x XXIV; ibi custodes duo aut tres
 * capiuntur. FALSUM: solum arenam non habet */
b32
harena_hypogeum_arenae_fines (
    constans HarenaHypogeum* h,
                        f32* minimum_x,
                        f32* maximum_x,
                        f32* minimum_z,
                        f32* maximum_z);

/* latus @index craticulae, 0 .. HARENA_HYPOGEUM_MURI - I */
HarenaMurus
harena_hypogeum_murus (
    constans HarenaHypogeum* h,
                        i32  index);

/* per ostium apertum iuncta? */
b32
harena_hypogeum_iuncta (
    constans HarenaHypogeum* h,
                        s32  a,
                        s32  b);

/* cubiculum videndum: visum, aut per ostium apertum a viso */
b32
harena_hypogeum_patet (
    constans HarenaHypogeum* h,
                        s32  cubiculum);

/* inter puncta nihil altius dolio stat? (quo explosio perveniat) */
b32
harena_hypogeum_linea_patet (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z,
                        f32  ad_x,
                        f32  ad_z);

/* athleta quem machina per solum regit: pugnat, clavem petit, portam,
 * scalam. Pro probationibus et spectaculo */
PugnaVoluntas
harena_hypogeum_automaton (
    constans HarenaHypogeum* h,
             constans Pugna* pugna,
                        i32  athleta);

#endif /* HARENA_HYPOGEUM_H */
