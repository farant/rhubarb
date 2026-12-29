/* missilia.h - MISSILIA in pugna: quae iacta volant, cadunt, resiliunt,
 * et TURRES quae ubi ceciderunt crescunt
 *
 * Iactus formam (iactus.h) secum fert: quid faciat ex numeris eius
 * legitur, modi hic ignoti sunt. Damna per leges communes pugnae dantur
 * (pugna_creaturam_percutere); athletae numquam laeduntur.
 *
 * VOLATUS. Arcus humilis ad locum petitum. Hostis in via tangitur;
 * muri et solum per terram pugnae sistunt (corpus totum iter percurrit,
 * ergo murus tenuis non transitur), hiatus transvolatur, et quod in eum
 * cadit perit. Ubi rumpitur, omnes in area feriuntur ad quos via patet.
 *
 * SALTUS. Post hostem aut solum ad hostem alium propinquum salit, si
 * nullus est recta pergit; a muro repercutitur.
 *
 * REDITUS (IACTUS_REDITUS). Ubi iter finitum est, ad lusorem recta
 * redit, tactos in via ferit; qui eam capit nuntiatur (RECIPITUR).
 * Murus eam sistit.
 *
 * TURRIS ubi ultimum cecidit crescit, hostes propinquos eadem forma
 * petit (sed ipsa turres non gignit, nisi IACTUS_GERMEN supra 1),
 * deinde marcescit. Plures quam
 * MISSILIA_TURRES_LUSORIS: vetustissima cedit.
 *
 * SAGITTA (IACTUS_RECTA, arcus.h). Recta volat quoad portata sinit;
 * hostem quemque semel tangit, transit (PENETRAT) aut secum fert
 * (TRAHIT) et muro affigit (FIGIT). A muro resilit et finditur
 * (FRAGMENTA), ad hostes flectitur (QUAERIT), in fine pluit (PLUVIA)
 * aut dissilit (SCINTILLAE). Quae muro haeret paulum manet.
 *
 * Status totus in structura est; idem cursus eadem dat ad bitum (sola
 * + - * / et radix quadrata).
 *
 * USUS:
 *   missilia_incipere(&m);                 locus novus quoque
 *   missilia_iacere(&m, &forma, ZEPHYRUM, x, y, z, ad_x, ad_z);
 *   post pugna_gradi:
 *   missilia_gradi(&m, &pugna, &pugna_mores, PUGNA_DT);
 *       per (k = ZEPHYRUM; k < m.eventuum; k++) { m.eventus[k] ... }
 */
#ifndef MISSILIA_H
#define MISSILIA_H

/* <aedilis corpus="lib/missilia.c"/> */

#include "latina.h"
#include "iactus.h"
#include "pugna.h"
#include "pugna_mores.h"

#define MISSILIA_MAXIMA          LXIV
#define MISSILIA_TURRES          XVI
#define MISSILIA_TURRES_LUSORIS  VI
#define MISSILIA_EVENTUS         LXIV
#define MISSILIA_TACTAE          VIII    /* quas sagitta meminit */
#define MISSILIA_CAPTAE          IV      /* quas secum fert */
#define MISSILIA_HAERET          1.2f    /* secundae: ornatui */
#define MISSILIA_VITA_TURRIS     9.0f    /* secundae */
#define MISSILIA_CRESCIT         0.5f    /* antequam iacit */
#define MISSILIA_MARCET          0.6f    /* in fine */
#define MISSILIA_MORA_TURRIS     1.1f
#define MISSILIA_MANUS           0.9f    /* unde athleta iacit */

nomen structura {
            b32 adest;
            i32 lusor;
            b32 ex_turri;
    IactusForma forma;
            f32 x;               /* medium corporis imum */
            f32 y;
            f32 z;
            f32 prior_x;         /* gradu priore: pictori */
            f32 prior_y;
            f32 prior_z;
            f32 vx;
            f32 vy;
            f32 vz;
            f32 tempus;
            i32 saltus;          /* residui */
            i32 tacta;           /* id creaturae ultimae; 0 nulla */
            i32 crevit;          /* quot saltibus */
            b32 redit;           /* ad manum lusoris */
            /* sagittae solae */
            f32 iter;            /* spatium residuum */
            f32 laxum;           /* tantum infra se quoque tangit: in
                                  * plano petita */
            f32 mora;            /* supra 0: nondum adest */
            f32 fixa;            /* secundae residuae: muro haeret */
            i32 transit;         /* quot hostes adhuc transeat */
            i32 tactae[MISSILIA_TACTAE];   /* id */
            i32 tactarum;
            i32 captae[MISSILIA_CAPTAE];   /* id: portantur */
            i32 captarum;
} Missile;

