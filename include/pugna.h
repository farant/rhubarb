/* pugna.h - PUGNA: certamen in conclavi, sine pictura et sine sono
 *
 * Athletae (I aut II) creaturas feriunt et ab eis feriuntur. Status
 * totus in structura una est: copiatur, confertur, servatur. Gradus
 * fixus semel per vocationem: status, mores et voluntates eadem eadem
 * dant ad bitum (sola + - * / et radix quadrata; nullus sinus).
 *
 * AXES: x, z planum, y sursum; solum y = 0. Aspectus (ante_x, ante_z):
 * unitas est.
 *
 * QUOQUE GRADU eventus novi in serie stant (ictus, vulnus, mors ...):
 * inde vocans sonat, micat, oculum quatit. Status ipse picturae satis
 * est: actus et tempus eius positurae respondent.
 *
 * GELU: percutiens et percussus soli haerent, cetera moventur.
 *
 * USUS:
 *   pugna_incipere(&p, &mores, 16.0f, 12.0f, I, semen);
 *   (vacuum)pugna_capsam_addere(&p, 3.0f, 2.0f, 1.5f, 1.5f);
 *   quoque gradu: pugna_gradi(&p, &mores, voluntates, PUGNA_DT);
 *       per (k = ZEPHYRUM; k < p.eventuum; k++) { p.eventus[k] ... }
 */
#ifndef PUGNA_H
#define PUGNA_H

/* <aedilis corpus="lib/pugna.c"/> */

#include "latina.h"
#include "collisio.h"
#include "pugna_mores.h"
#include "sors.h"

#define PUGNA_DT          (1.0f / 60.0f)
#define PUGNA_ATHLETAE    II
#define PUGNA_CREATURAE   CCLVI     /* multiplex XXXII */
#define PUGNA_VEXILLA     (PUGNA_CREATURAE / XXXII)  /* bitum quaeque */
#define PUGNA_CAPSAE      XXXII
#define PUGNA_EVENTUS     CCLVI
#define PUGNA_DONA        VIII
/* scala sporae in undis */
#define PUGNA_SPORAE_SCALA 0.85f
#define PUGNA_NEMO        0xFFFFFFFFu

/* directio mundi (longitudo ad I) et bullae TENTAE; pressio in gradu
 * ipso agnoscitur */
nomen structura {
    f32 x;
    f32 z;
    b32 ictus;
    b32 saltus;
    b32 fuga;
} PugnaVoluntas;

nomen enumeratio {
    PUGNA_LIBER = ZEPHYRUM,      /* stat, currit, volat */
    PUGNA_FERIT,
    PUGNA_FUGIT,
    PUGNA_PENDET,                /* impressio: ante casum */
    PUGNA_CADIT,
    PUGNA_IMPRESSIT,             /* impressio: in solo */
    PUGNA_LAESUS,
    PUGNA_IACET
} PugnaActus;

nomen structura {
           f32 x;
           f32 y;
           f32 z;
           f32 vx;
           f32 vy;
           f32 vz;
           f32 ante_x;
           f32 ante_z;
    PugnaActus actus;
           f32 tempus;           /* in actu */
           i32 ictus;            /* index catenae */
           b32 percussit;        /* ictus iam tulit */
           i32 meta;             /* creatura petita aut PUGNA_NEMO */
           f32 portata;          /* ad ictus distantiam additur;
                                  * ludus ponit, 0 solita */
           f32 iter;             /* ad metam hoc ictu iam factum */
           b32 in_solo;
           s32 vita;
           f32 gelu;
           f32 tutum;
           f32 fugae_mora;
           f32 petit_ictum;      /* memoria bullarum, residua */
           f32 petit_saltum;
           f32 petit_fugam;
           b32 prior_ictus;      /* bulla gradu priore */
           b32 prior_saltus;
           b32 prior_fuga;
           i32 series;           /* ictus continui */
           f32 seriei_tempus;
           b32 alienus;          /* liberum vocans movet: x, y, z,
                                  * ante, in_solo ante gradum scribit;
                                  * pugna eum nec movet nec tollit */
           f32 solum;            /* altitudo soli sub pedibus */
                                 /* AUCTUS: vocans ponit; omnia 0
                                  * motum solitum relinquunt */
           i32 fugae_additae;    /* fugae ultra solitam, summa */
           i32 fugae_paratae;    /* ex eis nunc plenae */
           f32 fugae_refectio;   /* secundae donec una redeat */
           i32 saltus_additi;    /* in aere, ultra solitos */
           i32 saltus_usi;       /* ex quo solum reliquit */
           f32 saltus_auctus;    /* pars altitudinis: 1 duplicat */
           f32 cursus_auctus;    /* pars celeritatis: 1 duplicat */
           b32 natat;            /* pictori: vocans ponit; pugna
                                  * ipsa aquam non novit */
                                 /* AUCTUS ICTUUM (ictus.h): item */
           f32 ictus_longior;    /* unitates distantiae additae */
           f32 ictus_latior;     /* gradus dimidio angulo additi */
           b32 finis_circumit;   /* ultimus catenae undique ferit */
           i32 ictus_additi;     /* catena longior */
           b32 catena_perpetua;  /* post ultimum denuo incipit */
           f32 finis_tollit;     /* celeritas sursum; 0: solita */
           b32 finis_quatit;     /* ultimus etiam solum quatit */
           f32 impressio_aucta;  /* pars radii: 1 duplicat */
                                 /* pugna scribit: */
           i32 ictus_ordo;       /* quotus in catena, a ZEPHYRUM */
           i32 percussae[PUGNA_VEXILLA];
                                 /* vexilla creaturarum quas hoc gradu
                                  * ipse percussit */
} PugnaAthleta;

