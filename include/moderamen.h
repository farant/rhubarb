/*
 * moderamen.h - moderamen: lectio moderaminum lusus (game pads)
 *
 * Quid quodque moderamen conexum agat, et quod sit, sine ulla
 * notitia ludi (project-specs/moderamen-spec.md). Caput hoc lectionem
 * et anulum tenet; fons platformae, sedes et zona mortua alibi.
 *
 * LECTIO: status moderaminis in momento uno. Bullae XVII ordine
 * "standard" W3C SECUNDUM LOCUM (non secundum litteram: bulla infera
 * A in Xbox est, B in Nintendo), deinde XV bullae extra sine sensu.
 * Baculi: s16, -32767 .. 32767; DEXTRORSUM et SURSUM positiva (W3C
 * deorsum positivum habet - hic non sequimur). Trahentes 0 .. 255;
 * bulla trahentis posita est ubi valor >= MODERAMEN_LIMEN_TRAHENTIS.
 *
 * ANULUS: notitiae fixae CCLVI, nulla allocatio. Notitia = tempus,
 * sedes, genus (conexa, seiuncta, mutata) et lectio TOTA illo
 * tempore: pressio et liberatio intra quadrum unum duae notitiae
 * sunt, ergo ictus brevis non perit. Fons addit, vocans haurit.
 *
 * ANULUS PLENUS: notitia "axium sola" est quae genus MUTATA habet et
 * bullas easdem ac status sedis ante eam.
 *   - nova axium sola, et notitia novissima sedis eiusdem axium sola:
 *     nova eam substituit (confusae crescit);
 *   - aliter notitia axium sola VETUSTISSIMA anuli removetur et nova
 *     in fine additur (remotae crescit);
 *   - nulla axium sola in anulo: nova axium sola omittitur (remotae
 *     crescit); nova cum bulla aut conexione perit (amissae crescit)
 *     - CCLVI mutationes bullarum non haustae, quod in usu non fit.
 * Bulla, conexio et seiunctio numquam alii cedunt.
 *
 * STATUS sedis (moderamen_anulus_lectio) ex omni notitia oblata
 * sequitur, etiam omissa aut hausta: semper verus.
 */

#ifndef MODERAMEN_H
#define MODERAMEN_H

/* <aedilis corpus="lib/moderamen.c"/> */

#include "latina.h"

#define MODERAMEN_SEDES_MAXIMAE     IV
#define MODERAMEN_ANULI_CAPACITAS   CCLVI
#define MODERAMEN_TITULI_MAXIMI     LXIV
#define MODERAMEN_AXIS_MAXIMUS      32767
#define MODERAMEN_TRAHENS_MAXIMUS   CCLV
#define MODERAMEN_LIMEN_TRAHENTIS   LXIV

/* Bullae: index bit in ModeramenLectio.bullae */
nomen enumeratio {
    MODERAMEN_BULLA_INFERA = ZEPHYRUM,   /* A (Xbox), crux (PS) */
    MODERAMEN_BULLA_DEXTRA,              /* B (Xbox), circulus */
    MODERAMEN_BULLA_SINISTRA,            /* X (Xbox), quadratum */
    MODERAMEN_BULLA_SUPERA,              /* Y (Xbox), triangulum */
    MODERAMEN_BULLA_UMERUS_SINISTER,
    MODERAMEN_BULLA_UMERUS_DEXTER,
    MODERAMEN_BULLA_TRAHENS_SINISTER,
    MODERAMEN_BULLA_TRAHENS_DEXTER,
    MODERAMEN_BULLA_SELECTIO,            /* view, share (PS), - */
    MODERAMEN_BULLA_INITIUM,             /* menu, options, + */
    MODERAMEN_BULLA_BACULUS_SINISTER,
    MODERAMEN_BULLA_BACULUS_DEXTER,
    MODERAMEN_BULLA_CRUX_SURSUM,
    MODERAMEN_BULLA_CRUX_DEORSUM,
    MODERAMEN_BULLA_CRUX_SINISTRA,
    MODERAMEN_BULLA_CRUX_DEXTRA,
    MODERAMEN_BULLA_DOMUS,               /* solum si systema dat */
    MODERAMEN_BULLAE_NOTAE,              /* XVII */
    MODERAMEN_BULLA_EXTRA = MODERAMEN_BULLAE_NOTAE,
    MODERAMEN_BULLAE_OMNES = XXXII
} ModeramenBulla;

