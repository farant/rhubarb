/* tools/mercator_loquens.c - bin/mercator_loquens: mercator Iaponice
 * loquitur, et verba inventa glossam habent
 *
 * Demonstratio bibliothecae textus in ludo (loquela.h, dictum.h):
 * castra, meles mercator, bulla super caput eius. Clavis F verbum
 * proximum lineae "invenit"; nihil lineae movetur, glossa infra
 * apparet. Ludus verborum colligendorum HIC NON EST: tantum videtur
 * quomodo colloquium legatur.
 *
 * Bulla in tabula magnitudinis schirmi pingitur cum mutatur, et
 * lamina (lamina.h) partem eius ad machinam TUM SOLUM mittit: pictrix
 * nihil de textu scit.
 *
 * Usus: bin/mercator_loquens (-usus). Claves in fenestra scriptae sunt.
 */

/* <aedilis obiectum="build/fabrica/provenientia/mercator_loquens.c"/> */

#include "latina.h"
#include "lamina.h"
#include "bibliotheca_rerum.h"
#include "captura.h"
#include "chorda.h"
#include "delineare_mandata.h"
#include "fenestra_tempus.h"
#include "dicta_tabula.h"
#include "filum.h"
#include "forma_locanda.h"
#include "genitor_tentorium.h"
#include "horologium_ludi.h"
#include "lectiones.h"
#include "ligamina.h"
#include "loquela.h"
#include "mercator_pictura.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_glb.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_mercator_loquens;

#define DIRECTORIUM        "build/mercator_loquens"
#define SEDES_TEXTUUM      "probationes/fixa/dictum"
#define COLLECTIO          "assets__harena"
#define PICTIONES_MAXIMAE  4096u
#define LOCATAE_MAXIMAE    LXIV
#define HOROLOGIUM_TABULAE ZEPHYRUM   /* machinae: bulla */
#define MORA_MINIMA        I          /* ms inter quadra */
#define MORA_NOTABILIS     XX         /* ms: quadrum schirmi omissum */
#define PI                 3.14159265f

/* scaena: mercator in medio, focus a dextra, tentorium post eum */
#define OCULUS_X           0.5f
#define OCULUS_Y           2.1f
#define OCULUS_Z           6.6f
#define OCULI_INCLINATIO   3.0f
#define OCULI_CAMPUS       40.0f
#define CAPUT_Y            1.88f
#define SOLI_RADIUS        46.0f
#define SOLI_PARTES        XXXVI
#define SOLI_ANULI         XII