nomen enumeratio {
    PUGNA_LIMAX = ZEPHYRUM,
    PUGNA_SPORA,
    PUGNA_GENERA
} PugnaGenus;

nomen enumeratio {
    PUGNA_NASCITUR = ZEPHYRUM,   /* desuper cadit */
    PUGNA_QUIESCIT,
    PUGNA_COMPRIMITUR,           /* ante saltum */
    PUGNA_SALIT,
    PUGNA_ADMONET,               /* ictum ostendit */
    PUGNA_IRRUIT,
    PUGNA_RESPIRAT,              /* post impetum */
    PUGNA_DOLET,
    PUGNA_PARTITUR,              /* post gelu in duas */
    PUGNA_MORITUR,
    PUGNA_AMBULAT,               /* spora: in anulo */
    PUGNA_TIMET,                 /* spora ultima: fugit */
    PUGNA_MUTATUR,               /* spora mitis in iratam vertitur */
    PUGNA_REVERTITUR             /* irata in mitem; deinde fugit */
} PugnaMotus;

/* quid creatura patiatur: vocans ponit, pictor legit; pugna ipsa non
 * respicit */
nomen enumeratio {
    PUGNA_AFFECTUS_NULLUS = ZEPHYRUM,
    PUGNA_AFFECTUS_FRIGET,
    PUGNA_AFFECTUS_RIGET,
    PUGNA_AFFECTUS_ARDET,
    PUGNA_AFFECTUS_STUPET
} PugnaAffectus;

nomen structura {
           b32 adest;
           i32 id;               /* per pugnam unicum, ab I */
    PugnaGenus genus;
           f32 scala;
           f32 x;
           f32 y;
           f32 z;
           f32 vx;
           f32 vy;
           f32 vz;
           f32 ante_x;
           f32 ante_z;
    PugnaMotus motus;
           f32 tempus;           /* in motu */
           f32 mora;             /* usque ad saltum aut impetum */
           s32 vita;
           f32 gelu;
           f32 candor;           /* secundae albae residuae */
           f32 tarditas;         /* vocans ponit; pars temporis eius
                                  * ablata: 0 ut solet, 1 rigida stat */
    PugnaAffectus affectus;
              b32 irata;            /* spora: mitis non oppugnat */
              b32 tetigit;          /* hoc impetu iam laesit */
              f32 solum;            /* altitudo soli sub ea */
           /* quae vocans post additionem scribit; ZEPHYRUM: ut in
            * conclavi, hostem semper petit */
           b32 dormit;           /* stat, neminem petit */
           b32 ducitur;          /* (dux_x, dux_z) pro hoste petit,
                                  * interim non oppugnat */
           f32 dux_x;
           f32 dux_z;
           f32 visus;            /* hostem intra hanc videt; 0:
                                  * semper */
           f32 visus_finis;      /* visum ultra hanc obliviscitur */
           f32 vagatio;          /* sine hoste: radius circa sedem quo
                                  * vagatur; 0: stat */
           f32 sedes_x;
           f32 sedes_z;
           b32 vidit;            /* hostem nunc videt */
           f32 via_x;            /* quo vagans proxime salit */
           f32 via_z;
           b32 aliena;           /* ingens: vocans movet et vitam eius
                                  * curat; ictus hic tantum colliguntur
                                  * donec vocans delet */
           i32 accepti;          /* quot ictus */
           s32 acceptum;         /* summa damni */
} PugnaCreatura;

