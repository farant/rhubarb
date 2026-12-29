/* tools/vorago.c - VORAGO: foramen in prato omnia devorat
 *
 * Ludus machinae Ginger Ale: saxa, trunci, pali in foramen cadunt, et
 * foramen crescit. Vinci non potest; finis est cum nihil restat.
 *
 * Usus:
 *   bin/vorago [-magnitudo LxA] [-dux] [-acta VIA] [-inscribe VIA]
 *              [-fixus] [-occulta] [-quadra N] [-capturae A,B,C]
 *              [-basis VIA] [-campus TITULUS|VIA]
 *   bin/vorago -mensura [-campus TITULUS|VIA]
 *                            ludus totus per ducem, sine fenestra:
 *                            tempora graduum
 *
 * Claves: sagittae aut W A S D foramen ducunt; P aut Esc pausa; R
 * iterum; Q in pausa exit; spatium quod ultimum devoratum est sursum
 * iacit (si campus iactum habet), post finem iterum incipit.
 * Moderamen: baculus aut crux, initium, selectio, bulla infera.
 *
 * -campus: unus ex infixis (vorago_campi.h), aut plagula campi in
 * disco (campi/vorago/pratum.stml) dum scribitur. Absens: primus.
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
#include "delineare.h"
#include "delineare_mandata.h"
#include "fenestra.h"
#include "filum.h"
#include "horologium_ludi.h"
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
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_vorago;

#define DIRECTORIUM         "build/vorago"
#define GRADUS_PER_QUADRUM  V
#define TABULAE_LATITUDO    320u
#define TABULAE_ALTITUDO    180u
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
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;
                   b32  dux;
                   b32  fixus;
                   b32  occulta;
                   b32  mensura;
} Optiones;

nomen structura {
            Piscina* piscina;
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
                b32  pausa;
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
    cursus->pausa              = FALSUM;
    cursus->iacit              = FALSUM;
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

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
    VoragoFenestra* f = &cursus->fenestra;
          Ligamina* l = &f->ligamina;
               b32  eligitur;

    si (!vorago_fenestra_curare(f))
    {
        redde FALSUM;
    }
    si (f->focus_amissus)
    {
        f->focus_amissus  = FALSUM;
        cursus->pausa     = cursus->pausa || (f->initus
            && !cursus->ludus.vicit);
    }
    si (ligamina_ictum(l, VORAGO_ACTIO_PAUSA))
    {
        cursus->pausa = !cursus->pausa;
    }
    eligitur = ligamina_ictum(l, VORAGO_ACTIO_ELIGE);
    si (eligitur && !cursus->ludus.vicit && !cursus->pausa)
    {
        cursus->iacit = VERUM;
    }
    si (   ligamina_ictum(l, VORAGO_ACTIO_ITERUM)
        || (eligitur && cursus->ludus.vicit))
    {
        _incipere(cursus);
    }
    redde !(ligamina_ictum(l, VORAGO_ACTIO_EXI)
        && (cursus->pausa || cursus->ludus.vicit));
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
_scripturam_pingere (
               Cursus* cursus,
    constans Optiones* o,
                  f32  pars)
{
    constans VoragoLudus* l        = &cursus->ludus;
          PiscinaNotatio  nota     = piscina_notare(cursus->piscina);
                     i32  decimae  = l->gradus_ludi / VI;
               character  textus[CXXVIII];

    tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
    _sagittam_pingere(cursus, pars);
    sprintf(textus, "Left %u   Time %u:%02u.%u", l->reliquae,
        decimae / DC, decimae % DC / X, decimae % X);
    _scribere(cursus, V, FALSUM, textus);
    si (l->vicit)
    {
        sprintf(textus, "%s is empty!  %u:%02u.%u",
            cursus->campus.titulus, decimae / DC, decimae % DC / X,
            decimae % X);
        _scribere(cursus, XXXVI, VERUM, textus);
        _scribere(cursus, L, VERUM,
            "Space plays again   Q quits");
    }
    alioquin si (cursus->pausa)
    {
        _scribere(cursus, LX, VERUM, "Paused");
        _scribere(cursus, LXXV, VERUM,
            "P goes on   R starts again   Q quits");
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
        si (!_gradum_agere(cursus, o))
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
        si (cursus->pausa)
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
        _pingere(cursus, o, cursus->pausa ? 1.0f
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

/* infixus, aut plagula in disco; causa scribitur */
interior b32
_campum_legere (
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
    si (!vorago_campus_legere(textus, &cursus->campus, cursus->piscina))
    {
        fprintf(stderr, "vorago: %s: %s\n", o->campus ? o->campus
            : vorago_campi_titulus(ZEPHYRUM), cursus->campus.causa);
        redde FALSUM;
    }
    redde VERUM;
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
    cursus->pictura = vorago_pictura_creare(cursus->piscina,
        &cursus->campus);
    cursus->scriptura = tabula_pixelorum_creare_nuda(cursus->piscina,
        TABULAE_LATITUDO, TABULAE_ALTITUDO);
    cursus->stilus = delineare_creare_contextum(cursus->piscina,
        cursus->scriptura);
    cursus->inscribitur = o->inscribe && vorago_acta_creare(
        &cursus->inscripta, cursus->piscina);
    si (!cursus->pictura || !cursus->scriptura || !cursus->stilus)
    {
        (vacuum)proscaenium_claudere(&cursus->fenestra.pro);
        redde I;
    }
    _incipere(cursus);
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
    imprimere("vorago: finis: gradus %u quadra %u vicit %d reliquae %u"
        " radius %.2f sigillum %08x quadrum_medium_ms %.2f"
        " (praesentatio %.2f) maximum %ld\n", cursus->ludus.gradus,
        cursus->quadra, cursus->ludus.vicit, cursus->ludus.reliquae,
        (f64)cursus->ludus.fauces.radius,
        vorago_ludus_sigillum(&cursus->ludus),
        quadrorum_census_medium(&cursus->census),
        quadrorum_census_medium_praesentationis(&cursus->census),
        (longus)cursus->census.ms_maximum);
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
    si (   _campum_legere(cursus, &o) && vorago_ludus_creare(
        &cursus->ludus, &cursus->campus, NIHIL, piscina))
    {
        exitus = o.mensura ? _metiri(cursus) : _ludere(cursus, &o);
    }
    alioquin
    {
        fprintf(stderr, "vorago: the level could not be built\n");
    }
    piscina_destruere(piscina);
    redde exitus;
}