nomen enumeratio {
    ACTIO_PERGE = ZEPHYRUM,
    ACTIO_RETRO,
    ACTIO_INVENI,
    ACTIO_DISCE,
    ACTIO_LECTIONES,
    ACTIO_OBLIVISCERE,
    ACTIO_EXI,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_PERGE, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_PERGE, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_PERGE, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_RETRO, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_RETRO, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA },
    { ACTIO_INVENI, LIGAMEN_RUNA, 'f' },
    { ACTIO_INVENI, LIGAMEN_BULLA, MODERAMEN_BULLA_SINISTRA },
    { ACTIO_DISCE, LIGAMEN_RUNA, 'k' },
    { ACTIO_DISCE, LIGAMEN_BULLA, MODERAMEN_BULLA_UMERUS_DEXTER },
    { ACTIO_LECTIONES, LIGAMEN_RUNA, 'g' },
    { ACTIO_OBLIVISCERE, LIGAMEN_RUNA, 'r' },
    { ACTIO_OBLIVISCERE, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { ACTIO_EXI, LIGAMEN_RUNA, 'q' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

nomen structura {
    constans character* res;
    constans character* capturae;
    constans character* basis;
    constans character* nota;          /* id,id,... aut "all" */
    constans character* kana;          /* litterae aut "all" */
                   i32  linea;         /* ab I */
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;        /* 0: sine fine */
                   b32  occulta;
                   b32  fixus;
                   b32  mensura;
                   b32  lectiones;     /* soni et super lectiones */
} Optiones;

/* partes quadri, ad -mensura */
nomen enumeratio {
    PARS_SCAENA = ZEPHYRUM,       /* positura, statuae, mandata */
    PARS_LITTERAE,                /* dispositio et pictura bullae */
    PARS_TABULA,                  /* bulla ad machinam missa */
    PARS_PRAESENTATIO,
    PARTES
} Pars;

nomen structura {
    s64 partes[PARTES];           /* ms, summae */
    s64 nota;                     /* horologium partis currentis */
    s64 quadrum_prius;
    s64 intervalla;               /* ms inter quadra, summa */
    s64 maximum;
    i32 numerus;
    i32 tarda;                    /* ultra MORAM_NOTABILEM */
    i32 bullae_pictae;
    i32 passus_motus;             /* quadra quibus tempus motus
                                   * mutatum est */
    f32 mundi;
    f64 machinae;                 /* ms, statuae */
    f64 machinae_tabulae;
} Mensurae;

nomen structura {
            Piscina* piscina;
            Piscina* quadri;
            Piscina* tabulae;          /* cum schirmus mutatur */
        Proscaenium  pro;
           Ligamina  ligamina;
     HorologiumLudi  tempus;
            Captura  captura;
        DictaTabula  dicta;
            Loquela  loquela;
          KanaScita  kana;             /* signa quae lusor didicit */
    TabulaPixelorum* schirmus;
             Lamina  bulla;
             Lamina  claves;
       FormaLocanda  solum;
       FormaLocanda  tentorium;
    MercatorPictura  mercator;
                i32  linea;
                i32  quadra;
                b32  componenda;       /* linea aut verba mutata */
                b32  fractum;
           Mensurae  mensurae;
} Cursus;


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: mercator_loquens [-linea N] [-nota ID,ID|all]\n"
        "                [-kana LETTERS|all] [-lectiones]\n"
        "                [-res DIR] [-magnitudo WxH] [-occulta]\n"
        "                [-fixus] [-quadra N] [-capturae A,B]\n"
        "                [-basis PATH] [-mensura]\n"
        "The merchant speaks Japanese; found words get English\n"
        "below them, and learned kana get their sound above.\n"
        "-nota and -kana start with some already known.\n"
        "-lectiones puts sounds over the small readings too.\n"
        "-fixus gives the same frames twice. -mensura prints\n"
        "where the time of a frame went.\n");
    redde II;
}

interior b32
_numerum_legere (
    constans character* valor,
                   i32* locus)
{
    *locus = (i32)atoi(valor);
    redde *locus > ZEPHYRUM && *locus < 1000000u;
}

