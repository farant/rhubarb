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
 *   bin/vorago -mensura [-campus TITULUS|VIA]
 *                            ludus totus per ducem, sine fenestra:
 *                            tempora graduum
 *
 * Claves: sagittae aut W A S D foramen ducunt; P aut Esc pausa; R
 * iterum; spatium quod ultimum devoratum est sursum iacit (si campus
 * iactum habet). In tabellis (electio campi, pausa, finis) sagittae et
 * spatium bullam eligunt, Q exit. Mus aut digitus bullam premit.
 * Moderamen: baculus aut crux, initium, selectio, bulla infera.
 *
 * Tempora optima in DOMUS/.rhubarb/servata/vorago iacent, aut in
 * -servata DIR; -sine-servatis ea non tangit. -occulta, -quadra et
 * -dux ea solum tangunt si directorium datur; -fixus, -acta, -inscribe
 * et campus ex disco numquam.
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
#include "lectiones.h"
#include "ligamina.h"
#include "piscina.h"
#include "provenientia.h"
#include "vorago_acta.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_dux.h"
#include "vorago_fenestra.h"
#include "vorago_ludus.h"
#include "vorago_pictura.h"
#include "vorago_sagitta.h"
#include "vorago_tabella.h"
#include "vorago_tempora.h"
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
} Optiones;

nomen enumeratio {
    MODUS_LUDI = ZEPHYRUM,
    MODUS_PAUSAE,
    MODUS_FINIS,
    MODUS_ELECTIONIS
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
                b32  servantur;
                b32  novum_optimum;
 constans character* tituli[VORAGO_BULLAE_MAXIMAE];
          character  nuntius[LXIV];
                i32  nuntii_quadra;  /* restant */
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
        casus MODUS_PAUSAE:
            vorago_tabellam_pausae(&cursus->tabella);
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
        || cursus->modus == MODUS_ELECTIONIS;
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

/* tempora optima; sine plagula luditur ut ante */
interior vacuum
_servata_parare (
               Cursus* cursus,
    constans Optiones* o)
{
      constans character* domus;
    LudusServatusNotitia  notitia;
        ConstitutioCausa  causa;
             Constitutio* tabula;
               character  via[VIAE_MAXIMAE];

    si (   o->sine_servatis || o->fixus || o->acta || o->inscribe
        || (!o->servata && (o->occulta || o->dux
            || o->quadra > ZEPHYRUM)))
    {
        redde;
    }
    cursus->servantur = VERUM;
    si (o->servata)
    {
        sprintf(via, "%.900s/tempora.ludus", o->servata);
    }
    alioquin
    {
        domus = lectiones_ambitus("HOME");
        domus = domus && domus[ZEPHYRUM] ? domus
            : lectiones_ambitus("USERPROFILE");
        si (!domus || !domus[ZEPHYRUM])
        {
            _nuntiare(cursus, "No home folder: times are not kept");
            redde;
        }
        sprintf(via, "%.800s/%s/tempora.ludus", domus,
            SERVATORUM_SEDES);
    }
    tabula = constitutio_creare(cursus->piscina);
    si (!tabula || !vorago_tempora_declarare(tabula, &causa))
    {
        cursus->fractum = VERUM;
        redde;
    }
    si (!vorago_tempora_aperire(&cursus->tempora, via, tabula,
        cursus->piscina, &notitia))
    {
        /* plagula laesa aut occupata manet ut est */
        fprintf(stderr, "vorago: best times not available (%d): %s\n",
            (integer)notitia.status, via);
        _nuntiare(cursus, notitia.status == LUDUS_SERVATUS_OCCUPATUS
            ? "Another copy of the game is keeping the times"
            : "Best times cannot be read or saved now");
    }
}

interior vacuum
_incipere (
    Cursus* cursus)
{
    vorago_ludus_incipere(&cursus->ludus);
    vorago_visus_capere(&cursus->ludus, &cursus->prior);
    memset(&cursus->dux, ZEPHYRUM, magnitudo(cursus->dux));
    cursus->acta.lecta         = ZEPHYRUM;
    cursus->acta.peracta       = ZEPHYRUM;
    cursus->inscripta.numerus  = ZEPHYRUM;
    cursus->inscripta.gradus   = ZEPHYRUM;
    cursus->iacit              = FALSUM;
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
        fprintf(stderr, "vorago: recording is full\n");
        cursus->inscribitur = FALSUM;
    }
    vorago_visus_capere(&cursus->ludus, &cursus->prior);
    (vacuum)vorago_ludus_gradi(&cursus->ludus, &v, NIHIL);
    redde VERUM;
}

