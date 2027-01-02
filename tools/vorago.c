/* tools/vorago.c - VORAGO: foramen in prato omnia devorat
 *
 * Ludus machinae Ginger Ale: saxa, trunci, pali in foramen cadunt, et
 * foramen crescit. Vinci non potest; finis est cum nihil restat.
 *
 * Usus:
 *   bin/vorago [-magnitudo LxA] [-dux] [-acta VIA] [-inscribe VIA]
 *              [-fixus] [-occulta] [-quadra N] [-capturae A,B,C]
 *              [-basis VIA] [-campus TITULUS|VIA]
 *              [-electio] [-servata DIR] [-sine-servatis]
 *              [-sine-umbra] [-caverna] [-sine-caverna]
 *              [-sine-sono | -sonus 0..3]
 *   bin/vorago -mensura [-campus TITULUS|VIA]
 *                            ludus totus per ducem, sine fenestra:
 *                            tempora graduum
 *
 * Claves: sagittae aut W A S D foramen ducunt; P aut Esc pausa; R
 * iterum; spatium quod ultimum devoratum est sursum iacit (si campus
 * iactum habet). In tabellis (electio campi, pausa, finis) sagittae et
 * spatium bullam eligunt, Q exit. Mus aut digitus bullam premit. G
 * umbram cursus optimi ostendit aut celat, M sonum tollit aut reddit.
 * Moderamen: baculus aut crux, initium, selectio, bulla infera, bulla
 * supera (umbra).
 * Digitus (telephonum): tractus ubique foramen ducit, pulsus brevis
 * iacit, etiam digito altero dum prior ducit.
 *
 * Tempora optima in DOMUS/.rhubarb/servata/vorago iacent, aut in
 * -servata DIR; -sine-servatis ea non tangit. -occulta, -quadra et
 * -dux, -fixus et -acta ea solum tangunt si directorium datur;
 * -inscribe et campus ex disco numquam.
 *
 * Post campum oculus per foramen in cavernam cadit, ubi quidquid
 * devoratum est iacet (vorago_caverna.h); spatium aut ictus id
 * praeterit. -sine-caverna: numquam. Cum -fixus, -occulta et -acta
 * solum si -caverna datur.
 *
 * Soni ex numeris fiunt (vorago_soni.h). -sonus N volumen huius cursus
 * dat (0 tacet, 3 plenum). Sine homine (-fixus, -occulta, -quadra,
 * -acta) instrumentum soni non aperitur nisi -sonus datur.
 *
 * -campus: unus ex infixis (vorago_campi.h), aut plagula campi in
 * disco (campi/vorago/pratum.stml) dum scribitur. Absens:
 * electio camporum, aut primus si machina ludit. -electio: electio
 * etiam cum -fixus (pro imaginibus).
 * -dux: machina ipsa ludit (vorago_dux.h). -acta: cursus inscriptus
 * iteratur. -fixus: quadrum quodque gradus unus est, claves
 * negleguntur, nihil exspectatur; cum actis in fine eorum desinit.
 * Exitus: 0 | 1 fractum | 2 usus pravus.
 */

/* <aedilis obiectum="build/fabrica/provenientia/vorago.c"/> */

#include "latina.h"
#include "acta_ludi.h"
#include "captura.h"
#include "chorda.h"
#include "color.h"
#include "constitutio.h"
#include "delineare.h"
#include "delineare_mandata.h"
#include "fenestra.h"
#include "filum.h"
#include "hora_hybrida.h"
#include "horologium_ludi.h"
#include "introitus.h"
#include "lectiones.h"
#include "ligamina.h"
#include "piscina.h"
#include "provenientia.h"
#include "vorago_acta.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_caverna.h"
#include "vorago_caverna_pictura.h"
#include "vorago_dux.h"
#include "vorago_fenestra.h"
#include "vorago_ludus.h"
#include "vorago_pictura.h"
#include "vorago_sagitta.h"
#include "vorago_soni.h"
#include "vorago_sonus.h"
#include "vorago_tabella.h"
#include "vorago_tempora.h"
#include "vorago_umbra.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_vorago;

#define DIRECTORIUM         "build/vorago"
#define GRADUS_PER_QUADRUM  V
#define TABULAE_LATITUDO    ((i32)VORAGO_TABELLAE_LATITUDO)
#define TABULAE_ALTITUDO    ((i32)VORAGO_TABELLAE_ALTITUDO)
#define SERVATORUM_SEDES    ".rhubarb/servata/vorago"
#define VIAE_MAXIMAE        1024u
/* post finem: ne ictus iam coeptus statim eligat */
#define MORAE_FINIS         XL
#define NUNTII_QUADRA       240u
#define GRADUS_DUCIS        36000u
/* umbra ante ludum paratur; quod post moram restat, inter quadra */
#define UMBRAE_MORA_MS      400
#define UMBRAE_GRADUS       300u
#define UMBRAE_GRADUS_QUADRI  XL
/* post campum: oculus per foramen, tum acervus */
#define CASUS_GRADUS        LXXX
#define CASUS_SURDI         XV      /* quadra: ictus prior ne saltet */
#define ACERVI_MORA         XC      /* post rem ultimam */
/* sagitta, pixela tabulae */
#define SAGITTAE_MARGO      8.0f
#define SAGITTAE_SUMMUS     18.0f     /* sub scriptura */
#define SAGITTAE_LONGITUDO  13.0f
#define SAGITTAE_DIMIDIUM   6.0f

nomen structura {
    constans character* acta;
    constans character* inscribe;
    constans character* capturae;
    constans character* basis;
    constans character* campus;
    constans character* servata;     /* directorium */
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;
                   b32  dux;
                   b32  fixus;
                   b32  occulta;
                   b32  mensura;
                   b32  electio;
                   b32  sine_servatis;
                   b32  sine_umbra;
                   b32  caverna;       /* etiam sine homine */
                   b32  sine_caverna;
                   b32  sine_sono;
                   i32  volumen;       /* + I; ZEPHYRUM: ex servatis */
} Optiones;

nomen enumeratio {
    MODUS_LUDI = ZEPHYRUM,
    MODUS_PAUSAE,
    MODUS_CASUS,           /* oculus per foramen cadit */
    MODUS_CAVERNAE,
    MODUS_FINIS,
    MODUS_ELECTIONIS,
    MODUS_REDDENDI         /* tempora laesa: exemplar aperiatur? */
} Modus;

nomen structura {
             Piscina* piscina;
             Piscina* piscina_campi;     /* perit cum campus mutatur */
                 i32  index_campi;       /* infixi; numerus: ex disco */
        VoragoCampus  campus;
         VoragoLudus  ludus;
         VoragoVisus  prior;
           VoragoDux  dux;
      VoragoFenestra  fenestra;
       VoragoPictura* pictura;
            ActaLudi  acta;
            ActaLudi  inscripta;
                 b32  acta_dantur;
                 b32  inscribitur;
      HorologiumLudi  tempus;
         PassusFixus  passus;        /* indices capturarum */
             Captura  captura;
     TabulaPixelorum* scriptura;
 ContextusDelineandi* stilus;       /* in scriptura */
     QuadrorumCensus  census;
               Modus  modus;
       VoragoTabella  tabella;
                 i32  modi_quadra;   /* ex quo modus coepit */
       VoragoTempora  tempora;
         VoragoSonus  sonus;
                 b32  sonat;         /* instrumentum apertum est */
                 i32  volumen;
                 i32  volumen_prius; /* quod M reddit */
             Piscina* piscina_umbrae;
         VoragoUmbra  umbra;
             Piscina* piscina_cavernae;
       VoragoCaverna* caverna;       /* NIHIL dum in campo sumus */
VoragoCavernaPictura* cavernae_pictura;
  VoragoCavernaVisus  cavernae_prior;
                 i32  lapsus;        /* gradus, deinde mora acervi */
                 b32  servantur;
       LudusExemplar  exemplar;      /* via NIHIL: nullum offertur */
               Modus  post_rogatum;
                 b32  volumen_petitum;  /* optione datum */
  constans character* defectus;      /* cur tempora non serventur;
                                      * NIHIL: servantur */
           character  via_temporum[VIAE_MAXIMAE];
                 b32  novum_optimum;
  constans character* tituli[VORAGO_BULLAE_MAXIMAE];
           character  nuntius[LXIV];
                 i32  nuntii_quadra;  /* restant */
                 b32  umbra_nova;    /* acta mutata: iterum paranda */
                 b32  iacit;         /* petitum, gradu proximo */
                 b32  fractum;
                 i32  quadra;
} Cursus;


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: vorago [-magnitudo WxH] [-dux] [-acta FILE]\n"
        "              [-inscribe FILE] [-fixus] [-occulta]\n"
        "              [-quadra N] [-capturae A,B,C] [-basis PATH]\n"
        "              [-campus NAME|FILE]\n"
        "              [-electio] [-servata DIR] [-sine-servatis]\n"
        "              [-sine-umbra] [-caverna] [-sine-caverna]\n"
        "              [-sine-sono | -sonus 0..3]\n"
        "       vorago -mensura [-campus NAME|FILE]\n");
    redde II;
}

