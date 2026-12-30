/* aliger.h - ALIGER: machina volans pedibus acta (birota alata). Motus
 * eius in aere et in solo, sine pictura, sine persona, sine loco certo
 *
 * CELERITAS est moneta: descendens eam colligit, ascendens expendit.
 * Tarda prora leniter cadit et machina iterum labitur. Pedes ALAS
 * QUATIUNT: quisque ictus alarum propellit, sed VIGOREM consumit, qui
 * labendo redit. Ergo semper altius ire non licet, sed volatus semper
 * produci potest.
 *
 * Inclinata in latus vertitur; versura acris celeritatem paulum
 * minuit. TERRA mitis est: prope solum prora ipsa levatur, machina
 * rotis tangit et volvitur. Rupes eam repellit, non frangit. In solo
 * pedes rotas agunt; satis celer (aut de crepidine) volat.
 *
 * Anguli in gradibus: facies 0 = +z, crescit versus +x (ut
 * MundusCorpus); dextrorsum ergo facies DECRESCIT.
 *
 * Motus per gradus aequos (ALIGER_GRADUS) computatur, cum sinu domus:
 * eadem iussa eundem volatum dant.
 *
 * USUS:
 *   aliger_initiare(&a, NIHIL);
 *   aliger_ponere(&a, x, y, z, facies);
 *   quoque gradu:
 *     v.latus, v.prora, v.pedalat, v.frenat = ...;
 *     aliger_gradi(&a, &campus, &v, dt);
 *   a.x a.y a.z (imae rotae), a.facies, a.prora, a.volutatio
 */

#ifndef ALIGER_H
#define ALIGER_H

/* <aedilis corpus="lib/aliger.c"/> */

#include "latina.h"

#define ALIGER_GRADUS   0.0083333333f   /* secundae */

/* superficies summa in (x, z); *aqua: aquae est. FALSUM: nihil notum
 * (altitudo prior manet) */
nomen b32 (*AligerTerraFunctio) (
    vacuum* datum,
       f32  x,
       f32  z,
       f32* y,
       b32* aqua);

/* MOLLE (coma arboris) circa punctum: normalis unitaria foras, *altum
 * quantum intus sit. FALSUM: nihil tangitur */
nomen b32 (*AligerMolleFunctio) (
    vacuum* datum,
       f32  x,
       f32  y,
       f32  z,
       f32  normalis[III],
       f32* altum);

nomen structura {
    AligerTerraFunctio  terra;
                vacuum* datum;
    AligerMolleFunctio  molle;         /* NIHIL: nihil molle */
                vacuum* molle_datum;
} AligerCampus;

nomen structura {
    f32 latus;          /* -1 sinistra .. 1 dextra */
    f32 prora;          /* -1 deorsum .. 1 sursum */
    b32 pedalat;        /* alas quatit; in solo rotas agit */
    b32 frenat;         /* in solo rotas tenet; in aere tardat */
} AligerVoluntas;

nomen structura {
    f32 celeritas;           /* labentis, sine iussis */
    f32 gravitas;            /* quam cito descensus acceleret */
    f32 lapsus;              /* gradus infra planum, sine iussis */
    f32 ascensus;            /* gradus: prora summa */
    f32 descensus;           /* gradus: prora ima */
    f32 alacritas;           /* quam cito prora sequatur */
    f32 volutatio;           /* gradus: in latus maxima */
    f32 volutationis_alacritas;
    f32 versura;             /* gradus per s, plene inclinatae */
    f32 versurae_tractus;    /* quantum versura tractum augeat */
    f32 tarditas;            /* infra hanc celeritatem prora cadit */
    f32 impulsus;            /* acceleratio media alarum */
    f32 pedalis_ascensus;    /* gradus: prora dum alae quatiuntur */
    f32 ictus;               /* ictus alarum per s */
    f32 vigoris_tempus;      /* secundae ad vigorem consumendum */
    f32 vigoris_reditus;     /* secundae ad eum reficiendum */
    f32 lenitas;             /* 0 .. 1: quantum prope solum prora
                              * sponte levetur */
    f32 soli_celeritas;      /* rotis, pedibus actis */
    f32 soli_acceleratio;
    f32 levatio;             /* hac celeritate a solo surgit */
} AligerMores;

/* status gradus prioris, ut quadrum inter gradus pingatur */
nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 facies;
    f32 clivus;
    f32 prora;
    f32 volutatio;
    f32 ictus;
    f32 pedale;
    b32 valet;
} AligerPrior;

nomen structura {
    AligerMores mores;
            f32 x;
            f32 y;                 /* imae rotae */
            f32 z;
            f32 facies;
            f32 celeritas;         /* secundum viam */
            f32 clivus;            /* gradus viae: sursum positivus */
            f32 prora;             /* gradus corporis, lenitus */
            f32 volutatio;         /* gradus: dextrorsum positiva */
            b32 volat;
            b32 in_aqua;           /* in solo: aqua est */
            f32 vigor;             /* 0 .. 1 */
            b32 fessus;            /* vigor defecit: pedes quiescunt */
            f32 vigoris_mora;
            b32 quatit;            /* pedes nunc agunt */
            f32 ictus;             /* 0 .. 1: phasis alarum; 0 summae,
                                    * deorsum ad 1/2 */
            f32 alarum_vis;        /* 0 extentae .. 1 quatiuntur */
            f32 pedale;            /* gradus pedalium */
            f32 rotae;             /* unitates a rotis volutae */
            f32 aeris_tempus;
            f32 mollis_mora;       /* secundae ex molli: idem tactus */
            f32 titubatio;         /* secundae post impulsum rupis */
            f32 muri_latus;        /* in solo haerens quo vertatur; 0 */
            f32 tempus_residuum;
    AligerPrior prior;
            f32 latus;             /* iussa lenita, picturae */
            f32 altitudo;          /* supra solum */
    /* signa vocationis ultimae */
            b32 emissa;            /* solum reliquit */
            b32 descendit;
            f32 descensus_vis;     /* celeritas deorsum in tactu */
            b32 repulsa;           /* rupem aut truncum tetigit */
            f32 frondes;           /* 0 .. 1: vis qua mollia nunc
                                    * primum tacta sunt; 0 nihil */
            b32 pulsat;            /* ala deorsum ire incipit */
} Aliger;

AligerMores
aliger_mores_ordinarii (
    vacuum);

/* @mores: NIHIL = ordinarii */
vacuum
aliger_initiare (
                  Aliger* a,
    constans AligerMores* mores);

/* stans in solo, vigore pleno; mores manent */
vacuum
aliger_ponere (
    Aliger* a,
       f32  x,
       f32  y,
       f32  z,
       f32  facies);

/* in aere iam volans: @celeritas secundum viam planam */
vacuum
aliger_emittere (
    Aliger* a,
       f32  celeritas);

/* @secundae: quaelibet; ad quartam partem secundae coacta */
vacuum
aliger_gradi (
                    Aliger* a,
     constans AligerCampus* campus,
   constans AligerVoluntas* voluntas,
                       f32  secundae);

/* MACHINA PINGENDA: gradus fixi (ALIGER_GRADUS) cum quadris non
 * congruunt, ergo quadrum status inter gradum priorem et ultimum
 * pingit; aliter via saltibus iret et oculus tremeret. Signa et
 * cetera ut in @a. @picta alia quam @a sit */
vacuum
aliger_pingendam_implere (
    constans Aliger* a,
             Aliger* picta);

#endif /* ALIGER_H */
