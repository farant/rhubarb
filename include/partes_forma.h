/* partes_forma.h - quid pars loci subterranei sit: genus, thema,
 * mensurae
 *
 * PARS est res una modularis: in origine sua stat (medium vestigii,
 * y = 0 solum), per quartas partes gyri solum vertitur, et cum
 * vicinis in craticula unius unitatis congruit. Genus et mensurae in
 * omni themate eadem sunt: solum speciem thema mutat.
 *
 * MENSURAE integrae, in QUARTIS unitatis (ut hypogeum_partes.h).
 *
 * Unitas una = unitas mundi (persona II alta).
 */
#ifndef PARTES_FORMA_H
#define PARTES_FORMA_H

#include "latina.h"

#define PARTES_MURI_ALTITUDO    1.5f    /* summum muri */
#define PARTES_MURI_IMUM        (-1.0f) /* infra solum */
#define PARTES_QUARTA           0.25f
#define PARTES_LATUS_MINIMUM    4       /* quartae */
#define PARTES_LATUS_MAXIMUM    96
#define PARTES_ALTITUDO_MAXIMA  32      /* a solo, utroque versus */
#define PARTES_AQUAE_LIBRA      (-0.4f)

nomen enumeratio {
    PARTES_CAVERNA = ZEPHYRUM,
    PARTES_CELLA,
    PARTES_CISTERNA,
    PARTES_THEMATA
} PartesThema;

nomen enumeratio {
    PARS_SOLUM = ZEPHYRUM,    /* lamina: summum planum, latera rupes */
    PARS_AQUA,                /* superficies in PARTES_AQUAE_LIBRA */
    PARS_MURUS,               /* secundum x, crassitudo I, frons +z */
    PARS_OSTIUM,              /* IV unitates longum, III patent */
    PARS_ANGULUS,             /* fines murorum tegit */
    PARS_COLUMNA,             /* libera */
    PARS_STALAGMITAE,         /* cella: columna fracta */
    PARS_SUGGESTUS,           /* summum planum: in eo statur */
    PARS_MOLES,               /* petra solida, summum asperum */
    PARS_PONS,                /* secundum x */
    PARS_RIPA,                /* secundum x; solum ad -z, aqua ad +z */
    PARS_RIPAE_ANGULUS,       /* lapis ubi ripae duae conveniunt */
    PARS_FUNGI,
    PARS_RUDERA,
    PARS_DOLIUM,
    PARS_ARCA,
    PARS_ARA,                 /* sacellum: crux et candelae */
    PARS_CRYSTALLI,           /* lucentes; haec omnia sine corpore */
    PARS_OSSA,
    PARS_FILICES,
    PARS_AMPHORAE,
    PARS_NYMPHAEAE,           /* in PARTES_AQUAE_LIBRA natant */
    PARTES_GENERA
} PartisGenus;

/* mensurae quas genus non legit neglegantur; vide
 * partes_hypogei_forma pro ordinariis */
nomen structura {
    PartisGenus genus;
            i32 longitudo;    /* x */
            i32 latitudo;     /* z: SOLUM, AQUA, SUGGESTUS, MOLES, PONS */
            s32 imum;         /* SOLUM, SUGGESTUS, MOLES */
            s32 summum;       /* SUGGESTUS, MOLES */
            i32 varietas;     /* semen: eadem, eadem pars */
} PartisForma;

#endif /* PARTES_FORMA_H */
