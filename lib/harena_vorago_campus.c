/* harena_vorago_campus.c - vide harena_vorago_campus.h */

#include "harena_vorago_campus.h"
#include "harena_ludicrum.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define CONATUS         4096u
#define RIVUS_MENSAE    XVII
#define RIVUS_CAMERAE   XIX
#define RIVUS_AULAE     XXIII
#define ORDO(tabula)    (i32)(magnitudo(tabula) \
    / magnitudo(tabula[ZEPHYRUM]))

#define C_  HARENA_PARS_CAPSA
#define P_  HARENA_PARS_PRISMA
#define T_  HARENA_PARS_TABULA
#define K_  HARENA_PARS_CUNEUS

#define METALLUM  1800.0f
#define VITRUM    900.0f
#define FIGLINUM  900.0f
#define LIGNUM    600.0f
#define SAXEUM    1500.0f

/* ordo: HarenaResGenus */
hic_manens constans HarenaResForma FORMAE[HARENA_RES_FORMAE] = {
    { "nummus", {
        { P_, 0.0f, 0.0f, 0.0f, 0.36f, 0.13f, 0.36f } }, I, METALLUM },
    { "pomum", {
        { P_, 0.0f, 0.0f, 0.0f, 0.2f, 0.32f, 0.38f },
        { P_, 0.0f, 0.32f, 0.0f, 0.38f, 0.32f, 0.22f } }, II, LIGNUM },
    { "candela", {
        { P_, 0.0f, 0.0f, 0.0f, 0.44f, 0.12f, 0.44f },
        { P_, 0.0f, 0.12f, 0.0f, 0.17f, 0.95f, 0.17f } }, II, LIGNUM },
    { "poculum", {
        { P_, 0.0f, 0.0f, 0.0f, 0.4f, 0.95f, 0.44f },
        { C_, 0.55f, 0.25f, 0.0f, 0.26f, 0.5f, 0.14f } }, II,
        FIGLINUM },
    { "potio", {
        { P_, 0.0f, 0.0f, 0.0f, 0.34f, 0.35f, 0.52f },
        { P_, 0.0f, 0.35f, 0.0f, 0.52f, 0.4f, 0.17f },
        { P_, 0.0f, 0.75f, 0.0f, 0.17f, 0.5f, 0.17f } }, III, VITRUM },
    { "lagena", {
        { P_, 0.0f, 0.0f, 0.0f, 0.33f, 0.95f, 0.33f },
        { P_, 0.0f, 0.95f, 0.0f, 0.33f, 0.3f, 0.13f },
        { P_, 0.0f, 1.25f, 0.0f, 0.13f, 0.5f, 0.13f } }, III, VITRUM },
    { "patina", {
        { P_, 0.0f, 0.0f, 0.0f, 0.55f, 0.16f, 0.95f } }, I, FIGLINUM },
    { "liber", {
        { C_, 0.0f, 0.0f, 0.0f, 1.1f, 0.32f, 1.5f } }, I, LIGNUM },
    { "panis", {
        { C_, 0.0f, 0.0f, 0.0f, 1.5f, 0.55f, 0.7f } }, I, LIGNUM },
    { "caseus", {
        { P_, 0.0f, 0.0f, 0.0f, 0.78f, 0.5f, 0.78f } }, I, LIGNUM },
    { "olla", {
        { P_, 0.0f, 0.0f, 0.0f, 0.8f, 0.6f, 1.2f },
        { P_, 0.0f, 0.6f, 0.0f, 1.2f, 0.6f, 1.05f } }, II, FIGLINUM },
    { "retorta", {
        { P_, 0.0f, 0.0f, 0.0f, 0.3f, 0.32f, 0.56f },
        { P_, 0.0f, 0.32f, 0.0f, 0.56f, 0.42f, 0.24f },
        { C_, 0.66f, 0.46f, 0.0f, 0.8f, 0.2f, 0.16f } }, III, VITRUM },
    { "mortarium", {
        { P_, 0.0f, 0.0f, 0.0f, 0.38f, 0.62f, 0.62f } }, I, SAXEUM },
    { "horologium", {
        { P_, 0.0f, 0.0f, 0.0f, 0.44f, 1.3f, 0.44f } }, I, VITRUM },
    { "foculus", {
        { P_, 0.0f, 0.0f, 0.0f, 0.62f, 0.7f, 0.5f },
        { P_, 0.0f, 0.7f, 0.0f, 0.46f, 0.7f, 0.16f } }, II, VITRUM },
    { "herbae", {
        { C_, 0.0f, 0.0f, 0.0f, 1.3f, 0.34f, 0.56f } }, I, LIGNUM },
    { "situla", {
        { P_, 0.0f, 0.0f, 0.0f, 0.2f, 0.45f, 0.28f } }, I, LIGNUM },
    { "scabellum", {
        { P_, 0.0f, 0.0f, 0.0f, 0.27f, 0.42f, 0.22f },
        { P_, 0.0f, 0.42f, 0.0f, 0.32f, 0.1f, 0.32f } }, II, LIGNUM },
    { "sella", {
        { C_, 0.0f, 0.0f, 0.0f, 0.5f, 0.55f, 0.5f },
        { C_, 0.0f, 0.55f, -0.21f, 0.5f, 0.65f, 0.08f } }, II, LIGNUM },
    { "urna", {
        { P_, 0.0f, 0.0f, 0.0f, 0.17f, 0.38f, 0.35f },
        { P_, 0.0f, 0.38f, 0.0f, 0.35f, 0.3f, 0.16f },
        { P_, 0.0f, 0.68f, 0.0f, 0.16f, 0.14f, 0.24f } }, III,
        FIGLINUM },
    { "candelabrum", {
        { P_, 0.0f, 0.0f, 0.0f, 0.28f, 0.1f, 0.22f },
        { P_, 0.0f, 0.1f, 0.0f, 0.06f, 1.3f, 0.06f },
        { C_, 0.0f, 1.4f, 0.0f, 0.56f, 0.1f, 0.12f } }, III, METALLUM },
    { "dolium", {
        { P_, 0.0f, 0.0f, 0.0f, 0.36f, 0.5f, 0.46f },
        { P_, 0.0f, 0.5f, 0.0f, 0.46f, 0.5f, 0.36f } }, II, LIGNUM },
    { "cista", {
        { C_, 0.0f, 0.0f, 0.0f, 0.86f, 0.86f, 0.86f } }, I, LIGNUM },
    { "arca", {
        { C_, 0.0f, 0.0f, 0.0f, 1.24f, 0.78f, 0.8f } }, I, LIGNUM },
    { "pluteus", {
        { C_, 0.0f, 0.0f, 0.0f, 1.6f, 1.9f, 0.46f } }, I, LIGNUM },
    { "lebes", {
        { P_, 0.0f, 0.0f, 0.0f, 0.36f, 0.34f, 0.62f },
        { P_, 0.0f, 0.34f, 0.0f, 0.62f, 0.42f, 0.54f } }, II,
            FIGLINUM },
    { "fornax", {
        { C_, 0.0f, 0.0f, 0.0f, 1.4f, 1.3f, 1.1f },
        { C_, 0.0f, 1.3f, -0.1f, 0.6f, 0.7f, 0.6f } }, II, FIGLINUM },
    { "alembicum", {
        { P_, 0.0f, 0.0f, 0.0f, 0.5f, 0.9f, 0.52f },
        { P_, 0.0f, 0.9f, 0.0f, 0.42f, 0.5f, 0.16f },
        { P_, 0.86f, 0.0f, 0.0f, 0.22f, 0.6f, 0.22f } }, III,
        FIGLINUM },
    { "vasarium", {
        { C_, 0.0f, 0.0f, 0.0f, 1.6f, 1.9f, 0.46f } }, I, LIGNUM },
    { "mensa", {
        { T_, 0.0f, 0.0f, 0.0f, HARENA_MENSAE_LONGA * 2.0f,
        HARENA_MENSAE_ALTA, HARENA_MENSAE_LATA * 2.0f } }, I, LIGNUM },
    { "columna", {
        { P_, 0.0f, 0.0f, 0.0f, 0.86f, 0.4f, 0.8f },
        { P_, 0.0f, 0.4f, 0.0f, 0.62f, 2.0f, 0.56f } }, II, SAXEUM },
    { "crystallus", {
        { P_, 0.0f, 0.0f, 0.0f, 0.6f, 0.5f, 0.5f },
        { P_, 0.0f, 0.5f, 0.0f, 0.4f, 1.0f, 0.12f } }, II, VITRUM },
    { "saxum", {
        { P_, 0.0f, 0.0f, 0.0f, 0.55f, 0.55f, 0.95f },
        { P_, 0.0f, 0.55f, 0.0f, 0.95f, 0.65f, 0.95f },
        { P_, 0.0f, 1.2f, 0.0f, 0.95f, 0.45f, 0.5f } }, III, SAXEUM },
    { "rudera", {
        { P_, 0.0f, 0.0f, 0.0f, 4.5f, 1.1f, 3.9f },
        { P_, 0.0f, 1.1f, 0.0f, 3.9f, 1.7f, 1.6f } }, II, SAXEUM },
    { "later", {
        { C_, 0.0f, 0.0f, 0.0f, 1.58f, 0.8f, 0.78f } }, I, LIGNUM },
    { "cubus", {
        { C_, 0.0f, 0.0f, 0.0f, 0.78f, 0.8f, 0.78f } }, I, LIGNUM },
    { "pinna", {
        { C_, 0.0f, 0.0f, 0.0f, 0.62f, 0.5f, 0.62f } }, I, LIGNUM },
    { "trabs", {
        { C_, 0.0f, 0.0f, 0.0f, 3.18f, 0.4f, 0.78f } }, I, LIGNUM },
    { "conus", {
        { P_, 0.0f, 0.0f, 0.0f, 1.0f, 1.5f, 0.1f } }, I, LIGNUM },
    { "tectum", {
        { K_, 0.0f, 0.0f, 0.0f, 1.58f, 1.1f, 1.7f } }, I, LIGNUM },
    { "alea", {
        { C_, 0.0f, 0.0f, 0.0f, 0.84f, 0.84f, 0.84f } }, I, LIGNUM },
    { "arbor", {
        { P_, 0.0f, 0.0f, 0.0f, 0.3f, 0.12f, 0.3f },
        { P_, 0.0f, 0.12f, 0.0f, 0.1f, 0.3f, 0.1f },
        { P_, 0.0f, 0.42f, 0.0f, 0.46f, 1.0f, 0.1f } }, III, LIGNUM },
    { "heros", {
        { P_, 0.0f, 0.0f, 0.0f, 0.34f, 0.1f, 0.34f },
        { P_, 0.0f, 0.1f, 0.0f, 0.22f, 0.95f, 0.22f } }, II, LIGNUM },
    { "hostis", {
        { P_, 0.0f, 0.0f, 0.0f, 0.34f, 0.1f, 0.34f },
        { P_, 0.0f, 0.1f, 0.0f, 0.3f, 0.7f, 0.24f } }, II, LIGNUM },
    { "ballista", {
        { C_, 0.0f, 0.0f, 0.0f, 1.3f, 0.36f, 0.74f },
        { C_, 0.1f, 0.36f, 0.0f, 0.3f, 0.6f, 0.6f } }, II, LIGNUM }
};

