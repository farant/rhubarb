/* arca.c - bin/arca: volumina in situlam sigillata (arca-spec II.11;
 * arca-plan-2 T10). Hic solum argumenta, profilum, horreum, introitus
 * et exitus: mandata ipsa in lib/arca_instrumentum.c stant.
 *
 * Usus:
 *   arca -profilum P init
 *   arca -profilum P seal
 *   arca -profilum P snapshot
 *   arca -profilum P restore REPLICA VIA [-incarnatio I]
 *                                        [-sine-imagine]
 *   arca -profilum P verify [REPLICA] [-specimen N] [-acta]
 *   arca -profilum P status [REPLICA]
 *   arca -profilum P rotate
 *   arca -profilum P phrase
 *
 * Profilum = titulus (~/.rhubarb/arca/TITULUS.stml) aut via (continet
 * '/'); forma in arca_instrumentum.h. Credentiale in profilo horrei
 * stat, claves in filo anuli: profilum arcae nullum secretum tenet.
 *
 * PHRASIS: 'init' et 'phrase' eam SEMEL in exitum ordinarium scribunt
 * (linea "phrasis ...") et nusquam alibi; 'rotate' eam ex introitu
 * ordinario legit, 'restore' solum si filum anuli abest. Numquam in
 * argumentis.
 *
 * Exitus ordinarius: linea una per volumen. Monita et vitia singula
 * in exitum errorum. Exitus: 0 bene; I defectus aut vitium inventum;
 * II usus aut profilum.
 *
 * Aedificatio: ./tools/arca_struere.sh -> bin/arca. */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/arca.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "filum.h"
#include "horreum.h"
#include "horreum_cliens.h"
#include "arca_phrasis.h"
#include "arca_instrumentum.h"
#include "provenientia.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define PHRASIS_LINEA_MAXIMA  CCLVI
#define SPECIMEN_MAXIMUM      1000000L

interior vacuum
_usus (vacuum)
{
    fprintf(stderr,
        "usus: arca -profilum P MANDATUM ...\n"
        "  init                          arcam novam condere (phrasim"
        " semel monstrat)\n"
        "  seal                          volumina profili sigillare\n"
        "  snapshot                      sigillare et imaginem ponere\n"
        "  restore REPLICA VIA [-incarnatio I] [-sine-imagine]\n"
        "                                volumen ex situla in VIAM"
        " novam\n"
        "  verify [REPLICA] [-specimen N] [-acta]\n"
        "  status [REPLICA]\n"
        "  rotate                        magistram novam (phrasis ex"
        " introitu)\n"
        "  phrase                        phrasim novam (semel"
        " monstrat)\n"
        "profilum: titulus (~/.rhubarb/arca/TITULUS.stml) aut via\n"
        "exitus: 0 bene, 1 defectus aut vitium, 2 usus aut profilum\n");
}

/* titulus -> <domus>/.rhubarb/<genus>/TITULUS<cauda> */
interior constans character*
_via_tituli (
    constans character* titulus,
    constans character* domus,
    constans character* genus,
    constans character* cauda,
               Piscina* p)
{
    ChordaAedificator* a;

    si (strchr(titulus, '/') || !domus)
    {
        redde titulus;
    }
    a = chorda_aedificator_creare(p, CCLVI);
    chorda_aedificator_appendere_literis(a, domus);
    chorda_aedificator_appendere_literis(a, "/.rhubarb/");
    chorda_aedificator_appendere_literis(a, genus);
    chorda_aedificator_appendere_character(a, '/');
    chorda_aedificator_appendere_literis(a, titulus);
    chorda_aedificator_appendere_literis(a, cauda);
    redde chorda_ut_cstr(chorda_aedificator_finire(a), p);
}

nomen structura {
    constans character* positiones[II];
               integer  positionum;
    constans character* incarnatio;
                   i32  specimen;
                   b32  specimen_datum;
                   b32  acta;
                   b32  sine_imagine;
} Argumenta;

