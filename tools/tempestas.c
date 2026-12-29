/* tools/tempestas.c - bin/tempestas: caelum, res cadentes, pulvis et
 * soni ambientes SINE AMBULATORE
 *
 * Demonstratio partium machinae Ginger Ale quas ludus quivis sumere
 * potest: aura (quale caelum), aura_lux (aura in lucem), diurnum
 * (hora in lucem), cadentia_viva (nix, pluvia, folia), pulvis (sub
 * pila saltante), sonus_ambiens (strata loci). Mundus hic planities
 * est, arbores sex, pila una; nec terrenum, nec persona, nec
 * constitutio. Quod ludus ipse dare debet hic totum videtur:
 *   _arborem_legere    ubi arbores sint (folia inde cadunt)
 *   _solum_legere      altitudo soli
 *   _locum_legere      quid circa auditorem sonet
 *   _viam_soni         ubi plagulae sonorum iaceant
 *
 * Usus: bin/tempestas (-usus). Claves in fenestra scriptae sunt.
 */

/* <aedilis obiectum="build/fabrica/provenientia/tempestas.c"/> */

#include "latina.h"
#include "acta_ludi.h"
#include "aura.h"
#include "aura_lux.h"
#include "bibliotheca_rerum.h"
#include "cadentia_viva.h"
#include "captura.h"
#include "chorda.h"
#include "delineare_mandata.h"
#include "diurnum.h"
#include "filum.h"
#include "horologium_ludi.h"
#include "lectiones.h"
#include "ligamina.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "pulvis.h"
#include "sonitus.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_tempestas;

#define DIRECTORIUM           "build/tempestas"
#define TABULAE_LATITUDO      320u
#define TABULAE_ALTITUDO      180u
#define PICTIONES_MAXIMAE     8192u
#define LOCATAE_MAXIMAE       4096u
#define ARBORES               VI
#define TEMPORA               IV
/* cella arborum: cadentia_viva cellas circa spectatorem temptat */
#define CELLA                 4.0f
#define VENTUS_BASIS          0.15f
#define VENTUS_PLENUS         0.4f    /* flexio: sonus venti plenus */
#define ORBITAE_RADIUS        4.5f
#define SALTUS_TEMPUS         1.1f    /* secundae */
#define SALTUS_ALTITUDO       1.6f
#define DIES_SECUNDAE         120.0f
/* gradus aequi integras ms habent: bibliothecae ms accipiunt */
#define GRADUS_PER_SECUNDAM   C
#define GRADUS_MS             ((s64)(M / GRADUS_PER_SECUNDAM))
#define GRADUS_PER_QUADRUM    X
#define ACTA_MAXIMA           8192u

nomen enumeratio {
    ACTIO_SERENA = ZEPHYRUM,          /* I .. V: genera aurae */
    ACTIO_NUBILA,
    ACTIO_PLUVIA,
    ACTIO_IMBER,
    ACTIO_NIX,
    ACTIO_TEMPUS_ANNI,
    ACTIO_HORA,
    ACTIO_DIES,
    ACTIO_SINISTRORSUM,
    ACTIO_DEXTRORSUM,
    ACTIO_EXI,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_SERENA, LIGAMEN_RUNA, '1' },
    { ACTIO_NUBILA, LIGAMEN_RUNA, '2' },
    { ACTIO_PLUVIA, LIGAMEN_RUNA, '3' },
    { ACTIO_IMBER, LIGAMEN_RUNA, '4' },
    { ACTIO_NIX, LIGAMEN_RUNA, '5' },
    { ACTIO_TEMPUS_ANNI, LIGAMEN_RUNA, 't' },
    { ACTIO_HORA, LIGAMEN_RUNA, 'h' },
    { ACTIO_DIES, LIGAMEN_RUNA, 'd' },
    { ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_EXI, LIGAMEN_RUNA, 'q' }
};

