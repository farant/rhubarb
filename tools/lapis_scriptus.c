/* tools/lapis_scriptus.c - bin/lapis_scriptus: lapis sub musco, littera
 * in eo, quam lusor sequendo discit
 *
 * Specimen primum ludi lapidum scriptorum: scaena una, lapis unus.
 * Regulae in lapis_ludus.h sunt, lapis in lapis_statua.h; hic oculus,
 * lux, sonus, claves. Littera discta sonum suum dicit (kana.h) et in
 * ordinem infra colligitur; deinde lapis proximus.
 *
 * Didicta in plagula SUA servantur (VIA_SERVATI, -possessiones): ludi
 * veri possessiones non tangit. Clavis G in hortum ducit, ubi lapides
 * didicti stant et iterum duci possunt (hortus_pictura.h).
 *
 * Usus: bin/lapis_scriptus (-usus). Ductus: KanjiVG (ductus.h).
 */

/* <aedilis obiectum="build/fabrica/provenientia/lapis_scriptus.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "captura.h"
#include "chorda.h"
#include "ductus.h"
#include "fenestra_tempus.h"
#include "filum.h"
#include "forma_locanda.h"
#include "eruditio.h"
#include "hora_hybrida.h"
#include "horologium_ludi.h"
#include "hortus.h"
#include "hortus_pictura.h"
#include "imagines_schirmi.h"
#include "kana.h"
#include "lapis_ludus.h"
#include "lapis_natura.h"
#include "lapis_scaena.h"
#include "lectiones.h"
#include "ligamina.h"
#include "personae_ludi.h"
#include "piscina.h"
#include "possessiones.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "sonus_ambiens.h"
#include "statua_structor.h"
#include "tituli_schirmi.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_lapis_scriptus;

#define DIRECTORIUM        "build/lapis_scriptus"
#define VIA_FONTIS         "linguae/iaponica/iaponica.otf"
#define VIA_SERVATI        DIRECTORIUM "/possessiones.volumen"
#define PICTIONES_MAXIMAE  4096u
#define LOCATAE_MAXIMAE    (IV * M)
#define HOROLOGIUM_LITTERARUM ZEPHYRUM
#define MORA_MINIMA        I          /* ms: schirmus quadra dat */
#define MORA_NOTABILIS     XX
#define SECUNDAE_MAXIMAE   0.1f       /* quadrum longius truncatur */
#define PI                 3.14159265f

#define OCULI_CAMPUS       40.0f
#define PARS_FACIEI        0.80f      /* faciei in altitudine schirmi */
#define SOLI_RADIUS        60.0f
#define SOLI_PARTES        XL
#define SOLI_ANULI         XIV
#define HERBARUM           CDXX
#define NATURAE_HERBARUM    III
#define ARBORUM            XVI
#define ARBORUM_FORMAE     IV
#define SAXORUM            IX
#define PARTICULARUM       CD
#define PARTICULARUM_GENERA IV
#define LITTERAE_ORDINIS   IX
#define COLLECTAE_MAXIMAE  HORTUS_LAPIDUM
#define COLLECTAE_VISAE    XII
#define SONI_VARII         III
#define NOTAE_SCALAE       X
#define SONI_MORATI        XVI
#define HALONIS_LATUS      LXIV
#define VELI_CELERITAS     3.2f       /* per secundam */
#define VOLATUS_MORA       1.5f       /* ante collectionem */
#define VOLATUS_TEMPUS     0.9f

