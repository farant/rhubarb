/* pugna_mores.h - MORES PUGNAE: omnes numeri quibus certamen temperatur
 *
 * Unitates mundi (persona circa 1.6 alta), secundae, gradus angulorum.
 * Quodque artificium quod manus sentit (gelu, auxilium, memoria
 * bullarum) per numerum suum tollitur: 0 = nullum.
 * In tabula communi: pugna_constitutio.h.
 */
#ifndef PUGNA_MORES_H
#define PUGNA_MORES_H

/* <aedilis corpus="lib/pugna_mores.c"/> */

#include "latina.h"

#define PUGNA_ICTUUM  III            /* catena ictuum */

/* ictus unus catenae; tempora ab initio ictus */
nomen structura {
    f32 tempus;                      /* cum ferit */
    f32 catena;                      /* ex quo sequens incipit; 0:
                                      * ultimus */
    f32 finis;
    s32 damnum;
    f32 distantia;                   /* quo usque ferit */
    f32 angulus;                     /* dimidium arcus */
    f32 impulsus;                    /* celeritas percusso data */
    f32 gelu;                        /* ambo tot secundas haerent */
    f32 gressus;                     /* iter sine meta */
} PugnaMosIctus;

nomen structura {
    /* athleta: motus */
    f32 celeritas;
    f32 acceleratio;
    f32 gyrus;                       /* conversio, per secundam */
    f32 aer_celeritas;
    f32 aer_acceleratio;
    f32 saltus_vis;
    s32 saltus_aeris;                /* in aere, sine pinnis */
    f32 gravitas;
    /* fuga: impetus brevis quo periculum vitatur */
    f32 fuga_celeritas;
    f32 fuga_tempus;
    f32 fuga_mora;                   /* inter fugas */
    b32 fuga_transit;                /* per creaturas */
    b32 fuga_tuta;                   /* ictus eum non tangunt */
    /* athleta: vita */
    s32 vita;
    f32 tutum_tempus;                /* post vulnus */
    f32 laesus_tempus;
    f32 laesus_impulsus;
    /* manus */
    f32 memoria;                     /* bulla paulo ante pressa valet */
    f32 auxilium_distantia;          /* ictus ad proximum vertitur */
    f32 auxilium_angulus;
    f32 appulsus;                    /* spatium ad metam servatum */
    f32 appulsus_maximus;            /* iter summum ad metam */
    f32 exitus;                      /* pars ictus post quam cursu
                                      * exitur */
    PugnaMosIctus ictus[PUGNA_ICTUUM];
    /* impressio: ictus ex aere */
    b32 impressio;
    f32 impressio_altitudo;          /* infra hanc nulla */
    f32 impressio_mora;              /* pendet antequam cadat */
    f32 impressio_celeritas;
    f32 impressio_distantia;
    f32 impressio_prope;             /* intra hanc damnum plenum */
    s32 impressio_damnum;
    s32 impressio_damnum_procul;
    f32 impressio_impulsus;
    f32 impressio_gelu;
    f32 impressio_quies;
    /* limax */
    s32 limax_vita;
    s32 limax_vita_parva;
    b32 limax_partitur;
    f32 limax_scala_parva;
    f32 limax_mora;                  /* inter saltus */
    f32 limax_mora_varia;            /* sorte additur */
    f32 limax_compressio;            /* ante saltum */
    f32 limax_saltus;                /* tempus saltus */
    f32 limax_celeritas;
    f32 limax_conspectus;            /* intra hanc oppugnat */
    f32 limax_admonitio;             /* ictum ante ostendit */
    f32 limax_impetus;               /* tempus impetus */
    f32 limax_impetus_iter;
    f32 limax_quies;                 /* post impetum */
    s32 limax_damnum;
    f32 limax_laesa;                 /* percussa haeret */
    f32 limax_frictio;
    /* spora: anulo circumit, retro nititur, capite ferit */
    s32 spora_vita;
    f32 spora_celeritas;
    f32 spora_propior;               /* anulus quem servat */
    f32 spora_ulterior;
    f32 spora_conspectus;            /* hinc tota grex vertitur */
    f32 spora_mutatio;               /* secundae */
    f32 spora_reversio;
    f32 spora_mora;                  /* inter impetus */
    f32 spora_mora_varia;
    f32 spora_admonitio;
    f32 spora_impetus;
    f32 spora_impetus_iter;
    f32 spora_quies;
    s32 spora_damnum;
    f32 spora_laesa;
    b32 spora_timida;                /* ultima fugit */
    f32 spora_timoris_celeritas;
    /* donum: cor quod creatura mortua relinquit */
    f32 doni_sors;                   /* 0 .. I */
    f32 doni_tempus;
    s32 doni_vita;
    s32 oppugnantes;                 /* summa simul oppugnantium */
    /* undae */
    s32 undae;
    s32 sporarum;                    /* in unda pari; 0: nullae */
    f32 undarum_mora;
    /* fuga addita (PugnaAthleta.fugae_additae): secundae refectionis */
    f32 fugae_refectio;
} PugnaMores;

PugnaMores
pugna_mores_ordinarii (vacuum);

#endif /* PUGNA_MORES_H */