interior b32
_optionem_legere (
              Optiones* o,
    constans character* titulus,
    constans character* valor)
{
    structura {
        constans character*  titulus;
        constans character** locus;
    } textus[V];
    integer latitudo;
    integer altitudo;
        i32 k;

    textus[ZEPHYRUM].titulus  = "-res";
    textus[ZEPHYRUM].locus    = &o->res;
    textus[I].titulus         = "-nota";
    textus[I].locus           = &o->nota;
    textus[II].titulus        = "-capturae";
    textus[II].locus          = &o->capturae;
    textus[III].titulus       = "-basis";
    textus[III].locus         = &o->basis;
    textus[IV].titulus        = "-kana";
    textus[IV].locus          = &o->kana;
    per (k = ZEPHYRUM; k < V; k++)
    {
        si (strcmp(titulus, textus[k].titulus) == ZEPHYRUM)
        {
            *textus[k].locus = valor;
            redde VERUM;
        }
    }
    si (strcmp(titulus, "-quadra") == ZEPHYRUM)
    {
        redde _numerum_legere(valor, &o->quadra);
    }
    si (strcmp(titulus, "-linea") == ZEPHYRUM)
    {
        redde _numerum_legere(valor, &o->linea);
    }
    si (   strcmp(titulus, "-magnitudo") == ZEPHYRUM
        && sscanf(valor, "%dx%d", &latitudo, &altitudo) == II
        && latitudo >= 320 && altitudo >= 180 && latitudo <= 7680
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
    o->linea     = I;
    o->latitudo  = 1280u;
    o->altitudo  = 720u;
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
        alioquin si (strcmp(argv[k], "-lectiones") == ZEPHYRUM)
        {
            o->lectiones = VERUM;
        }
        alioquin si (strcmp(argv[k], "-mensura") == ZEPHYRUM)
        {
            o->mensura = VERUM;
        }
        alioquin si (   k + I < argc
                     && _optionem_legere(o, argv[k], argv[k + I]))
        {
            k++;
        }
        alioquin
        {
            fprintf(stderr, "mercator_loquens: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Dicta
 * ================================================== */

/* "corvus,antrum" aut "all". FALSUM: verbum ignotum */
interior b32
_nota_legere (
                Cursus* cursus,
    constans character* nota)
{
    DictaTabula* t = &cursus->dicta;
         chorda  id;
            i32  k;

    si (strcmp(nota, "all") == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < t->verborum; k++)
        {
            t->verba[k].inventum = VERUM;
        }
        redde VERUM;
    }
    dum (*nota)
    {
        constans character* finis = strchr(nota, ',');
                       s32  verbum;

        id          = chorda_ex_literis(nota, cursus->piscina);
        id.mensura  = finis ? (i32)(finis - nota) : id.mensura;
        verbum      = dicta_verbum_invenire(t, id);
        si (verbum < ZEPHYRUM)
        {
            fprintf(stderr, "mercator_loquens: no word %.*s in"
                " " SEDES_TEXTUUM "/verba.tsv\n", (integer)id.mensura,
                (constans character*)id.datum);
            redde FALSUM;
        }
        t->verba[verbum].inventum = VERUM;
        si (!finis)
        {
            frange;
        }
        nota = finis + I;
    }
    redde VERUM;
}

/* signum discere. Puncta et circulus in utraque scriptura eadem
 * notae sunt: semel discuntur */
interior vacuum
_signum_discere (
    Cursus* cursus,
       i32  signum)
{
    i32 intra = signum % KANA_PER_SCRIPTURAM;

    kana_discere(&cursus->kana, signum);
    si (intra == KANA_PUNCTA || intra == KANA_CIRCULUS)
    {
        kana_discere(&cursus->kana, kana_signum_alterum(signum));
    }
}

interior vacuum
_kana_legere (
                Cursus* cursus,
    constans character* litterae)
{
        chorda t     = chorda_ex_literis(litterae, cursus->piscina);
    KanaUnitas u;
           i32 locus = ZEPHYRUM;
           i32 k;

    si (strcmp(litterae, "all") == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < KANA_SIGNA; k++)
        {
            kana_discere(&cursus->kana, k);
        }
        redde;
    }
    dum (kana_unitas(t, locus, NIHIL, &u))
    {
        per (k = ZEPHYRUM; k < u.signorum; k++)
        {
            _signum_discere(cursus, u.signa[k]);
        }
        locus += u.mensura;
    }
}

interior b32
_dicta_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    Piscina* p = cursus->piscina;
        i32  mala;

    si (   !dicta_tabulam_legere(&cursus->dicta,
            filum_legere_totum(SEDES_TEXTUUM "/verba.tsv", p),
            filum_legere_totum(SEDES_TEXTUUM "/dicta.tsv", p), &mala, p)
        || cursus->dicta.linearum == ZEPHYRUM
        || !loquela_initiare(&cursus->loquela, filum_legere_totum(
            SEDES_TEXTUUM "/iaponica.otf", p), p))
    {
        fprintf(stderr, "mercator_loquens: cannot read "
            SEDES_TEXTUUM " (run from the repository root)\n");
        redde FALSUM;
    }
    cursus->linea       = (o->linea - I) % cursus->dicta.linearum;
    cursus->componenda  = VERUM;
    cursus->loquela.kana            = &cursus->kana;
    cursus->loquela.soni_lectionis  = o->lectiones;
    si (o->kana)
    {
        _kana_legere(cursus, o->kana);
    }
    redde !o->nota || _nota_legere(cursus, o->nota);
}

/* verbum primum lineae nondum inventum */
interior vacuum
_verbum_invenire (
    Cursus* cursus)
{
    constans Dictum* d = &cursus->loquela.dictum;
                i32  k;

    per (k = ZEPHYRUM; cursus->loquela.patet && k < d->locorum; k++)
    {
        s32 verbum = d->loci[k].verbum;

        si (   verbum >= ZEPHYRUM
            && !cursus->dicta.verba[verbum].inventum)
        {
            cursus->dicta.verba[verbum].inventum  = VERUM;
            cursus->componenda                    = VERUM;
            redde;
        }
    }
}


/* signum primum lineae nondum doctum */
interior vacuum
_signum_invenire (
    Cursus* cursus)
{
    constans Dictum* d = &cursus->loquela.dictum;
                i32  k;

    per (k = ZEPHYRUM; cursus->loquela.patet && k < d->sonorum; k++)
    {
        si (d->soni[k].ignotum >= ZEPHYRUM)
        {
            _signum_discere(cursus, (i32)d->soni[k].ignotum);
            cursus->componenda = VERUM;
            redde;
        }
    }
}


/* ==================================================
 * Mensurae
 * ================================================== */

/* Horologium ms integras dat: summae per multa quadra tamen rectae
 * sunt, quadrum unum non est */
interior vacuum
_partem_notare (
    Cursus* cursus,
       i32  pars)
{
    s64 nunc = fenestra_tempus_ms();

    cursus->mensurae.partes[pars]  += nunc - cursus->mensurae.nota;
    cursus->mensurae.nota          = nunc;
}

interior vacuum
_quadrum_notare (
    Cursus* cursus,
       f32  mundi)
{
    Mensurae* m         = &cursus->mensurae;
         s64  intervallum;

    m->nota = fenestra_tempus_ms();
    si (m->quadrum_prius > ZEPHYRUM)
    {
        intervallum     = m->nota - m->quadrum_prius;
        m->intervalla  += intervallum;
        m->maximum      = intervallum > m->maximum ? intervallum
            : m->maximum;
        m->tarda        += intervallum > MORA_NOTABILIS ? I : ZEPHYRUM;
        m->passus_motus += mundi != m->mundi ? I : ZEPHYRUM;
        m->numerus++;
    }
    m->quadrum_prius  = m->nota;
    m->mundi          = mundi;
}

interior vacuum
_mensuras_scribere (
    constans Cursus* cursus)
{
    constans Mensurae* m      = &cursus->mensurae;
                  f64  n      = m->numerus > ZEPHYRUM
        ? (f64)m->numerus : 1.0;
                  i32  latitudo;
                  i32  altitudo;

    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    imprimere("mensura: %ux%u, %u frames\n"
        "  frame to frame: %.2f ms, longest %d, over %d ms: %u\n"
        "  animation moved in %u of them\n"
        "  processor, ms per frame: scene %.2f, letters %.2f"
        " (drawn %u times), bubble upload %.2f, present %.2f\n"
        "  graphics card, ms per frame: scene %.2f, bubble %.2f\n",
        latitudo, altitudo, m->numerus, (f64)m->intervalla / n,
        (integer)m->maximum, (integer)MORA_NOTABILIS, m->tarda,
        m->passus_motus, (f64)m->partes[PARS_SCAENA] / n,
        (f64)m->partes[PARS_LITTERAE] / n, m->bullae_pictae,
        (f64)m->partes[PARS_TABULA] / n,
        (f64)m->partes[PARS_PRAESENTATIO] / n, m->machinae / n,
        m->machinae_tabulae / n);
}

/* horologia machinae aliquot quadra post veniunt: summa tamen recta */
interior vacuum
_machinam_notare (
    Cursus* cursus)
{
    PictrixOrdo* ordo = statua_pictrix_ordo(cursus->pro.sp);
            f64  ms   = pictrix_horologium_ms(cursus->pro.pictrix,
                HOROLOGIUM_TABULAE);
            i32  k;

    cursus->mensurae.machinae_tabulae += ms > 0.0 ? ms : 0.0;
    per (k = ZEPHYRUM; ordo && k < PICTRIX_ORDO_TRANSITUS_MAXIMI; k++)
    {
        ms                         = pictrix_ordo_transitus_ms(ordo, k);
        cursus->mensurae.machinae  += ms > 0.0 ? ms : 0.0;
    }
}


/* ==================================================
 * Scaena
 * ================================================== */

interior StereometriaVector
_soli_punctum (
    i32 anulus,
    i32 pars)
{
    f32 u      = (f32)anulus / (f32)SOLI_ANULI;
    f64 gyrus  = (f64)(pars % SOLI_PARTES) * 2.0 * 3.14159265358979
        / (f64)SOLI_PARTES;
    f32 radius = SOLI_RADIUS * u * u;

    redde stereometria_vector(radius * (f32)cos(gyrus), 0.0f,
        radius * (f32)sin(gyrus));
}

interior b32
_solum_struere (
    Cursus* cursus)
{
        StatuaStructor* s     = statua_structor_creare(cursus->piscina);
    StereometriaVector  infra = stereometria_vector(0.0f, -1000.0f,
        0.0f);
                   s32  herbae[II];
                   i32  a;
                   i32  k;

    herbae[ZEPHYRUM]  = statua_structor_materia(s, 92.0f, 132.0f, 62.0f,
        FALSUM);
    herbae[I]         = statua_structor_materia(s, 84.0f, 122.0f, 58.0f,
        FALSUM);
    per (a = ZEPHYRUM; a < SOLI_ANULI; a++)
    {
        per (k = ZEPHYRUM; k < SOLI_PARTES; k++)
        {
            s32 m = herbae[a < III ? ZEPHYRUM : (a * VII + k * III
                + a * k) % V < II ? I : ZEPHYRUM];

            statua_structor_triangulum(s, m, _soli_punctum(a, k),
                _soli_punctum(a + I, k), _soli_punctum(a + I, k + I),
                infra, NIHIL);
            statua_structor_triangulum(s, m, _soli_punctum(a, k),
                _soli_punctum(a + I, k + I), _soli_punctum(a, k + I),
                infra, NIHIL);
        }
    }
    redde forma_locanda_finire(cursus->piscina, s, &cursus->solum);
}

/* plagula melis abesse potest: forma ex codice manet */
interior vacuum
_mercatorem_vestire (
               Cursus* cursus,
    constans Optiones* o)
{
    BibliothecaRerum bibliotheca;
       StatuaFructus fructus;
           character via[BIBLIOTHECA_RERUM_VIA_MAXIMA];

    (vacuum)bibliotheca_rerum_aperire(&bibliotheca, o->res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    si (!bibliotheca_rerum_invenire(&bibliotheca, COLLECTIO,
        mercator_statuae_via(), NIHIL, via,
        BIBLIOTHECA_RERUM_VIA_MAXIMA))
    {
        imprimere("mercator_loquens: no model %s, drawing a simple"
            " figure\n", mercator_statuae_via());
        redde;
    }
    fructus = statua_glb_legere(filum_legere_totum(via,
        cursus->piscina), cursus->piscina);
    si (   !fructus.successus
        || !mercator_picturam_vestire(&cursus->mercator,
            cursus->piscina, fructus.statua))
    {
        fprintf(stderr, "mercator_loquens: %s: cannot use it\n", via);
    }
}

interior b32
_scaenam_struere (
               Cursus* cursus,
    constans Optiones* o)
{
    constans Genitor* g = genitor_tentorium();
      GenitorPetitio  petitio;

    si (   !_solum_struere(cursus)
        || !mercator_picturam_struere(&cursus->mercator,
            cursus->piscina)
        || !genitor_tentorium_variare(XXI,
            GENITOR_TENTORIUM_CANTHERIUS, &petitio))
    {
        redde FALSUM;
    }
    (vacuum)genitor_valorem_ponere(g, &petitio,
        genitor_parametrum_invenire(g, "latitudo"), 3.6f);
    (vacuum)genitor_valorem_ponere(g, &petitio,
        genitor_parametrum_invenire(g, "altitudo"), 3.1f);
    si (!forma_locanda_facere(cursus->piscina, genitor_gignere(g,
        &petitio, cursus->piscina), &cursus->tentorium))
    {
        redde FALSUM;
    }
    _mercatorem_vestire(cursus, o);
    mercator_actum_renovare(&cursus->mercator, ZEPHYRUM, 0.0f);
    redde VERUM;
}

interior StatuaOculus
_oculus (vacuum)
{
    StatuaOculus o;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.locus        = stereometria_vector(OCULUS_X, OCULUS_Y, OCULUS_Z);
    o.inclinatio   = OCULI_INCLINATIO;
    o.campus       = OCULI_CAMPUS;
    o.prope        = 0.1f;
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(-0.55f, 0.62f, 0.75f);
    redde o;
}

/* punctum mundi in schirmo. Oculus hic numquam gyratur: inclinatio
 * sola */
interior vacuum
_in_schirmum (
    constans StatuaOculus* o,
       StereometriaVector  punctum,
                      i32  latitudo,
                      i32  altitudo,
                      s32* x,
                      s32* y)
{
    f32 angulus = o->inclinatio * PI / 180.0f;
    f32 c       = (f32)cos((f64)angulus);
    f32 s       = (f32)sin((f64)angulus);
    f32 dx      = punctum.x - o->locus.x;
    f32 dy      = punctum.y - o->locus.y;
    f32 dz      = punctum.z - o->locus.z;
    f32 longe   = -(dy * s + dz * c);
    f32 scala   = 0.5f * (f32)altitudo / ((f32)tan((f64)(o->campus
        * 0.5f * PI / 180.0f)) * longe);

    *x = (s32)(0.5f * (f32)latitudo + dx * scala);
    *y = (s32)(0.5f * (f32)altitudo - (dy * c - dz * s) * scala);
}


/* ==================================================
 * Pictura
 * ================================================== */

/* tabula magnitudinis schirmi; nova cum fenestra mutatur */
interior b32
_schirmum_parare (
    Cursus* cursus,
       i32  latitudo,
       i32  altitudo)
{
    si (   cursus->schirmus && cursus->schirmus->latitudo == latitudo
        && cursus->schirmus->altitudo == altitudo)
    {
        redde VERUM;
    }
    piscina_vacare(cursus->tabulae);
    cursus->schirmus    = tabula_pixelorum_creare_nuda(cursus->tabulae,
        latitudo, altitudo);
    cursus->componenda  = VERUM;
    lamina_vacare(&cursus->claves);
    redde cursus->schirmus != NIHIL;
}

/* claves: eodem fonte, sine glossis */
interior b32
_claves_pingere (
    Cursus* cursus)
{
    hic_manens constans character CLAVES[] = "Space next line    F find"
        " a word    K learn a letter    G sounds over readings    "
        "R forget all    Q quit";
    hic_manens constans i32 UMBRA[DICTUM_GENERUM] = { 0x14181Cu, 0u,
        0u };
    hic_manens constans i32 LUX[DICTUM_GENERUM] = { 0xF4F1E6u, 0u, 0u };
    TabulaPixelorum* t = cursus->schirmus;
        DictumForma  f = cursus->loquela.dictum.forma;
             Dictum  d;
                s32  y;

    f.pixela            = t->altitudo / XL;
    f.pixela            = f.pixela < XIV ? XIV : f.pixela;
    f.pixela_lectionis  = I;
    f.pixela_glossae    = I;
    f.kana              = NIHIL;
    f.latitudo          = t->latitudo;
    si (!dictum_componere(&d, chorda_ex_literis(CLAVES, cursus->quadri),
        NIHIL, ZEPHYRUM, &f, cursus->quadri))
    {
        redde FALSUM;
    }
    y = (s32)t->altitudo - (s32)d.altitudo - (s32)f.pixela / II;
    dictum_pingere(&d, &cursus->loquela.glyphae, (i8*)t->pixela,
        t->latitudo, t->altitudo, (s32)f.pixela + I, y + I, UMBRA,
        d.nudus.mensura);
    dictum_pingere(&d, &cursus->loquela.glyphae, (i8*)t->pixela,
        t->latitudo, t->altitudo, (s32)f.pixela, y, LUX,
        d.nudus.mensura);
    redde lamina_renovare(&cursus->claves, t, ZEPHYRUM, y,
        t->latitudo, t->altitudo - (i32)y, cursus->quadri);
}

interior vacuum
_colloquium_pingere (
                   Cursus* cursus,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo)
{
    s32 x;
    s32 y;
    s32 sinistra;
    s32 summa;
    i32 lata;
    i32 alta;

    si (!_schirmum_parare(cursus, latitudo, altitudo))
    {
        cursus->fractum = VERUM;
        redde;
    }
    si (cursus->componenda)
    {
        cursus->componenda = FALSUM;
        si (!loquela_dicere(&cursus->loquela, cursus->dicta
            .lineae[cursus->linea].textus, cursus->dicta.verba,
            cursus->dicta.verborum, latitudo, altitudo))
        {
            fprintf(stderr, "mercator_loquens: line %u: '[' without"
                " ']'\n", cursus->linea + I);
            cursus->fractum = VERUM;
        }
    }
    _in_schirmum(oculus, stereometria_vector(0.0f, CAPUT_Y, 0.0f),
        latitudo, altitudo, &x, &y);
    si (loquela_mutata(&cursus->loquela, x, y))
    {
        tabula_pixelorum_vacare(cursus->schirmus, ZEPHYRUM);
        loquela_pingere(&cursus->loquela, cursus->schirmus, x, y);
        si (!loquela_area(&cursus->loquela, &sinistra, &summa, &lata,
            &alta))
        {
            lamina_vacare(&cursus->bulla);
        }
        alioquin si (!lamina_renovare(&cursus->bulla, cursus->schirmus,
            sinistra, summa, lata, alta, cursus->quadri))
        {
            cursus->fractum = VERUM;
        }
        /* claves semel, cum schirmus novus est */
        si (   !lamina_plena(&cursus->claves)
            && !_claves_pingere(cursus))
        {
            cursus->fractum = VERUM;
        }
        cursus->mensurae.bullae_pictae++;
    }
    _partem_notare(cursus, PARS_LITTERAE);
    pictrix_horologium_incipere(cursus->pro.pictrix,
        HOROLOGIUM_TABULAE);
    lamina_pingere(&cursus->bulla);
    lamina_pingere(&cursus->claves);
    pictrix_horologium_finire(cursus->pro.pictrix, HOROLOGIUM_TABULAE);
    _partem_notare(cursus, PARS_TABULA);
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

/* Secundae AB INITIO CURSUS. Horologium ipsum ab initio machinae
 * numerat: post dies aliquot f32 gradus partis XVI secundae solum
 * tenet, et motus saltaret. */
interior f32
_mundi (
    constans Cursus* cursus)
{
    redde (f32)(horologium_ludi_nunc(&cursus->tempus)
        - cursus->tempus.ludi_initium + (s64)M) / 1000.0f;
}

interior vacuum
_pingere (
    Cursus* cursus)
{
       StatuaLocatae* index  = cursus->pro.index;
    StatuaPictrixLux  lux    = statua_pictrix_lux_ordinaria();
        StatuaOculus  oculus = _oculus();
                 f32  mundi  = _mundi(cursus);
                 i32  latitudo;
                 i32  altitudo;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXXX, CLXX,
        CCX)))
    {
        redde;       /* fenestra minuta */
    }
    _quadrum_notare(cursus, mundi);
    piscina_vacare(cursus->quadri);
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    lux.umbrarum_distantia  = 24.0f;
    lux.tempus              = mundi;
    statua_locatae_vacare(index);
    forma_locanda_addere(index, &cursus->solum, 0.0f, 0.0f, 0.0f, 0.0f);
    forma_locanda_addere(index, &cursus->tentorium, -0.6f, -0.05f,
        -3.4f, 0.25f);
    mercator_actum_gradui(&cursus->mercator, 2.0f, 0.1f, ZEPHYRUM,
        mundi);
    mercator_locare(&cursus->mercator, index, 0.0f, 0.0f, 0.0f, 0.1f,
        mundi);
    mercator_focum_locare(&cursus->mercator, index, 1.9f, 0.0f, 0.3f,
        0.4f, mundi);
    forma_locanda_addere(index, &cursus->mercator.cista, -1.6f, 0.0f,
        0.2f, 0.4f);
    si (   statua_locatae_parare(index, cursus->pro.sp) > ZEPHYRUM
        || !statua_locatae_scaenam_pingere(index, cursus->pro.sp,
            &oculus, ZEPHYRUM, ZEPHYRUM, latitudo, altitudo, &lux,
            NIHIL))
    {
        cursus->fractum = VERUM;
    }
    _partem_notare(cursus, PARS_SCAENA);
    _colloquium_pingere(cursus, &oculus, latitudo, altitudo);
    si (captura_indicis_curare(&cursus->captura, &cursus->tempus.passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
    _partem_notare(cursus, PARS_PRAESENTATIO);
    _machinam_notare(cursus);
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
    ModeramenNotitia  notitia;
                 i32  linearum = cursus->dicta.linearum;
                 i32  k;

    fenestra_perscrutari_eventus(cursus->pro.fenestra);
    dum (fenestra_obtinere_eventus(cursus->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            redde FALSUM;
        }
        (vacuum)ligamina_eventum_accipere(l, &e);
    }
    proscaenium_moderamen_colligere(&cursus->pro);
    dum (proscaenium_notitiam_haurire(&cursus->pro, &notitia))
    {
        ligamina_notitiam_accipere(l, &notitia);
    }
    si (ligamina_ictum(l, ACTIO_PERGE))
    {
        si (!loquela_finita(&cursus->loquela))
        {
            loquela_complere(&cursus->loquela);
        }
        alioquin
        {
            cursus->linea       = (cursus->linea + I) % linearum;
            cursus->componenda  = VERUM;
        }
    }
    si (ligamina_ictum(l, ACTIO_RETRO))
    {
        cursus->linea       = (cursus->linea + linearum - I) % linearum;
        cursus->componenda  = VERUM;
    }
    si (ligamina_ictum(l, ACTIO_INVENI))
    {
        _verbum_invenire(cursus);
    }
    si (ligamina_ictum(l, ACTIO_DISCE))
    {
        _signum_invenire(cursus);
    }
    si (ligamina_ictum(l, ACTIO_LECTIONES))
    {
        cursus->loquela.soni_lectionis =
            !cursus->loquela.soni_lectionis;
        cursus->componenda = VERUM;
    }
    si (ligamina_ictum(l, ACTIO_OBLIVISCERE))
    {
        memset(&cursus->kana, ZEPHYRUM, magnitudo(cursus->kana));
        per (k = ZEPHYRUM; k < cursus->dicta.verborum; k++)
        {
            cursus->dicta.verba[k].inventum = FALSUM;
        }
        cursus->componenda = VERUM;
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
    configuratio.titulus   = "Mercator loquens";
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
            &optiones)
        || !lamina_initiare(&cursus->bulla, cursus->pro.pictrix)
        || !lamina_initiare(&cursus->claves, cursus->pro.pictrix))
    {
        redde FALSUM;
    }
    si (!o->occulta)
    {
        /* probationes occultae moderamen lusoris non tangunt */
        (vacuum)proscaenium_moderamen_aperire(&cursus->pro,
            cursus->piscina);
        fenestra_monstrare(cursus->pro.fenestra);
        si (!o->mensura)
        {
            fenestra_focus(cursus->pro.fenestra);
        }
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
        loquela_gradui(&cursus->loquela, (i32)ms);
        _pingere(cursus);
        cursus->quadra++;
        si (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
        {
            frange;
        }
    }
}

interior integer
_agere (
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
    /* mora minima: schirmus ipse quadra dat (praesentatio exspectat).
     * Mora XVI cum schirmo LX per secundam certaret et quadra
     * perderet */
    horologium_ludi_initiare(&cursus->tempus, &passus, MORA_MINIMA,
        NIHIL);
    cursus->captura.basis = o->basis;
    si (!_dicta_parare(cursus, o))
    {
        redde I;
    }
    si (   !_scaenam_struere(cursus, o)
        || !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !_fenestram_parare(cursus, o))
    {
        (vacuum)proscaenium_claudere(&cursus->pro);
        fprintf(stderr, "mercator_loquens: cannot start (window,"
            " graphics card or memory)\n");
        redde I;
    }
    _ansa(cursus, o);
    imprimere("mercator_loquens: finis: quadra %u linea %u glyphae"
        " pictae %u\n", cursus->quadra, cursus->linea + I,
        cursus->loquela.glyphae.pictae);
    si (o->mensura)
    {
        _mensuras_scribere(cursus);
    }
    lamina_solvere(&cursus->bulla);
    lamina_solvere(&cursus->claves);
    relictae = proscaenium_claudere(&cursus->pro);
    si (relictae > ZEPHYRUM)
    {
        fprintf(stderr, "mercator_loquens: res machinae relictae: %u\n",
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
        &provenientia_mercator_loquens))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("mercator_loquens", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina  = piscina;
    cursus->quadri   = piscina_generare_dynamicum(
        "mercator_loquens.quadri", LXIV * M);
    cursus->tabulae  = piscina_generare_dynamicum(
        "mercator_loquens.tabulae", LXIV * M);
    exitus           = _agere(cursus, &o);
    loquela_destruere(&cursus->loquela);
    piscina_destruere(cursus->tabulae);
    piscina_destruere(cursus->quadri);
    piscina_destruere(piscina);
    redde exitus;
}
