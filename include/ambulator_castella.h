/* <aedilis corpus="lib/ambulator_castella.c"/> */
/* ambulator_castella.h - CASTELLA IN LUDO AMBULATORIS: castellum unum
 * iussum, situs castellorum terrae infinitae prope ambulantem, et
 * formae simplices situum longinquorum
 *
 * Plagula ludi: castella (castella_situs.h, castella_terra.h) terrae
 * generatae (terrenum_tesserae.h, terrenum_longinqua.h) et arboreto
 * iungit. Horologium non habet neque imagines pingit.
 *
 * ORDO INITII: initiare; tegulas_generare (si muri texturam ferunt);
 * unum_ponere AUT situs_parare (ante copias regionis); deinde
 * tesseris_dare, longe_parare; opera_dare quotiens tempus anni
 * mutatur aut arbores natae sunt. */

#ifndef AMBULATOR_CASTELLA_H
#define AMBULATOR_CASTELLA_H

#include "latina.h"
#include "arboretum.h"
#include "muri_materia.h"
#include "castella_situs.h"
#include "castella_terra.h"
#include "imago.h"
#include "opifices.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "stereometria.h"
#include "terrenum.h"
#include "terrenum_longinqua.h"
#include "terrenum_tesserae.h"

/* formae betulae luteae in castellis positae */
#define AMBULATOR_CASTELLA_BETULAE  II

/* castellum unum ex optionibus */
nomen structura {
    i32 semen;
    s32 genus;
    s32 aetas;
    s32 lapis;
    /* a loco initii ad centrum, septentrionem versus; negativa:
     * initium ANTE PORTAM castelli est */
    s32 distantia;
    f32 initium_x;
    f32 initium_z;
} AmbulatorCastellumPraecepta;

/* campi lecti a vocante, scripti a bibliotheca sola */
nomen structura {
                    Piscina* piscina;
         constans Arboretum* arboretum;
           TerrenumTesserae* tesserae;     /* NIHIL: nondum datae */
          TerrenumLonginqua* longinqua;
                        s32  operarii;
      CastellaSitusDimissio  dimissio;
                     vacuum* contextus;
              CastellaTerra* castellum;    /* unum iussum aut NIHIL */
         CastellaSitusIndex* situs;        /* prope ambulantem */
         CastellaSitusIndex* longe;        /* colles longinqui */
                MuriMateria  materia;
       constans MuriMateria* texturae;    /* aut NIHIL: plani */
                        i32  longe_onusti;   /* mutationes */
                        i32  longe_deleti;   /* cellae */
    /* betulae: positura et sphaerae per tempus anni, semel paratae */
           constans Statua* betulae[ARBORETUM_TEMPORA]
                                  [AMBULATOR_CASTELLA_BETULAE];
        StereometriaMatrix* betularum_matrices[ARBORETUM_TEMPORA]
                                  [AMBULATOR_CASTELLA_BETULAE];
             StatuaSphaera* betularum_sphaerae[ARBORETUM_TEMPORA]
                                  [AMBULATOR_CASTELLA_BETULAE];
    /* opera aliena cum castellis tesseris tradita */
     constans StatuaLocata* aliena;
    constans Statua* constans* alienorum_gressus;
                        i32 alienorum;
    i32 operum_petita;    /* ultima opera_dare: quot pingenda, etiam
                           * ultra TERRENUM_TESSERAE_OPERA_MAXIMA */
                        b32 tenentur;         /* formas opus alienum legit: situs
                           * dimissi nondum delentur */
} AmbulatorCastella;

/* @operarii: fila operibus situum (0: opus in mittendo perficitur).
 * @dimissio: vocatur ante quam statua picta deletur */
vacuum
ambulator_castella_initiare (
         AmbulatorCastella* c,
                   Piscina* piscina,
        constans Arboretum* arboretum,
                       s32  operarii,
     CastellaSitusDimissio  dimissio,
                    vacuum* contextus);

