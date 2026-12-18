/* ambulator - mundus ($world) ut programma proprium, schirmo toto,
 * moderamine ductus (project-specs/fenestra-windows-spec.md V.5;
 * issues/00634 res VII). Regulae in lib/ambulator.c et
 * lib/mundus_latus.c; hic fenestra, fons moderaminum, horologium et
 * argumenta sola.
 *
 * Usus:
 *
 *   ambulator [-volumen V] [-fenestra] [-altitudo N] [-secundae N]
 *             [-imago VIA] [-acta DIR]
 *   ambulator -fumus N [-volumen V] [-altitudo N] [-imago VIA]
 *             [-acta DIR]
 *
 * -volumen V     loci et personae (ordinarium build/mundus.volumen,
 *                quod tools/mundus_volumen.sh struit); solum legitur
 * -fenestra      fenestra ordinaria; aliter schirmus totus
 * -altitudo N    pixela nostra ab imo ad summum (ordinaria DXL)
 * -secundae N    post N secundas finit
 * -fumus N       N quadra SINE fenestra: horologium fictum (XVI ms per
 *                quadrum), moderamen fictum in orbem ambulat
 * -imago VIA     quadrum ultimum ut PNG in fine scribitur
 * -acta DIR      DIR/ambulator.acta lineas accipit; dum currit, si
 *                DIR/petitio apparet, quadrum in DIR/ambulator.png
 *                scribitur et petitio deletur
 *
 * Moderamen et claves: include/ambulator.h. Exitus: Esc, Menu
 * moderaminis, aut clausura fenestrae. Ex radice repositorii currendum
 * (manifestum apps/mundus/organum.stml).
 * Codex exitus: 0 bene; 1 fractum (causa nominata); 2 usus.
 *
 * Aedificatio: ./tools/ambulator_struere.sh, in Windows
 * ./tools/windows/instrumentum_struere.sh ambulator */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/ambulator.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "internamentum.h"
#include "filum.h"
#include "thema.h"
#include "volumen.h"
#include "fenestra.h"
#include "fenestra_tempus.h"
#include "delineare_mandata.h"
#include "ludus_fenestra.h"
#include "moderamen.h"
#include "moderamen_introitus.h"
#include "moderamen_fons.h"
#include "ambulator.h"
#include "provenientia.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VOLUMEN_ORDINARIUM   "build/mundus.volumen"
#define ALTITUDO_ORDINARIA   540
#define ALTITUDO_MINIMA      64
#define ALTITUDO_MAXIMA      4320
#define MORA_QUADRI          XVI      /* ms */
#define VIA_MAXIMA           M
#define MENSURA_PISCINAE     (XVI * MXXIV * MXXIV)
#define FENESTRA_LATITUDO    960
#define FENESTRA_ALTITUDO    540
/* fumus: quadra per orbem ambulationis */
#define FUMI_ORBIS           CC
#define CIRCULUS             6.2831853f

nomen structura {
    constans character* via_voluminis;
    constans character* via_imaginis;
    constans character* acta;
                   s64  altitudo;
                   s64  secundae;
                   s64  fumus;
                   b32  in_fenestra;
} Optiones;

nomen structura {
                Piscina* piscina;
    InternamentumChorda* intern;
                Volumen* volumen;
        TabulaPixelorum* tabula;
          LudusFenestra* ludus;
     constans character* acta;
                    s64  initium_ms;
                    s64  hora_ficta;
                    b32  fumat;
              Ambulator  ambulator;
              Moderamen  moderamen;
                    i32  quadra;          /* picta */
                    s64  ms_pictionis;    /* pulsus, pictio,
                                           * praesentatio */
                    s64 ms_praesentationis;
                    s64 ms_maximum;
} Cursus;

externus constans ProvenientiaRelatio provenientia_ambulator;

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: ambulator [-volumen V] [-fenestra] [-altitudo N]\n"
        "                [-secundae N] [-imago VIA] [-acta DIR]\n"
        "      ambulator -fumus N [-volumen V] [-altitudo N]\n"
        "                [-imago VIA] [-acta DIR]\n");
    redde II;
}

interior s64
_nunc (
    vacuum* ctx)
{
    Cursus* cursus = (Cursus*)ctx;

    redde cursus->fumat ? cursus->hora_ficta : fenestra_tempus_ms();
}

/* linea una: ms ab initio et nuntius */
interior vacuum
_notare (
                Cursus* cursus,
    constans character* nuntius)
{
    character via[VIA_MAXIMA];
    character linea[CCLVI];

    si (!cursus->acta)
    {
        redde;
    }
    sprintf(via, "%s/ambulator.acta", cursus->acta);
    sprintf(linea, "[%8lu] %.200s\n",
        (insignatus longus)(fenestra_tempus_ms() - cursus->initium_ms),
        nuntius);
    (vacuum)filum_appendere_literis(via, linea);
}