nomen enumeratio {
    ACTIO_AGE = ZEPHYRUM,             /* incidere; deinde: proximus */
    ACTIO_PROXIMUS,
    ACTIO_ITERUM,
    ACTIO_EXI,
    ACTIO_HORTUS,
    ACTIO_SURSUM,
    ACTIO_DEORSUM,
    ACTIO_SINISTRORSUM,
    ACTIO_DEXTRORSUM,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_AGE, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_AGE, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_PROXIMUS, LIGAMEN_RUNA, 'n' },
    { ACTIO_PROXIMUS, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { ACTIO_ITERUM, LIGAMEN_RUNA, 'r' },
    { ACTIO_ITERUM, LIGAMEN_BULLA, MODERAMEN_BULLA_SINISTRA },
    { ACTIO_EXI, LIGAMEN_RUNA, 'q' },
    { ACTIO_HORTUS, LIGAMEN_RUNA, 'g' },
    { ACTIO_HORTUS, LIGAMEN_BULLA, MODERAMEN_BULLA_INITIUM },
    { ACTIO_HORTUS, LIGAMEN_BULLA, MODERAMEN_BULLA_SELECTIO },
    { ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

/* ka, no, te, i, a, shi, ko, ma, yo: ab ductibus claris */
hic_manens constans i32 ORDO[LITTERAE_ORDINIS] = {
    0x304Bu, 0x306Eu, 0x3066u, 0x3044u, 0x3042u, 0x3057u, 0x3053u,
    0x307Eu, 0x3088u
};

nomen structura {
    constans character* res;
    constans character* capturae;
    constans character* basis;
    constans character* litterae;      /* UTF-8; NIHIL: ORDO */
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;        /* 0: sine fine */
                   f32  volumen;
                   b32  occulta;
                   b32  fixus;
                   b32  mensura;
                   b32  ipse;          /* manus ficta ludit */
                   b32  tacitus;
                   b32  acies;         /* hebetudo silvae */
    constans character* sine;          /* transitus exstinctus */
    constans character* possessiones;  /* NIHIL: VIA_SERVATI */
    constans character* nota;          /* litterae quasi inventae */
                   i32  persona;
                   b32  hortus;        /* in horto incipere */
} Optiones;

nomen structura {
     character littera[IV];             /* UTF-8 */
     character sonus[KANA_SONUS_MAXIMUS];
           i32 runa;
TitulusSchirmi titulus_litterae;
TitulusSchirmi titulus_soni;
           b32 collecta;                /* in ordine infra stat */
} Collecta;

nomen enumeratio {
    MONITUM_TERGE = ZEPHYRUM,
    MONITUM_SPECTA,
    MONITUM_DUC,
    MONITUM_DUC_BACULO,
    MONITUM_PERGE,
    MONITUM_PERGE_BACULO,
    MONITUM_CLAVES,
    MONITUM_CLAVES_BACULO,
    MONITA
} Monitum;

hic_manens constans character* constans TEXTUS_MONITORUM[MONITA] = {
    "Brush the moss away",
    "Watch",
    "Draw from the glowing dot",
    "Hold A and follow the stroke with the left stick",
    "Click for the next stone",
    "Press A for the next stone",
    "N  next stone      R  again      G  garden      Q  quit",
    "Y  next stone      X  again      Menu  garden"
};

/* oculus: locus et meta */
nomen structura {
    StereometriaVector locus;
    StereometriaVector meta;
} Visus;

nomen structura {
    s64 partes[III];                   /* scaena, litterae,
                                        * praesentatio */
    s64 nota;
    s64 quadrum_prius;
    s64 intervalla;
    s64 maximum;
    i32 numerus;
    i32 tarda;
    i32 tegulae;
    f64 machinae;
    f64 machinae_litterarum;
} Mensurae;

nomen structura {
             Piscina* piscina;
             Piscina* quadri;
         Proscaenium  pro;
            Ligamina  ligamina;
      HorologiumLudi  tempus;
             Captura  captura;
     ImaginesSchirmi  imagines;
       TituliSchirmi  tituli;
         LapisNatura  natura;
         LapisScaena  lapis;
          LapisManus  manus;
    BibliothecaRerum  bibliotheca;
        SonusAmbiens  sonus;
        FormaLocanda  solum;
    /* hortus lapidum inventorum, cum primum intratur creatus */
       HortusPictura* hortus;
                 b32  sonat;
                 b32  ipse;
                 b32  in_horto;
                 b32  hortus_petitur;   /* sub velo intratur */
                 i32  persona;
        Possessiones  possessiones;
PossessionesServatae* servatae;
      TitulusSchirmi  monita[MONITA];
            Collecta  collectae[COLLECTAE_MAXIMAE];
                 i32  collectarum;      /* quarum ductus dati sunt */
                 i32  currens;          /* index in collectis */
                 i32  proxima;          /* post velum */
                 i32  runae[COLLECTAE_MAXIMAE];
                 i32  runarum;
        StatuaOculus  oculus;
                 f32  prope;            /* 0 procul .. 1 ante faciem */
                 f32  prope_celeritas;
                 f32  retro;            /* 1: littera discta */
                 f32  retro_celeritas;
                 f32  mundi;
                 f32  velum;
                 b32  velatur;
    /* indicator, pixela fenestrae */
                s32 mus_x;
                s32 mus_y;
                b32 mus_visus;
                b32 mus_motus;
                b32 mus_pressus;
                b32 mus_solutus;
                b32 baculo;           /* moderamen ultimum adhibitum */
                f32 baculi_x;
                f32 baculi_y;
                b32 tenet;
                f32 moniti_vis;
                i32 monitum;
                i32 quadra;
                b32 acies;
                b32 fractum;
           Mensurae mensurae;
} Cursus;


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fputs(
        "usage: lapis_scriptus [-litterae TEXT] [-magnitudo WxH]\n"
        "                [-volumen 0..1] [-res DIR] [-occulta]\n"
        "                [-fixus] [-quadra N] [-capturae A,B]\n"
        "                [-basis PATH] [-mensura] [-ipse] [-acies]\n"
        "                [-sine PASS] [-hortus] [-persona NAME]\n"
        "                [-possessiones PATH] [-nota TEXT|all]\n",
        stderr);
    fputs("Brush the moss off a stone, then trace the character to\n"
        "learn its sound. -litterae picks the characters (hiragana\n"
        "or katakana, all 92 are there). -ipse plays by itself.\n"
        "-acies blurs the wood (slow on large screens). -sine\n"
        "leaves out one drawing pass, to measure it (umbrae).\n",
        stderr);
    fprintf(stderr,
        "-hortus starts in the garden of learned stones. -persona:\n"
        "fox, rabbit, golem, raccoon, giraffe, mushroom, aviator,"
        " meerkat, salamander, arctic-fox, dragon-wizard,"
        " unicorn.\n"
        "Learned characters are kept in " VIA_SERVATI "\n"
        "or in -possessiones PATH. -nota pretends that characters\n"
        "are learned, and saves nothing.\n"
        "%s\n", DUCTUS_AUCTOR);
    redde II;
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
    si (strcmp(titulus, "-sine") == ZEPHYRUM)
    {
        o->sine = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-possessiones") == ZEPHYRUM)
    {
        o->possessiones = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-nota") == ZEPHYRUM)
    {
        o->nota = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-persona") == ZEPHYRUM)
    {
        o->persona = personam_ludi_invenire(valor);
        redde o->persona < PERSONAE_LUDI;
    }
    si (strcmp(titulus, "-litterae") == ZEPHYRUM)
    {
        o->litterae = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-volumen") == ZEPHYRUM)
    {
        o->volumen = (f32)atof(valor);
        redde o->volumen >= 0.0f && o->volumen <= 1.0f;
    }
    si (strcmp(titulus, "-quadra") == ZEPHYRUM)
    {
        o->quadra = (i32)atoi(valor);
        redde o->quadra > ZEPHYRUM && o->quadra < 1000000u;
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
    o->latitudo  = 1280u;
    o->altitudo  = 800u;
    o->volumen   = 0.8f;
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
        alioquin si (strcmp(argv[k], "-mensura") == ZEPHYRUM)
        {
            o->mensura = VERUM;
        }
        alioquin si (strcmp(argv[k], "-acies") == ZEPHYRUM)
        {
            o->acies = VERUM;
        }
        alioquin si (strcmp(argv[k], "-hortus") == ZEPHYRUM)
        {
            o->hortus = VERUM;
        }
        alioquin si (strcmp(argv[k], "-ipse") == ZEPHYRUM)
        {
            o->ipse = VERUM;
        }
        alioquin si (   k + I < argc
                     && _optionem_legere(o, argv[k], argv[k + I]))
        {
            k++;
        }
        alioquin
        {
            fprintf(stderr, "lapis_scriptus: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    /* probationes occultae et passus fixus tacent */
    o->tacitus = o->occulta || o->fixus || !(o->volumen > 0.0f);
    redde VERUM;
}

/* runa ex UTF-8 (III octeti: kana omnia); 0 si alia */
interior i32
_runam_legere (
    constans character* textus)
{
    constans i8* q = (constans i8*)textus;

    si (   (q[ZEPHYRUM] & 0xF0u) != 0xE0u || (q[I] & 0xC0u) != 0x80u
        || (q[II] & 0xC0u)       != 0x80u)
    {
        redde ZEPHYRUM;
    }
    redde ((i32)q[ZEPHYRUM] & 0x0Fu) << XII
        | ((i32)q[I] & 0x3Fu) << VI | ((i32)q[II] & 0x3Fu);
}

interior b32
_litteras_eligere (
               Cursus* cursus,
    constans Optiones* o)
{
    constans character* t = o->litterae;

    si (!t)
    {
        /* deinde ceterae ordine tabulae */
          Hortus h;
        Eruditio e;
             i32 k;
             i32 j;

        memcpy(cursus->runae, ORDO, magnitudo(ORDO));
        cursus->runarum = LITTERAE_ORDINIS;
        eruditio_incipere(&e);
        hortus_incipere(&h, &e);
        per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
        {
            per (j = ZEPHYRUM; j < LITTERAE_ORDINIS && ORDO[j]
                != h.lapides[k].runa; j++)
            {
            }
            si (j == LITTERAE_ORDINIS)
            {
                cursus->runae[cursus->runarum++] = h.lapides[k].runa;
            }
        }
        redde VERUM;
    }
    dum (*t && cursus->runarum < COLLECTAE_MAXIMAE)
    {
        i32 runa = _runam_legere(t);

        si (runa == ZEPHYRUM || !ductus_invenire(runa))
        {
            fprintf(stderr, "lapis_scriptus: no strokes for \"%s\"\n",
                t);
            redde FALSUM;
        }
        cursus->runae[cursus->runarum++]  = runa;
        t                                 += III;
    }
    redde cursus->runarum > ZEPHYRUM;
}


/* ==================================================
 * Fortuita
 * ================================================== */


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
    f32 y      = radius > 12.0f ? (radius - 12.0f) * 0.07f
        * (1.0f + 0.6f * (f32)sin(gyrus * 5.0 + (f64)anulus)) : 0.0f;

    redde stereometria_vector(radius * (f32)cos(gyrus), y, radius
        * (f32)sin(gyrus));
}

interior b32
_solum_struere (
    Cursus* cursus)
{
        StatuaStructor* s     = statua_structor_creare(cursus->piscina);
    StereometriaVector  infra = stereometria_vector(0.0f, -1000.0f,
        0.0f);
                   s32 herbae[III];
                   i32 a;
                   i32 k;

    herbae[ZEPHYRUM]  = statua_structor_materia(s, 88.0f, 108.0f, 52.0f,
        FALSUM);
    herbae[I]         = statua_structor_materia(s, 78.0f, 99.0f, 48.0f,
        FALSUM);
    herbae[II]        = statua_structor_materia(s, 103.0f, 112.0f,
        58.0f, FALSUM);
    per (a = ZEPHYRUM; a < SOLI_ANULI; a++)
    {
        per (k = ZEPHYRUM; k < SOLI_PARTES; k++)
        {
            statua_structor_triangulum(s, herbae[(a * VII + k * V + a
                * k) % III], _soli_punctum(a, k), _soli_punctum(a + I,
                k), _soli_punctum(a + I, k + I), infra, NIHIL);
            statua_structor_triangulum(s, herbae[(a * III + k * XI + a
                * k) % III], _soli_punctum(a, k), _soli_punctum(a + I,
                k + I), _soli_punctum(a, k + I), infra, NIHIL);
        }
    }
    redde forma_locanda_finire(cursus->piscina, s, &cursus->solum);
}

interior b32
_scaenam_struere (
    Cursus* cursus)
{
    redde lapis_scaenam_creare(&cursus->lapis, cursus->piscina,
            cursus->quadri, XI)
        && lapis_naturam_struere(&cursus->natura, cursus->piscina)
        && _solum_struere(cursus);
}

/* silva circa lapidem; quisque lapis suam habet (semen) */
interior vacuum
_locum_locare (
           Cursus* cursus,
    StatuaLocatae* index)
{
    i32 status = (cursus->currens + I) * 7349u + XI;
    i32 k;

    forma_locanda_addere(index, &cursus->solum, 0.0f, 0.0f, 0.0f, 0.0f);
    lapis_statuam_locare(&cursus->lapis.lapis, index, 0.0f, 0.0f,
        0.0f, 0.0f);
    per (k = ZEPHYRUM; k < HERBARUM; k++)
    {
        f32 a = natura_inter(&status, 0.0f, 2.0f * PI);
        f32 u = natura_fors(&status);
        f32 r = 0.5f + 8.5f * u * u;
        f32 x = (f32)cos((f64)a) * r;
        f32 z = (f32)sin((f64)a) * r;
        f32 s = natura_inter(&status, 0.7f, 1.5f);
        f32 g = natura_inter(&status, 0.0f, 6.0f);

        /* ante faciem humiles, ne eam tegant; in lapide nullae */
        si (x > -0.85f && x < 0.85f && z > -0.3f && z < 0.3f)
        {
            perge;
        }
        si (z > 0.0f && x > -1.6f && x < 1.6f)
        {
            s *= 0.62f;
        }
        natura_locare(index, &cursus->natura.herbae[k
            % NATURAE_HERBARUM], x, 0.0f, z, g, s);
    }
    per (k = ZEPHYRUM; k < SAXORUM; k++)
    {
        f32 a = natura_inter(&status, 0.0f, 2.0f * PI);
        f32 r = natura_inter(&status, 1.2f, 5.0f);
        f32 s = natura_inter(&status, 0.10f, 0.34f);
        f32 x = (f32)cos((f64)a) * r;
        f32 z = (f32)sin((f64)a) * r * 0.8f - 0.6f;

        natura_saxum_locare(&cursus->natura, index, x, z, a, s);
    }
    per (k = ZEPHYRUM; k < ARBORUM; k++)
    {
        /* a tergo in arcu lato */
        f32 a = PI * (-0.02f - 0.96f * ((f32)k + natura_fors(&status)
            * 0.7f) / (f32)ARBORUM);
        f32 r = natura_inter(&status, 6.5f, 17.0f);

        forma_locanda_addere(index, &cursus->natura.arbores[(i32)(
            natura_fors(&status) * 3.99f)], (f32)cos((f64)a) * r,
            -0.05f,
            (f32)sin((f64)a) * r, natura_inter(&status, 0.0f, 6.0f));
    }
}


/* ==================================================
 * Soni
 * ================================================== */

#define SEMPER  { 0.0f, 0.0f }

hic_manens constans SonusLociStratum STRATA[] = {
    { "ventus", "ventus", SONUS_LOCI_CONTINUUM, 0.10f,
        { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0.0f, 0.0f,
        { SEMPER, SEMPER, SEMPER, SEMPER, SEMPER, SEMPER }, 0.0f,
        0.0f }
};

interior b32
_viam_soni (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    character plagula[CXXVIII];

    via[ZEPHYRUM] = '\0';
    si (!contextus || strlen(fons) > C)
    {
        redde FALSUM;
    }
    sprintf(plagula, "soni/%s.wav", fons);
    redde bibliotheca_rerum_invenire(
        (constans BibliothecaRerum*)contextus,
        BIBLIOTHECA_RERUM_COMMUNIA, plagula, NIHIL, via, mensura);
}

interior vacuum
_locum_legere (
           vacuum* contextus,
   SonusLociLocus* locus)
{
    (vacuum)contextus;
    memset(locus->factores, ZEPHYRUM, magnitudo(locus->factores));
}

interior vacuum
_sonum_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    SonusAmbiensForma forma;

    (vacuum)bibliotheca_rerum_aperire(&cursus->bibliotheca, o->res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    si (o->tacitus)
    {
        redde;
    }
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.titulus      = "lapis_scriptus";
    forma.strata       = STRATA;
    forma.numerus      = I;
    forma.semen        = VII;
    forma.volumen      = o->volumen;
    forma.tempus_anni  = II;
    forma.via          = _viam_soni;
    forma.contextus    = &cursus->bibliotheca;
    si (!sonus_ambiens_initiare(&cursus->sonus, &forma,
        cursus->piscina))
    {
        redde;
    }
    lapis_scaenae_sonos_parare(&cursus->lapis, &cursus->sonus);
    cursus->sonat = VERUM;
    (vacuum)sonus_ambiens_aperire(&cursus->sonus);
}


/* ==================================================
 * Eventus ludi: particulae, soni, lux
 * ================================================== */

/* lapidem collectarum @index aperire */
interior b32
_lapidem_ponere (
    Cursus* cursus,
       i32  index)
{
    cursus->currens          = index;
    cursus->prope            = 0.0f;
    cursus->prope_celeritas  = 0.0f;
    cursus->retro            = 0.0f;
    cursus->retro_celeritas  = 0.0f;
    cursus->mus_visus        = FALSUM;
    memset(&cursus->manus, ZEPHYRUM, magnitudo(cursus->manus));
    redde lapis_scaenam_incipere(&cursus->lapis,
        cursus->collectae[index].runa, FALSUM, stereometria_vector(0.0f,
        0.0f, 0.0f));
}

/* post @index primus lapis nondum didictus; omnes didicti: proximus */
interior i32
_lapis_novus (
    constans Cursus* cursus,
                i32  index)
{
    i32 k;

    per (k = I; k <= cursus->collectarum; k++)
    {
        i32 n = (index + k) % cursus->collectarum;

        si (!eruditio_signum_notum(&cursus->possessiones.eruditio,
            LINGUA_IAPONICA, hortus_signum_runae(
            cursus->collectae[n].runa)))
        {
            redde n;
        }
    }
    redde (index + I) % cursus->collectarum;
}

interior vacuum
_condere (
    Cursus* cursus)
{
    si (!possessiones_servare(cursus->servatae, &cursus->possessiones,
        (s64)hora_hybrida_physica()))
    {
        fprintf(stderr, "lapis_scriptus: could not save\n");
    }
}

interior b32
_collectas_parare (
    Cursus* cursus)
{
    i32 k;

    cursus->collectarum = cursus->runarum;
    per (k = ZEPHYRUM; k < cursus->runarum; k++)
    {
        Collecta* c = &cursus->collectae[k];

        c->runa = cursus->runae[k];
        si (!lapis_runam_scribere(c->runa, c->littera, c->sonus))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* elastrum sine oscillatione */
interior vacuum
_ad_metam (
    f32* valor,
    f32* celeritas,
    f32  meta,
    f32  vis,
    f32  secundae)
{
    f32 a = (meta - *valor) * vis * vis - *celeritas * 2.0f * vis;

    *celeritas  += a * secundae;
    *valor      += *celeritas * secundae;
}

/* hortus in silvam redit: lapis idem adhuc stat */
interior vacuum
_hortum_aperire (
    Cursus* cursus)
{
    si (!cursus->hortus)
    {
        cursus->hortus = hortus_picturam_creare(cursus->piscina,
            cursus->pro.pictrix, cursus->pro.sp, &cursus->bibliotheca,
            cursus->sonat ? &cursus->sonus : NIHIL, VIA_FONTIS);
        si (!cursus->hortus)
        {
            fprintf(stderr, "lapis_scriptus: cannot open the garden\n");
            redde;
        }
        hortus_automaton_ponere(cursus->hortus, cursus->ipse);
    }
    hortum_intrare(cursus->hortus, &cursus->possessiones.eruditio,
        cursus->persona);
    cursus->in_horto = VERUM;
}

interior vacuum
_hortum_petere (
    Cursus* cursus)
{
    si (!cursus->velatur)
    {
        cursus->velatur         = VERUM;
        cursus->hortus_petitur  = VERUM;
    }
}

interior vacuum
_velare (
    Cursus* cursus,
       i32  proxima)
{
    si (!cursus->velatur)
    {
        cursus->velatur = VERUM;
        cursus->proxima = proxima;
    }
}

interior vacuum
_gradi (
    Cursus* cursus,
       f32  secundae)
{
    LapisLudus* l         = &cursus->lapis.ludus;
           b32  discitur  = l->gradus == LAPIS_DISCITUR;
           i32  gradus;
           i32  k;

    /* passus parvi: elastra et particulae in quadro tardo stabiles */
    /* statim cum didicta est, non cum volatus finitur: claudenti
     * quoque manet */
    si (   discitur && eruditio_signum_discere(
        &cursus->possessiones.eruditio, LINGUA_IAPONICA,
        hortus_signum_runae(cursus->collectae[cursus->currens].runa)))
    {
        _condere(cursus);
    }
    gradus = (i32)(secundae / 0.02f) + I;
    per (k = ZEPHYRUM; k < gradus; k++)
    {
        f32 t = secundae / (f32)gradus;

        _ad_metam(&cursus->prope, &cursus->prope_celeritas, 1.0f, 2.1f,
            t);
        _ad_metam(&cursus->retro, &cursus->retro_celeritas, discitur
            && l->tempus > 0.35f ? 1.0f : 0.0f, 2.6f, t);
    }
    lapis_scaenam_gradi(&cursus->lapis, secundae);
    si (   discitur && !cursus->collectae[cursus->currens].collecta
        && l->tempus > VOLATUS_MORA + VOLATUS_TEMPUS)
    {
        cursus->collectae[cursus->currens].collecta = VERUM;
        lapis_scaenae_sonare(&cursus->lapis, LAPIDIS_SONUS_COLLIGIT,
            1.0f, -0.6f);
    }
    si (cursus->velatur)
    {
        cursus->velum += secundae * VELI_CELERITAS;
        si (cursus->velum >= 1.0f)
        {
            cursus->velum    = 1.0f;
            cursus->velatur  = FALSUM;
            si (cursus->hortus_petitur)
            {
                cursus->hortus_petitur = FALSUM;
                _hortum_aperire(cursus);
            }
            alioquin
            {
                (vacuum)_lapidem_ponere(cursus, cursus->proxima);
            }
        }
    }
    alioquin si (cursus->velum > 0.0f)
    {
        cursus->velum -= secundae * VELI_CELERITAS * 0.6f;
        cursus->velum = cursus->velum < 0.0f ? 0.0f : cursus->velum;
    }
}


/* ==================================================
 * Oculus
 * ================================================== */

interior StatuaOculus
_oculus (
    constans Cursus* cursus,
                i32  latitudo,
                i32  altitudo)
{
    f32 ratio   = altitudo > ZEPHYRUM ? (f32)latitudo / (f32)altitudo
        : 1.0f;
    f32 longe   = lapis_scaenae_distantia(OCULI_CAMPUS, ratio,
        PARS_FACIEI);
                 Visus procul;
                 Visus prope;
                 Visus retro;
          StatuaOculus o;
    StereometriaVector meta;
    StereometriaVector d;
    /* spiritus lenis dum procul est */
    f32 s = (f32)sin((f64)cursus->mundi * 0.5) * 0.02f;

    procul.locus  = stereometria_vector(1.9f, 1.9f, 6.6f);
    procul.meta   = stereometria_vector(0.0f, 1.25f, 0.0f);
    prope.locus   = stereometria_vector(0.0f, LAPIS_FACIEI_Y, longe);
    prope.meta    = stereometria_vector(0.0f, LAPIS_FACIEI_Y, 0.0f);
    retro.locus   = stereometria_vector(-0.55f, 1.55f + s, 4.55f
        / (ratio < 1.0f ? ratio : 1.0f));
    retro.meta    = stereometria_vector(0.0f, 1.42f, 0.0f);
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.locus = stereometria_miscere(stereometria_miscere(procul.locus,
        prope.locus, cursus->prope), retro.locus, cursus->retro);
    meta    = stereometria_miscere(stereometria_miscere(procul.meta,
        prope.meta, cursus->prope), retro.meta, cursus->retro);
    d        = stereometria_subtrahere(meta, o.locus);
    o.gyrus  = (f32)atan2((f64)d.x, (f64)-d.z) * 180.0f / PI;
    o.inclinatio   = (f32)atan2((f64)-d.y, sqrt((f64)(d.x * d.x + d.z
        * d.z))) * 180.0f / PI;
    o.campus       = OCULI_CAMPUS;
    o.prope        = 0.05f;
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(-0.62f, 0.60f, 0.72f);
    redde o;
}

interior StatuaPictrixLux
_lux (
    constans Cursus* cursus)
{
      StatuaPictrixLux l = natura_lux(cursus->mundi);
    StereometriaVector d = stereometria_subtrahere(cursus->oculus.locus,
        stereometria_vector(0.0f, LAPIS_FACIEI_Y, LAPIS_FACIEI_Z));

    l.acies_radius     = cursus->acies ? 0.0065f : 0.0f;
    l.acies_distantia  = stereometria_longitudo(d);
    l.acies_zona       = 0.9f;
    l.acies_transitus  = 5.0f;
    redde l;
}


/* ==================================================
 * Tituli et halones
 * ================================================== */

interior vacuum
_colorem (
    f32* c,
    f32  r,
    f32  g,
    f32  b,
    f32  a)
{
    c[ZEPHYRUM]  = r;
    c[I]         = g;
    c[II]        = b;
    c[III]       = a;
}


/* ==================================================
 * Litterae in schirmo
 * ================================================== */

interior f32
_lenis (
    f32 t)
{
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    redde t * t * (3.0f - 2.0f * t);
}

/* locus litterae @ordinis-tae in ordine collectarum */
interior vacuum
_collectae_locus (
    i32  ordinis,
    i32  altitudo,
    f32* x,
    f32* y)
{
    f32 gradus = (f32)altitudo * 0.072f;

    *x = gradus * (0.75f + (f32)ordinis);
    *y = (f32)altitudo - gradus * 1.35f;
}

interior vacuum
_collectas_pingere (
    Cursus* cursus,
       i32  latitudo,
       i32  altitudo)
{
    constans LapisLudus* l = &cursus->lapis.ludus;
                    f32  c[IV];
                    f32  x;
                    f32  y;
                    i32  ordinis   = ZEPHYRUM;
                    i32  latentes  = ZEPHYRUM;
                    i32  k;

    /* ordo plenus: priores abeunt */
    per (k = ZEPHYRUM; k < cursus->collectarum; k++)
    {
        latentes += cursus->collectae[k].collecta ? I : ZEPHYRUM;
    }
    latentes = latentes < COLLECTAE_VISAE ? ZEPHYRUM : latentes
        - COLLECTAE_VISAE + I;

    per (k = ZEPHYRUM; k < cursus->collectarum; k++)
    {
        Collecta* e    = &cursus->collectae[k];
             b32  volat = !e->collecta && k == cursus->currens
                 && l->gradus == LAPIS_DISCITUR
                 && l->tempus > VOLATUS_MORA;
             f32 t      = 1.0f;
             f32 scala  = 1.0f;

        si (!e->collecta && !volat)
        {
            perge;
        }
        si (e->collecta && latentes > ZEPHYRUM)
        {
            latentes--;
            perge;
        }
        si (   !titulum_schirmi_parare(&cursus->tituli,
                &e->titulus_litterae, e->littera, altitudo / XX)
            || !titulum_schirmi_parare(&cursus->tituli,
                &e->titulus_soni, e->sonus, altitudo / XXXVI))
        {
            perge;
        }
        _collectae_locus(ordinis++, altitudo, &x, &y);
        si (volat)
        {
            /* a facie ad ordinem, arcu */
            f32 fx;
            f32 fy;
            f32 longe;

            t = _lenis((l->tempus - VOLATUS_MORA) / VOLATUS_TEMPUS);
            si (!statua_oculus_proicere(&cursus->oculus, latitudo,
                altitudo, lapis_statuae_punctum(54.5f, 54.5f, 0.0f),
                &fx, &fy, &longe))
            {
                perge;
            }
            x      = fx + (x - fx) * t;
            y      = fy + (y - fy) * t - (f32)altitudo * 0.16f
                * (f32)sin((f64)(t * PI));
            scala  = 1.0f + 3.0f * (1.0f - t);
        }
        _colorem(c, 1.0f, 0.90f, 0.66f, volat ? _lenis(t * 4.0f)
            : 1.0f);
        titulum_schirmi_pingere(&cursus->tituli, &e->titulus_litterae,
            x, y, scala, c);
        _colorem(c, 0.96f, 0.94f, 0.88f, volat ? _lenis(t * 3.0f
            - 2.0f) : 0.95f);
        titulum_schirmi_pingere(&cursus->tituli, &e->titulus_soni, x, y
            + (f32)altitudo * 0.045f, 1.0f, c);
    }
}

interior vacuum
_monita_pingere (
    Cursus* cursus,
       i32  latitudo,
       i32  altitudo,
       f32  secundae)
{
    constans LapisLudus* l = &cursus->lapis.ludus;
                    i32  petitum;
                    f32  meta = 1.0f;
                    f32  c[IV];
                    f32  scala;

    commutatio (l->gradus)
    {
        casus LAPIS_MUSCUS:
        {
            petitum  = MONITUM_TERGE;
            meta     = lapis_faciei_nudum(cursus->lapis.facies) > 0.35f
                || cursus->prope < 0.5f ? 0.0f : 1.0f;
            frange;
        }
        casus LAPIS_MONSTRATUR:
        {
            petitum = MONITUM_SPECTA;
            frange;
        }
        casus LAPIS_DUCITUR:
        {
            petitum  = cursus->baculo ? MONITUM_DUC_BACULO
                : MONITUM_DUC;
            meta     = l->scalprum.incidit
                || l->scalprum.tractus > ZEPHYRUM ? 0.0f : 1.0f;
            frange;
        }
        ordinarius:
        {
            petitum  = cursus->baculo ? MONITUM_PERGE_BACULO
                : MONITUM_PERGE;
            meta     = l->tempus > 2.6f ? 1.0f : 0.0f;
            frange;
        }
    }
    /* monitum mutatum: vetus prius evanescit */
    si (petitum != cursus->monitum)
    {
        meta = 0.0f;
        si (cursus->moniti_vis <= 0.02f)
        {
            cursus->monitum = petitum;
        }
    }
    cursus->moniti_vis += (meta > cursus->moniti_vis ? 1.0f : -1.0f)
        * secundae * 3.0f;
    cursus->moniti_vis  = cursus->moniti_vis < 0.0f ? 0.0f
        : cursus->moniti_vis > 1.0f ? 1.0f : cursus->moniti_vis;
    si (titulum_schirmi_parare(&cursus->tituli,
        &cursus->monita[cursus->monitum],
        TEXTUS_MONITORUM[cursus->monitum], altitudo / XXVI))
    {
        constans TitulusSchirmi* t = &cursus->monita[cursus->monitum];

        scala = (f32)t->latitudo > 0.94f * (f32)latitudo
            ? 0.94f * (f32)latitudo / (f32)t->latitudo : 1.0f;
        /* taenia obscura: litterae super saxum pallidum legantur */
        titulum_schirmi_taenia(&cursus->tituli, t, (f32)latitudo * 0.5f,
            (f32)altitudo * 0.045f, scala,
            0.52f * _lenis(cursus->moniti_vis));
        _colorem(c, 0.98f, 0.95f, 0.86f, _lenis(cursus->moniti_vis));
        titulum_schirmi_pingere(&cursus->tituli, t, (f32)latitudo
            * 0.5f, (f32)altitudo * 0.045f, scala, c);
    }
    petitum = cursus->baculo ? MONITUM_CLAVES_BACULO : MONITUM_CLAVES;
    si (titulum_schirmi_parare(&cursus->tituli,
        &cursus->monita[petitum], TEXTUS_MONITORUM[petitum], altitudo
        / XXXVI))
    {
        constans TitulusSchirmi* t = &cursus->monita[petitum];

        titulum_schirmi_taenia(&cursus->tituli, t, (f32)latitudo
            - (f32)t->latitudo * 0.5f - (f32)altitudo * 0.015f,
            (f32)altitudo * 0.975f, 1.0f, 0.42f);
        _colorem(c, 0.98f, 0.96f, 0.90f, 0.92f);
        titulum_schirmi_pingere(&cursus->tituli, t, (f32)latitudo
            - (f32)t->latitudo * 0.5f - (f32)altitudo * 0.015f,
            (f32)altitudo * 0.975f, 1.0f, c);
    }
}


/* ==================================================
 * Mensurae
 * ================================================== */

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
    Cursus* cursus)
{
    Mensurae* m = &cursus->mensurae;

    m->nota = fenestra_tempus_ms();
    si (m->quadrum_prius > ZEPHYRUM)
    {
        s64 intervallum = m->nota - m->quadrum_prius;

        m->intervalla  += intervallum;
        m->maximum      = intervallum > m->maximum ? intervallum
            : m->maximum;
        m->tarda       += intervallum > MORA_NOTABILIS ? I : ZEPHYRUM;
        m->numerus++;
    }
    m->quadrum_prius = m->nota;
}

interior vacuum
_machinam_notare (
    Cursus* cursus)
{
    PictrixOrdo* ordo = statua_pictrix_ordo(cursus->pro.sp);
            f64  ms   = pictrix_horologium_ms(cursus->pro.pictrix,
                HOROLOGIUM_LITTERARUM);
            i32 k;

    cursus->mensurae.machinae_litterarum += ms > 0.0 ? ms : 0.0;
    per (k = ZEPHYRUM; ordo && k < PICTRIX_ORDO_TRANSITUS_MAXIMI; k++)
    {
        ms                          = pictrix_ordo_transitus_ms(ordo,
            k);
        cursus->mensurae.machinae  += ms > 0.0 ? ms : 0.0;
    }
}

interior vacuum
_mensuras_scribere (
    constans Cursus* cursus)
{
    constans Mensurae* m = &cursus->mensurae;
                  f64  n = m->numerus > ZEPHYRUM ? (f64)m->numerus
                      : 1.0;
                  i32 latitudo;
                  i32 altitudo;

    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    imprimere("mensura: %ux%u, %u frames\n"
        "  frame to frame: %.2f ms, longest %d, over %d ms: %u\n"
        "  processor, ms per frame: scene %.2f, glow and letters %.2f,"
        " present %.2f\n"
        "  graphics card, ms per frame: scene %.2f, glow and letters"
        " %.2f\n"
        "  stone tiles redrawn: %u\n",
        latitudo, altitudo, m->numerus, (f64)m->intervalla / n,
        (integer)m->maximum, (integer)MORA_NOTABILIS, m->tarda,
        (f64)m->partes[ZEPHYRUM] / n, (f64)m->partes[I] / n,
        (f64)m->partes[II] / n, m->machinae / n,
        m->machinae_litterarum / n, m->tegulae);
}


/* ==================================================
 * Pictura
 * ================================================== */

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
_silvam_pingere (
    Cursus* cursus,
       i32  latitudo,
       i32  altitudo,
       f32  secundae)
{
       StatuaLocatae* index = cursus->pro.index;
    StatuaPictrixLux  lux;
                 f32  c[IV];

    cursus->oculus  = _oculus(cursus, latitudo, altitudo);
    lux             = _lux(cursus);
    /* facies nova tota simul sub velo; aliter pauca per quadrum */
    cursus->mensurae.tegulae += lapis_scaenam_ferre(
        &cursus->lapis, cursus->pro.sp, cursus->velum > 0.5f
        || cursus->quadra == ZEPHYRUM ? LAPIS_TEGULARUM : XII);
    statua_locatae_vacare(index);
    _locum_locare(cursus, index);
    lapis_scaenae_particulas_locare(&cursus->lapis, index);
    si (statua_locatae_parare(index, cursus->pro.sp) > ZEPHYRUM)
    {
        cursus->fractum = VERUM;
    }
    statua_locatae_sphaeras_supplere(index, cursus->pro.sp);
    si (!statua_locatae_scaenam_pingere(index, cursus->pro.sp,
        &cursus->oculus, ZEPHYRUM, ZEPHYRUM, latitudo, altitudo, &lux,
        NIHIL))
    {
        cursus->fractum = VERUM;
    }
    _partem_notare(cursus, ZEPHYRUM);
    pictrix_horologium_incipere(cursus->pro.pictrix,
        HOROLOGIUM_LITTERARUM);
    si (imagines_schirmi_incipere(&cursus->imagines, latitudo,
        altitudo))
    {
        PictrixTextura nulla;

        nulla.ansa = ZEPHYRUM;
        lapis_scaenam_illustrare(&cursus->lapis, &cursus->oculus);
        lapis_scaenae_vocem_pingere(&cursus->lapis, &cursus->oculus,
            latitudo, altitudo);
        _collectas_pingere(cursus, latitudo, altitudo);
        _monita_pingere(cursus, latitudo, altitudo, secundae);
        si (cursus->velum > 0.0f)
        {
            _colorem(c, 0.06f, 0.05f, 0.04f, _lenis(cursus->velum));
            imagines_schirmi_rectangulum(&cursus->imagines, nulla, 0.0f,
                0.0f, (f32)latitudo, (f32)altitudo, c, FALSUM);
        }
    }
    pictrix_horologium_finire(cursus->pro.pictrix,
        HOROLOGIUM_LITTERARUM);
}

interior vacuum
_pingere (
    Cursus* cursus,
       f32  secundae)
{
    i32 latitudo;
    i32 altitudo;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXXX, CLXX,
        CC)))
    {
        redde;                         /* fenestra minuta */
    }
    _quadrum_notare(cursus);
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    si (cursus->in_horto)
    {
        si (!hortum_pingere(cursus->hortus, cursus->pro.index, latitudo,
            altitudo))
        {
            cursus->fractum = VERUM;
        }
        _partem_notare(cursus, ZEPHYRUM);
    }
    alioquin
    {
        _silvam_pingere(cursus, latitudo, altitudo, secundae);
    }
    _partem_notare(cursus, I);
    si (captura_indicis_curare(&cursus->captura, &cursus->tempus.passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
    _partem_notare(cursus, II);
    _machinam_notare(cursus);
}


/* ==================================================
 * Manus lusoris
 * ================================================== */

interior vacuum
_murem_accipere (
              Cursus* cursus,
    constans Eventus* e)
{
    si (   e->genus != EVENTUS_MUS_MOTUS
        && e->genus != EVENTUS_MUS_DEPRESSUS
        && e->genus != EVENTUS_MUS_LIBERATUS)
    {
        redde;
    }
    cursus->mus_x      = e->datum.mus.x;
    cursus->mus_y      = e->datum.mus.y;
    cursus->mus_visus  = VERUM;
    cursus->baculo     = FALSUM;
    si (   e->genus == EVENTUS_MUS_DEPRESSUS && e->datum.mus.botton
        == MUS_SINISTER)
    {
        cursus->mus_pressus = VERUM;
    }
    si (   e->genus == EVENTUS_MUS_LIBERATUS && e->datum.mus.botton
        == MUS_SINISTER)
    {
        cursus->mus_solutus = VERUM;
    }
}

/* mus quoque eventu in ludum it: motus celer inter quadra duo formam
 * suam servat. Oculus quadri PRIORIS, quem lusor vidit */
interior vacuum
_murem_ludo_dare (
    Cursus* cursus)
{
    b32 pressus = cursus->mus_pressus;
    b32 solutus = cursus->mus_solutus;
    i32 latitudo;
    i32 altitudo;

    cursus->mus_pressus = FALSUM;
    cursus->mus_solutus = FALSUM;
    si (   pressus && cursus->lapis.ludus.gradus == LAPIS_DISCITUR
        && cursus->lapis.ludus.tempus > 1.2f)
    {
        _velare(cursus, _lapis_novus(cursus, cursus->currens));
        redde;
    }
    fenestra_obtinere_magnitudinem(cursus->pro.fenestra, &latitudo,
        &altitudo);
    si (cursus->quadra > ZEPHYRUM)
    {
        lapis_scaenae_indicator(&cursus->lapis, &cursus->oculus,
            latitudo, altitudo, (f32)cursus->mus_x, (f32)cursus->mus_y,
            pressus, solutus);
    }
}

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
             Ligamina* l = &cursus->ligamina;
              Eventus  e;
     ModeramenNotitia  notitia;
    ModeramenIntentum  baculus;
                  b32  age;

    fenestra_perscrutari_eventus(cursus->pro.fenestra);
    dum (fenestra_obtinere_eventus(cursus->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            redde FALSUM;
        }
        si (cursus->in_horto)
        {
            hortus_eventum(cursus->hortus, &e);
            perge;
        }
        (vacuum)ligamina_eventum_accipere(l, &e);
        _murem_accipere(cursus, &e);
        si (   cursus->mus_visus && (e.genus == EVENTUS_MUS_MOTUS
            || e.genus == EVENTUS_MUS_DEPRESSUS
            || e.genus == EVENTUS_MUS_LIBERATUS))
        {
            _murem_ludo_dare(cursus);
        }
    }
    proscaenium_moderamen_colligere(&cursus->pro);
    dum (proscaenium_notitiam_haurire(&cursus->pro, &notitia))
    {
        si (cursus->in_horto)
        {
            hortus_notitia(cursus->hortus, &notitia);
            perge;
        }
        ligamina_notitiam_accipere(l, &notitia);
    }
    si (cursus->in_horto)
    {
        redde !fenestra_debet_claudere(cursus->pro.fenestra);
    }
    baculus           = ligamina_baculus(l);
    cursus->baculi_x  = ligamina_axis(l, ACTIO_SINISTRORSUM,
        ACTIO_DEXTRORSUM, baculus.dextrorsum);
    cursus->baculi_y  = ligamina_axis(l, ACTIO_SURSUM, ACTIO_DEORSUM,
        -baculus.sursum);
    cursus->tenet     = ligamina_tenta(l, ACTIO_AGE);
    si (   cursus->baculi_x * cursus->baculi_x + cursus->baculi_y
        * cursus->baculi_y > 0.0625f || cursus->tenet)
    {
        cursus->baculo = VERUM;
    }
    age = ligamina_ictum(l, ACTIO_AGE)
        && cursus->lapis.ludus.gradus == LAPIS_DISCITUR
        && cursus->lapis.ludus.tempus > 1.2f;
    si (ligamina_ictum(l, ACTIO_PROXIMUS) || age)
    {
        _velare(cursus, _lapis_novus(cursus, cursus->currens));
    }
    si (ligamina_ictum(l, ACTIO_ITERUM))
    {
        _velare(cursus, cursus->currens);
    }
    si (ligamina_ictum(l, ACTIO_HORTUS))
    {
        _hortum_petere(cursus);
    }
    redde !ligamina_ictum(l, ACTIO_EXI)
        && !fenestra_debet_claudere(cursus->pro.fenestra);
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
    configuratio.titulus   = "Lapis scriptus";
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
        || !imagines_schirmi_initiare(&cursus->imagines,
            cursus->pro.pictrix))
    {
        redde FALSUM;
    }
    tituli_schirmi_ligare(&cursus->tituli, &cursus->imagines);
    si (!lapis_scaenam_ligare(&cursus->lapis, &cursus->imagines,
        &cursus->tituli))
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
_imagines_solvere (
    Cursus* cursus)
{
    i32 k;

    si (!cursus->pro.pictrix)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < MONITA; k++)
    {
        titulum_schirmi_solvere(&cursus->tituli, &cursus->monita[k]);
    }
    per (k = ZEPHYRUM; k < cursus->collectarum; k++)
    {
        titulum_schirmi_solvere(&cursus->tituli,
            &cursus->collectae[k].titulus_litterae);
        titulum_schirmi_solvere(&cursus->tituli,
            &cursus->collectae[k].titulus_soni);
    }
    lapis_scaenam_solvere(&cursus->lapis);
    hortus_picturam_solvere(cursus->hortus);
    imagines_schirmi_solvere(&cursus->imagines);
}

interior vacuum
_manum_fictam_agere (
    Cursus* cursus,
       f32  secundae)
{
    LapisLudus* l = &cursus->lapis.ludus;

    si (cursus->prope > 0.8f && !cursus->velatur)
    {
        lapis_manum_gradi(&cursus->manus, l, secundae);
    }
    si (l->gradus == LAPIS_DISCITUR && l->tempus > 4.5f)
    {
        _velare(cursus, _lapis_novus(cursus, cursus->currens));
    }
}

interior vacuum
_sonum_curare (
    Cursus* cursus,
       s64  ms)
{
    si (cursus->sonat)
    {
        (vacuum)sonus_ambiens_curare(&cursus->sonus, II, 17.0f, ms,
            _locum_legere, NIHIL);
    }
}

interior vacuum
_hortum_agere (
    Cursus* cursus,
       s64  ms)
{
    i32 latitudo;
    i32 altitudo;

    fenestra_obtinere_magnitudinem(cursus->pro.fenestra, &latitudo,
        &altitudo);
    si (!hortum_agere(cursus->hortus, ms, latitudo, altitudo))
    {
        cursus->in_horto   = FALSUM;
        cursus->velum      = 1.0f;
        cursus->mus_visus  = FALSUM;
        ligamina_liberare(&cursus->ligamina);
    }
    si (hortum_mutatum(cursus->hortus))
    {
        _condere(cursus);
    }
}

/* servatum aperire: plagula laesa aut tenta non tangitur, et ludus sine
 * servando currit */
interior vacuum
_servatum_aperire (
               Cursus* cursus,
    constans Optiones* o)
{
    LudusServatusStatus status;

    possessiones_incipere(&cursus->possessiones);
    cursus->persona = o->persona;
    si (o->nota)
    {
        /* ad spectandum: nihil servatur */
              Hortus h;
           KanaScita scita;
                 i32 k;

        memset(&scita, ZEPHYRUM, magnitudo(scita));
        kana_textum_discere(&scita, chorda_ex_literis(o->nota,
            cursus->piscina));
        hortus_incipere(&h, &cursus->possessiones.eruditio);
        per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
        {
            i32 signum = h.lapides[k].signum;
            i32 j;

            si (!kana_scita(&scita, signum))
            {
                perge;
            }
            (vacuum)eruditio_signum_discere(
                &cursus->possessiones.eruditio, LINGUA_IAPONICA,
                signum);
            per (j = ZEPHYRUM; j < k * V % XIII; j++)
            {
                (vacuum)eruditio_signum_exercere(
                    &cursus->possessiones.eruditio, LINGUA_IAPONICA,
                    signum);
            }
        }
        redde;
    }
    si (o->occulta && !o->possessiones)
    {
        redde;
    }
    cursus->servatae = possessiones_aperire(o->possessiones
        ? o->possessiones : VIA_SERVATI, cursus->piscina,
        &cursus->possessiones, &status);
    si (!cursus->servatae)
    {
        fprintf(stderr, "lapis_scriptus: cannot open the save %s;"
            " nothing will be saved\n", o->possessiones
            ? o->possessiones : VIA_SERVATI);
    }
}

interior vacuum
_ansa (
               Cursus* cursus,
    constans Optiones* o)
{
    s64 ms;
    f32 secundae;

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
        piscina_vacare(cursus->quadri);
        secundae        = (f32)ms / 1000.0f;
        secundae        = secundae > SECUNDAE_MAXIMAE ? SECUNDAE_MAXIMAE
            : secundae;
        cursus->mundi  += secundae;
        _sonum_curare(cursus, ms);
        si (cursus->in_horto)
        {
            _hortum_agere(cursus, ms);
            _pingere(cursus, secundae);
            cursus->quadra++;
            si (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
            {
                frange;
            }
            perge;
        }
        si (o->ipse)
        {
            _manum_fictam_agere(cursus, secundae);
        }
        alioquin
        {
            lapis_ludi_baculus(&cursus->lapis.ludus, cursus->baculi_x,
                cursus->baculi_y, cursus->tenet, secundae);
        }
        _gradi(cursus, secundae);
        _pingere(cursus, secundae);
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
            i32 collectae = ZEPHYRUM;
            i32 relictae;
            i32 k;

    memset(&passus, ZEPHYRUM, magnitudo(passus));
    si (   o->fixus && (!passus_fixus_initiare(&passus,
        PASSUS_FIXUS_ORDINARIUS) || (o->capturae
        && !passus_fixus_capturas_legere(&passus, o->capturae))))
    {
        redde _usus();
    }
    horologium_ludi_initiare(&cursus->tempus, &passus, MORA_MINIMA,
        NIHIL);
    cursus->captura.basis  = o->basis;
    cursus->acies          = o->acies;
    cursus->ipse           = o->ipse;
    si (!_litteras_eligere(cursus, o) || !_collectas_parare(cursus))
    {
        redde I;
    }
    si (!tituli_schirmi_initiare(&cursus->tituli, cursus->piscina,
        cursus->quadri, VIA_FONTIS))
    {
        fprintf(stderr, "lapis_scriptus: cannot read " VIA_FONTIS
            " (run from the repository root)\n");
        redde I;
    }
    si (   !_scaenam_struere(cursus)
        || !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !_fenestram_parare(cursus, o))
    {
        _imagines_solvere(cursus);
        (vacuum)proscaenium_claudere(&cursus->pro);
        fprintf(stderr, "lapis_scriptus: cannot start (window, graphics"
            " card or memory)\n");
        redde I;
    }
    si (o->sine && !pictrix_ordo_transitum_ponere(statua_pictrix_ordo(
        cursus->pro.sp), o->sine, FALSUM))
    {
        fprintf(stderr, "lapis_scriptus: no pass %s\n", o->sine);
    }
    _servatum_aperire(cursus, o);
    (vacuum)_lapidem_ponere(cursus, _lapis_novus(cursus,
        cursus->collectarum - I));
    _sonum_parare(cursus, o);
    si (o->hortus)
    {
        _hortum_aperire(cursus);
    }
    imprimere("lapis_scriptus: %s\n", DUCTUS_AUCTOR);
    _ansa(cursus, o);
    per (k = ZEPHYRUM; k < cursus->collectarum; k++)
    {
        collectae += cursus->collectae[k].collecta ? I : ZEPHYRUM;
    }
    imprimere("lapis_scriptus: finis: quadra %u litterae collectae %u"
        " errores machinae %u %s\n", cursus->quadra, collectae,
        pictrix_errores(cursus->pro.pictrix), pictrix_error_ultimus(
        cursus->pro.pictrix));
    si (o->mensura)
    {
        _mensuras_scribere(cursus);
    }
    sonus_ambiens_claudere(&cursus->sonus);
    _imagines_solvere(cursus);
    relictae = proscaenium_claudere(&cursus->pro);
    si (relictae > ZEPHYRUM)
    {
        fprintf(stderr, "lapis_scriptus: res machinae relictae: %u\n",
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
        &provenientia_lapis_scriptus))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("lapis_scriptus", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina  = piscina;
    cursus->quadri   = piscina_generare_dynamicum(
        "lapis_scriptus.quadri", CCLVI * M);
    exitus           = _agere(cursus, &o);
    tituli_schirmi_destruere(&cursus->tituli);
    possessiones_claudere(cursus->servatae);
    piscina_destruere(cursus->quadri);
    piscina_destruere(piscina);
    redde exitus;
}