/* cor in solo: tangens sanatur */
nomen structura {
    b32 adest;
    f32 x;
    f32 y;
    f32 z;
    f32 tempus;                  /* residuum */
} PugnaDonum;

nomen enumeratio {
    PUGNA_EVENTUS_VIBRAT = I,    /* ictus coepit; vis: index catenae */
    PUGNA_EVENTUS_PERCUTIT,      /* creatura percussa; vis: damnum */
    PUGNA_EVENTUS_PARTITUR,
    PUGNA_EVENTUS_MORITUR,
    PUGNA_EVENTUS_NASCITUR,      /* creatura solum tetigit */
    PUGNA_EVENTUS_SALIT,
    PUGNA_EVENTUS_DESCENDIT,
    PUGNA_EVENTUS_FUGIT,
    PUGNA_EVENTUS_PENDET,
    PUGNA_EVENTUS_IMPRIMIT,      /* vis: quot percussit */
    PUGNA_EVENTUS_LIMAX_SALIT,
    PUGNA_EVENTUS_ADMONET,
    PUGNA_EVENTUS_IRRUIT,
    PUGNA_EVENTUS_LAEDITUR,      /* athleta; vis: damnum */
    PUGNA_EVENTUS_CECIDIT,
    PUGNA_EVENTUS_UNDA,          /* vis: numerus undae ab I */
    PUGNA_EVENTUS_VICTORIA,
    PUGNA_EVENTUS_DONUM,         /* cor apparet */
    PUGNA_EVENTUS_SANAT,         /* athleta cor cepit; vis: vita */
    PUGNA_EVENTUS_MUTATUR,       /* sporae omnes simul: semel */
    PUGNA_EVENTUS_REVERTITUR,
    PUGNA_EVENTUS_EXPLODIT       /* vis: radius; pugna ipsa non dat */
} PugnaEventusGenus;

nomen structura {
    PugnaEventusGenus genus;
                  i32 index;     /* athleta aut creatura */
                  f32 x;
                  f32 y;
                  f32 z;
                  f32 ante_x;        /* directio */
                  f32 ante_z;
                  f32 vis;
} PugnaEventus;

nomen enumeratio {
    PUGNA_PUGNATUR = ZEPHYRUM,
    PUGNA_VICTA,                 /* undae omnes victae */
    PUGNA_PERDITA                /* athletae omnes iacent */
} PugnaExitus;

/* SOLUM VERUM (colles, ripae) pro conclavi plano: vocans dat.
 *
 * movere: corpus, pedibus in (*x, *y, *z), motum temptat; quantum licet
 * scribit; redde VERUM si in solo stat. Qui in solo stabat nec sursum
 * movetur solum per clivum sequitur.
 * solum: altitudo soli in (x, z); FALSUM (nihil scriptum): nullum */
nomen structura {
    vacuum* contextus;
    b32 (*movere) (
        vacuum* contextus,
           b32  athleta,
           f32* x,
           f32* y,
           f32* z,
           f32  radius,
           f32  altitudo,
           f32  motus_x,
           f32  motus_y,
           f32  motus_z);
    b32 (*solum) (
        vacuum* contextus,
           f32  x,
           f32  z,
           f32* y);
} PugnaTerra;

nomen structura {
              f32 latitudo;      /* conclavis, centro in origine */
              f32 profunditas;
     PugnaAthleta athletae[PUGNA_ATHLETAE];
              i32 athletarum;
    PugnaCreatura creaturae[PUGNA_CREATURAE];
              i32 id_proximum;
       PugnaDonum dona[PUGNA_DONA];
    CollisioCapsa capsae[PUGNA_CAPSAE];
              i32 capsarum;
     PugnaEventus eventus[PUGNA_EVENTUS];
              i32 eventuum;
             Sors sors;
              i32 unda;          /* ab I; 0: nondum */
              f32 undae_mora;
      PugnaExitus exitus;
              i32 passus;
              b32 sine_undis;    /* nec undae nec exitus */
              f32 pax;           /* secundae: nulla creatura quemquam
                                  * videt */
    constans PugnaTerra* terra;  /* NIHIL: conclave planum */
} Pugna;