interior vacuum
_petitioni_respondere (
    Cursus* cursus)
{
    character petitio[VIA_MAXIMA];
    character via[VIA_MAXIMA];

    si (!cursus->acta || cursus->quadra == ZEPHYRUM)
    {
        redde;
    }
    sprintf(petitio, "%s/petitio", cursus->acta);
    si (!filum_existit(petitio))
    {
        redde;
    }
    sprintf(via, "%s/ambulator.png", cursus->acta);
    _notare(cursus, ludus_fenestra_imaginem_scribere(cursus->ludus, via)
        ? "imago scripta" : "imago FRACTA");
    /* post imaginem: qui petitionem deletam videt imaginem habet */
    (vacuum)filum_delere(petitio);
}

interior vacuum
_moderamina_haurire (
    Cursus* cursus)
{
    ModeramenNotitia notitia;

    dum (moderamen_anulus_haurire(&cursus->moderamen.anulus,
        &notitia))
    {
        ambulator_notitiam_accipere(&cursus->ambulator, &notitia);
        si (notitia.genus != MODERAMEN_NOTITIA_MUTATA)
        {
            _notare(cursus, notitia.genus == MODERAMEN_NOTITIA_CONEXA
                ? "moderamen conexum" : "moderamen seiunctum");
        }
    }
}

interior vacuum
_finem_notare (
    Cursus* cursus)
{
                       character  linea[CC];
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
          constans LudusMensurae* n = &cursus->ludus->mensurae;
                          duplex  numerus = cursus->quadra > ZEPHYRUM
                              ? (duplex)cursus->quadra : 1.0;

    /* quadra picta ex pulsibus; medium = pulsus mundi + delineatio +
     * praesentatio */
    sprintf(linea, "finis: quadra %u ex %lu, quadrum medium %.2f ms"
        " (delineatio %.2f, praesentatio %.2f), maximum %lu ms,"
        " locus %.2f,%.2f%s",
        (insignatus integer)cursus->quadra,
        (insignatus longus)n->pulsus,
        (duplex)cursus->ms_pictionis / numerus,
        (duplex)(n->ms_compositionis + n->ms_pingendi
            + n->ms_delineandi) / numerus,
        (duplex)cursus->ms_praesentationis / numerus,
        (insignatus longus)cursus->ms_maximum,
        (duplex)m->corpus.x, (duplex)m->corpus.z,
        mundus_latus_intus(m) ? " intus" : "");
    _notare(cursus, linea);
    imprimere("ambulator: %s\n", linea);
}

/* ludum et ambulatorem super tabulam iam factam struere */
interior b32
_aedificare (
    Cursus* cursus)
{
    MundusLatusPorta porta;

    porta.nunc  = _nunc;
    porta.ctx   = cursus;
    si (!ambulator_aedificare(&cursus->ambulator, cursus->piscina,
        cursus->intern, cursus->volumen, &porta,
        cursus->tabula->latitudo, cursus->tabula->altitudo))
    {
        fprintf(stderr, "ambulator: latus mundi parari non potest"
            " (apps/mundus/organum.stml ex radice repositorii"
            " legitur)\n");
        redde FALSUM;
    }
    cursus->ludus = ludus_fenestra_creare(cursus->piscina,
        cursus->ambulator.d, cursus->ambulator.latus.figurae, ZEPHYRUM,
        mundus_latus_imago_fons, &cursus->ambulator.latus,
        cursus->tabula);
    si (!cursus->ludus)
    {
        ambulator_dimittere(&cursus->ambulator);
        fprintf(stderr, "ambulator: memoria deest\n");
        redde FALSUM;
    }
    ludus_fenestra_pulsum_ponere(cursus->ludus, ambulator_pulsare,
        &cursus->ambulator);
    redde VERUM;
}

/* quadrum unum, si quid mutatum: pulsus, pictio, praesentatio
 * (fenestra NIHIL = nulla) */
interior vacuum
_quadrum (
      Cursus* cursus,
    Fenestra* fenestra,
         b32  eventa)
{
    s64 ante = fenestra_tempus_ms();
    s64 nunc = _nunc(cursus);
    s64 ms;

    si (!ludus_fenestra_pingendum(cursus->ludus, eventa, nunc))
    {
        redde;
    }
    ludus_quadrum(cursus->ludus, nunc);
    si (fenestra)
    {
        s64 t = fenestra_tempus_ms();

        fenestra_praesentare_pixela(fenestra, cursus->tabula);
        cursus->ms_praesentationis += fenestra_tempus_ms() - t;
    }
    ms                    = fenestra_tempus_ms() - ante;
    cursus->ms_pictionis  += ms;
    cursus->ms_maximum     = ms > cursus->ms_maximum
        ? ms : cursus->ms_maximum;
    cursus->quadra++;
}