/* res eiusdem generis: acervi numero, quisque ex quot */
nomen structura {
    HarenaResGenus genus;
               i32 acervi;
               i32 series;
               f32 altitudo;     /* unius in acervo */
} Turma;

/* maxima prima: locus eis difficilior est */
hic_manens constans Turma MENSAE[] = {
    { HARENA_RES_OLLA, I, I, 0.0f },
    { HARENA_RES_PATINA, I, III, 0.19f },
    { HARENA_RES_PATINA, II, I, 0.0f },
    { HARENA_RES_LIBER, I, II, 0.35f },
    { HARENA_RES_LIBER, I, I, 0.0f },
    { HARENA_RES_PANIS, II, I, 0.0f },
    { HARENA_RES_CASEUS, I, I, 0.0f },
    { HARENA_RES_POCULUM, V, I, 0.0f },
    { HARENA_RES_POTIO, V, I, 0.0f },
    { HARENA_RES_CANDELA, III, I, 0.0f },
    { HARENA_RES_LAGENA, II, I, 0.0f },
    { HARENA_RES_POMUM, V, I, 0.0f },
    { HARENA_RES_NUMMUS, III, III, 0.14f },
    { HARENA_RES_NUMMUS, V, I, 0.0f }
};

hic_manens constans Turma MENSAE_OFFICINAE[] = {
    { HARENA_RES_RETORTA, II, I, 0.0f },
    { HARENA_RES_LIBER, I, III, 0.35f },
    { HARENA_RES_LIBER, II, I, 0.0f },
    { HARENA_RES_FOCULUS, II, I, 0.0f },
    { HARENA_RES_HERBAE, III, I, 0.0f },
    { HARENA_RES_MORTARIUM, I, I, 0.0f },
    { HARENA_RES_POTIO, X, I, 0.0f },
    { HARENA_RES_HOROLOGIUM, II, I, 0.0f },
    { HARENA_RES_CANDELA, III, I, 0.0f },
    { HARENA_RES_POCULUM, I, I, 0.0f },
    { HARENA_RES_LAGENA, III, I, 0.0f },
    { HARENA_RES_POMUM, I, I, 0.0f },
    { HARENA_RES_NUMMUS, II, III, 0.14f },
    { HARENA_RES_NUMMUS, V, I, 0.0f }
};

