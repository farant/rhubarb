/* tools/personae_specimen.c - bin/personae_specimen: personae cum
 * cyclis suis SPECTANDAE, sine ludo
 *
 * Personae I .. IV ex bibliotheca rerum (statuae/<nomen>.glb) in prato
 * stant et cyclos "idle", "talk", "walk" ostendunt: ex se per vices, aut
 * ut clavis iubet. Ambulans vere progreditur (in orbem circa locum
 * suum), ergo pes labens statim videtur. Cyclus qui deest praeteritur.
 *
 * Usus: bin/personae_specimen (-usus). Claves in fenestra scriptae sunt.
 */

/* <aedilis obiectum="build/fabrica/provenientia/personae_specimen.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "captura.h"
#include "chorda.h"
#include "delineare_mandata.h"
#include "diurnum.h"
#include "filum.h"
#include "forma_locanda.h"
#include "horologium_ludi.h"
#include "lectiones.h"
#include "ligamina.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_glb.h"
#include "statua_mensura.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_personae_specimen;

#define DIRECTORIUM        "build/personae_specimen"
#define TABULAE_LATITUDO   320u
#define TABULAE_ALTITUDO   180u
#define PICTIONES_MAXIMAE  4096u
#define LOCATAE_MAXIMAE    64u
#define PERSONAE_MAXIMAE   IV
#define ALTITUDO           1.85f       /* cum pilleo, ut mercator */
#define INTERVALLUM        2.6f
#define ORBIS_RADIUS       0.75f
#define MISCENDI           0.22f       /* secundae inter cyclos */
#define VICIS              6.0f        /* secundae cycli per vices */
#define CONVERTENDI        5.0f        /* per secundam */
#define SOLI_TEGULAE       XVI

nomen enumeratio {
    ACTUS_QUIES = ZEPHYRUM,
    ACTUS_SERMO,
    ACTUS_GRESSUS,
    ACTUUM
} Actus;

nomen enumeratio {
    ACTIO_QUIES = ZEPHYRUM,            /* I .. III: ordine Actus */
    ACTIO_SERMO,
    ACTIO_GRESSUS,
    ACTIO_VICES,
    ACTIO_SINISTRORSUM,
    ACTIO_DEXTRORSUM,
    ACTIO_PROPIUS,
    ACTIO_LONGIUS,
    ACTIO_EXI,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_QUIES, LIGAMEN_RUNA, '1' },
    { ACTIO_SERMO, LIGAMEN_RUNA, '2' },
    { ACTIO_GRESSUS, LIGAMEN_RUNA, '3' },
    { ACTIO_VICES, LIGAMEN_RUNA, 'a' },
    { ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_PROPIUS, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_LONGIUS, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { ACTIO_EXI, LIGAMEN_RUNA, 'q' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

hic_manens constans character* constans CYCLI[ACTUUM] = {
    "idle", "talk", "walk"
};

/* fenestra ASCII est */
hic_manens constans character* constans ACTUUM_TITULI[ACTUUM] = {
    "standing", "talking", "walking"
};

/* quantum cyclus "walk" per secundam progrediatur, in altitudinibus
 * personae: ex pede stante mensum. Ignotae medium habent */
nomen structura {
    constans character* titulus;
                   f32  gradus;
} Celeritas;

hic_manens constans Celeritas CELERITATES[] = {
    { "npc-crow", 0.466f }, { "npc-owl", 0.153f }
};

#define CELERITAS_IGNOTA  0.4f

nomen structura {
    constans character* res;
    constans character* personae[PERSONAE_MAXIMAE];
                   i32  personarum;
    constans character* capturae;
    constans character* basis;
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;        /* 0: sine fine */
                   s32  actus;         /* -1: per vices */
                   f32  gyrus;
                   b32  occulta;
                   b32  fixus;
} Optiones;

nomen structura {
    FormaLocanda forma;
             s32 cycli[ACTUUM];        /* -1: deest */
             f32 celeritas;            /* unitates per secundam */
             i32 actus;
             i32 prior;
             f32 tempus;
             f32 tempus_prius;
             f32 x;
             f32 z;
             f32 centrum;              /* orbis, in axe x */
             f32 facies;               /* radiani: frons ad (sin, cos) */
} Persona;

nomen structura {
             Piscina* piscina;
         Proscaenium  pro;
            Ligamina  ligamina;
      HorologiumLudi  tempus;
             Captura  captura;
     TabulaPixelorum* scriptura;
        FormaLocanda  solum;
             Persona  personae[PERSONAE_MAXIMAE];
                 i32  personarum;
                 i32  actus;
                 b32  vices;
                 f32  vicis_tempus;
                 f32  gyrus;           /* gradus */
                 f32  distantia;
                 i32  quadra;
                 b32  fractum;
} Cursus;


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: personae_specimen [NAME ...] [-res DIR]\n"
        "           [-actus idle|talk|walk] [-gyrus DEGREES]\n"
        "           [-magnitudo WxH] [-occulta] [-fixus]\n"
        "           [-quadra N] [-capturae A,B] [-basis PATH]\n"
        "Shows up to four figures of the asset library standing,\n"
        "talking and walking. Without names: npc-crow npc-owl.\n"
        "-fixus gives the same frames twice.\n");
    redde II;
}