/* baculus fictus: conexio, deinde inclinatio plena quae in orbem it */
interior vacuum
_ficte_movere (
    Cursus* cursus)
{
    ModeramenNotitia n;
                 f32 angulus = (f32)(cursus->quadra % FUMI_ORBIS)
                             * CIRCULUS / (f32)FUMI_ORBIS;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus = cursus->quadra == ZEPHYRUM ? MODERAMEN_NOTITIA_CONEXA
                                         : MODERAMEN_NOTITIA_MUTATA;
    n.lectio.sinister_x = (s16)(32000.0 * cos((f64)angulus));
    n.lectio.sinister_y = (s16)(32000.0 * sin((f64)angulus));
    ambulator_notitiam_accipere(&cursus->ambulator, &n);
}

interior b32
_fumare (
    Cursus* cursus,
       s64  quadra,
       i32  altitudo)
{
    s64 k;

    cursus->fumat       = VERUM;
    cursus->hora_ficta  = M;
    cursus->tabula      = tabula_pixelorum_creare_nuda(cursus->piscina,
        altitudo * XVI / IX, altitudo);
    si (!cursus->tabula || !_aedificare(cursus))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < quadra; k++)
    {
        _ficte_movere(cursus);
        cursus->hora_ficta += MORA_QUADRI;
        _quadrum(cursus, NIHIL, VERUM);
        _petitioni_respondere(cursus);
    }
    redde VERUM;
}

/* Redde: VERUM si quid acceptum est */
interior b32
_eventa_tractare (
      Cursus* cursus,
    Fenestra* fenestra)
{
    Eventus e;
        b32 eventa = FALSUM;

    dum (fenestra_obtinere_eventus(fenestra, &e))
    {
        eventa = VERUM;
        si (e.genus == EVENTUS_CLAUDERE)
        {
            cursus->ambulator.exeundum = VERUM;
            perge;
        }
        si (!ambulator_eventum_accipere(&cursus->ambulator, &e))
        {
            ludus_fenestra_tractare(cursus->ludus, &e,
                fenestra_tempus_ms());
        }
    }
    redde eventa;
}

interior Fenestra*
_fenestram_aperire (
     Piscina* piscina,
         b32  in_fenestra)
{
    FenestraConfiguratio configuratio;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.titulus   = "ambulator";
    configuratio.latitudo  = FENESTRA_LATITUDO;
    configuratio.altitudo  = FENESTRA_ALTITUDO;
    configuratio.vexilla   = FENESTRA_ORDINARIA | FENESTRA_CENTRATA;
    si (!in_fenestra)
    {
        configuratio.vexilla |= FENESTRA_PLENA_VISIO;
    }
    redde fenestra_creare(piscina, &configuratio);
}

interior b32
_vivere (
               Cursus* cursus,
    constans Optiones* optiones)
{
         Fenestra* fenestra;
    ModeramenFons* fons;
              s64  prius;
              s64  finis;
              b32  eventa = FALSUM;

    fenestra = _fenestram_aperire(cursus->piscina,
        optiones->in_fenestra);
    si (!fenestra)
    {
        fprintf(stderr, "ambulator: fenestra aperiri non potest\n");
        redde FALSUM;
    }
    fenestra_perscrutari_eventus(fenestra);
    cursus->tabula = fenestra_creare_tabulam_pixelorum(cursus->piscina,
        fenestra, (i32)optiones->altitudo);
    si (!cursus->tabula || !_aedificare(cursus))
    {
        fenestra_destruere(fenestra);
        redde FALSUM;
    }
    fenestra_focus(fenestra);
    si (!optiones->in_fenestra)
    {
        fenestra_occultare_cursorem(fenestra);
    }
    /* NIHIL: platforma sine fonte; claves manent */
    fons   = moderamen_fons_aperire(&cursus->moderamen,
        cursus->piscina, FALSUM);
    prius = fenestra_tempus_ms() - MORA_QUADRI;
    finis = prius + optiones->secundae * (s64)M;
    dum (!cursus->ambulator.exeundum)
    {
        s64 nunc = fenestra_tempus_ms();

        si (optiones->secundae > ZEPHYRUM && nunc >= finis)
        {
            frange;
        }
        /* eventus expergefacit, sed quadrum suum tempus exspectat */
        fenestra_expectare_eventus(fenestra, nunc - prius
            >= (s64)MORA_QUADRI ? (Mora)ZEPHYRUM
            : (Mora)MORA_QUADRI - (nunc - prius));
        eventa  = _eventa_tractare(cursus, fenestra) || eventa;
        nunc    = fenestra_tempus_ms();
        si (nunc - prius < (s64)MORA_QUADRI)
        {
            perge;
        }
        prius = nunc;
        si (fons)
        {
            moderamen_fons_colligere(fons);
            _moderamina_haurire(cursus);
        }
        _quadrum(cursus, fenestra, eventa);
        eventa = FALSUM;
        _petitioni_respondere(cursus);
    }
    si (fons)
    {
        moderamen_fons_claudere(fons);
        _moderamina_haurire(cursus);
    }
    fenestra_destruere(fenestra);
    redde VERUM;
}