/* ubi res fortuitae camerae stent */
nomen enumeratio {
    REGIO_MURI = ZEPHYRUM,       /* iuxta murum */
    REGIO_MENSAE,                /* prope mensam */
    REGIO_LIBERA
} Regio;

nomen structura {
    HarenaResGenus genus;
               i32 numerus;
             Regio regio;
} Turba;

hic_manens constans Turba CAMERAE[] = {
    { HARENA_RES_CISTA, IV, REGIO_MURI },
    { HARENA_RES_DOLIUM, V, REGIO_MURI },
    { HARENA_RES_LIMAX, III, REGIO_LIBERA },
    { HARENA_RES_SPORA, II, REGIO_LIBERA },
    { HARENA_RES_URNA, VI, REGIO_MURI },
    { HARENA_RES_SCABELLUM, IV, REGIO_MENSAE },
    { HARENA_RES_SITULA, IV, REGIO_MENSAE }
};

hic_manens constans Turba CAMERAE_OFFICINAE[] = {
    { HARENA_RES_CISTA, III, REGIO_MURI },
    { HARENA_RES_LEBES, I, REGIO_MURI },
    { HARENA_RES_DOLIUM, III, REGIO_MURI },
    { HARENA_RES_LIMAX, III, REGIO_LIBERA },
    { HARENA_RES_SPORA, II, REGIO_LIBERA },
    { HARENA_RES_URNA, VI, REGIO_MURI },
    { HARENA_RES_SCABELLUM, III, REGIO_MENSAE },
    { HARENA_RES_SITULA, IV, REGIO_MENSAE }
};