/* conclave vacuum cum solo et muris quattuor; unda prima post moram
 * venit. @athletarum I aut II */
vacuum
pugna_incipere (
                  Pugna* pugna,
    constans PugnaMores* mores,
                    f32  latitudo,
                    f32  profunditas,
                    i32  athletarum,
                    i64  semen);

/* pugna in terra vera: nec conclave nec undae. @terra vivat dum pugna
 * vivit. Athletae et creaturae ubi vocans ponit */
vacuum
pugna_in_terra_incipere (
                  Pugna* pugna,
    constans PugnaMores* mores,
    constans PugnaTerra* terra,
                    i32  athletarum,
                    i64  semen);

/* FUGA EXTRA PUGNAM (solum a latere): leges eaedem, corpus vocantis.
 * pugna_fugam_sumere: solita, aut dum ea reficitur una ex additis;
 * @additam: ex additis solis. FALSUM: nulla parata. Post fugam vocans
 * athleta->fugae_mora = mores->fuga_mora ponit */
b32
pugna_fugam_sumere (
    constans PugnaMores* mores,
           PugnaAthleta* athleta,
                    b32  additam);

/* gradu quoque: mora decrescit, additae redeunt */
vacuum
pugna_fugas_reficere (
    constans PugnaMores* mores,
           PugnaAthleta* athleta,
                    f32  dt);

/* cum auctu cursus */
f32
pugna_fugae_celeritas (
      constans PugnaMores* mores,
    constans PugnaAthleta* athleta);

/* qui iacet surgit: vita plena, tutus @tutum secundas */
vacuum
pugna_athletam_erigere (
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  index,
                    f32  tutum);

/* columna aut murus in conclavi, centro (x, z). FALSUM: series plena */
b32
pugna_capsam_addere (
    Pugna* pugna,
      f32  x,
      f32  z,
      f32  latitudo,
      f32  profunditas);

/* index creaturae novae in solo quietae; PUGNA_NEMO si plena */
i32
pugna_creaturam_addere (
                  Pugna* pugna,
    constans PugnaMores* mores,
             PugnaGenus  genus,
                    f32  scala,
                    f32  x,
                    f32  z);

/* gradus unus. @voluntates: una per athletam. Post exitum mundus
 * adhuc movetur, undae novae non veniunt */
vacuum
pugna_gradi (
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntates,
                       f32  dt);

/* damnum aliunde quam a creatura pugnae (unda soli, saxum, dolium).
 * Eadem lege tutus est: FALSUM si tangi non potest. @ad_x, @ad_z:
 * directio impulsus, unitas */
b32
pugna_athletam_ferire (
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  index,
                    s32  damnum,
                    f32  ad_x,
                    f32  ad_z);

/* idem in creaturam, sine percussore. FALSUM si non vivit */
b32
pugna_creaturam_percutere (
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  index,
                    s32  damnum,
                    f32  ad_x,
                    f32  ad_z,
                    f32  impulsus);

/* corpus creaturae alienae movere, capsis aut terra coercente, ut
 * creaturae pugnae moventur. Redde: in solo stat */
b32
pugna_corpus_movere (
    constans Pugna* pugna,
               f32* x,
               f32* y,
               f32* z,
               f32  radius,
               f32  altitudo,
               f32  motus_x,
               f32  motus_y,
               f32  motus_z);

/* distantia et angulus (dimidius, gradus) ictus quem athleta nunc fert,
 * auctibus inclusis. Angulus CLXXX: undique */
f32
pugna_ictus_distantia (
      constans PugnaMores* mores,
    constans PugnaAthleta* athleta);

f32
pugna_ictus_angulus (
      constans PugnaMores* mores,
    constans PugnaAthleta* athleta);

f32
pugna_impressionis_distantia (
      constans PugnaMores* mores,
    constans PugnaAthleta* athleta);

/* ictus catenae ultimus est? */
b32
pugna_ictus_ultimus (
    constans PugnaAthleta* athleta);

/* creaturae vivae (morientes non numerantur) */
i32
pugna_vivae (
    constans Pugna* pugna);

/* athleta hoc gradu ipse ullam percussit? */
b32
pugna_ulla_percussa (
    constans PugnaAthleta* athleta);

/* status totus in numero uno: cursus iterum actus confertur */
i32
pugna_signatura (
    constans Pugna* pugna);

#endif /* PUGNA_H */