interior b32
_actum_legere (
    constans character* valor,
                   s32* actus)
{
    i32 k;

    per (k = ZEPHYRUM; k < ACTUUM; k++)
    {
        si (strcmp(valor, CYCLI[k]) == ZEPHYRUM)
        {
            *actus = (s32)k;
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_optionem_legere (
              Optiones* o,
    constans character* titulus,
    constans character* valor)
{
    integer latitudo;
    integer altitudo;

    si (strcmp(titulus, "-res") == ZEPHYRUM)
    {
        o->res = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-capturae") == ZEPHYRUM)
    {
        o->capturae = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-basis") == ZEPHYRUM)
    {
        o->basis = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-actus") == ZEPHYRUM)
    {
        redde _actum_legere(valor, &o->actus);
    }
    si (strcmp(titulus, "-gyrus") == ZEPHYRUM)
    {
        o->gyrus = (f32)atof(valor);
        redde VERUM;
    }
    si (strcmp(titulus, "-quadra") == ZEPHYRUM)
    {
        o->quadra = (i32)atoi(valor);
        redde o->quadra > ZEPHYRUM && o->quadra < 1000000u;
    }
    si (   strcmp(titulus, "-magnitudo") == ZEPHYRUM
        && sscanf(valor, "%dx%d", &latitudo, &altitudo) == II
        && latitudo >= 160 && altitudo >= 90 && latitudo <= 7680
        && altitudo <= 4320)
    {
        o->latitudo = (i32)latitudo;
        o->altitudo = (i32)altitudo;
        redde VERUM;
    }
    redde FALSUM;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->basis     = DIRECTORIUM "/quadrum";
    o->latitudo  = 1280u;
    o->altitudo  = 720u;
    o->actus     = -I;
    per (k = I; k < argc; k++)
    {
        si (argv[k][ZEPHYRUM] != '-')
        {
            si (o->personarum >= PERSONAE_MAXIMAE || strlen(argv[k])
                > C)
            {
                redde FALSUM;
            }
            o->personae[o->personarum++] = argv[k];
        }
        alioquin si (strcmp(argv[k], "-occulta") == ZEPHYRUM)
        {
            o->occulta = VERUM;
        }
        alioquin si (strcmp(argv[k], "-fixus") == ZEPHYRUM)
        {
            o->fixus = VERUM;
        }
        alioquin si (   k + I < argc
                     && _optionem_legere(o, argv[k], argv[k + I]))
        {
            k++;
        }
        alioquin
        {
            fprintf(stderr, "personae_specimen: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    si (o->personarum == ZEPHYRUM)
    {
        o->personae[ZEPHYRUM]  = "npc-crow";
        o->personae[I]         = "npc-owl";
        o->personarum          = II;
    }
    redde VERUM;
}


/* ==================================================
 * Scaena
 * ================================================== */

/* tegulae duobus coloribus: progressus in eis legitur */
interior b32
_solum_struere (
    Cursus* cursus)
{
        StatuaStructor* s     = statua_structor_creare(cursus->piscina);
    StereometriaVector  infra = stereometria_vector(0.0f, -10.0f, 0.0f);
                   s32  herbae[II];
                   s32  a;
                   s32  b;

    herbae[ZEPHYRUM]  = statua_structor_materia(s, 118.0f, 160.0f,
        82.0f, FALSUM);
    herbae[I]         = statua_structor_materia(s, 108.0f, 150.0f,
        74.0f, FALSUM);
    per (a = -SOLI_TEGULAE; a < SOLI_TEGULAE; a++)
    {
        per (b = -SOLI_TEGULAE; b < SOLI_TEGULAE; b++)
        {
                           f32 x    = (f32)a;
                           f32 z    = (f32)b;
                           s32 m    = herbae[(a + b) & I];
            StereometriaVector p00  = stereometria_vector(x, 0.0f, z);
            StereometriaVector p10  = stereometria_vector(x + 1.0f,
                0.0f, z);
            StereometriaVector p01  = stereometria_vector(x, 0.0f,
                z + 1.0f);
            StereometriaVector p11  = stereometria_vector(x + 1.0f,
                0.0f, z + 1.0f);

            statua_structor_triangulum(s, m, p00, p10, p11, infra,
                NIHIL);
            statua_structor_triangulum(s, m, p00, p11, p01, infra,
                NIHIL);
        }
    }
    redde forma_locanda_finire(cursus->piscina, s, &cursus->solum);
}

interior f32
_celeritas (
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < (i32)(magnitudo(CELERITATES)
        / magnitudo(CELERITATES[ZEPHYRUM])); k++)
    {
        si (strcmp(titulus, CELERITATES[k].titulus) == ZEPHYRUM)
        {
            redde CELERITATES[k].gradus * ALTITUDO;
        }
    }
    redde CELERITAS_IGNOTA * ALTITUDO;
}

interior b32
_personam_legere (
                      Cursus* cursus,
    constans BibliothecaRerum* bibliotheca,
          constans character* titulus,
                     Persona* p)
{
    StatuaFructus fructus;
        character res[CXXVIII];
        character via[BIBLIOTHECA_RERUM_VIA_MAXIMA];
              i32 k;

    sprintf(res, "statuae/%s.glb", titulus);
    si (!bibliotheca_rerum_invenire(bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, res, NIHIL, via,
        BIBLIOTHECA_RERUM_VIA_MAXIMA))
    {
        fprintf(stderr, "personae_specimen: no model %s in the asset"
            " library (-res DIR)\n", res);
        redde FALSUM;
    }
    fructus = statua_glb_legere(filum_legere_totum(via,
        cursus->piscina), cursus->piscina);
    si (!fructus.successus)
    {
        fprintf(stderr, "personae_specimen: %s: %.*s\n", via,
            (integer)fructus.error.mensura,
            (constans character*)fructus.error.datum);
        redde FALSUM;
    }
    si (!forma_locanda_vestire(cursus->piscina, fructus.statua,
        ALTITUDO, &p->forma))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < ACTUUM; k++)
    {
        p->cycli[k] = statua_cyclum_invenire(fructus.statua, CYCLI[k],
            NIHIL);
        imprimere("personae_specimen: %s: %s %s\n", titulus, CYCLI[k],
            p->cycli[k] < ZEPHYRUM ? "missing" : "ok");
    }
    p->celeritas = _celeritas(titulus);
    redde VERUM;
}

interior b32
_personas_legere (
               Cursus* cursus,
    constans Optiones* o)
{
    BibliothecaRerum bibliotheca;
                 i32 k;

    (vacuum)bibliotheca_rerum_aperire(&bibliotheca, o->res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    per (k = ZEPHYRUM; k < o->personarum; k++)
    {
        Persona* p = &cursus->personae[k];

        si (!_personam_legere(cursus, &bibliotheca, o->personae[k], p))
        {
            redde FALSUM;
        }
        p->centrum = INTERVALLUM * ((f32)k
            - 0.5f * (f32)(o->personarum - I));
        p->x       = p->centrum;
        p->z       = ORBIS_RADIUS;
    }
    cursus->personarum = o->personarum;
    redde VERUM;
}


/* ==================================================
 * Gradus
 * ================================================== */

/* angulus in [-PI, PI] */
interior f32
_angulum_reducere (
    f32 a)
{
    f64 plenus = 2.0 * (f64)STEREOMETRIA_PI;

    redde (f32)((f64)a - plenus * floor((f64)a / plenus + 0.5));
}

/* circa centrum ambulans; distans ab orbe ad eum flectitur */
interior f32
_facies_ambulantis (
    constans Persona* p)
{
    f32 dx     = p->x - p->centrum;
    f32 dz     = p->z;
    f32 radius = (f32)sqrt((f64)(dx * dx + dz * dz));
    f32 error  = (radius - ORBIS_RADIUS) / ORBIS_RADIUS;

    error = error > 1.0f ? 1.0f : error < -1.0f ? -1.0f : error;
    redde (f32)atan2((f64)dx, (f64)dz) + 0.5f * STEREOMETRIA_PI
        + error;
}

interior vacuum
_personam_gradi (
    Persona* p,
        i32  actus,
        f32  dt)
{
    constans Statua* statua = p->forma.statua;
                f32  petita;
                f32  pondus;

    si (p->cycli[actus] < ZEPHYRUM)
    {
        actus = ACTUS_QUIES;
    }
    si (actus != p->actus)
    {
        p->prior         = p->actus;
        p->tempus_prius  = p->tempus;
        p->actus         = actus;
        p->tempus        = 0.0f;
    }
    p->tempus        += dt;
    p->tempus_prius  += dt;
    pondus = p->tempus / MISCENDI;
    petita = p->actus == ACTUS_GRESSUS ? _facies_ambulantis(p)
        : 0.0f;            /* stans et loquens: ad spectatorem */
    p->facies += _angulum_reducere(petita - p->facies)
        * (dt * CONVERTENDI > 1.0f ? 1.0f : dt * CONVERTENDI);
    si (p->actus == ACTUS_GRESSUS)
    {
        f32 via = p->celeritas * dt * (pondus < 1.0f ? pondus : 1.0f);

        p->x += via * (f32)sin((f64)p->facies);
        p->z += via * (f32)cos((f64)p->facies);
    }
    si (p->cycli[p->actus] < ZEPHYRUM)
    {
        redde;                          /* ne quies quidem adest */
    }
    si (pondus < 1.0f && p->cycli[p->prior] >= ZEPHYRUM)
    {
        s32 a = p->cycli[p->prior];
        s32 b = p->cycli[p->actus];

        statua_positura_mixta(statua, a, (f32)fmod(
            (f64)p->tempus_prius, (f64)statua->cycli[a].duratio), b,
            p->tempus, pondus, p->forma.matrices);
        redde;
    }
    statua_positura(statua, p->cycli[p->actus], (f32)fmod(
        (f64)p->tempus, (f64)statua->cycli[p->cycli[p->actus]].duratio),
        p->forma.matrices);
}

interior vacuum
_gradi (
    Cursus* cursus,
       f32  dt)
{
    Ligamina* l = &cursus->ligamina;
         i32  k;

    per (k = ACTIO_QUIES; k <= ACTIO_GRESSUS; k++)
    {
        si (ligamina_ictum(l, k))
        {
            cursus->actus = k - ACTIO_QUIES;
            cursus->vices = FALSUM;
        }
    }
    si (ligamina_ictum(l, ACTIO_VICES))
    {
        cursus->vices         = VERUM;
        cursus->vicis_tempus  = 0.0f;
    }
    si (cursus->vices)
    {
        cursus->vicis_tempus += dt;
        si (cursus->vicis_tempus >= VICIS)
        {
            cursus->vicis_tempus  = 0.0f;
            cursus->actus         = (cursus->actus + I) % ACTUUM;
        }
    }
    cursus->gyrus += 80.0f * dt * ligamina_axis(l, ACTIO_SINISTRORSUM,
        ACTIO_DEXTRORSUM, 0.0f);
    cursus->distantia -= 5.0f * dt * ligamina_axis(l, ACTIO_LONGIUS,
        ACTIO_PROPIUS, 0.0f);
    cursus->distantia = cursus->distantia < 3.0f ? 3.0f
        : cursus->distantia > 16.0f ? 16.0f : cursus->distantia;
    per (k = ZEPHYRUM; k < cursus->personarum; k++)
    {
        _personam_gradi(&cursus->personae[k], cursus->actus, dt);
    }
}


/* ==================================================
 * Pictura
 * ================================================== */

interior vacuum
_scribere (
                Cursus* cursus,
                   i32  y,
    constans character* textus)
{
    chorda c = chorda_ex_literis(textus, cursus->piscina);

    tabula_pixelorum_pingere_chordam(cursus->scriptura, VII, y + I, c,
        RGB(XX, XXV, XXXV));
    tabula_pixelorum_pingere_chordam(cursus->scriptura, VI, y, c,
        RGB(CCL, CCL, CCXL));
}

interior vacuum
_scripturam_pingere (
    Cursus* cursus)
{
    PiscinaNotatio nota = piscina_notare(cursus->piscina);
         character textus[LXIV];

    tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
    sprintf(textus, "%s%s", ACTUUM_TITULI[cursus->actus],
        cursus->vices ? " (taking turns)" : "");
    _scribere(cursus, V, textus);
    _scribere(cursus, TABULAE_ALTITUDO - XXII,
        "1 stand  2 talk  3 walk  A take turns");
    _scribere(cursus, TABULAE_ALTITUDO - XII,
        "Arrows turn and zoom  Q quit");
    (vacuum)pictrix_tabulam_pingere(cursus->pro.pictrix,
        cursus->scriptura, VERUM);
    piscina_reficere(cursus->piscina, nota);
}

interior b32
_capere (
                vacuum* ctx,
    constans character* via)
{
    Cursus* cursus = (Cursus*)ctx;

    redde captura_quadrum_scribere(&cursus->captura,
        cursus->pro.pictrix, cursus->piscina, via);
}

interior vacuum
_pingere (
    Cursus* cursus)
{
       DiurnumStatus dies    = diurnum_status(10.0f);
    StatuaPictrixLux lux     = dies.lux;
        StatuaOculus oculus;
                 f32 angulus = cursus->gyrus * STEREOMETRIA_PI / 180.0f;
                 i32 latitudo;
                 i32 altitudo;
                 i32 k;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXXX, CLXX,
        CCX)))
    {
        redde;       /* fenestra minuta */
    }
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    lux.umbrarum_distantia = 14.0f;
    statua_locatae_vacare(cursus->pro.index);
    forma_locanda_addere(cursus->pro.index, &cursus->solum, 0.0f, 0.0f,
        0.0f, 0.0f);
    per (k = ZEPHYRUM; k < cursus->personarum; k++)
    {
        Persona* p = &cursus->personae[k];

        forma_locanda_addere(cursus->pro.index, &p->forma, p->x, 0.0f,
            p->z, p->facies);
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = stereometria_vector(
        -cursus->distantia * (f32)sin((f64)angulus), 1.05f
        + 0.17f * cursus->distantia,
        cursus->distantia * (f32)cos((f64)angulus));
    oculus.gyrus        = cursus->gyrus;
    oculus.inclinatio   = 9.0f;
    oculus.campus       = 40.0f;
    oculus.prope        = 0.1f;
    oculus.illuminatum  = VERUM;
    oculus.lux          = dies.ad_lucem;
    si (   statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
           > ZEPHYRUM
        || !statua_locatae_scaenam_pingere(cursus->pro.index,
            cursus->pro.sp, &oculus, ZEPHYRUM, ZEPHYRUM, latitudo,
            altitudo, &lux, NIHIL))
    {
        cursus->fractum = VERUM;
    }
    _scripturam_pingere(cursus);
    si (captura_indicis_curare(&cursus->captura, &cursus->tempus.passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
}


/* ==================================================
 * Principale
 * ================================================== */

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
    Ligamina* l = &cursus->ligamina;
     Eventus  e;

    fenestra_perscrutari_eventus(cursus->pro.fenestra);
    dum (fenestra_obtinere_eventus(cursus->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            redde FALSUM;
        }
        (vacuum)ligamina_eventum_accipere(l, &e);
    }
    redde !ligamina_ictum(l, ACTIO_EXI)
        && !fenestra_debet_claudere(cursus->pro.fenestra);
}

interior b32
_fenestram_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "Personae";
    configuratio.latitudo  = o->latitudo;
    configuratio.altitudo  = o->altitudo;
    configuratio.vexilla   = o->occulta ? FENESTRA_OCCULTA
        : (FENESTRA_ORDINARIA | FENESTRA_CENTRATA);
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictiones                 = PICTIONES_MAXIMAE;
    optiones.locatae                   = LOCATAE_MAXIMAE;
    si (o->occulta)
    {
        optiones.pictrix.latitudo = o->latitudo;
        optiones.pictrix.altitudo = o->altitudo;
    }
    si (   !ligamina_initiare(&cursus->ligamina, LIGAMINA, LIGAMINUM,
            ACTIONES)
        || !proscaenium_fenestram_aperire(&cursus->pro, cursus->piscina,
            &configuratio)
        || !proscaenium_pictricem_aperire(&cursus->pro, cursus->piscina,
            &optiones))
    {
        redde FALSUM;
    }
    si (!o->occulta)
    {
        fenestra_monstrare(cursus->pro.fenestra);
        fenestra_focus(cursus->pro.fenestra);
    }
    redde VERUM;
}

interior vacuum
_ansa (
               Cursus* cursus,
    constans Optiones* o)
{
    s64 ms;

    horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
    dum (   _iussa_curare(cursus) && !cursus->fractum
         && !horologium_ludi_finitum(&cursus->tempus))
    {
        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            fenestra_expectare_eventus(cursus->pro.fenestra,
                (Mora)horologium_ludi_mora(&cursus->tempus));
            perge;
        }
        _gradi(cursus, (ms > C ? 100.0f : (f32)ms) / 1000.0f);
        _pingere(cursus);
        cursus->quadra++;
        si (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
        {
            frange;
        }
    }
}

interior integer
_ludere (
               Cursus* cursus,
    constans Optiones* o)
{
    PassusFixus passus;
            i32 relictae;

    memset(&passus, ZEPHYRUM, magnitudo(passus));
    si (   o->fixus && (!passus_fixus_initiare(&passus,
        PASSUS_FIXUS_ORDINARIUS) || (o->capturae
        && !passus_fixus_capturas_legere(&passus, o->capturae))))
    {
        redde _usus();
    }
    horologium_ludi_initiare(&cursus->tempus, &passus, XVI, NIHIL);
    cursus->captura.basis  = o->basis;
    cursus->vices          = o->actus < ZEPHYRUM;
    cursus->actus          = o->actus < ZEPHYRUM ? ACTUS_QUIES
        : (i32)o->actus;
    cursus->gyrus          = o->gyrus;
    cursus->distantia      = 7.0f;
    cursus->scriptura = tabula_pixelorum_creare_nuda(cursus->piscina,
        TABULAE_LATITUDO, TABULAE_ALTITUDO);
    si (!_personas_legere(cursus, o))
    {
        redde I;
    }
    si (   !cursus->scriptura || !_solum_struere(cursus)
        || !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !_fenestram_parare(cursus, o))
    {
        (vacuum)proscaenium_claudere(&cursus->pro);
        fprintf(stderr, "personae_specimen: cannot start (window,"
            " graphics card or memory)\n");
        redde I;
    }
    _ansa(cursus, o);
    imprimere("personae_specimen: finis: quadra %u\n", cursus->quadra);
    relictae = proscaenium_claudere(&cursus->pro);
    si (relictae > ZEPHYRUM)
    {
        fprintf(stderr, "personae_specimen: res machinae relictae:"
            " %u\n", relictae);
        redde I;
    }
    redde cursus->fractum ? I : ZEPHYRUM;
}

integer
principale (
      integer   argc,
    character** argv)
{
    Optiones  o;
     Piscina* piscina;
      Cursus* cursus;
     integer  exitus;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_personae_specimen))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("personae_specimen", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina  = piscina;
    exitus           = _ludere(cursus, &o);
    piscina_destruere(piscina);
    redde exitus;
}