/* res quae locum certum habent; ultima versio: quarta gyri */
nomen structura {
    HarenaResGenus genus;
               f32 x;
               f32 z;
               i32 quartae;      /* frons: 0 +z, 1 +x, 2 -z, 3 -x */
} Certa;

hic_manens constans Certa CERTAE[] = {
    { HARENA_RES_MENSA, HARENA_MENSAE_X, HARENA_MENSAE_Z, ZEPHYRUM },
    { HARENA_RES_PLUTEUS, -4.4f, -5.62f, ZEPHYRUM },
    { HARENA_RES_PLUTEUS, 4.4f, -5.62f, ZEPHYRUM },
    { HARENA_RES_ARCA, 7.6f, -5.3f, ZEPHYRUM },
    { HARENA_RES_SELLA, -1.0f, HARENA_MENSAE_Z + 2.0f, II },
    { HARENA_RES_SELLA, 1.1f, HARENA_MENSAE_Z + 2.1f, II },
    { HARENA_RES_SELLA, -1.1f, HARENA_MENSAE_Z - 2.0f, ZEPHYRUM },
    { HARENA_RES_SELLA, 1.0f, HARENA_MENSAE_Z - 2.1f, ZEPHYRUM },
    { HARENA_RES_CANDELABRUM, -3.2f, HARENA_MENSAE_Z - 1.6f, ZEPHYRUM },
    { HARENA_RES_CANDELABRUM, 3.2f, HARENA_MENSAE_Z - 1.6f, ZEPHYRUM }
};

hic_manens constans Certa CERTAE_OFFICINAE[] = {
    { HARENA_RES_MENSA, HARENA_MENSAE_X, HARENA_MENSAE_Z, ZEPHYRUM },
    { HARENA_RES_VASARIUM, -4.4f, -5.62f, ZEPHYRUM },
    { HARENA_RES_VASARIUM, 0.0f, -5.62f, ZEPHYRUM },
    { HARENA_RES_PLUTEUS, 4.4f, -5.62f, ZEPHYRUM },
    { HARENA_RES_FORNAX, 7.8f, -5.2f, ZEPHYRUM },
    { HARENA_RES_ALEMBICUM, -7.8f, -5.0f, ZEPHYRUM },
    { HARENA_RES_LEBES, -5.6f, 1.4f, ZEPHYRUM },
    { HARENA_RES_LEBES, 5.4f, -1.6f, ZEPHYRUM },
    { HARENA_RES_SELLA, 1.1f, HARENA_MENSAE_Z + 2.1f, II },
    { HARENA_RES_CANDELABRUM, -3.2f, HARENA_MENSAE_Z - 1.6f, ZEPHYRUM },
    { HARENA_RES_CANDELABRUM, 3.2f, HARENA_MENSAE_Z - 1.6f, ZEPHYRUM }
};

/* qui ludunt in scabellis sedent (harena_vorago.c) */
hic_manens constans Certa CERTAE_LUDI[] = {
    { HARENA_RES_MENSA, HARENA_MENSAE_X, HARENA_MENSAE_Z, ZEPHYRUM },
    { HARENA_RES_SCABELLUM, -HARENA_SEDIS_X, HARENA_MENSAE_Z,
        ZEPHYRUM },
    { HARENA_RES_SCABELLUM, HARENA_SEDIS_X, HARENA_MENSAE_Z, ZEPHYRUM },
    { HARENA_RES_LIMAX, -HARENA_SEDIS_X, HARENA_MENSAE_Z, ZEPHYRUM },
    { HARENA_RES_SPORA, HARENA_SEDIS_X, HARENA_MENSAE_Z, ZEPHYRUM },
    { HARENA_RES_PLUTEUS, -4.4f, -5.62f, ZEPHYRUM },
    { HARENA_RES_PLUTEUS, 0.0f, -5.62f, ZEPHYRUM },
    { HARENA_RES_PLUTEUS, 4.4f, -5.62f, ZEPHYRUM },
    { HARENA_RES_ARCA, 7.6f, -5.3f, ZEPHYRUM },
    { HARENA_RES_ARCA, -7.6f, -5.3f, ZEPHYRUM },
    { HARENA_RES_SELLA, 1.1f, HARENA_MENSAE_Z - 2.1f, ZEPHYRUM },
    { HARENA_RES_CANDELABRUM, -3.4f, HARENA_MENSAE_Z - 1.8f, ZEPHYRUM },
    { HARENA_RES_CANDELABRUM, 3.4f, HARENA_MENSAE_Z - 1.8f, ZEPHYRUM }
};