/* opus lapideum ex petra loci: tegulae semel genitae, omnibus muris
 * communes. @petra NIHIL licet. FALSUM: colores plani manent */
b32
ambulator_castella_tegulas_generare (
    AmbulatorCastella* c,
       constans Imago* petra,
                  f32  tegula,
                  i32  semen);

/* castellum unum ponere; forma eius humi in @regionem scribitur */
b32
ambulator_castella_unum_ponere (
                       AmbulatorCastella* c,
    constans AmbulatorCastellumPraecepta* praecepta,
                           TerrenumRegio* regio);

/* situs prope initium, cum muris suis; formae in @regionem */
vacuum
ambulator_castella_situs_parare (
    AmbulatorCastella* c,
        TerrenumRegio* regio,
                  f32  x,
                  f32  z);

/* tesserae quae castella pingent et ambulanda facient */
vacuum
ambulator_castella_tesseris_dare (
    AmbulatorCastella* c,
     TerrenumTesserae* tesserae);

/* index longinquus: cellae omnes statim. @anuli: tesserae longinquae
 * a centro (radius earum) */
vacuum
ambulator_castella_longe_parare (
         AmbulatorCastella* c,
         TerrenumLonginqua* longinqua,
    constans TerrenumRegio* regio,
                       i32  anuli,
                       f32  x,
                       f32  z);

/* opera ALIENA (portae antrorum) quae cum situum statuis tesseris
 * traduntur, prima; tabulae vocantis vivant. Valent ab
 * ambulator_castella_opera_dare proximo */
vacuum
ambulator_castella_aliena_ponere (
             AmbulatorCastella* c,
         constans StatuaLocata* picturae,
    constans Statua* constans* gressus,
                           i32  numerus);

/* statuas situum praesentium tesseris dare, plantas ad @tempus anni */
vacuum
ambulator_castella_opera_dare (
    AmbulatorCastella* c,
                  i32  tempus_anni);

/* CELLAE prope duo puncta. Si copia situum mutata est, formae eorum in
 * omnes @regiones scribuntur (prima etiam tesseris datur). Redde:
 * VERUM si mutata est */
b32
ambulator_castella_cellas_curare (
          AmbulatorCastella* c,
                        i32  tempus_anni,
                        f32  x,
                        f32  z,
                        f32  alter_x,
                        f32  alter_z,
    TerrenumRegio* constans* regiones,
                        i32  numerus);

/* MURI ANTE TESSERAS: post cellas_curare vocetur. Cellae dimissae
 * delentur cum nullum opus pendet. Redde: VERUM si muri novi */
b32
ambulator_castella_muros_curare (
    AmbulatorCastella* c,
                  i32  tempus_anni,
                  f32  x,
                  f32  z,
                  f32  alter_x,
                  f32  alter_z);

/* index longinquus, quoque quadro. @opifices: opera terrae longinquae
 * aut NIHIL */
vacuum
ambulator_castella_longe_curare (
    AmbulatorCastella* c,
             Opifices* opifices,
                  f32  x,
                  f32  z);

/* formae simplices situum longinquorum ut locatae. Redde: numerus */
i32
ambulator_castella_longe_locare (
    constans AmbulatorCastella* c,
                  StatuaLocata* locatae,
                           i32  capacitas);

/* situs praesentes in actis nuntiare */
vacuum
ambulator_castella_nuntiare (
    constans AmbulatorCastella* c);

/* responsum rogationis 'castella': situs et distantia a puncto */
vacuum
ambulator_castella_describere (
    constans AmbulatorCastella* c,
                           f32  x,
                           f32  z,
                     character* r,
                           i32  capacitas);

/* locus ad oram situs proximi. FALSUM: nullus prope; loca manent */
b32
ambulator_castella_proximum (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       s64* locus_x,
                       s64* locus_z);

/* opera murorum in commentario notare (commentarius.h) */
vacuum
ambulator_castella_commentarium_ponere (
    AmbulatorCastella* c,
         Commentarius* commentarius);

#endif /* AMBULATOR_CASTELLA_H */