nomen structura {
            b32 adest;
            i32 lusor;
    IactusForma forma;
            f32 x;
            f32 y;
            f32 z;
            f32 ante_x;
            f32 ante_z;
            f32 tempus;          /* aetas */
            f32 mora;            /* usque ad iactum proximum */
            f32 iecit;           /* secundae ex iactu ultimo */
} MissiliaTurris;

nomen enumeratio {
    MISSILIA_EVENTUS_IACTUM = ZEPHYRUM,
    MISSILIA_EVENTUS_RUMPITUR,   /* vis: area */
    MISSILIA_EVENTUS_RESILIT,    /* a muro */
    MISSILIA_EVENTUS_GERMINAT,
    MISSILIA_EVENTUS_MARCESCIT,
    MISSILIA_EVENTUS_RECIPITUR,  /* lusor glandem reducem cepit */
    MISSILIA_EVENTUS_FIGITUR,    /* muro affixae; vis: quot */
    MISSILIA_EVENTUUM_GENERA
} MissiliaEventusGenus;

nomen structura {
    MissiliaEventusGenus genus;
                     f32 x;
                     f32 y;
                     f32 z;
                     f32 vis;
                     i32 lusor;
                     b32 ex_turri;
             IactusForma forma;  /* rei quae rumpitur */
} MissiliaEventus;

/* creatura a re quae rumpitur percussa: vocans quod praeterea forma
 * portat (elementa) dat */
nomen structura {
            i32 index;
            i32 lusor;
            b32 ex_turri;
            i32 crevit;          /* saltibus quot glans creverit */
            b32 in_aere;         /* creatura iam volabat */
    IactusForma forma;
} MissiliaTactus;

nomen structura {
            Missile volantia[MISSILIA_MAXIMA];
     MissiliaTurris turres[MISSILIA_TURRES];
    MissiliaEventus eventus[MISSILIA_EVENTUS];   /* gradus huius */
                i32 eventuum;
     MissiliaTactus tacti[MISSILIA_EVENTUS];     /* gradus huius */
                i32 tactorum;
} Missilia;

vacuum
missilia_incipere (
    Missilia* m);

/* eventus gradus prioris delere: ante iactus novos */
vacuum
missilia_eventus_vacare (
    Missilia* m);

/* omnes res formae ex (@x, @y, @z) versus locum (@x + @ad_x, @y_solum,
 * @z + @ad_z), portata coercita. FALSUM: nulla sedes libera */
b32
missilia_iacere (
                Missilia* m,
    constans IactusForma* forma,
                     i32  lusor,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  y_solum,
                     f32  ad_x,
                     f32  ad_z);

/* directione (@ad_x, @ad_y, @ad_z), longitudine I, in spatio: ubi
 * oculus * dirigit. Sagitta recta it et sursum deorsumque petit; glans eadem
 * celeritate emissa cadit. FALSUM: nulla sedes libera */
b32
missilia_dirigere (
                Missilia* m,
    constans IactusForma* forma,
                     i32  lusor,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  ad_x,
                     f32  ad_y,
                     f32  ad_z);

/* creatura vigilans et infesta, proxima intra @distantiam, ad quam via
 * patet; @praeter: id omittenda aut 0. PUGNA_NEMO si nulla */
i32
missilia_hostem_quaerere (
    constans Pugna* pugna,
               f32  x,
               f32  y,
               f32  z,
               f32  distantia,
               i32  praeter);

vacuum
missilia_gradi (
               Missilia* m,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    f32  dt);

nomen structura {
    f32 x;
    f32 y;
    f32 z;
} MissiliaPunctum;

/* via rei @index formae, muris et solo solis coercitis (hostes non
 * spectantur), usque ad casum primum. Puncta gradibus aequis; ultimum
 * locus casus est. Redde: quot scripta. @cadit: FALSUM si in hiatum */
i32
missilia_praevidere (
           constans Pugna* pugna,
     constans IactusForma* forma,
                      i32  index,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  y_solum,
                      f32  ad_x,
                      f32  ad_z,
          MissiliaPunctum* puncta,
                      i32  capacitas,
                      b32* cadit);

/* magnitudo turris 0 .. 1: crescit, stat, marcescit */
f32
missilia_turris_pars (
    constans MissiliaTurris* turris);

/* status in numero uno: cursus iterum actus confertur */
i32
missilia_signatura (
    constans Missilia* m);

#endif /* MISSILIA_H */