hic_manens constans Turba CAMERAE_LUDI[] = {
    { HARENA_RES_CISTA, IV, REGIO_MURI },
    { HARENA_RES_DOLIUM, IV, REGIO_MURI },
    { HARENA_RES_LIMAX, I, REGIO_LIBERA },
    { HARENA_RES_SPORA, III, REGIO_LIBERA },
    { HARENA_RES_URNA, V, REGIO_MURI },
    { HARENA_RES_SCABELLUM, III, REGIO_MENSAE },
    { HARENA_RES_SITULA, IV, REGIO_MENSAE }
};

/* aula gigantis (I) et cella scalarum (II) */
nomen structura {
    f32 minimum_x;
    f32 maximum_x;
    f32 minimum_z;
    f32 maximum_z;
} Cella;

hic_manens constans Cella CELLAE[II] = {
    { 10.0f, 32.0f, -9.0f, 7.0f }, { -26.0f, -10.0f, -6.0f, 6.0f }
};

hic_manens constans structura {
    HarenaResGenus genus;
               f32 x;
               f32 z;
} AULAE_CERTAE[] = {
    { HARENA_RES_RUDERA, HARENA_RUDERUM_X, HARENA_RUDERUM_Z },
    { HARENA_RES_COLUMNA, 15.0f, -6.6f },
    { HARENA_RES_COLUMNA, 29.0f, -6.6f },
    { HARENA_RES_COLUMNA, 15.0f, 4.6f },
    { HARENA_RES_COLUMNA, 29.0f, 4.6f },
    { HARENA_RES_CRYSTALLUS, 22.0f, -8.0f },
    { HARENA_RES_CRYSTALLUS, 30.8f, -1.0f },
    { HARENA_RES_CRYSTALLUS, -25.0f, -5.0f }
};

/* maxima prima; creaturae ubique, cetera iuxta muros */
hic_manens constans structura {
    HarenaResGenus genus;
               i32 cella;
               i32 numerus;
} AULAE[] = {
    { HARENA_RES_ARCA, ZEPHYRUM, II },
    { HARENA_RES_CISTA, ZEPHYRUM, IV },
    { HARENA_RES_DOLIUM, ZEPHYRUM, V },
    { HARENA_RES_LIMAX, ZEPHYRUM, III },
    { HARENA_RES_SPORA, ZEPHYRUM, II },
    { HARENA_RES_URNA, ZEPHYRUM, IV },
    { HARENA_RES_CISTA, I, II },
    { HARENA_RES_DOLIUM, I, II },
    { HARENA_RES_LIMAX, I, I },
    { HARENA_RES_URNA, I, II }
};

/* circulus in XII partes sine sin et cos */
hic_manens constans f32 CIRCULUS[XII][II] = {
    { 1.0f, 0.0f }, { 0.8660254f, 0.5f }, { 0.5f, 0.8660254f },
    { 0.0f, 1.0f }, { -0.5f, 0.8660254f }, { -0.8660254f, 0.5f },
    { -1.0f, 0.0f }, { -0.8660254f, -0.5f }, { -0.5f, -0.8660254f },
    { 0.0f, -1.0f }, { 0.5f, -0.8660254f }, { 0.8660254f, -0.5f }
};


/* ==================================================
 * Formae
 * ================================================== */

constans HarenaResForma*
harena_res_forma (
    HarenaResGenus genus)
{
    redde (i32)genus < (i32)HARENA_RES_FORMAE ? &FORMAE[genus] : NIHIL;
}

