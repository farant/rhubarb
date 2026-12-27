/* tools/saltator.c - SALTATOR: ludus saltus in plano, oculo laterali
 *
 * Ludus alter machinae Ginger Ale: main et ansam suam habet, ex nucleo
 * solo struitur (ambulatorem, vicum, compagem applicationum non
 * nectit; probat tools/strata.sh).
 *
 * Usus:
 *   bin/saltator [-campus VIA] [-additamentum VIA]... [-magnitudo LxA]
 *                [-sine-rebus] [-res RADIX] [-persona TITULUS]
 *                [-acta VIA] [-inscribe VIA]
 *                [-fixus] [-occulta] [-quadra N] [-capturae A,B,C]
 *                [-basis VIA] [-rogationes 0|1]
 *   bin/saltator -viam VIA       viam ad metam quaerere et inscribere
 *   bin/saltator -rogare VERBA   ludum currentem rogare
 *
 * Claves: sagittae aut A D; spatium, sursum aut W salit; deorsum cum
 * saltu per tabulatum tenue descendit; P aut Esc pausa; R iterum; Q in
 * pausa exit. Moderamen: baculus aut crux, bulla infera, initium.
 *
 * -fixus: quadrum quodque gradus unus est, claves negleguntur, nihil
 * exspectatur: cursus iteratus idem est. Sine -quadra cum actis finit.
 * Exitus: 0 | 1 fractum | 2 usus pravus.
 */

/* <aedilis obiectum="build/fabrica/provenientia/saltator.c"/> */

#include "latina.h"
#include "auscultator.h"
#include "bibliotheca_rerum.h"
#include "captura.h"
#include "chorda.h"
#include "constitutio.h"
#include "constitutio_lectio.h"
#include "delineare_mandata.h"
#include "filum.h"
#include "horologium_ludi.h"
#include "lectiones.h"
#include "piscina.h"
#include "provenientia.h"
#include "rogationes.h"
#include "saltator_acta.h"
#include "saltator_campus.h"
#include "saltator_constitutio.h"
#include "saltator_fenestra.h"
#include "saltator_ludus.h"
#include "saltator_mores.h"
#include "saltator_pictura.h"
#include "saltator_via.h"
#include "statua_glb.h"
#include "xar.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_saltator;

#define CAMPUS_ORDINARIUS     "campi/hortus_primus.stml"
#define PERSONA_ORDINARIA     "rabbit-seamstress"
#define DIRECTORIUM           "build/saltator"
#define ROGATIONUM_VIA        "build/saltator/portus.txt"
#define ADDITAMENTA_MAXIMA    VIII
#define VIAE_MAXIMAE          1024
/* dimidia latitudo mundi visa, pro finibus oculi: constans, ne status
 * ludi a fenestra pendeat (XVI:IX, mores ordinarii) */
#define DIMIDIUM_VISUS        10.0f
#define GRADUS_PER_QUADRUM    V
#define TABULAE_LATITUDO      320u
#define TABULAE_ALTITUDO      180u

nomen structura {
    constans character* campus;
    constans character* additamenta[ADDITAMENTA_MAXIMA];
                   i32  additamentorum;
    constans character* res;
    constans character* persona;
    constans character* acta;
    constans character* inscribe;
    constans character* viam;
    constans character* rogare;
    constans character* capturae;
    constans character* basis;
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;
                   b32  sine_rebus;
                   b32  fixus;
                   b32  occulta;
                   b32  rogationes;
} Optiones;

nomen structura {
             Piscina* piscina;
      SaltatorCampus  campus;
       SaltatorLudus  ludus;
       SaltatorVisus  prior;
       SaltatorMores  mores;
         Constitutio* tabula;
    SaltatorFenestra  fenestra;
     SaltatorPictura* pictura;
        SaltatorActa  acta;
                 b32  acta_dantur;
        SaltatorActa  inscripta;
                 b32  inscribitur;
      HorologiumLudi  tempus;
         PassusFixus  passus;         /* indices capturarum */
             Captura  captura;
          Rogationes  rogationes;
           character  petita[CAPTURA_TITULUS_MAXIMUS];
     TabulaPixelorum* scriptura;
     QuadrorumCensus  census;
                 b32  pausa;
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
        "usage: saltator [-campus FILE] [-additamentum FILE]...\n"
        "                [-magnitudo WxH] [-res DIR] [-persona NAME]\n"
        "                [-sine-rebus] [-acta FILE] [-inscribe FILE]\n"
        "                [-fixus] [-occulta] [-quadra N]\n"
        "                [-capturae A,B,C] [-basis PATH]\n"
        "                [-rogationes 0|1]\n"
        "       saltator -viam FILE\n"
        "       saltator -rogare WORDS\n");
    redde II;
}