nomen structura {
    i32 bullae;            /* bit k = bulla k pressa */
    s16 sinister_x;        /* baculus sinister; dextrorsum + */
    s16 sinister_y;        /* sursum + */
    s16 dexter_x;
    s16 dexter_y;
     i8 trahens_sinister;  /* 0 .. 255 */
     i8 trahens_dexter;
} ModeramenLectio;

nomen enumeratio {
    MODERAMEN_FAMILIA_IGNOTA = ZEPHYRUM,
    MODERAMEN_FAMILIA_XBOX,
    MODERAMEN_FAMILIA_PLAYSTATION,
    MODERAMEN_FAMILIA_NINTENDO,
    MODERAMEN_FAMILIA_ALIA
} ModeramenFamilia;

/* Quod moderamen sit. Familia pro titulis bullarum in pictura
 * postea. Signum stabile solum ubi platforma valorem unicum dat. */
nomen structura {
    ModeramenFamilia familia;
           character titulus[MODERAMEN_TITULI_MAXIMI]; /* ut systema
                                    * dat; sine NUL necessario */
                 i32 tituli_longitudo;
                 b32 signum_adest;
                 i64 signum;        /* 0 si non adest */
} ModeramenIdentitas;

nomen enumeratio {
    MODERAMEN_NOTITIA_CONEXA = I,
    MODERAMEN_NOTITIA_SEIUNCTA,
    MODERAMEN_NOTITIA_MUTATA
} ModeramenNotitiaGenus;

nomen structura {
                      s64 tempus_ms; /* horologium nostrum
                                      * (fenestra_tempus_ms) */
                      i32 sedes;     /* 0 .. SEDES_MAXIMAE - I */
    ModeramenNotitiaGenus genus;
          ModeramenLectio lectio;    /* tota; nulla post SEIUNCTA */
} ModeramenNotitia;

nomen structura {
                b32 conexa;
    ModeramenLectio lectio;
} ModeramenStatus;

/* Campi interni: per functiones solas tangendi */
nomen structura {
    ModeramenNotitia notitiae[MODERAMEN_ANULI_CAPACITAS];
                  i8 solae[MODERAMEN_ANULI_CAPACITAS]; /* axium sola */
                 i32 caput;     /* index notitiae vetustissimae */
                 i32 numerus;
                 i32 confusae;  /* substitutae in anulo pleno */
                 i32 remotae;   /* axium solae remotae aut omissae */
                 i32 amissae;   /* cum bulla aut conexione perditae */
     ModeramenStatus status[MODERAMEN_SEDES_MAXIMAE];
} ModeramenAnulus;

/* Anulum vacuum facere, sedes omnes seiunctas */
vacuum
moderamen_anulus_initiare (
    ModeramenAnulus* anulus);

/*
 * moderamen_anulus_addere - notitiam in anulum ponere (fons)
 *
 * Status sedis semper sequitur. Recusat (nihil mutat): anulus aut
 * notitia NIHIL, sedes extra fines, genus ignotum.
 *
 * Redde: VERUM si notitia in anulo est (addita aut substituta);
 *        FALSUM si recusata, omissa aut amissa
 */
b32
moderamen_anulus_addere (
              ModeramenAnulus* anulus,
    constans ModeramenNotitia* notitia);

/*
 * moderamen_anulus_haurire - notitiam vetustissimam tollere (vocans)
 *
 * Redde: VERUM et *exitus plenus; FALSUM si anulus vacuus (aut
 *        argumentum NIHIL)
 */
b32
moderamen_anulus_haurire (
     ModeramenAnulus* anulus,
    ModeramenNotitia* exitus);

/* Notitiae in anulo nondum haustae */
i32
moderamen_anulus_numerus (
    constans ModeramenAnulus* anulus);

/*
 * moderamen_anulus_lectio - lectio currens sedis
 *
 * Redde: lectio; NIHIL si sedes non conexa aut extra fines
 */
constans ModeramenLectio*
moderamen_anulus_lectio (
    constans ModeramenAnulus* anulus,
                         i32  sedes);

/* Estne bulla pressa? FALSUM pro bulla extra fines aut lectione
 * NIHIL */
b32
moderamen_lectio_bulla (
    constans ModeramenLectio* lectio,
                         i32  bulla);

#endif /* MODERAMEN_H */
