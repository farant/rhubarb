/* tools/harena.c - HARENA: conclave certaminis
 *
 * Ludus parvus machinae Ginger Ale: conclave unum, oculus fixus
 * obliquus, athleta unus, limaces quae in duas partiuntur. Certamen
 * ipsum in lib/pugna.c est (sine pictura); hic main, ansa, scriptura.
 *
 * Usus:
 *   bin/harena [-persona TITULUS] [-magnitudo LxA] [-res RADIX]
 *              [-numeri VIA] [-acta VIA] [-inscribe VIA] [-semen N]
 *              [-automaton] [-fixus] [-occulta] [-quadra N]
 *              [-capturae A,B,C] [-basis VIA] [-rogationes 0|1|VIA]
 *              [-volume 0..100] [-hypogeum | -gigas] [-saltus] [-duo]
 *   bin/harena -rogare VERBA   ludum currentem rogare aut mutare
 *
 * Claves: sagittae aut WASD; J aut X ferit; spatium salit (et in aere
 * J: impressio); K aut C fugit; F personam mutat; Tab numeros aperit; P
 * aut Esc pausa; R iterum; Q in pausa exit. Moderamen: baculus, X
 * ferit, A salit, B fugit, Y et umeri persona, view numeri, menu pausa.
 *
 * -hypogeum: non conclave cum undis, sed sola generata sub castello:
 * clavem quaere, portam aperi, scala descende ad solum inferius.
 * -solum N a profunditate N, -cubiculum ROOM in cubiculo tali incipit
 * (pillars narrow ledges bridges hall barrels shrine treasure jumps
 * boss gate key hoist stairs camp): semen proximum quod tale habet.
 * Creaturae victae glandes spargunt; mercator in castris res tres
 * vendit (lib/harena_merces.c). -glandes N: cum N glandibus incipit,
 * -asseclae N: cum N bestiolis, -formae: variis.
 * Leges in lib/harena_hypogeum.c, pictura in harena_hypogeum_pictura.
 *
 * SOLA A LATERE: ex solis hypogei quaedam (numerus harena.saltus.per)
 * sicut saltator luduntur (lib/harena_saltus.c). -saltus: hypogeum
 * statim a tali solo incipit (cum -solum N: profunditate N).
 *
 * -gigas: hostis unus ingens in conclavi suo (lib/gigas.c, pictura in
 * harena_gigas_pictura): saxa vita, undas transsili, fessum feri.
 *
 * NUMERI certaminis dum luditur mutantur: in tabella (Tab) aut per
 *   bin/harena -rogare "pone pugna.limax.vita 6"
 * Mutata in build/harena/numeri.volumen manent (-numeri VIA: alibi).
 * Cursus certi (-fixus, -acta, -automaton cum -quadra) ea non tangunt.
 *
 * -inscribe acta scribit quae cursum eundem ad bitum iterant, cum
 * semine et numeris mutatis.
 * Exitus: 0 | 1 fractum | 2 usus pravus.
 */

/* <aedilis obiectum="build/fabrica/provenientia/harena.c"/> */

#include "latina.h"
#include "auscultator.h"
#include "bibliotheca_rerum.h"
#include "captura.h"
#include "chorda.h"
#include "constitutio.h"
#include "constitutio_acta.h"
#include "constitutio_tabella.h"
#include "delineare_mandata.h"
#include "filum.h"
#include "harena_acta.h"
#include "harena_conclave.h"
#include "harena_fenestra.h"
#include "gigas.h"
#include "harena_gigas_pictura.h"
#include "harena_hypogeum.h"
#include "harena_merces.h"
#include "harena_merces_pictura.h"
#include "harena_merces_scriptura.h"
#include "harena_saltus.h"
#include "harena_saltus_pictura.h"
#include "harena_hypogeum_pictura.h"
#include "harena_mores.h"
#include "harena_personae.h"
#include "harena_pictura.h"
#include "harena_sonus.h"
#include "hora_hybrida.h"
#include "horologium_ludi.h"
#include "hypogeum_constitutio.h"
#include "lectiones.h"
#include "piscina.h"
#include "provenientia.h"
#include "pugna.h"
#include "pugna_automaton.h"
#include "pugna_constitutio.h"
#include "rogationes.h"
#include "statua_glb.h"
#include "volumen.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_harena;

#define DIRECTORIUM           "build/harena"
#define ROGATIONUM_VIA        "build/harena/portus.txt"
#define NUMERORUM_VIA         "build/harena/numeri.volumen"
#define COLLECTIO             "assets__harena"
/* post personas: spora, gigas, saxum eius */
#define PERSONAE_QUADRA       CL
#define SPORAE_STATUA         HARENAE_PERSONAE
#define GIGANTIS_STATUA       (HARENAE_PERSONAE + I)
#define SAXI_STATUA           (HARENAE_PERSONAE + II)
#define COMITUM_STATUAE       (HARENAE_PERSONAE + III)
#define STATUAE               (COMITUM_STATUAE + ASSECLAE_FORMAE)
#define BESTIARUM_VIAE        "plastica/figurae"
#define GRADUS_PER_SECUNDAM   LX
#define GRADUS_PER_QUADRUM    V
#define TABULAE_LATITUDO      320u
#define TABULAE_ALTITUDO      180u
#define TABELLAE_LINEAE       XIII
#define IUSSUM_MAXIMUM        CC
/* post finem: tot gradus antequam bulla iterum incipiat */
#define FINIS_GRADUS          XLV
/* clavis tenta in tabella: post moram repetit */
#define REPETITIO_MORA        XX
#define REPETITIO_GRADUS      III
/* in solo novo tenebrae recedunt */
#define ADVENTUS_GRADUS       XXX
#define MONITI_GRADUS         240u
/* sola latiora quam conclave: plus videtur */
#define HYPOGEI_PROSPECTUS    1.2f
#define GIGANTIS_PROSPECTUS   1.4f
#define GIGANTIS_LINEA        CLXX          /* vitae pixela */
/* duo: ultra distantiam hanc oculus recedit */
#define RECESSUS_AB           7.0f
#define RECESSUS_PER          0.05f

nomen structura {
    constans character* persona;
    constans character* res;
    constans character* numeri;
    constans character* acta;
    constans character* inscribe;
    constans character* rogare;
    constans character* portus;            /* rogationum */
    constans character* capturae;
    constans character* basis;
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;
                   i32  semen;         /* 0: ex tempore */
                   f32  volumen;
                   b32  automaton;
                   b32  fixus;
                   b32  occulta;
                   b32  rogationes;
                   b32  hypogeum;
                   b32  saltus;
                   b32  gigas;
                   b32  duo;
                   s32  solum;          /* profunditas initii */
                   s32  glandes;
                   s32  asseclae;
                   b32  formae;
    constans character* cubiculum;     /* ubi incipiendum; NIHIL */
} Optiones;