/* ludus modo finitus: tempus servatur, tabella finis */
interior vacuum
_finem_curare (
    Cursus* cursus)
{
    b32 servatum = VERUM;

    cursus->novum_optimum = FALSUM;
    si (   cursus->servantur
        && cursus->index_campi < vorago_campi_numerus())
    {
        cursus->novum_optimum = vorago_tempora_addere(&cursus->tempora,
            cursus->index_campi, cursus->ludus.gradus_ludi,
            (s64)hora_hybrida_physica(), &servatum);
    }
    si (!servatum)
    {
        _nuntiare(cursus, "Could not save. Is the disk full?");
    }
    _modum_ponere(cursus, MODUS_FINIS);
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
        : cursus->modus != MODUS_LUDI;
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
    si (bulla)
    {
        VoragoBulla electa = *bulla;     /* tabella mutabitur */

        _bullam_agere(cursus, &electa);
    }
}

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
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
        _finem_curare(cursus);
    }
    si (f->focus_amissus)
    {
        f->focus_amissus = FALSUM;
        si (f->initus && cursus->modus == MODUS_LUDI)
        {
            _modum_ponere(cursus, MODUS_PAUSAE);
        }
    }
    si (ligamina_ictum(l, VORAGO_ACTIO_PAUSA))
    {
        si (cursus->modus == MODUS_LUDI)
        {
            _modum_ponere(cursus, MODUS_PAUSAE);
        }
        alioquin si (cursus->modus == MODUS_PAUSAE)
        {
            _modum_ponere(cursus, MODUS_LUDI);
        }
    }
    si (   ligamina_ictum(l, VORAGO_ACTIO_ITERUM)
        && cursus->modus != MODUS_ELECTIONIS)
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
    _tabellam_curare(cursus);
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
          i32 k = cursus->index_campi;

    sprintf(textus, "%s is empty!  ", cursus->campus.titulus);
    vorago_tempus_scribere(cursus->ludus.gradus_ludi,
        textus + strlen(textus));
    _scribere(cursus, L, VERUM, textus);
    si (cursus->novum_optimum)
    {
        _scribere(cursus, LXX, VERUM, "Your best time!");
    }
    alioquin si (   k < vorago_campi_numerus()
                 && cursus->tempora.optima[k] > ZEPHYRUM)
    {
        strcpy(textus, "Best ");
        vorago_tempus_scribere(cursus->tempora.optima[k], textus + V);
        _scribere(cursus, LXX, VERUM, textus);
    }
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
    si (cursus->modus != MODUS_ELECTIONIS)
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
    }
    alioquin si (   l->gradus_ludi < CLXXX && !cursus->acta_dantur
                 && !o->dux)
    {
        _scribere(cursus, CXL, VERUM,
            "Arrows or W A S D move the hole");
    }
    alioquin si (   l->mores.iactus > 0.0f && l->ultima
                 && l->gradus_ludi < 900u && !cursus->acta_dantur
                 && !o->dux)
    {
        _scribere(cursus, CXL, VERUM,
            "Space throws the last thing back up");
    }
    si (cursus->nuntii_quadra > ZEPHYRUM)
    {
        cursus->nuntii_quadra--;
        _scribere(cursus, CLXVI, VERUM, cursus->nuntius);
    }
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
    si (!vorago_pictura_pingere(cursus->pictura,
        cursus->fenestra.pro.index, cursus->fenestra.pro.sp,
        &cursus->ludus, &cursus->prior, pars, latitudo, altitudo,
        NIHIL))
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
    redde o->quadra == ZEPHYRUM || cursus->quadra < o->quadra;
}

/* quadrum quodque gradus unus; nihil exspectatur */
interior vacuum
_ansa_fixa (
               Cursus* cursus,
    constans Optiones* o)
{
    dum (_iussa_curare(cursus) && !cursus->fractum)
    {
        si (cursus->modus == MODUS_ELECTIONIS)
        {
            cursus->modi_quadra++;
        }
        alioquin si (!_gradum_agere(cursus, o))
        {
            frange;
        }
        (vacuum)passus_fixus_promovere(&cursus->passus);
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
    dum (_iussa_curare(cursus) && !cursus->fractum)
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
        per (; gradus > ZEPHYRUM; gradus--)
        {
            (vacuum)_gradum_agere(cursus, o);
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
    si (   o->electio || (!o->campus && !o->fixus && !o->dux && !o->acta
        && !o->inscribe && !o->occulta))
    {
        _modum_ponere(cursus, MODUS_ELECTIONIS);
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
        " (praesentatio %.2f) maximum %ld\n", cursus->index_campi,
        cursus->ludus.gradus, cursus->quadra, cursus->ludus.vicit,
        cursus->ludus.reliquae,
        (f64)cursus->ludus.fauces.radius,
        vorago_ludus_sigillum(&cursus->ludus),
        quadrorum_census_medium(&cursus->census),
        quadrorum_census_medium_praesentationis(&cursus->census),
        (longus)cursus->census.ms_maximum);
    vorago_tempora_claudere(&cursus->tempora);
    si (cursus->tempora.tabula)
    {
        constitutio_destruere(cursus->tempora.tabula);
    }
    (vacuum)proscaenium_claudere(&cursus->fenestra.pro);
    redde cursus->fractum ? I : ZEPHYRUM;
}

s32
principale (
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
    si (cursus->piscina_campi)
    {
        piscina_destruere(cursus->piscina_campi);
    }
    piscina_destruere(piscina);
    redde exitus;
}
