/* harena_iactus.h - IACTUS IN HYPOGEO: glans quam lusor iacit, sagitta
 * quam arcu mittit
 *
 * Iungit telum.h (manus lusoris), iactus.h et arcus.h (quid iactus
 * faciat) et missilia.h (quid volet) cum hypogeo: hostis proximus, si
 * lusor nihil petit; dolia quae accenduntur; numeri et modi in tabula
 * constitutionum. Telum in voluntate est (IactusVoluntas.telum).
 *
 * Voluntates (IactusVoluntas per lusorem) vocans ante gradum in
 * 'voluntates' ponit: ceterae partes ludi eas nesciunt.
 *
 * Solum in solis desuper visis: a latere nihil iacitur.
 *
 * USUS (harena_descensus.c agit; vocans voluntates solas ponit):
 *   d->iactus.voluntates[k] = v;
 *   harena_descensus_gradi(d, ...);
 */
#ifndef HARENA_IACTUS_H
#define HARENA_IACTUS_H

/* <aedilis corpus="lib/harena_iactus.c"/> */

#include "latina.h"
#include "arcus.h"
#include "constitutio.h"
#include "constitutio_mores.h"
#include "harena_hypogeum.h"
#include "iactus.h"
#include "missilia.h"
#include "pugna.h"
#include "pugna_mores.h"
#include "telum.h"

#define HARENA_IACTUS_COPIA   VI     /* glandes in manu, summa */
#define HARENA_IACTUS_REI     VIII   /* rerum praevisarum summa */
#define HARENA_IACTUS_PUNCTA  XVI    /* viae praevisae, per rem */

nomen structura {
    IactusForma forma;               /* glans, sine modis */
            b32 modi[IACTUS_MODI];
    IactusForma sagitta;             /* sine modis */
            b32 modi_arcus[ARCUS_MODI];
     TelumMores manus;
} HarenaIactusMores;

/* via unius rei, antequam iacitur */
nomen structura {
    MissiliaPunctum puncta[HARENA_IACTUS_PUNCTA];
                i32 punctorum;
    MissiliaPunctum meta;            /* ubi primum tangit */
                b32 cadit;           /* FALSUM: in hiatum */
} HarenaIactusVia;

nomen structura {
         TelumManus manus;
                f32 vultus;          /* secundae: iactum spectat */
                f32 ad_x;            /* directio ultima, longitudo I;
                                      * arcu tento: nunc petita */
                f32 ad_z;
                f32 otium;           /* secundae ex iactu ultimo */
    HarenaIactusVia viae[HARENA_IACTUS_REI];
                i32 viarum;          /* 0: nihil petitur */
                f32 locus[II][III];  /* athletae: gradu priore, nunc */
                b32 stat;            /* pugnat: copia pingitur */
                f32 spectat_x;       /* pictori */
                f32 spectat_z;
                b32 gerit;           /* stat in pedibus */
} HarenaIactusLusor;

nomen structura {
       IactusVoluntas voluntates[PUGNA_ATHLETAE];
    HarenaIactusLusor lusores[PUGNA_ATHLETAE];
             Missilia missilia;
                  i32 modi[PUGNA_ATHLETAE]; /* vexilla artium cuiusque:
                                      * vocans ponit; modi morum
                                      * omnibus adduntur */
                  i32 arci[PUGNA_ATHLETAE]; /* idem, arcus */
          IactusForma formae[PUGNA_ATHLETAE]; /* teli quod tenetur,
                                      * cum modis, gradu ultimo */
                  s32 copia;
                  i32 passus;        /* pugnae, gradu ultimo */
                  b32 agitur;
} HarenaIactus;

HarenaIactusMores
harena_iactus_mores_ordinarii (vacuum);

/* possessor "iactus"; modi primi */
b32
harena_iactus_mores_instituere (
          Constitutio* tabula,
    HarenaIactusMores* mores,
     ConstitutioCausa* causa);

/* locus novus: nihil volat, manus plenae. Voluntates et modi manent */
vacuum
harena_iactus_incipere (
    HarenaIactus* iactus);

/* post harena_hypogeum_gradi */
vacuum
harena_iactus_gradi (
                  HarenaIactus* iactus,
    constans HarenaIactusMores* mores,
                HarenaHypogeum* h,
                         Pugna* pugna,
           constans PugnaMores* pugnae,
        constans HypogeumMores* incolarum,
                           f32  dt);

#endif /* HARENA_IACTUS_H */