interior b32
_cum_valore (
               Optiones* o,
     constans character* titulus,
     constans character* valor)
{
    integer latitudo;
    integer altitudo;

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
    si (strcmp(titulus, "-campus") == ZEPHYRUM)
    {
        o->campus = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-servata") == ZEPHYRUM)
    {
        o->servata = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-sonus") == ZEPHYRUM)
    {
        latitudo    = atoi(valor);
        o->volumen  = (i32)latitudo + I;
        redde latitudo >= 0 && latitudo < (integer)VORAGO_SONI_VOLUMINA
            && valor[ZEPHYRUM] >= '0' && valor[ZEPHYRUM] <= '9';
    }
    si (strcmp(titulus, "-quadra") == ZEPHYRUM)
    {
        latitudo   = atoi(valor);
        o->quadra  = (i32)latitudo;
        redde latitudo > ZEPHYRUM;
    }
    si (   strcmp(titulus, "-magnitudo")                != ZEPHYRUM
        || sscanf(valor, "%dx%d", &latitudo, &altitudo) != II
        || latitudo < 160 || altitudo < 90
        || latitudo > 7680 || altitudo > 4320)
    {
        redde FALSUM;
    }
    o->latitudo = (i32)latitudo;
    o->altitudo = (i32)altitudo;
    redde VERUM;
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
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-fixus") == ZEPHYRUM)
        {
            o->fixus = VERUM;
        }
        alioquin si (strcmp(argv[k], "-occulta") == ZEPHYRUM)
        {
            o->occulta = VERUM;
        }
        alioquin si (strcmp(argv[k], "-dux") == ZEPHYRUM)
        {
            o->dux = VERUM;
        }
        alioquin si (strcmp(argv[k], "-electio") == ZEPHYRUM)
        {
            o->electio = VERUM;
        }
        alioquin si (strcmp(argv[k], "-sine-servatis") == ZEPHYRUM)
        {
            o->sine_servatis = VERUM;
        }
        alioquin si (strcmp(argv[k], "-sine-umbra") == ZEPHYRUM)
        {
            o->sine_umbra = VERUM;
        }
        alioquin si (strcmp(argv[k], "-caverna") == ZEPHYRUM)
        {
            o->caverna = VERUM;
        }
        alioquin si (strcmp(argv[k], "-sine-caverna") == ZEPHYRUM)
        {
            o->sine_caverna = VERUM;
        }
        alioquin si (strcmp(argv[k], "-sine-sono") == ZEPHYRUM)
        {
            o->sine_sono = VERUM;
        }
        alioquin si (strcmp(argv[k], "-mensura") == ZEPHYRUM)
        {
            o->mensura = VERUM;
        }
        alioquin si (   k + I < argc && _cum_valore(o, argv[k],
                     argv[k + I]))
        {
            k++;
        }
        alioquin
        {
            fprintf(stderr, "vorago: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Ludus
 * ================================================== */

interior vacuum
_nuntiare (
                Cursus* cursus,
    constans character* textus)
{
    sprintf(cursus->nuntius, "%.52s", textus);
    cursus->nuntii_quadra = NUNTII_QUADRA;
}

interior vacuum
_modum_ponere (
    Cursus* cursus,
     Modus  modus)
{
    s32 x;
    s32 y;

    cursus->modus        = modus;
    cursus->modi_quadra  = ZEPHYRUM;
    commutatio (modus)
    {
        casus MODUS_CASUS:
        casus MODUS_CAVERNAE:
            memset(&cursus->tabella, ZEPHYRUM,
                magnitudo(cursus->tabella));
            frange;
        casus MODUS_PAUSAE:
            vorago_tabellam_pausae(&cursus->tabella,
                cursus->tempora.umbra, cursus->volumen);
            frange;
        casus MODUS_FINIS:
            vorago_tabellam_victoriae(&cursus->tabella,
                cursus->index_campi + I < vorago_campi_numerus());
            frange;
        casus MODUS_ELECTIONIS:
            vorago_tabellam_electionis(&cursus->tabella,
                cursus->tituli, cursus->tempora.optima,
                vorago_campi_numerus(), cursus->index_campi);
            frange;
        casus MODUS_REDDENDI:
            vorago_tabellam_reddendi(&cursus->tabella);
            frange;
        casus MODUS_LUDI:
        ordinarius:
            vorago_tabellam_ludi(&cursus->tabella);
            frange;
    }
    si (cursus->fenestra.pro.fenestra)
    {
        /* ictus modi prioris non valent */
        vorago_fenestra_passus(&cursus->fenestra, &x, &y);
        (vacuum)ligamina_ictum(&cursus->fenestra.ligamina,
            VORAGO_ACTIO_ELIGE);
    }
}

interior b32
_quiescit (
    constans Cursus* cursus)
{
    redde cursus->modus == MODUS_PAUSAE
        || cursus->modus == MODUS_ELECTIONIS
        || cursus->modus == MODUS_REDDENDI;
}

/* tituli camporum infixorum, ut homo eos legit */
interior b32
_titulos_legere (
    Cursus* cursus)
{
    i32 k;

    per (k = ZEPHYRUM; k < vorago_campi_numerus()
        && k < VORAGO_BULLAE_MAXIMAE; k++)
    {
        character* titulus = (character*)piscina_allocare(
            cursus->piscina, VORAGO_TITULUS_MAXIMUS);

        si (!titulus || !vorago_campus_inscriptio(vorago_campi_textus(
            k), titulus, cursus->piscina))
        {
            redde FALSUM;
        }
        cursus->tituli[k] = titulus;
    }
    redde VERUM;
}

interior vacuum
_cavernam_relinquere (
    Cursus* cursus)
{
    si (cursus->piscina_cavernae)
    {
        si (cursus->cavernae_pictura && cursus->fenestra.pro.sp)
        {
            vorago_caverna_pictura_dimittere(cursus->cavernae_pictura,
                cursus->fenestra.pro.sp);
        }
        piscina_destruere(cursus->piscina_cavernae);
    }
    cursus->piscina_cavernae  = NIHIL;
    cursus->caverna           = NIHIL;
    cursus->cavernae_pictura  = NIHIL;
}

/* si memoria deficit, ludus in campo finitur ut sine caverna */
interior vacuum
_cavernam_intrare (
    Cursus* cursus)
{
    VoragoCaverna* c;

    cursus->piscina_cavernae = piscina_generare_dynamicum(
        "vorago_caverna", M * M);
    c = (VoragoCaverna*)piscina_allocare_ordinatum(
        cursus->piscina_cavernae, magnitudo(*c), VIII);
    si (   c && vorago_caverna_creare(c, &cursus->ludus,
        cursus->piscina_cavernae))
    {
        cursus->cavernae_pictura = vorago_caverna_pictura_creare(
            cursus->piscina_cavernae, c, cursus->pictura);
        cursus->caverna = cursus->cavernae_pictura ? c : NIHIL;
    }
    si (!cursus->caverna)
    {
        _cavernam_relinquere(cursus);
        redde;
    }
    vorago_cavernae_visus_capere(c, &cursus->cavernae_prior);
    cursus->lapsus = ZEPHYRUM;
}

/* umbra campi praesentis ex actis servatis, si quae sunt et placet */
interior vacuum
_umbram_parare (
    Cursus* cursus)
{
          s64 initium = fenestra_tempus_ms();
    character hex[SIGILLUM_HEX_MENSURA];
          i32 k = cursus->index_campi;

    memset(&cursus->umbra, ZEPHYRUM, magnitudo(cursus->umbra));
    si (cursus->piscina_umbrae)
    {
        piscina_destruere(cursus->piscina_umbrae);
        cursus->piscina_umbrae = NIHIL;
    }
    si (   !cursus->servantur || !cursus->tempora.umbra
        || k                               >= vorago_campi_numerus()
        || cursus->tempora.acta[k].mensura == ZEPHYRUM)
    {
        redde;
    }
    cursus->piscina_umbrae = piscina_generare_dynamicum("vorago_umbra",
        M * M);
    (vacuum)vorago_umbra_creare(&cursus->umbra, &cursus->campus,
        cursus->tempora.acta[k], vorago_tempora_sigillum_campi(k, hex),
        cursus->piscina_umbrae);
    dum (   vorago_umbra_parare(&cursus->umbra, UMBRAE_GRADUS)
        == VORAGO_UMBRA_PARATUR
         && fenestra_tempus_ms() - initium < UMBRAE_MORA_MS)
    {
    }
}

/* quod umbrae restat; aliena abicitur, cursus proximus eam excipiet */
interior vacuum
_umbram_curare (
    Cursus* cursus)
{
    si (vorago_umbra_parare(&cursus->umbra, UMBRAE_GRADUS_QUADRI)
        == VORAGO_UMBRA_ALIENA)
    {
        vorago_tempora_acta_abicere(&cursus->tempora,
            cursus->index_campi);
        cursus->umbra.status = VORAGO_UMBRA_NULLA;
        _nuntiare(cursus, "The old ghost is from another version");
    }
}

interior vacuum
_umbram_mutare (
    Cursus* cursus)
{
    b32 umbra = !cursus->tempora.umbra;

    si (!cursus->servantur)
    {
        redde;
    }
    si (!vorago_tempora_umbram_ponere(&cursus->tempora, umbra,
        (s64)hora_hybrida_physica()))
    {
        _nuntiare(cursus, "Could not save. Is the disk full?");
    }
    alioquin
    {
        _nuntiare(cursus, umbra ? "Ghost of your best run: on"
            : "Ghost: off");
    }
    si (umbra && cursus->umbra.status == VORAGO_UMBRA_NULLA)
    {
        _umbram_parare(cursus);
    }
}

interior vacuum
_volumen_ponere (
    Cursus* cursus,
       i32  volumen)
{
    constans character* constans NUNTII[VORAGO_SONI_VOLUMINA] = {
        "Sound: off", "Sound: low", "Sound: middle", "Sound: full"
    };

    si (cursus->volumen > ZEPHYRUM)
    {
        cursus->volumen_prius = cursus->volumen;
    }
    cursus->volumen = volumen;
    vorago_sonum_gradum_ponere(&cursus->sonus, volumen);
    si (   cursus->servantur && !vorago_tempora_sonum_ponere(
        &cursus->tempora, volumen, (s64)hora_hybrida_physica()))
    {
        _nuntiare(cursus, "Could not save. Is the disk full?");
    }
    alioquin
    {
        _nuntiare(cursus, cursus->sonat || volumen == ZEPHYRUM
            ? NUNTII[volumen] : "No sound device was found");
    }
}

/* post servata: volumen ex eis aut ex optione. Instrumentum homini
 * soli aperitur, nisi aperte petitur; sine eo ludus tacet et pergit */
interior vacuum
_sonum_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    b32 homo = !o->fixus && !o->occulta && !o->acta
        && o->quadra == ZEPHYRUM;

    cursus->volumen_petitum = o->volumen > ZEPHYRUM;
    cursus->volumen = o->volumen > ZEPHYRUM ? o->volumen - I
        : cursus->servantur ? cursus->tempora.sonus
        : VORAGO_SONI_ORDINARIUM;
    cursus->volumen_prius = cursus->volumen > ZEPHYRUM ? cursus->volumen
        : VORAGO_SONI_ORDINARIUM;
    si (!o->sine_sono && (homo || o->volumen > ZEPHYRUM))
    {
        cursus->sonat = vorago_sonum_aperire(&cursus->sonus,
            cursus->piscina, cursus->volumen);
        vorago_sonum_incipere(&cursus->sonus, &cursus->ludus);
    }
}

interior b32
_picturam_parare (
    Cursus* cursus)
{
    cursus->pictura = vorago_pictura_creare(cursus->piscina_campi,
        &cursus->campus);
    redde cursus->pictura != NIHIL;
}

/* ludus ex textu in piscina nova; prior cum piscina sua perit. Causa
 * scribitur */
interior b32
_campum_parare (
                Cursus* cursus,
                   i32  index_campi,
                chorda  textus,
    constans character* via)
{
    _cavernam_relinquere(cursus);
    si (cursus->piscina_campi)
    {
        si (cursus->fenestra.pro.sp)
        {
            statua_pictrix_omnes_dimittere(cursus->fenestra.pro.sp);
        }
        piscina_destruere(cursus->piscina_campi);
    }
    cursus->pictura      = NIHIL;
    cursus->index_campi  = index_campi;
    cursus->piscina_campi  = piscina_generare_dynamicum(
        "vorago_campus", M * M);
    si (!vorago_campus_legere(textus, &cursus->campus,
        cursus->piscina_campi))
    {
        fprintf(stderr, "vorago: %s: %s\n", via, cursus->campus.causa);
        redde FALSUM;
    }
    si (!vorago_ludus_creare(&cursus->ludus, &cursus->campus, NIHIL,
        cursus->piscina_campi))
    {
        fprintf(stderr, "vorago: %s: the level could not be built\n",
            via);
        redde FALSUM;
    }
    redde VERUM;
}

/* infixus, aut plagula in disco */
interior b32
_campum_primum_legere (
               Cursus* cursus,
    constans Optiones* o)
{
    chorda textus;
       i32 k = o->campus ? vorago_campi_quaerere(o->campus) : ZEPHYRUM;

    textus = k < vorago_campi_numerus() ? vorago_campi_textus(k)
        : filum_legere_totum(o->campus, cursus->piscina);
    si (textus.mensura == ZEPHYRUM)
    {
        fprintf(stderr, "vorago: %s: no such level or file\n",
            o->campus);
        redde FALSUM;
    }
    redde _campum_parare(cursus, k, textus, o->campus ? o->campus
        : vorago_campi_titulus(ZEPHYRUM));
}

interior constans character*
_defectus_verba (
    LudusServatusStatus status)
{
    commutatio (status)
    {
        casus LUDUS_SERVATUS_LAESUS:
            redde "Not saving: the best times are damaged";
        casus LUDUS_SERVATUS_OCCUPATUS:
            redde "Not saving: another running game has the times";
        casus LUDUS_SERVATUS_NOVIOR:
            redde "Not saving: times of a newer version";
        ordinarius:
            redde "Not saving: the times cannot be opened";
    }
}

/* FALSUM: plagula manet ut est, causa in @cursus->defectus. Tabula
 * nova quoque conatu: aperiri bis non potest */
interior b32
_tempora_aperire (
                  Cursus* cursus,
    LudusServatusNotitia* notitia)
{
    ConstitutioCausa  causa;
         Constitutio* tabula = constitutio_creare(cursus->piscina);

    memset(notitia, ZEPHYRUM, magnitudo(*notitia));
    si (!tabula || !vorago_tempora_declarare(tabula, &causa))
    {
        cursus->fractum = VERUM;
        redde FALSUM;
    }
    si (cursus->tempora.tabula)
    {
        constitutio_destruere(cursus->tempora.tabula);
    }
    cursus->defectus = vorago_tempora_aperire(&cursus->tempora,
        cursus->via_temporum, tabula, cursus->piscina, notitia)
        ? NIHIL : _defectus_verba(notitia->status);
    si (cursus->defectus)
    {
        fprintf(stderr, "vorago: best times not available (%d): %s\n",
            (integer)notitia->status, cursus->via_temporum);
    }
    redde !cursus->defectus;
}

/* homo respondit. Ita: exemplar plagula fit, laesa iuxta manet. Non:
 * nihil mutatur, tempora in memoria sola */
interior vacuum
_rogato_respondere (
    Cursus* cursus,
       b32  ita)
{
    LudusServatusNotitia notitia;
                  chorda laesa;

    si (ita)
    {
        commutatio (vorago_tempora_restituere(cursus->via_temporum,
            &cursus->exemplar, cursus->piscina, &laesa))
        {
            casus LUDUS_RESTITUTUS:
                imprimere("vorago: backup opened, the damaged times are"
                    " now %.*s\n", (integer)laesa.mensura,
                    (constans character*)laesa.datum);
                _nuntiare(cursus, _tempora_aperire(cursus, &notitia)
                    ? "The backup is open"
                    : "The backup could not be opened");
                frange;
            casus LUDUS_RESTITUTIO_VETITA:
                _nuntiare(cursus, "The times are in use or have"
                    " changed");
                frange;
            casus LUDUS_RESTITUTIO_FRACTA:
            ordinarius:
                _nuntiare(cursus, "Could not open it. Is the disk"
                    " full?");
                frange;
        }
        si (!cursus->defectus)
        {
            _umbram_parare(cursus);
            si (!cursus->volumen_petitum)
            {
                cursus->volumen = cursus->tempora.sonus;
                cursus->volumen_prius = cursus->volumen > ZEPHYRUM
                    ? cursus->volumen : VORAGO_SONI_ORDINARIUM;
                vorago_sonum_gradum_ponere(&cursus->sonus,
                    cursus->volumen);
            }
        }
    }
    alioquin
    {
        _nuntiare(cursus, "Not opened. Nothing was changed");
    }
    cursus->exemplar.via = NIHIL;
    _modum_ponere(cursus, cursus->post_rogatum);
}

/* tempora optima; sine plagula luditur ut ante */
interior vacuum
_servata_parare (
               Cursus* cursus,
    constans Optiones* o)
{
      constans character* domus;
    LudusServatusNotitia  notitia;

    si (   o->sine_servatis || o->inscribe
        || (!o->servata && (o->fixus || o->acta || o->occulta
            || o->dux || o->quadra > ZEPHYRUM)))
    {
        redde;
    }
    cursus->servantur    = VERUM;
    cursus->inscribitur  = vorago_acta_creare(&cursus->inscripta,
        cursus->piscina);
    vorago_tempora_vacare(&cursus->tempora, cursus->piscina);
    si (o->servata)
    {
        sprintf(cursus->via_temporum, "%.900s/tempora.ludus",
            o->servata);
    }
    alioquin
    {
        domus = lectiones_ambitus("HOME");
        domus = domus && domus[ZEPHYRUM] ? domus
            : lectiones_ambitus("USERPROFILE");
        si (!domus || !domus[ZEPHYRUM])
        {
            cursus->defectus = "Not saving: no home folder";
            redde;
        }
        sprintf(cursus->via_temporum, "%.800s/%s/tempora.ludus", domus,
            SERVATORUM_SEDES);
    }
    si (vorago_tempora_exemplar_condere(cursus->via_temporum)
        == LUDUS_EXEMPLAR_FRACTUM)
    {
        fprintf(stderr, "vorago: no backup copy could be made of %s\n",
            cursus->via_temporum);
    }
    si (   !_tempora_aperire(cursus, &notitia) && !cursus->fractum
        && notitia.status == LUDUS_SERVATUS_LAESUS
        && vorago_tempora_exemplar_quaerere(cursus->via_temporum,
            cursus->piscina, &cursus->exemplar)
            != LUDUS_EXEMPLAR_INVENTUM)
    {
        cursus->exemplar.via = NIHIL;
        fprintf(stderr, "vorago: no backup can be read\n");
    }
}

interior vacuum
_incipere (
    Cursus* cursus)
{
    _cavernam_relinquere(cursus);
    vorago_ludus_incipere(&cursus->ludus);
    vorago_visus_capere(&cursus->ludus, &cursus->prior);
    memset(&cursus->dux, ZEPHYRUM, magnitudo(cursus->dux));
    cursus->acta.lecta         = ZEPHYRUM;
    cursus->acta.peracta       = ZEPHYRUM;
    cursus->inscripta.numerus  = ZEPHYRUM;
    cursus->inscripta.gradus   = ZEPHYRUM;
    cursus->iacit              = FALSUM;
    si (cursus->umbra_nova)
    {
        cursus->umbra_nova = FALSUM;
        _umbram_parare(cursus);
    }
    si (cursus->sonat)
    {
        vorago_sonum_incipere(&cursus->sonus, &cursus->ludus);
    }
    _modum_ponere(cursus, MODUS_LUDI);
}

/* gradus unus; FALSUM si acta finita sunt */
interior b32
_gradum_agere (
               Cursus* cursus,
    constans Optiones* o)
{
    VoragoVoluntas v;

    si (cursus->acta_dantur)
    {
        si (!vorago_acta_proxima(&cursus->acta, &v))
        {
            redde FALSUM;
        }
    }
    alioquin
    {
        v = vorago_acta_rotundare(o->dux
            ? vorago_dux_voluntas(&cursus->dux, &cursus->ludus)
            : vorago_fenestra_voluntas(&cursus->fenestra));
        v.iacit        = cursus->iacit;
        cursus->iacit  = FALSUM;
    }
    si (cursus->inscribitur && !vorago_acta_addere(&cursus->inscripta,
        &v))
    {
        si (o->inscribe)
        {
            fprintf(stderr, "vorago: recording is full\n");
            cursus->inscribitur = FALSUM;
        }
    }
    vorago_visus_capere(&cursus->ludus, &cursus->prior);
    (vacuum)vorago_ludus_gradi(&cursus->ludus, &v, NIHIL);
    si (cursus->sonat)
    {
        vorago_sonum_ludi(&cursus->sonus, &cursus->ludus);
    }
    redde VERUM;
}

/* gradus unus eius quod videtur: campi, casus oculi, acervi. FALSUM si
 * acta finita sunt */
interior b32
_gradi (
               Cursus* cursus,
    constans Optiones* o)
{
    VoragoCaverna* c = cursus->caverna;

    si (!c)
    {
        redde _gradum_agere(cursus, o);
    }
    cursus->lapsus++;
    si (cursus->modus == MODUS_CASUS)
    {
        si (cursus->lapsus >= CASUS_GRADUS)
        {
            _modum_ponere(cursus, MODUS_CAVERNAE);
            cursus->lapsus = ZEPHYRUM;
        }
        redde VERUM;
    }
    vorago_cavernae_visus_capere(c, &cursus->cavernae_prior);
    vorago_caverna_gradi(c, NIHIL);
    si (cursus->sonat)
    {
        vorago_sonum_cavernae(&cursus->sonus, c);
    }
    si (c->missa < c->numerus)
    {
        cursus->lapsus = ZEPHYRUM;
    }
    si (cursus->modus == MODUS_CAVERNAE && cursus->lapsus > ACERVI_MORA)
    {
        _modum_ponere(cursus, MODUS_FINIS);
    }
    redde VERUM;
}

/* ludus modo finitus: tempus cum actis servatur; deinde caverna aut
 * tabella finis */
interior vacuum
_finem_curare (
               Cursus* cursus,
    constans Optiones* o)
{
    character hex[SIGILLUM_HEX_MENSURA];
       chorda acta;
          i32 prior;
          b32 servatum = VERUM;

    cursus->novum_optimum = FALSUM;
    si (   cursus->servantur
        && cursus->index_campi < vorago_campi_numerus())
    {
        prior  = cursus->tempora.actorum_gradus[cursus->index_campi];
        acta   = vorago_umbra_scribere(&cursus->inscripta,
            &cursus->ludus, vorago_tempora_sigillum_campi(
            cursus->index_campi, hex), cursus->piscina);
        cursus->novum_optimum = vorago_tempora_addere(&cursus->tempora,
            cursus->index_campi, cursus->ludus.gradus_ludi,
            (s64)hora_hybrida_physica(), acta, &servatum);
        cursus->umbra_nova = cursus->umbra_nova
            || prior != cursus->tempora.actorum_gradus[
            cursus->index_campi];
    }
    si (!servatum)
    {
        _nuntiare(cursus, "Could not save. Is the disk full?");
    }
    si (   o->caverna || (!o->sine_caverna && !o->fixus && !o->occulta
        && !o->acta))
    {
        _cavernam_intrare(cursus);
    }
    _modum_ponere(cursus, cursus->caverna ? MODUS_CASUS : MODUS_FINIS);
}

interior vacuum
_campum_intrare (
    Cursus* cursus,
       i32  k)
{
    si (   !_campum_parare(cursus, k, vorago_campi_textus(k),
           vorago_campi_titulus(k))
        || !_picturam_parare(cursus))
    {
        cursus->fractum = VERUM;
        redde;
    }
    cursus->umbra_nova = VERUM;
    _incipere(cursus);
}

interior vacuum
_bullam_agere (
                  Cursus* cursus,
    constans VoragoBulla* bulla)
{
    commutatio (bulla->iussum)
    {
        casus VORAGO_IUSSUM_CAMPUS:
            _campum_intrare(cursus, bulla->campus);
            frange;
        casus VORAGO_IUSSUM_PROXIMUS:
            _campum_intrare(cursus, cursus->index_campi + I);
            frange;
        casus VORAGO_IUSSUM_ITERUM:
            _incipere(cursus);
            frange;
        casus VORAGO_IUSSUM_PERGE:
            _modum_ponere(cursus, MODUS_LUDI);
            frange;
        casus VORAGO_IUSSUM_ELECTIO:
            _modum_ponere(cursus, MODUS_ELECTIONIS);
            frange;
        casus VORAGO_IUSSUM_PAUSA:
            _modum_ponere(cursus, MODUS_PAUSAE);
            frange;
        casus VORAGO_IUSSUM_UMBRA:
            _umbram_mutare(cursus);
            _modum_ponere(cursus, MODUS_PAUSAE);
            cursus->tabella.cursor = cursus->tabella.numerus - II;
            frange;
        casus VORAGO_IUSSUM_SONUS:
            _volumen_ponere(cursus, (cursus->volumen + I)
                % VORAGO_SONI_VOLUMINA);
            _modum_ponere(cursus, MODUS_PAUSAE);
            cursus->tabella.cursor = cursus->tabella.numerus - I;
            frange;
        casus VORAGO_IUSSUM_REDDE:
            _rogato_respondere(cursus, VERUM);
            frange;
        casus VORAGO_IUSSUM_NEGA:
            _rogato_respondere(cursus, FALSUM);
            frange;
        casus VORAGO_IUSSUM_NULLUM:
        ordinarius:
            frange;
    }
}

/* pars fenestrae -> pixela tabulae */
interior vacuum
_in_tabulam (
    Cursus* cursus,
       f32  pars_x,
       f32  pars_y,
       s32* x,
       s32* y)
{
    Pictrix* pictrix = cursus->fenestra.pro.pictrix;
        i32  latitudo;
        i32  altitudo;
        i32  mx;
        i32  my;
        i32  ml;
        i32  ma;

    *x = -1;
    *y = -1;
    pictrix_magnitudo(pictrix, &latitudo, &altitudo);
    si (   pictrix_tabulae_locus(pictrix, cursus->scriptura, ZEPHYRUM,
           ZEPHYRUM, TABULAE_LATITUDO, TABULAE_ALTITUDO, &mx, &my, &ml,
           &ma)
        && ml > ZEPHYRUM && ma > ZEPHYRUM)
    {
        *x = (s32)floor((f64)((pars_x * (f32)latitudo - (f32)mx)
            * (f32)TABULAE_LATITUDO / (f32)ml));
        *y = (s32)floor((f64)((pars_y * (f32)altitudo - (f32)my)
            * (f32)TABULAE_ALTITUDO / (f32)ma));
    }
}

interior b32
_tabella_adest (
    constans Cursus* cursus)
{
    redde cursus->modus == MODUS_FINIS
        ? cursus->modi_quadra >= MORAE_FINIS
        : cursus->modus == MODUS_PAUSAE
            || cursus->modus == MODUS_ELECTIONIS
            || cursus->modus == MODUS_REDDENDI;
}

interior vacuum
_tabellam_curare (
    Cursus* cursus)
{
          VoragoFenestra* f      = &cursus->fenestra;
    constans VoragoBulla* bulla  = NIHIL;
                     s32  x;
                     s32  y;

    vorago_fenestra_passus(f, &x, &y);
    si (cursus->modus == MODUS_FINIS && !_tabella_adest(cursus))
    {
        (vacuum)ligamina_ictum(&f->ligamina, VORAGO_ACTIO_ELIGE);
        redde;
    }
    si (cursus->modus != MODUS_LUDI)
    {
        vorago_tabellam_movere(&cursus->tabella, x, y);
        si (ligamina_ictum(&f->ligamina, VORAGO_ACTIO_ELIGE))
        {
            bulla = vorago_tabellae_electa(&cursus->tabella);
        }
    }
    si (f->pressum)
    {
        _in_tabulam(cursus, f->pressum_x, f->pressum_y, &x, &y);
        vorago_tabellam_premere(&cursus->tabella, x, y);
    }
    si (f->solutum)
    {
        constans VoragoBulla* sub;

        _in_tabulam(cursus, f->solutum_x, f->solutum_y, &x, &y);
        sub    = vorago_tabellam_solvere(&cursus->tabella, x, y);
        bulla  = sub ? sub : bulla;
    }
    /* pulsus digiti iacit, nisi bullam tetigit */
    si (f->pulsus && !bulla && cursus->modus == MODUS_LUDI)
    {
        cursus->iacit = VERUM;
    }
    si (bulla)
    {
        VoragoBulla electa = *bulla;     /* tabella mutabitur */

        _bullam_agere(cursus, &electa);
    }
}

interior b32
_descenditur (
    constans Cursus* cursus)
{
    redde cursus->modus == MODUS_CASUS
        || cursus->modus == MODUS_CAVERNAE;
}

/* ictus quilibet recta ad tabellam ducit; acervus post eam pergit */
interior vacuum
_descensum_curare (
    Cursus* cursus)
{
    VoragoFenestra* f = &cursus->fenestra;
               b32  elige   = ligamina_ictum(&f->ligamina,
                   VORAGO_ACTIO_ELIGE);
               b32 pausa   = ligamina_ictum(&f->ligamina,
                   VORAGO_ACTIO_PAUSA);

    si (   (elige || pausa || f->pressum)
        && (cursus->modus == MODUS_CAVERNAE
            || cursus->modi_quadra > CASUS_SURDI))
    {
        _modum_ponere(cursus, MODUS_FINIS);
        cursus->modi_quadra = MORAE_FINIS;
    }
}

/* FALSUM: exeundum */
interior b32
_iussa_curare (
               Cursus* cursus,
    constans Optiones* o)
{
    VoragoFenestra* f = &cursus->fenestra;
          Ligamina* l = &f->ligamina;
               b32  exit;

    si (!vorago_fenestra_curare(f))
    {
        redde FALSUM;
    }
    si (cursus->ludus.vicit && cursus->modus == MODUS_LUDI)
    {
        _finem_curare(cursus, o);
    }
    si (f->focus_amissus)
    {
        f->focus_amissus = FALSUM;
        si (f->initus && cursus->modus == MODUS_LUDI)
        {
            _modum_ponere(cursus, MODUS_PAUSAE);
        }
    }
    si (ligamina_ictum(l, VORAGO_ACTIO_UMBRA))
    {
        _umbram_mutare(cursus);
        si (cursus->modus == MODUS_PAUSAE)
        {
            _modum_ponere(cursus, MODUS_PAUSAE);
        }
    }
    si (ligamina_ictum(l, VORAGO_ACTIO_SONUS))
    {
        _volumen_ponere(cursus, cursus->volumen > ZEPHYRUM ? ZEPHYRUM
            : cursus->volumen_prius);
        si (cursus->modus == MODUS_PAUSAE)
        {
            _modum_ponere(cursus, MODUS_PAUSAE);
        }
    }
    si (_descenditur(cursus))
    {
        _descensum_curare(cursus);
    }
    alioquin si (ligamina_ictum(l, VORAGO_ACTIO_PAUSA))
    {
        si (cursus->modus == MODUS_LUDI)
        {
            _modum_ponere(cursus, MODUS_PAUSAE);
        }
        alioquin si (cursus->modus == MODUS_PAUSAE)
        {
            _modum_ponere(cursus, MODUS_LUDI);
        }
        alioquin si (cursus->modus == MODUS_REDDENDI)
        {
            _rogato_respondere(cursus, FALSUM);
        }
    }
    si (   ligamina_ictum(l, VORAGO_ACTIO_ITERUM)
        && cursus->modus != MODUS_ELECTIONIS
        && cursus->modus != MODUS_REDDENDI)
    {
        _incipere(cursus);
    }
    exit = ligamina_ictum(l, VORAGO_ACTIO_EXI)
        && cursus->modus != MODUS_LUDI;
    si (   cursus->modus == MODUS_LUDI
        && ligamina_ictum(l, VORAGO_ACTIO_ELIGE))
    {
        cursus->iacit = VERUM;
    }
    si (!_descenditur(cursus))
    {
        _tabellam_curare(cursus);
    }
    _umbram_curare(cursus);
    cursus->modi_quadra++;
    redde !exit;
}


/* ==================================================
 * Quadrum
 * ================================================== */

interior vacuum
_scribere (
                Cursus* cursus,
                   i32  y,
                   b32  medium,
    constans character* textus)
{
    i32 longitudo  = (i32)strlen(textus) * VI;
    i32 x          = medium ? (TABULAE_LATITUDO - longitudo) / II : VI;
 chorda c          = chorda_ex_literis(textus, cursus->piscina);

    tabula_pixelorum_pingere_chordam(cursus->scriptura, x + I, y + I, c,
        RGB(XX, XXV, XXXV));
    tabula_pixelorum_pingere_chordam(cursus->scriptura, x, y, c,
        RGB(CCL, CCL, CCXL));
}

interior vacuum
_cuspidem_delineare (
    Cursus* cursus,
       f32  x,
       f32  y,
       f32  dx,
       f32  dy,
       f32  longitudo,
       f32  dimidium,
     Color  color)
{
    f32 basis_x = x - dx * longitudo;
    f32 basis_y = y - dy * longitudo;

    delineare_triangulum_plenum(cursus->stilus, (i32)(x + 0.5f),
        (i32)(y + 0.5f), (i32)(basis_x - dy * dimidium + 0.5f),
        (i32)(basis_y + dx * dimidium + 0.5f),
        (i32)(basis_x + dy * dimidium + 0.5f),
        (i32)(basis_y - dx * dimidium + 0.5f), color);
}

/* sagitta ad res ultimas, si nulla earum videtur */
interior vacuum
_sagittam_pingere (
    Cursus* cursus,
       f32  pars)
{
               Pictrix* pictrix = cursus->fenestra.pro.pictrix;
          StatuaOculus  oculus = vorago_pictura_oculus(&cursus->ludus,
              &cursus->prior, pars);
    VoragoSagittaeArea area;
         VoragoSagitta sagitta;
                   i32 latitudo;
                   i32 altitudo;
                   i32 x;
                   i32 y;
                   i32 l;
                   i32 a;
                   f32 scala_x;
                   f32 scala_y;
                   f32 dx;
                   f32 dy;
                   f32 longitudo;

    si (!pictrix_tabulae_locus(pictrix, cursus->scriptura, ZEPHYRUM,
        ZEPHYRUM, TABULAE_LATITUDO, TABULAE_ALTITUDO, &x, &y, &l, &a))
    {
        redde;
    }
    pictrix_magnitudo(pictrix, &latitudo, &altitudo);
    scala_x        = (f32)l / (f32)TABULAE_LATITUDO;
    scala_y        = (f32)a / (f32)TABULAE_ALTITUDO;
    area.sinister  = (f32)x + SAGITTAE_MARGO * scala_x;
    area.dexter    = (f32)(x + l) - SAGITTAE_MARGO * scala_x;
    area.summus    = (f32)y + SAGITTAE_SUMMUS * scala_y;
    area.imus      = (f32)(y + a) - SAGITTAE_MARGO * scala_y;
    si (!vorago_sagittam_quaerere(&cursus->ludus, &oculus, latitudo,
        altitudo, &area, &sagitta))
    {
        redde;
    }
    dx         = sagitta.directio_x / scala_x;
    dy         = sagitta.directio_y / scala_y;
    longitudo  = (f32)sqrt((f64)(dx * dx + dy * dy));
    dx         /= longitudo;
    dy         /= longitudo;
    sagitta.x  = (sagitta.x - (f32)x) / scala_x;
    sagitta.y  = (sagitta.y - (f32)y) / scala_y;
    _cuspidem_delineare(cursus, sagitta.x, sagitta.y, dx, dy,
        SAGITTAE_LONGITUDO, SAGITTAE_DIMIDIUM,
        color_ex_rgb(XX, XXV, XXXV));
    _cuspidem_delineare(cursus, sagitta.x - dx * 2.5f,
        sagitta.y - dy * 2.5f, dx, dy, SAGITTAE_LONGITUDO - 4.0f,
        SAGITTAE_DIMIDIUM - 2.0f, color_ex_rgb(CCL, CCXX, XC));
}

interior vacuum
_in_bulla_scribere (
                  Cursus* cursus,
    constans VoragoBulla* b,
                     s32  y,
      constans character* textus,
                     i32  color)
{
    s32 longitudo = (s32)strlen(textus) * 6;

    tabula_pixelorum_pingere_chordam(cursus->scriptura,
        (i32)(b->x + (b->latitudo - longitudo) / 2), (i32)y,
        chorda_ex_literis(textus, cursus->piscina), color);
}

interior vacuum
_bullam_pingere (
    Cursus* cursus,
       i32  k)
{
    constans VoragoTabella* t       = &cursus->tabella;
      constans VoragoBulla* b       = &t->bullae[k];
                       b32  electa  = k == t->cursor;
                       b32  pressa  = t->pressa == k + I;
                       i32  color   = electa ? RGB(XXXV, XXV, XX)
                           : RGB(CCL, CCL, CCXL);
                       s32 medium  = b->y + b->altitudo / 2 - 4;

    delineare_rectangulum_rotundum_plenum(cursus->stilus, (i32)b->x,
        (i32)b->y, (i32)b->latitudo, (i32)b->altitudo, V,
        color_ex_rgb(XX, XXV, XXXV));
    delineare_rectangulum_rotundum_plenum(cursus->stilus,
        (i32)b->x + II, (i32)b->y + II, (i32)b->latitudo - IV,
        (i32)b->altitudo - IV, IV, pressa ? color_ex_rgb(CCLV, CCXL,
        CLXX) : electa ? color_ex_rgb(CCXL, CCX, C)
        : color_ex_rgb(LXX, LXXX, C));
    si (b->nota[ZEPHYRUM])
    {
        _in_bulla_scribere(cursus, b, medium - 8, b->textus, color);
        _in_bulla_scribere(cursus, b, medium + 8, b->nota, color);
    }
    alioquin
    {
        _in_bulla_scribere(cursus, b, medium, b->textus, color);
    }
}

/* quid factum sit: super bullas finis */
interior vacuum
_finem_scribere (
    Cursus* cursus)
{
    character textus[CXXVIII];
    character optimum[XXXII];
          i32 k = cursus->index_campi;
          i32 latitudo;

    sprintf(textus, "%s is empty!  ", cursus->campus.titulus);
    vorago_tempus_scribere(cursus->ludus.gradus_ludi,
        textus + strlen(textus));
    optimum[ZEPHYRUM] = '\0';
    si (cursus->novum_optimum)
    {
        strcpy(optimum, "Your best time!");
    }
    alioquin si (   k < vorago_campi_numerus()
                 && cursus->tempora.optima[k] > ZEPHYRUM)
    {
        strcpy(optimum, "Best ");
        vorago_tempus_scribere(cursus->tempora.optima[k], optimum + V);
    }

    /* taenia fusca: super solo quolibet legitur */
    latitudo = (i32)(strlen(textus) > strlen(optimum) ? strlen(textus)
        : strlen(optimum)) * VI + XVI;
    delineare_rectangulum_rotundum_plenum(cursus->stilus,
        (TABULAE_LATITUDO - latitudo) / II, I, latitudo,
        optimum[ZEPHYRUM] ? XXX : XV, IV, color_ex_rgb(XX, XXV, XXXV));
    _scribere(cursus, V, VERUM, textus);
    si (optimum[ZEPHYRUM])
    {
        _scribere(cursus, XX, VERUM, optimum);
    }
}

/* textus super scaena: taenia fusca sub eo */
interior vacuum
_taeniam_scribere (
                Cursus* cursus,
                   i32  y,
    constans character* textus,
                   i32  color)
{
    i32 latitudo  = (i32)strlen(textus) * VI;
    i32 x         = (TABULAE_LATITUDO - latitudo) / II;

    delineare_rectangulum_rotundum_plenum(cursus->stilus, x - VI,
        y - II, latitudo + XII, XII, III, color_ex_rgb(XX, XXV, XXXV));
    tabula_pixelorum_pingere_chordam(cursus->scriptura, x, y,
        chorda_ex_literis(textus, cursus->piscina), color);
}

/* quamdiu tempora non servantur, homo id videt */
interior vacuum
_defectum_scribere (
    Cursus* cursus)
{
    si (cursus->defectus && cursus->modus != MODUS_REDDENDI)
    {
        _taeniam_scribere(cursus, cursus->modus == MODUS_ELECTIONIS
            ? II : cursus->ludus.vicit ? XXXVI : XX, cursus->defectus,
            RGB(CCL, CXC, CX));
    }
}

/* quando scriptum sit quod offertur */
interior vacuum
_rogatum_scribere (
    Cursus* cursus)
{
    constans LudusExemplar* e = &cursus->exemplar;
                 character  tempus[LUDUS_EXEMPLAR_TEMPUS_MENSURA];
                 character  textus[CXXVIII];
                       i32  color = RGB(CCL, CCL, CCXL);

    _taeniam_scribere(cursus, XXVIII, "Your best times are damaged",
        RGB(CCL, CXC, CX));
    _taeniam_scribere(cursus, XLVI, "A backup was found:", color);
    si (   e->summa.mensura > ZEPHYRUM && e->summa.mensura < L
        && !chorda_aequalis_literis(e->summa, "settings"))
    {
        sprintf(textus, "%.*s", (integer)e->summa.mensura,
            (constans character*)e->summa.datum);
        _taeniam_scribere(cursus, LX, textus, color);
    }
    ludus_exemplar_tempus_scribere(e->tempus, tempus);
    sprintf(textus, "Saved %s", tempus);
    _taeniam_scribere(cursus, LXXIV, textus, color);
    _taeniam_scribere(cursus, CIX, "Open this backup?", color);
}

interior vacuum
_tabellam_pingere (
    Cursus* cursus)
{
    i32 k;

    si (cursus->modus == MODUS_ELECTIONIS)
    {
        _scribere(cursus, XII, VERUM, "Choose a level");
    }
    alioquin si (cursus->modus == MODUS_PAUSAE)
    {
        _scribere(cursus, LX, VERUM, "Paused");
    }
    alioquin si (cursus->modus == MODUS_REDDENDI)
    {
        _rogatum_scribere(cursus);
    }
    alioquin
    {
        _finem_scribere(cursus);
    }
    per (k = ZEPHYRUM; k < cursus->tabella.numerus; k++)
    {
        _bullam_pingere(cursus, k);
    }
}

interior vacuum
_scripturam_pingere (
               Cursus* cursus,
    constans Optiones* o,
                  f32  pars)
{
    constans VoragoLudus* l     = &cursus->ludus;
          PiscinaNotatio  nota  = piscina_notare(cursus->piscina);
               character  textus[CXXVIII];

    tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
    si (cursus->modus == MODUS_LUDI)
    {
        _sagittam_pingere(cursus, pars);
    }
    si (   cursus->modus != MODUS_ELECTIONIS
        && cursus->modus != MODUS_REDDENDI && !l->vicit)
    {
        sprintf(textus, "Left %u   Time ", l->reliquae);
        vorago_tempus_scribere(l->gradus_ludi,
            textus + strlen(textus));
        _scribere(cursus, V, FALSUM, textus);
    }
    si (   cursus->modus == MODUS_LUDI && cursus->fenestra.initus
        && !o->dux && !cursus->acta_dantur)
    {
        _bullam_pingere(cursus, ZEPHYRUM);
    }
    si (_tabella_adest(cursus))
    {
        _tabellam_pingere(cursus);
    }
    alioquin si (l->vicit)
    {
        _finem_scribere(cursus);
        si (   _descenditur(cursus) && cursus->fenestra.initus
            && cursus->nuntii_quadra == ZEPHYRUM)
        {
            _scribere(cursus, CLXVI, VERUM,
                cursus->fenestra.digito_regitur ? "Tap to go on"
                : "Space or a tap: go on");
        }
    }
    alioquin si (   l->gradus_ludi < CLXXX && !cursus->acta_dantur
                 && !o->dux)
    {
        _scribere(cursus, CXL, VERUM,
            cursus->fenestra.digito_regitur
                ? "Drag anywhere to move the hole"
                : "Arrows or W A S D move the hole");
    }
    alioquin si (   l->mores.iactus > 0.0f && l->ultima
                 && l->gradus_ludi < 900u && !cursus->acta_dantur
                 && !o->dux)
    {
        _scribere(cursus, CXL, VERUM,
            cursus->fenestra.digito_regitur
                ? "Tap to throw the last thing back up"
                : "Space throws the last thing back up");
    }
    si (cursus->nuntii_quadra > ZEPHYRUM)
    {
        cursus->nuntii_quadra--;
        _scribere(cursus, CLXVI, VERUM, cursus->nuntius);
    }
    _defectum_scribere(cursus);
    (vacuum)pictrix_tabulam_pingere(cursus->fenestra.pro.pictrix,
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
        cursus->fenestra.pro.pictrix, cursus->piscina, via);
}

interior b32
_scaenam_pingere (
               Cursus* cursus,
    constans Optiones* o,
                  f32  pars,
                  i32  latitudo,
                  i32  altitudo)
{
    VoragoUmbraLocus umbra;
                 b32 adest;

    si (cursus->caverna && cursus->modus != MODUS_CASUS)
    {
        redde vorago_caverna_pingere(cursus->cavernae_pictura,
            cursus->fenestra.pro.index, cursus->fenestra.pro.sp,
            cursus->caverna, &cursus->cavernae_prior, pars, latitudo,
            altitudo, NIHIL);
    }
    adest = !o->sine_umbra && cursus->tempora.umbra
        && !cursus->ludus.vicit && vorago_umbra_locus(&cursus->umbra,
        cursus->ludus.gradus_ludi, pars, &umbra);
    redde vorago_pictura_pingere(cursus->pictura,
        cursus->fenestra.pro.index, cursus->fenestra.pro.sp,
        &cursus->ludus, &cursus->prior,
        cursus->modus == MODUS_CASUS ? 1.0f : pars,
        adest ? &umbra : NIHIL, cursus->modus == MODUS_CASUS
        ? ((f32)cursus->lapsus + pars) / (f32)CASUS_GRADUS : 0.0f,
        latitudo, altitudo, NIHIL);
}

interior vacuum
_pingere (
               Cursus* cursus,
    constans Optiones* o,
                  f32  pars)
{
        Pictrix* pictrix = cursus->fenestra.pro.pictrix;
            s64  initium = fenestra_tempus_ms();
            s64  praesentatio;
            i32  latitudo;
            i32  altitudo;

    si (!pictrix_quadrum_incipere(pictrix, RGB(CXXX, CLXX, CCX)))
    {
        redde;       /* fenestra minuta */
    }
    pictrix_magnitudo(pictrix, &latitudo, &altitudo);
    si (!_scaenam_pingere(cursus, o, pars, latitudo, altitudo)
        && !proscaenium_machina_amissa(&cursus->fenestra.pro))
    {
        fprintf(stderr, "vorago: drawing failed\n");
        cursus->fractum = VERUM;
    }
    _scripturam_pingere(cursus, o, pars);
    si (captura_indicis_curare(&cursus->captura, &cursus->passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    praesentatio = fenestra_tempus_ms();
    (vacuum)pictrix_praesentare(pictrix);
    quadrorum_census_addere(&cursus->census,
        fenestra_tempus_ms() - initium,
        fenestra_tempus_ms() - praesentatio);
}

interior b32
_quadra_restant (
               Cursus* cursus,
    constans Optiones* o)
{
    cursus->quadra++;
    redde (o->quadra == ZEPHYRUM || cursus->quadra < o->quadra)
        && !proscaenium_machina_perdita(&cursus->fenestra.pro,
            "Vorago");
}

/* quadrum quodque gradus unus; nihil exspectatur */
interior vacuum
_ansa_fixa (
               Cursus* cursus,
    constans Optiones* o)
{
    dum (_iussa_curare(cursus, o) && !cursus->fractum)
    {
        si (   cursus->modus == MODUS_ELECTIONIS
            || cursus->modus == MODUS_REDDENDI)
        {
            cursus->modi_quadra++;
        }
        alioquin si (!_gradi(cursus, o))
        {
            frange;
        }
        (vacuum)passus_fixus_promovere(&cursus->passus);
        si (cursus->sonat)
        {
            vorago_sonum_curare(&cursus->sonus, (s64)(1000u
                / VORAGO_GRADUS_PER_SECUNDAM));
        }
        _pingere(cursus, o, 1.0f);
        si (!_quadra_restant(cursus, o))
        {
            frange;
        }
    }
}

/* tempus verum: LX gradus per secundam, pictura quot schirmus vult */
interior vacuum
_ansa_vera (
               Cursus* cursus,
    constans Optiones* o)
{
    GradusAequi aequi;
            s64 ms;
            i32 gradus;

    gradus_aequi_initiare(&aequi, VORAGO_GRADUS_PER_SECUNDAM,
        GRADUS_PER_QUADRUM);
    horologium_ludi_initiare(&cursus->tempus, NIHIL, IV, NIHIL);
    horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
    dum (_iussa_curare(cursus, o) && !cursus->fractum)
    {
        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            fenestra_expectare_eventus(cursus->fenestra.pro.fenestra,
                (Mora)horologium_ludi_mora(&cursus->tempus));
            perge;
        }
        gradus = ZEPHYRUM;
        si (_quiescit(cursus))
        {
            aequi.reliquum = ZEPHYRUM;
        }
        alioquin
        {
            gradus = gradus_aequi_quot(&aequi, ms);
        }
        /* post victoriam acta claudenda sunt antequam pergatur */
        per (; gradus > ZEPHYRUM && !(cursus->ludus.vicit
            && cursus->modus == MODUS_LUDI); gradus--)
        {
            (vacuum)_gradi(cursus, o);
        }
        si (cursus->sonat)
        {
            vorago_sonum_curare(&cursus->sonus, ms);
        }
        _pingere(cursus, o, _quiescit(cursus) ? 1.0f
            : gradus_aequi_pars(&aequi));
        si (!_quadra_restant(cursus, o))
        {
            frange;
        }
    }
}


/* ==================================================
 * Principale
 * ================================================== */

interior integer
_metiri (
    Cursus* cursus)
{
    s64 initium   = fenestra_tempus_ms();
    s64 pessimus  = ZEPHYRUM;

    dum (!cursus->ludus.vicit && cursus->ludus.gradus < GRADUS_DUCIS)
    {
        VoragoVoluntas v = vorago_acta_rotundare(vorago_dux_voluntas(
            &cursus->dux, &cursus->ludus));
                   s64 prior = fenestra_tempus_ms();

        (vacuum)vorago_ludus_gradi(&cursus->ludus, &v, NIHIL);
        prior     = fenestra_tempus_ms() - prior;
        pessimus  = prior > pessimus ? prior : pessimus;
    }
    initium = fenestra_tempus_ms() - initium;
    imprimere("vorago: vicit %d, gradus %u, medium %.4f ms, pessimus"
        " %ld ms, sigillum %08x\n", cursus->ludus.vicit,
        cursus->ludus.gradus, (f64)initium / (f64)cursus->ludus.gradus,
        (longus)pessimus, vorago_ludus_sigillum(&cursus->ludus));
    redde cursus->ludus.vicit ? ZEPHYRUM : I;
}

interior b32
_acta_legere (
               Cursus* cursus,
    constans Optiones* o)
{
    i32 linea;

    si (!o->acta)
    {
        redde VERUM;
    }
    si (   !vorago_acta_creare(&cursus->acta, cursus->piscina)
        || !acta_ludi_legere(&cursus->acta, filum_legere_totum(o->acta,
            cursus->piscina), &linea)
        || cursus->acta.gradus == ZEPHYRUM)
    {
        fprintf(stderr, "vorago: %s: not a readable run\n", o->acta);
        redde FALSUM;
    }
    cursus->acta_dantur = VERUM;
    redde VERUM;
}

interior integer
_ludere (
               Cursus* cursus,
    constans Optiones* o)
{
    si (   !passus_fixus_initiare(&cursus->passus, XVI)
        || (o->capturae && !passus_fixus_capturas_legere(
            &cursus->passus, o->capturae)))
    {
        redde _usus();
    }
    si (!_acta_legere(cursus, o))
    {
        redde I;
    }
    cursus->captura.basis = o->basis;
    si (   !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !vorago_fenestra_aperire(&cursus->fenestra, cursus->piscina,
            "Vorago", o->latitudo, o->altitudo, o->occulta, !o->fixus))
    {
        fprintf(stderr, "vorago: cannot open a window with the graphics"
            " card\n");
        redde I;
    }
    cursus->scriptura = tabula_pixelorum_creare_nuda(cursus->piscina,
        TABULAE_LATITUDO, TABULAE_ALTITUDO);
    cursus->stilus = delineare_creare_contextum(cursus->piscina,
        cursus->scriptura);
    cursus->inscribitur = o->inscribe && vorago_acta_creare(
        &cursus->inscripta, cursus->piscina);
    si (   !_picturam_parare(cursus) || !cursus->scriptura
        || !cursus->stilus)
    {
        (vacuum)proscaenium_claudere(&cursus->fenestra.pro);
        redde I;
    }
    _incipere(cursus);
    _servata_parare(cursus, o);
    _sonum_parare(cursus, o);
    _umbram_parare(cursus);
    si (   o->electio || (!o->campus && !o->fixus && !o->dux && !o->acta
        && !o->inscribe && !o->occulta))
    {
        _modum_ponere(cursus, MODUS_ELECTIONIS);
    }
    si (   cursus->exemplar.via && cursus->fenestra.initus && !o->dux
        && !o->acta)
    {
        cursus->post_rogatum = cursus->modus;
        _modum_ponere(cursus, MODUS_REDDENDI);
    }
    si (o->fixus)
    {
        _ansa_fixa(cursus, o);
    }
    alioquin
    {
        _ansa_vera(cursus, o);
    }
    si (   o->inscribe && !filum_scribere(o->inscribe,
        acta_ludi_scribere(&cursus->inscripta, cursus->piscina)))
    {
        fprintf(stderr, "vorago: cannot write %s\n", o->inscribe);
        cursus->fractum = VERUM;
    }
    imprimere("vorago: finis: campus %u gradus %u quadra %u vicit %d "
        "reliquae %u radius %.2f sigillum %08x quadrum_medium_ms %.2f"
        " (praesentatio %.2f) maximum %ld umbra %d acervus %u"
        " soni %u\n",
        cursus->index_campi,
        cursus->ludus.gradus, cursus->quadra, cursus->ludus.vicit,
        cursus->ludus.reliquae,
        (f64)cursus->ludus.fauces.radius,
        vorago_ludus_sigillum(&cursus->ludus),
        quadrorum_census_medium(&cursus->census),
        quadrorum_census_medium_praesentationis(&cursus->census),
        (longus)cursus->census.ms_maximum,
        (integer)cursus->umbra.status,
        cursus->caverna ? cursus->caverna->missa : ZEPHYRUM,
        cursus->sonus.sonati);
    si (cursus->sonat)
    {
        vorago_sonum_claudere(&cursus->sonus);
    }
    vorago_tempora_claudere(&cursus->tempora);
    si (cursus->tempora.tabula)
    {
        constitutio_destruere(cursus->tempora.tabula);
    }
    (vacuum)proscaenium_claudere(&cursus->fenestra.pro);
    /* tempora optima cum victoria servata sunt; ludus medius perit */
    si (proscaenium_amissionem_nuntiare(&cursus->fenestra.pro,
        "Vorago", PROSCAENIUM_SERVATA_NULLA))
    {
        redde I;
    }
    redde cursus->fractum ? I : ZEPHYRUM;
}

interior integer
_ludum_agere (
      integer   argc,
    character** argv)
{
    Optiones  o;
     Piscina* piscina;
      Cursus* cursus;
     integer  exitus = I;

    si (provenientia_respondere((s32)argc, argv, &provenientia_vorago))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("vorago", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina = piscina;
    si (_titulos_legere(cursus) && _campum_primum_legere(cursus, &o))
    {
        exitus = o.mensura ? _metiri(cursus) : _ludere(cursus, &o);
    }
    alioquin
    {
        fprintf(stderr, "vorago: the level could not be built\n");
    }
    si (cursus->piscina_cavernae)
    {
        piscina_destruere(cursus->piscina_cavernae);
    }
    si (cursus->piscina_umbrae)
    {
        piscina_destruere(cursus->piscina_umbrae);
    }
    si (cursus->piscina_campi)
    {
        piscina_destruere(cursus->piscina_campi);
    }
    piscina_destruere(piscina);
    redde exitus;
}

integer
principale (
      integer   argc,
    character** argv)
{
    redde introitus_currere(argc, argv, _ludum_agere);
}