/* optio cum valore textuali */
interior b32
_textus_optionis (
               Optiones* o,
     constans character* titulus,
     constans character* valor)
{
                   structura {
        constans character*  titulus;
        constans character** locus;
    } tabula[IX];
    i32 k;

    tabula[ZEPHYRUM].titulus  = "-campus";
    tabula[ZEPHYRUM].locus    = &o->campus;
    tabula[I].titulus         = "-res";
    tabula[I].locus           = &o->res;
    tabula[II].titulus        = "-persona";
    tabula[II].locus          = &o->persona;
    tabula[III].titulus       = "-acta";
    tabula[III].locus         = &o->acta;
    tabula[IV].titulus        = "-inscribe";
    tabula[IV].locus          = &o->inscribe;
    tabula[V].titulus         = "-viam";
    tabula[V].locus           = &o->viam;
    tabula[VI].titulus        = "-rogare";
    tabula[VI].locus          = &o->rogare;
    tabula[VII].titulus       = "-capturae";
    tabula[VII].locus         = &o->capturae;
    tabula[VIII].titulus      = "-basis";
    tabula[VIII].locus        = &o->basis;
    per (k = ZEPHYRUM; k < IX; k++)
    {
        si (strcmp(titulus, tabula[k].titulus) == ZEPHYRUM)
        {
            *tabula[k].locus = valor;
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_numerus_optionis (
               Optiones* o,
     constans character* titulus,
     constans character* valor)
{
    integer latitudo;
    integer altitudo;

    si (strcmp(titulus, "-magnitudo") == ZEPHYRUM)
    {
        si (   sscanf(valor, "%dx%d", &latitudo, &altitudo) != II
            || latitudo < 160 || altitudo < 90
            || latitudo > 7680 || altitudo > 4320)
        {
            redde FALSUM;
        }
        o->latitudo = (i32)latitudo;
        o->altitudo = (i32)altitudo;
        redde VERUM;
    }
    si (strcmp(titulus, "-quadra") == ZEPHYRUM)
    {
        latitudo   = atoi(valor);
        o->quadra  = (i32)latitudo;
        redde latitudo > ZEPHYRUM;
    }
    si (strcmp(titulus, "-rogationes") == ZEPHYRUM)
    {
        o->rogationes = strcmp(valor, "0") != ZEPHYRUM;
        redde VERUM;
    }
    si (   strcmp(titulus, "-additamentum") == ZEPHYRUM
        && o->additamentorum < ADDITAMENTA_MAXIMA)
    {
        o->additamenta[o->additamentorum++] = valor;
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
    o->campus      = CAMPUS_ORDINARIUS;
    o->persona     = PERSONA_ORDINARIA;
    o->basis       = DIRECTORIUM "/quadrum";
    o->latitudo    = 1280u;
    o->altitudo    = 720u;
    o->rogationes  = VERUM;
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
        alioquin si (strcmp(argv[k], "-sine-rebus") == ZEPHYRUM)
        {
            o->sine_rebus = VERUM;
        }
        alioquin si (   k + I < argc
                     && (_textus_optionis(o, argv[k], argv[k + I])
                     || _numerus_optionis(o, argv[k], argv[k + I])))
        {
            k++;
        }
        alioquin
        {
            fprintf(stderr, "saltator: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Initium
 * ================================================== */

/* additamenta lecta ordine suo activantur */
interior b32
_tabulam_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    ConstitutioPlagula  plagulae[ADDITAMENTA_MAXIMA];
      ConstitutioCausa  causa;
                   Xar* vitia;
                   Xar* instituta;
                   b32  bene;
                   i32  k;

    cursus->mores   = saltator_mores_ordinarii();
    cursus->tabula  = constitutio_creare(cursus->piscina);
    si (   !cursus->tabula || !saltator_constitutio_instituere(
        cursus->tabula, &cursus->mores, &causa))
    {
        redde FALSUM;
    }
    si (o->additamentorum == ZEPHYRUM)
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < o->additamentorum; k++)
    {
        plagulae[k].via     = o->additamenta[k];
        plagulae[k].textus  = filum_legere_totum(o->additamenta[k],
            cursus->piscina);
    }
    bene = constitutio_plagulas_instituere(cursus->tabula, plagulae,
        o->additamentorum, cursus->piscina, &vitia, &instituta);
    per (k = ZEPHYRUM; k < xar_numerus(vitia); k++)
    {
        constans chorda* v = (constans chorda*)xar_obtinere(vitia, k);

        fprintf(stderr, "saltator: %.*s\n", (integer)v->mensura,
            (constans character*)v->datum);
    }
    per (k = ZEPHYRUM; bene && k < xar_numerus(instituta); k++)
    {
        constans ConstitutioInstitutum* x = (constans
            ConstitutioInstitutum*)xar_obtinere(instituta, k);

        si (   x->est_additamentum
            && !constitutio_additamentum_hoc_cursu_ponere(
                cursus->tabula, chorda_ut_cstr(x->titulus,
                cursus->piscina), VERUM, &causa))
        {
            fprintf(stderr, "saltator: %s: %s\n", x->via, causa.textus);
            bene = FALSUM;
        }
    }
    (vacuum)constitutio_ligata_scribere(cursus->tabula, VERUM);
    redde bene;
}

interior b32
_campum_legere (
               Cursus* cursus,
    constans Optiones* o)
{
    chorda textus = filum_legere_totum(o->campus, cursus->piscina);

    si (textus.mensura == ZEPHYRUM)
    {
        fprintf(stderr, "saltator: cannot read %s\n", o->campus);
        redde FALSUM;
    }
    si (!saltator_campus_legere(textus, cursus->piscina,
        &cursus->campus))
    {
        fprintf(stderr, "saltator: %s: %s\n", o->campus,
            cursus->campus.causa);
        redde FALSUM;
    }
    redde VERUM;
}

/* NIHIL: bibliotheca rerum deest; ludus formam primam pingit */
interior constans Statua*
_personam_legere (
               Cursus* cursus,
    constans Optiones* o)
{
    BibliothecaRerum bibliotheca;
       StatuaFructus fructus;
           character titulus[CXXVIII];
           character via[BIBLIOTHECA_RERUM_VIA_MAXIMA];

    si (o->sine_rebus || strlen(o->persona) > C)
    {
        redde NIHIL;
    }
    (vacuum)bibliotheca_rerum_aperire(&bibliotheca, o->res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    sprintf(titulus, "statuae/%s.glb", o->persona);
    si (!bibliotheca_rerum_invenire(&bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, titulus, NIHIL, via,
        BIBLIOTHECA_RERUM_VIA_MAXIMA))
    {
        imprimere("saltator: no model %s, drawing a simple figure\n",
            titulus);
        redde NIHIL;
    }
    fructus = statua_glb_legere(filum_legere_totum(via,
        cursus->piscina), cursus->piscina);
    si (!fructus.successus)
    {
        fprintf(stderr, "saltator: %s: %.*s\n", via,
            (integer)fructus.error.mensura,
            (constans character*)fructus.error.datum);
        redde NIHIL;
    }
    redde fructus.statua;
}

interior b32
_acta_legere (
               Cursus* cursus,
    constans Optiones* o)
{
    chorda textus;
       i32 linea;

    si (!o->acta)
    {
        redde VERUM;
    }
    textus = filum_legere_totum(o->acta, cursus->piscina);
    si (   !saltator_acta_creare(&cursus->acta, cursus->piscina)
        || !saltator_acta_legere(&cursus->acta, textus, &linea)
        || cursus->acta.gradus == ZEPHYRUM)
    {
        fprintf(stderr, "saltator: %s: not a readable run\n", o->acta);
        redde FALSUM;
    }
    cursus->acta_dantur = VERUM;
    redde VERUM;
}

/* ab initio campi; acta et inscriptio quoque */
interior vacuum
_incipere (
    Cursus* cursus)
{
    saltator_ludus_incipere(&cursus->ludus, &cursus->campus,
        &cursus->mores);
    saltator_visus_capere(&cursus->ludus, &cursus->prior);
    cursus->acta.lecta         = ZEPHYRUM;
    cursus->acta.peracta       = ZEPHYRUM;
    cursus->inscripta.numerus  = ZEPHYRUM;
    cursus->inscripta.gradus   = ZEPHYRUM;
    cursus->pausa              = FALSUM;
}


/* ==================================================
 * Rogationes
 * ================================================== */

interior vacuum
_respondere_statum (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
           constans Cursus* cursus  = (constans Cursus*)datum;
    constans SaltatorLudus* l       = &cursus->ludus;

    (vacuum)argumentum;
    (vacuum)capacitas;
    sprintf(responsum, "gradus %u x %.3f pes %.3f vx %.3f vy %.3f"
        " in_solo %d nummi %u/%u mortes %u statio %s vicit %d pausa %d"
        " oculus %.3f %.3f sigillum %08x quadrum_medium_ms %.2f\n",
        l->gradus, (f64)saltator_lusor_x(&l->lusor),
        (f64)saltator_lusor_pes(&l->lusor), (f64)l->lusor.vx,
        (f64)l->lusor.vy, l->lusor.in_solo, l->nummi, l->nummorum,
        l->mortes, l->campus->res[l->statio].id, l->vicit,
        cursus->pausa, (f64)l->oculus.x, (f64)l->oculus.y,
        saltator_ludus_sigillum(l),
        quadrorum_census_medium(&cursus->census));
}

interior i32
_rem_describere (
    constans SaltatorLudus* l,
                       i32  index,
                 character* textus)
{
    constans SaltatorRes* res = &l->campus->res[index];
                     f32  x;
                     f32  pes;

    saltator_ludus_rei_locus(l, index, &x, &pes);
    redde (i32)sprintf(textus, "%s %s x %.2f y %.2f latitudo %.2f"
        " altitudo %.2f%s%s\n", res->id,
        saltator_generis_titulus(res->genus), (f64)x, (f64)pes,
        (f64)res->latitudo, (f64)res->altitudo,
        res->periodus > 0.0f ? " movetur" : "",
        l->captae[index] ? " capta" : "");
}

/* "res": omnes quas responsum capit; "res ID": una */
interior vacuum
_respondere_res (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    constans SaltatorLudus* l = &((constans Cursus*)datum)->ludus;
                       i32  n = ZEPHYRUM;
                       i32  k;

    si (argumentum[ZEPHYRUM])
    {
        k = saltator_campus_quaerere(l->campus, argumentum);
        si (k < l->campus->numerus)
        {
            (vacuum)_rem_describere(l, k, responsum);
        }
        alioquin
        {
            sprintf(responsum, "error: no piece %.40s\n", argumentum);
        }
        redde;
    }
    per (k = ZEPHYRUM; k < l->campus->numerus; k++)
    {
        si (n + CC > capacitas)
        {
            sprintf(responsum + n, "... %u more\n",
                l->campus->numerus - k);
            frange;
        }
        n += _rem_describere(l, k, responsum + n);
    }
}

interior vacuum
_respondere_imaginem (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    Cursus* cursus = (Cursus*)datum;

    (vacuum)capacitas;
    si (!captura_titulus_valet(argumentum))
    {
        sprintf(responsum, "error: a file name ending in .png,"
            " without a path\n");
        redde;
    }
    strcpy(cursus->petita, argumentum);
    sprintf(responsum, "%s/%s\n", DIRECTORIUM, argumentum);
}

interior vacuum
_respondere_pausam (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    Cursus* cursus = (Cursus*)datum;

    (vacuum)argumentum;
    (vacuum)capacitas;
    cursus->pausa = !cursus->pausa;
    sprintf(responsum, "pausa %d\n", cursus->pausa);
}

hic_manens constans RogatioVerbum VERBA[] = {
    { "status", FALSUM, "status", _respondere_statum },
    { "res", VERUM, "res ID", _respondere_res },
    { "res", FALSUM, "res", _respondere_res },
    { "imago", VERUM, "imago NOMEN.png", _respondere_imaginem },
    { "pausa", FALSUM, "pausa", _respondere_pausam }
};

interior vacuum
_portum_aperire (
    Cursus* cursus)
{
    RogationesForma forma;
                s32 alter;

    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.verba     = VERBA;
    forma.verborum  = (i32)(magnitudo(VERBA)
        / magnitudo(VERBA[ZEPHYRUM]));
    forma.tabula  = cursus->tabula;
    forma.datum   = cursus;
    alter = rogationes_aperire(&cursus->rogationes, &forma,
        ROGATIONUM_VIA);
    si (alter != ZEPHYRUM)
    {
        imprimere("saltator: another saltator (process %d) already"
            " answers -rogare\n", (integer)alter);
    }
}


/* ==================================================
 * Quadrum
 * ================================================== */

interior b32
_capere (
                vacuum* ctx,
    constans character* via)
{
    Cursus* cursus = (Cursus*)ctx;

    redde captura_quadrum_scribere(&cursus->captura,
        cursus->fenestra.pictrix, cursus->piscina, via);
}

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
_scripturam_pingere (
    Cursus* cursus)
{
    constans SaltatorLudus* l     = &cursus->ludus;
            PiscinaNotatio  nota  = piscina_notare(cursus->piscina);
                 character  textus[C];

    tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
    sprintf(textus, "Coins %u/%u   Falls %u   Time %u.%u", l->nummi,
        l->nummorum, l->mortes, l->gradus / LX, l->gradus % LX / VI);
    _scribere(cursus, V, FALSUM, textus);
    si (l->vicit)
    {
        _scribere(cursus, LX, VERUM, "You made it!  R plays again");
    }
    alioquin si (cursus->pausa)
    {
        _scribere(cursus, LX, VERUM, "Paused");
        _scribere(cursus, LXXV, VERUM,
            "P goes on   R starts again   Q quits");
    }
    alioquin si (l->gradus < CCC && !cursus->acta_dantur)
    {
        _scribere(cursus, LX, VERUM,
            "Arrows or A D to run, Space to jump");
    }
    (vacuum)pictrix_tabulam_pingere(cursus->fenestra.pictrix,
        cursus->scriptura, VERUM);
    piscina_reficere(cursus->piscina, nota);
}

interior vacuum
_capturas_curare (
    Cursus* cursus)
{
    character via[CC];

    si (captura_indicis_curare(&cursus->captura, &cursus->passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    si (cursus->petita[ZEPHYRUM])
    {
        sprintf(via, "%s/%s", DIRECTORIUM, cursus->petita);
        si (!_capere(cursus, via))
        {
            fprintf(stderr, "saltator: cannot write %s\n", via);
        }
        cursus->petita[ZEPHYRUM] = '\0';
    }
}

/* @pars: ubi inter gradum priorem et praesentem */
interior vacuum
_pingere (
    Cursus* cursus,
       f32  pars)
{
                f64 initium = (f64)fenestra_tempus_ms();
                f64 praesentatio;
                i32 latitudo;
                i32 altitudo;

    si (!pictrix_quadrum_incipere(cursus->fenestra.pictrix,
        RGB(CXXX, CLXX, CCX)))
    {
        redde;       /* fenestra minuta */
    }
    pictrix_magnitudo(cursus->fenestra.pictrix, &latitudo, &altitudo);
    si (!saltator_pictura_pingere(cursus->pictura,
        cursus->fenestra.index, cursus->fenestra.sp, &cursus->ludus,
        &cursus->prior, pars, latitudo, altitudo, NIHIL))
    {
        cursus->fractum = VERUM;
    }
    _scripturam_pingere(cursus);
    _capturas_curare(cursus);
    praesentatio = (f64)fenestra_tempus_ms();
    (vacuum)pictrix_praesentare(cursus->fenestra.pictrix);
    quadrorum_census_addere(&cursus->census,
        fenestra_tempus_ms() - (s64)initium,
        fenestra_tempus_ms() - (s64)praesentatio);
}

/* gradus unus; FALSUM si acta finita sunt */
interior b32
_gradum_agere (
    Cursus* cursus)
{
    SaltatorVoluntas v;
                 b32 dantur = VERUM;

    memset(&v, ZEPHYRUM, magnitudo(v));
    si (cursus->acta_dantur)
    {
        dantur = saltator_acta_proxima(&cursus->acta, &v);
    }
    alioquin
    {
        v.x = saltator_acta_directio(
            saltator_fenestra_directio(&cursus->fenestra));
        v.saltus = saltator_fenestra_ictum(&cursus->fenestra,
            SALTATOR_ACTIO_SALTUS)
            || saltator_fenestra_tenet(&cursus->fenestra,
                SALTATOR_ACTIO_SALTUS);
        v.deorsum = saltator_fenestra_tenet(&cursus->fenestra,
            SALTATOR_ACTIO_DEORSUM);
    }
    si (!dantur)
    {
        redde FALSUM;
    }
    si (   cursus->inscribitur && !saltator_acta_addere(
        &cursus->inscripta, &v))
    {
        fprintf(stderr, "saltator: recording is full\n");
        cursus->inscribitur = FALSUM;
    }
    si (constitutio_ligata_scribere(cursus->tabula, FALSUM)
        > ZEPHYRUM)
    {
        cursus->ludus.mores = cursus->mores;
    }
    saltator_visus_capere(&cursus->ludus, &cursus->prior);
    (vacuum)saltator_ludus_gradi(&cursus->ludus, &v, DIMIDIUM_VISUS);
    redde VERUM;
}

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
    SaltatorFenestra* f = &cursus->fenestra;

    si (!saltator_fenestra_curare(f))
    {
        redde FALSUM;
    }
    si (f->focus_amissus)
    {
        f->focus_amissus  = FALSUM;
        cursus->pausa     = cursus->pausa || (f->initus
            && !cursus->ludus.vicit);
    }
    si (saltator_fenestra_ictum(f, SALTATOR_ACTIO_PAUSA))
    {
        cursus->pausa = !cursus->pausa;
    }
    si (saltator_fenestra_ictum(f, SALTATOR_ACTIO_ITERUM))
    {
        _incipere(cursus);
    }
    si (   saltator_fenestra_ictum(f, SALTATOR_ACTIO_EXI)
        && cursus->pausa)
    {
        redde FALSUM;
    }
    si (cursus->pausa)
    {
        /* saltus in pausa pressus post eam non valet */
        (vacuum)saltator_fenestra_ictum(f, SALTATOR_ACTIO_SALTUS);
    }
    redde VERUM;
}

/* quadrum quodque gradus unus; nihil exspectatur */
interior vacuum
_ansa_fixa (
               Cursus* cursus,
    constans Optiones* o)
{
    dum (_iussa_curare(cursus) && !cursus->fractum)
    {
        si (!_gradum_agere(cursus))
        {
            frange;
        }
        (vacuum)passus_fixus_promovere(&cursus->passus);
        _pingere(cursus, 1.0f);
        cursus->quadra++;
        si (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
        {
            frange;
        }
    }
}

/* tempus verum: LX gradus per secundam, pictura quot schirmus vult.
 * RELIQUUM in LX-agesimis millesimae: 1000 gradum faciunt, ergo sine
 * errore */
interior vacuum
_ansa_vera (
               Cursus* cursus,
    constans Optiones* o)
{
    s64 reliquum = ZEPHYRUM;
    s64 ms;
    i32 gradus;

    horologium_ludi_initiare(&cursus->tempus, NIHIL, IV, NIHIL);
    horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
    dum (_iussa_curare(cursus) && !cursus->fractum)
    {
        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            fenestra_expectare_eventus(cursus->fenestra.fenestra,
                (Mora)horologium_ludi_mora(&cursus->tempus));
            perge;
        }
        reliquum = cursus->pausa ? ZEPHYRUM
            : reliquum + ms * SALTATOR_GRADUS_PER_SECUNDAM;
        per (gradus = ZEPHYRUM; reliquum >= 1000
            && gradus < GRADUS_PER_QUADRUM; gradus++)
        {
            (vacuum)_gradum_agere(cursus);
            reliquum -= 1000;
        }
        /* machina tarda aut fenestra tracta: tempus amissum non
         * recuperatur */
        reliquum = reliquum >= 1000 ? ZEPHYRUM : reliquum;
        _pingere(cursus, cursus->pausa ? 1.0f
            : (f32)reliquum / 1000.0f);
        rogationes_curare(&cursus->rogationes);
        cursus->quadra++;
        si (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
        {
            frange;
        }
    }
}


/* ==================================================
 * Principale
 * ================================================== */

interior integer
_viam_quaerere (
               Cursus* cursus,
    constans Optiones* o)
{
    i32 visi;

    si (   !saltator_acta_creare(&cursus->acta, cursus->piscina)
        || !saltator_via_quaerere(&cursus->campus, &cursus->mores,
            cursus->piscina, &cursus->acta, &visi))
    {
        fprintf(stderr, "saltator: no way to the goal found\n");
        redde I;
    }
    si (!filum_scribere(o->viam, saltator_acta_scribere(&cursus->acta,
        cursus->piscina)))
    {
        fprintf(stderr, "saltator: cannot write %s\n", o->viam);
        redde I;
    }
    imprimere("saltator: the goal can be reached in %u.%u s (%u states"
        " tried): %s\n", cursus->acta.gradus / LX,
        cursus->acta.gradus % LX / VI, visi, o->viam);
    redde ZEPHYRUM;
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
    cursus->captura.basis = o->basis;
    si (   !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !saltator_fenestra_aperire(&cursus->fenestra,
            cursus->piscina, "Saltator", o->latitudo, o->altitudo,
            o->occulta, !o->fixus))
    {
        fprintf(stderr, "saltator: cannot open a window with the"
            " graphics card\n");
        redde I;
    }
    cursus->pictura = saltator_pictura_creare(cursus->piscina,
        &cursus->campus, _personam_legere(cursus, o));
    cursus->scriptura = tabula_pixelorum_creare_nuda(cursus->piscina,
        TABULAE_LATITUDO, TABULAE_ALTITUDO);
    cursus->inscribitur = o->inscribe && saltator_acta_creare(
        &cursus->inscripta, cursus->piscina);
    si (!cursus->pictura || !cursus->scriptura)
    {
        saltator_fenestra_claudere(&cursus->fenestra);
        redde I;
    }
    _incipere(cursus);
    si (o->fixus)
    {
        _ansa_fixa(cursus, o);
    }
    alioquin
    {
        si (o->rogationes)
        {
            _portum_aperire(cursus);
        }
        _ansa_vera(cursus, o);
        rogationes_claudere(&cursus->rogationes);
    }
    si (   o->inscribe && !filum_scribere(o->inscribe,
        saltator_acta_scribere(&cursus->inscripta, cursus->piscina)))
    {
        fprintf(stderr, "saltator: cannot write %s\n", o->inscribe);
        cursus->fractum = VERUM;
    }
    imprimere("saltator: finis: gradus %u quadra %u vicit %d nummi"
        " %u/%u mortes %u sigillum %08x quadrum_medium_ms %.2f"
        " (praesentatio %.2f) maximum %ld\n", cursus->ludus.gradus,
        cursus->quadra, cursus->ludus.vicit, cursus->ludus.nummi,
        cursus->ludus.nummorum, cursus->ludus.mortes,
        saltator_ludus_sigillum(&cursus->ludus),
        quadrorum_census_medium(&cursus->census),
        quadrorum_census_medium_praesentationis(&cursus->census),
        (longus)cursus->census.ms_maximum);
    saltator_fenestra_claudere(&cursus->fenestra);
    redde cursus->fractum ? I : ZEPHYRUM;
}

s32
principale (
      integer   argc,
    character** argv)
{
    hic_manens character  responsum[ROGATIONES_RESPONSUM * II];
                Optiones  o;
                 Piscina* piscina;
                  Cursus* cursus;
                 integer  exitus = I;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_saltator))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    si (o.rogare)
    {
        si (auscultator_rogare(ROGATIONUM_VIA, o.rogare, responsum,
            ROGATIONES_RESPONSUM * II) < ZEPHYRUM)
        {
            fprintf(stderr, "saltator: no running saltator answers\n");
            redde I;
        }
        imprimere("%s", responsum);
        redde ZEPHYRUM;
    }
    piscina  = piscina_generare_dynamicum("saltator", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina = piscina;
    si (   _tabulam_parare(cursus, &o) && _campum_legere(cursus, &o)
        && _acta_legere(cursus, &o))
    {
        exitus = o.viam ? _viam_quaerere(cursus, &o)
            : _ludere(cursus, &o);
    }
    si (cursus->tabula)
    {
        constitutio_destruere(cursus->tabula);
    }
    piscina_destruere(piscina);
    redde exitus;
}
