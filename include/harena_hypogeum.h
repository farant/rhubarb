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
 * Origo mundi in medio soli est: x = x soli - HYPOGEUM_COLUMNAE * VI.
 * Status copiari potest; eadem data eundem cursum dant.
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
#include "hypogeum.h"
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

nomen structura {
    b32 adest;                    /* cubiculum saltem unum tangit */
    b32 secundum_x;
    f32 x;                        /* medium, in mundo */
    f32 z;
    s32 a;                        /* cubiculum versus -; NULLUM */
    s32 b;                        /* versus + */
    b32 ostium;
    b32 porta;
} HarenaMurus;

nomen structura {
    i32 id;                       /* creaturae in pugna; 0: abest */
    b32 victa;
} HarenaIncola;

nomen structura {
           Hypogeum solum;
    HypogeumIncolae incolae;
       HarenaIncola status[HYPOGEUM_INCOLAE_MAXIMI];
                i64 semen;
                s32 descensus;
                b32 visa[HYPOGEUM_CUBICULA_MAXIMA];
                s32 cubiculum;    /* lusoris primi; ultimum notum */
                s32 cubiculum_socii;  /* secundi; NULLUM si abest */
                f32 levatio;      /* secundae ex quo alter levatur */
                b32 clavis;       /* capta */
                b32 porta;        /* aperta */
                i32 portae_capsa;
                f32 portae_tempus;    /* secundae ex quo aperta */
                b32 obstat;       /* ad portam sine clave stat */
                b32 trochlea;     /* mota: rudera sublata */
                i32 ruderum_capsa;
                f32 trochleae_tempus; /* secundae ex quo mota */
                b32 ruderibus;    /* ad scalam obrutam stat */
                i32 transitus;    /* gradus descensus residui */
} HarenaHypogeum;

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

/* athleta quem machina per solum regit: pugnat, clavem petit, portam,
 * scalam. Pro probationibus et spectaculo */
PugnaVoluntas
harena_hypogeum_automaton (
    constans HarenaHypogeum* h,
             constans Pugna* pugna,
                        i32  athleta);

#endif /* HARENA_HYPOGEUM_H */