/* quod in actis stat, ordine Actio */
hic_manens constans character* constans ACTIONUM_TITULI[] = {
    "serena", "nubila", "pluvia", "imber", "nix", "tempus", "hora",
    "dies", NIHIL
};
hic_manens constans ActaLudiForma ACTORUM_FORMA = {
    I, ACTIONUM_TITULI
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

/* x, z, scala */
hic_manens constans f32 LOCI_ARBORUM[ARBORES][III] = {
    { -7.0f, -5.0f, 1.0f }, { -2.5f, -9.0f, 1.25f },
    { 3.5f, -8.0f, 0.9f }, { 8.0f, -4.0f, 1.15f },
    { -10.5f, 1.5f, 1.1f }, { 10.5f, 2.5f, 0.95f }
};

/* coma per tempus anni; hieme nulla */
hic_manens constans f32 COMAE[TEMPORA][III] = {
    { 150.0f, 190.0f, 92.0f }, { 88.0f, 140.0f, 62.0f },
    { 208.0f, 120.0f, 44.0f }, { 0.0f, 0.0f, 0.0f }
};

hic_manens constans f32 HERBAE[TEMPORA][III] = {
    { 124.0f, 168.0f, 84.0f }, { 104.0f, 150.0f, 70.0f },
    { 150.0f, 138.0f, 78.0f }, { 136.0f, 128.0f, 98.0f }
};

/* fenestra ASCII est; tituli ordine temporum anni */
hic_manens constans character* constans TEMPORUM_TITULI[TEMPORA] = {
    "spring", "summer", "autumn", "winter"
};

hic_manens constans character* constans AURARUM_TITULI[AURA_GENERA] = {
    "clear", "cloudy", "rain", "downpour", "snow"
};

nomen structura {
     constans character* res;
     constans character* capturae;
     constans character* basis;
     constans character* acta;          /* iteranda */
     constans character* inscribe;
                    i32  latitudo;
                    i32  altitudo;
                    i32  quadra;        /* 0: sine fine */
                    s32  aura;
                    i32  tempus_anni;
                    f32  hora;
                    f32  volumen;       /* 0: tacet */
                    b32  occulta;
                    b32  fixus;
} Optiones;

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Forma;

nomen structura {
             Piscina* piscina;
         Proscaenium  pro;
            Ligamina  ligamina;
      HorologiumLudi  tempus;
         GradusAequi  gradus;
            ActaLudi  iterata;        /* capacitas 0: nulla */
            ActaLudi  inscripta;
             Captura  captura;
     TabulaPixelorum* scriptura;
    BibliothecaRerum  bibliotheca;
               Forma  solum[TEMPORA];
               Forma  arbor[TEMPORA];
               Forma  pila;
               Forma  arcae;
                Aura  aura;
           AuraNubes  nubes;
       CadentiaMores  mores;
        CadentiaViva  cadentia;
              Pulvis  pulvis;
        SonusAmbiens  sonus;
         SonusBrevis  ictus;          /* pila solum tangit */
        PulvisCorpus  corpus;          /* pilae */
        PulvisCorpus  corpus_prius;    /* ante gradum ultimum */
                 f32  secundae;        /* pilae motae */
                 f32  hora;
                 b32  dies_currit;
                 i32  tempus_anni;
                 f32  ventus;
                 f32  gyrus;
                 f32  gyrus_prior;
                 i32  quadra;
                 b32  finitum;         /* acta exhausta */
                 b32  fractum;
} Cursus;


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: tempestas [-weather 1..5] [-season 0..3] [-hour H]\n"
        "                 [-volume 0..100] [-res DIR]\n"
        "                 [-magnitudo WxH] [-occulta] [-fixus]\n"
        "                 [-quadra N] [-capturae A,B] [-basis PATH]\n"
        "                 [-inscribe FILE] [-acta FILE]\n"
        "Weather, falling things, dust and sound without the\n"
        "walker. -fixus is silent and gives the same frames twice.\n"
        "-inscribe records the keys, -acta plays them back.\n");
    redde II;
}