/* anguli partis; redde: quot */
interior i32
_puncta (
    constans HarenaResPars* p,
        StereometriaVector* puncta)
{
    f32 a = p->a * 0.5f;
    f32 c = p->c * 0.5f;
    i32 n = ZEPHYRUM;
    i32 k;

    si (p->genus == HARENA_PARS_PRISMA)
    {
        per (k = ZEPHYRUM; k < XXIV; k++)
        {
            f32 r = k < XII ? p->a : p->c;

            puncta[n++] = stereometria_vector(p->x
                + CIRCULUS[k % XII][ZEPHYRUM] * r,
                k < XII ? p->y : p->y + p->b,
                p->z + CIRCULUS[k % XII][I] * r);
        }
        redde n;
    }
    per (k = ZEPHYRUM; p->genus == HARENA_PARS_CUNEUS && k < VI; k++)
    {
        puncta[n++] = stereometria_vector(p->x + (k & I ? a : -a),
            k < IV ? p->y : p->y + p->b, p->z + (k >= IV ? 0.0f
            : k & II ? c : -c));
    }
    per (k = ZEPHYRUM; p->genus != HARENA_PARS_CUNEUS && k < VIII; k++)
    {
        f32 x = k & I ? a : -a;
        f32 z = k & II ? c : -c;
        f32 y = k & IV ? p->y + p->b : p->y;

        si (p->genus == HARENA_PARS_CAPSA)
        {
            puncta[n++] = stereometria_vector(p->x + x, y, p->z + z);
            perge;
        }
        puncta[n++] = stereometria_vector(p->x + (k & I
            ? x - HARENA_MENSAE_ANGULUS : x + HARENA_MENSAE_ANGULUS),
            y, p->z + z);
        puncta[n++] = stereometria_vector(p->x + x, y, p->z + (k & II
            ? z - HARENA_MENSAE_ANGULUS : z + HARENA_MENSAE_ANGULUS));
    }
    redde n;
}

/* maximum quadratum distantiae ab origine, y inclusa aut non */
interior f32
_longissime (
    HarenaResGenus genus,
               b32 plane)
{
    constans HarenaResForma* f = harena_res_forma(genus);
         StereometriaVector  puncta[CORPORA_ANGULI_MAXIMI];
                        f32  maxima = 0.0f;
                        i32  k;
                        i32  j;
                        i32  n;

    si (!f)
    {
        redde 0.5f;       /* creatura */
    }
    per (k = ZEPHYRUM; k < f->partium; k++)
    {
        n = _puncta(&f->partes[k], puncta);
        per (j = ZEPHYRUM; j < n; j++)
        {
            f32 d = puncta[j].x * puncta[j].x
                + puncta[j].z * puncta[j].z
                + (plane ? 0.0f : puncta[j].y * puncta[j].y);

            maxima = d > maxima ? d : maxima;
        }
    }
    redde (f32)sqrt((f64)maxima);
}

f32
harena_res_latitudo (
    HarenaResGenus genus)
{
    redde _longissime(genus, VERUM);
}

f32
harena_res_extensio (
    HarenaResGenus genus)
{
    redde _longissime(genus, FALSUM);
}

CorporaConvexumExitus
harena_res_solidum (
    constans HarenaResPars* pars,
           CorporaConvexum* convexum)
{
    StereometriaVector puncta[CORPORA_ANGULI_MAXIMI];
                   i32 n = _puncta(pars, puncta);

    redde corpora_convexum_struere(puncta, n, convexum);
}


/* ==================================================
 * Loci
 * ================================================== */

/* versio fortuita circa y, sine sin et cos */
interior StereometriaQuaternio
_versio (
    Sors* sors)
{
    StereometriaQuaternio q;
                      f32 quadratum;

    q.x = 0.0f;
    q.z = 0.0f;
    fac
    {
        q.y        = sors_f32(sors) * 2.0f - 1.0f;
        q.w        = sors_f32(sors) * 2.0f - 1.0f;
        quadratum  = q.y * q.y + q.w * q.w;
    } dum (quadratum > 1.0f || quadratum < 0.0001f);
    redde stereometria_quaternio_normalizare(q);
}

interior StereometriaQuaternio
_versio_quartae (
    i32 quartae)
{
    hic_manens constans f32 VERSIONES[IV][II] = {
        { 0.0f, 1.0f }, { 0.70710678f, 0.70710678f }, { 1.0f, 0.0f },
        { -0.70710678f, 0.70710678f }
    };
    StereometriaQuaternio q;

    q.x = 0.0f;
    q.y = VERSIONES[quartae % IV][ZEPHYRUM];
    q.z = 0.0f;
    q.w = VERSIONES[quartae % IV][I];
    redde q;
}

interior f32
_inter (
    Sors* sors,
     f32  minimum,
     f32  maximum)
{
    f32 t = sors_f32(sors);

    redde minimum + (maximum - minimum) * t;
}

