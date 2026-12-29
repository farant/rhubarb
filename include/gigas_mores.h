/* gigas_mores.h - MORES GIGANTIS: numeri certaminis cum hoste ingenti
 * (gigas.h), et nexus eorum in tabula communi "gigas.*"; trucis
 * "trux.*"
 *
 * Omnia dum luditur mutari possunt.
 */
#ifndef GIGAS_MORES_H
#define GIGAS_MORES_H

/* <aedilis corpus="lib/gigas_mores.c"/> */

#include "latina.h"
#include "constitutio.h"

nomen enumeratio {
    GIGAS_LAPIDEUS = ZEPHYRUM,   /* saxum, solum quassum, bracchium */
    GIGAS_TRUX                   /* clava, saltus, rotatus, cursus */
} GigasGenus;

nomen structura {
    f32 altitudo;                /* athleta: 1.6 */
    s32 vita;
    f32 vita_duorum;             /* cum duobus multiplicatur */
    f32 gradus_ii;               /* pars vitae ubi gradus II incipit */
    f32 gradus_iii;
    f32 festinatio;              /* per gradum: morae multiplicantur */
    f32 celeritas;               /* ambulandi */
    f32 gyrus;                   /* conversio, radiani per secundam */
    f32 quies;                   /* inter oppugnationes */
    /* extra occasionem ictus quisque summum hoc nocet; in occasione
     * multiplicatur */
    s32 damnum_clausi;
    f32 damnum_aperti;
    /* saxum iacit */
    f32 iactus_admonitio;
    f32 iactus_volatus;
    f32 iactus_radius;
    /* solum quatit: ictus ipse et undae super quas salitur */
    f32 quassus_admonitio;
    f32 quassus_radius;
    f32 undae_celeritas;
    f32 undae_altitudo;          /* pedes supra hanc tuti */
    f32 undae_mora;              /* inter undas */
    f32 haeret;                  /* pugni in solo haerent: occasio */
    s32 saxa_cadentia;           /* gradu III */
    /* bracchio verrit */
    f32 verrendi_admonitio;
    f32 verrendi_radius;
    f32 verrendi_quies;          /* occasio brevis */
    s32 damnum;                  /* athletae, omnis oppugnatio */
    s32 corda;                   /* gradu novo relicta */
    f32 moles;                   /* gigas_mores_augere: spatia certaminis
                                  * cum corpore crescunt. I; extra
                                  * tabulam */
    GigasGenus genus;            /* extra tabulam */
    /* TRUCIS solius. Clava in lineam ante eum cadit */
    f32 clavae_admonitio;
    f32 clavae_longitudo;
    f32 clavae_latitudo;         /* a media linea */
    f32 clavae_quies;            /* occasio */
    /* in locum signatum salit; a gradu II unda sequitur */
    f32 saltus_admonitio;
    f32 saltus_volatus;
    f32 saltus_radius;
    f32 saltus_spatium;          /* quousque salit */
    f32 saltus_quies;            /* occasio */
    /* cum clava gyrans petit; deinde vertigo, occasio magna */
    f32 rotatus_admonitio;
    f32 rotatus_tempus;
    f32 rotatus_celeritas;
    f32 rotatus_radius;
    f32 vertigo;
    /* per lineam currit; murus eum obstupefacit */
    f32 cursus_admonitio;
    f32 cursus_celeritas;
    f32 cursus_latitudo;         /* a media linea */
    f32 cursus_spatium;
    f32 stupor;                  /* occasio magna */
    /* plures simul (gigantes.h): vita cuiusque multiplicatur */
    f32 vita_binorum;
    f32 vita_ternorum;
} GigasMores;

GigasMores
gigas_mores_ordinarii (vacuum);

/* TRUX: clavam gerit, celerior et durior quam lapideus */
GigasMores
trux_mores_ordinarii (vacuum);

/* idem gigas @moles-plo maior: corpus et quidquid ferit pari ratione
 * crescunt; admonitiones, volatus et gressus radice eius lentiores aut
 * longiores, ut effugere tempus sit. Altitudo undae et vita eaedem
 * manent: persona non altius salit */
vacuum
gigas_mores_augere (
    constans GigasMores* mores,
                    f32  moles,
             GigasMores* exitus);

/* modulum "gigas" instituere et @mores (ordinarios) ligare */
b32
gigas_mores_instituere (
         Constitutio* tabula,
          GigasMores* mores,
    ConstitutioCausa* causa);

/* idem modulo "trux" */
b32
trux_mores_instituere (
         Constitutio* tabula,
          GigasMores* mores,
    ConstitutioCausa* causa);

#endif /* GIGAS_MORES_H */
