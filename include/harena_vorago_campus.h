/* harena_vorago_campus.h - RES SOLI VORAGINIS: quae in mensa et in
 * camera stent, quales sint, ubi ponantur
 *
 * FORMAE: quodque genus ex paucis partibus simplicibus constat (capsa,
 * prisma rotundum, mensa angulis sectis). Ex eisdem numeris corpora
 * (corpora_forma.h) et picturae fiunt.
 *
 * MENSURAE: res camerae in unitatibus mundi; res in mensa in
 * QUARTIS earum (HARENA_VORAGO_SCALA), ut corpora parva eisdem moribus
 * ac magna moveantur (corpora.h: 0.1 ad 10).
 *
 * Loci ex semine per 'sors': semen idem, res eaedem. Geometria sola.
 */
#ifndef HARENA_VORAGO_CAMPUS_H
#define HARENA_VORAGO_CAMPUS_H

/* <aedilis corpus="lib/harena_vorago_campus.c"/> */

#include "latina.h"
#include "corpora_forma.h"
#include "stereometria.h"

#define HARENA_VORAGO_RES       CXCII
#define HARENA_VORAGO_SCALA     0.25f    /* res mensae -> mundus */

/* mensa in camera, unitatibus mundi */
#define HARENA_MENSAE_X         0.0f
#define HARENA_MENSAE_Z         (-1.2f)
#define HARENA_MENSAE_LONGA     2.2f     /* dimidium, x */
#define HARENA_MENSAE_LATA      1.5f     /* dimidium, z */
#define HARENA_MENSAE_ALTA      1.1f
#define HARENA_MENSAE_ANGULUS   0.7f     /* quantum anguli secentur */

/* camera, dimidia */
#define HARENA_CAMERAE_LONGA    9.0f
#define HARENA_CAMERAE_LATA     6.0f

/* ubi foramen in camera nascitur */
#define HARENA_CAMERAE_FORAMEN_X  0.0f
#define HARENA_CAMERAE_FORAMEN_Z  2.6f

/* rudera ante portam scalarum, unitatibus aulae (harena_vorago_aula.h) */
#define HARENA_RUDERUM_X        (-18.0f)
#define HARENA_RUDERUM_Z        (-1.3f)

/* quid locus sit: res aliae, custodes alii */
nomen enumeratio {
    HARENA_CAMERA_CONVIVII = ZEPHYRUM,    /* gigas lapideus */
    HARENA_CAMERA_OFFICINAE,            /* truces duo */
    HARENA_CAMERA_LUDI                  /* castellum ligneum in mensa
                                         * (harena_ludicrum.h); gigas */
} HarenaCameraGenus;