/* rem novam nulla prior tangit? */
interior b32
_vacat (
    constans HarenaRes* res,
                   i32  numerus,
    constans HarenaRes* nova,
                   f32  intervallum)
{
    f32 latitudo = harena_res_latitudo(nova->genus) + intervallum;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 d = latitudo + harena_res_latitudo(res[k].genus);
        f32 x = res[k].x - nova->x;
        f32 z = res[k].z - nova->z;

        si (x * x + z * z < d * d)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* in tabula mensae, @margo ab ora? Unitates mensae */
interior b32
_in_mensa (
    f32 x,
    f32 z,
    f32 margo)
{
    f32 a = HARENA_MENSAE_LONGA / HARENA_VORAGO_SCALA;
    f32 c = HARENA_MENSAE_LATA / HARENA_VORAGO_SCALA;
    f32 s = HARENA_MENSAE_ANGULUS / HARENA_VORAGO_SCALA;

    x = x < 0.0f ? -x : x;
    z = z < 0.0f ? -z : z;
    redde x < a - margo && z < c - margo
        && x + z < a + c - s - margo * 1.4142136f;
}

i32
harena_vorago_mensam_instruere (
            HarenaRes* res,
    HarenaCameraGenus  camera,
                  i64  semen)
{
               Sors  sors;
     constans Turma* turmae = MENSAE;
                i32  turmarum = ORDO(MENSAE);
                f32  a = HARENA_MENSAE_LONGA / HARENA_VORAGO_SCALA;
                f32  c = HARENA_MENSAE_LATA / HARENA_VORAGO_SCALA;
                i32  numerus = ZEPHYRUM;
                i32  k;
                i32  j;
                i32  n;

    si (camera == HARENA_CAMERA_LUDI)
    {
        redde harena_ludicrum_instruere(res, semen);
    }
    memset(res, ZEPHYRUM, HARENA_VORAGO_RES * magnitudo(*res));
    sors_seminare(&sors, semen, RIVUS_MENSAE);
    si (camera == HARENA_CAMERA_OFFICINAE)
    {
        turmae    = MENSAE_OFFICINAE;
        turmarum  = ORDO(MENSAE_OFFICINAE);
    }
    per (k = ZEPHYRUM; k < turmarum; k++)
    {
        constans Turma* t         = &turmae[k];
                   f32  latitudo  = harena_res_latitudo(t->genus);

        per (j = ZEPHYRUM; j < t->acervi; j++)
        {
            HarenaRes r;
                  i32 conatus;

            memset(&r, ZEPHYRUM, magnitudo(r));
            r.genus = t->genus;
            per (conatus = ZEPHYRUM; conatus < CONATUS; conatus++)
            {
                f32 z;

                r.x  = _inter(&sors, -a, a);
                r.z  = _inter(&sors, -c, c);
                z    = r.z - c * 0.5f;
                /* medium prope oram anteriorem foramini vacat */
                si (   _in_mensa(r.x, r.z, latitudo + 0.5f)
                    && r.x * r.x + z * z > (latitudo + 1.1f)
                    * (latitudo + 1.1f)
                    && _vacat(res, numerus, &r, 0.2f))
                {
                    frange;
                }
            }
            si (conatus == CONATUS)
            {
                redde ZEPHYRUM;
            }
            per (n = ZEPHYRUM; n < t->series; n++)
            {
                r.y             = (f32)n * t->altitudo;
                r.varietas      = sors_intra(&sors, XII);
                r.versio        = _versio(&sors);
                res[numerus++]  = r;
            }
        }
    }
    redde numerus;
}

/* locus fortuitus in regione */
interior vacuum
_in_regione (
    Sors* sors,
   Regio  regio,
     f32  latitudo,
     f32* x,
     f32* z)
{
    f32 a = HARENA_CAMERAE_LONGA - latitudo - 0.1f;
    f32 c = HARENA_CAMERAE_LATA - latitudo - 0.1f;

    *x = _inter(sors, -a, a);
    *z = _inter(sors, -c, c);
    si (regio == REGIO_MURI)
    {
        i32 latus = sors_intra(sors, V);
        f32 longe = _inter(sors, 0.0f, 1.1f);

        si (latus < II)
        {
            *x = latus ? a - longe : longe - a;
        }
        alioquin
        {
            /* a tergo saepius: ibi nihil tegunt */
            *z = latus < IV ? longe - c : c - longe;
        }
    }
    alioquin si (regio == REGIO_MENSAE)
    {
        *x *= 0.62f;
        *z *= 0.75f;
    }
}

i32
harena_vorago_cameram_instruere (
            HarenaRes* res,
    HarenaCameraGenus  camera,
                  i64  semen)
{
              Sors  sors;
               b32  officina  = camera == HARENA_CAMERA_OFFICINAE;
    constans Certa* certae    = officina ? CERTAE_OFFICINAE : CERTAE;
    constans Turba* turbae =
        officina ? CAMERAE_OFFICINAE : CAMERAE;
     i32 certarum =
         officina ? ORDO(CERTAE_OFFICINAE) : ORDO(CERTAE);
     i32 turbarum = officina ? ORDO(CAMERAE_OFFICINAE)
         : ORDO(CAMERAE);
     i32 numerus = ZEPHYRUM;
     i32 k;
     i32 j;

    si (camera == HARENA_CAMERA_LUDI)
    {
        certae    = CERTAE_LUDI;
        turbae    = CAMERAE_LUDI;
        certarum  = ORDO(CERTAE_LUDI);
        turbarum  = ORDO(CAMERAE_LUDI);
    }
    memset(res, ZEPHYRUM, HARENA_VORAGO_RES * magnitudo(*res));
    sors_seminare(&sors, semen, RIVUS_CAMERAE);
    per (k = ZEPHYRUM; k < certarum; k++)
    {
        HarenaRes* r = &res[numerus++];

        r->genus     = certae[k].genus;
        r->x         = certae[k].x;
        r->z         = certae[k].z;
        r->varietas  = sors_intra(&sors, XII);
        r->versio    = _versio_quartae(certae[k].quartae);
    }
    per (k = ZEPHYRUM; k < turbarum; k++)
    {
        f32 latitudo = harena_res_latitudo(turbae[k].genus);

        per (j = ZEPHYRUM; j < turbae[k].numerus; j++)
        {
            HarenaRes r;
                  i32 conatus;

            memset(&r, ZEPHYRUM, magnitudo(r));
            r.genus     = turbae[k].genus;
            r.varietas  = sors_intra(&sors, XII);
            r.versio    = _versio(&sors);
            per (conatus = ZEPHYRUM; conatus < CONATUS; conatus++)
            {
                f32 x;
                f32 z;

                _in_regione(&sors, turbae[k].regio, latitudo, &r.x,
                    &r.z);
                x = r.x - HARENA_CAMERAE_FORAMEN_X;
                z = r.z - HARENA_CAMERAE_FORAMEN_Z;
                si (   x * x + z * z > (latitudo + 1.0f)
                    * (latitudo + 1.0f)
                    && _vacat(res, numerus, &r, 0.12f))
                {
                    frange;
                }
            }
            si (conatus == CONATUS)
            {
                redde ZEPHYRUM;
            }
            res[numerus++] = r;
        }
    }
    redde numerus;
}

i32
harena_vorago_aulam_instruere (
            HarenaRes* res,
    HarenaCameraGenus  camera,
                  i64  semen)
{
    Sors sors;
     i32 numerus = ZEPHYRUM;
     i32 k;
     i32 j;

    memset(res, ZEPHYRUM, HARENA_VORAGO_RES * magnitudo(*res));
    sors_seminare(&sors, semen, RIVUS_AULAE);
    per (k = ZEPHYRUM; k < (i32)(magnitudo(AULAE_CERTAE)
        / magnitudo(AULAE_CERTAE[ZEPHYRUM])); k++)
    {
        HarenaRes* r = &res[numerus++];

        r->genus     = AULAE_CERTAE[k].genus;
        r->x         = AULAE_CERTAE[k].x;
        r->z         = AULAE_CERTAE[k].z;
        r->varietas  = sors_intra(&sors, XII);
        r->versio    = k == ZEPHYRUM ? _versio_quartae(ZEPHYRUM)
            : _versio(&sors);
    }
    per (k = ZEPHYRUM; k < (i32)(magnitudo(AULAE)
        / magnitudo(AULAE[ZEPHYRUM])); k++)
    {
                      HarenaResGenus genus = camera
                          == HARENA_CAMERA_OFFICINAE
                          && AULAE[k].genus == HARENA_RES_ARCA
                          ? HARENA_RES_LEBES : AULAE[k].genus;
                      f32 latitudo  =
                          harena_res_latitudo(genus);
           constans Cella* c         = &CELLAE[AULAE[k].cella];
                      b32  ad_murum = genus
                          < HARENA_RES_FORMAE;

        per (j = ZEPHYRUM; j < AULAE[k].numerus; j++)
        {
            HarenaRes r;
                  i32 conatus;

            memset(&r, ZEPHYRUM, magnitudo(r));
            r.genus     = genus;
            r.varietas  = sors_intra(&sors, XII);
            r.versio    = _versio(&sors);
            per (conatus = ZEPHYRUM; conatus < CONATUS; conatus++)
            {
                f32 margo  = latitudo + 0.1f;
                f32 a_porta;

                r.x = _inter(&sors, c->minimum_x + margo, c->maximum_x
                    - margo);
                r.z = _inter(&sors, c->minimum_z + margo, c->maximum_z
                    - margo);
                /* viae portarum patent */
                a_porta = r.x > 0.0f ? r.x - 9.5f : -9.5f - r.x;
                si (a_porta < 3.5f && r.z > -3.2f && r.z < 3.2f)
                {
                    perge;
                }
                si (   ad_murum && r.z > c->minimum_z + 2.6f
                    && r.z < c->maximum_z - 2.6f
                    && r.x > c->minimum_x + 2.6f
                    && r.x < c->maximum_x - 2.6f)
                {
                    perge;
                }
                si (_vacat(res, numerus, &r, 0.15f))
                {
                    frange;
                }
            }
            si (conatus == CONATUS)
            {
                redde ZEPHYRUM;
            }
            res[numerus++] = r;
        }
    }
    redde numerus;
}