/* argumenta post mandatum; FALSUM = usus malus */
interior b32
_argumenta_legere (
      integer   argc,
    character** argv,
    Argumenta*  a)
{
    integer i;

    memset(a, ZEPHYRUM, magnitudo(*a));
    per (i = IV; i < argc; i++)
    {
        si (strcmp(argv[i], "-acta") == ZEPHYRUM)
        {
            a->acta = VERUM;
        }
        alioquin si (strcmp(argv[i], "-sine-imagine") == ZEPHYRUM)
        {
            a->sine_imagine = VERUM;
        }
        alioquin si (strcmp(argv[i], "-incarnatio") == ZEPHYRUM)
        {
            si (i + I >= argc || a->incarnatio)
            {
                redde FALSUM;
            }
            a->incarnatio = argv[++i];
        }
        alioquin si (strcmp(argv[i], "-specimen") == ZEPHYRUM)
        {
            character* finis = NIHIL;
               longus  n;

            si (i + I >= argc || a->specimen_datum)
            {
                redde FALSUM;
            }
            i++;
            si (argv[i][ZEPHYRUM] < '0' || argv[i][ZEPHYRUM] > '9')
            {
                redde FALSUM;
            }
            n = strtol(argv[i], &finis, X);
            si (   !finis || *finis != '\0' || n < ZEPHYRUM
                || n > SPECIMEN_MAXIMUM)
            {
                redde FALSUM;
            }
            a->specimen        = (i32)n;
            a->specimen_datum  = VERUM;
        }
        alioquin si (argv[i][ZEPHYRUM] == '-')
        {
            redde FALSUM;
        }
        alioquin
        {
            si (a->positionum >= II)
            {
                redde FALSUM;
            }
            a->positiones[a->positionum++] = argv[i];
        }
    }
    redde VERUM;
}