/* numerus positivus intra fines; aliter FALSUM */
interior b32
_numerum_legere (
    constans character* textus,
                   s64  minimum,
                   s64  maximum,
                   s64* valor)
{
    character* finis;

    *valor = (s64)strtol(textus, &finis, X);
    redde finis != textus && *finis == '\0' && *valor >= minimum
        && *valor <= maximum;
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  optiones)
{
    integer k;

    memset(optiones, ZEPHYRUM, magnitudo(*optiones));
    optiones->altitudo       = ALTITUDO_ORDINARIA;
    optiones->via_voluminis  = VOLUMEN_ORDINARIUM;
    per (k = I; k < argc; k++)
    {
        constans character* valor  = k + I < argc ? argv[k + I] : NIHIL;
                       b32  bene   = FALSUM;

        si (strcmp(argv[k], "-fenestra") == ZEPHYRUM)
        {
            optiones->in_fenestra = VERUM;
            perge;
        }
        si (!valor)
        {
            redde FALSUM;
        }
        si (strcmp(argv[k], "-altitudo") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ALTITUDO_MINIMA,
                ALTITUDO_MAXIMA, &optiones->altitudo);
        }
        alioquin si (strcmp(argv[k], "-secundae") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I, 1000000,
                &optiones->secundae);
        }
        alioquin si (strcmp(argv[k], "-fumus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I, 1000000,
                &optiones->fumus);
        }
        alioquin si (strcmp(argv[k], "-volumen") == ZEPHYRUM)
        {
            optiones->via_voluminis  = valor;
            bene                     = VERUM;
        }
        alioquin si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            optiones->via_imaginis  = valor;
            bene                    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-acta") == ZEPHYRUM)
        {
            optiones->acta  = valor;
            bene            = strlen(valor) < VIA_MAXIMA - XXXII;
        }
        si (!bene)
        {
            redde FALSUM;
        }
        k++;
    }
    redde VERUM;
}

interior b32
_currere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    b32 bene;

    cursus->volumen = filum_existit(optiones->via_voluminis)
        ? volumen_aperire(cursus->piscina, optiones->via_voluminis)
        : NIHIL;
    si (!cursus->volumen)
    {
        fprintf(stderr, "ambulator: volumen '%s' aperiri non potest;"
            " strue: ./tools/mundus_volumen.sh\n",
            optiones->via_voluminis);
        redde FALSUM;
    }
    thema_initiare();
    moderamen_initiare(&cursus->moderamen);
    _notare(cursus, "initium");
    bene = optiones->fumus > ZEPHYRUM
        ? _fumare(cursus, optiones->fumus, (i32)optiones->altitudo)
        : _vivere(cursus, optiones);
    si (bene)
    {
        _finem_notare(cursus);
    }
    si (   bene && optiones->via_imaginis
        && !ludus_fenestra_imaginem_scribere(cursus->ludus,
               optiones->via_imaginis))
    {
        fprintf(stderr, "ambulator: imago '%s' scribi non potest\n",
            optiones->via_imaginis);
        bene = FALSUM;
    }
    si (cursus->ludus)
    {
        ambulator_dimittere(&cursus->ambulator);
    }
    volumen_claudere(cursus->volumen);
    redde bene;
}

s32
principale (
      integer   argc,
    character** argv)
{
    Optiones  optiones;
     Piscina* piscina;
      Cursus* cursus;
         b32  bene;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_ambulator))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(argc, argv, &optiones))
    {
        redde usum_imprimere();
    }
    si (   optiones.acta
        && !filum_directorium_creare_si_necesse(optiones.acta))
    {
        fprintf(stderr, "ambulator: directorium '%s' creari non"
            " potest\n", optiones.acta);
        redde I;
    }
    piscina = piscina_generare_dynamicum("ambulator",
        MENSURA_PISCINAE);
    cursus = piscina ? (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(Cursus), VIII) : NIHIL;
    si (!cursus)
    {
        fprintf(stderr, "ambulator: memoria deest\n");
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina     = piscina;
    cursus->intern      = internamentum_creare(piscina);
    cursus->acta        = optiones.acta;
    cursus->initium_ms  = fenestra_tempus_ms();
    bene                = _currere(cursus, &optiones);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