interior b32
_optionem_legere (
              Optiones* o,
    constans character* titulus,
    constans character* valor)
{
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
    si (strcmp(titulus, "-acta") == ZEPHYRUM)
    {
        o->acta = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-inscribe") == ZEPHYRUM)
    {
        o->inscribe = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-basis") == ZEPHYRUM)
    {
        o->basis = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-weather") == ZEPHYRUM)
    {
        o->aura = (s32)atoi(valor) - I;
        redde o->aura >= ZEPHYRUM && o->aura < AURA_GENERA;
    }
    si (strcmp(titulus, "-season") == ZEPHYRUM)
    {
        o->tempus_anni = (i32)atoi(valor);
        redde valor[ZEPHYRUM] >= '0' && o->tempus_anni < TEMPORA;
    }
    si (strcmp(titulus, "-hour") == ZEPHYRUM)
    {
        o->hora = (f32)atof(valor);
        redde o->hora >= 0.0f && o->hora < 24.0f;
    }
    si (strcmp(titulus, "-volume") == ZEPHYRUM)
    {
        o->volumen = (f32)atof(valor) / 100.0f;
        redde o->volumen >= 0.0f && o->volumen <= 1.0f;
    }
    si (strcmp(titulus, "-quadra") == ZEPHYRUM)
    {
        o->quadra = (i32)atoi(valor);
        redde o->quadra > ZEPHYRUM && o->quadra < 1000000u;
    }
    si (strcmp(titulus, "-magnitudo") == ZEPHYRUM)
    {
        integer latitudo;
        integer altitudo;

        si (   sscanf(valor, "%dx%d", &latitudo, &altitudo) != II
            || latitudo < 160 || altitudo < 90 || latitudo > 7680
            || altitudo > 4320)
        {
            redde FALSUM;
        }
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
    o->basis        = DIRECTORIUM "/quadrum";
    o->latitudo     = 1280u;
    o->altitudo     = 720u;
    o->aura         = AURA_PLUVIA;
    o->tempus_anni  = II;
    o->hora         = 10.0f;
    o->volumen      = 0.6f;
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-occulta") == ZEPHYRUM)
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
            fprintf(stderr, "tempestas: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Statuae
 * ================================================== */

interior b32
_formam_finire (
           Piscina* piscina,
    StatuaStructor* s,
             Forma* forma)
{
    constans Statua* statua = statua_structor_finire(s);

    si (!statua)
    {
        redde FALSUM;
    }
    forma->statua    = statua;
    forma->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)statua->nodorum
        * magnitudo(StereometriaMatrix), VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

/* planities in tegulas secta: pictor lucis per vertices nebulam
 * lenius miscet quam per triangula duo ingentia */
interior b32
_solum_struere (
    Piscina* piscina,
        i32  tempus,
      Forma* forma)
{
        StatuaStructor* s       = statua_structor_creare(piscina);
                   s32  materia = statua_structor_materia(s,
                       HERBAE[tempus][ZEPHYRUM], HERBAE[tempus][I],
                       HERBAE[tempus][II], FALSUM);
    StereometriaVector infra    = stereometria_vector(0.0f, -10.0f,
        0.0f);
                   s32 a;
                   s32 b;

    per (a = -X; a < X; a++)
    {
        per (b = -X; b < X; b++)
        {
                           f32 l    = 8.0f;
                           f32 x    = (f32)a * l;
                           f32 z    = (f32)b * l;
            StereometriaVector p00  = stereometria_vector(x, 0.0f, z);
            StereometriaVector p10 = stereometria_vector(x + l, 0.0f,
                z);
            StereometriaVector p01 = stereometria_vector(x, 0.0f,
                z + l);
            StereometriaVector p11 = stereometria_vector(x + l, 0.0f,
                z + l);

            statua_structor_triangulum(s, materia, p00, p10, p11, infra,
                NIHIL);
            statua_structor_triangulum(s, materia, p00, p11, p01, infra,
                NIHIL);
        }
    }
    redde _formam_finire(piscina, s, forma);
}

interior b32
_arborem_struere (
    Piscina* piscina,
        i32  tempus,
      Forma* forma)
{
    StatuaStructor* s      = statua_structor_creare(piscina);
               s32  lignum = statua_structor_materia(s, 112.0f, 86.0f,
                   64.0f, FALSUM);
               s32 coma;
               i32 k;

    statua_structor_tubus(s, lignum, stereometria_vector(0.0f, 0.0f,
        0.0f), 0.28f, stereometria_vector(0.0f, 3.4f, 0.0f), 0.14f,
        VIII, 0.0f, 1.0f, FALSUM);
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 angulus = (f32)k * STEREOMETRIA_PI * 0.4f;

        statua_structor_tubus(s, lignum, stereometria_vector(0.0f,
            2.0f + 0.25f * (f32)k, 0.0f), 0.1f, stereometria_vector(
            1.3f * (f32)cos((f64)angulus), 3.6f + 0.2f * (f32)k,
            1.3f * (f32)sin((f64)angulus)), 0.03f, V, 0.0f, 1.0f,
            FALSUM);
    }
    si (tempus < III)
    {
        coma = statua_structor_materia(s, COMAE[tempus][ZEPHYRUM],
            COMAE[tempus][I], COMAE[tempus][II], FALSUM);
        (vacuum)statua_structor_materiam_ventilare(s, coma, 0.5f, 0.0f);
        statua_structor_gleba(s, coma, stereometria_vector(0.0f, 4.6f,
            0.0f), stereometria_vector(1.6f, 1.3f, 1.6f), 0.25f, I);
        per (k = ZEPHYRUM; k < V; k++)
        {
            f32 angulus = (f32)k * STEREOMETRIA_PI * 0.4f;

            statua_structor_gleba(s, coma, stereometria_vector(
                1.2f * (f32)cos((f64)angulus), 3.8f + 0.2f * (f32)k,
                1.2f * (f32)sin((f64)angulus)), stereometria_vector(
                1.1f, 0.9f, 1.1f), 0.3f, k + II);
        }
    }
    redde _formam_finire(piscina, s, forma);
}

/* arcae duae ligneae in medio orbis */
interior b32
_arcas_struere (
    Piscina* piscina,
      Forma* forma)
{
    StatuaStructor* s      = statua_structor_creare(piscina);
               s32  lignum = statua_structor_materia(s, 168.0f, 122.0f,
                   74.0f, FALSUM);

    statua_structor_capsa(s, lignum, stereometria_vector(0.0f, 0.0f,
        0.0f), stereometria_vector(1.5f, 0.9f, 1.1f));
    statua_structor_capsa(s, lignum, stereometria_vector(-0.2f, 0.9f,
        0.0f), stereometria_vector(0.8f, 0.6f, 0.8f));
    redde _formam_finire(piscina, s, forma);
}

interior b32
_statuas_struere (
    Cursus* cursus)
{
    StatuaStructor* s = statua_structor_creare(cursus->piscina);
               i32  k;

    per (k = ZEPHYRUM; k < TEMPORA; k++)
    {
        si (   !_solum_struere(cursus->piscina, k, &cursus->solum[k])
            || !_arborem_struere(cursus->piscina, k, &cursus->arbor[k]))
        {
            redde FALSUM;
        }
    }
    statua_structor_gleba(s, statua_structor_materia(s, 214.0f, 74.0f,
        58.0f, FALSUM), stereometria_vector(0.0f, 0.45f, 0.0f),
        stereometria_vector(0.45f, 0.45f, 0.45f), 0.0f, I);
    redde _formam_finire(cursus->piscina, s, &cursus->pila)
        && _arcas_struere(cursus->piscina, &cursus->arcae);
}


/* ==================================================
 * Quod ludus bibliothecis dat
 * ================================================== */

interior f32
_solum_legere (
    vacuum* datum,
       f32  x,
       f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 0.02f;
}

/* arbor in cella (@a, @b) a cella pilae numerata */
interior b32
_arborem_legere (
           vacuum* datum,
              s32  a,
              s32  b,
    CadentiaArbor* arbor)
{
    constans Cursus* cursus = (constans Cursus*)datum;
                s32  c_x    = (s32)floor((f64)(cursus->corpus.x
                    / CELLA)) + a;
                s32 c_z     = (s32)floor((f64)(cursus->corpus.z
                    / CELLA)) + b;
                i32 k;

    per (k = ZEPHYRUM; k < ARBORES; k++)
    {
        constans f32* l = LOCI_ARBORUM[k];

        si (   (s32)floor((f64)(l[ZEPHYRUM] / CELLA)) == c_x
            && (s32)floor((f64)(l[I] / CELLA))        == c_z)
        {
            arbor->x      = l[ZEPHYRUM];
            arbor->z      = l[I];
            arbor->solum  = 0.0f;
            arbor->scala  = l[II];
            arbor->genus  = CADENS_FOLIUM + II;
            arbor->varia  = VERUM;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* lucus latifolius sine aqua; ventus et pluvia ex aura */
interior vacuum
_locum_legere (
           vacuum* contextus,
   SonusLociLocus* locus)
{
    constans Cursus* cursus = (constans Cursus*)contextus;

    locus->factores[SONUS_LOCI_VENTUS]   = cursus->ventus
        / VENTUS_PLENUS;
    locus->factores[SONUS_LOCI_SILVA]    = 0.6f;
    locus->factores[SONUS_LOCI_FRONDES]  = 1.0f;
    locus->factores[SONUS_LOCI_AQUA]     = 0.0f;
    locus->factores[SONUS_LOCI_SAXETUM]  = 0.0f;
    locus->factores[SONUS_LOCI_PLUVIA]   =
        aura_effectus(&cursus->aura).pluvia;
}

interior b32
_viam_soni (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    character propria[CXXVIII];
    character vetus[CXXVIII];

    via[ZEPHYRUM] = '\0';
    si (strlen(fons) > LXIV)
    {
        redde FALSUM;
    }
    sprintf(propria, "soni/%s.wav", fons);
    sprintf(vetus, "build/soni/%s.wav", fons);
    redde bibliotheca_rerum_invenire(
        &((constans Cursus*)contextus)->bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, propria, vetus, via, mensura);
}


/* ==================================================
 * Gradus
 * ================================================== */

/* pila in orbem saltat; pulvis corpus quodvis legit, non personam */
interior vacuum
_pilam_movere (
    Cursus* cursus,
       s64  ms)
{
    f32 prior = cursus->corpus.y;
    f32 angulus;
    f32 pars;

    cursus->secundae  += (f32)ms / 1000.0f;
    angulus           = cursus->secundae * 0.8f;
    pars    = (f32)fmod((f64)cursus->secundae, (f64)SALTUS_TEMPUS)
        / SALTUS_TEMPUS;
    cursus->corpus.x = ORBITAE_RADIUS * (f32)cos((f64)angulus);
    cursus->corpus.z = ORBITAE_RADIUS * (f32)sin((f64)angulus);
    /* quarta pars temporis in solo volvitur */
    pars = pars < 0.25f ? 0.0f : (pars - 0.25f) / 0.75f;
    cursus->corpus.y = SALTUS_ALTITUDO * 4.0f * pars * (1.0f - pars);
    cursus->corpus.in_aere = cursus->corpus.y > 0.0f;
    cursus->corpus.celeritas_y  = (cursus->corpus.y - prior)
        / ((f32)ms / 1000.0f);
    cursus->corpus.in_solo  = !cursus->corpus.in_aere;
    cursus->corpus.motus    = cursus->corpus.in_aere
        ? PULVIS_MOTUS_ALIUS : PULVIS_MOTUS_CURRIT;
}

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

/* voluntas gradus: ex actis, aut ex clavibus (ictus lectus est) */
interior vacuum
_voluntatem_capere (
              Cursus* cursus,
    ActaLudiVoluntas* v)
{
    i32 k;

    memset(v, ZEPHYRUM, magnitudo(*v));
    si (cursus->iterata.capacitas > ZEPHYRUM)
    {
        cursus->finitum = !acta_ludi_proxima(&cursus->iterata, v);
        si (cursus->finitum)
        {
            redde;
        }
    }
    alioquin
    {
        v->axes[ZEPHYRUM] = acta_ludi_centesimae(ligamina_axis(
            &cursus->ligamina, ACTIO_SINISTRORSUM, ACTIO_DEXTRORSUM,
            0.0f));
        per (k = ACTIO_SERENA; k <= ACTIO_DIES; k++)
        {
            si (ligamina_ictum(&cursus->ligamina, k))
            {
                v->actiones |= (i32)I << k;
            }
        }
    }
    si (   cursus->inscripta.capacitas > ZEPHYRUM
        && !acta_ludi_addere(&cursus->inscripta, v))
    {
        fprintf(stderr, "tempestas: recording is full\n");
        cursus->fractum = VERUM;
    }
}

interior vacuum
_voluntatem_exsequi (
                       Cursus* cursus,
    constans ActaLudiVoluntas* v)
{
    i32 k;

    per (k = ACTIO_SERENA; k <= ACTIO_NIX; k++)
    {
        si (v->actiones & ((i32)I << k))
        {
            aura_metam_ponere(&cursus->aura, (s32)(k - ACTIO_SERENA));
        }
    }
    si (v->actiones & (I << ACTIO_TEMPUS_ANNI))
    {
        cursus->tempus_anni = (cursus->tempus_anni + I) % TEMPORA;
    }
    si (v->actiones & (I << ACTIO_HORA))
    {
        cursus->hora = diurnum_promovere(cursus->hora, 1.0f, 24.0f);
    }
    si (v->actiones & (I << ACTIO_DIES))
    {
        cursus->dies_currit = !cursus->dies_currit;
    }
    cursus->gyrus_prior = cursus->gyrus;
    cursus->gyrus += (f32)v->axes[ZEPHYRUM] * 0.6f
        * (f32)GRADUS_MS / 1000.0f;
}

interior s32
_pulveris_genus (
    constans Cursus* cursus)
{
    redde    cursus->aura.genus == AURA_NIX
          && cursus->aura.status.praecipitatio > 0.1f ? PULVIS_NIX
        : PULVIS_TERRA;
}

interior vacuum
_gradi (
    Cursus* cursus)
{
        CadentiaStatus status;
          AuraEffectus e;
      ActaLudiVoluntas voluntas;
                   s64 ms = GRADUS_MS;

    _voluntatem_capere(cursus, &voluntas);
    si (cursus->finitum)
    {
        redde;
    }
    _voluntatem_exsequi(cursus, &voluntas);
    cursus->corpus_prius = cursus->corpus;

    aura_gradi(&cursus->aura, (f32)ms / 1000.0f);
    e               = aura_effectus(&cursus->aura);
    cursus->ventus  = VENTUS_BASIS * e.ventus;
    aura_nubes_gradi(&cursus->nubes, cursus->ventus, ms);
    si (cursus->dies_currit)
    {
        cursus->hora = diurnum_promovere(cursus->hora,
            (f32)ms / 1000.0f, DIES_SECUNDAE);
    }
    _pilam_movere(cursus, ms);
    si (cursus->corpus_prius.in_aere && !cursus->corpus.in_aere)
    {
        (vacuum)sonus_brevis_sonare(&cursus->sonus, &cursus->ictus,
            0.6f,
            cursus->corpus.x / (2.0f * ORBITAE_RADIUS));
    }
    (vacuum)pulvis_curare(&cursus->pulvis, &cursus->corpus,
        _pulveris_genus(cursus), -100.0f, cursus->ventus, ms);

    memset(&status, ZEPHYRUM, magnitudo(status));
    status.adest   = VERUM;
    status.x       = cursus->corpus.x;
    status.z       = cursus->corpus.z;
    status.ventus  = cursus->ventus;
    status.nix     = e.nix / 0.6f > 1.0f ? 1.0f : e.nix / 0.6f;
    status.pluvia  = e.pluvia;
    status.folia   = cursus->tempus_anni == II;
    (vacuum)cadentia_viva_curare(&cursus->cadentia, &cursus->mores,
        &status, _arborem_legere, _solum_legere, cursus, ms);
}


/* ==================================================
 * Pictura
 * ================================================== */

/* inter gradum priorem et praesentem */
interior f32
_inter (
    constans Cursus* cursus,
                f32  a,
                f32  b)
{
    redde a + (b - a) * gradus_aequi_pars(&cursus->gradus);
}

interior vacuum
_formam_addere (
             Cursus* cursus,
    constans  Forma* forma,
                f32  x,
                f32  y,
                f32  z,
                f32  scala)
{
    StatuaLocata locata;

    memset(&locata, ZEPHYRUM, magnitudo(locata));
    locata.statua    = forma->statua;
    locata.matrices  = forma->matrices;
    locata.locatio   = stereometria_ex_trs(
        stereometria_vector(x, y, z),
        stereometria_quaternio_identitas(),
        stereometria_vector(scala, scala, scala));
    (vacuum)statua_locatae_addere(cursus->pro.index, &locata);
}

interior vacuum
_scaenam_implere (
                       Cursus* cursus,
    constans StatuaPictrixLux* lux_plena,
    constans StatuaPictrixLux* lux)
{
    StatuaLocatae* index = cursus->pro.index;
     StatuaLocata* spatium;
              i32  licet;
              i32  k;

    statua_locatae_vacare(index);
    _formam_addere(cursus, &cursus->solum[cursus->tempus_anni], 0.0f,
        0.0f, 0.0f, 1.0f);
    per (k = ZEPHYRUM; k < ARBORES; k++)
    {
        _formam_addere(cursus, &cursus->arbor[cursus->tempus_anni],
            LOCI_ARBORUM[k][ZEPHYRUM], 0.0f, LOCI_ARBORUM[k][I],
            LOCI_ARBORUM[k][II]);
    }
    _formam_addere(cursus, &cursus->arcae, 0.4f, 0.0f, -0.6f, 1.0f);
    _formam_addere(cursus, &cursus->pila,
        _inter(cursus, cursus->corpus_prius.x, cursus->corpus.x),
        _inter(cursus, cursus->corpus_prius.y, cursus->corpus.y),
        _inter(cursus, cursus->corpus_prius.z, cursus->corpus.z), 1.0f);
    spatium = statua_locatae_spatium(index, PULVIS_MAXIMUS, &licet);
    si (spatium)
    {
        (vacuum)statua_locatae_capere(index, pulvis_locare(
            &cursus->pulvis, spatium, licet));
    }
    spatium = statua_locatae_spatium(index, CADENTIA_MAXIMA, &licet);
    si (spatium)
    {
        (vacuum)statua_locatae_capere(index, cadentia_viva_locare(
            &cursus->cadentia, &cursus->mores, cursus->ventus,
            lux_plena, lux, spatium, licet));
    }
}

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
         character textus[C];

    tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
    sprintf(textus, "%s, %s, %02d:%02d",
        AURARUM_TITULI[cursus->aura.genus],
        TEMPORUM_TITULI[cursus->tempus_anni], (integer)cursus->hora,
        (integer)((cursus->hora - (f32)floor((f64)cursus->hora))
        * 60.0f));
    _scribere(cursus, V, textus);
    _scribere(cursus, TABULAE_ALTITUDO - XXII,
        "1-5 weather  T season  H hour  D day runs");
    _scribere(cursus, TABULAE_ALTITUDO - XII,
        "Left/Right turn  Q quit");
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
       DiurnumStatus dies  = diurnum_status(cursus->hora);
    StatuaPictrixLux lux   = dies.lux;
        StatuaOculus oculus;
                 f32 gyrus = _inter(cursus, cursus->gyrus_prior,
                     cursus->gyrus);
                 f32 angulus = gyrus * STEREOMETRIA_PI / 180.0f;
                 i32 latitudo;
                 i32 altitudo;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXXX, CLXX,
        CCX)))
    {
        redde;       /* fenestra minuta */
    }
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    lux.umbrarum_distantia  = 40.0f;
    lux.tempus              = (f32)horologium_ludi_nunc(&cursus->tempus)
        / 1000.0f;
    lux.ventus[ZEPHYRUM]  = 0.8f * cursus->ventus;
    lux.ventus[I]         = 0.6f * cursus->ventus;
    aura_in_lucem(&cursus->aura, &cursus->nubes, &lux);
    si (cursus->tempus_anni == III || cursus->aura.genus == AURA_NIX)
    {
        /* nix iacens cum cadente crescit */
        lux.nix = aura_effectus(&cursus->aura).nix / 0.6f;
        lux.nix = lux.nix > 1.0f ? 1.0f : lux.nix;
    }
    _scaenam_implere(cursus, &dies.lux, &lux);
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = stereometria_vector(-15.0f * (f32)sin((f64)angulus),
        3.6f, 15.0f * (f32)cos((f64)angulus));
    oculus.gyrus        = gyrus;
    oculus.inclinatio   = 2.0f;
    oculus.campus       = 45.0f;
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

interior b32
_fenestram_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "Tempestas";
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

/* passus fixus tacet: exitus soni tempore vero currit */
interior vacuum
_sonum_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    SonusAmbiensForma forma;

    si (o->fixus || !(o->volumen > 0.0f))
    {
        redde;
    }
    (vacuum)bibliotheca_rerum_aperire(&cursus->bibliotheca, o->res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.titulus      = "tempestas";
    forma.semen        = VII;
    forma.volumen      = o->volumen;
    forma.tempus_anni  = cursus->tempus_anni;
    forma.via          = _viam_soni;
    forma.contextus    = cursus;
    (vacuum)sonus_ambiens_initiare(&cursus->sonus, &forma,
        cursus->piscina);
    (vacuum)sonus_brevis_parare(&cursus->sonus, NIHIL,
        sonitus_praeparatum("tympanum_grave"), I, &cursus->ictus);
    (vacuum)sonus_ambiens_aperire(&cursus->sonus);
}

interior vacuum
_ansa (
               Cursus* cursus,
    constans Optiones* o)
{
    s64 ms;
    i32 gradus;

    horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
    dum (   _iussa_curare(cursus) && !cursus->fractum
         && !horologium_ludi_finitum(&cursus->tempus)
         && !cursus->finitum)
    {
        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            fenestra_expectare_eventus(cursus->pro.fenestra,
                (Mora)horologium_ludi_mora(&cursus->tempus));
            perge;
        }
        per (gradus = gradus_aequi_quot(&cursus->gradus, ms);
            gradus > ZEPHYRUM && !cursus->finitum; gradus--)
        {
            _gradi(cursus);
        }
        (vacuum)sonus_ambiens_curare(&cursus->sonus,
            cursus->tempus_anni, cursus->hora, ms, _locum_legere,
            cursus);
        _pingere(cursus);
        cursus->quadra++;
        si (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
        {
            frange;
        }
    }
}

interior b32
_acta_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    i32 linea = ZEPHYRUM;

    si (o->acta)
    {
        chorda textus = filum_legere_totum(o->acta, cursus->piscina);

        si (   textus.mensura == ZEPHYRUM
            || !acta_ludi_creare(&cursus->iterata, &ACTORUM_FORMA,
                ACTA_MAXIMA, cursus->piscina)
            || !acta_ludi_legere(&cursus->iterata, textus, &linea))
        {
            fprintf(stderr, "tempestas: %s: cannot read, line %u\n",
                o->acta, linea);
            redde FALSUM;
        }
    }
    redde !o->inscribe || acta_ludi_creare(&cursus->inscripta,
        &ACTORUM_FORMA, ACTA_MAXIMA, cursus->piscina);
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
    gradus_aequi_initiare(&cursus->gradus, GRADUS_PER_SECUNDAM,
        GRADUS_PER_QUADRUM);
    si (!_acta_parare(cursus, o))
    {
        redde I;
    }
    cursus->tempus_anni   = o->tempus_anni;
    cursus->hora          = o->hora;
    cursus->mores         = cadentia_mores_ordinarii();
    cursus->corpus.x      = ORBITAE_RADIUS;
    cursus->corpus_prius  = cursus->corpus;
    aura_initiare(&cursus->aura, o->aura);
    cursus->scriptura = tabula_pixelorum_creare_nuda(cursus->piscina,
        TABULAE_LATITUDO, TABULAE_ALTITUDO);
    si (   !cursus->scriptura || !_statuas_struere(cursus)
        || !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !pulvis_initiare(&cursus->pulvis, cursus->piscina)
        || !cadentia_viva_initiare(&cursus->cadentia, cursus->piscina)
        || !_fenestram_parare(cursus, o))
    {
        (vacuum)proscaenium_claudere(&cursus->pro);
        fprintf(stderr, "tempestas: cannot start (window, graphics"
            " card or memory)\n");
        redde I;
    }
    _sonum_parare(cursus, o);
    _ansa(cursus, o);
    si (o->inscribe && !filum_scribere(o->inscribe, acta_ludi_scribere(
        &cursus->inscripta, cursus->piscina)))
    {
        fprintf(stderr, "tempestas: %s: cannot write\n", o->inscribe);
        cursus->fractum = VERUM;
    }
    imprimere("tempestas: finis: quadra %u cadentia_maxima %u"
        " pulvis_maximus %u sonus %d plagulae %u voces %u sonatae %u"
        " apex %.4f\n", cursus->quadra, cursus->cadentia.maxima,
        cursus->pulvis.maxima, cursus->sonus.apertus,
        cursus->sonus.plagulae, cursus->sonus.voces,
        cursus->sonus.sonatae, (f64)cursus->sonus.apex);
    sonus_ambiens_claudere(&cursus->sonus);
    relictae = proscaenium_claudere(&cursus->pro);
    si (relictae > ZEPHYRUM)
    {
        fprintf(stderr, "tempestas: res machinae relictae: %u\n",
            relictae);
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
        &provenientia_tempestas))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("tempestas", M * M);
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