nomen structura {
               Piscina* piscina;
                 Pugna  pugna;
                 Pugna  prior;
            PugnaMores  mores;
           HarenaMores  visus;
         HypogeumMores  incolarum;
                   b32  in_hypogeo;     /* pro conclavi */
        HarenaHypogeum  hypogeum;
 HarenaHypogeumPictura* hypogei_pictura;
                   b32  ab_saltu;       /* ludus a solo a latere
                                         * incipit */
                   s32  saltus_primus;  /* profunditas eius */
                   b32  in_saltu;       /* nunc; hypogeum exspectat */
          HarenaSaltus* saltus;
   HarenaSaltusPictura* saltus_pictura;
                   i32  adventus;       /* gradus in solo novo */
                   b32  in_gigante;     /* pro conclavi */
                   b32  gigas_pingitur; /* in hypogeo */
                 Gigas  gigas;
            GigasMores  gigantis;
    HarenaGigasPictura* gigantis_pictura;
                   s32  vita_visa;      /* gigantis: lente sequitur */
          HarenaMerces  merces;
     HarenaMercesMores  mercium;
   HarenaMercesPictura* mercium_pictura;
                   s32  glandes;        /* initio ludi */
                   s32  asseclae;       /* item */
                   b32  formae;         /* item: variae */
                   i32  athletarum;
                   b32  socius_abest;   /* moderamen eius seiunctum */
                   f32  recessus;       /* oculi, cum duo distant */
           Constitutio* tabula;
       ConstitutioActa* numeri;
               Volumen* volumen;
    ConstitutioTabella  tabella;
        HarenaFenestra  fenestra;
         HarenaPictura* pictura;
           HarenaSonus  sonus;
              ActaLudi  acta;
                   b32  acta_dantur;
              ActaLudi  inscripta;
                   b32  inscribitur;
        HorologiumLudi  tempus;
           PassusFixus  passus;        /* indices capturarum */
               Captura  captura;
            Rogationes  rogationes;
             character  petita[CAPTURA_TITULUS_MAXIMUS];
       TabulaPixelorum* scriptura;
       QuadrorumCensus  census;
                   b32  automaton;
                   b32  pausa;
                   b32  tabella_patet;
                   i32  tenta_gradus;  /* clavis tabellae */
                   i32  persona[PUGNA_ATHLETAE];
                   i32  persona_quadra;  /* titulus adhuc monstratur */
                   i32  persona_mutata;  /* cuius titulus */
                   i32  semen;
                   b32  semen_datum;
                   i32  finis_gradus;  /* post exitum pugnae */
                   i32  victoriae;
                   b32  exeundum;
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
        "usage: harena [-persona NAME] [-magnitudo WxH]\n"
        "              [-res DIR] [-numeri FILE] [-acta FILE]\n"
        "              [-inscribe FILE] [-semen N] [-automaton]\n"
        "              [-fixus] [-occulta] [-quadra N]\n"
        "              [-capturae A,B,C] [-basis PATH]\n"
        "              [-rogationes 0|1|FILE] [-volume 0..100]\n"
        "              [-hypogeum [-duo] [-solum N]\n"
        "               [-cubiculum ROOM | -saltus] [-glandes N]\n"
        "               [-asseclae N [-formae]]]\n"
        "              [-gigas [-duo]]\n"
        "       harena -rogare WORDS\n"
        "characters: fox rabbit golem raccoon giraffe mushroom"
        " aviator\n");
    redde II;
}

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

    tabula[ZEPHYRUM].titulus  = "-persona";
    tabula[ZEPHYRUM].locus    = &o->persona;
    tabula[I].titulus         = "-res";
    tabula[I].locus           = &o->res;
    tabula[II].titulus        = "-numeri";
    tabula[II].locus          = &o->numeri;
    tabula[III].titulus       = "-acta";
    tabula[III].locus         = &o->acta;
    tabula[IV].titulus        = "-inscribe";
    tabula[IV].locus          = &o->inscribe;
    tabula[V].titulus         = "-rogare";
    tabula[V].locus           = &o->rogare;
    tabula[VI].titulus        = "-capturae";
    tabula[VI].locus          = &o->capturae;
    tabula[VII].titulus       = "-basis";
    tabula[VII].locus         = &o->basis;
    tabula[VIII].titulus      = "-cubiculum";
    tabula[VIII].locus        = &o->cubiculum;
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
    integer a = atoi(valor);
    integer b;

    si (strcmp(titulus, "-magnitudo") == ZEPHYRUM)
    {
        si (   sscanf(valor, "%dx%d", &a, &b) != II || a < 160
            || b < 90
            || a > 7680 || b > 4320)
        {
            redde FALSUM;
        }
        o->latitudo = (i32)a;
        o->altitudo = (i32)b;
        redde VERUM;
    }
    si (strcmp(titulus, "-quadra") == ZEPHYRUM)
    {
        o->quadra = (i32)a;
        redde a > ZEPHYRUM;
    }
    si (strcmp(titulus, "-semen") == ZEPHYRUM)
    {
        o->semen = (i32)a;
        redde a > ZEPHYRUM;
    }
    si (strcmp(titulus, "-solum") == ZEPHYRUM)
    {
        o->solum = (s32)a;
        redde a > ZEPHYRUM && a <= M;
    }
    si (strcmp(titulus, "-asseclae") == ZEPHYRUM)
    {
        o->asseclae = (s32)a;
        redde a >= ZEPHYRUM && a <= (integer)ASSECLAE_MAXIMUS;
    }
    si (strcmp(titulus, "-glandes") == ZEPHYRUM)
    {
        o->glandes = (s32)a;
        redde a >= ZEPHYRUM && a <= PECULIUM_SUMMA;
    }
    si (strcmp(titulus, "-volume") == ZEPHYRUM)
    {
        o->volumen = (f32)atof(valor) / 100.0f;
        redde o->volumen >= 0.0f && o->volumen <= 1.0f;
    }
    si (strcmp(titulus, "-rogationes") == ZEPHYRUM)
    {
        /* via propria: ludus alius apertus non turbatur */
        o->rogationes  = strcmp(valor, "0") != ZEPHYRUM;
        o->portus      = strcmp(valor, "0") == ZEPHYRUM
            || strcmp(valor, "1") == ZEPHYRUM ? ROGATIONUM_VIA : valor;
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
    o->persona     = "fox";
    o->basis       = DIRECTORIUM "/quadrum";
    o->latitudo    = 1280u;
    o->altitudo    = 720u;
    o->rogationes  = VERUM;
    o->portus      = ROGATIONUM_VIA;
    o->volumen     = 0.6f;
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
        alioquin si (strcmp(argv[k], "-automaton") == ZEPHYRUM)
        {
            o->automaton = VERUM;
        }
        alioquin si (strcmp(argv[k], "-hypogeum") == ZEPHYRUM)
        {
            o->hypogeum = VERUM;
        }
        alioquin si (strcmp(argv[k], "-formae") == ZEPHYRUM)
        {
            o->formae    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-saltus") == ZEPHYRUM)
        {
            o->hypogeum  = VERUM;
            o->saltus    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-gigas") == ZEPHYRUM)
        {
            o->gigas = VERUM;
        }
        alioquin si (strcmp(argv[k], "-duo") == ZEPHYRUM)
        {
            o->duo = VERUM;
        }
        alioquin si (   k + I < argc
                     && (_textus_optionis(o, argv[k], argv[k + I])
                     || _numerus_optionis(o, argv[k], argv[k + I])))
        {
            k++;
        }
        alioquin
        {
            fprintf(stderr, "harena: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    si (   (o->solum || o->cubiculum || o->glandes || o->asseclae)
        && (!o->hypogeum || o->inscribe))
    {
        fprintf(stderr, "harena: -solum, -cubiculum, -glandes and"
            " -asseclae need -hypogeum and cannot be recorded\n");
        redde FALSUM;
    }
    si (o->gigas && o->hypogeum)
    {
        fprintf(stderr, "harena: -gigas or -hypogeum, not both\n");
        redde FALSUM;
    }
    si (harena_personam_invenire(o->persona) >= HARENAE_PERSONAE)
    {
        fprintf(stderr, "harena: no character %s\n", o->persona);
        redde FALSUM;
    }
    redde VERUM;
}


/* ==================================================
 * Numeri
 * ================================================== */

interior s64
_nunc (vacuum)
{
    redde (s64)hora_hybrida_physica();
}

interior b32
_tabulam_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    ConstitutioCausa causa;

    causa.textus[ZEPHYRUM]  = '\0';
    cursus->mores           = pugna_mores_ordinarii();
    cursus->visus           = harena_mores_ordinarii();
    cursus->incolarum       = hypogeum_mores_ordinarii();
    cursus->in_hypogeo      = o->hypogeum;
    cursus->gigantis        = gigas_mores_ordinarii();
    cursus->in_gigante      = o->gigas;
    cursus->mercium         = harena_merces_mores_ordinarii();
    cursus->glandes         = o->glandes;
    cursus->asseclae        = o->asseclae;
    cursus->formae          = o->formae;
    cursus->tabula          = constitutio_creare(cursus->piscina);
    si (   !cursus->tabula
        || !pugna_constitutio_instituere(cursus->tabula, &cursus->mores,
            &causa)
        || !harena_mores_instituere(cursus->tabula, &cursus->visus,
            &causa)
        || !hypogeum_constitutio_instituere(cursus->tabula,
            &cursus->incolarum, &causa)
        || !gigas_mores_instituere(cursus->tabula, &cursus->gigantis,
            &causa)
        || !harena_merces_mores_instituere(cursus->tabula,
            &cursus->mercium, &causa)
        || !constitutio_tabella_initiare(&cursus->tabella,
            cursus->tabula, o->hypogeum ? "pugna harena hypogeum merces"
            : (o->gigas ? "gigas pugna harena" : "pugna harena")))
    {
        fprintf(stderr, "harena: %s\n", causa.textus);
        redde FALSUM;
    }
    (vacuum)constitutio_ligata_scribere(cursus->tabula, VERUM);
    redde VERUM;
}

/* numeri antea mutati redeunt; sine plagula ludus ordinariis pergit */
interior vacuum
_numeros_aperire (
               Cursus* cursus,
    constans Optiones* o)
{
    ConstitutioCausa causa;

    si (o->fixus || o->acta || (o->occulta && !o->numeri))
    {
        redde;
    }
    causa.textus[ZEPHYRUM] = '\0';
    cursus->volumen = volumen_aperire_aut_creare(cursus->piscina,
        o->numeri ? o->numeri : NUMERORUM_VIA);
    si (cursus->volumen)
    {
        cursus->numeri = constitutio_acta_aperire(cursus->tabula,
            CONSTITUTIO_MANUS, cursus->volumen, NIHIL, cursus->piscina,
            &causa);
    }
    si (!cursus->numeri)
    {
        imprimere("harena: changed numbers will not be kept: %s\n",
            causa.textus);
    }
    (vacuum)constitutio_ligata_scribere(cursus->tabula, VERUM);
}

interior vacuum
_iussum_inscribere (
                 Cursus* cursus,
     constans character* linea)
{
    si (   cursus->inscribitur && !acta_ludi_iussum_addere(
        &cursus->inscripta, linea))
    {
        fprintf(stderr, "harena: recording is full\n");
        cursus->inscribitur = FALSUM;
    }
}

/* "pone NOMEN VALOR"; valor "ordinarius": editio tollitur */
interior b32
_ponere (
                 Cursus* cursus,
     constans character* linea,
       ConstitutioCausa* causa)
{
  ConstitutioAuctor  auctor;
    ConstitutioGrex* grex;
          character  titulus[C];
          character  valor[C];
                b32  bene;

    si (sscanf(linea, "pone %99s %99s", titulus, valor) != II)
    {
        sprintf(causa->textus, "pone NAME VALUE");
        redde FALSUM;
    }
    memset(&auctor, ZEPHYRUM, magnitudo(auctor));
    auctor.auctor = chorda_ex_literis("iussum", cursus->piscina);
    auctor.tempus = _nunc();
    grex = constitutio_gregem_incipere(cursus->tabula,
        CONSTITUTIO_MANUS, &auctor, cursus->piscina);
    si (!grex)
    {
        sprintf(causa->textus, "out of memory");
        redde FALSUM;
    }
    si (strcmp(valor, "ordinarius") == ZEPHYRUM)
    {
        constitutio_grex_tollere(grex, titulus);
    }
    alioquin
    {
        constitutio_grex_ponere(grex, titulus, constitutio_valor_crudus(
            chorda_ex_literis(valor, cursus->piscina)));
    }
    bene = constitutio_gregem_committere(grex, causa);
    si (bene)
    {
        _iussum_inscribere(cursus, linea);
    }
    redde bene;
}


/* ==================================================
 * Initium
 * ================================================== */

interior vacuum
_statuas_legere (
               Cursus* cursus,
    constans Optiones* o,
        StatuaFructus* fructus)
{
    /* ordine: SPORAE_STATUA, GIGANTIS_STATUA, SAXI_STATUA */
    hic_manens constans character* constans ALIAE[] = {
        "statuae/sporeling.glb", "statuae/mossy-golem.glb",
        "statuae/golem-boulder.glb"
    };
    BibliothecaRerum  bibliotheca;
           character  via[BIBLIOTHECA_RERUM_VIA_MAXIMA];
                 i32  k;
  constans character* petita;

    (vacuum)bibliotheca_rerum_aperire(&bibliotheca, o->res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    per (k = ZEPHYRUM; k < STATUAE; k++)
    {
        petita = k < HARENAE_PERSONAE ? harena_persona(k)->via
            : k < COMITUM_STATUAE ? ALIAE[k - HARENAE_PERSONAE]
            : harena_merces_comitis_via((AsseclaForma)(k
                - COMITUM_STATUAE));
        memset(&fructus[k], ZEPHYRUM, magnitudo(fructus[k]));
        si (k > SPORAE_STATUA && !o->gigas && !o->hypogeum)
        {
            perge;
        }
        si (!bibliotheca_rerum_invenire(&bibliotheca, COLLECTIO,
            petita, NIHIL, via, BIBLIOTHECA_RERUM_VIA_MAXIMA))
        {
            si (k < COMITUM_STATUAE)       /* comites: ex codice */
            {
                imprimere("harena: no model %s, drawing a simple"
                    " figure\n", petita);
            }
            perge;
        }
        fructus[k] = statua_glb_legere(filum_legere_totum(via,
            cursus->piscina), cursus->piscina);
        si (!fructus[k].successus)
        {
            fprintf(stderr, "harena: %s: %.*s\n", via,
                (integer)fructus[k].error.mensura,
                (constans character*)fructus[k].error.datum);
            fructus[k].statua = NIHIL;
        }
    }
}

interior b32
_acta_legere (
               Cursus* cursus,
    constans Optiones* o)
{
    chorda textus;

    si (!o->acta)
    {
        redde VERUM;
    }
    textus = filum_legere_totum(o->acta, cursus->piscina);
    si (   !harena_acta_legere(&cursus->acta, textus, cursus->piscina)
        || cursus->acta.gradus == ZEPHYRUM)
    {
        fprintf(stderr, "harena: %s: not a readable run\n", o->acta);
        redde FALSUM;
    }
    cursus->acta_dantur = VERUM;
    redde VERUM;
}

/* oculus in solis lusorem ipsum sequitur */
interior HarenaMores
_visus (
    constans Cursus* cursus)
{
    HarenaMores v = cursus->visus;

    si (cursus->in_hypogeo)
    {
        v.oculi_sequela   = 1.0f;
        v.oculi_altitudo  *= HYPOGEI_PROSPECTUS * (1.0f
            + cursus->recessus);
    }
    si (cursus->in_gigante)
    {
        v.oculi_sequela   = 0.9f;
        v.oculi_altitudo  *= GIGANTIS_PROSPECTUS * (1.0f
            + cursus->recessus);
    }
    redde v;
}

/* pictura loci, aut soli a latere aut hypogei */
/* solum et, si adest, gigas eius */
interior vacuum
_hypogeum_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    Cursus* cursus = (Cursus*)datum;

    harena_hypogeum_locare(cursus->hypogei_pictura, index, mundi);
    harena_merces_locare(cursus->mercium_pictura, &cursus->merces,
        &cursus->hypogeum, index, mundi);
    si (   cursus->gigas_pingitur && harena_hypogeum_patet(
        &cursus->hypogeum, cursus->hypogeum.solum.arena))
    {
        harena_gigas_locare(cursus->gigantis_pictura, index, mundi);
    }
}

interior vacuum
_merces_sonare (
    Cursus* cursus)
{
    si (cursus->merces.capti > ZEPHYRUM)
    {
        harena_sonum_rei(&cursus->sonus, HARENA_SONUS_NUMMUS);
    }
    si (cursus->merces.emit)
    {
        harena_sonum_rei(&cursus->sonus, HARENA_SONUS_EMPTIO);
    }
    si (cursus->merces.asseclae.sanati > ZEPHYRUM)
    {
        harena_sonum_rei(&cursus->sonus, HARENA_SONUS_SANAT);
    }
    si (cursus->merces.negat)
    {
        harena_sonum_rei(&cursus->sonus, HARENA_SONUS_NEGAT);
    }
}

/* post gradum quemque: gigas soli huius in picturam et sonum */
interior vacuum
_gigantem_hypogei_curare (
                Cursus* cursus,
  constans HarenaMores* visus)
{
    constans Gigas* g = &cursus->hypogeum.gigas;

    si (!g->adest || cursus->in_saltu)
    {
        redde;
    }
    si (!cursus->gigas_pingitur)
    {
        harena_gigas_picturam_incipere(cursus->gigantis_pictura,
            cursus->pictura, g, &cursus->pugna);
        cursus->vita_visa       = g->vita;
        cursus->gigas_pingitur  = VERUM;
    }
    harena_gigas_picturam_gradui(cursus->gigantis_pictura,
        cursus->pictura, g, &cursus->pugna, &cursus->gigantis, visus);
    si (g->actus == GIGAS_DORMIT || cursus->hypogeum.gigas_victus)
    {
        /* dormientem aut mortuum oculus non sequitur */
        harena_picturae_focum_ponere(cursus->pictura, 0.0f, 0.0f, 0.0f);
    }
    harena_sonum_gigantis(&cursus->sonus, g);
}

interior vacuum
_locum_picturae (
    Cursus* cursus)
{
    cursus->gigas_pingitur = FALSUM;
    harena_gigas_picturam_dimittere(cursus->gigantis_pictura,
        cursus->pictura);
    si (!cursus->in_saltu)
    {
        harena_saltus_picturam_dimittere(cursus->saltus_pictura,
            cursus->fenestra.pro.sp);
        harena_picturam_locum_ponere(cursus->pictura,
            _hypogeum_locare, cursus);
        harena_picturam_a_latere(cursus->pictura, NIHIL);
        harena_hypogeum_picturam_incipere(cursus->hypogei_pictura,
            &cursus->hypogeum);
        redde;
    }
    si (!harena_saltus_picturam_incipere(cursus->saltus_pictura,
        cursus->fenestra.pro.sp, cursus->saltus))
    {
        cursus->fractum = VERUM;
        redde;
    }
    harena_picturam_locum_ponere(cursus->pictura, harena_saltus_locare,
        cursus->saltus_pictura);
}

/* pictura ad statum novum: nihil ex priore movetur */
interior vacuum
_picturam_novam (
    Cursus* cursus)
{
    HarenaMores visus = _visus(cursus);

    cursus->prior         = cursus->pugna;
    cursus->finis_gradus  = ZEPHYRUM;
    cursus->adventus      = ZEPHYRUM;
    si (cursus->in_gigante)
    {
        /* focus ante oculum */
        harena_gigas_picturam_incipere(cursus->gigantis_pictura,
            cursus->pictura, &cursus->gigas, &cursus->pugna);
        cursus->vita_visa = cursus->gigas.vita;
    }
    harena_picturam_incipere(cursus->pictura, &cursus->pugna, &visus);
    si (cursus->in_hypogeo)
    {
        _locum_picturae(cursus);
    }
}

/* mores certaminis cum cordibus in hypogeo additis */
interior PugnaMores
_mores_saltus (
    constans Cursus* cursus)
{
    PugnaMores m = cursus->mores;

    m.vita = harena_hypogeum_vita(&cursus->hypogeum, &cursus->mores);
    redde m;
}

/* solum @profunditas a latere pro hypogeo; vires in scala ut in
 * hypogeo crescunt. FALSUM: campus nullus probatus, ergo solum
 * solitum */
interior b32
_saltum_incipere (
    Cursus* cursus,
       s32  profunditas)
{
    PugnaMores mores = _mores_saltus(cursus);
           i32 k;

    per (k = ZEPHYRUM; k < cursus->pugna.athletarum; k++)
    {
        PugnaAthleta* a = &cursus->pugna.athletae[k];

        a->vita = (a->vita > ZEPHYRUM ? a->vita : ZEPHYRUM)
            + HARENA_HYPOGEUM_REFECTIO;
    }
    cursus->in_saltu = harena_saltus_incipere(cursus->saltus,
        &cursus->pugna, &mores, (i64)cursus->semen, profunditas,
        cursus->piscina);
    redde cursus->in_saltu;
}

interior vacuum
_pugnam_novam (
    Cursus* cursus)
{
    i32 k;

    si (cursus->in_gigante)
    {
        gigas_incipere(&cursus->gigas, &cursus->pugna, &cursus->mores,
            &cursus->gigantis, cursus->athletarum, (i64)cursus->semen);
    }
    alioquin si (!cursus->in_hypogeo)
    {
        harena_conclave_incipere(&cursus->pugna, &cursus->mores, I,
            (i64)cursus->semen);
    }
    alioquin si (!harena_hypogeum_incipere(&cursus->hypogeum,
                 &cursus->pugna, &cursus->mores, &cursus->incolarum,
                 cursus->athletarum, (i64)cursus->semen)
                 || !harena_hypogeum_castra_sinere(&cursus->hypogeum,
                 &cursus->pugna, &cursus->mores, &cursus->incolarum,
                 cursus->mercium.castra))
    {
        fprintf(stderr, "harena: no floor from seed %u\n",
            cursus->semen);
        cursus->fractum = VERUM;
    }
    harena_merces_incipere(&cursus->merces, cursus->glandes,
        (i64)cursus->semen);
    cursus->merces.peculium.res[PECULIUM_ASSECLA] = cursus->asseclae;
    per (k = ZEPHYRUM; cursus->formae && k < (i32)cursus->asseclae; k++)
    {
        cursus->merces.peculium.formae[k] = (AsseclaForma)(k
            % ASSECLAE_FORMAE);
    }
    cursus->hypogeum.gigantis  = &cursus->gigantis;
    cursus->in_saltu           = FALSUM;
    si (cursus->ab_saltu && cursus->in_hypogeo && !cursus->fractum)
    {
        (vacuum)_saltum_incipere(cursus, cursus->saltus_primus);
    }
    _picturam_novam(cursus);
}

/* cubiculum titulo Anglico; ABEST: hoc solum tale non habet */
interior s32
_cubiculum_petitum (
     constans Hypogeum* solum,
    constans character* titulus)
{
                   structura {
        constans character* titulus;
             HypogeumMunus  munus;
             HypogeumForma  forma;
    } tabula[] = {
        { "pillars", HYPOGEUM_COMMUNE, HYPOGEUM_COLUMNATA },
        { "narrow", HYPOGEUM_COMMUNE, HYPOGEUM_ANGUSTA },
        { "ledges", HYPOGEUM_COMMUNE, HYPOGEUM_PULPITA },
        { "bridges", HYPOGEUM_COMMUNE, HYPOGEUM_PONTES },
        { "shrine", HYPOGEUM_SACELLUM, HYPOGEUM_PLANA },
        { "treasure", HYPOGEUM_THESAURUS, HYPOGEUM_PLANA },
        { "jumps", HYPOGEUM_SALTUS, HYPOGEUM_PLANA },
        { "boss", HYPOGEUM_ARENA, HYPOGEUM_PLANA },
        { "gate", HYPOGEUM_VESTIBULUM, HYPOGEUM_PLANA },
        { "key", HYPOGEUM_CLAVIS, HYPOGEUM_PLANA },
        { "hoist", HYPOGEUM_TROCHLEA, HYPOGEUM_PLANA },
        { "stairs", HYPOGEUM_DEMERSUM, HYPOGEUM_PLANA },
        { "camp", HYPOGEUM_CASTRA, HYPOGEUM_PLANA }
    };
    i32 j;
    s32 k;

    si (strcmp(titulus, "barrels") == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
        {
            si (   solum->cubicula[k].dolia == HYPOGEUM_DOLIA
                && solum->cubicula[k].munus == HYPOGEUM_COMMUNE)
            {
                redde k;
            }
        }
        redde HYPOGEUM_ABEST;
    }
    si (strcmp(titulus, "hall") == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < solum->ostiorum; k++)
        {
            si (   solum->ostia[k].amplum
                && solum->ostia[k].b != solum->arena
                && solum->ostia[k].a != solum->arena)
            {
                redde solum->ostia[k].a;
            }
        }
        redde HYPOGEUM_ABEST;
    }
    per (j = ZEPHYRUM; j < magnitudo(tabula)
        / magnitudo(tabula[ZEPHYRUM]); j++)
    {
        per (k = ZEPHYRUM; k < solum->cubiculorum
            && strcmp(titulus, tabula[j].titulus) == ZEPHYRUM; k++)
        {
            si (   solum->cubicula[k].munus == tabula[j].munus
                && (tabula[j].munus != HYPOGEUM_COMMUNE
                || solum->cubicula[k].forma == tabula[j].forma))
            {
                redde k;
            }
        }
    }
    redde HYPOGEUM_ABEST;
}

/* -solum, -cubiculum: semina proxima temptat donec tale inveniat.
 * FALSUM: nullum */
interior b32
_initium_ponere (
             Cursus* cursus,
    constans Optiones* o)
{
    i32 k;

    per (k = ZEPHYRUM; k < CC; k++)
    {
        HarenaViaticum v;
                   s32 cubiculum;

        si (k)
        {
            cursus->semen++;
            _pugnam_novam(cursus);
        }
        si (o->solum > I)
        {
            harena_hypogeum_viaticum(&cursus->hypogeum, &cursus->pugna,
                &v);
            v.profunditas = o->solum;
            si (!harena_hypogeum_ex_viatico(&cursus->hypogeum,
                &cursus->pugna, &cursus->mores, &cursus->incolarum, &v))
            {
                redde FALSUM;
            }
        }
        cubiculum = o->cubiculum ? _cubiculum_petitum(
            &cursus->hypogeum.solum, o->cubiculum) : ZEPHYRUM;
        si (cubiculum != HYPOGEUM_ABEST)
        {
            si (o->cubiculum)
            {
                harena_hypogeum_in_cubiculo(&cursus->hypogeum,
                    &cursus->pugna, cubiculum);
                /* ne ultra portam clausam haereat */
                cursus->hypogeum.clavis = cursus->hypogeum.clavis
                    || cubiculum == cursus->hypogeum.solum.arena;
            }
            _picturam_novam(cursus);
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* portata ex persona pendet, ergo persona in actis est */
interior vacuum
_personam_inscribere (
    Cursus* cursus,
       i32  lusor)
{
    character linea[IUSSUM_MAXIMUM];

    sprintf(linea, "%s %s", lusor ? "persona_ii" : "persona",
        harena_persona(cursus->persona[lusor])->titulus);
    _iussum_inscribere(cursus, linea);
}

interior vacuum
_personam_ponere (
    Cursus* cursus,
       i32  lusor,
       i32  persona)
{
    cursus->persona[lusor] = persona % HARENAE_PERSONAE;
    cursus->persona_quadra = PERSONAE_QUADRA;
    cursus->persona_mutata = lusor;
    _personam_inscribere(cursus, lusor);
}

interior b32
_duo_licent (
    constans Cursus* cursus)
{
    redde cursus->in_hypogeo || cursus->in_gigante;
}

/* lusor secundus accedit aut abit */
interior vacuum
_socium_ponere (
    Cursus* cursus,
       b32  adest)
{
    cursus->athletarum    = adest ? II : I;
    cursus->socius_abest  = FALSUM;
    si (cursus->in_saltu)
    {
        PugnaMores mores = _mores_saltus(cursus);

        harena_saltus_socium_ponere(cursus->saltus, &cursus->pugna,
            &mores, adest);
    }
    alioquin si (cursus->in_gigante)
    {
        gigas_socium_ponere(&cursus->gigas, &cursus->pugna,
            &cursus->mores, &cursus->gigantis, adest);
    }
    alioquin
    {
        harena_hypogeum_socium_ponere(&cursus->hypogeum, &cursus->pugna,
            &cursus->mores, adest);
    }
    cursus->prior           = cursus->pugna;
    cursus->persona_quadra  = adest ? PERSONAE_QUADRA : ZEPHYRUM;
    cursus->persona_mutata  = adest ? I : ZEPHYRUM;
    _iussum_inscribere(cursus, adest ? "socius 1" : "socius 0");
    si (!adest)
    {
        harena_fenestra_socium_dimittere(&cursus->fenestra);
    }
}

/* inscriptio ab initio: numeri mutati, deinde semen quod pugnam
 * incipit */
interior vacuum
_inscriptionem_incipere (
    Cursus* cursus)
{
    character linea[IUSSUM_MAXIMUM];
          i32 k;

    cursus->inscripta.numerus  = ZEPHYRUM;
    cursus->inscripta.gradus   = ZEPHYRUM;
    per (k = ZEPHYRUM; k < cursus->tabella.numerus; k++)
    {
        ConstitutioDescriptio d;
             ConstitutioValor v = constitutio_valor_ansae(
                 cursus->tabula, cursus->tabella.ansae[k]);
                       chorda t = constitutio_valorem_scribere(&v,
                           cursus->piscina);

        si (   constitutio_describere(cursus->tabula,
            cursus->tabella.ansae[k], &d)
            && !constitutio_valores_aequales(&v, &d.praestitutum))
        {
            sprintf(linea, "pone %.*s %.*s", (integer)d.titulus.mensura,
                (constans character*)d.titulus.datum,
                (integer)t.mensura, (constans character*)t.datum);
            _iussum_inscribere(cursus, linea);
        }
    }
    _personam_inscribere(cursus, ZEPHYRUM);
    si (cursus->athletarum > I)
    {
        _personam_inscribere(cursus, I);
        _iussum_inscribere(cursus, "socius 1");
    }
    si (cursus->ab_saltu)
    {
        _iussum_inscribere(cursus, "saltus");
    }
    sprintf(linea, "semen %u", cursus->semen);
    _iussum_inscribere(cursus, linea);
}

interior vacuum
_incipere (
    Cursus* cursus)
{
    si (!cursus->semen_datum && !cursus->acta_dantur)
    {
        cursus->semen = (i32)(_nunc() % 1000000) + I;
    }
    (vacuum)constitutio_ligata_scribere(cursus->tabula, FALSUM);
    _pugnam_novam(cursus);
    cursus->acta.lecta    = ZEPHYRUM;
    cursus->acta.peracta  = ZEPHYRUM;
    cursus->pausa         = FALSUM;
    si (cursus->inscribitur)
    {
        _inscriptionem_incipere(cursus);
    }
}


/* ==================================================
 * Rogationes
 * ================================================== */

interior b32
_respondere_iussum (
                vacuum* datum,
    constans character* linea,
             character* responsum,
                   i32  capacitas)
{
               Cursus* cursus = (Cursus*)datum;
     ConstitutioCausa  causa;

    (vacuum)capacitas;
    si (strncmp(linea, "pone ", V) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (cursus->acta_dantur)
    {
        sprintf(responsum, "error: a recorded run is playing\n");
        redde VERUM;
    }
    causa.textus[ZEPHYRUM] = '\0';
    si (   strlen(linea) >= IUSSUM_MAXIMUM || !_ponere(cursus, linea,
        &causa))
    {
        sprintf(responsum, "error: %.250s\n", causa.textus);
        redde VERUM;
    }
    sprintf(responsum, "ok\n");
    redde VERUM;
}

interior vacuum
_respondere_statum (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
          constans Cursus* cursus  = (constans Cursus*)datum;
           constans Pugna* p       = &cursus->pugna;
    constans PugnaAthleta* a       = &p->athletae[ZEPHYRUM];

    (vacuum)argumentum;
    (vacuum)capacitas;
    sprintf(responsum,
        "passus %u unda %u vivae %u vita %d x %.3f y %.3f"
        " z %.3f actus %d exitus %d series %u pausa %d semen %u"
        " signatura %08x quadrum_medium_ms %.2f\n", p->passus, p->unda,
        pugna_vivae(p), a->vita, (f64)a->x, (f64)a->y, (f64)a->z,
        (integer)a->actus, (integer)p->exitus, a->series, cursus->pausa,
        cursus->semen, pugna_signatura(p),
        quadrorum_census_medium(&cursus->census));
    si (cursus->in_hypogeo)
    {
        constans HarenaHypogeum* h = &cursus->hypogeum;

        sprintf(responsum + strlen(responsum) - I, " solum %d cubiculum"
            " %d clavis %d porta %d trochlea %d casus %d lusores %u"
            " vita_ii %d\n",
            h->solum.profunditas, h->cubiculum, h->clavis, h->porta,
            h->trochlea, h->descensus, p->athletarum,
            p->athletarum > I ? p->athletae[I].vita : ZEPHYRUM);
        sprintf(responsum + strlen(responsum) - I, " glandes %d castra"
            " %d merx %d\n", cursus->merces.peculium.nummi,
            cursus->merces.cubiculum, cursus->merces.ad_mercem);
    }
    si (cursus->in_saltu)
    {
        sprintf(responsum + strlen(responsum) - I, " a_latere %d"
            " statio %u finis %u\n", cursus->saltus->profunditas,
            cursus->saltus->statio, cursus->saltus->finis);
    }
    si (cursus->in_gigante)
    {
        constans Gigas* g = &cursus->gigas;

        sprintf(responsum + strlen(responsum) - I, " gigas_vita %d/%d"
            " gigas_gradus %u gigas_actus %d gigas_signatura %08x"
            " lusores %u vita_ii %d\n", g->vita, g->vita_summa,
            g->gradus, (integer)g->actus, gigas_signatura(g),
            p->athletarum, p->athletarum > I ? p->athletae[I].vita
            : ZEPHYRUM);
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

interior vacuum
_respondere_tabellam (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    Cursus* cursus = (Cursus*)datum;

    (vacuum)argumentum;
    (vacuum)capacitas;
    cursus->tabella_patet = !cursus->tabella_patet;
    sprintf(responsum, "tabella %d\n", cursus->tabella_patet);
}

interior vacuum
_respondere_initium (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    (vacuum)argumentum;
    (vacuum)capacitas;
    _incipere((Cursus*)datum);
    sprintf(responsum, "ok\n");
}

interior vacuum
_respondere_personam (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    i32 k = harena_personam_invenire(argumentum);

    (vacuum)capacitas;
    si (k >= HARENAE_PERSONAE)
    {
        sprintf(responsum, "error: no such character\n");
        redde;
    }
    _personam_ponere((Cursus*)datum, ZEPHYRUM, k);
    sprintf(responsum, "ok\n");
}

interior vacuum
_respondere_exitum (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    (vacuum)argumentum;
    (vacuum)capacitas;
    ((Cursus*)datum)->exeundum = VERUM;
    sprintf(responsum, "ok\n");
}

hic_manens constans RogatioVerbum VERBA[] = {
    { "status", FALSUM, "status", _respondere_statum },
    { "imago", VERUM, "imago NOMEN.png", _respondere_imaginem },
    { "pausa", FALSUM, "pausa", _respondere_pausam },
    { "tabella", FALSUM, "tabella", _respondere_tabellam },
    { "iterum", FALSUM, "iterum", _respondere_initium },
    { "persona", VERUM, "persona golem", _respondere_personam },
    { "exi", FALSUM, "exi", _respondere_exitum }
};

interior vacuum
_portum_aperire (
                Cursus* cursus,
    constans character* via)
{
    RogationesForma forma;
                s32 alter;

    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.verba     = VERBA;
    forma.verborum  = (i32)(magnitudo(VERBA)
        / magnitudo(VERBA[ZEPHYRUM]));
    forma.iussum  = _respondere_iussum;
    forma.iussa   = "pone NOMEN VALOR, pone NOMEN ordinarius";
    forma.tabula  = cursus->tabula;
    forma.datum   = cursus;
    alter = rogationes_aperire(&cursus->rogationes, &forma,
        via);
    si (alter != ZEPHYRUM)
    {
        imprimere("harena: another harena (process %d) already"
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
        cursus->fenestra.pro.pictrix, cursus->piscina, via);
}

interior vacuum
_scribere (
                Cursus* cursus,
                   i32  y,
                   b32  medium,
                   i32  color,
    constans character* textus)
{
    i32 longitudo  = (i32)strlen(textus) * VI;
    i32 x          = medium ? (TABULAE_LATITUDO - longitudo) / II : VI;
 chorda c          = chorda_ex_literis(textus, cursus->piscina);

    tabula_pixelorum_pingere_chordam(cursus->scriptura, x + I, y + I, c,
        RGB(X, XIV, XX));
    tabula_pixelorum_pingere_chordam(cursus->scriptura, x, y, c, color);
}

/* cor septem pixelorum */
interior vacuum
_cor_pingere (
    Cursus* cursus,
       i32  x,
       i32  y,
       i32  color)
{
    hic_manens constans character* constans FORMA[] = {
        ".##.##.", "#######", "#######", ".#####.", "..###..", "...#..."
    };
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < VI; j++)
    {
        per (k = ZEPHYRUM; k < VII; k++)
        {
            si (FORMA[j][k] != '#')
            {
                perge;
            }
            tabula_pixelorum_ponere_pixelum(cursus->scriptura,
                x + k + I, y + j + I, RGB(X, XIV, XX));
        }
    }
    per (j = ZEPHYRUM; j < VI; j++)
    {
        per (k = ZEPHYRUM; k < VII; k++)
        {
            si (FORMA[j][k] == '#')
            {
                tabula_pixelorum_ponere_pixelum(cursus->scriptura,
                    x + k, y + j, color);
            }
        }
    }
}

/* charta parva cubiculorum visorum, in angulo imo dextro */
interior vacuum
_chartam_pingere (
    Cursus* cursus)
{
    constans HarenaHypogeum* h        = &cursus->hypogeum;
                        i32  origo_x  = TABULAE_LATITUDO - XLVIII;
                        i32  origo_y  = TABULAE_ALTITUDO - XXXVI;
                        i32  x;
                        i32  y;
                        s32  k;

    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
         constans HypogeumCubiculum* c    = &h->solum.cubicula[k];
                                b32  hic  = k == h->cubiculum
                                    || k == h->cubiculum_socii;
                                i32 color;

        si (!harena_hypogeum_patet(h, k))
        {
            perge;
        }
        color = hic ? RGB(CCL, CCXL, CLXXX) : (h->visa[k]
            ? RGB(CXX, CXL, CLX) : RGB(LX, LXXII, LXXXVI));
        si (!hic && h->visa[k] && k == h->solum.demersum)
        {
            color = RGB(XC, CC, CCX);
        }
        si (!hic && k == h->solum.sacellum && !h->sacellum)
        {
            color = RGB(CCL, CCXX, CXL);
        }
        si (   !hic && ((k == h->solum.thesaurus && !h->thesaurus)
            || (k == h->solum.saltus && !h->merces)))
        {
            color = RGB(CC, CXL, LX);
        }
        si (!hic && k == cursus->merces.cubiculum)
        {
            color = RGB(CCXXX, CX, XC);
        }
        per (y = ZEPHYRUM; y < VIII; y++)
        {
            per (x = ZEPHYRUM; x < VIII; x++)
            {
                tabula_pixelorum_ponere_pixelum(cursus->scriptura,
                    origo_x + (i32)c->quadrum_x * X + x,
                    origo_y + (i32)c->quadrum_z * X + y, color);
            }
        }
    }
    per (k = ZEPHYRUM; k < h->solum.ostiorum; k++)
    {
        constans HypogeumOstium* o = &h->solum.ostia[k];
                            i32  color = k == h->solum.porta
                                && !h->porta
                                ? RGB(CCXL, CXC, LXX)
                                : RGB(CXX, CXL, CLX);

        si (!h->visa[o->a] && !h->visa[o->b])
        {
            perge;
        }
        /* medium ostii in charta: X pixeli per quadrum */
        per (y = ZEPHYRUM; y < II; y++)
        {
            per (x = ZEPHYRUM; x < II; x++)
            {
                tabula_pixelorum_ponere_pixelum(cursus->scriptura,
                    origo_x + (i32)o->x * X / XII - II + x,
                    origo_y + (i32)o->z * X / XII - II + y, color);
            }
        }
    }
}

interior vacuum
_clavem_pingere (
    Cursus* cursus,
       i32  x,
       i32  y)
{
    hic_manens constans character* constans FORMA[] = {
        ".###.......", "##.########", "##.########", ".###...##.#"
    };
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < IV; j++)
    {
        per (k = ZEPHYRUM; k < XI; k++)
        {
            si (FORMA[j][k] == '#')
            {
                tabula_pixelorum_ponere_pixelum(cursus->scriptura,
                    x + k, y + j, RGB(CCLV, CCX, XC));
            }
        }
    }
}

/* quae solo a latere propria sunt */
interior vacuum
_saltum_scribere (
    Cursus* cursus)
{
    constans HarenaSaltus* s      = cursus->saltus;
           constans Pugna* p      = &cursus->pugna;
                      i32  color  = RGB(CCLV, CCXX, CXX);
                character  textus[C];

    sprintf(textus, "Floor %d", s->profunditas);
    tabula_pixelorum_pingere_chordam(cursus->scriptura,
        TABULAE_LATITUDO - VI - (i32)strlen(textus) * VI, VI,
        chorda_ex_literis(textus, cursus->piscina), RGB(CCL, CCL,
        CCXL));
    si (   cursus->tabella_patet || cursus->pausa
        || p->exitus != PUGNA_PUGNATUR)
    {
        redde;
    }
    si (s->levatio > 0.0f)
    {
        _scribere(cursus, L, VERUM, color, "Helping up...");
    }
    alioquin si (   p->athletarum > I
                 && (p->athletae[ZEPHYRUM].actus == PUGNA_IACET
                 || p->athletae[I].actus == PUGNA_IACET))
    {
        _scribere(cursus, L, VERUM, RGB(CCXL, C, C),
            "Stand beside your friend to help them up");
    }
    alioquin si (cursus->adventus < MONITI_GRADUS)
    {
        _scribere(cursus, CL, VERUM, color,
            "Run and jump to the stairs on the far right");
        _scribere(cursus, CLXI, VERUM, color,
            "A fall costs a heart. Lanterns bring you back.");
    }
}

interior vacuum
_lineam_pingere (
    Cursus* cursus,
       i32  x,
       i32  y,
       i32  latitudo,
       i32  altitudo,
       i32  color)
{
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < altitudo; j++)
    {
        per (k = ZEPHYRUM; k < latitudo; k++)
        {
            tabula_pixelorum_ponere_pixelum(cursus->scriptura, x + k,
                y + j, color);
        }
    }
}

/* vita gigantis in imo: quod modo amisit paulisper pallet; notae ubi
 * gradus novus incipit */
interior vacuum
_gigantem_scribere (
    Cursus* cursus)
{
    constans Gigas* g     = cursus->in_hypogeo
        ? &cursus->hypogeum.gigas : &cursus->gigas;
               i32 x = (TABULAE_LATITUDO - GIGANTIS_LINEA) / II;
               i32 y = TABULAE_ALTITUDO - XII;
               i32 color = gigas_apertus(g) ? RGB(CCLV, CCXX, C)
                   : RGB(CCX, LXX, LX);
               i32 k;

    si (cursus->vita_visa > g->vita && cursus->pugna.passus % II)
    {
        cursus->vita_visa -= (cursus->vita_visa - g->vita) / XX + I;
    }
    cursus->vita_visa = cursus->vita_visa < g->vita ? g->vita
        : cursus->vita_visa;
    si (   cursus->tabella_patet || cursus->pausa
        || g->actus == GIGAS_DORMIT || (g->actus == GIGAS_MORITUR
        && cursus->pugna.exitus != PUGNA_PUGNATUR))
    {
        redde;
    }
    _scribere(cursus, y - XI, VERUM, gigas_apertus(g) ? RGB(CCLV, CCXX,
        CXX) : RGB(CCL, CCL, CCXL), gigas_apertus(g)
        ? "Mossy Golem is worn out: strike!" : "Mossy Golem");
    _lineam_pingere(cursus, x - I, y - I, GIGANTIS_LINEA + II, VII,
        RGB(X, XIV, XX));
    _lineam_pingere(cursus, x, y, GIGANTIS_LINEA, V, RGB(LX, LXV,
        LXXV));
    _lineam_pingere(cursus, x, y, (i32)((f32)cursus->vita_visa
        / (f32)g->vita_summa * (f32)GIGANTIS_LINEA), V, RGB(CCXL,
        CCXXX, CC));
    _lineam_pingere(cursus, x, y, (i32)((f32)g->vita
        / (f32)g->vita_summa * (f32)GIGANTIS_LINEA), V, color);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 pars = k ? cursus->gigantis.gradus_iii
            : cursus->gigantis.gradus_ii;

        _lineam_pingere(cursus, x + (i32)(pars * (f32)GIGANTIS_LINEA),
            y, I, V, RGB(X, XIV, XX));
    }
}

/* quae hypogeo propria sunt */
interior vacuum
_hypogeum_scribere (
    Cursus* cursus)
{
    constans HarenaHypogeum* h      = &cursus->hypogeum;
                        i32  albus  = RGB(CCL, CCL, CCXL);
                  character  textus[C];

    sprintf(textus, "Floor %d", h->solum.profunditas);
    tabula_pixelorum_pingere_chordam(cursus->scriptura,
        TABULAE_LATITUDO - VI - (i32)strlen(textus) * VI, VI,
        chorda_ex_literis(textus, cursus->piscina), albus);
    si (h->clavis && !h->porta)
    {
        _clavem_pingere(cursus, TABULAE_LATITUDO - XVII, XVIII);
    }
    si (h->amuleta > ZEPHYRUM)
    {
        sprintf(textus, h->amuleta > I ? "%d charms" : "%d charm",
            h->amuleta);
        tabula_pixelorum_pingere_chordam(cursus->scriptura,
            TABULAE_LATITUDO - VI - (i32)strlen(textus) * VI, XXVIII,
            chorda_ex_literis(textus, cursus->piscina),
            RGB(CXC, CCXL, CC));
    }
    harena_merces_scribere(&cursus->merces, &cursus->mercium,
        &cursus->pugna, cursus->scriptura, cursus->piscina,
        !cursus->tabella_patet && !cursus->pausa
            && cursus->pugna.exitus == PUGNA_PUGNATUR);
    si (cursus->pausa && !cursus->tabella_patet)
    {
        harena_merces_res_scribere(&cursus->merces, cursus->scriptura,
            cursus->piscina, CXXVI);
    }
    si (!cursus->tabella_patet)
    {
        _chartam_pingere(cursus);
    }
    si (   cursus->tabella_patet || cursus->pausa
        || cursus->pugna.exitus != PUGNA_PUGNATUR)
    {
        redde;
    }
    si (h->gigas.adest && !h->gigas_victus)
    {
        _gigantem_scribere(cursus);
    }
    si (h->levatio > 0.0f)
    {
        _scribere(cursus, L, VERUM, RGB(CCLV, CCXX, CXX),
            "Helping up...");
    }
    alioquin si (   cursus->pugna.athletarum > I
                 && (cursus->pugna.athletae[ZEPHYRUM].actus
                     == PUGNA_IACET
                 || cursus->pugna.athletae[I].actus == PUGNA_IACET))
    {
        _scribere(cursus, L, VERUM, RGB(CCXL, C, C),
            "Stand beside your friend to help them up");
    }
    alioquin si (h->obstat)
    {
        _scribere(cursus, L, VERUM, RGB(CCLV, CCXX, CXX),
            "The gate is locked. Find the key.");
    }
    alioquin si (h->nuntii_tempus > 0.0f)
    {
        _scribere(cursus, L, VERUM, RGB(CXC, CCXL, CC),
            h->nuntius == HARENA_NUNTIUS_SACELLUM
                ? "The shrine heals you"
            : (h->nuntius == HARENA_NUNTIUS_ARCA
                ? "One more heart for the rest of the run"
            : (h->nuntius == HARENA_NUNTIUS_AMULETUM
                ? "A charm! It saves you once when you fall in battle"
            : (h->nuntius == HARENA_NUNTIUS_GIGAS
                ? "The golem falls! The hoist is free."
                : "The charm saves you"))));
    }
    alioquin si (h->ad_gigantem)
    {
        _scribere(cursus, L, VERUM, RGB(CCLV, CCXX, CXX),
            "The golem guards the hoist. Beat it first.");
    }
    alioquin si (h->custodes)
    {
        _scribere(cursus, L, VERUM, RGB(CCLV, CCXX, CXX),
            "The chest is guarded. Clear the room first.");
    }
    alioquin si (h->ad_sacellum)
    {
        _scribere(cursus, L, VERUM, RGB(CCLV, CCXX, CXX),
            "This shrine heals you once. Come back when hurt.");
    }
    alioquin si (h->trochlea && h->trochleae_tempus < 3.0f)
    {
        _scribere(cursus, L, VERUM, RGB(CCLV, CCXX, CXX),
            "The hoist lifts the rubble off the stairs");
    }
    alioquin si (h->ruderibus)
    {
        _scribere(cursus, L, VERUM, RGB(CCLV, CCXX, CXX),
            "Rubble blocks the stairs. Find the hoist.");
    }
}

interior vacuum
_vitam_pingere (
    Cursus* cursus,
       i32  lusor,
       i32  y)
{
    s32 vita   = cursus->pugna.athletae[lusor].vita;
    s32 plena  = cursus->in_hypogeo ? harena_hypogeum_vita(
        &cursus->hypogeum, &cursus->mores) : cursus->mores.vita;
    s32 summa  = vita > plena ? vita : plena;
    s32 k;

    per (k = ZEPHYRUM; k < summa && k < XX; k++)
    {
        _cor_pingere(cursus, VI + (i32)k * IX, y, k >= vita
            ? RGB(LXX, LXXV, LXXXV) : (lusor ? RGB(LXXX, CLX, CCXL)
            : RGB(CCXXX, LX, LXX)));
    }
}

interior vacuum
_statum_scribere (
    Cursus* cursus)
{
           constans Pugna* p      = &cursus->pugna;
    constans PugnaAthleta* a      = &p->athletae[ZEPHYRUM];
                      i32  albus  = RGB(CCL, CCL, CCXL);
                character  textus[C];
                      b32  duo = p->athletarum > I;

    _vitam_pingere(cursus, ZEPHYRUM, VI);
    si (duo)
    {
        _vitam_pingere(cursus, I, XVI);
    }
    si (cursus->in_saltu)
    {
        _saltum_scribere(cursus);
    }
    alioquin si (cursus->in_hypogeo)
    {
        _hypogeum_scribere(cursus);
    }
    alioquin si (cursus->in_gigante)
    {
        _gigantem_scribere(cursus);
    }
    alioquin si (p->unda > ZEPHYRUM)
    {
        sprintf(textus, "Wave %u of %d", p->unda, cursus->mores.undae);
        tabula_pixelorum_pingere_chordam(cursus->scriptura,
            TABULAE_LATITUDO - VI - (i32)strlen(textus) * VI, VI,
            chorda_ex_literis(textus, cursus->piscina), albus);
    }
    si (a->series > I && !cursus->tabella_patet)
    {
        sprintf(textus, "%u hits", a->series);
        _scribere(cursus, duo ? XXVIII : XVIII, FALSUM, RGB(CCLV, CCXX,
            CXX), textus);
    }
    si (cursus->tabella_patet)
    {
        redde;
    }
    si (cursus->persona_quadra > ZEPHYRUM)
    {
        cursus->persona_quadra--;
        sprintf(textus, "%s%s   %u of %u", duo
            ? (cursus->persona_mutata ? "Player 2: " : "Player 1: ")
            : "", harena_persona(cursus->persona[
            cursus->persona_mutata])->monstrandus,
            cursus->persona[cursus->persona_mutata] + I,
            HARENAE_PERSONAE);
        _scribere(cursus, XXXIV, VERUM, RGB(CCLV, CCXX, CXX), textus);
    }
    si (cursus->pausa)
    {
        _scribere(cursus, LX, VERUM, albus, "Paused");
        _scribere(cursus, LXXV, VERUM, albus,
            "P goes on   R starts again   Tab numbers   Q quits");
        _scribere(cursus, LXXXVI, VERUM, albus,
            "Character: 1 to 7, or F for the next one");
        si (cursus->socius_abest)
        {
            _scribere(cursus, CIII, VERUM, RGB(CCLV, CCXX, CXX),
                "Player 2's gamepad is gone. Plug it in,");
            _scribere(cursus, CXIV, VERUM, RGB(CCLV, CCXX, CXX),
                "or press P to go on alone");
        }
        alioquin si (_duo_licent(cursus))
        {
            _scribere(cursus, CIII, VERUM, albus, duo
                ? "Player 2: press View to leave"
                : "Player 2: press Start on another gamepad");
        }
    }
    alioquin si (p->exitus == PUGNA_VICTA)
    {
        _scribere(cursus, L, VERUM, RGB(CCLV, CCXX, CXX),
            cursus->in_gigante ? "The golem falls!"
            : "Room cleared!");
        _scribere(cursus, LXV, VERUM, albus, "Strike to play again");
    }
    alioquin si (p->exitus == PUGNA_PERDITA)
    {
        _scribere(cursus, L, VERUM, RGB(CCXL, C, C), duo
            ? "You are both down" : "You are down");
        _scribere(cursus, LXV, VERUM, albus, "Strike to try again");
    }
    alioquin si (cursus->in_gigante && cursus->gigas.levatio > 0.0f)
    {
        _scribere(cursus, L, VERUM, RGB(CCLV, CCXX, CXX),
            "Helping up...");
    }
    alioquin si (   cursus->in_gigante && duo
                 && (a->actus == PUGNA_IACET
                 || p->athletae[I].actus == PUGNA_IACET))
    {
        _scribere(cursus, L, VERUM, RGB(CCXL, C, C),
            "Stand beside your friend to help them up");
    }
    alioquin si (   p->passus < CDXX && !cursus->acta_dantur
                 && !cursus->in_saltu
                 && !cursus->automaton && cursus->victoriae == ZEPHYRUM)
    {
        si (cursus->in_hypogeo)
        {
            _scribere(cursus, CXXXIX, VERUM, RGB(CCLV, CCXX, CXX),
                "Find the key, open the gate, go down the stairs");
        }
        si (cursus->in_gigante)
        {
            _scribere(cursus, LXXXVI, VERUM, RGB(CCLV, CCXX, CXX),
                "Jump the waves, leave the red circles,");
            _scribere(cursus, XCVII, VERUM, RGB(CCLV, CCXX, CXX),
                "strike when it is worn out");
            _scribere(cursus, CXXVI, VERUM, albus,
                "Move: arrows, WASD   Strike: J   Jump: Space");
            _scribere(cursus, CXXXVII, VERUM, albus,
                "Dash: K   Stomp: strike in the air   Numbers: Tab");
            redde;
        }
        _scribere(cursus, CL, VERUM, albus,
            "Move: arrows, WASD   Strike: J   Jump: Space");
        _scribere(cursus, CLXI, VERUM, albus,
            "Dash: K   Stomp: strike in the air   Numbers: Tab");
        _scribere(cursus, CLXXII, VERUM, albus,
            "Character: 1 to 7, or F for the next one");
    }
}

/* tabella legi debet: ludus sub ea obscuratur */
interior vacuum
_fundum_obscurare (
    Cursus* cursus)
{
    i32 x;
    i32 y;

    per (y = XVI; y < TABULAE_ALTITUDO; y++)
    {
        per (x = ZEPHYRUM; x < TABULAE_LATITUDO; x++)
        {
            tabula_pixelorum_ponere_pixelum(cursus->scriptura, x, y,
                RGBA(X, XIV, XX, CLXXX));
        }
    }
}

/* scala descendens in tenebras it, ex tenebris venit */
interior vacuum
_tenebras_pingere (
    Cursus* cursus)
{
    i32 residui = cursus->hypogeum.transitus;
    i32 vis;
    i32 x;
    i32 y;

    si (cursus->in_saltu && cursus->saltus->finis > ZEPHYRUM)
    {
        vis = cursus->saltus->finis * CCLV / (HARENA_SALTUS_FINIS + I);
        vis = vis > CCLV ? CCLV : vis;
    }
    alioquin si (!cursus->in_saltu && residui > ZEPHYRUM)
    {
        vis = CCLV - residui * CCLV / HARENA_HYPOGEUM_TRANSITUS;
    }
    alioquin si (cursus->adventus < ADVENTUS_GRADUS)
    {
        vis = CCLV - cursus->adventus * CCLV / ADVENTUS_GRADUS;
    }
    alioquin
    {
        redde;
    }
    per (y = ZEPHYRUM; y < TABULAE_ALTITUDO; y++)
    {
        per (x = ZEPHYRUM; x < TABULAE_LATITUDO; x++)
        {
            tabula_pixelorum_ponere_pixelum(cursus->scriptura, x, y,
                RGBA(VI, X, XIV, vis));
        }
    }
}

interior vacuum
_scripturam_pingere (
    Cursus* cursus)
{
    PiscinaNotatio nota = piscina_notare(cursus->piscina);

    tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
    si (cursus->in_hypogeo)
    {
        _tenebras_pingere(cursus);
    }
    _statum_scribere(cursus);
    si (cursus->tabella_patet)
    {
        _fundum_obscurare(cursus);
        constitutio_tabella_pingere(&cursus->tabella, cursus->scriptura,
            XVIII, TABELLAE_LINEAE, cursus->piscina);
        _scribere(cursus, CLXVIII, FALSUM, RGB(CC, CCVIII, CCXII),
            "Up Down   Left Right change   O default   Tab plays");
    }
    (vacuum)pictrix_tabulam_pingere(cursus->fenestra.pro.pictrix,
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
            fprintf(stderr, "harena: cannot write %s\n", via);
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
            s64 initium = (s64)fenestra_tempus_ms();
            s64 praesentatio;
            i32 latitudo;
            i32 altitudo;
    HarenaMores visus = _visus(cursus);

    si (!pictrix_quadrum_incipere(cursus->fenestra.pro.pictrix,
        RGB(X, XVI, XX)))
    {
        redde;       /* fenestra minuta */
    }
    pictrix_magnitudo(cursus->fenestra.pro.pictrix, &latitudo,
        &altitudo);
    si (cursus->in_saltu)
    {
        HarenaOculusLateralis oculus;

        harena_saltus_oculus(cursus->saltus_pictura, pars, &oculus);
        harena_picturam_a_latere(cursus->pictura, &oculus);
    }
    si (!harena_pictura_pingere(cursus->pictura,
        cursus->fenestra.pro.index, cursus->fenestra.pro.sp,
        &cursus->pugna, &cursus->prior, &cursus->mores, &visus,
        cursus->persona, pars, latitudo, altitudo))
    {
        cursus->fractum = VERUM;
    }
    _scripturam_pingere(cursus);
    _capturas_curare(cursus);
    praesentatio = (s64)fenestra_tempus_ms();
    (vacuum)pictrix_praesentare(cursus->fenestra.pro.pictrix);
    quadrorum_census_addere(&cursus->census,
        (s64)fenestra_tempus_ms() - initium,
        (s64)fenestra_tempus_ms() - praesentatio);
}

/* iussa actorum ante gradum; FALSUM: fracta */
interior b32
_iussa_actorum (
    Cursus* cursus)
{
    constans character* linea;
      ConstitutioCausa  causa;

    dum ((linea = acta_ludi_iussum(&cursus->acta)) != NIHIL)
    {
        insignatus semen;
         character titulus[C];

        si (   sscanf(linea, "persona %99s", titulus) == I
            && harena_personam_invenire(titulus) < HARENAE_PERSONAE)
        {
            cursus->persona[ZEPHYRUM] = harena_personam_invenire(
                titulus);
            perge;
        }
        si (   sscanf(linea, "persona_ii %99s", titulus) == I
            && harena_personam_invenire(titulus) < HARENAE_PERSONAE)
        {
            cursus->persona[I] = harena_personam_invenire(titulus);
            perge;
        }
        si (   _duo_licent(cursus) && (strcmp(linea, "socius 1")
            == ZEPHYRUM || strcmp(linea, "socius 0") == ZEPHYRUM))
        {
            _socium_ponere(cursus, linea[VII] == '1');
            perge;
        }
        si (cursus->in_hypogeo && strcmp(linea, "saltus") == ZEPHYRUM)
        {
            cursus->ab_saltu = VERUM;
            perge;
        }
        si (sscanf(linea, "semen %u", &semen) == I)
        {
            (vacuum)constitutio_ligata_scribere(cursus->tabula, FALSUM);
            cursus->semen = (i32)semen;
            _pugnam_novam(cursus);
            perge;
        }
        causa.textus[ZEPHYRUM] = '\0';
        si (!_ponere(cursus, linea, &causa))
        {
            fprintf(stderr, "harena: the run's '%s' is refused: %s\n",
                linea, causa.textus);
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior PugnaVoluntas
_voluntas (
    Cursus* cursus,
       i32  lusor)
{
         Ligamina* l = lusor ? &cursus->fenestra.secunda
             : &cursus->fenestra.ligamina;
    PugnaVoluntas v;
              f32 dextrorsum;
              f32 sursum;

    si (cursus->automaton && cursus->in_saltu)
    {
        redde harena_acta_voluntas(harena_saltus_automaton(
            cursus->saltus));
    }
    si (cursus->automaton && cursus->in_hypogeo)
    {
        v = harena_hypogeum_automaton(&cursus->hypogeum, &cursus->pugna,
            lusor);
        /* post casum surgit: ictus novus */
        v.ictus = cursus->pugna.exitus == PUGNA_PERDITA
            ? cursus->finis_gradus > FINIS_GRADUS : v.ictus;
        redde harena_acta_voluntas(v);
    }
    si (cursus->automaton && cursus->in_gigante)
    {
        redde harena_acta_voluntas(gigas_automaton(&cursus->gigas,
            &cursus->pugna, &cursus->gigantis, lusor));
    }
    si (cursus->automaton)
    {
        redde harena_acta_voluntas(pugna_automaton_voluntas(
            &cursus->pugna, ZEPHYRUM));
    }
    harena_fenestra_directio(&cursus->fenestra, lusor, &dextrorsum,
        &sursum);
    si (cursus->in_saltu)
    {
        v.x = dextrorsum;
        v.z = -sursum;
    }
    alioquin
    {
        harena_directio_mundi(dextrorsum, sursum, &v.x, &v.z);
    }
    /* ictus brevior gradu quoque valet */
    v.ictus   = ligamina_ictum(l, HARENA_ACTIO_ICTUS)
        || ligamina_tenta(l, HARENA_ACTIO_ICTUS);
    v.saltus  = ligamina_ictum(l, HARENA_ACTIO_SALTUS)
        || ligamina_tenta(l, HARENA_ACTIO_SALTUS);
    v.fuga    = ligamina_ictum(l, HARENA_ACTIO_FUGA)
        || ligamina_tenta(l, HARENA_ACTIO_FUGA);
    redde harena_acta_voluntas(v);
}

/* pugna in solo; idem ex actis, resurrectione inclusa */
/* duo distantes: oculus lente recedit donec ambo videntur */
interior vacuum
_recessum_curare (
    Cursus* cursus)
{
    constans PugnaAthleta* a     = cursus->pugna.athletae;
                      f32  meta  = 0.0f;

    si (cursus->pugna.athletarum > I)
    {
        f32 x = a[I].x - a[ZEPHYRUM].x;
        f32 z = a[I].z - a[ZEPHYRUM].z;
        f32 d = (f32)sqrt((f64)(x * x + z * z));

        meta = d > RECESSUS_AB ? (d - RECESSUS_AB) * RECESSUS_PER
            : 0.0f;
    }
    cursus->recessus += (meta - cursus->recessus) * 0.08f;
}

/* solum a latere: idem ac _hypogeum_agere */
interior vacuum
_saltum_agere (
                    Cursus* cursus,
    constans PugnaVoluntas* voluntates)
{
    HarenaSaltus* s        = cursus->saltus;
      PugnaMores  mores    = _mores_saltus(cursus);
             b32  petitur  = FALSUM;
             i32  latitudo;
             i32  altitudo;
             i32  k;

    per (k = ZEPHYRUM; k < cursus->pugna.athletarum; k++)
    {
        petitur = petitur || (voluntates[k].ictus
            && !cursus->prior.athletae[k].prior_ictus);
    }
    pictrix_magnitudo(cursus->fenestra.pro.pictrix, &latitudo,
        &altitudo);
    harena_saltus_gradi(s, &cursus->pugna, &mores, voluntates,
        harena_saltus_dimidium(s, (f32)latitudo / (f32)(altitudo
            > ZEPHYRUM ? altitudo : I)));
    cursus->adventus++;
    harena_saltus_picturam_gradui(cursus->saltus_pictura);
    si (harena_saltus_peractum(s))
    {
        HarenaViaticum v;

        /* amuleta et corda addita hypogeum interim servavit */
        cursus->in_saltu = FALSUM;
        harena_hypogeum_viaticum(&cursus->hypogeum, &cursus->pugna, &v);
        v.profunditas = s->profunditas + I;
        si (!harena_hypogeum_ex_viatico(&cursus->hypogeum,
            &cursus->pugna, &cursus->mores, &cursus->incolarum, &v))
        {
            cursus->fractum = VERUM;
        }
        _picturam_novam(cursus);
        redde;
    }
    si (cursus->pugna.exitus != PUGNA_PERDITA)
    {
        redde;
    }
    cursus->finis_gradus++;
    si (cursus->finis_gradus > FINIS_GRADUS && petitur)
    {
        harena_saltus_resurgere(s, &cursus->pugna, &mores);
        cursus->finis_gradus = ZEPHYRUM;
    }
}

interior vacuum
_hypogeum_agere (
                   Cursus* cursus,
    constans PugnaVoluntas* voluntates)
{
    s32 profunditas  = cursus->hypogeum.solum.profunditas;
    b32 petitur      = FALSUM;       /* ab ullo, ictu novo */
    i32 k;

    per (k = ZEPHYRUM; k < cursus->pugna.athletarum; k++)
    {
        petitur = petitur || (voluntates[k].ictus
            && !cursus->prior.athletae[k].prior_ictus);
    }
    si (   cursus->hypogeum.transitus == I
        && harena_saltus_solum_est(cursus->visus.saltus_per,
            profunditas + I)
        && _saltum_incipere(cursus, profunditas + I))
    {
        /* hypogeum in fine scalae exspectat */
        _picturam_novam(cursus);
        redde;
    }
    cursus->hypogeum.castra = cursus->mercium.castra;
    harena_merces_ante(&cursus->merces, &cursus->mercium,
        &cursus->hypogeum, &cursus->pugna);
    harena_hypogeum_gradi(&cursus->hypogeum, &cursus->pugna,
        &cursus->mores, &cursus->incolarum, voluntates, PUGNA_DT);
    harena_merces_post(&cursus->merces, &cursus->mercium,
        &cursus->hypogeum, &cursus->pugna, &cursus->mores, voluntates,
        cursus->prior.athletae, PUGNA_DT);
    cursus->adventus++;
    _recessum_curare(cursus);
    si (cursus->hypogeum.solum.profunditas != profunditas)
    {
        _picturam_novam(cursus);
    }
    si (cursus->pugna.exitus != PUGNA_PERDITA)
    {
        redde;
    }
    cursus->finis_gradus++;
    si (cursus->finis_gradus > FINIS_GRADUS && petitur)
    {
        si (!harena_hypogeum_resurgere(&cursus->hypogeum,
            &cursus->pugna, &cursus->mores, &cursus->incolarum))
        {
            cursus->fractum = VERUM;
        }
        harena_merces_cadere(&cursus->merces, &cursus->mercium);
        /* idem ictus in pugna nova non ferit */
        cursus->pugna.athletae[ZEPHYRUM].prior_ictus  = VERUM;
        cursus->pugna.athletae[I].prior_ictus         = VERUM;
        _picturam_novam(cursus);
    }
}

/* gradus unus; FALSUM si acta finita sunt */
interior b32
_gradum_agere (
    Cursus* cursus)
{
    PugnaVoluntas voluntates[PUGNA_ATHLETAE];
              b32 dantur  = VERUM;
      HarenaMores visus   = _visus(cursus);
              i32 k;

    memset(voluntates, ZEPHYRUM, magnitudo(voluntates));
    si (cursus->acta_dantur)
    {
        si (!_iussa_actorum(cursus))
        {
            cursus->fractum = VERUM;
            redde FALSUM;
        }
        dantur = harena_acta_proxima(&cursus->acta, voluntates);
    }
    alioquin
    {
        per (k = ZEPHYRUM; k < cursus->athletarum; k++)
        {
            voluntates[k] = _voluntas(cursus, k);
        }
    }
    si (!dantur)
    {
        redde FALSUM;
    }
    si (   cursus->inscribitur && !harena_acta_addere(
        &cursus->inscripta, voluntates))
    {
        fprintf(stderr, "harena: recording is full\n");
        cursus->inscribitur = FALSUM;
    }
    (vacuum)constitutio_ligata_scribere(cursus->tabula, FALSUM);
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        cursus->pugna.athletae[k].portata
            = cursus->visus.portata[cursus->persona[k]];
    }
    cursus->prior = cursus->pugna;
    si (cursus->in_saltu)
    {
        _saltum_agere(cursus, voluntates);
    }
    alioquin si (cursus->in_hypogeo)
    {
        _hypogeum_agere(cursus, voluntates);
        harena_hypogeum_picturam_gradui(cursus->hypogei_pictura,
            &cursus->hypogeum);
    }
    alioquin si (cursus->in_gigante)
    {
        gigas_gradi(&cursus->gigas, &cursus->pugna, &cursus->mores,
            &cursus->gigantis, voluntates, PUGNA_DT);
        _recessum_curare(cursus);
    }
    alioquin
    {
        pugna_gradi(&cursus->pugna, &cursus->mores, voluntates,
            PUGNA_DT);
    }
    harena_picturam_gradui(cursus->pictura, &cursus->pugna,
        &cursus->mores, &visus);
    harena_sonum_gradui(&cursus->sonus, &cursus->pugna);
    si (cursus->in_hypogeo)
    {
        _gigantem_hypogei_curare(cursus, &visus);
        si (!cursus->in_saltu)
        {
            _merces_sonare(cursus);
        }
    }
    si (cursus->in_gigante)
    {
        harena_gigas_picturam_gradui(cursus->gigantis_pictura,
            cursus->pictura, &cursus->gigas, &cursus->pugna,
            &cursus->gigantis, &visus);
        harena_sonum_gigantis(&cursus->sonus, &cursus->gigas);
    }
    si (   !cursus->in_hypogeo
        && cursus->pugna.exitus != PUGNA_PUGNATUR)
    {
        si (   cursus->finis_gradus == ZEPHYRUM
            && cursus->pugna.exitus == PUGNA_VICTA)
        {
            cursus->victoriae++;
        }
        cursus->finis_gradus++;
        si (   !cursus->acta_dantur && !cursus->automaton
            && cursus->finis_gradus > FINIS_GRADUS
            && ((voluntates[ZEPHYRUM].ictus
            && !cursus->prior.athletae[ZEPHYRUM].prior_ictus)
            || (voluntates[I].ictus
            && !cursus->prior.athletae[I].prior_ictus)))
        {
            _incipere(cursus);
            /* idem ictus in pugna nova non ferit */
            cursus->pugna.athletae[ZEPHYRUM].prior_ictus = FALSUM;
        }
    }
    redde VERUM;
}

/* clavis tenta: statim, deinde post moram celeriter */
interior b32
_repetita (
    Cursus* cursus,
       i32  actio,
       b32* ulla)
{
    Ligamina* l = &cursus->fenestra.ligamina;

    si (ligamina_ictum(l, actio))
    {
        cursus->tenta_gradus  = ZEPHYRUM;
        *ulla                 = VERUM;
        redde VERUM;
    }
    si (!ligamina_tenta(l, actio))
    {
        redde FALSUM;
    }
    *ulla = VERUM;
    redde cursus->tenta_gradus > REPETITIO_MORA
        && cursus->tenta_gradus % REPETITIO_GRADUS == ZEPHYRUM;
}

interior vacuum
_tabellam_curare (
    Cursus* cursus)
{
    ConstitutioTabella* t        = &cursus->tabella;
              Ligamina* l        = &cursus->fenestra.ligamina;
                   b32  ulla     = FALSUM;
                   b32  mutatum  = FALSUM;
             character  linea[IUSSUM_MAXIMUM];

    si (_repetita(cursus, HARENA_ACTIO_DEORSUM, &ulla))
    {
        constitutio_tabella_movere(t, I);
    }
    si (_repetita(cursus, HARENA_ACTIO_SURSUM, &ulla))
    {
        constitutio_tabella_movere(t, -I);
    }
    si (_repetita(cursus, HARENA_ACTIO_DEXTRORSUM, &ulla))
    {
        mutatum = constitutio_tabella_mutare(t, I, _nunc(),
            cursus->piscina);
    }
    si (_repetita(cursus, HARENA_ACTIO_SINISTRORSUM, &ulla))
    {
        mutatum = constitutio_tabella_mutare(t, -I, _nunc(),
            cursus->piscina);
    }
    /* partes: K et J, B et X */
    si (ligamina_ictum(l, HARENA_ACTIO_FUGA))
    {
        constitutio_tabella_saltare(t, I);
    }
    si (ligamina_ictum(l, HARENA_ACTIO_ICTUS))
    {
        constitutio_tabella_saltare(t, -I);
    }
    si (   ligamina_ictum(l, HARENA_ACTIO_ORDINARIUS)
        || ligamina_ictum(l, HARENA_ACTIO_PERSONA))
    {
        mutatum = constitutio_tabella_ordinare(t, _nunc(),
            cursus->piscina);
    }
    (vacuum)ligamina_ictum(l, HARENA_ACTIO_SALTUS);
    cursus->tenta_gradus = ulla ? cursus->tenta_gradus + I : ZEPHYRUM;
    si (mutatum)
    {
        sprintf(linea, "pone %s", t->mutata);
        _iussum_inscribere(cursus, linea);
        (vacuum)constitutio_ligata_scribere(cursus->tabula, FALSUM);
    }
}

/* numerus ipsam eligit, ceterae proximam aut priorem. Acta personam
 * suam ferunt */
interior vacuum
_personam_eligere (
    Cursus* cursus)
{
    Ligamina* l        = &cursus->fenestra.ligamina;
         i32  persona  = cursus->persona[ZEPHYRUM];
         b32  mutata   = FALSUM;
         i32  k;

    si (ligamina_ictum(l, HARENA_ACTIO_PERSONA))
    {
        persona  = persona + I;
        mutata   = VERUM;
    }
    si (ligamina_ictum(l, HARENA_ACTIO_PERSONA_PRIOR))
    {
        persona  = persona + HARENAE_PERSONAE - I;
        mutata   = VERUM;
    }
    per (k = ZEPHYRUM; k < HARENAE_PERSONAE; k++)
    {
        si (ligamina_ictum(l, (i32)HARENA_ACTIO_PERSONA_I + k))
        {
            persona  = k;
            mutata   = VERUM;
        }
    }
    si (mutata && !cursus->acta_dantur)
    {
        _personam_ponere(cursus, ZEPHYRUM, persona);
    }
}

/* lusor secundus: accessus, abitus, persona, pausa */
interior vacuum
_socium_curare (
    Cursus* cursus)
{
    HarenaFenestra* f      = &cursus->fenestra;
          Ligamina* l      = &f->secunda;
               b32  novus  = ligamina_ictum(l, HARENA_ACTIO_PERSONA);
               b32  priorem = ligamina_ictum(l,
                   HARENA_ACTIO_PERSONA_PRIOR);
               b32 pausam  = ligamina_ictum(l, HARENA_ACTIO_PAUSA);
               b32 abit    = ligamina_ictum(l, HARENA_ACTIO_TABELLA);

    f->socius_licet = _duo_licent(cursus) && !cursus->acta_dantur
        && !cursus->automaton && cursus->athletarum < II;
    si (f->abest)
    {
        f->abest              = FALSUM;
        cursus->socius_abest  = VERUM;
        cursus->pausa         = VERUM;
    }
    si (f->accessit)
    {
        f->accessit    = FALSUM;
        cursus->pausa  = FALSUM;
        si (cursus->athletarum < II)
        {
            _personam_inscribere(cursus, I);
            _socium_ponere(cursus, VERUM);
        }
        cursus->socius_abest = FALSUM;
    }
    si (   cursus->athletarum < II || cursus->tabella_patet
        || cursus->acta_dantur)
    {
        redde;
    }
    si (pausam)
    {
        cursus->pausa = !cursus->pausa;
    }
    si (novus || priorem)
    {
        _personam_ponere(cursus, I, cursus->persona[I] + (novus ? I
            : HARENAE_PERSONAE - I));
    }
    /* primus sine moderamine redeunte pergit */
    si (   (cursus->pausa && abit) || (cursus->socius_abest
        && !cursus->pausa))
    {
        _socium_ponere(cursus, FALSUM);
    }
    si (cursus->pausa)
    {
        (vacuum)ligamina_ictum(l, HARENA_ACTIO_ICTUS);
        (vacuum)ligamina_ictum(l, HARENA_ACTIO_SALTUS);
        (vacuum)ligamina_ictum(l, HARENA_ACTIO_FUGA);
    }
}

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
    HarenaFenestra* f = &cursus->fenestra;

    si (!harena_fenestra_curare(f) || cursus->exeundum)
    {
        redde FALSUM;
    }
    si (f->focus_amissus)
    {
        f->focus_amissus  = FALSUM;
        cursus->pausa     = cursus->pausa || (f->initus
            && !cursus->automaton);
    }
    si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_TABELLA))
    {
        cursus->tabella_patet  = !cursus->tabella_patet
            && !cursus->socius_abest;
        cursus->pausa          = FALSUM;
    }
    si (cursus->tabella_patet)
    {
        si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_PAUSA))
        {
            cursus->tabella_patet = FALSUM;
        }
        _tabellam_curare(cursus);
        redde VERUM;
    }
    si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_PAUSA))
    {
        cursus->pausa = !cursus->pausa;
    }
    _socium_curare(cursus);
    _personam_eligere(cursus);
    si (   ligamina_ictum(&f->ligamina, HARENA_ACTIO_ITERUM)
        && !cursus->acta_dantur)
    {
        _incipere(cursus);
    }
    si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_EXI) && cursus->pausa)
    {
        redde FALSUM;
    }
    si (cursus->pausa)
    {
        /* bullae in pausa pressae post eam non valent */
        (vacuum)ligamina_ictum(&f->ligamina, HARENA_ACTIO_ICTUS);
        (vacuum)ligamina_ictum(&f->ligamina, HARENA_ACTIO_SALTUS);
        (vacuum)ligamina_ictum(&f->ligamina, HARENA_ACTIO_FUGA);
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

/* tempus verum: LX gradus per secundam, pictura quot schirmus vult */
interior vacuum
_ansa_vera (
               Cursus* cursus,
    constans Optiones* o)
{
    GradusAequi aequi;
            s64 ms;
            i32 gradus;

    gradus_aequi_initiare(&aequi, GRADUS_PER_SECUNDAM,
        GRADUS_PER_QUADRUM);
    horologium_ludi_initiare(&cursus->tempus, NIHIL, IV, NIHIL);
    horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
    dum (_iussa_curare(cursus) && !cursus->fractum)
    {
        b32 stat = cursus->pausa || cursus->tabella_patet;

        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            fenestra_expectare_eventus(cursus->fenestra.pro.fenestra,
                (Mora)horologium_ludi_mora(&cursus->tempus));
            perge;
        }
        si (stat)
        {
            aequi.reliquum  = ZEPHYRUM;
            gradus          = ZEPHYRUM;
        }
        alioquin
        {
            gradus = gradus_aequi_quot(&aequi, ms);
        }
        per (; gradus > ZEPHYRUM; gradus--)
        {
            si (!_gradum_agere(cursus))
            {
                cursus->exeundum = VERUM;
                frange;
            }
        }
        harena_sonum_curare(&cursus->sonus, ms);
        _pingere(cursus, stat ? 1.0f : gradus_aequi_pars(&aequi));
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
_ludere (
               Cursus* cursus,
    constans Optiones* o)
{
    StatuaFructus statuae[STATUAE];
           chorda bestiae[PUGNA_GENERA];
              i32 k;

    si (   !passus_fixus_initiare(&cursus->passus, XVI)
        || (o->capturae && !passus_fixus_capturas_legere(
            &cursus->passus, o->capturae)))
    {
        redde _usus();
    }
    cursus->captura.basis  = o->basis;
    cursus->automaton      = o->automaton;
    cursus->semen          = o->semen ? o->semen : I;
    cursus->athletarum         = o->duo && (o->hypogeum || o->gigas)
        ? II : I;
    cursus->semen_datum        = o->semen > ZEPHYRUM || o->fixus;
    cursus->ab_saltu           = o->saltus;
    cursus->saltus_primus      = o->solum ? o->solum : II;
    cursus->persona[ZEPHYRUM]  = harena_personam_invenire(o->persona);
    cursus->persona[I] = (cursus->persona[ZEPHYRUM] + I)
        % HARENAE_PERSONAE;
    cursus->persona_quadra = PERSONAE_QUADRA;
    si (   !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !harena_fenestra_aperire(&cursus->fenestra, cursus->piscina,
            "Harena", o->latitudo, o->altitudo, o->occulta, !o->fixus))
    {
        fprintf(stderr, "harena: cannot open a window with the"
            " graphics card\n");
        redde I;
    }
    /* secundus moderamen primum quod INITIO premitur capiet */
    cursus->fenestra.sedes.exspectat = cursus->athletarum > I;
    _numeros_aperire(cursus, o);
    _statuas_legere(cursus, o, statuae);
    bestiae[PUGNA_LIMAX] = filum_legere_totum(BESTIARUM_VIAE
        "/limax.stml", cursus->piscina);
    bestiae[PUGNA_SPORA] = filum_legere_totum(BESTIARUM_VIAE
        "/spora.stml", cursus->piscina);
    cursus->pictura = harena_pictura_creare(cursus->piscina, statuae,
        bestiae, &statuae[SPORAE_STATUA]);
    cursus->scriptura = tabula_pixelorum_creare_nuda(cursus->piscina,
        TABULAE_LATITUDO, TABULAE_ALTITUDO);
    cursus->inscribitur = o->inscribe && harena_acta_creare(
        &cursus->inscripta, cursus->piscina);
    si (cursus->in_hypogeo && cursus->pictura)
    {
        cursus->hypogei_pictura = harena_hypogeum_pictura_creare(
            cursus->piscina);
        cursus->mercium_pictura = harena_merces_pictura_creare(
            cursus->piscina);
        per (k = ZEPHYRUM; k < ASSECLAE_FORMAE; k++)
        {
            (vacuum)harena_merces_comitem_vestire(
                cursus->mercium_pictura, cursus->piscina,
                (AsseclaForma)k, statuae[COMITUM_STATUAE + k].statua);
        }
        cursus->saltus = (HarenaSaltus*)piscina_allocare_ordinatum(
            cursus->piscina, magnitudo(HarenaSaltus), VIII);
        cursus->saltus_pictura = harena_saltus_pictura_creare(
            cursus->piscina);
    }
    si ((cursus->in_gigante || cursus->in_hypogeo) && cursus->pictura)
    {
        cursus->gigantis_pictura = harena_gigas_pictura_creare(
            cursus->piscina, &statuae[GIGANTIS_STATUA],
            &statuae[SAXI_STATUA]);
        si (cursus->in_gigante)
        {
            harena_picturam_locum_ponere(cursus->pictura,
                harena_gigas_locare, cursus->gigantis_pictura);
        }
        alioquin si (cursus->gigantis_pictura)
        {
            harena_gigas_picturam_sine_conclavi(
                cursus->gigantis_pictura, VERUM);
        }
    }
    si (   !cursus->pictura || !cursus->scriptura
        || (cursus->in_hypogeo && (!cursus->hypogei_pictura
        || !cursus->mercium_pictura || !cursus->saltus
        || !cursus->saltus_pictura))
        || ((cursus->in_gigante || cursus->in_hypogeo)
        && !cursus->gigantis_pictura))
    {
        fprintf(stderr,
            "harena: cannot build the room (is %s there?)\n",
            BESTIARUM_VIAE);
        (vacuum)proscaenium_claudere(&cursus->fenestra.pro);
        redde I;
    }
    _incipere(cursus);
    si (   !o->saltus && (o->solum || o->cubiculum)
        && !_initium_ponere(cursus, o))
    {
        fprintf(stderr, "harena: no room called %s\n", o->cubiculum
            ? o->cubiculum : "");
        (vacuum)proscaenium_claudere(&cursus->fenestra.pro);
        redde II;
    }
    si (o->fixus)
    {
        _ansa_fixa(cursus, o);
    }
    alioquin
    {
        si (o->rogationes)
        {
            _portum_aperire(cursus, o->portus);
        }
        si (!harena_sonum_aperire(&cursus->sonus, cursus->piscina,
            o->res, o->volumen))
        {
            imprimere("harena: no sound\n");
        }
        _ansa_vera(cursus, o);
        harena_sonum_claudere(&cursus->sonus);
        rogationes_claudere(&cursus->rogationes);
    }
    si (   o->inscribe && !filum_scribere(o->inscribe,
        harena_acta_scribere(&cursus->inscripta, cursus->piscina)))
    {
        fprintf(stderr, "harena: cannot write %s\n", o->inscribe);
        cursus->fractum = VERUM;
    }
    imprimere("harena: finis: passus %u quadra %u unda %u exitus %d"
        " vita %d signatura %08x quadrum_medium_ms %.2f (praesentatio"
        " %.2f) maximum %ld\n", cursus->pugna.passus, cursus->quadra,
        cursus->pugna.unda, (integer)cursus->pugna.exitus,
        cursus->pugna.athletae[ZEPHYRUM].vita,
        pugna_signatura(&cursus->pugna),
        quadrorum_census_medium(&cursus->census),
        quadrorum_census_medium_praesentationis(&cursus->census),
        (longus)cursus->census.ms_maximum);
    si (cursus->in_hypogeo)
    {
        imprimere("harena: solum %d casus %d glandes %d\n",
            cursus->hypogeum.solum.profunditas,
            cursus->hypogeum.descensus, cursus->merces.peculium.nummi);
    }
    si (cursus->in_gigante)
    {
        imprimere("harena: gigas vita %d/%d gradus %u signatura %08x\n",
            cursus->gigas.vita, cursus->gigas.vita_summa,
            cursus->gigas.gradus, gigas_signatura(&cursus->gigas));
    }
    si (cursus->pugna.athletarum > I)
    {
        imprimere("harena: lusores II vita %d\n",
            cursus->pugna.athletae[I].vita);
    }
    (vacuum)proscaenium_claudere(&cursus->fenestra.pro);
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

    si (provenientia_respondere((s32)argc, argv, &provenientia_harena))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    si (o.rogare)
    {
        si (auscultator_rogare(o.portus, o.rogare, responsum,
            ROGATIONES_RESPONSUM * II) < ZEPHYRUM)
        {
            fprintf(stderr, "harena: no running harena answers\n");
            redde I;
        }
        imprimere("%s", responsum);
        redde ZEPHYRUM;
    }
    piscina  = piscina_generare_dynamicum("harena", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina = piscina;
    si (_tabulam_parare(cursus, &o) && _acta_legere(cursus, &o))
    {
        exitus = _ludere(cursus, &o);
    }
    si (cursus->numeri)
    {
        constitutio_acta_claudere(cursus->numeri);
    }
    si (cursus->volumen)
    {
        volumen_claudere(cursus->volumen);
    }
    si (cursus->tabula)
    {
        constitutio_destruere(cursus->tabula);
    }
    piscina_destruere(piscina);
    redde exitus;
}