interior b32
_replica_bona (
    constans character* replica)
{
    size_t k;

    si (strlen(replica) != (size_t)XXVI)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < (size_t)XXVI; k++)
    {
        si (!(   (replica[k] >= '0' && replica[k] <= '9')
              || (replica[k] >= 'A' && replica[k] <= 'Z')))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* argumenta mandato congruunt? */
interior b32
_usus_bonus (
       constans character* mandatum,
       constans Argumenta* a)
{
    b32 optiones = a->incarnatio || a->specimen_datum || a->acta
                   || a->sine_imagine;

    si (   strcmp(mandatum, "init")     == ZEPHYRUM
        || strcmp(mandatum, "seal")     == ZEPHYRUM
        || strcmp(mandatum, "snapshot") == ZEPHYRUM
        || strcmp(mandatum, "rotate")   == ZEPHYRUM
        || strcmp(mandatum, "phrase")   == ZEPHYRUM)
    {
        redde a->positionum == ZEPHYRUM && !optiones;
    }
    si (strcmp(mandatum, "restore") == ZEPHYRUM)
    {
        redde a->positionum == II && !a->specimen_datum && !a->acta
            && _replica_bona(a->positiones[ZEPHYRUM])
            && (!a->incarnatio || _replica_bona(a->incarnatio));
    }
    si (strcmp(mandatum, "verify") == ZEPHYRUM)
    {
        redde a->positionum <= I && !a->incarnatio && !a->sine_imagine
            && (a->positionum == ZEPHYRUM || (!a->acta && _replica_bona(
                a->positiones[ZEPHYRUM])));
    }
    si (strcmp(mandatum, "status") == ZEPHYRUM)
    {
        redde a->positionum <= I && !optiones
            && (a->positionum == ZEPHYRUM || _replica_bona(
                a->positiones[ZEPHYRUM]));
    }
    redde FALSUM;
}

/* lineam unam ex introitu ordinario in 'linea' (sine fine lineae).
 * SECRETUM: crude legitur, numquam per lectiones; vocator delet. */
interior b32
_phrasim_legere (
    character* linea,
      integer  mensura)
{
    size_t n;

    si (isatty(ZEPHYRUM))
    {
        fprintf(stderr, "phrasis: ");
        fflush(stderr);
    }
    si (!fgets(linea, mensura, stdin))
    {
        linea[ZEPHYRUM] = '\0';
        redde FALSUM;
    }
    n = strlen(linea);
    dum (n > ZEPHYRUM && (linea[n - I] == '\n' || linea[n - I] == '\r'))
    {
        linea[--n] = '\0';
    }
    redde n > ZEPHYRUM;
}

interior vacuum
_scribere (
      FILE* rivus,
    chorda  textus)
{
    si (textus.mensura > ZEPHYRUM)
    {
        fwrite(textus.datum, I, (size_t)textus.mensura, rivus);
    }
}

/* phrasim canonicam in forma monstranda scribere, deinde utramque
 * delere */
interior vacuum
_phrasim_monstrare (
    character* canonica,
      Piscina* p)
{
    chorda forma = arca_phrasim_monstrare(canonica, p);

    si (forma.mensura > ZEPHYRUM)
    {
        imprimere("phrasis ");
        _scribere(stdout, forma);
        imprimere("\n");
        fprintf(stderr,
            "arca: phrasis supra SEMEL monstratur et nusquam servatur:"
            " scribe eam in kit\n");
        memset(forma.datum, ZEPHYRUM, (size_t)forma.mensura);
    }
    memset(canonica, ZEPHYRUM, ARCA_PHRASIS_MENSURA);
}

interior s32
_mandatum (
       ArcaInstrumentum* instrumentum,
     constans character* mandatum,
     constans Argumenta* a,
                Piscina* p)
{
    constans ArcaProfilum* profilum = instrumentum->profilum;
                character  canonica[ARCA_PHRASIS_MENSURA];
                character  linea[PHRASIS_LINEA_MAXIMA];
                   chorda  replica;
                   chorda  vacua;
                      s32  exitus;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    replica        = a->positionum > ZEPHYRUM
        && strcmp(mandatum, "restore") != ZEPHYRUM
        ? chorda_ex_literis(a->positiones[ZEPHYRUM], p) : vacua;
    memset(canonica, ZEPHYRUM, magnitudo(canonica));
    memset(linea, ZEPHYRUM, magnitudo(linea));

    si (strcmp(mandatum, "init") == ZEPHYRUM)
    {
        exitus = arca_instrumentum_condere(instrumentum, canonica, p);
        si (exitus == ARCA_EXITUS_BENE)
        {
            _scribere(stdout, chorda_aedificator_spectare(
                instrumentum->exitus));
            chorda_aedificator_reset(instrumentum->exitus);
            _phrasim_monstrare(canonica, p);
        }
        redde exitus;
    }
    si (strcmp(mandatum, "phrase") == ZEPHYRUM)
    {
        exitus = arca_instrumentum_phrasim(instrumentum, canonica, p);
        si (exitus == ARCA_EXITUS_BENE)
        {
            _scribere(stdout, chorda_aedificator_spectare(
                instrumentum->exitus));
            chorda_aedificator_reset(instrumentum->exitus);
            _phrasim_monstrare(canonica, p);
        }
        redde exitus;
    }
    si (strcmp(mandatum, "seal") == ZEPHYRUM)
    {
        redde arca_instrumentum_sigillare(instrumentum, p);
    }
    si (strcmp(mandatum, "snapshot") == ZEPHYRUM)
    {
        redde arca_instrumentum_imaginem(instrumentum, p);
    }
    si (strcmp(mandatum, "verify") == ZEPHYRUM)
    {
        redde arca_instrumentum_verificare(instrumentum, replica,
            a->specimen, a->acta, p);
    }
    si (strcmp(mandatum, "status") == ZEPHYRUM)
    {
        redde arca_instrumentum_statum(instrumentum, replica, p);
    }
    si (strcmp(mandatum, "rotate") == ZEPHYRUM)
    {
        si (!_phrasim_legere(linea, (integer)magnitudo(linea)))
        {
            fprintf(stderr,
                "arca rotate: phrasis ex introitu ordinario"
                " poscitur\n");
            redde ARCA_EXITUS_USUS;
        }
        exitus = arca_instrumentum_magistram(instrumentum,
            chorda_ex_buffer((i8*)linea, (i32)strlen(linea)), p);
        memset(linea, ZEPHYRUM, magnitudo(linea));
        redde exitus;
    }
    si (strcmp(mandatum, "restore") == ZEPHYRUM)
    {
        chorda phrasis = vacua;

        si (!profilum->anulus || !filum_existit(profilum->anulus))
        {
            si (!_phrasim_legere(linea, (integer)magnitudo(linea)))
            {
                fprintf(stderr,
                    "arca restore: filum anuli abest: phrasis ex"
                    " introitu ordinario poscitur\n");
                redde ARCA_EXITUS_USUS;
            }
            phrasis = chorda_ex_buffer((i8*)linea, (i32)strlen(linea));
        }
        exitus = arca_instrumentum_restituere(instrumentum,
            chorda_ex_literis(a->positiones[ZEPHYRUM], p),
            a->positiones[I], a->incarnatio ? chorda_ex_literis(
            a->incarnatio, p) : vacua, a->sine_imagine, phrasis, p);
        memset(linea, ZEPHYRUM, magnitudo(linea));
        redde exitus;
    }
    redde ARCA_EXITUS_USUS;
}

externus constans ProvenientiaRelatio provenientia_arca;

s32
principale (
      integer   argc,
    character** argv)
{
               Piscina* p;
               Horreum* h;
          HorreumError  e;
          ArcaProfilum  profilum;
      ArcaInstrumentum  instrumentum;
             Argumenta  argumenta;
                chorda  causa;
    constans character* domus = getenv("HOME");
                   s32  exitus;

    si (provenientia_respondere((s32)argc, argv, &provenientia_arca))
    {
        redde ZEPHYRUM;
    }
    si (   argc < IV || strcmp(argv[I], "-profilum") != ZEPHYRUM
        || !_argumenta_legere(argc, argv, &argumenta)
        || !_usus_bonus(argv[III], &argumenta))
    {
        _usus();
        redde ARCA_EXITUS_USUS;
    }
    p = piscina_generare_dynamicum("arca", (memoriae_index)(LXIV
        * MXXIV));
    si (!arca_profilum_legere(_via_tituli(argv[II], domus, "arca",
        ".stml", p), domus, &profilum, &causa, p))
    {
        fprintf(stderr, "arca: %.*s\n", (integer)causa.mensura,
            (constans character*)causa.datum);
        piscina_destruere(p);
        redde ARCA_EXITUS_USUS;
    }
    h = horreum_ex_tabella(_via_tituli(chorda_ut_cstr(profilum.horreum,
        p), domus, "horreum", ".clavis", p), &e, p);
    si (!h)
    {
        fprintf(stderr, "arca: profilum horrei: %.*s\n",
            (integer)e.nuntius.mensura,
            (constans character*)e.nuntius.datum);
        piscina_destruere(p);
        redde ARCA_EXITUS_USUS;
    }
    horreum_cliens_parare(h, NIHIL, p);

    memset(&instrumentum, ZEPHYRUM, magnitudo(instrumentum));
    instrumentum.profilum  = &profilum;
    instrumentum.horreum   = h;
    instrumentum.exitus    = chorda_aedificator_creare(p, DXII);
    instrumentum.monita    = chorda_aedificator_creare(p, DXII);
    instrumentum.nunc      = (MomentumSec)time(NIHIL);

    exitus = _mandatum(&instrumentum, argv[III], &argumenta, p);
    _scribere(stdout, chorda_aedificator_spectare(instrumentum.exitus));
    _scribere(stderr, chorda_aedificator_spectare(instrumentum.monita));
    si (exitus == ARCA_EXITUS_USUS)
    {
        _usus();
    }
    horreum_claudere(h);
    piscina_destruere(p);
    redde exitus;
}