nomen enumeratio {
    /* in mensa */
    HARENA_RES_NUMMUS = ZEPHYRUM,
    HARENA_RES_POMUM,
    HARENA_RES_CANDELA,
    HARENA_RES_POCULUM,
    HARENA_RES_POTIO,
    HARENA_RES_LAGENA,
    HARENA_RES_PATINA,
    HARENA_RES_LIBER,
    HARENA_RES_PANIS,
    HARENA_RES_CASEUS,
    HARENA_RES_OLLA,
    /* in mensa alchemistae */
    HARENA_RES_RETORTA,
    HARENA_RES_MORTARIUM,
    HARENA_RES_HOROLOGIUM,
    HARENA_RES_FOCULUS,           /* ampulla super ignem */
    HARENA_RES_HERBAE,
    /* in camera */
    HARENA_RES_SITULA,
    HARENA_RES_SCABELLUM,
    HARENA_RES_SELLA,
    HARENA_RES_URNA,
    HARENA_RES_CANDELABRUM,
    HARENA_RES_DOLIUM,
    HARENA_RES_CISTA,
    HARENA_RES_ARCA,
    HARENA_RES_PLUTEUS,
    /* in camera alchemistae */
    HARENA_RES_LEBES,
    HARENA_RES_FORNAX,
    HARENA_RES_ALEMBICUM,
    HARENA_RES_VASARIUM,          /* pluteus ampullarum */
    HARENA_RES_MENSA,
    /* in aula gigantis */
    HARENA_RES_COLUMNA,           /* fracta */
    HARENA_RES_CRYSTALLUS,
    HARENA_RES_SAXUM,             /* a gigante iactum */
    HARENA_RES_RUDERA,            /* portam scalarum obstruunt */
    /* ludicra in mensa: tigna primum */
    HARENA_RES_LATER,
    HARENA_RES_CUBUS,
    HARENA_RES_PINNA,
    HARENA_RES_TRABS,
    HARENA_RES_CONUS,
    HARENA_RES_TECTUM,
    HARENA_RES_ALEA,
    HARENA_RES_ARBOR,
    HARENA_RES_HEROS,             /* persona ludi in basi */
    HARENA_RES_HOSTIS,            /* bestia in basi */
    HARENA_RES_BALLISTA,
    HARENA_RES_FORMAE,            /* hucusque formam habent */
    /* creaturae pugnae: locus solus */
    HARENA_RES_LIMAX = HARENA_RES_FORMAE,
    HARENA_RES_SPORA,
    HARENA_RES_GENERA
} HarenaResGenus;

nomen enumeratio {
    HARENA_PARS_CAPSA = ZEPHYRUM,  /* a: latitudo, c: profunditas */
    HARENA_PARS_PRISMA,            /* a: radius imus, c: summus */
    HARENA_PARS_TABULA,            /* capsa angulis sectis */
    HARENA_PARS_CUNEUS             /* capsa, sed summum culmen est
                                    * secundum x */
} HarenaParsGenus;

/* medium imi in (x, y, z); b altitudo est */
nomen structura {
    HarenaParsGenus genus;
                f32 x;
                f32 y;
                f32 z;
                f32 a;
                f32 b;
                f32 c;
} HarenaResPars;

nomen structura {
    constans character* titulus;
         HarenaResPars  partes[IV];
                   i32  partium;
                   f32  densitas;
} HarenaResForma;

nomen structura {
           HarenaResGenus genus;
                      i32 varietas;    /* color */
                      f32 x;
                      f32 y;           /* supra solum suum */
                      f32 z;
    StereometriaQuaternio versio;      /* circa axem verticalem */
} HarenaRes;

/* NIHIL si genus formam non habet */
constans HarenaResForma*
harena_res_forma (
    HarenaResGenus genus);

/* radius circuli circa originem qui rem desuper tegit */
f32
harena_res_latitudo (
    HarenaResGenus genus);

/* ab origine ad punctum remotissimum */
f32
harena_res_extensio (
    HarenaResGenus genus);

/* pars ut solidum, in spatio rei */
CorporaConvexumExitus
harena_res_solidum (
    constans HarenaResPars* pars,
           CorporaConvexum* convexum);

/* sedes duorum qui ludunt: utrimque iuxta mensam */
#define HARENA_SEDIS_X          2.85f
#define HARENA_SEDIS_ALTA       0.5f

/* res in mensa, medio mensae in origine, unitatibus mensae.
 * Redde: quot; ZEPHYRUM si locus alicui deest (non fit) */
i32
harena_vorago_mensam_instruere (
            HarenaRes* res,
    HarenaCameraGenus  camera,
                  i64  semen);

/* res et creaturae in camera, mensa inclusa (semper prima) */
i32
harena_vorago_cameram_instruere (
            HarenaRes* res,
    HarenaCameraGenus  camera,
                  i64  semen);

/* res et creaturae in cellis duabus circa cameram: aula gigantis,
 * scalae. Rudera semper prima */
i32
harena_vorago_aulam_instruere (
            HarenaRes* res,
    HarenaCameraGenus  camera,
                  i64  semen);

#endif /* HARENA_VORAGO_CAMPUS_H */
