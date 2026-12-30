/* officina_machinula.c - Machinula: interpres medullae (M2b)
 *
 * Ansa dispensationis: commutatio in operatione; verba registrorum
 * 64-bit; CANONICUM-IN-SCRIPTURA (vide caput). Arithmetica integralis
 * in i64 INSIGNATO fit (involutio definita), tum canonicatur;
 * divisio/residuum signum discernunt (divisio per zephyrum = halitus
 * honestus). Gyrus dexter signatus arithmeticus est (arm64/clang;
 * C89 implementation-defined - electio notata).
 *
 * Tabulata (frames) in area stivae regionis: [registra][arcae...];
 * cursor per tabulatum restauratur in redde. Probatio spatii in
 * vocare ET in arca.
 *
 * Aedificata: tabula statica; ligatio in creare (decipulae notae ->
 * AEDIFICATUM in situ); CANALIS UNUS _aedificatum_vocare (sedes
 * memoriae/reddendi v2). Formator: ambulatio directivarum, quaeque
 * per snprintf hospitis emittitur (%s manualiter - sine limite
 * longitudinis); %.*s / latitudo * sustentae.
 */

#include "postulata_posix.h"
#include "officina_systema_windows.h"   /* ANTE latina.h */
#include "officina_machinula.h"
#include "officina_effugium.h"
#include "officina_dorsum.h"
#include "lectiones.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <errno.h>
#include <time.h>
#include <sys/stat.h>
#include <signal.h>
#include <fcntl.h>
#ifndef _WIN32
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <dirent.h>
#include <poll.h>
#endif

/* AEDIFICATA PER HOSPITEM (M6 II.5, decretum D3). Bibliotheca C
 * Microsoft XII nomina POSIX eodem nomine et sensu fert (cl mensum:
 * getcwd, rmdir, unlink, getpid, open, close, read, write, dup2,
 * chmod, stat, mkdir) - pontes eorum communes sunt, formae
 * argumentorum solae differunt (infra). XXI nominibus responsum non
 * habet (NOMINA_POSIX_SOLA): pontes et lineae tabulae eorum sub
 * '#ifndef _WIN32' stant, ergo in Windows ABSUNT - programma quod
 * tale vocat ut decipula nectitur et NOMINE sistitur ('decipula
 * vocata: fork'), numquam tacite. Nihil hic aemulatur. */
#ifdef _WIN32
nomen integer mode_t;
/* mkdir Microsoft modum non accipit */
#define HOSPES_MKDIR(via, modus)  mkdir(via)
/* numeri read / write 'unsigned int' sunt, getcwd 'int': numerus
 * maior ad INT_MAX premitur (lectio brevior licita est) */
#define HOSPES_NUMERUS_IO(n) \
    (((n) > (memoriae_index)2147483647UL) \
        ? (insignatus integer)2147483647UL : (insignatus integer)(n))
#define HOSPES_NUMERUS_VIAE(n) \
    (((n) > (memoriae_index)2147483647UL) \
        ? (integer)2147483647L : (integer)(n))
#else
#define HOSPES_MKDIR(via, modus)  mkdir((via), (modus))
#define HOSPES_NUMERUS_IO(n)      (n)
#define HOSPES_NUMERUS_VIAE(n)    (n)
#endif

#define ANULUS_MENSURA        4096
#define ANULUS_LARVA          (ANULUS_MENSURA - 1)
#define ARGUMENTA_MAXIMA      32
#define STIVA_MARGO           256   /* octeti custodiae in vocare */
#define ANSAE_MAXIMAE         64    /* plagulae apertae simul */

/* ops privatae machinulae: valores post MEDULLA_OP_NUMERUS, solum
 * in exemplari congelato (numquam textuales, numquam in IR ipso).
 * Sedes numeratorum pro his in acie numeri_op reservantur. */
#define MACHINULA_OP_FLUXUS_CUSTOS  (MEDULLA_OP_NUMERUS)
#define MACHINULA_OP_PAUSA          (MEDULLA_OP_NUMERUS + 1)
#define MACHINULA_OPS_PRIVATAE      2


/* ==================================================
 * Typi interni
 * ================================================== */

/* congelatio plana (M3 chunk I): exemplar machinulae proprium
 * instructionum functionis - IR immutabile manet (DECISUS
 * conexionis); ordo = ambulatio canonica medullae (PACTUM in
 * officina_medulla.h). blocci_initia: blocci_numerus + I introitus,
 * stricte crescentia (ultimus = numerus totus); scopi ramorum per
 * eam transferuntur. Post bloccum non-terminatum custos fluxus
 * inseritur - semantica "fluxus extra bloccum" hodierna servata
 * (corpus semper terminatum manet 1:1 cum ambulatione canonica). */
nomen structura {
    MedullaInstructio* instructiones;   /* contiguae; NON-constans:
                                         * puncta hoc exemplar
                                         * patchant (M3 chunk 4) */
                             i32  numerus;
                    constans i32* blocci_initia;
                             i32  blocci_numerus;
       constans MedullaOperandum* operanda;        /* acies plana */
    constans MedullaTypusLiminis* operanda_typi; /* parallela (B4) */
                             i32  operanda_numerus;
    /* arcae (M5 E14): locellus staticus per instructionem arca -
     * offset intra regionem arcarum tabulati (parallela
     * instructionibus; -I = non arca aut magnitudo non immediata);
     * NIHIL si functio arcam nullam habet */
                    constans s32* arcae_offset;
                  memoriae_index  arcae_magnitudo;
                  memoriae_index  arcae_ordinatio;
} FunctioPlana;

nomen structura {
    s32 functio_index;
    i32 instructio;                /* index planus */
    s32 op_originalis;
} MachinulaPunctum;

nomen structura {
    constans MedullaFunctio* functio;
    constans FunctioPlana*   plana;
    s32            modulus_index;
    i32            instructio;      /* index PLANUS proximae */
    i64*           registra;
    memoriae_index basis_stivae;    /* cursor restaurandus in redde */
    memoriae_index basis_arcarum;   /* regio arcarum (M5 E14) */
    s32            destinatio_vocantis;   /* registrum vocantis; -I */
    b32            nativum;         /* ex catena x29 codicis nativi
                                     * restitutum (T9): relatio id
                                     * '[nativum]' signat */
    i64 series;          /* numerus impulsus, numquam
                                     * iteratus (M5b I.1): longjmp
                                     * tabulatum SUUM inde agnoscit */
} Tabulatum;

nomen structura {
    constans MedullaFunctio* functio;
    constans FunctioPlana*   plana;
    s32 modulus_index;
    i32 instructio;                 /* index planus */
} AnulusFigura;

/* directorium apertum (M5b I.2). Nodus HOSPITIS (piscina; programma
 * eum scribere nequit): ansa quam programma tenet = inscriptio
 * blocci REGIONIS in quem readdir introitum hospitis exscribit
 * (sub custodia legibilis). */
nomen structura DirectoriumApertum {
#ifndef _WIN32
                           DIR* hospes;     /* NIHIL = nodus liber */
#else
                        vacuum* hospes;     /* in Windows semper NIHIL */
#endif
                        vacuum* bloccus;    /* structura dirent */
    structura DirectoriumApertum* proximum;
} DirectoriumApertum;

/* inventio aperta (M6 2b.3): ansa FindFirstFileA hospitis quam
 * machinula dedit. Programma valorem ansae ipsum tenet; FindNextFileA
 * et FindClose ansam solum in hac catena inventam accipiunt, et
 * machinula finiens relictas claudit. */
nomen structura InventioAperta {
                      vacuum* hospes;      /* NIHIL = nodus liber */
    structura InventioAperta* proximum;
} InventioAperta;

/* res Windows notata (M6 2b.6): valor ansae hospitis quam machinula
 * dedit, aut inscriptio indicis attributorum. 0 = nodus liber */
nomen structura NodusWindows {
                       i64 valor;
    structura NodusWindows* proximum;
} NodusWindows;

/* M5b II.7b: valor getenv in regionem exscriptus. Valor hospitis
 * EXTRA regionem habitat (sub custodia illegibilis); bloccus per
 * titulum servatur - valor immutatus monstratorem EUNDEM reddit,
 * mutatus bloccum novum (vetus non liberatur: programma eum adhuc
 * tenere potest). */
nomen structura AmbitusExscriptus {
                       character* titulus;    /* in piscina */
                       character* bloccus;    /* in regione */
    structura AmbitusExscriptus* proximum;
} AmbitusExscriptus;

nomen b32 (*MachinulaPons)(Machinula* machinula,
    constans i64* argumenta, s32 numerus, i64* fructus);

structura Machinula {
      Piscina* piscina;
      Conexio* conexio;
        Regio* regio;
          Xar* tabulata;             /* Tabulatum valore */
    Tabulatum* tabulatum_summum;    /* cacumen tabulatorum (monstra-
                                     * tores Xar stabiles trans
                                     * appends - Correctio 07-02) */
    FunctioPlana* planae;           /* parallelae tabulae functionum
                                     * conexionis (index descriptoris) */
    i32       planae_numerus;
    Xar*      puncta;               /* MachinulaPunctum valore (M3) */
    Xar*      lineae_modulorum;     /* MedullaLineae* (NIHIL licet) */
    i8*       stiva_basis;
    memoriae_index stiva_magnitudo;
    memoriae_index stiva_cursor;
    memoriae_index stiva_praestita;   /* speculum signi regionis */
    /* halitus */
       b32 currens;
       s32 halitus_genus;
       s64 halitus_codex;
    chorda halitus_nuntius;
    /* anulus volatus (SEMPER activus) */
    AnulusFigura anulus[ANULUS_MENSURA];
             i64 anulus_cursor;
    /* numeratores */
    i64       numeri_op[MEDULLA_OP_NUMERUS + MACHINULA_OPS_PRIVATAE];
    i64       summa_instructionum;
    i64       numerus_vocationum;
    i64       numerus_aedificatorum;
    memoriae_index apex_stivae;
    /* cellae externae captae */
    s64* cella_errno;          /* NIHIL licet */
    /* ansae plagularum (M2d): 0/1/2 = flumina norma (DECISUS Q1),
     * 3+ = plagulae fopen; locelli NIHIL liberi (fclose vacat).
     * M4b: locelli 0/1/2 redirectiones facultativae (ansam_ponere -
     * sutura capturae); NIHIL = flumen hospitis ordinarium. */
    FILE* ansae[ANSAE_MAXIMAE];
    /* M4b: vexilla recusationum sessionis (0 = omnia licita) */
    i32 recusationes;
    /* M5 T7: dorsum nativum huius machinulae (NIHIL donec
     * machinula_nativum_compilare primum vocatur) */
    OfficinaDorsum* dorsum;
    /* M5b I.1: saltus non locales. series_proxima per vitam
     * machinulae crescit (aperire eam NON purgat - ambitus cursus
     * prioris obsoletus manet); saltus_factus: longjmp tabulata
     * mutavit, vocans aedificati nec fructum scribit nec
     * instructionem promovet */
    i64 series_proxima;
    b32 saltus_factus;
    /* M5b II.6b: revocatio - aedificatum functionem hospitatam vocat
     * et fructum exspectat. series tabulati exspectati (0 = nulla;
     * redde eam ad 0 ponit cum id tabulatum solvit) et valor eius */
    i64 revocatio_series;
    i64 revocatio_fructus;
    /* M5b I.2: directoria aperta (catena; nodi liberi iterum
     * adhibentur); machinula_ansas_claudere reliqua claudit */
    DirectoriumApertum* directoria;
    /* M5b I.3: latus prolis fork interpretati (numquam purgatur) */
    b32 proles;
    /* M5b II.7b: fructus hospitis in regionem exscripti - valores
     * getenv (catena) et tm localtime (bloccus unus, ut staticum
     * hospitis) */
    AmbitusExscriptus* ambitus;
    AmbitusExscriptus* nuntii_errorum;   /* strerror (M6 2b.6) */
               vacuum* tempus_locale;
    /* M6 2b.3: Windows. error_ultimus = valor GetLastError STATIM post
     * vocationem hospitis captus (machinula ipsa inter duo aedificata
     * plagulas tangit et valorem hospitis mutaret); inventiones =
     * ansae FindFirstFileA apertae */
                i64  error_ultimus;
     InventioAperta* inventiones;
    /* M6 2b.6: ansae processuum, fistularum, plagularum, operum quas
     * programma tenet; indices attributorum parati */
       NodusWindows* ansae_windows;
       NodusWindows* indices_windows;
    /* argumenta programmatis (argc; argv in globalibus regionis);
     * vector NIHIL = non posita */
                i32  programmatis_numerus;
             vacuum* programmatis_vector;
    /* porta hospitis (machinula_portam_ponere); modus = instructiones
     * per cursum licitae, ZEPHYRUM = sine modo */
    MachinulaPorta  porta;
            vacuum* porta_contextus;
               i64  modus;
};

interior FILE*
_ansam_solvere (
    Machinula* m,
          i64  ansa);
interior vacuum
_recusare (
             Machinula* m,
    constans character* nuntius);
interior MachinulaPunctum*
_punctum_invenire (
    constans Machinula* m,
                   s32  functio_index,
                   i32  instructio);
interior b32
_memoriam_probare (
         Machinula* m,
               i64  inscriptio,
    memoriae_index  numerus);


/* ==================================================
 * Canonicum + figurae fluitantes
 * ================================================== */

interior i64
_canonicum (
    i64 verbum,
    s32 typus)
{
    commutatio (typus)
    {
    casus MEDULLA_TYPUS_I8:
        redde verbum & (i64)0xFF;
    casus MEDULLA_TYPUS_I16:
        redde verbum & (i64)0xFFFF;
    casus MEDULLA_TYPUS_I32:
    casus MEDULLA_TYPUS_F32:
        redde verbum & (i64)0xFFFFFFFF;
    casus MEDULLA_TYPUS_S8:
        verbum &= (i64)0xFF;
        redde (verbum & (i64)0x80) ? (verbum | ~(i64)0xFF) : verbum;
    casus MEDULLA_TYPUS_S16:
        verbum &= (i64)0xFFFF;
        redde (verbum & (i64)0x8000)
            ? (verbum | ~(i64)0xFFFF) : verbum;
    casus MEDULLA_TYPUS_S32:
        verbum &= (i64)0xFFFFFFFF;
        redde (verbum & (i64)0x80000000)
            ? (verbum | ~(i64)0xFFFFFFFF) : verbum;
    ordinarius:
        redde verbum;   /* i64/s64/f64/nihil */
    }
}

interior f64
_f64_de_verbo (
    i64 verbum)
{
    unio { i64 v; f64 f; } u;

    u.v = verbum;
    redde u.f;
}

interior i64
_verbum_de_f64 (
    f64 fluitans_valor)
{
    unio { i64 v; f64 f; } u;

    u.f = fluitans_valor;
    redde u.v;
}

interior f32
_f32_de_verbo (
    i64 verbum)
{
    unio { i32 v; f32 f; } u;

    u.v = (i32)(verbum & (i64)0xFFFFFFFF);
    redde u.f;
}

interior i64
_verbum_de_f32 (
    f32 fluitans_valor)
{
    unio { i32 v; f32 f; } u;

    u.f = fluitans_valor;
    redde (i64)u.v;
}

interior b32
_typus_signatus (
    s32 typus)
{
    redde (b32)(typus >= MEDULLA_TYPUS_S8
        && typus <= MEDULLA_TYPUS_S64);
}

interior s32
_latitudo_typi (
    s32 typus)
{
    commutatio (typus)
    {
    casus MEDULLA_TYPUS_I8:
    casus MEDULLA_TYPUS_S8:
        redde 8;
    casus MEDULLA_TYPUS_I16:
    casus MEDULLA_TYPUS_S16:
        redde 16;
    casus MEDULLA_TYPUS_I32:
    casus MEDULLA_TYPUS_S32:
    casus MEDULLA_TYPUS_F32:
        redde 32;
    ordinarius:
        redde 64;
    }
}


/* ==================================================
 * Halitus + relatio
 * ================================================== */

interior vacuum
_halitum_ponere (
             Machinula* m,
                   s32  genus,
                   s64  codex,
    constans character* nuntius)
{
    m->currens        = FALSUM;
    m->halitus_genus  = genus;
    m->halitus_codex  = codex;
    si (nuntius != NIHIL)
    {
        m->halitus_nuntius = chorda_ex_literis(nuntius, m->piscina);
    }
}

interior vacuum
_vitium (
             Machinula* m,
    constans character* nuntius)
{
    _halitum_ponere(m, MACHINULA_VITIUM, I, nuntius);
}

/* halitus nominatus: accessus ad datum externum absens */
interior vacuum
_absens_vitium (
    Machinula* m,
          i64  inscriptio)
{
    constans chorda* titulus = conexio_absens_obtinere(m->conexio,
        regio_absentiae_index(
            (constans vacuum*)(memoriae_index)inscriptio));
          character nuntius[CLX];

    si (titulus == NIHIL)
    {
        _vitium(m, "datum externum non solutum");
        redde;
    }
    sprintf(nuntius, "datum externum non solutum: %.*s",
        (titulus->mensura < C) ? (int)titulus->mensura : C,
        (constans character*)titulus->datum);
    _vitium(m, nuntius);
}

interior constans MedullaModulus*
_modulum (
    constans Machinula* m,
                   s32  modulus_index)
{
    redde conexio_modulum_obtinere(m->conexio, modulus_index);
}

interior vacuum
_positionem_imprimere (
         constans Machinula* m,
    constans MedullaFunctio* functio,
                        s32  modulus_index,
      constans FunctioPlana* plana,
                        i32  instructio_plana,
                        b32  nativum)
{
    constans MedullaInstructio* instructio = NIHIL;
    FILE* fl = m->ansae[II] != NIHIL ? m->ansae[II] : stderr;

    fprintf(fl, "    %.*s",
        (int)functio->titulus.mensura,
        (constans character*)functio->titulus.datum);
    si (   plana != NIHIL && plana->blocci_numerus > ZEPHYRUM
        && instructio_plana < plana->numerus)
    {
        /* index planus -> (bloccus, intra): quaestio binaria in
         * blocci_initia (stricte crescentia) - via imprimendi sola,
         * numquam in ansa calida */
                            i32  imus    = ZEPHYRUM;
                            i32  summus  = plana->blocci_numerus - I;
        constans MedullaBloccus* bloccus;

        dum (imus < summus)
        {
            i32 medius = imus + (summus - imus + I) / II;

            si (plana->blocci_initia[medius] <= instructio_plana)
            {
                imus = medius;
            }
            alioquin
            {
                summus = medius - I;
            }
        }
        bloccus = medulla_bloccum_obtinere(functio, (s32)imus);
        si (bloccus != NIHIL)
        {
            fprintf(fl, " @%.*s+%d",
                (int)bloccus->titulus.mensura,
                (constans character*)bloccus->titulus.datum,
                (int)(instructio_plana - plana->blocci_initia[imus]));
        }
        instructio = &plana->instructiones[instructio_plana];
    }
    si (nativum)
    {
        fprintf(fl, " [nativum]");
    }
    si (   instructio          != NIHIL && instructio->origo != NIHIL
        && m->lineae_modulorum != NIHIL)
    {
        MedullaLineae** lineae = (MedullaLineae**)xar_obtinere_s(
            m->lineae_modulorum, modulus_index);
        chorda via;
           i32 linea = ZEPHYRUM;

        si (   lineae != NIHIL && *lineae != NIHIL
            && medulla_lineam_quaerere(*lineae, instructio->origo,
                   &via, &linea))
        {
            fprintf(fl, "  [%.*s:%u]", (int)via.mensura,
                (constans character*)via.datum,
                (insignatus integer)linea);
        }
    }
    fprintf(fl, "\n");
}

/* relatio halitus (recordator volatus): positio + stiva vocationum
 * + cauda anuli - ad stderr (ruinas superstat) */
interior vacuum
_relationem_imprimere (constans Machinula* m)
{
    /* M4b interludium: relatio per ansae[2] (captura sessionis
     * absorbat; NIHIL = stderr hospitis ut prius - cursor/vindex
     * immoti) */
    FILE* fl = m->ansae[II] != NIHIL ? m->ansae[II] : stderr;
    constans character* genera[] = {
        "BENE", "SISTERE", "DECIPULA", "VITIUM", "PAUSA",
        "RECUSATIO"
    };
    i32 numerus_tabulatorum = xar_numerus(m->tabulata);
    i32 i;

    fprintf(fl, "\n=== MACHINULA HALITUS: %s ===\n",
        genera[m->halitus_genus]);
    si (m->halitus_nuntius.mensura > ZEPHYRUM)
    {
        fprintf(fl, "nuntius: %.*s\n",
            (int)m->halitus_nuntius.mensura,
            (constans character*)m->halitus_nuntius.datum);
    }
    fprintf(fl, "stiva vocationum (%ld tabulata, cacumen "
        "primum):\n", (long)numerus_tabulatorum);
    per (i = (i32)numerus_tabulatorum; i > ZEPHYRUM; i--)
    {
        constans Tabulatum* t = (constans Tabulatum*)xar_obtinere(
            m->tabulata, i - I);

        si ((i32)numerus_tabulatorum - i >= XXXII)
        {
            fprintf(fl, "    ... (%ld reliqua)\n", (long)i);
            frange;
        }
        _positionem_imprimere(m, t->functio, t->modulus_index,
            t->plana, t->instructio, t->nativum);
    }
    fprintf(fl, "cauda anuli (novissima prima):\n");
    per (i = ZEPHYRUM; i < XVI; i++)
    {
                          i64  index = m->anulus_cursor - I - (i64)i;
        constans AnulusFigura* figura;

        si ((s64)index < ZEPHYRUM)
        {
            frange;
        }
        figura = &m->anulus[index & (i64)ANULUS_LARVA];
        si (figura->functio == NIHIL)
        {
            frange;
        }
        _positionem_imprimere(m, figura->functio,
            figura->modulus_index, figura->plana,
            figura->instructio, FALSUM);
    }
    fprintf(fl, "instructiones exsecutae: %llu\n",
        (insignatus longus longus)m->summa_instructionum);
}


/* ==================================================
 * MONSTRATORES AEDIFICATORUM (M5b II.7b). Monstrator hospiti
 * traditus probatur UT lectio aut scriptura interpretata eorundem
 * octetorum: malus = halitus nominatus, numquam ruina hospitis.
 *   catena:  octetus primus (regio mappatio UNA est cuius paginae
 *            intactae zephyra sunt - catena in ea incepta in ea
 *            finit);
 *   octeti:  primus et ultimus; numerus NULLUS monstratorem non
 *            tangit (memcpy(p, q, 0) licet etiam p nullo).
 * Codex NATIVUS aedificata PURA in libc ipsa vocat - ibi tractator
 * vitiorum effugii custodit, non haec.
 * ================================================== */

interior b32
_catenam_probare (
    Machinula* m,
          i64  inscriptio)
{
    redde _memoriam_probare(m, inscriptio, I);
}

interior b32
_octetos_probare (
         Machinula* m,
               i64  inscriptio,
    memoriae_index  numerus)
{
    si (numerus == ZEPHYRUM)
    {
        redde VERUM;
    }
    /* inscriptio + numerus revoluta: finis ante initium caderet */
    si ((memoriae_index)inscriptio + (numerus - I)
        < (memoriae_index)inscriptio)
    {
        _vitium(m, "memoria: extra regionem");
        redde FALSUM;
    }
    redde _memoriam_probare(m, inscriptio, numerus);
}

/* mensura * numerus (fread, fwrite): superfluxus = halitus nominatus;
 * deinde octeti probantur */
interior b32
_tabulam_probare (
             Machinula* m,
                   i64  inscriptio,
        memoriae_index  mensura,
        memoriae_index  numerus,
    constans character* nuntius)
{
    si (mensura != ZEPHYRUM && numerus > (memoriae_index)-I / mensura)
    {
        _vitium(m, nuntius);
        redde FALSUM;
    }
    redde _octetos_probare(m, inscriptio, mensura * numerus);
}


/* ==================================================
 * Formator (pons printf-familiae)
 * ================================================== */

nomen structura {
                i8* regio_buf;   /* NIHIL -> fluxus */
    memoriae_index  cap;
    memoriae_index  scriptum;    /* longitudo vera (etiam ultra cap) */
              FILE* fluxus;
} Formatio;

interior vacuum
_f_emittere (
              Formatio* f,
    constans character* octeti,
        memoriae_index  numerus)
{
    si (f->fluxus != NIHIL)
    {
        (vacuum)fwrite(octeti, I, numerus, f->fluxus);
    }
    alioquin si (f->regio_buf != NIHIL && f->scriptum < f->cap)
    {
        memoriae_index spatium = f->cap - f->scriptum;
        memoriae_index n = (numerus < spatium) ? numerus : spatium;

        memcpy(f->regio_buf + f->scriptum, octeti, n);
    }
    f->scriptum += numerus;
}

/* -I = vitium (halitus iam positus) */
interior s64
_formare (
             Machinula* m,
              Formatio* f,
    constans character* forma,
          constans i64* argumenta,
                   s32  numerus)
{
    memoriae_index i                 = ZEPHYRUM;
    memoriae_index longitudo_formae  = ZEPHYRUM;
               s32 arg               = ZEPHYRUM;
         character dirbuf[XLVIII];
         character tempus[DXII];

    si (!_catenam_probare(m, (i64)(memoriae_index)forma))
    {
        redde -I;
    }
    longitudo_formae = strlen(forma);
    dum (i < longitudo_formae)
    {
        /* cursus litteralis */
        memoriae_index initium = i;

        dum (i < longitudo_formae && forma[i] != '%')
        {
            i++;
        }
        si (i > initium)
        {
            _f_emittere(f, forma + initium, i - initium);
        }
        si (i >= longitudo_formae)
        {
            frange;
        }
        /* directiva */
        {
                  i32 d = ZEPHYRUM;
            character conversio;
            character longitudo_mod  = '\0';
                  b32 longitudo_ll   = FALSUM;
                  b32 sinistra       = FALSUM;
                  s32 latitudo       = -I;
                  s32 praecisio      = -I;

            dirbuf[d] = '%';
            d++;
            i++;   /* post % */
            /* vexilla */
            dum (   i < longitudo_formae && (forma[i] == '-'
                || forma[i] == '+' || forma[i] == ' '
                || forma[i] == '0' || forma[i] == '#'))
            {
                si (forma[i] == '-')
                {
                    sinistra = VERUM;
                }
                si (d < (i32)XL)
                {
                    dirbuf[d] = forma[i];
                    d++;
                }
                i++;
            }
            /* latitudo */
            si (i < longitudo_formae && forma[i] == '*')
            {
                si (arg >= numerus)
                {
                    _vitium(m, "forma: argumenta exhausta");
                    redde -I;
                }
                latitudo = (s32)_canonicum(argumenta[arg],
                    MEDULLA_TYPUS_S32);
                arg++;
                si (latitudo < ZEPHYRUM)
                {
                    sinistra = VERUM;
                    latitudo = -latitudo;
                }
                d += (i32)sprintf(dirbuf + d, "%s%d",
                    sinistra ? "-" : "", (int)latitudo);
                i++;
            }
            alioquin
            {
                dum (   i < longitudo_formae && forma[i] >= '0'
                     && forma[i] <= '9')
                {
                    latitudo = ((latitudo < ZEPHYRUM)
                        ? ZEPHYRUM : latitudo * X)
                        + (s32)(forma[i] - '0');
                    si (d < (i32)XL)
                    {
                        dirbuf[d] = forma[i];
                        d++;
                    }
                    i++;
                }
            }
            /* praecisio */
            si (i < longitudo_formae && forma[i] == '.')
            {
                i++;
                praecisio = ZEPHYRUM;
                si (i < longitudo_formae && forma[i] == '*')
                {
                    si (arg >= numerus)
                    {
                        _vitium(m, "forma: argumenta exhausta");
                        redde -I;
                    }
                    praecisio = (s32)_canonicum(argumenta[arg],
                        MEDULLA_TYPUS_S32);
                    arg++;
                    si (praecisio < ZEPHYRUM)
                    {
                        praecisio = -I;
                    }
                    i++;
                }
                alioquin
                {
                    dum (   i < longitudo_formae && forma[i] >= '0'
                         && forma[i] <= '9')
                    {
                        praecisio = praecisio * X
                            + (s32)(forma[i] - '0');
                        i++;
                    }
                }
                si (praecisio >= ZEPHYRUM)
                {
                    d += (i32)sprintf(dirbuf + d, ".%d",
                        (int)praecisio);
                }
            }
            /* modificator longitudinis */
            dum (   i < longitudo_formae && (forma[i] == 'l'
                || forma[i] == 'h' || forma[i] == 'z'))
            {
                si (forma[i] == 'l' && longitudo_mod == 'l')
                {
                    longitudo_ll = VERUM;
                }
                longitudo_mod = forma[i];
                i++;
            }
            si (i >= longitudo_formae)
            {
                _vitium(m, "forma trunca");
                redde -I;
            }
            conversio = forma[i];
            i++;

            si (conversio == '%')
            {
                _f_emittere(f, "%", I);
                perge;
            }
            si (conversio == 's')
            {
                constans character* littera;
                    memoriae_index  longitudo_litterae;

                si (arg >= numerus)
                {
                    _vitium(m, "forma: argumenta exhausta");
                    redde -I;
                }
                littera = (constans character*)(memoriae_index)
                    argumenta[arg];
                arg++;
                si (littera == NIHIL)
                {
                    littera = "(nihil)";
                }
                alioquin si (!_catenam_probare(m,
                                 argumenta[arg - I]))
                {
                    redde -I;
                }
                longitudo_litterae = strlen(littera);
                si (   praecisio >= ZEPHYRUM
                    && (memoriae_index)praecisio
                        < longitudo_litterae)
                {
                    longitudo_litterae = (memoriae_index)praecisio;
                }
                si (   latitudo > ZEPHYRUM && !sinistra
                    && (memoriae_index)latitudo
                        > longitudo_litterae)
                {
                    memoriae_index k = (memoriae_index)latitudo
                        - longitudo_litterae;

                    dum (k > ZEPHYRUM)
                    {
                        _f_emittere(f, " ", I);
                        k--;
                    }
                }
                _f_emittere(f, littera, longitudo_litterae);
                si (   latitudo > ZEPHYRUM && sinistra
                    && (memoriae_index)latitudo
                        > longitudo_litterae)
                {
                    memoriae_index k = (memoriae_index)latitudo
                        - longitudo_litterae;

                    dum (k > ZEPHYRUM)
                    {
                        _f_emittere(f, " ", I);
                        k--;
                    }
                }
                perge;
            }
            /* conversiones numericae: per snprintf hospitis */
            {
                i64 verbum  = ZEPHYRUM;
                int n       = ZEPHYRUM;
                b32 sumit   = (b32)(conversio != '%');

                si (sumit)
                {
                    si (arg >= numerus)
                    {
                        _vitium(m, "forma: argumenta exhausta");
                        redde -I;
                    }
                    verbum = argumenta[arg];
                    arg++;
                }
                /* modificator in dirbuf */
                si (longitudo_ll)
                {
                    dirbuf[d] = 'l';
                    d++;
                    dirbuf[d] = 'l';
                    d++;
                }
                alioquin si (longitudo_mod == 'l')
                {
                    dirbuf[d] = 'l';
                    d++;
                }
                alioquin si (longitudo_mod == 'z')
                {
                    dirbuf[d] = 'z';
                    d++;
                }
                dirbuf[d] = conversio;
                d++;
                dirbuf[d] = '\0';

                commutatio (conversio)
                {
                casus 'd':
                casus 'i':
                    si (longitudo_ll)
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (signatus longus longus)(s64)verbum);
                    }
                    alioquin si (longitudo_mod == 'l')
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (longus)(s64)verbum);
                    }
                    alioquin si (longitudo_mod == 'z')
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (memoriae_index)verbum);
                    }
                    alioquin
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (int)(s64)verbum);
                    }
                    frange;
                casus 'u':
                casus 'o':
                casus 'x':
                casus 'X':
                    si (longitudo_ll)
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (insignatus longus longus)verbum);
                    }
                    alioquin si (longitudo_mod == 'l')
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (insignatus longus)verbum);
                    }
                    alioquin si (longitudo_mod == 'z')
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (memoriae_index)verbum);
                    }
                    alioquin
                    {
                        n = snprintf(tempus, DXII, dirbuf,
                            (insignatus integer)(verbum
                                & (i64)0xFFFFFFFF));
                    }
                    frange;
                casus 'c':
                    n = snprintf(tempus, DXII, dirbuf,
                        (int)(s64)_canonicum(verbum,
                            MEDULLA_TYPUS_S32));
                    frange;
                casus 'f':
                casus 'e':
                casus 'E':
                casus 'g':
                casus 'G':
                    n = snprintf(tempus, DXII, dirbuf,
                        _f64_de_verbo(verbum));
                    frange;
                casus 'p':
                    n = snprintf(tempus, DXII, dirbuf,
                        (vacuum*)(memoriae_index)verbum);
                    frange;
                ordinarius:
                    _vitium(m, "forma: conversio ignota");
                    redde -I;
                }
                si (n > ZEPHYRUM)
                {
                    _f_emittere(f, tempus,
                        (n < (int)(DXII - I))
                            ? (memoriae_index)n
                            : (memoriae_index)(DXII - I));
                }
            }
        }
    }
    /* NUL snprintf-modi */
    si (f->regio_buf != NIHIL && f->cap > ZEPHYRUM)
    {
        memoriae_index finis = (f->scriptum < f->cap - I)
            ? f->scriptum : f->cap - I;

        f->regio_buf[finis] = ZEPHYRUM;
    }
    redde (s64)f->scriptum;
}


/* ==================================================
 * Aedificata (pavimentum Undae 0)
 * ================================================== */

interior b32
_aed_malloc (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)numerus;
    *fructus = (i64)(memoriae_index)regio_allocare(m->regio,
        (memoriae_index)argumenta[ZEPHYRUM]);
    redde VERUM;
}

interior b32
_aed_free (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)numerus;
    *fructus = ZEPHYRUM;
    si (argumenta[ZEPHYRUM] == ZEPHYRUM)
    {
        redde VERUM;   /* free(NULL) licet */
    }
    si (!regio_liberare(m->regio,
            (vacuum*)(memoriae_index)argumenta[ZEPHYRUM]))
    {
        _vitium(m, "free: monstrator insanus");
        redde FALSUM;
    }
    redde VERUM;
}

interior b32
_aed_realloc (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)numerus;
    *fructus = (i64)(memoriae_index)regio_reallocare(m->regio,
        (vacuum*)(memoriae_index)argumenta[ZEPHYRUM],
        (memoriae_index)argumenta[I]);
    redde VERUM;
}

interior b32
_aed_strlen (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)m;
    (vacuum)numerus;
    si (!_catenam_probare(m, argumenta[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    *fructus = (i64)strlen(
        (constans character*)(memoriae_index)argumenta[ZEPHYRUM]);
    redde VERUM;
}

interior b32
_aed_strcpy (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)m;
    (vacuum)numerus;
    si (   !_catenam_probare(m, argumenta[I])
        || !_octetos_probare(m, argumenta[ZEPHYRUM],
               strlen((constans character*)(memoriae_index)
                   argumenta[I]) + I))
    {
        redde FALSUM;
    }
    strcpy((character*)(memoriae_index)argumenta[ZEPHYRUM],
        (constans character*)(memoriae_index)argumenta[I]);
    *fructus = argumenta[ZEPHYRUM];
    redde VERUM;
}

interior b32
_aed_memcpy (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)m;
    (vacuum)numerus;
    si (   !_octetos_probare(m, argumenta[ZEPHYRUM],
               (memoriae_index)argumenta[II])
        || !_octetos_probare(m, argumenta[I],
               (memoriae_index)argumenta[II]))
    {
        redde FALSUM;
    }
    memcpy((vacuum*)(memoriae_index)argumenta[ZEPHYRUM],
        (constans vacuum*)(memoriae_index)argumenta[I],
        (memoriae_index)argumenta[II]);
    *fructus = argumenta[ZEPHYRUM];
    redde VERUM;
}

interior b32
_aed_memset (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)m;
    (vacuum)numerus;
    si (!_octetos_probare(m, argumenta[ZEPHYRUM],
            (memoriae_index)argumenta[II]))
    {
        redde FALSUM;
    }
    memset((vacuum*)(memoriae_index)argumenta[ZEPHYRUM],
        (int)(s64)_canonicum(argumenta[I], MEDULLA_TYPUS_S32),
        (memoriae_index)argumenta[II]);
    *fructus = argumenta[ZEPHYRUM];
    redde VERUM;
}

interior b32
_aed_memcmp (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)m;
    (vacuum)numerus;
    si (   !_octetos_probare(m, argumenta[ZEPHYRUM],
               (memoriae_index)argumenta[II])
        || !_octetos_probare(m, argumenta[I],
               (memoriae_index)argumenta[II]))
    {
        redde FALSUM;
    }
    *fructus = (i64)(s64)memcmp(
        (constans vacuum*)(memoriae_index)argumenta[ZEPHYRUM],
        (constans vacuum*)(memoriae_index)argumenta[I],
        (memoriae_index)argumenta[II]);
    redde VERUM;
}

interior b32
_aed_fabs (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    f64 valor = _f64_de_verbo(argumenta[ZEPHYRUM]);

    (vacuum)m;
    (vacuum)numerus;
    *fructus = _verbum_de_f64((valor < 0.0) ? -valor : valor);
    redde VERUM;
}

interior b32
_aed_exit (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    (vacuum)numerus;
    *fructus = ZEPHYRUM;
    _halitum_ponere(m, MACHINULA_BENE,
        (s64)_canonicum(argumenta[ZEPHYRUM], MEDULLA_TYPUS_S32),
        NIHIL);
    redde FALSUM;   /* ansa frangitur; BENE - sine relatione */
}

interior b32
_aed_printf (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    Formatio f;
         s64 n;

    f.regio_buf  = NIHIL;
    f.cap        = ZEPHYRUM;
    f.scriptum   = ZEPHYRUM;
    f.fluxus     = _ansam_solvere(m, I);   /* M4b: captura per ansae[1] */
    n = _formare(m, &f,
        (constans character*)(memoriae_index)argumenta[ZEPHYRUM],
        argumenta + I, numerus - I);
    *fructus = (i64)n;
    redde (b32)(n >= ZEPHYRUM);
}

interior b32
_aed_fprintf (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    Formatio f;
         s64 n;

    f.regio_buf  = NIHIL;
    f.cap        = ZEPHYRUM;
    f.scriptum   = ZEPHYRUM;
    f.fluxus     = _ansam_solvere(m, argumenta[ZEPHYRUM]);
    si (f.fluxus == NIHIL)
    {
        _vitium(m, "fprintf: ansa ignota");
        redde FALSUM;
    }
    n = _formare(m, &f,
        (constans character*)(memoriae_index)argumenta[I],
        argumenta + II, numerus - II);
    *fructus = (i64)n;
    redde (b32)(n >= ZEPHYRUM);
}

interior b32
_aed_snprintf (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    Formatio f;
         s64 n;

    /* cursus primus: longitudo sola (forma et catenae probantur);
     * deinde meta - quot octeti VERE scribentur */
    f.regio_buf  = NIHIL;
    f.cap        = ZEPHYRUM;
    f.scriptum   = ZEPHYRUM;
    f.fluxus     = NIHIL;
    n = _formare(m, &f,
        (constans character*)(memoriae_index)argumenta[II],
        argumenta + III, numerus - III);
    si (n < ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (!_octetos_probare(m, argumenta[ZEPHYRUM],
            ((memoriae_index)n + I < (memoriae_index)argumenta[I])
                ? (memoriae_index)n + I
                : (memoriae_index)argumenta[I]))
    {
        redde FALSUM;
    }
    f.regio_buf  = (i8*)(memoriae_index)argumenta[ZEPHYRUM];
    f.cap        = (memoriae_index)argumenta[I];
    f.scriptum   = ZEPHYRUM;
    f.fluxus     = NIHIL;
    n = _formare(m, &f,
        (constans character*)(memoriae_index)argumenta[II],
        argumenta + III, numerus - III);
    *fructus = (i64)n;
    redde (b32)(n >= ZEPHYRUM);
}

interior b32
_aed_sprintf (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    Formatio f;
         s64 n;

    /* cursus primus: longitudo sola; deinde meta tota probatur */
    f.regio_buf  = NIHIL;
    f.cap        = ZEPHYRUM;
    f.scriptum   = ZEPHYRUM;
    f.fluxus     = NIHIL;
    n = _formare(m, &f,
        (constans character*)(memoriae_index)argumenta[I],
        argumenta + II, numerus - II);
    si (n < ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (!_octetos_probare(m, argumenta[ZEPHYRUM],
            (memoriae_index)n + I))
    {
        redde FALSUM;
    }
    f.regio_buf  = (i8*)(memoriae_index)argumenta[ZEPHYRUM];
    f.cap        = (memoriae_index)0x7FFFFFFF;
    f.scriptum   = ZEPHYRUM;
    f.fluxus     = NIHIL;
    n = _formare(m, &f,
        (constans character*)(memoriae_index)argumenta[I],
        argumenta + II, numerus - II);
    *fructus = (i64)n;
    redde (b32)(n >= ZEPHYRUM);
}

/* scriptura-retro errno (interview Q1/M2b): post aedificata quae
 * errno hospitis ponunt, cella VM renovatur */
interior vacuum
_errno_retro (
    Machinula* m)
{
    si (m->cella_errno != NIHIL)
    {
        *m->cella_errno = (s64)errno;
    }
}

interior b32
_aed_strcmp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I]))
    {
        redde FALSUM;
    }
    *fr = (i64)(s64)strcmp(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    redde VERUM;
}

interior b32
_aed_strncmp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (   a[II] != (i64)ZEPHYRUM
        && (   !_catenam_probare(m, a[ZEPHYRUM])
            || !_catenam_probare(m, a[I])))
    {
        redde FALSUM;
    }
    *fr = (i64)(s64)strncmp(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I],
        (memoriae_index)a[II]);
    redde VERUM;
}

interior b32
_aed_strchr (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    *fr = (i64)(memoriae_index)strchr(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (int)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32));
    redde VERUM;
}

/* M5b I.5: aedificata pura II. memchr, strcat, strrchr, exp, ceil
 * PURA (inscriptio libc in tabula - codex nativus ea ipse vocat). */
interior b32
_aed_memchr (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (!_octetos_probare(m, a[ZEPHYRUM], (memoriae_index)a[II]))
    {
        redde FALSUM;
    }
    *fr = (i64)(memoriae_index)memchr(
        (constans vacuum*)(memoriae_index)a[ZEPHYRUM],
        (int)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32),
        (memoriae_index)a[II]);
    redde VERUM;
}

interior b32
_aed_strcat (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I])
        || !_octetos_probare(m, a[ZEPHYRUM],
               strlen((constans character*)(memoriae_index)a[ZEPHYRUM])
               + strlen((constans character*)(memoriae_index)a[I])
               + I))
    {
        redde FALSUM;
    }
    *fr = (i64)(memoriae_index)strcat(
        (character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    redde VERUM;
}

interior b32
_aed_strrchr (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    *fr = (i64)(memoriae_index)strrchr(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (int)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32));
    redde VERUM;
}

interior b32
_aed_exp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(exp(_f64_de_verbo(a[ZEPHYRUM])));
    redde VERUM;
}

interior b32
_aed_ceil (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(ceil(_f64_de_verbo(a[ZEPHYRUM])));
    redde VERUM;
}

/* UNCUS ASSERT (assert domus = macrum super hanc functionem,
 * systema_c89.h). Halitus SISTERE, non VITIUM: programma nativum
 * per abort (SIGABRT) perit, et cursor halitum non-VITIUM in prole
 * in SIGABRT vertit (I.4) - CREDO_RUIT_CUM(assert(0), SIGABRT)
 * utrobique idem videt. Textus: expressio et via ad CC litteras
 * truncantur. */
interior b32
_aed_assertio_fracta (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    character nuntius[DXII];

    (vacuum)n;
    *fr = ZEPHYRUM;
    si (   !_memoriam_probare(m, a[ZEPHYRUM], I)
        || !_memoriam_probare(m, a[I], I))
    {
        redde FALSUM;
    }
    sprintf(nuntius, "assertio fracta: %.200s (%.200s:%d)",
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I],
        (int)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    _halitum_ponere(m, MACHINULA_SISTERE, I, nuntius);
    redde FALSUM;
}

interior b32
_aed_strstr (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I]))
    {
        redde FALSUM;
    }
    *fr = (i64)(memoriae_index)strstr(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    redde VERUM;
}

interior b32
_aed_strncpy (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (   !_octetos_probare(m, a[ZEPHYRUM], (memoriae_index)a[II])
        || (a[II] != (i64)ZEPHYRUM && !_catenam_probare(m, a[I])))
    {
        redde FALSUM;
    }
    strncpy((character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I],
        (memoriae_index)a[II]);
    *fr = a[ZEPHYRUM];
    redde VERUM;
}

interior b32
_aed_memmove (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (   !_octetos_probare(m, a[ZEPHYRUM], (memoriae_index)a[II])
        || !_octetos_probare(m, a[I], (memoriae_index)a[II]))
    {
        redde FALSUM;
    }
    memmove((vacuum*)(memoriae_index)a[ZEPHYRUM],
        (constans vacuum*)(memoriae_index)a[I],
        (memoriae_index)a[II]);
    *fr = a[ZEPHYRUM];
    redde VERUM;
}

interior b32
_aed_atoi (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    *fr = (i64)(s64)atoi(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    redde VERUM;
}

interior b32
_aed_atof (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    *fr = _verbum_de_f64(atof(
        (constans character*)(memoriae_index)a[ZEPHYRUM]));
    redde VERUM;
}

interior b32
_aed_abs (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    s64 v = (s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32);

    (vacuum)m; (vacuum)n;
    *fr = _canonicum((i64)((v < ZEPHYRUM) ? -v : v),
        MEDULLA_TYPUS_S32);
    redde VERUM;
}

/* labs (M6 II.8): 'long' HOSPITIS (VIII octeti in macOS et Linux,
 * IV in Windows) - argumentum ad latitudinem eius truncatur, ut
 * functio hospitis ipsa faceret */
interior b32
_aed_labs (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    longus v = (longus)(s64)a[ZEPHYRUM];

    (vacuum)m; (vacuum)n;
    *fr = (i64)(s64)labs(v);
    redde VERUM;
}

/* srand(semen): series hospitis - eadem quam programma nativum in
 * eodem hospite videt */
interior b32
_aed_srand (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    srand((insignatus integer)a[ZEPHYRUM]);
    *fr = ZEPHYRUM;
    redde VERUM;
}

/* rand() */
interior b32
_aed_rand (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)a; (vacuum)n;
    *fr = (i64)(s64)rand();
    redde VERUM;
}

interior b32
_aed_strtod (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    character* finis = NIHIL;
          f64  v;

    (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || (   a[I] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[I], magnitudo(i64))))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    v = strtod((constans character*)(memoriae_index)a[ZEPHYRUM],
        &finis);
    si (a[I] != ZEPHYRUM)
    {
        i64 verbum = (i64)(memoriae_index)finis;

        memcpy((vacuum*)(memoriae_index)a[I], &verbum,
            magnitudo(i64));
    }
    _errno_retro(m);
    *fr = _verbum_de_f64(v);
    redde VERUM;
}

interior b32
_aed_strtol (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    character* finis = NIHIL;
       longus  v;

    (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || (   a[I] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[I], magnitudo(i64))))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    v = strtol((constans character*)(memoriae_index)a[ZEPHYRUM],
        &finis, (int)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    si (a[I] != ZEPHYRUM)
    {
        i64 verbum = (i64)(memoriae_index)finis;

        memcpy((vacuum*)(memoriae_index)a[I], &verbum,
            magnitudo(i64));
    }
    _errno_retro(m);
    *fr = (i64)(s64)v;
    redde VERUM;
}

interior b32
_aed_strtoul (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
            character* finis = NIHIL;
    insignatus longus  v;

    (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || (   a[I] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[I], magnitudo(i64))))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    v = strtoul((constans character*)(memoriae_index)a[ZEPHYRUM],
        &finis, (int)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    si (a[I] != ZEPHYRUM)
    {
        i64 verbum = (i64)(memoriae_index)finis;

        memcpy((vacuum*)(memoriae_index)a[I], &verbum,
            magnitudo(i64));
    }
    _errno_retro(m);
    *fr = (i64)v;
    redde VERUM;
}

#define AED_CTYPE(TITULUS, FUNCTIO) \
interior b32 \
TITULUS (Machinula* m, constans i64* a, s32 n, i64* fr) \
{ \
    (vacuum)m; (vacuum)n; \
    *fr = (i64)(s64)FUNCTIO( \
        (int)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32)); \
    redde VERUM; \
}

AED_CTYPE(_aed_isalpha, isalpha)
AED_CTYPE(_aed_isdigit, isdigit)
AED_CTYPE(_aed_islower, islower)
AED_CTYPE(_aed_isupper, isupper)
AED_CTYPE(_aed_isspace, isspace)
AED_CTYPE(_aed_iscntrl, iscntrl)
AED_CTYPE(_aed_tolower, tolower)
AED_CTYPE(_aed_toupper, toupper)

#define AED_MATH1(TITULUS, FUNCTIO) \
interior b32 \
TITULUS (Machinula* m, constans i64* a, s32 n, i64* fr) \
{ \
    (vacuum)m; (vacuum)n; \
    *fr = _verbum_de_f64(FUNCTIO(_f64_de_verbo(a[ZEPHYRUM]))); \
    redde VERUM; \
}

AED_MATH1(_aed_sin, sin)
AED_MATH1(_aed_cos, cos)
AED_MATH1(_aed_sqrt, sqrt)
AED_MATH1(_aed_floor, floor)

interior b32
_aed_pow (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(pow(_f64_de_verbo(a[ZEPHYRUM]),
        _f64_de_verbo(a[I])));
    redde VERUM;
}

interior b32
_aed_fmod (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(fmod(_f64_de_verbo(a[ZEPHYRUM]),
        _f64_de_verbo(a[I])));
    redde VERUM;
}

interior b32
_aed_ldexp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(ldexp(_f64_de_verbo(a[ZEPHYRUM]),
        (int)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32)));
    redde VERUM;
}

interior b32
_aed_fflush (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    *fr = ZEPHYRUM;
    si (n < I || a[ZEPHYRUM] == ZEPHYRUM)
    {
        /* 0 = NIHIL (omnia effundere); ambiguitas cum stdin
         * consulta - fflush(stdin) indefinitum, nemo perdit */
        (vacuum)fflush(NIHIL);
    }
    alioquin
    {
        FILE* pl = _ansam_solvere(m, a[ZEPHYRUM]);

        si (pl != NIHIL)
        {
            (vacuum)fflush(pl);
        }
    }
    redde VERUM;
}

/* time_t hospitis = longus (8 octeti) - verbum integrum;
 * scriptura per monstratorem eodem valore ac fructus (vocatio UNA) */
interior b32
_aed_time (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    time_t v;

    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m, "time in sessione recusatum"
            " - determinismus replicationis");
        redde FALSUM;
    }
    si (   n >= I && a[ZEPHYRUM] != (i64)ZEPHYRUM
        && !_memoriam_probare(m, a[ZEPHYRUM], magnitudo(i64)))
    {
        redde FALSUM;
    }
    v = time(NIHIL);
    si (n >= I && a[ZEPHYRUM] != ZEPHYRUM)
    {
        i64 verbum = (i64)(s64)v;

        memcpy((vacuum*)(memoriae_index)a[ZEPHYRUM], &verbum,
            magnitudo(i64));
    }
    *fr = (i64)(s64)v;
    redde VERUM;
}


/* ==================================================
 * Ansae plagularum (M2d) - FILE* = ansa opaca (DECISUS Q1)
 * ================================================== */

interior FILE*
_ansam_solvere (
    Machinula* m,
          i64  ansa)
{
    /* M4b: locelli 0/1/2 redirectiones facultativae (captura) */
    si (ansa == ZEPHYRUM)
    {
        redde m->ansae[ZEPHYRUM] != NIHIL ? m->ansae[ZEPHYRUM]
            : stdin;
    }
    si (ansa == I)
    {
        redde m->ansae[I] != NIHIL ? m->ansae[I] : stdout;
    }
    si (ansa == II)
    {
        redde m->ansae[II] != NIHIL ? m->ansae[II] : stderr;
    }
    si (ansa >= III && ansa < (i64)ANSAE_MAXIMAE)
    {
        redde m->ansae[ansa];
    }
    redde NIHIL;
}

/* M4b: halitus recusationis (politica sessionis, non defectus) */
interior vacuum
_recusare (
             Machinula* m,
    constans character* nuntius)
{
    _halitum_ponere(m, MACHINULA_RECUSATIO, I, nuntius);
}

interior b32
_aed_fopen (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl;
    i64 ansa = ZEPHYRUM;

    (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I]))
    {
        redde FALSUM;
    }
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        constans character* modus =
            (constans character*)(memoriae_index)a[I];

        si (   modus == NIHIL || strchr(modus, 'w') != NIHIL
            || strchr(modus, 'a') != NIHIL
            || strchr(modus, '+') != NIHIL)
        {
            _recusare(m, "fopen scribens in sessione recusatus"
                " - dilatio nominata (umbra)");
            redde FALSUM;
        }
    }
    errno = ZEPHYRUM;
    pl =
        lectiones_fopen((constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    si (pl != NIHIL)
    {
        i64 k;

        per (k = III; k < (i64)ANSAE_MAXIMAE; k++)
        {
            si (m->ansae[k] == NIHIL)
            {
                m->ansae[k]  = pl;
                ansa         = k;
                frange;
            }
        }
        si (ansa == ZEPHYRUM)
        {
            fclose(pl);
            _vitium(m, "ansae exhaustae");
            redde FALSUM;
        }
    }
    _errno_retro(m);
    *fr = ansa;
    redde VERUM;
}

interior b32
_aed_fclose (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
     i64  ansa  = a[ZEPHYRUM];
    FILE* pl    = _ansam_solvere(m, ansa);

    (vacuum)n;
    si (pl == NIHIL || ansa < III)
    {
        _vitium(m, "fclose: ansa ignota");
        redde FALSUM;
    }
    *fr             = (i64)(s64)fclose(pl);
    m->ansae[ansa]  = NIHIL;
    redde VERUM;
}

interior b32
_aed_fread (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[III]);

    (vacuum)n;
    si (   a[III] == ZEPHYRUM
        && (m->recusationes & MACHINULA_RECUSARE_INITUM))
    {
        _recusare(m, "lectio stdin in sessione recusata"
            " - dilatio nominata (acta)");
        redde FALSUM;
    }
    si (pl == NIHIL)
    {
        _vitium(m, "fread: ansa ignota");
        redde FALSUM;
    }
    si (!_tabulam_probare(m, a[ZEPHYRUM], (memoriae_index)a[I],
            (memoriae_index)a[II], "fread: mensura superfluens"))
    {
        redde FALSUM;
    }
    *fr = (i64)fread((vacuum*)(memoriae_index)a[ZEPHYRUM],
        (memoriae_index)a[I], (memoriae_index)a[II], pl);
    redde VERUM;
}

interior b32
_aed_fwrite (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[III]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "fwrite: ansa ignota");
        redde FALSUM;
    }
    si (!_tabulam_probare(m, a[ZEPHYRUM], (memoriae_index)a[I],
            (memoriae_index)a[II], "fwrite: mensura superfluens"))
    {
        redde FALSUM;
    }
    *fr = (i64)fwrite((constans vacuum*)(memoriae_index)a[ZEPHYRUM],
        (memoriae_index)a[I], (memoriae_index)a[II], pl);
    redde VERUM;
}

interior b32
_aed_fseek (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "fseek: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)fseek(pl, (long)(s64)a[I],
        (int)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    redde VERUM;
}

interior b32
_aed_ftell (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "ftell: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)ftell(pl);
    redde VERUM;
}

/* ferror (M6 I.5): filum_octeti_legere post fread nullum eam vocat -
 * via memoriae_processus_posix (/proc) in Linux, ergo omnis suita
 * credo sub cursore */
interior b32
_aed_ferror (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "ferror: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)ferror(pl);
    redde VERUM;
}

/* feof (M6 II.8): indicium finis fluminis hospitis */
interior b32
_aed_feof (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "feof: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)feof(pl);
    redde VERUM;
}

/* rewind(pl) */
interior b32
_aed_rewind (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "rewind: ansa ignota");
        redde FALSUM;
    }
    rewind(pl);
    *fr = ZEPHYRUM;
    redde VERUM;
}

interior b32
_aed_fgets (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
         FILE* pl = _ansam_solvere(m, a[II]);
    character* fructus_hospitis;

    (vacuum)n;
    si (   a[II] == ZEPHYRUM
        && (m->recusationes & MACHINULA_RECUSARE_INITUM))
    {
        _recusare(m, "lectio stdin in sessione recusata"
            " - dilatio nominata (acta)");
        redde FALSUM;
    }
    si (pl == NIHIL)
    {
        _vitium(m, "fgets: ansa ignota");
        redde FALSUM;
    }
    si (   (s64)_canonicum(a[I], MEDULLA_TYPUS_S32) > (s64)ZEPHYRUM
        && !_memoriam_probare(m, a[ZEPHYRUM], (memoriae_index)(s64)
               _canonicum(a[I], MEDULLA_TYPUS_S32)))
    {
        redde FALSUM;
    }
    fructus_hospitis = fgets((character*)(memoriae_index)a[ZEPHYRUM],
        (int)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32), pl);
    /* fructus = monstrator HOSPITIS (= hospes verus) aut NIHIL */
    *fr = (fructus_hospitis != NIHIL) ? a[ZEPHYRUM] : ZEPHYRUM;
    redde VERUM;
}

interior b32
_aed_fputc (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[I]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "fputc: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)fputc(
        (int)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32), pl);
    redde VERUM;
}

/* M5b I.5: fputs per ansam (flumina 1/2 per redirectionem
 * machinulae eunt) */
interior b32
_aed_fputs (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[I]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "fputs: ansa ignota");
        redde FALSUM;
    }
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    *fr = (i64)(s64)fputs(
        (constans character*)(memoriae_index)a[ZEPHYRUM], pl);
    redde VERUM;
}

/* M5b I.5: fgetc; stdin in sessione recusatur ut fgets */
interior b32
_aed_fgetc (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (   a[ZEPHYRUM] == ZEPHYRUM
        && (m->recusationes & MACHINULA_RECUSARE_INITUM))
    {
        _recusare(m, "lectio stdin in sessione recusata"
            " - dilatio nominata (acta)");
        redde FALSUM;
    }
    si (pl == NIHIL)
    {
        _vitium(m, "fgetc: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)fgetc(pl);
    redde VERUM;
}

interior b32
_aed_remove (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "remove in sessione recusatum");
        redde FALSUM;
    }
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int) - notatur supra */
    *fr = (i64)(s64)remove(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    _errno_retro(m);
    redde VERUM;
}

interior b32
_aed_rename (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "rename in sessione recusatum");
        redde FALSUM;
    }
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I]))
    {
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[I]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int) - notatur supra */
    *fr = (i64)(s64)rename(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    _errno_retro(m);
    redde VERUM;
}

/* stat/gettimeofday: forma nostra ≡ formae hospitis CERTIFICATA
 * (auspex_posix.sh) - scriptura DIRECTA per monstratorem hospitis */
interior b32
_aed_stat (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_memoriam_probare(m, a[I], magnitudo(structura stat)))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)lectiones_stat(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (structura stat*)(memoriae_index)a[I]);
    _errno_retro(m);
    redde VERUM;
}

interior b32
_aed_mkdir (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "mkdir in sessione recusatum");
        redde FALSUM;
    }
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int, modus quivis) - notatur supra */
    *fr = (i64)(s64)HOSPES_MKDIR(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (mode_t)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}

interior b32
_aed_getcwd (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    character* fructus_hospitis;

    (vacuum)n;
    si (!_octetos_probare(m, a[ZEPHYRUM], (memoriae_index)a[I]))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    fructus_hospitis = getcwd(
        (character*)(memoriae_index)a[ZEPHYRUM],
        HOSPES_NUMERUS_VIAE((memoriae_index)a[I]));
    _errno_retro(m);
    *fr = (fructus_hospitis != NIHIL) ? a[ZEPHYRUM] : ZEPHYRUM;
    redde VERUM;
}

#ifndef _WIN32
interior b32
_aed_gettimeofday (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m, "gettimeofday in sessione recusatum"
            " - determinismus replicationis");
        redde FALSUM;
    }
    si (   a[ZEPHYRUM] != (i64)ZEPHYRUM
        && !_memoriam_probare(m, a[ZEPHYRUM],
               magnitudo(structura timeval)))
    {
        redde FALSUM;
    }
    *fr = (i64)(s64)gettimeofday(
        (structura timeval*)(memoriae_index)a[ZEPHYRUM], NIHIL);
    redde VERUM;
}
#endif /* !_WIN32 */

interior b32
_aed_clock (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)a; (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m, "clock in sessione recusatum"
            " - determinismus replicationis");
        redde FALSUM;
    }
    *fr = (i64)(s64)clock();
    redde VERUM;
}

interior b32
_aed_unlink (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "unlink in sessione recusatum");
        redde FALSUM;
    }
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int) - notatur supra */
    *fr = (i64)(s64)unlink(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    _errno_retro(m);
    redde VERUM;
}

/* tm hospitis staticum EXTRA regionem habitat: in bloccum regionis
 * UNUM exscribitur (M5b II.7b; ut staticum hospitis, vocatio proxima
 * eum rescribit). Novem campi normae legibiles; tm_zone monstrator
 * HOSPITIS manet (sub custodia illegibilis) et mktime cum eo
 * PERICULUM nominatum - corpus mktime non vocat (auditum M2d).
 * NON purum: codex nativus per pontem venit et monstratorem
 * regionis accipit, ut interpretatus. */
interior b32
_aed_localtime (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    constans structura tm* hospitis;

    (vacuum)n;
    *fr = ZEPHYRUM;
    si (!_memoriam_probare(m, a[ZEPHYRUM], magnitudo(time_t)))
    {
        redde FALSUM;
    }
    hospitis = localtime(
        (constans time_t*)(memoriae_index)a[ZEPHYRUM]);
    si (hospitis == NIHIL)
    {
        redde VERUM;
    }
    si (m->tempus_locale == NIHIL)
    {
        m->tempus_locale = regio_allocare(m->regio,
            magnitudo(structura tm));
        si (m->tempus_locale == NIHIL)
        {
            _vitium(m, "localtime: memoria exhausta");
            redde FALSUM;
        }
    }
    memcpy(m->tempus_locale, hospitis, magnitudo(structura tm));
    *fr = (i64)(memoriae_index)m->tempus_locale;
    redde VERUM;
}

/* textus hospitis in regionem per titulum exscriptus: valor immutatus
 * bloccum EUNDEM reddit (vide AmbitusExscriptus) */
interior b32
_textum_exscribere (
             Machinula*  m,
     AmbitusExscriptus** catena,
    constans character*  titulus,
    constans character*  valor,
    constans character*  nuntius,
                   i64*  fr)
{
    AmbitusExscriptus* nodus;
            character* bloccus;
       memoriae_index  longitudo;

    per (nodus = *catena; nodus != NIHIL; nodus = nodus->proximum)
    {
        si (strcmp(nodus->titulus, titulus) == ZEPHYRUM)
        {
            frange;
        }
    }
    si (nodus != NIHIL && strcmp(nodus->bloccus, valor) == ZEPHYRUM)
    {
        *fr = (i64)(memoriae_index)nodus->bloccus;
        redde VERUM;
    }
    longitudo  = strlen(valor) + I;
    bloccus    = regio_allocare(m->regio, longitudo);
    si (nodus == NIHIL && bloccus != NIHIL)
    {
        nodus = piscina_allocare(m->piscina, magnitudo(*nodus));
        si (nodus != NIHIL)
        {
            nodus->titulus = piscina_allocare(m->piscina,
                strlen(titulus) + I);
            si (nodus->titulus == NIHIL)
            {
                nodus = NIHIL;
            }
        }
        si (nodus != NIHIL)
        {
            strcpy(nodus->titulus, titulus);
            nodus->proximum  = *catena;
            *catena          = nodus;
        }
    }
    si (nodus == NIHIL || bloccus == NIHIL)
    {
        _vitium(m, nuntius);
        redde FALSUM;
    }
    memcpy(bloccus, valor, longitudo);
    nodus->bloccus  = bloccus;
    *fr             = (i64)(memoriae_index)bloccus;
    redde VERUM;
}

/* CANALIS LECTIONUM (examen 96, spec canalis-lectionum): scripta
 * sessionis per filum legunt, filum per lib/lectiones.c notat, quae
 * getenv("FABRICA_LECTIONES") legit - antea 'decipula vocata:
 * getenv'. LACUNA NOTA: sub FABRICA_LECTIONES lectiones_notare
 * ulterius currit (open/write + magnitudo(_via_aperta) quam demissio
 * aestimare nequit - 'magnitudo inaestimabilis'); colloquium nondum
 * sub fabrica currit (park in tabulario). */
interior b32
_aed_getenv (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    constans character* titulus;
    constans character* valor;

    (vacuum)n;
    *fr = ZEPHYRUM;
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    titulus  = (constans character*)(memoriae_index)a[ZEPHYRUM];
    valor    = getenv(titulus);
    si (valor == NIHIL)
    {
        redde VERUM;
    }
    redde _textum_exscribere(m, &m->ambitus, titulus, valor,
        "getenv: memoria exhausta", fr);
}

/* strerror(numerus): nuntius hospitis exscriptus, unus per numerum
 * (nuntius prior post vocationem alteram manet). Sessio: licet */
interior b32
_aed_strerror (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
                character  titulus[XXXII];
       constans character* valor;
                  integer  numerus = (integer)(s64)_canonicum(
                      a[ZEPHYRUM], MEDULLA_TYPUS_S32);

    (vacuum)n;
    *fr    = ZEPHYRUM;
    valor  = strerror(numerus);
    si (valor == NIHIL)
    {
        redde VERUM;
    }
    sprintf(titulus, "%d", numerus);
    redde _textum_exscribere(m, &m->nuntii_errorum, titulus, valor,
        "strerror: memoria exhausta", fr);
}


/* ==================================================
 * DIRECTORIA, AMBITUS, IDENTITAS (M5b I.2)
 * ================================================== */

interior DirectoriumApertum*
_directorium_invenire (
    constans Machinula* m,
                   i64  ansa)
{
    DirectoriumApertum* d;

    si (ansa == ZEPHYRUM)
    {
        redde NIHIL;
    }
    per (d = m->directoria; d != NIHIL; d = d->proximum)
    {
        si (   d->hospes                       != NIHIL
            && (i64)(memoriae_index)d->bloccus == ansa)
        {
            redde d;
        }
    }
    redde NIHIL;
}

/* sessio: licet (lectio); notatur ut iter_directoria (D aut A) */
#ifndef _WIN32
interior b32
_aed_opendir (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    constans character* via =
        (constans character*)(memoriae_index)a[ZEPHYRUM];
    DirectoriumApertum* d;
                   DIR* hospes;
                vacuum* bloccus;

    (vacuum)n;
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    *fr    = ZEPHYRUM;
    errno  = ZEPHYRUM;
    /* <tolera codex="CANALIS_PRAETERITUS" (>machinula: libc hospitis
     * exacta (errno, monstrator) - notatur infra */
    hospes = opendir(via);
    _errno_retro(m);
    si (hospes == NIHIL)
    {
        lectiones_notare(LECTIO_ABSENS, via);
        redde VERUM;
    }
    lectiones_notare(LECTIO_ENUMERAVIT, via);
    bloccus = regio_allocare(m->regio, magnitudo(structura dirent));
    per (d = m->directoria; d != NIHIL && d->hospes != NIHIL;
        d = d->proximum)
    {
    }
    si (d == NIHIL && bloccus != NIHIL)
    {
        d = piscina_allocare(m->piscina, magnitudo(*d));
        si (d != NIHIL)
        {
            d->proximum    = m->directoria;
            m->directoria  = d;
        }
    }
    si (d == NIHIL || bloccus == NIHIL)
    {
        closedir(hospes);
        _vitium(m, "opendir: memoria exhausta");
        redde FALSUM;
    }
    d->hospes   = hospes;
    d->bloccus  = bloccus;
    *fr         = (i64)(memoriae_index)bloccus;
    redde VERUM;
}
#endif /* !_WIN32 */

/* introitus hospitis in bloccum regionis exscribitur: d_reclen
 * octeti solum (introitus hospitis brevior quam structura esse
 * potest), reliqua zephyra */
#ifndef _WIN32
interior b32
_aed_readdir (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
          DirectoriumApertum* d = _directorium_invenire(m,
              a[ZEPHYRUM]);
    constans structura dirent* introitus;
               memoriae_index longitudo;

    (vacuum)n;
    si (d == NIHIL)
    {
        _vitium(m, "readdir: ansa insana");
        redde FALSUM;
    }
    *fr        = ZEPHYRUM;
    introitus  = readdir(d->hospes);
    si (introitus == NIHIL)
    {
        redde VERUM;
    }
    longitudo = (memoriae_index)introitus->d_reclen;
    si (longitudo > magnitudo(structura dirent))
    {
        longitudo = magnitudo(structura dirent);
    }
    memset(d->bloccus, ZEPHYRUM, magnitudo(structura dirent));
    memcpy(d->bloccus, introitus, longitudo);
    *fr = (i64)(memoriae_index)d->bloccus;
    redde VERUM;
}
#endif /* !_WIN32 */

#ifndef _WIN32
interior b32
_aed_closedir (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    DirectoriumApertum* d = _directorium_invenire(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (d == NIHIL)
    {
        _vitium(m, "closedir: ansa insana");
        redde FALSUM;
    }
    *fr = (i64)(s64)closedir(d->hospes);
    (vacuum)regio_liberare(m->regio, d->bloccus);
    d->hospes   = NIHIL;
    d->bloccus  = NIHIL;
    redde VERUM;
}
#endif /* !_WIN32 */


/* nexum IPSUM describit; sessio: licet; X si exstat, A si non (ut
 * lectiones_stat) */
#ifndef _WIN32
interior b32
_aed_lstat (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    constans character* via =
        (constans character*)(memoriae_index)a[ZEPHYRUM];
                   s32 fructus;

    (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_memoriam_probare(m, a[I], magnitudo(structura stat)))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    /* <tolera codex="CANALIS_PRAETERITUS" (>machinula: libc hospitis
     * exacta (errno, valor int) - notatur infra */
    fructus = (s32)lstat(via,
        (structura stat*)(memoriae_index)a[I]);
    _errno_retro(m);
    lectiones_notare((fructus == ZEPHYRUM) ? LECTIO_EXSTAT
        : LECTIO_ABSENS, via);
    *fr = (i64)(s64)fructus;
    redde VERUM;
}
#endif /* !_WIN32 */

interior b32
_aed_rmdir (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "rmdir in sessione recusatum");
        redde FALSUM;
    }
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int) - notatur supra */
    *fr = (i64)(s64)rmdir(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    _errno_retro(m);
    redde VERUM;
}

/* symlink (M6 I.6): scriptura - in sessione recusatur; via NOVA
 * (argumentum secundum) in libro lectionum notatur */
#ifndef _WIN32
interior b32
_aed_symlink (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "symlink in sessione recusatum");
        redde FALSUM;
    }
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I]))
    {
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[I]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int) - notatur supra */
    *fr = (i64)(s64)symlink(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

/* ambitus PROCESSUS mutatur (hospes et machinula eundem habent):
 * in sessione recusatur ut scriptura */
#ifndef _WIN32
interior b32
_aed_setenv (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "setenv in sessione recusatum");
        redde FALSUM;
    }
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I]))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)setenv(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I],
        (integer)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

#ifndef _WIN32
interior b32
_aed_unsetenv (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "unsetenv in sessione recusatum");
        redde FALSUM;
    }
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)unsetenv(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

/* sessio: recusatur vexillo processuum (valor inter replicationes
 * differt) */
interior b32
_aed_getpid (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)a;
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "getpid in sessione recusatum");
        redde FALSUM;
    }
    *fr = (i64)(s64)getpid();
    redde VERUM;
}


/* ==================================================
 * M5b II.5: aedificata descriptorum (open, close, read, write, pipe,
 * dup2, fcntl, poll), chmod, system.
 *
 * Descriptores hospitis UT SUNT: numerus quem programma tenet
 * descriptor processus ipsius est (0, 1, 2 flumina interpretis;
 * programma quod alienum claudit interpretem laedit - interpres non
 * est carcer, ut de kill dictum). Sessio familiam totam recusat
 * (MACHINULA_RECUSARE_DESCRIPTORES): descriptor crudus status est
 * quem replicatio reddere nequit. Sedes et acies ANTE vocationem
 * hospitis probantur (_memoriam_probare): monstrator insanus halitus
 * est, numquam scriptura hospitis in memoriam alienam.
 * ================================================== */

/* VERUM si familia descriptorum recusata (halitus positus) */
interior b32
_descriptores_recusati (
             Machinula* m,
    constans character* nuntius)
{
    si (m->recusationes & MACHINULA_RECUSARE_DESCRIPTORES)
    {
        _recusare(m, nuntius);
        redde VERUM;
    }
    redde FALSUM;
}

/* open(via, vexilla) aut open(via, vexilla, modus): modus solum cum
 * argumento tertio legitur. Liber lectionum: scriptura si vexilla
 * scribunt aut creant, alioquin lectio. */
interior b32
_aed_open (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    constans character* via = (constans character*)(memoriae_index)
        a[ZEPHYRUM];
               integer vexilla;
               integer modus = ZEPHYRUM;
               integer fossa;

    si (_descriptores_recusati(m, "open in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (!_memoriam_probare(m, a[ZEPHYRUM], I))
    {
        redde FALSUM;
    }
    vexilla = (integer)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32);
    si (n >= III)
    {
        modus = (integer)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32);
    }
    errno = ZEPHYRUM;
    /* <tolera codex="CANALIS_PRAETERITUS" (>machinula: open hospitis
     * exactum (errno, vexilla quaevis) - notatur infra */
    fossa = open(via, vexilla, modus);
    lectiones_notare(
        (vexilla & (O_WRONLY | O_RDWR | O_CREAT | O_TRUNC | O_APPEND))
            ? LECTIO_SCRIPSIT
            : (fossa >= ZEPHYRUM ? LECTIO_LEGIT : LECTIO_ABSENS),
        via);
    *fr = (i64)(s64)fossa;
    _errno_retro(m);
    redde VERUM;
}

interior b32
_aed_close (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m, "close in sessione recusatum"))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)close(
        (integer)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}

interior b32
_aed_read (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m, "read in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   a[II] != (i64)ZEPHYRUM
        && !_memoriam_probare(m, a[I], (memoriae_index)a[II]))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    /* read hospitis exactum super descriptorem programmatis (via
     * ignota - liber lectionum viam in open notavit) */
    *fr = (i64)(s64)read(
        (integer)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32),
        (vacuum*)(memoriae_index)a[I],
        HOSPES_NUMERUS_IO((memoriae_index)a[II]));
    _errno_retro(m);
    redde VERUM;
}

interior b32
_aed_write (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m, "write in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   a[II] != (i64)ZEPHYRUM
        && !_memoriam_probare(m, a[I], (memoriae_index)a[II]))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    /* write hospitis exactum super descriptorem programmatis (via
     * ignota - liber lectionum viam in open notavit) */
    *fr = (i64)(s64)write(
        (integer)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32),
        (constans vacuum*)(memoriae_index)a[I],
        HOSPES_NUMERUS_IO((memoriae_index)a[II]));
    _errno_retro(m);
    redde VERUM;
}

#ifndef _WIN32
interior b32
_aed_pipe (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m, "pipe in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (!_memoriam_probare(m, a[ZEPHYRUM], II * magnitudo(integer)))
    {
        redde FALSUM;
    }
    errno  = ZEPHYRUM;
    *fr    = (i64)(s64)pipe((integer*)(memoriae_index)a[ZEPHYRUM]);
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

interior b32
_aed_dup2 (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m, "dup2 in sessione recusatum"))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)dup2(
        (integer)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32),
        (integer)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}

/* fcntl: F_GETFL, F_SETFL, F_GETFD, F_SETFD solum (argumentum
 * tertium integer). Mandatum aliud (clausurae, F_DUPFD...) formam
 * argumenti aliam habet: halitus nominatus, numquam coniectura. */
#ifndef _WIN32
interior b32
_aed_fcntl (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    integer fossa;
    integer mandatum;
    integer argumentum = ZEPHYRUM;

    si (_descriptores_recusati(m, "fcntl in sessione recusatum"))
    {
        redde FALSUM;
    }
    fossa = (integer)(s64)_canonicum(a[ZEPHYRUM],
        MEDULLA_TYPUS_S32);
    mandatum = (integer)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32);
    si (   mandatum != F_GETFL && mandatum != F_SETFL
        && mandatum != F_GETFD && mandatum != F_SETFD)
    {
        character nuntius[LXXX];

        sprintf(nuntius, "fcntl: mandatum non sustentum: %d",
            mandatum);
        _vitium(m, nuntius);
        redde FALSUM;
    }
    si (n >= III)
    {
        argumentum = (integer)(s64)_canonicum(a[II],
            MEDULLA_TYPUS_S32);
    }
    errno  = ZEPHYRUM;
    *fr    = (i64)(s64)fcntl(fossa, mandatum, argumentum);
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

/* struct pollfd: forma nostra ≡ forma hospitis CERTIFICATA
 * (auspex_posix.sh) - acies directe per monstratorem hospitis */
#ifndef _WIN32
interior b32
_aed_poll (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    i64 numerus = _canonicum(a[I], MEDULLA_TYPUS_I32);

    (vacuum)n;
    si (_descriptores_recusati(m, "poll in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   numerus != (i64)ZEPHYRUM
        && !_memoriam_probare(m, a[ZEPHYRUM],
               (memoriae_index)numerus * magnitudo(structura pollfd)))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)poll(
        (structura pollfd*)(memoriae_index)a[ZEPHYRUM],
        (nfds_t)numerus,
        (integer)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

interior b32
_aed_chmod (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "chmod in sessione recusatum");
        redde FALSUM;
    }
    si (!_memoriam_probare(m, a[ZEPHYRUM], I))
    {
        redde FALSUM;
    }
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    errno = ZEPHYRUM;
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>machinula: libc hospitis
     * exacta (errno, valor int, modus quivis) - notatur supra */
    *fr = (i64)(s64)chmod(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (mode_t)_canonicum(a[I], MEDULLA_TYPUS_I16));
    _errno_retro(m);
    redde VERUM;
}

/* system: mandatum hospiti UT EST (testa hospitis); flumina NON
 * purgantur (nec nativum purgat). Monstrator NIHIL licet (quaestio
 * 'adestne testa'). */
interior b32
_aed_system (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "system in sessione recusatum");
        redde FALSUM;
    }
    si (   a[ZEPHYRUM] != (i64)ZEPHYRUM
        && !_memoriam_probare(m, a[ZEPHYRUM], I))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)system(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    _errno_retro(m);
    redde VERUM;
}


/* ==================================================
 * M5b II.6: libc altera - sscanf, clock_gettime, calloc, ungetc,
 * tmpfile, fsync (strncat, strpbrk, log, log10, atan2 purae sunt)
 * ================================================== */

#define SCANSIO_SIGNUM_MAXIMUM CXXVII

/* signum numeri ex fonte in sedem localem: usque ad latitudinem (0 =
 * sine fine), spatium aut finem; strtol / strtod hospitis deinde
 * quantum VERE numerus sit iudicat */
interior s32
_scansio_signum (
    constans character* fons,
                   s32  latitudo,
             character* sedes)
{
    s32 k = ZEPHYRUM;

    dum (   fons[k] != '\0' && !isspace((insignatus character)fons[k])
         && k < SCANSIO_SIGNUM_MAXIMUM
         && (latitudo == ZEPHYRUM || k < latitudo))
    {
        sedes[k] = fons[k];
        k++;
    }
    sedes[k] = '\0';
    redde k;
}

/* sscanf: scansor PROPRIUS, non hospitis - quaeque scriptura per
 * monstratorem it cuius latitudo ANTE probata est. Conversiones:
 * d i u x (l, ll), f (l), c, s; latitudo et '*'; '%%'. Cetera
 * halitus nominatus. %s sine latitudine recusatur (scriptura sine
 * fine); argumentum deficiens vitium est, non lectio acervi. */
interior b32
_aed_sscanf (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    constans character* fons;
    constans character* forma;
             character  signum[SCANSIO_SIGNUM_MAXIMUM + I];
                   s32  proximum   = II;
                   s32  assignata  = ZEPHYRUM;
                   b32  defecit    = FALSUM;

    si (n < II)
    {
        _vitium(m, "sscanf: argumenta desunt");
        redde FALSUM;
    }
    si (   !_memoriam_probare(m, a[ZEPHYRUM], I)
        || !_memoriam_probare(m, a[I], I))
    {
        redde FALSUM;
    }
    fons   = (constans character*)(memoriae_index)a[ZEPHYRUM];
    forma  = (constans character*)(memoriae_index)a[I];
    dum (*forma != '\0')
    {
        character  conversio;
              s32  latitudo   = ZEPHYRUM;
              s32  longitudo  = ZEPHYRUM;
              b32  omissa     = FALSUM;
              i64  meta       = ZEPHYRUM;
        character* finis;
              s32  sumpta;

        si (isspace((insignatus character)*forma))
        {
            dum (isspace((insignatus character)*forma))
            {
                forma++;
            }
            dum (isspace((insignatus character)*fons))
            {
                fons++;
            }
            perge;
        }
        si (*forma != '%')
        {
            si (*fons == '\0')
            {
                defecit = VERUM;
                frange;
            }
            si (*fons != *forma)
            {
                frange;
            }
            fons++;
            forma++;
            perge;
        }
        forma++;
        si (*forma == '%')
        {
            dum (isspace((insignatus character)*fons))
            {
                fons++;
            }
            si (*fons == '\0')
            {
                defecit = VERUM;
                frange;
            }
            si (*fons != '%')
            {
                frange;
            }
            fons++;
            forma++;
            perge;
        }
        si (*forma == '*')
        {
            omissa = VERUM;
            forma++;
        }
        dum (isdigit((insignatus character)*forma))
        {
            si (latitudo < (s32)M * M)
            {
                latitudo = latitudo * X + (s32)(*forma - '0');
            }
            forma++;
        }
        si (*forma == 'l')
        {
            longitudo = I;
            forma++;
            si (*forma == 'l')
            {
                longitudo = II;
                forma++;
            }
        }
        conversio = *forma;
        si (   conversio                    == '\0'
            || strchr("diuxfcs", conversio) == NIHIL
            || (longitudo != ZEPHYRUM
                && (conversio == 'c' || conversio == 's'))
            || (longitudo == II && conversio == 'f'))
        {
            character nuntius[LXXX];

            si (   longitudo != ZEPHYRUM && conversio != '\0'
                && strchr("diuxfcs", conversio) != NIHIL)
            {
                conversio = 'l';
            }
            sprintf(nuntius, "sscanf: conversio non sustenta: %%%c",
                conversio);
            _vitium(m, nuntius);
            redde FALSUM;
        }
        forma++;
        si (conversio == 's' && latitudo == ZEPHYRUM && !omissa)
        {
            _vitium(m, "sscanf: %s sine latitudine");
            redde FALSUM;
        }
        /* meta ANTE lectionem probatur, latitudine conversionis */
        si (!omissa)
        {
            memoriae_index octeti;

            si (proximum >= n)
            {
                _vitium(m, "sscanf: argumenta desunt");
                redde FALSUM;
            }
            meta = a[proximum++];
            si (conversio == 's')
            {
                octeti = (memoriae_index)latitudo + I;
            }
            alioquin si (conversio == 'c')
            {
                octeti = latitudo == ZEPHYRUM
                    ? (memoriae_index)I : (memoriae_index)latitudo;
            }
            alioquin
            {
                octeti = longitudo == ZEPHYRUM
                    ? (memoriae_index)IV : (memoriae_index)VIII;
            }
            si (!_memoriam_probare(m, meta, octeti))
            {
                redde FALSUM;
            }
        }
        si (conversio == 'c')
        {
            memoriae_index numerus = latitudo == ZEPHYRUM
                ? (memoriae_index)I : (memoriae_index)latitudo;
            memoriae_index k;

            per (k = ZEPHYRUM; k < numerus; k++)
            {
                si (fons[k] == '\0')
                {
                    defecit = VERUM;
                    frange;
                }
            }
            si (defecit)
            {
                frange;
            }
            si (!omissa)
            {
                memcpy((vacuum*)(memoriae_index)meta, fons, numerus);
                assignata++;
            }
            fons += numerus;
            perge;
        }
        dum (isspace((insignatus character)*fons))
        {
            fons++;
        }
        si (*fons == '\0')
        {
            defecit = VERUM;
            frange;
        }
        si (conversio == 's')
        {
            s32 k = ZEPHYRUM;

            dum (   fons[k] != '\0'
                 && !isspace((insignatus character)fons[k])
                 && (latitudo == ZEPHYRUM || k < latitudo))
            {
                k++;
            }
            si (!omissa)
            {
                character* sedes = (character*)(memoriae_index)meta;

                memcpy(sedes, fons, (memoriae_index)k);
                sedes[k] = '\0';
                assignata++;
            }
            fons += k;
            perge;
        }
        (vacuum)_scansio_signum(fons, latitudo, signum);
        si (conversio == 'f')
        {
            duplex valor = strtod(signum, &finis);

            sumpta = (s32)(finis - signum);
            si (sumpta == ZEPHYRUM)
            {
                frange;
            }
            si (!omissa)
            {
                si (longitudo == ZEPHYRUM)
                {
                    fluitans angustus = (fluitans)valor;

                    memcpy((vacuum*)(memoriae_index)meta, &angustus,
                        magnitudo(angustus));
                }
                alioquin
                {
                    memcpy((vacuum*)(memoriae_index)meta, &valor,
                        magnitudo(valor));
                }
                assignata++;
            }
        }
        alioquin
        {
            i64 verbum;

            si (conversio == 'd' || conversio == 'i')
            {
                verbum = (i64)(s64)strtol(signum, &finis,
                    conversio == 'd' ? X : ZEPHYRUM);
            }
            alioquin
            {
                verbum = (i64)strtoul(signum, &finis,
                    conversio == 'u' ? X : XVI);
            }
            sumpta = (s32)(finis - signum);
            si (sumpta == ZEPHYRUM)
            {
                frange;
            }
            si (!omissa)
            {
                memcpy((vacuum*)(memoriae_index)meta, &verbum,
                    longitudo == ZEPHYRUM
                        ? (memoriae_index)IV : (memoriae_index)VIII);
                assignata++;
            }
        }
        fons += sumpta;
    }
    *fr = (defecit && assignata == ZEPHYRUM)
        ? (i64)(s64)-I : (i64)(s64)assignata;
    redde VERUM;
}

/* clock_gettime: horologium quodvis hospiti traditur (ignotum -1 et
 * EINVAL reddit); structura timespec XVI octetorum eadem utrimque */
#ifndef _WIN32
interior b32
_aed_clock_gettime (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m, "clock_gettime in sessione recusatum"
            " - determinismus replicationis");
        redde FALSUM;
    }
    si (!_memoriam_probare(m, a[I], magnitudo(structura timespec)))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)clock_gettime(
        (clockid_t)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32),
        (structura timespec*)(memoriae_index)a[I]);
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

/* calloc: productum superfluens NIHIL reddit, non bloccum brevem */
interior b32
_aed_calloc (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    memoriae_index  numerus = (memoriae_index)a[ZEPHYRUM];
    memoriae_index  mensura = (memoriae_index)a[I];
            vacuum* bloccus = NIHIL;

    (vacuum)n;
    si (mensura == ZEPHYRUM || numerus <= (memoriae_index)-I / mensura)
    {
        bloccus = regio_allocare(m->regio, numerus * mensura);
        si (bloccus != NIHIL)
        {
            memset(bloccus, ZEPHYRUM, numerus * mensura);
        }
    }
    *fr = (i64)(memoriae_index)bloccus;
    redde VERUM;
}

interior b32
_aed_ungetc (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl = _ansam_solvere(m, a[I]);

    (vacuum)n;
    si (pl == NIHIL)
    {
        _vitium(m, "ungetc: ansa ignota");
        redde FALSUM;
    }
    *fr = (i64)(s64)ungetc(
        (int)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32), pl);
    redde VERUM;
}

/* setbuf (M6 II.8): consilium capsae SOLUM. Ansa probatur; hospiti
 * nihil traditur - capsa programmatis in regione est, et flumen quod
 * interpres iam tetigit capsam mutare non licet (C89 7.9.5.5: ante
 * operationem ullam). Contentum effusionis capsa non mutat. */
interior b32
_aed_setbuf (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    *fr = ZEPHYRUM;
    si (n < I || _ansam_solvere(m, a[ZEPHYRUM]) == NIHIL)
    {
        _vitium(m, "setbuf: ansa ignota");
        redde FALSUM;
    }
    redde VERUM;
}

/* tmpfile: plagula scribenda - in sessione sub scripturis recusatur */
interior b32
_aed_tmpfile (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    FILE* pl;
     i64  ansa = ZEPHYRUM;

    (vacuum)a;
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, "tmpfile in sessione recusatum");
        redde FALSUM;
    }
    errno  = ZEPHYRUM;
    pl     = tmpfile();
    si (pl != NIHIL)
    {
        i64 k;

        per (k = III; k < (i64)ANSAE_MAXIMAE; k++)
        {
            si (m->ansae[k] == NIHIL)
            {
                m->ansae[k]  = pl;
                ansa         = k;
                frange;
            }
        }
        si (ansa == ZEPHYRUM)
        {
            fclose(pl);
            _vitium(m, "ansae exhaustae");
            redde FALSUM;
        }
    }
    _errno_retro(m);
    *fr = ansa;
    redde VERUM;
}

#ifndef _WIN32
interior b32
_aed_fsync (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m, "fsync in sessione recusatum"))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)fsync(
        (integer)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

interior b32
_aed_strncat (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || (a[II] != (i64)ZEPHYRUM && !_catenam_probare(m, a[I])))
    {
        redde FALSUM;
    }
    si (a[II] != (i64)ZEPHYRUM)
    {
        constans character* fons =
            (constans character*)(memoriae_index)a[I];
        constans character* finis = memchr(fons, ZEPHYRUM,
            (memoriae_index)a[II]);
            memoriae_index addenda = (finis != NIHIL)
                ? (memoriae_index)(finis
                    - fons) : (memoriae_index)a[II];

        si (!_octetos_probare(m, a[ZEPHYRUM],
                strlen((constans character*)(memoriae_index)
                    a[ZEPHYRUM]) + addenda + I))
        {
            redde FALSUM;
        }
    }
    *fr = (i64)(memoriae_index)strncat(
        (character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I],
        (memoriae_index)a[II]);
    redde VERUM;
}

interior b32
_aed_strpbrk (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I]))
    {
        redde FALSUM;
    }
    *fr = (i64)(memoriae_index)strpbrk(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    redde VERUM;
}

interior b32
_aed_log (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(log(_f64_de_verbo(a[ZEPHYRUM])));
    redde VERUM;
}

interior b32
_aed_log10 (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(log10(_f64_de_verbo(a[ZEPHYRUM])));
    redde VERUM;
}

/* acos(x) */
interior b32
_aed_acos (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(acos(_f64_de_verbo(a[ZEPHYRUM])));
    redde VERUM;
}

/* asin(x) */
interior b32
_aed_asin (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(asin(_f64_de_verbo(a[ZEPHYRUM])));
    redde VERUM;
}

/* tan(x) */
interior b32
_aed_tan (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(tan(_f64_de_verbo(a[ZEPHYRUM])));
    redde VERUM;
}

/* tanh(x) */
interior b32
_aed_tanh (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(tanh(_f64_de_verbo(a[ZEPHYRUM])));
    redde VERUM;
}

/* strspn(textus, signa): longitudo praefixi */
interior b32
_aed_strspn (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I]))
    {
        redde FALSUM;
    }
    *fr = (i64)strspn(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    redde VERUM;
}

interior b32
_aed_atan2 (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)m; (vacuum)n;
    *fr = _verbum_de_f64(atan2(_f64_de_verbo(a[ZEPHYRUM]),
        _f64_de_verbo(a[I])));
    redde VERUM;
}


/* ==================================================
 * M5b II.6b: qsort - aedificatum quod comparatorem REVOCAT
 * ================================================== */

interior b32
_functionem_revocare (
              Machinula* m,
                    i64  inscriptio,
           constans i64* argumenta,
                    s32  numerus,
     constans character* nuntius_saltus,
                    i64* fructus);

/* qsort hospitis comparatori contextum non tradit: ordinatio currens
 * hic stat (servata et restituta circa qsort in comparatore) */
hic_manens structura {
    Machinula* machinula;
          i64  comparator;
          b32  defecit;
} _ordinatio;

/* comparator lateris hospitis: comparatorem hospitatum revocat. Post
 * halitum omnia AEQUALIA reddit - qsort hospitis interrumpi nequit,
 * ergo sine revocationibus ad finem currit */
interior integer
_ordinationis_comparator (
    constans vacuum* a,
    constans vacuum* b)
{
    i64 argumenta[II];
    i64 fructus = ZEPHYRUM;

    si (_ordinatio.defecit)
    {
        redde ZEPHYRUM;
    }
    argumenta[ZEPHYRUM]  = (i64)(memoriae_index)a;
    argumenta[I]         = (i64)(memoriae_index)b;
    si (!_functionem_revocare(_ordinatio.machinula,
            _ordinatio.comparator, argumenta, II,
            "qsort: longjmp ex comparatore", &fructus))
    {
        _ordinatio.defecit = VERUM;
        redde ZEPHYRUM;
    }
    redde (integer)(s64)_canonicum(fructus, MEDULLA_TYPUS_S32);
}

/* qsort HOSPITIS (non algorithmus proprius): ordo aequalium idem ac
 * in aedificato clang. Tabula tota ante probatur. */
interior b32
_aed_qsort (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    memoriae_index numerus = (memoriae_index)a[I];
    memoriae_index mensura = (memoriae_index)a[II];
               b32 defecit;
    structura {
        Machinula* machinula;
              i64  comparator;
              b32  defecit;
    } prior;

    (vacuum)n;
    si (mensura != ZEPHYRUM && numerus > (memoriae_index)-I / mensura)
    {
        _vitium(m, "qsort: mensura superfluens");
        redde FALSUM;
    }
    si (   numerus * mensura != ZEPHYRUM
        && !_memoriam_probare(m, a[ZEPHYRUM], numerus * mensura))
    {
        redde FALSUM;
    }
    prior.machinula        = _ordinatio.machinula;
    prior.comparator       = _ordinatio.comparator;
    prior.defecit          = _ordinatio.defecit;
    _ordinatio.machinula   = m;
    _ordinatio.comparator  = a[III];
    _ordinatio.defecit     = FALSUM;
    si (numerus * mensura != ZEPHYRUM)
    {
        qsort((vacuum*)(memoriae_index)a[ZEPHYRUM], numerus, mensura,
            _ordinationis_comparator);
    }
    defecit                = _ordinatio.defecit;
    _ordinatio.machinula   = prior.machinula;
    _ordinatio.comparator  = prior.comparator;
    _ordinatio.defecit     = prior.defecit;
    si (defecit)
    {
        redde FALSUM;   /* halitus iam positus */
    }
    *fr = ZEPHYRUM;
    redde VERUM;
}

/* M5b I.3: aedificata processuum. fork NON purgat flumina (nec
 * nativum purgat - programma fflush ante vocat); in latere prolis
 * signum ponitur. */
#ifndef _WIN32
interior b32
_aed_fork (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    pid_t proles;

    (vacuum)a;
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "fork in sessione recusatum");
        redde FALSUM;
    }
    errno   = ZEPHYRUM;
    proles  = fork();
    si (proles == (pid_t)ZEPHYRUM)
    {
        m->proles = VERUM;
    }
    *fr = (i64)(s64)proles;
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

/* monstrator status NIHIL licet; alioquin ANTE vocationem probatur
 * (proles non colligitur si monstrator insanus) */
#ifndef _WIN32
interior b32
_aed_waitpid (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "waitpid in sessione recusatum");
        redde FALSUM;
    }
    si (   a[I] != (i64)ZEPHYRUM
        && !_memoriam_probare(m, a[I], magnitudo(integer)))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)waitpid(
        (pid_t)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32),
        (integer*)(memoriae_index)a[I],
        (integer)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

/* processus et signum programmatis hospiti UT SUNT traduntur
 * (interpres non est carcer; sessio totum recusat) */
#ifndef _WIN32
interior b32
_aed_kill (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "kill in sessione recusatum");
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)kill(
        (pid_t)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32),
        (integer)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32));
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

/* monstrator secundus (residuum) NIHIL licet */
#ifndef _WIN32
interior b32
_aed_nanosleep (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m, "nanosleep in sessione recusatum");
        redde FALSUM;
    }
    si (   !_memoriam_probare(m, a[ZEPHYRUM],
               magnitudo(structura timespec))
        || (   a[I] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[I],
                   magnitudo(structura timespec))))
    {
        redde FALSUM;
    }
    errno = ZEPHYRUM;
    *fr = (i64)(s64)nanosleep(
        (constans structura timespec*)(memoriae_index)a[ZEPHYRUM],
        (structura timespec*)(memoriae_index)a[I]);
    _errno_retro(m);
    redde VERUM;
}
#endif /* !_WIN32 */

/* in PROLE: processus statim finitur, flumina NON purgantur (ut
 * nativum). EXTRA prolem: halitus BENE cum codice ut exit - hospes
 * (cursor, probatio) vivit; differentia a nativo NOMINATA. */
interior b32
_aed_exit_statim (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    s64 codex = (s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32);

    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "_exit in sessione recusatum");
        redde FALSUM;
    }
    si (m->proles)
    {
        _exit((integer)codex);
    }
    *fr = ZEPHYRUM;
    _halitum_ponere(m, MACHINULA_BENE, codex, NIHIL);
    redde FALSUM;
}

/* lectores status: in libc macrae sunt, hic functiones (purae
 * arithmeticae; in sessione licent) */
#ifndef _WIN32
interior b32
_aed_wifexited (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    integer status = (integer)(s64)_canonicum(a[ZEPHYRUM],
        MEDULLA_TYPUS_S32);

    (vacuum)m;
    (vacuum)n;
    *fr = (i64)(WIFEXITED(status) ? I : ZEPHYRUM);
    redde VERUM;
}
#endif /* !_WIN32 */

#ifndef _WIN32
interior b32
_aed_wifsignaled (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    integer status = (integer)(s64)_canonicum(a[ZEPHYRUM],
        MEDULLA_TYPUS_S32);

    (vacuum)m;
    (vacuum)n;
    *fr = (i64)(WIFSIGNALED(status) ? I : ZEPHYRUM);
    redde VERUM;
}
#endif /* !_WIN32 */

#ifndef _WIN32
interior b32
_aed_wtermsig (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    integer status = (integer)(s64)_canonicum(a[ZEPHYRUM],
        MEDULLA_TYPUS_S32);

    (vacuum)m;
    (vacuum)n;
    *fr = (i64)(s64)WTERMSIG(status);
    redde VERUM;
}
#endif /* !_WIN32 */

#ifndef _WIN32
interior b32
_aed_wexitstatus (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    integer status = (integer)(s64)_canonicum(a[ZEPHYRUM],
        MEDULLA_TYPUS_S32);

    (vacuum)m;
    (vacuum)n;
    *fr = (i64)(s64)WEXITSTATUS(status);
    redde VERUM;
}
#endif /* !_WIN32 */

/* SALTUS NON LOCALES (M5b I.1). setjmp in ambitu vocantis (jmp_buf
 * = int[48], CXCII octeti) sex verba LXIV scribit: numerum
 * tabulatorum, cursorem stivae, instructionem vocationis setjmp,
 * registrum destinationis eius, seriem tabulati, signum. longjmp
 * tabulata ad numerum truncat, cursorem restituit, valorem in
 * registrum scribit et post vocationem setjmp resumit.
 * Tabulata INTERPRETIS mutantur: codex nativus haec vocare nequit
 * (machinula_aedificatum_interpretis; dorsum recusat nominatim).
 * DIFFERENTIA NOMINATA: registra tabulati setjmp post saltum
 * valores TEMPORIS SALTUS tenent (clang -O0 idem facit; lex C
 * localia non volatilia mutata indeterminata dicit). */
#define SALTUS_VERBA      VI
#define SALTUS_SIGNUM     ((i64)0x53414C5455533031)   /* "SALTUS01" */

interior b32
_aed_setjmp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    constans Tabulatum* t = m->tabulatum_summum;
                   i64  verba[SALTUS_VERBA];

    (vacuum)n;
    si (!_memoriam_probare(m, a[ZEPHYRUM], magnitudo(verba)))
    {
        redde FALSUM;
    }
    verba[ZEPHYRUM]  = (i64)xar_numerus(m->tabulata);
    verba[I]         = (i64)m->stiva_cursor;
    verba[II]        = (i64)t->instructio;
    verba[III]      = (i64)(s64)
        t->plana->instructiones[t->instructio].destinatio;
    verba[IV]  = t->series;
    verba[V]   = SALTUS_SIGNUM;
    memcpy((vacuum*)(memoriae_index)a[ZEPHYRUM], verba,
        magnitudo(verba));
    *fr = ZEPHYRUM;
    redde VERUM;
}

interior b32
_aed_longjmp (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    Tabulatum* t;
          i64  verba[SALTUS_VERBA];
          i64  valor = _canonicum(a[I], MEDULLA_TYPUS_S32);
          s64  destinatio;

    (vacuum)n;
    si (!_memoriam_probare(m, a[ZEPHYRUM], magnitudo(verba)))
    {
        redde FALSUM;
    }
    memcpy(verba, (constans vacuum*)(memoriae_index)a[ZEPHYRUM],
        magnitudo(verba));
    si (verba[V] != SALTUS_SIGNUM || verba[ZEPHYRUM] < (i64)I)
    {
        _vitium(m, "longjmp: ambitus insanus");
        redde FALSUM;
    }
    /* tabulatum quod setjmp vocavit rediit: aut numerus minor, aut
     * in loco eius tabulatum ALIUD stat (series differt) */
    si (verba[ZEPHYRUM] > (i64)xar_numerus(m->tabulata))
    {
        _vitium(m, "longjmp: ambitus obsoletus");
        redde FALSUM;
    }
    t = xar_obtinere(m->tabulata, (i32)verba[ZEPHYRUM] - I);
    si (t->series != verba[IV])
    {
        _vitium(m, "longjmp: ambitus obsoletus");
        redde FALSUM;
    }
    destinatio = (s64)verba[III];
    si (   verba[II]  >= (i64)t->plana->numerus
        || destinatio >= (s64)xar_numerus(t->functio->registra))
    {
        _vitium(m, "longjmp: ambitus insanus");
        redde FALSUM;
    }
    xar_truncare(m->tabulata, (i32)verba[ZEPHYRUM]);
    m->tabulatum_summum  = t;
    m->stiva_cursor      = (memoriae_index)verba[I];
    si (valor == ZEPHYRUM)
    {
        valor = I;   /* lex C: longjmp(b, 0) ut 1 traditur */
    }
    si (destinatio >= ZEPHYRUM)
    {
        t->registra[destinatio] = valor;
    }
    t->instructio     = (i32)verba[II] + I;
    m->saltus_factus  = VERUM;
    *fr               = ZEPHYRUM;
    redde VERUM;
}

/* inscriptio functionis libc ut monstrator genericus (typus verus
 * per conventionem AAPCS64 a vocante nativo servatur) */


/* ==================================================
 * WINDOWS: PLAGULAE ET VIAE (M6 2b.3)
 *
 * Nomina Windows sola (NOMINA_WINDOWS_SOLA). Lineae tabulae in OMNI
 * hospite stant: probationes monstratorum et recusationes sessionis
 * communes sunt, ergo sub portis domus currunt. Vocatio hospitis
 * IPSA sub '#ifdef _WIN32' stat; alibi attacta NOMINE sistit
 * ('<nomen> in hoc hospite abest'). Nihil aemulatur.
 *
 * Formae: WIN32_FIND_DATAA et WIN32_FILE_ATTRIBUTE_DATA per cl
 * certificatae (auspex_posix.sh) - scriptura DIRECTA per monstratorem
 * programmatis post probationem magnitudinis TOTIUS.
 * ================================================== */

#define FORMA_INVENTI_WINDOWS     320  /* WIN32_FIND_DATAA */
#define FORMA_ATTRIBUTORUM_WINDOWS 36  /* WIN32_FILE_ATTRIBUTE_DATA */
#define FORMA_TEMPORIS_WINDOWS      8  /* FILETIME */
#define FORMA_SECURITATIS_WINDOWS  24  /* SECURITY_ATTRIBUTES */
#define FORMA_MEMORIAE_WINDOWS     72  /* PROCESS_MEMORY_COUNTERS */

#ifdef _WIN32
nomen character _forma_inventi_certa[
    (magnitudo(WIN32_FIND_DATAA) == FORMA_INVENTI_WINDOWS) ? I : -I];
nomen character _forma_attributorum_certa[
    (magnitudo(WIN32_FILE_ATTRIBUTE_DATA)
        == FORMA_ATTRIBUTORUM_WINDOWS) ? I : -I];
nomen character _forma_temporis_certa[
    (magnitudo(FILETIME) == FORMA_TEMPORIS_WINDOWS) ? I : -I];
nomen character _forma_securitatis_certa[
    (magnitudo(SECURITY_ATTRIBUTES) == FORMA_SECURITATIS_WINDOWS)
        ? I : -I];
nomen character _forma_memoriae_certa[
    (magnitudo(PROCESS_MEMORY_COUNTERS) == FORMA_MEMORIAE_WINDOWS)
        ? I : -I];
#endif

#ifdef _WIN32
/* valor GetLastError hospitis in machinulam: STATIM post vocationem
 * hospitis, ante notas libri lectionum */
interior vacuum
_error_retro (
    Machinula* m)
{
    m->error_ultimus = (i64)GetLastError();
}
#else
interior b32
_hospes_alienus (
             Machinula* m,
    constans character* nuntius)
{
    _recusare(m, nuntius);
    redde FALSUM;
}
#endif

interior b32
_scripturae_recusatae (
             Machinula* m,
    constans character* nuntius)
{
    si (m->recusationes & MACHINULA_RECUSARE_SCRIPTURAS)
    {
        _recusare(m, nuntius);
        redde VERUM;
    }
    redde FALSUM;
}

interior InventioAperta*
_inventionem_invenire (
    constans Machinula* m,
                   i64  ansa)
{
    InventioAperta* v;

    si (ansa == ZEPHYRUM)
    {
        redde NIHIL;
    }
    per (v = m->inventiones; v != NIHIL; v = v->proximum)
    {
        si (   v->hospes                      != NIHIL
            && (i64)(memoriae_index)v->hospes == ansa)
        {
            redde v;
        }
    }
    redde NIHIL;
}

/* GetLastError: valor SERVATUS (non hospitis praesens). Sessio: licet */
interior b32
_aed_error_ultimus (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)a;
    (vacuum)n;
    *fr = m->error_ultimus & (i64)0xFFFFFFFF;
    redde VERUM;
}

/* Sleep(millisecunda). Sessio: licet */
interior b32
_aed_dormire_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    *fr = ZEPHYRUM;
#ifdef _WIN32
    (vacuum)m;
    Sleep((DWORD)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_I32));
    redde VERUM;
#else
    (vacuum)a;
    redde _hospes_alienus(m, "Sleep in hoc hospite abest");
#endif
}

/* _mkdir(via): argumentum UNUM (mkdir POSIX duo legit) */
interior b32
_aed_mkdir_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    i64 argumenta[II];

    (vacuum)n;
    argumenta[ZEPHYRUM]  = a[ZEPHYRUM];
    argumenta[I]         = (i64)0x1FF;
    redde _aed_mkdir(m, argumenta, II, fr);
}

/* _lseek(fossa, offset, origo): 'long' Windows XXXII bitorum est */
interior b32
_aed_lseek_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m, "_lseek in sessione recusatum"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    errno = ZEPHYRUM;
    *fr = (i64)(s64)_lseek(
        (integer)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32),
        (longus)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32),
        (integer)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    _error_retro(m);
    _errno_retro(m);
    redde VERUM;
#else
    (vacuum)a;
    (vacuum)fr;
    redde _hospes_alienus(m, "_lseek in hoc hospite abest");
#endif
}

/* _commit(fossa): ut fsync. Sessio: recusatur (scriptura) */
interior b32
_aed_commit_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (   _descriptores_recusati(m, "_commit in sessione recusatum")
        || _scripturae_recusatae(m, "_commit in sessione recusatum"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    errno = ZEPHYRUM;
    *fr = (i64)(s64)_commit(
        (integer)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32));
    _error_retro(m);
    _errno_retro(m);
    redde VERUM;
#else
    (vacuum)a;
    (vacuum)fr;
    redde _hospes_alienus(m, "_commit in hoc hospite abest");
#endif
}

/* _locking(fossa, modus, octeti). Sessio: recusatur (scriptura) */
interior b32
_aed_locking_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (   _descriptores_recusati(m, "_locking in sessione recusatum")
        || _scripturae_recusatae(m, "_locking in sessione recusatum"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    errno = ZEPHYRUM;
    *fr = (i64)(s64)_locking(
        (integer)(s64)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_S32),
        (integer)(s64)_canonicum(a[I], MEDULLA_TYPUS_S32),
        (longus)(s64)_canonicum(a[II], MEDULLA_TYPUS_S32));
    _error_retro(m);
    _errno_retro(m);
    redde VERUM;
#else
    (vacuum)a;
    (vacuum)fr;
    redde _hospes_alienus(m, "_locking in hoc hospite abest");
#endif
}

#ifdef _WIN32
/* exemplar 'via/STELLA' aut 'via\STELLA': directorium enumeratum
 * notatur (ut opendir); exemplar aliud ut scriptum est */
interior vacuum
_inventionem_notare (
    constans character* exemplar,
                   b32  inventum)
{
         character alveus[1024];
    memoriae_index longitudo = strlen(exemplar);
    memoriae_index finis     = longitudo;

    dum (   finis > ZEPHYRUM
         && exemplar[finis - I] != '/'
         && exemplar[finis - I] != '\\')
    {
        finis--;
    }
    si (finis > I && finis <= magnitudo(alveus))
    {
        memcpy(alveus, exemplar, finis - I);
        alveus[finis - I] = '\0';
        lectiones_notare(inventum ? LECTIO_ENUMERAVIT : LECTIO_ABSENS,
            alveus);
        redde;
    }
    lectiones_notare(inventum ? LECTIO_ENUMERAVIT : LECTIO_ABSENS,
        exemplar);
}
#endif

/* FindFirstFileA(exemplar, inventum). Sessio: licet (lectio) */
interior b32
_aed_invenire_primum (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_memoriam_probare(m, a[I], FORMA_INVENTI_WINDOWS))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    {
        constans character* exemplar =
            (constans character*)(memoriae_index)a[ZEPHYRUM];
            InventioAperta* v;
                    HANDLE  hospes;

        hospes = FindFirstFileA(exemplar,
            (WIN32_FIND_DATAA*)(memoriae_index)a[I]);
        _error_retro(m);
        si (hospes == INVALID_HANDLE_VALUE)
        {
            _inventionem_notare(exemplar, FALSUM);
            *fr = ~(i64)ZEPHYRUM;
            redde VERUM;
        }
        _inventionem_notare(exemplar, VERUM);
        per (v = m->inventiones; v != NIHIL && v->hospes != NIHIL;
            v = v->proximum)
        {
        }
        si (v == NIHIL)
        {
            v = piscina_allocare(m->piscina, magnitudo(*v));
            si (v != NIHIL)
            {
                v->proximum     = m->inventiones;
                m->inventiones  = v;
            }
        }
        si (v == NIHIL)
        {
            FindClose(hospes);
            _vitium(m, "FindFirstFileA: memoria exhausta");
            redde FALSUM;
        }
        v->hospes  = (vacuum*)hospes;
        *fr        = (i64)(memoriae_index)hospes;
        redde VERUM;
    }
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "FindFirstFileA in hoc hospite abest");
#endif
}

/* FindNextFileA(ansa, inventum). Sessio: licet */
interior b32
_aed_invenire_proximum (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    InventioAperta* v;

    (vacuum)n;
    si (!_memoriam_probare(m, a[I], FORMA_INVENTI_WINDOWS))
    {
        redde FALSUM;
    }
    v = _inventionem_invenire(m, a[ZEPHYRUM]);
    si (v == NIHIL)
    {
        _vitium(m, "FindNextFileA: ansa insana");
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)FindNextFileA((HANDLE)v->hospes,
        (WIN32_FIND_DATAA*)(memoriae_index)a[I]);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "FindNextFileA in hoc hospite abest");
#endif
}

/* FindClose(ansa). Sessio: licet */
interior b32
_aed_inventionem_claudere (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    InventioAperta* v = _inventionem_invenire(m, a[ZEPHYRUM]);

    (vacuum)n;
    si (v == NIHIL)
    {
        _vitium(m, "FindClose: ansa insana");
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)FindClose((HANDLE)v->hospes);
    _error_retro(m);
    v->hospes = NIHIL;
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "FindClose in hoc hospite abest");
#endif
}

/* GetFileAttributesA(via). Sessio: licet; X si exstat, A si non */
interior b32
_aed_attributa_legere (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    {
        constans character* via =
            (constans character*)(memoriae_index)a[ZEPHYRUM];
                     DWORD  attributa;

        attributa = GetFileAttributesA(via);
        _error_retro(m);
        lectiones_notare((attributa != INVALID_FILE_ATTRIBUTES)
            ? LECTIO_EXSTAT : LECTIO_ABSENS, via);
        *fr = (i64)attributa;
        redde VERUM;
    }
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "GetFileAttributesA in hoc hospite abest");
#endif
}

/* GetFileAttributesExA(via, gradus, sedes): gradus
 * GetFileExInfoStandard (0) solus - sedes eius
 * WIN32_FILE_ATTRIBUTE_DATA est. Sessio: licet */
interior b32
_aed_attributa_plena (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_memoriam_probare(m, a[II], FORMA_ATTRIBUTORUM_WINDOWS))
    {
        redde FALSUM;
    }
    si (_canonicum(a[I], MEDULLA_TYPUS_S32) != ZEPHYRUM)
    {
        _vitium(m, "GetFileAttributesExA: gradus ignotus");
        redde FALSUM;
    }
#ifdef _WIN32
    {
        constans character* via =
            (constans character*)(memoriae_index)a[ZEPHYRUM];
                      BOOL  bene;

        bene = GetFileAttributesExA(via, GetFileExInfoStandard,
            (vacuum*)(memoriae_index)a[II]);
        _error_retro(m);
        lectiones_notare(bene ? LECTIO_EXSTAT : LECTIO_ABSENS, via);
        *fr = (i64)(s64)bene;
        redde VERUM;
    }
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "GetFileAttributesExA in hoc hospite abest");
#endif
}

/* GetFullPathNameA(via, capacitas, alveus, pars_fili): alveus contra
 * capacitatem DICTAM probatur; pars_fili NIHIL licet. Sessio: licet */
interior b32
_aed_viam_plenam (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    memoriae_index capacitas = (memoriae_index)_canonicum(a[I],
        MEDULLA_TYPUS_I32);

    (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_octetos_probare(m, a[II], capacitas)
        || (   a[III] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[III], magnitudo(vacuum*))))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)GetFullPathNameA(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (DWORD)capacitas,
        (character*)(memoriae_index)a[II],
        (character**)(memoriae_index)a[III]);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "GetFullPathNameA in hoc hospite abest");
#endif
}

/* DeleteFileA(via). Sessio: recusatur */
interior b32
_aed_delere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_scripturae_recusatae(m, "DeleteFileA in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    *fr = (i64)(s64)DeleteFileA(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "DeleteFileA in hoc hospite abest");
#endif
}

/* MoveFileExA(vetus, nova, vexilla). Sessio: recusatur */
interior b32
_aed_movere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_scripturae_recusatae(m, "MoveFileExA in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I]))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[I]);
    *fr = (i64)(s64)MoveFileExA(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I],
        (DWORD)_canonicum(a[II], MEDULLA_TYPUS_I32));
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "MoveFileExA in hoc hospite abest");
#endif
}

/* RemoveDirectoryA(via). Sessio: recusatur */
interior b32
_aed_directorium_delere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_scripturae_recusatae(m,
        "RemoveDirectoryA in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    *fr = (i64)(s64)RemoveDirectoryA(
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "RemoveDirectoryA in hoc hospite abest");
#endif
}

/* SetFileAttributesA(via, attributa). Sessio: recusatur */
interior b32
_aed_attributa_ponere (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_scripturae_recusatae(m,
        "SetFileAttributesA in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (!_catenam_probare(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    *fr = (i64)(s64)SetFileAttributesA(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (DWORD)_canonicum(a[I], MEDULLA_TYPUS_I32));
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "SetFileAttributesA in hoc hospite abest");
#endif
}


/* ==================================================
 * WINDOWS: CREDO SINE CUSTODE (M6 2b.4)
 *
 * Sex vocationes quas credo sub CREDO_ISOLATIO=intra attingit
 * (horologium, areae, ambitus TMPDIR, mensor memoriae). Vocationes
 * custodis ipsius: processus infra (M6 2b.6); memoria communis
 * (CreateFileMappingA...) decipula MANET.
 * ================================================== */

/* GetSystemTimeAsFileTime(tempus). Sessio: recusatur (tempus) */
interior b32
_aed_tempus_systematis_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m, "GetSystemTimeAsFileTime in sessione recusatum");
        redde FALSUM;
    }
    si (!_memoriam_probare(m, a[ZEPHYRUM], FORMA_TEMPORIS_WINDOWS))
    {
        redde FALSUM;
    }
    *fr = ZEPHYRUM;
#ifdef _WIN32
    GetSystemTimeAsFileTime((FILETIME*)(memoriae_index)a[ZEPHYRUM]);
    redde VERUM;
#else
    redde _hospes_alienus(m,
        "GetSystemTimeAsFileTime in hoc hospite abest");
#endif
}

/* QueryPerformanceCounter(numerus). Sessio: recusatur (tempus) */
interior b32
_aed_pulsus_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m,
            "QueryPerformanceCounter in sessione recusatum");
        redde FALSUM;
    }
    si (!_memoriam_probare(m, a[ZEPHYRUM], (s32)magnitudo(s64)))
    {
        redde FALSUM;
    }
    *fr = ZEPHYRUM;
#ifdef _WIN32
    *fr = (i64)QueryPerformanceCounter(
        (LARGE_INTEGER*)(memoriae_index)a[ZEPHYRUM]);
    redde VERUM;
#else
    redde _hospes_alienus(m,
        "QueryPerformanceCounter in hoc hospite abest");
#endif
}

/* QueryPerformanceFrequency(numerus). Sessio: recusatur (tempus) */
interior b32
_aed_frequentia_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m,
            "QueryPerformanceFrequency in sessione recusatum");
        redde FALSUM;
    }
    si (!_memoriam_probare(m, a[ZEPHYRUM], (s32)magnitudo(s64)))
    {
        redde FALSUM;
    }
    *fr = ZEPHYRUM;
#ifdef _WIN32
    *fr = (i64)QueryPerformanceFrequency(
        (LARGE_INTEGER*)(memoriae_index)a[ZEPHYRUM]);
    redde VERUM;
#else
    redde _hospes_alienus(m,
        "QueryPerformanceFrequency in hoc hospite abest");
#endif
}

/* GetCurrentProcessId(). Sessio: recusatur ut getpid */
interior b32
_aed_processus_identitas_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)a;
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, "GetCurrentProcessId in sessione recusatum");
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)GetCurrentProcessId();
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "GetCurrentProcessId in hoc hospite abest");
#endif
}

/* GetCurrentProcess(): pseudo-ansa (-1 ut monstrator), numquam
 * clauditur. Sessio: licet */
interior b32
_aed_processus_praesens_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)a;
    (vacuum)n;
#ifdef _WIN32
    (vacuum)m;
    *fr = (i64)(memoriae_index)GetCurrentProcess();
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "GetCurrentProcess in hoc hospite abest");
#endif
}

/* CreateDirectoryA(via, securitas): securitas NIHIL licet. Sessio:
 * recusatur */
interior b32
_aed_directorium_creare_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_scripturae_recusatae(m,
        "CreateDirectoryA in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || (   a[I] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[I], FORMA_SECURITATIS_WINDOWS)))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    lectiones_notare(LECTIO_SCRIPSIT,
        (constans character*)(memoriae_index)a[ZEPHYRUM]);
    *fr = (i64)(s64)CreateDirectoryA(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (SECURITY_ATTRIBUTES*)(memoriae_index)a[I]);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "CreateDirectoryA in hoc hospite abest");
#endif
}

/* _putenv_s(titulus, valor): ambitus processus (ut setenv). Sessio:
 * recusatur */
interior b32
_aed_ambitum_ponere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_scripturae_recusatae(m, "_putenv_s in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I]))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    errno = ZEPHYRUM;
    *fr = (i64)(s64)_putenv_s(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    _errno_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "_putenv_s in hoc hospite abest");
#endif
}


/* ==================================================
 * WINDOWS: PROCESSUS ALII (M6 2b.6, grex II)
 *
 * Quod lib/processus_windows.c et lib/memoria_processus_windows.c
 * vocant. Ordo in quaque linea: sessio, monstratores, ansae, vocatio
 * hospitis, _error_retro.
 *
 * ANSAE: programma ansam hospitis VERAM tenet, sed machinula solum
 * ansas accipit quas ipsa dedit (catena 'ansae_windows'): ansa ficta
 * ansam interpretis ipsius claudere aut processum alienum occidere
 * posset. Machinula finiens relictas claudit; opus cum
 * KILL_ON_JOB_CLOSE arborem suam tum occidit. INDEX attributorum in
 * memoria programmatis stat et forma eius hospitis est: inscriptio
 * eius notatur (catena 'indices_windows').
 * ================================================== */

#define FORMA_INITII_WINDOWS         104  /* STARTUPINFOA */
#define FORMA_INITII_PLENI_WINDOWS   112  /* STARTUPINFOEXA */
#define FORMA_NOTITIAE_WINDOWS        24  /* PROCESS_INFORMATION */
#define INITIUM_VEXILLA_OFFSET        60  /* dwFlags */
#define INITIUM_ANSAE_OFFSET          80  /* hStdInput, Output, Error */
#define INITIUM_INDEX_OFFSET         104  /* lpAttributeList */
#define VEXILLUM_ANSARUM_WINDOWS     0x00000100  /* STARTF_USESTD.. */
#define VEXILLUM_PLENUM_WINDOWS      0x00080000  /* EXTENDED_START.. */
#define VEXILLUM_UNICODE_WINDOWS     0x00000400  /* CREATE_UNICODE.. */
#define ATTRIBUTUM_ANSARUM_WINDOWS   0x00020002  /* HANDLE_LIST */

#ifdef _WIN32
nomen character _forma_initii_certa[
    (   magnitudo(STARTUPINFOA) == FORMA_INITII_WINDOWS
     && magnitudo(STARTUPINFOEXA) == FORMA_INITII_PLENI_WINDOWS
     && offsetof(STARTUPINFOA, dwFlags) == INITIUM_VEXILLA_OFFSET
     && offsetof(STARTUPINFOA, hStdInput) == INITIUM_ANSAE_OFFSET
     && offsetof(STARTUPINFOEXA, lpAttributeList)
        == INITIUM_INDEX_OFFSET) ? I : -I];
nomen character _forma_notitiae_certa[
    (magnitudo(PROCESS_INFORMATION) == FORMA_NOTITIAE_WINDOWS)
        ? I : -I];
nomen character _vexilla_processus_certa[
    (   STARTF_USESTDHANDLES == VEXILLUM_ANSARUM_WINDOWS
     && EXTENDED_STARTUPINFO_PRESENT == VEXILLUM_PLENUM_WINDOWS
     && CREATE_UNICODE_ENVIRONMENT == VEXILLUM_UNICODE_WINDOWS
     && PROC_THREAD_ATTRIBUTE_HANDLE_LIST
        == ATTRIBUTUM_ANSARUM_WINDOWS) ? I : -I];
#endif

interior b32
_processus_recusati (
             Machinula* m,
    constans character* nuntius)
{
    si (m->recusationes & MACHINULA_RECUSARE_PROCESSUS)
    {
        _recusare(m, nuntius);
        redde VERUM;
    }
    redde FALSUM;
}

/* octeti quos numerus 'DWORD' nominat; zephyrus = monstrator tamen
 * sanus esse debet */
interior b32
_magnitudinem_probare (
    Machinula* m,
          i64  inscriptio,
          i64  numerus)
{
    memoriae_index mensura = (memoriae_index)_canonicum(numerus,
        MEDULLA_TYPUS_I32);

    redde _octetos_probare(m, inscriptio,
        (mensura > ZEPHYRUM) ? mensura : (memoriae_index)I);
}

/* argumentum quod machinula non fert: NIHIL esse debet */
interior b32
_nihil_probare (
             Machinula* m,
                   i64  argumentum,
    constans character* nuntius)
{
    si (argumentum != (i64)ZEPHYRUM)
    {
        _vitium(m, nuntius);
        redde FALSUM;
    }
    redde VERUM;
}

interior NodusWindows*
_nodum_windows_invenire (
    NodusWindows* catena,
             i64  valor)
{
    NodusWindows* v;

    si (valor == (i64)ZEPHYRUM)
    {
        redde NIHIL;
    }
    per (v = catena; v != NIHIL; v = v->proximum)
    {
        si (v->valor == valor)
        {
            redde v;
        }
    }
    redde NIHIL;
}

interior b32
_ansam_probare (
             Machinula* m,
                   i64  ansa,
    constans character* nuntius)
{
    si (_nodum_windows_invenire(m->ansae_windows, ansa) == NIHIL)
    {
        _vitium(m, nuntius);
        redde FALSUM;
    }
    redde VERUM;
}

interior b32
_indicem_probare (
             Machinula* m,
                   i64  index,
    constans character* nuntius)
{
    si (_nodum_windows_invenire(m->indices_windows, index) == NIHIL)
    {
        _vitium(m, nuntius);
        redde FALSUM;
    }
    redde VERUM;
}

/* valor UpdateProcThreadAttribute: index ansarum, quaeque sana */
interior b32
_ansas_indicis_probare (
    Machinula* m,
          i64  attributum,
          i64  valor,
          i64  mensura)
{
    i64 k;

    si (   attributum != (i64)ATTRIBUTUM_ANSARUM_WINDOWS
        || mensura == (i64)ZEPHYRUM
        || mensura % (i64)magnitudo(i64) != (i64)ZEPHYRUM)
    {
        _vitium(m, "UpdateProcThreadAttribute: attributum non fertur");
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < mensura / (i64)magnitudo(i64); k++)
    {
        si (!_ansam_probare(m,
            ((constans i64*)(memoriae_index)valor)[k],
            "UpdateProcThreadAttribute: ansa insana"))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* ambitus infantis: catenae contiguae, catena vacua finit ("N=V\0\0");
 * NIHIL = ambitus interpretis */
interior b32
_ambitum_windows_probare (
    Machinula* m,
          i64  ambitus,
          i64  vexilla)
{
    i64 cursor = ambitus;

    si (ambitus == (i64)ZEPHYRUM)
    {
        redde VERUM;
    }
    si (vexilla & (i64)VEXILLUM_UNICODE_WINDOWS)
    {
        _vitium(m, "CreateProcessA: ambitus Unicode non fertur");
        redde FALSUM;
    }
    dum (VERUM)
    {
        memoriae_index longitudo;

        si (!_catenam_probare(m, cursor))
        {
            redde FALSUM;
        }
        longitudo = strlen((constans character*)(memoriae_index)cursor);
        si (longitudo == ZEPHYRUM)
        {
            redde VERUM;
        }
        cursor += (i64)longitudo + (i64)I;
    }
}

interior b32
_initium_windows_probare (
    Machinula* m,
          i64  initium,
          i64  vexilla)
{
    constans character* octeti =
        (constans character*)(memoriae_index)initium;
    insignatus integer notae;
                   i64 ansae[III];
                   i64 index;
                   s32 k;

    memcpy(&notae, octeti + INITIUM_VEXILLA_OFFSET, magnitudo(notae));
    si (notae & (insignatus integer)VEXILLUM_ANSARUM_WINDOWS)
    {
        memcpy(ansae, octeti + INITIUM_ANSAE_OFFSET, magnitudo(ansae));
        per (k = ZEPHYRUM; k < III; k++)
        {
            si (   ansae[k] != (i64)ZEPHYRUM
                && !_ansam_probare(m, ansae[k],
                    "CreateProcessA: ansa fluminis insana"))
            {
                redde FALSUM;
            }
        }
    }
    si (!(vexilla & (i64)VEXILLUM_PLENUM_WINDOWS))
    {
        redde VERUM;
    }
    si (!_memoriam_probare(m, initium, FORMA_INITII_PLENI_WINDOWS))
    {
        redde FALSUM;
    }
    memcpy(&index, octeti + INITIUM_INDEX_OFFSET, magnitudo(index));
    redde (b32)(   index == (i64)ZEPHYRUM
                || _indicem_probare(m, index,
                    "CreateProcessA: index attributorum insanus"));
}

#ifdef _WIN32
interior b32
_nodum_windows_addere (
             Machinula*  m,
          NodusWindows** catena,
                   i64   valor)
{
    NodusWindows* v;

    per (v = *catena; v != NIHIL && v->valor != (i64)ZEPHYRUM;
        v = v->proximum)
    {
    }
    si (v == NIHIL)
    {
        v = piscina_allocare(m->piscina, magnitudo(*v));
        si (v == NIHIL)
        {
            redde FALSUM;
        }
        v->proximum  = *catena;
        *catena      = v;
    }
    v->valor = valor;
    redde VERUM;
}

/* ansam hospitis novam notare; si memoria deficit, ansa clauditur */
interior b32
_ansam_addere (
             Machinula* m,
                HANDLE  ansa,
    constans character* titulus)
{
    character nuntius[LXXX];

    si (_nodum_windows_addere(m, &m->ansae_windows,
        (i64)(memoriae_index)ansa))
    {
        redde VERUM;
    }
    CloseHandle(ansa);
    sprintf(nuntius, "%.40s: memoria exhausta", titulus);
    _vitium(m, nuntius);
    redde FALSUM;
}

interior vacuum
_ansam_delere (
    Machinula* m,
          i64  ansa)
{
    NodusWindows* v = _nodum_windows_invenire(m->ansae_windows, ansa);

    si (v != NIHIL)
    {
        v->valor = ZEPHYRUM;
    }
}

interior b32
_indicem_addere (
    Machinula* m,
          i64  index)
{
    si (   _nodum_windows_invenire(m->indices_windows, index) != NIHIL
        || _nodum_windows_addere(m, &m->indices_windows, index))
    {
        redde VERUM;
    }
    _vitium(m,
        "InitializeProcThreadAttributeList: memoria exhausta");
    redde FALSUM;
}

interior vacuum
_indicem_delere (
    Machinula* m,
          i64  index)
{
    NodusWindows* v = _nodum_windows_invenire(m->indices_windows,
        index);

    si (v != NIHIL)
    {
        v->valor = ZEPHYRUM;
    }
}
#endif

/* QueryUnbiasedInterruptTime(tempus). Sessio: recusatur (tempus) */
interior b32
_aed_tempus_vigilans_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m,
            "QueryUnbiasedInterruptTime in sessione recusatum");
        redde FALSUM;
    }
    si (!_memoriam_probare(m, a[ZEPHYRUM], (s32)magnitudo(i64)))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)QueryUnbiasedInterruptTime(
        (ULONGLONG*)(memoriae_index)a[ZEPHYRUM]);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "QueryUnbiasedInterruptTime in hoc hospite abest");
#endif
}

/* BCryptGenRandom(algorithmus, alveus, mensura, vexilla): generator
 * systematis solus (algorithmus NIHIL); ansa algorithmi aperiri non
 * potest, ergo quaevis alia insana est. bcrypt.lib hic petitur, ut in
 * lib/fortuita.c. Sessio: recusatur (fructus iterari nequit) */
#ifdef _WIN32
#pragma comment(lib, "bcrypt")
#endif
interior b32
_aed_fortuita_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (m->recusationes & MACHINULA_RECUSARE_TEMPUS)
    {
        _recusare(m, "BCryptGenRandom in sessione recusatum");
        redde FALSUM;
    }
    si (a[ZEPHYRUM] != ZEPHYRUM)
    {
        _vitium(m, "BCryptGenRandom: ansa insana");
        redde FALSUM;
    }
    si (!_magnitudinem_probare(m, a[I], a[II]))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)BCryptGenRandom(NIHIL,
        (PUCHAR)(memoriae_index)a[I],
        (ULONG)_canonicum(a[II], MEDULLA_TYPUS_I32),
        (ULONG)_canonicum(a[III], MEDULLA_TYPUS_I32));
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m, "BCryptGenRandom in hoc hospite abest");
#endif
}

/* GetSystemDirectoryA(alveus, capacitas). Sessio: licet */
interior b32
_aed_directorium_systematis (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (!_magnitudinem_probare(m, a[ZEPHYRUM], a[I]))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)GetSystemDirectoryA(
        (character*)(memoriae_index)a[ZEPHYRUM],
        (UINT)_canonicum(a[I], MEDULLA_TYPUS_I32));
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "GetSystemDirectoryA in hoc hospite abest");
#endif
}

/* _stricmp(a, b): litteras magnas et parvas aequat. Sessio: licet */
interior b32
_aed_stricmp_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || !_catenam_probare(m, a[I]))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    (vacuum)m;
    *fr = (i64)(s64)_stricmp(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (constans character*)(memoriae_index)a[I]);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "_stricmp in hoc hospite abest");
#endif
}

/* CloseHandle(ansa): ansa ex catena exit. Sessio: recusatur */
interior b32
_aed_ansam_claudere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m,
        "CloseHandle in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (!_ansam_probare(m, a[ZEPHYRUM],
            "CloseHandle: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)CloseHandle(
        (HANDLE)(memoriae_index)a[ZEPHYRUM]);
    _error_retro(m);
    _ansam_delere(m, a[ZEPHYRUM]);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "CloseHandle in hoc hospite abest");
#endif
}

/* CreatePipe(legere, scribere, securitas, mensura). Sessio:
 * recusatur */
interior b32
_aed_fistula_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m,
        "CreatePipe in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_memoriam_probare(m, a[ZEPHYRUM], magnitudo(i64))
        || !_memoriam_probare(m, a[I], magnitudo(i64))
        || (   a[II] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[II],
                FORMA_SECURITATIS_WINDOWS)))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    {
        HANDLE legere    = NIHIL;
        HANDLE scribere  = NIHIL;

        *fr = (i64)(s64)CreatePipe(&legere, &scribere,
            (SECURITY_ATTRIBUTES*)(memoriae_index)a[II],
            (DWORD)_canonicum(a[III], MEDULLA_TYPUS_I32));
        _error_retro(m);
        si (*fr != (i64)ZEPHYRUM)
        {
            si (   !_ansam_addere(m, legere, "CreatePipe")
                || !_ansam_addere(m, scribere, "CreatePipe"))
            {
                redde FALSUM;
            }
            *(HANDLE*)(memoriae_index)a[ZEPHYRUM]  = legere;
            *(HANDLE*)(memoriae_index)a[I]         = scribere;
        }
    }
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "CreatePipe in hoc hospite abest");
#endif
}

/* CreateFileA(via, accessus, communio, securitas, ratio, attributa,
 * exemplar): exemplar NIHIL solum. Sessio: recusatur (ut open) */
interior b32
_aed_plagulam_creare_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m,
        "CreateFileA in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_catenam_probare(m, a[ZEPHYRUM])
        || (   a[III] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[III],
                FORMA_SECURITATIS_WINDOWS))
        || !_nihil_probare(m, a[VI],
            "CreateFileA: exemplar non fertur"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    {
        constans character* via =
            (constans character*)(memoriae_index)a[ZEPHYRUM];
        DWORD  accessus  = (DWORD)_canonicum(a[I], MEDULLA_TYPUS_I32);
        DWORD  ratio     = (DWORD)_canonicum(a[IV], MEDULLA_TYPUS_I32);
        HANDLE hospes;

        hospes = CreateFileA(via, accessus,
            (DWORD)_canonicum(a[II], MEDULLA_TYPUS_I32),
            (SECURITY_ATTRIBUTES*)(memoriae_index)a[III], ratio,
            (DWORD)_canonicum(a[V], MEDULLA_TYPUS_I32), NIHIL);
        _error_retro(m);
        lectiones_notare(
            ((accessus & ~(DWORD)GENERIC_READ) != 0
                || ratio != OPEN_EXISTING)
                ? LECTIO_SCRIPSIT
                : (hospes != INVALID_HANDLE_VALUE
                    ? LECTIO_LEGIT : LECTIO_ABSENS),
            via);
        si (hospes == INVALID_HANDLE_VALUE)
        {
            *fr = ~(i64)ZEPHYRUM;
            redde VERUM;
        }
        si (!_ansam_addere(m, hospes, "CreateFileA"))
        {
            redde FALSUM;
        }
        *fr = (i64)(memoriae_index)hospes;
    }
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "CreateFileA in hoc hospite abest");
#endif
}

/* ReadFile(ansa, alveus, mensura, lecta, superpositio): lectio
 * obstans sola (superpositio NIHIL). Sessio: recusatur */
interior b32
_aed_legere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m,
        "ReadFile in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_magnitudinem_probare(m, a[I], a[II])
        || !_memoriam_probare(m, a[III], magnitudo(s32))
        || !_nihil_probare(m, a[IV], "ReadFile: OVERLAPPED non fertur")
        || !_ansam_probare(m, a[ZEPHYRUM],
            "ReadFile: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)ReadFile(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (vacuum*)(memoriae_index)a[I],
        (DWORD)_canonicum(a[II], MEDULLA_TYPUS_I32),
        (DWORD*)(memoriae_index)a[III],
        NIHIL);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "ReadFile in hoc hospite abest");
#endif
}

/* PeekNamedPipe: monstrator quisque NIHIL licet. Sessio: recusatur */
interior b32
_aed_fistulam_inspicere (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m,
        "PeekNamedPipe in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   (   a[I] != (i64)ZEPHYRUM
            && !_magnitudinem_probare(m, a[I], a[II]))
        || (   a[III] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[III],
                magnitudo(s32)))
        || (   a[IV] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[IV],
                magnitudo(s32)))
        || (   a[V] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[V],
                magnitudo(s32)))
        || !_ansam_probare(m, a[ZEPHYRUM],
            "PeekNamedPipe: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)PeekNamedPipe(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (vacuum*)(memoriae_index)a[I],
        (DWORD)_canonicum(a[II], MEDULLA_TYPUS_I32),
        (DWORD*)(memoriae_index)a[III],
        (DWORD*)(memoriae_index)a[IV],
        (DWORD*)(memoriae_index)a[V]);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "PeekNamedPipe in hoc hospite abest");
#endif
}

/* SetHandleInformation(ansa, larva, vexilla). Sessio: recusatur */
interior b32
_aed_ansam_notare_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_descriptores_recusati(m,
        "SetHandleInformation in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (!_ansam_probare(m, a[ZEPHYRUM],
            "SetHandleInformation: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)SetHandleInformation(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (DWORD)_canonicum(a[I], MEDULLA_TYPUS_I32),
        (DWORD)_canonicum(a[II], MEDULLA_TYPUS_I32));
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "SetHandleInformation in hoc hospite abest");
#endif
}

/* WaitForSingleObject(ansa, millisecunda): INFINITE quoque hospiti
 * traditur (terminus cursus a parente est). Sessio: recusatur */
interior b32
_aed_exspectare_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "WaitForSingleObject in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (!_ansam_probare(m, a[ZEPHYRUM],
            "WaitForSingleObject: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)WaitForSingleObject(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (DWORD)_canonicum(a[I], MEDULLA_TYPUS_I32));
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "WaitForSingleObject in hoc hospite abest");
#endif
}

/* GetExitCodeProcess(processus, codex). Sessio: recusatur */
interior b32
_aed_codex_processus_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "GetExitCodeProcess in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_memoriam_probare(m, a[I], magnitudo(s32))
        || !_ansam_probare(m, a[ZEPHYRUM],
            "GetExitCodeProcess: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)GetExitCodeProcess(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (DWORD*)(memoriae_index)a[I]);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "GetExitCodeProcess in hoc hospite abest");
#endif
}

/* GetProcessTimes(processus, quattuor FILETIME). Sessio: recusatur */
interior b32
_aed_tempora_processus_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "GetProcessTimes in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_memoriam_probare(m, a[I], FORMA_TEMPORIS_WINDOWS)
        || !_memoriam_probare(m, a[II], FORMA_TEMPORIS_WINDOWS)
        || !_memoriam_probare(m, a[III], FORMA_TEMPORIS_WINDOWS)
        || !_memoriam_probare(m, a[IV], FORMA_TEMPORIS_WINDOWS)
        || !_ansam_probare(m, a[ZEPHYRUM],
            "GetProcessTimes: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)GetProcessTimes(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (FILETIME*)(memoriae_index)a[I],
        (FILETIME*)(memoriae_index)a[II],
        (FILETIME*)(memoriae_index)a[III],
        (FILETIME*)(memoriae_index)a[IV]);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "GetProcessTimes in hoc hospite abest");
#endif
}

/* OpenProcess(accessus, hereditas, identitas): processus quivis, ut
 * kill (interpres non est carcer). Sessio: recusatur */
interior b32
_aed_processum_aperire_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)a;
    (vacuum)n;
    si (_processus_recusati(m,
        "OpenProcess in sessione recusatum"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    {
        HANDLE hospes = OpenProcess(
            (DWORD)_canonicum(a[ZEPHYRUM], MEDULLA_TYPUS_I32),
            (BOOL)_canonicum(a[I], MEDULLA_TYPUS_S32),
            (DWORD)_canonicum(a[II], MEDULLA_TYPUS_I32));

        _error_retro(m);
        si (   hospes != NIHIL
            && !_ansam_addere(m, hospes, "OpenProcess"))
        {
            redde FALSUM;
        }
        *fr = (i64)(memoriae_index)hospes;
    }
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "OpenProcess in hoc hospite abest");
#endif
}

/* TerminateProcess(processus, codex). Sessio: recusatur */
interior b32
_aed_processum_occidere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "TerminateProcess in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (!_ansam_probare(m, a[ZEPHYRUM],
            "TerminateProcess: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)TerminateProcess(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (UINT)_canonicum(a[I], MEDULLA_TYPUS_I32));
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "TerminateProcess in hoc hospite abest");
#endif
}

/* ResumeThread(filum). Sessio: recusatur */
interior b32
_aed_filum_solvere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "ResumeThread in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (!_ansam_probare(m, a[ZEPHYRUM],
            "ResumeThread: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)ResumeThread((HANDLE)(memoriae_index)a[ZEPHYRUM]);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "ResumeThread in hoc hospite abest");
#endif
}

/* CreateJobObjectA(securitas, titulus): ambo NIHIL licent. Sessio:
 * recusatur */
interior b32
_aed_opus_creare_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "CreateJobObjectA in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   (   a[ZEPHYRUM] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[ZEPHYRUM],
                FORMA_SECURITATIS_WINDOWS))
        || (   a[I] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[I],
                I)))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    {
        HANDLE hospes = CreateJobObjectA(
            (SECURITY_ATTRIBUTES*)(memoriae_index)a[ZEPHYRUM],
            (constans character*)(memoriae_index)a[I]);

        _error_retro(m);
        si (   hospes != NIHIL
            && !_ansam_addere(m, hospes, "CreateJobObjectA"))
        {
            redde FALSUM;
        }
        *fr = (i64)(memoriae_index)hospes;
    }
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "CreateJobObjectA in hoc hospite abest");
#endif
}

/* SetInformationJobObject(opus, classis, datum, mensura). Sessio:
 * recusatur */
interior b32
_aed_opus_ponere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "SetInformationJobObject in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_magnitudinem_probare(m, a[II], a[III])
        || !_ansam_probare(m, a[ZEPHYRUM],
            "SetInformationJobObject: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)SetInformationJobObject(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (JOBOBJECTINFOCLASS)_canonicum(a[I], MEDULLA_TYPUS_I32),
        (vacuum*)(memoriae_index)a[II],
        (DWORD)_canonicum(a[III], MEDULLA_TYPUS_I32));
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "SetInformationJobObject in hoc hospite abest");
#endif
}

/* QueryInformationJobObject(opus, classis, datum, mensura, reddita):
 * opus NIHIL (opus interpretis ipsius) ut ansa insana recusatur.
 * Sessio: recusatur */
interior b32
_aed_opus_quaerere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "QueryInformationJobObject in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_magnitudinem_probare(m, a[II], a[III])
        || (   a[IV] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[IV],
                magnitudo(s32)))
        || !_ansam_probare(m, a[ZEPHYRUM],
            "QueryInformationJobObject: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)QueryInformationJobObject(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (JOBOBJECTINFOCLASS)_canonicum(a[I], MEDULLA_TYPUS_I32),
        (vacuum*)(memoriae_index)a[II],
        (DWORD)_canonicum(a[III], MEDULLA_TYPUS_I32),
        (DWORD*)(memoriae_index)a[IV]);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "QueryInformationJobObject in hoc hospite abest");
#endif
}

/* AssignProcessToJobObject(opus, processus). Sessio: recusatur */
interior b32
_aed_operi_addere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "AssignProcessToJobObject in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_ansam_probare(m, a[ZEPHYRUM],
            "AssignProcessToJobObject: ansa insana")
        || !_ansam_probare(m, a[I],
            "AssignProcessToJobObject: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)AssignProcessToJobObject(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (HANDLE)(memoriae_index)a[I]);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "AssignProcessToJobObject in hoc hospite abest");
#endif
}

/* TerminateJobObject(opus, codex). Sessio: recusatur */
interior b32
_aed_opus_occidere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "TerminateJobObject in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (!_ansam_probare(m, a[ZEPHYRUM],
            "TerminateJobObject: ansa insana"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)TerminateJobObject(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (UINT)_canonicum(a[I], MEDULLA_TYPUS_I32));
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "TerminateJobObject in hoc hospite abest");
#endif
}

/* InitializeProcThreadAttributeList(index, numerus, vexilla, mensura):
 * index NIHIL mensuram quaerit. Index positus notatur: solus notatus
 * mutari, deleri, CreateProcessA tradi potest. Sessio: recusatur */
interior b32
_aed_indicem_parare_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "InitializeProcThreadAttributeList in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_memoriam_probare(m, a[III], magnitudo(i64))
        || (   a[ZEPHYRUM] != (i64)ZEPHYRUM
            && (   !_memoriam_probare(m, a[ZEPHYRUM], I)
                || !_octetos_probare(m, a[ZEPHYRUM],
                    *(memoriae_index*)(memoriae_index)a[III]))))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)InitializeProcThreadAttributeList(
        (LPPROC_THREAD_ATTRIBUTE_LIST)(memoriae_index)a[ZEPHYRUM],
        (DWORD)_canonicum(a[I], MEDULLA_TYPUS_I32),
        (DWORD)_canonicum(a[II], MEDULLA_TYPUS_I32),
        (SIZE_T*)(memoriae_index)a[III]);
    _error_retro(m);
    si (   *fr != (i64)ZEPHYRUM && a[ZEPHYRUM] != (i64)ZEPHYRUM
        && !_indicem_addere(m, a[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "InitializeProcThreadAttributeList in hoc hospite abest");
#endif
}

/* UpdateProcThreadAttribute(index, vexilla, attributum, valor, mensura,
 * prior, reddita): attributum HANDLE_LIST solum (ansae in valore
 * probantur); prior et reddita NIHIL. Sessio: recusatur */
interior b32
_aed_indicem_ponere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "UpdateProcThreadAttribute in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_memoriam_probare(m, a[ZEPHYRUM], I)
        || !_octetos_probare(m, a[III],
            (memoriae_index)a[IV])
        || (   a[V] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[V],
                I))
        || (   a[VI] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[VI],
                magnitudo(i64)))
        || !_nihil_probare(m, a[V] | a[VI],
            "UpdateProcThreadAttribute: prior et reddita non feruntur")
        || !_indicem_probare(m, a[ZEPHYRUM],
            "UpdateProcThreadAttribute: index insanus")
        || !_ansas_indicis_probare(m, a[II], a[III], a[IV]))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)UpdateProcThreadAttribute(
        (LPPROC_THREAD_ATTRIBUTE_LIST)(memoriae_index)a[ZEPHYRUM],
        (DWORD)_canonicum(a[I], MEDULLA_TYPUS_I32),
        (DWORD_PTR)a[II],
        (vacuum*)(memoriae_index)a[III],
        (SIZE_T)a[IV],
        NIHIL,
        NIHIL);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "UpdateProcThreadAttribute in hoc hospite abest");
#endif
}

/* DeleteProcThreadAttributeList(index). Sessio: recusatur */
interior b32
_aed_indicem_delere_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "DeleteProcThreadAttributeList in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   !_memoriam_probare(m, a[ZEPHYRUM], I)
        || !_indicem_probare(m, a[ZEPHYRUM],
            "DeleteProcThreadAttributeList: index insanus"))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    DeleteProcThreadAttributeList(
        (LPPROC_THREAD_ATTRIBUTE_LIST)(memoriae_index)a[ZEPHYRUM]);
    _indicem_delere(m, a[ZEPHYRUM]);
    *fr = ZEPHYRUM;
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "DeleteProcThreadAttributeList in hoc hospite abest");
#endif
}

/* CreateProcessA (X argumenta): infans processus hospitis VERUS est, ut
 * fork et system. Forma initii (ansae trium fluminum, index
 * attributorum) ANTE vocationem probatur; ansae duae infantis in
 * catenam veniunt. Sessio: recusatur */
interior b32
_aed_processum_creare_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (_processus_recusati(m,
        "CreateProcessA in sessione recusatum"))
    {
        redde FALSUM;
    }
    si (   (   a[ZEPHYRUM] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[ZEPHYRUM],
                I))
        || (   a[I] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[I],
                I))
        || (   a[II] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[II],
                FORMA_SECURITATIS_WINDOWS))
        || (   a[III] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[III],
                FORMA_SECURITATIS_WINDOWS))
        || (   a[VII] != (i64)ZEPHYRUM
            && !_memoriam_probare(m, a[VII],
                I))
        || !_memoriam_probare(m, a[VIII], FORMA_INITII_WINDOWS)
        || !_memoriam_probare(m, a[IX], FORMA_NOTITIAE_WINDOWS)
        || !_ambitum_windows_probare(m, a[VI], a[V])
        || !_initium_windows_probare(m, a[VIII], a[V]))
    {
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)CreateProcessA(
        (constans character*)(memoriae_index)a[ZEPHYRUM],
        (character*)(memoriae_index)a[I],
        (SECURITY_ATTRIBUTES*)(memoriae_index)a[II],
        (SECURITY_ATTRIBUTES*)(memoriae_index)a[III],
        (BOOL)_canonicum(a[IV], MEDULLA_TYPUS_S32),
        (DWORD)_canonicum(a[V], MEDULLA_TYPUS_I32),
        (vacuum*)(memoriae_index)a[VI],
        (constans character*)(memoriae_index)a[VII],
        (STARTUPINFOA*)(memoriae_index)a[VIII],
        (PROCESS_INFORMATION*)(memoriae_index)a[IX]);
    _error_retro(m);
    si (*fr != (i64)ZEPHYRUM)
    {
        PROCESS_INFORMATION* notitia =
            (PROCESS_INFORMATION*)(memoriae_index)a[IX];

        si (   !_ansam_addere(m, notitia->hProcess, "CreateProcessA")
            || !_ansam_addere(m, notitia->hThread, "CreateProcessA"))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "CreateProcessA in hoc hospite abest");
#endif
}

/* GetProcessMemoryInfo(processus, numeri, mensura): pseudo-ansa
 * processus PRAESENTIS aut ansa quam machinula dedit (OpenProcess);
 * mensura = forma certificata. Sessio: licet */
interior b32
_aed_memoria_processus_windows (
       Machinula* m,
    constans i64* a,
             s32  n,
             i64* fr)
{
    (vacuum)n;
    si (!_memoriam_probare(m, a[I], FORMA_MEMORIAE_WINDOWS))
    {
        redde FALSUM;
    }
    si (   (   a[ZEPHYRUM] != ~(i64)ZEPHYRUM
            && _nodum_windows_invenire(m->ansae_windows,
                a[ZEPHYRUM]) == NIHIL)
        || _canonicum(a[II], MEDULLA_TYPUS_I32)
            != (i64)FORMA_MEMORIAE_WINDOWS)
    {
        _vitium(m, "GetProcessMemoryInfo: ansa aut mensura insana");
        redde FALSUM;
    }
#ifdef _WIN32
    *fr = (i64)(s64)GetProcessMemoryInfo(
        (HANDLE)(memoriae_index)a[ZEPHYRUM],
        (PROCESS_MEMORY_COUNTERS*)(memoriae_index)a[I],
        (DWORD)FORMA_MEMORIAE_WINDOWS);
    _error_retro(m);
    redde VERUM;
#else
    (vacuum)fr;
    redde _hospes_alienus(m,
        "GetProcessMemoryInfo in hoc hospite abest");
#endif
}

/* porta hospitis: functio quam hospes ipse dedit */
interior b32
_aed_porta (
       Machinula* m,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    si (m->porta == NIHIL)
    {
        _vitium(m, "porta hospitis abest");
        redde FALSUM;
    }
    *fructus = ZEPHYRUM;
    redde m->porta(m, m->porta_contextus, argumenta, numerus, fructus);
}

nomen vacuum (*AedificatumPurum)(vacuum);

/* purum != NIHIL: aedificatum PURUM (D11) - pons statum machinulae
 * non tangit (nec ansas, nec regionem, nec cellam errno, nec
 * recusationes sessionis), ergo codex nativus functionem libc ipsam
 * vocare potest. NIHIL: cum statu - per machinula_pons_nativus. */
nomen structura {
    constans character* titulus;
         MachinulaPons  pons;
      AedificatumPurum  purum;
} AedificatumNota;

/* PORTAE titulus nullius programmatis nomen esse potest (spatium):
 * per machinula_portam_ponere sola ligatur */
#define PORTAE_TITULUS  "porta hospitis"

interior constans AedificatumNota AEDIFICATA[] = {
    { PORTAE_TITULUS, _aed_porta, NIHIL },
    { "malloc", _aed_malloc, NIHIL },
    { "free", _aed_free, NIHIL },
    { "realloc", _aed_realloc, NIHIL },
    { "strlen", _aed_strlen,
        (AedificatumPurum)strlen },
    { "strcpy", _aed_strcpy,
        (AedificatumPurum)strcpy },
    { "memcpy", _aed_memcpy,
        (AedificatumPurum)memcpy },
    { "memset", _aed_memset,
        (AedificatumPurum)memset },
    { "memcmp", _aed_memcmp,
        (AedificatumPurum)memcmp },
    { "fabs", _aed_fabs,
        (AedificatumPurum)fabs },
    { "exit", _aed_exit, NIHIL },
    { "printf", _aed_printf, NIHIL },
    { "fprintf", _aed_fprintf, NIHIL },
    { "snprintf", _aed_snprintf, NIHIL },
    { "sprintf", _aed_sprintf, NIHIL },
    { "strcmp", _aed_strcmp,
        (AedificatumPurum)strcmp },
    { "strncmp", _aed_strncmp,
        (AedificatumPurum)strncmp },
    { "strchr", _aed_strchr,
        (AedificatumPurum)strchr },
    { "strstr", _aed_strstr,
        (AedificatumPurum)strstr },
    { "strncpy", _aed_strncpy,
        (AedificatumPurum)strncpy },
    { "memmove", _aed_memmove,
        (AedificatumPurum)memmove },
    { "atoi", _aed_atoi,
        (AedificatumPurum)atoi },
    { "atof", _aed_atof,
        (AedificatumPurum)atof },
    { "abs", _aed_abs,
        (AedificatumPurum)abs },
    { "strtod", _aed_strtod, NIHIL },
    { "strtol", _aed_strtol, NIHIL },
    { "strtoul", _aed_strtoul, NIHIL },
    { "isalpha", _aed_isalpha,
        (AedificatumPurum)isalpha },
    { "isdigit", _aed_isdigit,
        (AedificatumPurum)isdigit },
    { "islower", _aed_islower,
        (AedificatumPurum)islower },
    { "isupper", _aed_isupper,
        (AedificatumPurum)isupper },
    { "isspace", _aed_isspace,
        (AedificatumPurum)isspace },
    { "iscntrl", _aed_iscntrl,
        (AedificatumPurum)iscntrl },
    { "tolower", _aed_tolower,
        (AedificatumPurum)tolower },
    { "toupper", _aed_toupper,
        (AedificatumPurum)toupper },
    { "sin", _aed_sin,
        (AedificatumPurum)sin },
    { "cos", _aed_cos,
        (AedificatumPurum)cos },
    { "sqrt", _aed_sqrt,
        (AedificatumPurum)sqrt },
    { "floor", _aed_floor,
        (AedificatumPurum)floor },
    { "pow", _aed_pow,
        (AedificatumPurum)pow },
    { "fmod", _aed_fmod,
        (AedificatumPurum)fmod },
    { "ldexp", _aed_ldexp,
        (AedificatumPurum)ldexp },
    { "fflush", _aed_fflush, NIHIL },
    { "setbuf", _aed_setbuf, NIHIL },
    { "time", _aed_time, NIHIL },
    /* M2d: plagulae (ansae) + POSIX */
    { "fopen", _aed_fopen, NIHIL },
    { "fclose", _aed_fclose, NIHIL },
    { "fread", _aed_fread, NIHIL },
    { "fwrite", _aed_fwrite, NIHIL },
    { "fseek", _aed_fseek, NIHIL },
    { "ftell", _aed_ftell, NIHIL },
    { "ferror", _aed_ferror, NIHIL },
    { "feof", _aed_feof, NIHIL },
    { "labs", _aed_labs, NIHIL },
    { "rewind", _aed_rewind, NIHIL },
    { "srand", _aed_srand, NIHIL },
    { "rand", _aed_rand, NIHIL },
    { "fgets", _aed_fgets, NIHIL },
    { "fputc", _aed_fputc, NIHIL },
    { "remove", _aed_remove, NIHIL },
    { "rename", _aed_rename, NIHIL },
    { "stat", _aed_stat, NIHIL },
    { "mkdir", _aed_mkdir, NIHIL },
    { "getcwd", _aed_getcwd, NIHIL },
#ifndef _WIN32
    { "gettimeofday", _aed_gettimeofday, NIHIL },
#endif /* !_WIN32 */
    { "localtime", _aed_localtime, NIHIL },
    { "unlink", _aed_unlink, NIHIL },
    { "clock", _aed_clock, NIHIL },
    /* canalis lectionum: lib/lectiones.c legit FABRICA_LECTIONES */
    { "getenv", _aed_getenv, NIHIL },
    { "strerror", _aed_strerror, NIHIL },
    /* M5b I.1: saltus non locales (interpretis solius) */
    { "setjmp", _aed_setjmp, NIHIL },
    { "longjmp", _aed_longjmp, NIHIL },
    /* M5b I.2: directoria, ambitus, identitas */
    { "getpid", _aed_getpid, NIHIL },
#ifndef _WIN32
    { "lstat", _aed_lstat, NIHIL },
    { "opendir", _aed_opendir, NIHIL },
    { "readdir", _aed_readdir, NIHIL },
    { "closedir", _aed_closedir, NIHIL },
#endif /* !_WIN32 */
    { "rmdir", _aed_rmdir, NIHIL },
#ifndef _WIN32
    { "symlink", _aed_symlink, NIHIL },
    { "setenv", _aed_setenv, NIHIL },
    { "unsetenv", _aed_unsetenv, NIHIL },
#endif /* !_WIN32 */
    /* M5b I.3: processus */
#ifndef _WIN32
    { "fork", _aed_fork, NIHIL },
    { "waitpid", _aed_waitpid, NIHIL },
    { "kill", _aed_kill, NIHIL },
    { "nanosleep", _aed_nanosleep, NIHIL },
#endif /* !_WIN32 */
    { "_exit", _aed_exit_statim, NIHIL },
#ifndef _WIN32
    { "WIFEXITED", _aed_wifexited, NIHIL },
    { "WIFSIGNALED", _aed_wifsignaled, NIHIL },
    { "WTERMSIG", _aed_wtermsig, NIHIL },
    { "WEXITSTATUS", _aed_wexitstatus, NIHIL },
#endif /* !_WIN32 */
    /* M5b I.5: pura II, ansae, uncus assert */
    { "memchr", _aed_memchr,
        (AedificatumPurum)memchr },
    { "strcat", _aed_strcat,
        (AedificatumPurum)strcat },
    { "strrchr", _aed_strrchr,
        (AedificatumPurum)strrchr },
    { "exp", _aed_exp,
        (AedificatumPurum)exp },
    { "ceil", _aed_ceil,
        (AedificatumPurum)ceil },
    { "fputs", _aed_fputs, NIHIL },
    { "fgetc", _aed_fgetc, NIHIL },
    /* M5b II.5: descriptores, chmod, system */
    { "open", _aed_open, NIHIL },
    { "close", _aed_close, NIHIL },
    { "read", _aed_read, NIHIL },
    { "write", _aed_write, NIHIL },
#ifndef _WIN32
    { "pipe", _aed_pipe, NIHIL },
#endif /* !_WIN32 */
    { "dup2", _aed_dup2, NIHIL },
#ifndef _WIN32
    { "fcntl", _aed_fcntl, NIHIL },
    { "poll", _aed_poll, NIHIL },
#endif /* !_WIN32 */
    { "chmod", _aed_chmod, NIHIL },
    { "system", _aed_system, NIHIL },
    /* M5b II.6b: revocatio */
    { "qsort", _aed_qsort, NIHIL },
    /* M5b II.6: libc altera */
    { "sscanf", _aed_sscanf, NIHIL },
#ifndef _WIN32
    { "clock_gettime", _aed_clock_gettime, NIHIL },
#endif /* !_WIN32 */
    { "calloc", _aed_calloc, NIHIL },
    { "ungetc", _aed_ungetc, NIHIL },
    { "tmpfile", _aed_tmpfile, NIHIL },
#ifndef _WIN32
    { "fsync", _aed_fsync, NIHIL },
#endif /* !_WIN32 */
    { "strncat", _aed_strncat,
        (AedificatumPurum)strncat },
    { "strpbrk", _aed_strpbrk,
        (AedificatumPurum)strpbrk },
    { "log", _aed_log,
        (AedificatumPurum)log },
    { "log10", _aed_log10,
        (AedificatumPurum)log10 },
    { "atan2", _aed_atan2,
        (AedificatumPurum)atan2 },
    { "acos", _aed_acos,
        (AedificatumPurum)acos },
    /* M6 2b.6 */
    { "asin", _aed_asin,
        (AedificatumPurum)asin },
    { "tan", _aed_tan,
        (AedificatumPurum)tan },
    { "tanh", _aed_tanh,
        (AedificatumPurum)tanh },
    { "strspn", _aed_strspn,
        (AedificatumPurum)strspn },
    { "_systema_assertio_fracta", _aed_assertio_fracta, NIHIL },
    /* M6 2b.3: nomina Windows sola (NOMINA_WINDOWS_SOLA). Septem
     * priora eadem functio hospitis sunt ac nomen sine linea */
    { "_open", _aed_open, NIHIL },
    { "_close", _aed_close, NIHIL },
    { "_write", _aed_write, NIHIL },
    { "_chmod", _aed_chmod, NIHIL },
    { "_mkdir", _aed_mkdir_windows, NIHIL },
    { "_rmdir", _aed_rmdir, NIHIL },
    { "_getcwd", _aed_getcwd, NIHIL },
    { "_lseek", _aed_lseek_windows, NIHIL },
    { "_commit", _aed_commit_windows, NIHIL },
    { "_locking", _aed_locking_windows, NIHIL },
    { "GetLastError", _aed_error_ultimus, NIHIL },
    { "Sleep", _aed_dormire_windows, NIHIL },
    { "FindFirstFileA", _aed_invenire_primum, NIHIL },
    { "FindNextFileA", _aed_invenire_proximum, NIHIL },
    { "FindClose", _aed_inventionem_claudere, NIHIL },
    { "GetFileAttributesA", _aed_attributa_legere, NIHIL },
    { "GetFileAttributesExA", _aed_attributa_plena, NIHIL },
    { "GetFullPathNameA", _aed_viam_plenam, NIHIL },
    { "DeleteFileA", _aed_delere_windows, NIHIL },
    { "MoveFileExA", _aed_movere_windows, NIHIL },
    { "RemoveDirectoryA", _aed_directorium_delere_windows, NIHIL },
    { "SetFileAttributesA", _aed_attributa_ponere, NIHIL },
    /* M6 2b.4: credo sine custode */
    { "GetSystemTimeAsFileTime", _aed_tempus_systematis_windows,
        NIHIL },
    { "GetCurrentProcessId", _aed_processus_identitas_windows, NIHIL },
    { "GetCurrentProcess", _aed_processus_praesens_windows, NIHIL },
    { "CreateDirectoryA", _aed_directorium_creare_windows, NIHIL },
    { "GetProcessMemoryInfo", _aed_memoria_processus_windows, NIHIL },
    { "BCryptGenRandom", _aed_fortuita_windows, NIHIL },
    { "_putenv_s", _aed_ambitum_ponere_windows, NIHIL },
    /* M6 2b.6: numerator pulsuum */
    { "QueryPerformanceCounter", _aed_pulsus_windows, NIHIL },
    { "QueryPerformanceFrequency", _aed_frequentia_windows, NIHIL },
    /* M6 2b.6: processus alii */
    { "QueryUnbiasedInterruptTime",
        _aed_tempus_vigilans_windows, NIHIL },
    { "GetSystemDirectoryA",
        _aed_directorium_systematis, NIHIL },
    { "_stricmp",
        _aed_stricmp_windows, NIHIL },
    { "CloseHandle",
        _aed_ansam_claudere_windows, NIHIL },
    { "CreatePipe",
        _aed_fistula_windows, NIHIL },
    { "CreateFileA",
        _aed_plagulam_creare_windows, NIHIL },
    { "ReadFile",
        _aed_legere_windows, NIHIL },
    { "PeekNamedPipe",
        _aed_fistulam_inspicere, NIHIL },
    { "SetHandleInformation",
        _aed_ansam_notare_windows, NIHIL },
    { "WaitForSingleObject",
        _aed_exspectare_windows, NIHIL },
    { "GetExitCodeProcess",
        _aed_codex_processus_windows, NIHIL },
    { "GetProcessTimes",
        _aed_tempora_processus_windows, NIHIL },
    { "OpenProcess",
        _aed_processum_aperire_windows, NIHIL },
    { "TerminateProcess",
        _aed_processum_occidere_windows, NIHIL },
    { "ResumeThread",
        _aed_filum_solvere_windows, NIHIL },
    { "CreateJobObjectA",
        _aed_opus_creare_windows, NIHIL },
    { "SetInformationJobObject",
        _aed_opus_ponere_windows, NIHIL },
    { "QueryInformationJobObject",
        _aed_opus_quaerere_windows, NIHIL },
    { "AssignProcessToJobObject",
        _aed_operi_addere_windows, NIHIL },
    { "TerminateJobObject",
        _aed_opus_occidere_windows, NIHIL },
    { "InitializeProcThreadAttributeList",
        _aed_indicem_parare_windows, NIHIL },
    { "UpdateProcThreadAttribute",
        _aed_indicem_ponere_windows, NIHIL },
    { "DeleteProcThreadAttributeList",
        _aed_indicem_delere_windows, NIHIL },
    { "CreateProcessA",
        _aed_processum_creare_windows, NIHIL }
};
/* structuralis - numerus falsus (44 vs 42 verae) lectiones extra
 * tabulam in ansa ligationis fecit; magnitudo drift vetat */
#define AEDIFICATA_NUMERUS \
    ((i32)(magnitudo(AEDIFICATA) / magnitudo(AEDIFICATA[ZEPHYRUM])))

/* CANALIS UNUS aedificatorum - sedes memoriae/reddendi v2 (Q12).
 * CUSTOS HALITUS (II.7c): pons FALSUM reddens halitum posuisse debet
 * (m->currens FALSUM; etiam exit, cuius halitus BENE est). Pons
 * FALSUM sine halitu reddens ansam interpretis in eadem instructione
 * sine fine volvebat (planta 'forma non probata' IV dies pependit) -
 * hic in VITIUM nominatum vertitur. */
interior b32
_aedificatum_vocare (
       Machinula* m,
             s64  index,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus)
{
    m->numerus_aedificatorum += I;
    si (AEDIFICATA[index].pons(m, argumenta, numerus, fructus))
    {
        redde VERUM;
    }
    si (m->currens)
    {
        character nuntius[CLX];

        sprintf(nuntius, "aedificatum sine halitu defecit: %.100s",
            AEDIFICATA[index].titulus);
        _vitium(m, nuntius);
    }
    redde FALSUM;
}


/* ==================================================
 * Vita + ligatio
 * ================================================== */

/* arcae functionis in congelatione disponuntur (M5 E14): quaeque
 * instructio arca locellum suum fixum accipit intra regionem
 * arcarum tabulati, ergo arca in ansa eundem locellum reddit et
 * stiva per iterationes non crescit. Ordinatio ut olim: XVI
 * minima. Magnitudo aut ordinatio non immediata -> offset -I
 * (vitium nominatum in exsecutione, numquam crescentia tacita). */
interior b32
_arcas_disponere (
         Piscina* piscina,
    FunctioPlana* plana)
{
    s32* offsets = NIHIL;
    i32  i;

    plana->arcae_offset     = NIHIL;
    plana->arcae_magnitudo  = ZEPHYRUM;
    plana->arcae_ordinatio  = XVI;
    per (i = ZEPHYRUM; i < plana->numerus; i++)
    {
        constans MedullaInstructio* instructio =
            &plana->instructiones[i];
        memoriae_index mag;
        memoriae_index ordinatio;
        memoriae_index offset;

        si (instructio->op != (s32)MEDULLA_OP_ARCA)
        {
            perge;
        }
        si (offsets == NIHIL)
        {
            i32 k;

            offsets = piscina_allocare(piscina,
                (memoriae_index)plana->numerus * magnitudo(s32));
            si (offsets == NIHIL)
            {
                redde FALSUM;
            }
            per (k = ZEPHYRUM; k < plana->numerus; k++)
            {
                offsets[k] = -I;
            }
        }
        si (   instructio->a.genus != MEDULLA_OPERANDUM_IMMEDIATUM
            || instructio->b.genus != MEDULLA_OPERANDUM_IMMEDIATUM
            || instructio->a.datum.immediatum < (s64)ZEPHYRUM
            || instructio->b.datum.immediatum < (s64)ZEPHYRUM)
        {
            perge;   /* offset -I manet */
        }
        mag        = (memoriae_index)instructio->a.datum.immediatum;
        ordinatio  = (memoriae_index)instructio->b.datum.immediatum;
        si (ordinatio < XVI)
        {
            ordinatio = XVI;   /* arcae XVI-ordinatae semper */
        }
        si ((ordinatio & (ordinatio - I)) != ZEPHYRUM)
        {
            perge;   /* ordinatio non potestas binaria */
        }
        offset = (plana->arcae_magnitudo + ordinatio - I)
            & ~(ordinatio - I);
        si (offset + mag > (memoriae_index)0x7FFFFFFF)
        {
            perge;
        }
        offsets[i]              = (s32)offset;
        plana->arcae_magnitudo  = offset + mag;
        si (ordinatio > plana->arcae_ordinatio)
        {
            plana->arcae_ordinatio = ordinatio;
        }
    }
    plana->arcae_offset = offsets;
    redde VERUM;
}

Machinula*
machinula_creare (Piscina* piscina, Conexio* conexio, Regio* regio)
{
    Machinula* m;
          i32  numerus_symbolorum;
          i32  numerus_modulorum;
          i32  i;

    si (piscina == NIHIL || conexio == NIHIL || regio == NIHIL)
    {
        redde NIHIL;
    }
    m = piscina_allocare(piscina, magnitudo(Machinula));
    si (m == NIHIL)
    {
        redde NIHIL;
    }
    memset(m, ZEPHYRUM, magnitudo(Machinula));
    m->piscina   = piscina;
    m->conexio   = conexio;
    m->regio     = regio;
    m->tabulata  = xar_creare(piscina, (i32)magnitudo(Tabulatum));
    m->puncta = xar_creare(piscina,
        (i32)magnitudo(MachinulaPunctum));
    si (m->puncta == NIHIL)
    {
        redde NIHIL;
    }
    m->lineae_modulorum = xar_creare(piscina,
        (i32)magnitudo(MedullaLineae*));
    m->stiva_basis      = (i8*)regio_stiva_initium(regio);
    m->stiva_magnitudo  = regio_stiva_magnitudo_octetorum(regio);
    m->stiva_praestita  = regio_stiva_praestita(regio);
    si (m->tabulata == NIHIL || m->lineae_modulorum == NIHIL)
    {
        redde NIHIL;
    }
    numerus_modulorum = (i32)conexio_numerus_modulorum(conexio);
    per (i = ZEPHYRUM; i < numerus_modulorum; i++)
    {
        MedullaLineae** locellus = xar_addere(m->lineae_modulorum);

        si (locellus != NIHIL)
        {
            *locellus = NIHIL;
        }
    }

    /* ligatio: decipulae notae -> AEDIFICATUM (signum in situ) */
    numerus_symbolorum = (i32)conexio_numerus_symbolorum(conexio);
    per (i = ZEPHYRUM; i < numerus_symbolorum; i++)
    {
        constans ConexioSymbolum* symbolum =
            conexio_symbolum_obtinere(conexio, (s32)i);
        s32 inventum;   /* signatum: -I = ignotum */

        si (symbolum->genus != CONEXIO_SYMBOLUM_DECIPULA)
        {
            perge;
        }
        /* per quaerere: tabula hospitis positi (M6 II.5) hic quoque
         * valet - nomen celatum decipula manet */
        inventum = machinula_aedificatum_quaerere(symbolum->titulus);
        si (inventum >= ZEPHYRUM)
        {
            ConexioDescriptor* descriptor =
                (ConexioDescriptor*)symbolum->sedes;

            descriptor->signum  = CONEXIO_SIGNUM_AEDIFICATUM;
            descriptor->index   = (s64)inventum;
        }
    }

    /* congelatio plana (M3): instructiones + operanda cuiusque
     * functionis in acies contiguas - POST ligationem decipularum
     * (exemplar effigiem ligatam capit), ante exsecutionem. IR
     * intactum manet: exemplar machinulae proprium est. */
    {
        i32 numerus_functionum =
            (i32)conexio_numerus_functionum(conexio);
        i32 f;

        m->planae_numerus = numerus_functionum;
        si (numerus_functionum > ZEPHYRUM)
        {
            m->planae = piscina_allocare(piscina,
                (memoriae_index)numerus_functionum
                    * magnitudo(FunctioPlana));
            si (m->planae == NIHIL)
            {
                redde NIHIL;
            }
            memset(m->planae, ZEPHYRUM,
                (memoriae_index)numerus_functionum
                    * magnitudo(FunctioPlana));
        }
        per (f = ZEPHYRUM; f < numerus_functionum; f++)
        {
            constans ConexioFunctioNexa* nexa =
                conexio_functionem_obtinere(conexio, (s32)f);
            constans MedullaFunctio* functio        = nexa->functio;
                       FunctioPlana* plana          =
                           &m->planae[f];
                  MedullaInstructio* instructiones  = NIHIL;
                                i32* initia;
                                i32  blocci_numerus;
                                i32  summa = ZEPHYRUM;
                                i32  b;

            si (functio == NIHIL || functio->blocci == NIHIL)
            {
                perge;   /* plana vacua: introitus -> "fluxus extra
                          * bloccum" (honestas hodierna servata) */
            }
            blocci_numerus = xar_numerus(functio->blocci);
            per (b = ZEPHYRUM; b < blocci_numerus; b++)
            {
                constans MedullaBloccus* bloccus =
                    medulla_bloccum_obtinere(functio, (s32)b);

                summa += xar_numerus(bloccus->instructiones);
                si (!bloccus->terminatus)
                {
                    summa += I;   /* custos fluxus */
                }
            }
            initia = piscina_allocare(piscina,
                ((memoriae_index)blocci_numerus + I)
                    * magnitudo(i32));
            si (initia == NIHIL)
            {
                redde NIHIL;
            }
            si (summa > ZEPHYRUM)
            {
                instructiones = piscina_allocare(piscina,
                    (memoriae_index)summa
                        * magnitudo(MedullaInstructio));
                si (instructiones == NIHIL)
                {
                    redde NIHIL;
                }
            }
            summa = ZEPHYRUM;
            per (b = ZEPHYRUM; b < blocci_numerus; b++)
            {
                constans MedullaBloccus* bloccus =
                    medulla_bloccum_obtinere(functio, (s32)b);
                i32 n = xar_numerus(bloccus->instructiones);

                initia[b] = summa;
                si (n > ZEPHYRUM)
                {
                    (vacuum)xar_copiare_ad_tabulam(
                        bloccus->instructiones,
                        &instructiones[summa], ZEPHYRUM, n);
                }
                summa += n;
                si (!bloccus->terminatus)
                {
                    memset(&instructiones[summa], ZEPHYRUM,
                        magnitudo(MedullaInstructio));
                    instructiones[summa].op =
                        (s32)MACHINULA_OP_FLUXUS_CUSTOS;
                    instructiones[summa].destinatio   = -I;
                    instructiones[summa].extra_index  = -I;
                    summa                             += I;
                }
            }
            initia[blocci_numerus]  = summa;
            plana->instructiones    = instructiones;
            plana->numerus          = summa;
            plana->blocci_initia    = initia;
            plana->blocci_numerus   = blocci_numerus;
            si (!_arcas_disponere(piscina, plana))
            {
                redde NIHIL;
            }
            si (functio->operanda != NIHIL)
            {
                plana->operanda_numerus =
                    xar_numerus(functio->operanda);
            }
            si (plana->operanda_numerus > ZEPHYRUM)
            {
                MedullaOperandum* operanda = piscina_allocare(
                    piscina,
                    (memoriae_index)plana->operanda_numerus
                        * magnitudo(MedullaOperandum));

                si (operanda == NIHIL)
                {
                    redde NIHIL;
                }
                (vacuum)xar_copiare_ad_tabulam(functio->operanda,
                    operanda, ZEPHYRUM, plana->operanda_numerus);
                plana->operanda = operanda;
                si (   functio->operanda_typi != NIHIL
                    && xar_numerus(functio->operanda_typi)
                        == plana->operanda_numerus)
                {
                    MedullaTypusLiminis* typi = piscina_allocare(
                        piscina,
                        (memoriae_index)plana->operanda_numerus
                            * magnitudo(MedullaTypusLiminis));

                    si (typi == NIHIL)
                    {
                        redde NIHIL;
                    }
                    (vacuum)xar_copiare_ad_tabulam(
                        functio->operanda_typi, typi, ZEPHYRUM,
                        plana->operanda_numerus);
                    plana->operanda_typi = typi;
                }
            }
        }
    }

    /* cellae captae */
    {
        chorda titulus;
        unio { constans character* c; i8* m; } u;

        u.c              = "errno";
        titulus.datum    = u.m;
        titulus.mensura  = V;
        m->cella_errno   = conexio_sedes_quaerere(conexio, titulus);
    }
    redde m;
}

vacuum
machinula_lineas_praebere (
                 Machinula* machinula,
                       s32  modulus_index,
    constans MedullaLineae* lineae)
{
    MedullaLineae** locellus = xar_obtinere_s(
        machinula->lineae_modulorum, modulus_index);

    si (locellus != NIHIL)
    {
        unio { constans MedullaLineae* c; MedullaLineae* m; } u;

        u.c        = lineae;
        *locellus  = u.m;
    }
}

vacuum
machinula_ansam_ponere (
    Machinula* machinula,
          s32  ansa,
         FILE* plagula)
{
    si (machinula == NIHIL || ansa < ZEPHYRUM || ansa > (s32)II)
    {
        redde;   /* 0/1/2 solum - flumina norma redirigenda */
    }
    machinula->ansae[ansa] = plagula;
}

vacuum
machinula_recusationes_ponere (
    Machinula* machinula,
          i32  vexilla)
{
    si (machinula == NIHIL)
    {
        redde;
    }
    machinula->recusationes = vexilla;
}

b32
machinula_est_proles (
    constans Machinula* machinula)
{
    redde (b32)(machinula != NIHIL && machinula->proles);
}

vacuum
machinula_ansas_claudere (
    Machinula* machinula)
{
    i64 k;

    si (machinula == NIHIL)
    {
        redde;
    }
    per (k = III; k < (i64)ANSAE_MAXIMAE; k++)
    {
        si (machinula->ansae[k] != NIHIL)
        {
            fclose(machinula->ansae[k]);
            machinula->ansae[k] = NIHIL;
        }
    }
    /* directoria relicta (M5b I.2): descriptor hospitis clauditur;
     * bloccus regionis cum regione perit */
    {
        DirectoriumApertum* d;

        per (d = machinula->directoria; d != NIHIL; d = d->proximum)
        {
            si (d->hospes != NIHIL)
            {
#ifndef _WIN32
                closedir(d->hospes);
#endif
                d->hospes   = NIHIL;
                d->bloccus  = NIHIL;
            }
        }
    }
    /* inventiones relictae (M6 2b.3): ansa hospitis clauditur */
    {
        InventioAperta* v;

        per (v = machinula->inventiones; v != NIHIL; v = v->proximum)
        {
            si (v->hospes != NIHIL)
            {
#ifdef _WIN32
                FindClose((HANDLE)v->hospes);
#endif
                v->hospes = NIHIL;
            }
        }
    }
    /* ansae Windows relictae (M6 2b.6); index attributorum in memoria
     * programmatis stat et nihil hospitis tenet */
    {
        NodusWindows* v;

        per (v = machinula->ansae_windows; v != NIHIL; v = v->proximum)
        {
            si (v->valor != (i64)ZEPHYRUM)
            {
#ifdef _WIN32
                CloseHandle((HANDLE)(memoriae_index)v->valor);
#endif
                v->valor = ZEPHYRUM;
            }
        }
        machinula->indices_windows = NIHIL;
    }
}


/* ==================================================
 * Tabulata
 * ================================================== */

interior b32
_tabulatum_impellere (
                  Machinula* m,
    constans MedullaFunctio* functio,
      constans FunctioPlana* plana,
                        s32  modulus_index,
                        s32  destinatio_vocantis,
               constans i64* argumenta,
                        s32  numerus)
{
    Tabulatum* t;
    memoriae_index basis_arcarum;
    i32 numerus_registrorum = xar_numerus(functio->registra);
    memoriae_index opus = ((memoriae_index)numerus_registrorum
        * magnitudo(i64) + XV) & ~(memoriae_index)XV;
    i32 i;
    i32 numerus_parametrorum = xar_numerus(functio->parametra);

    /* regio arcarum post registra, in eodem impulsu (M5 E14) */
    basis_arcarum = m->stiva_cursor + opus;
    si (plana->arcae_magnitudo > ZEPHYRUM)
    {
        memoriae_index ordinatio = plana->arcae_ordinatio;

        basis_arcarum = (basis_arcarum + ordinatio - I)
            & ~(ordinatio - I);
        opus = ((basis_arcarum + plana->arcae_magnitudo
            - m->stiva_cursor) + XV) & ~(memoriae_index)XV;
    }
    si (m->stiva_cursor + opus + STIVA_MARGO > m->stiva_magnitudo)
    {
        _vitium(m, "stiva exhausta");
        redde FALSUM;
    }
    /* stiva gradibus praestatur (M6 II.4): comparatio una in via
     * calida, regio solum cum signum transitur */
    si (m->stiva_cursor + opus + STIVA_MARGO > m->stiva_praestita)
    {
        si (!regio_stivam_praestare(m->regio,
                m->stiva_cursor + opus + STIVA_MARGO))
        {
            _vitium(m, "stiva non praestita (memoria systematis"
                " deest)");
            redde FALSUM;
        }
        m->stiva_praestita = regio_stiva_praestita(m->regio);
    }
    si ((i32)xar_numerus(m->tabulata) >= (i32)1048576)
    {
        _vitium(m, "stiva vocationum exhausta (recursio?)");
        redde FALSUM;
    }
    t = xar_addere(m->tabulata);
    si (t == NIHIL)
    {
        _vitium(m, "tabulata exhausta");
        redde FALSUM;
    }
    t->functio = functio;
    t->plana = plana;
    t->modulus_index = modulus_index;
    t->instructio = ZEPHYRUM;
    t->registra = (i64*)(vacuum*)(m->stiva_basis + m->stiva_cursor);
    t->basis_stivae = m->stiva_cursor;
    t->basis_arcarum = basis_arcarum;
    t->destinatio_vocantis = destinatio_vocantis;
    t->nativum = FALSUM;
    m->series_proxima += I;
    t->series = m->series_proxima;
    m->stiva_cursor += opus;
    si (m->stiva_cursor > m->apex_stivae)
    {
        m->apex_stivae = m->stiva_cursor;
    }
    memset(t->registra, ZEPHYRUM,
        (memoriae_index)numerus_registrorum * magnitudo(i64));
    per (i = ZEPHYRUM; i < numerus_parametrorum
        && i < (i32)numerus; i++)
    {
        constans MedullaParametrum* parametrum =
            (constans MedullaParametrum*)xar_obtinere(
                functio->parametra, i);

        t->registra[parametrum->index] = _canonicum(argumenta[i],
            parametrum->typus);
    }
    m->numerus_vocationum  += I;
    m->tabulatum_summum    = t;
    redde VERUM;
}


/* ==================================================
 * Exsecutio
 * ================================================== */

interior i64
_valor_operandi (
                    Machinula* m,
           constans Tabulatum* t,
    constans MedullaOperandum* operandum,
                          s32  typus)
{
    commutatio (operandum->genus)
    {
    casus MEDULLA_OPERANDUM_REGISTRUM:
        redde t->registra[operandum->datum.index];
    casus MEDULLA_OPERANDUM_IMMEDIATUM:
        redde _canonicum((i64)operandum->datum.immediatum, typus);
    casus MEDULLA_OPERANDUM_IMMEDIATUM_F:
        si (typus == MEDULLA_TYPUS_F32)
        {
            redde _verbum_de_f32(
                (f32)operandum->datum.immediatum_f);
        }
        redde _verbum_de_f64(operandum->datum.immediatum_f);
    casus MEDULLA_OPERANDUM_SYMBOLUM:
    {
        /* symbolum ut valor = inscriptio sedis (argumenta
         * vocationum manu scripta: $forma) */
        s32 globale = conexio_symbolum_globale(m->conexio,
            t->modulus_index, operandum->datum.index);

        si (globale < ZEPHYRUM)
        {
            _vitium(m, "operandum: symbolum insanum");
            redde ZEPHYRUM;
        }
        redde (i64)(memoriae_index)conexio_symbolum_obtinere(
            m->conexio, globale)->sedes;
    }
    ordinarius:
        _vitium(m, "operandum insanum");
        redde ZEPHYRUM;
    }
}

/* lectura canonica: suffixus operationis IPSE auctoritas est.
 * Operationes amputantes (addere/multiplicare/et...) registra
 * ut-sunt legere possunt (bits inferiores solum fluunt); operationes
 * latitudini sensibiles (comparationes, divisio, dextrorsum,
 * fluitare, redde) valorem ad latitudinem suffixi reducere DEBENT -
 * aliter semantica instructionis ab historia scriptoris pendet
 * (inventum muri M2c: inaequalis.i32 inter registrum s32-canonicum
 * et i32-canonicum verba plena comparabat - ramus falsus). */
interior i64
_valor_canonicus (
                    Machinula* m,
           constans Tabulatum* t,
    constans MedullaOperandum* operandum,
                          s32  typus)
{
    redde _canonicum(_valor_operandi(m, t, operandum, typus),
        typus);
}

interior b32
_memoriam_probare (
         Machinula* m,
               i64  inscriptio,
    memoriae_index  numerus)
{
    si (inscriptio < (i64)4096)
    {
        _vitium(m, "memoria: monstrator nullus/humilis");
        redde FALSUM;
    }
    /* spatium absentiae: datum externum quod nullus modulus definit
     * (M5b II.1b) - comparatio una contra constantes */
    si ((memoriae_index)inscriptio - REGIO_ABSENTIA_BASIS
        < REGIO_ABSENTIA_TOTA)
    {
        _absens_vitium(m, inscriptio);
        redde FALSUM;
    }
    si (   regio_custodia(m->regio)
        && (!regio_continet(m->regio,
                (constans vacuum*)(memoriae_index)inscriptio)
            || !regio_continet(m->regio,
                (constans vacuum*)((memoriae_index)inscriptio
                    + numerus - I))))
    {
        _vitium(m, "memoria: extra regionem");
        redde FALSUM;
    }
    redde VERUM;
}


/* ==================================================
 * NATIVUM (M5 T6): vocatio codicis nativi per officina_effugium
 * ================================================== */

/* machinula cuius codex nativus currit (pons eam hinc sumit);
 * _nativum_vocare ponit et restituit */
hic_manens Machinula* _machinula_nativa = NIHIL;

/* XXI nomina POSIX quibus bibliotheca C Microsoft responsum non
 * habet (cl mensum, 2026-12-22). In Windows lineae eorum in tabula
 * non sunt; in hospite POSIX tabula "windows" posita eas CELAT, ut
 * porta domus videat quod Windows videt. */
hic_manens constans character* constans NOMINA_POSIX_SOLA[] = {
    "fork", "waitpid", "kill", "WIFEXITED", "WIFSIGNALED", "WTERMSIG",
    "WEXITSTATUS", "pipe", "fcntl", "poll", "lstat", "symlink",
    "opendir", "readdir", "closedir", "setenv", "unsetenv",
    "nanosleep", "gettimeofday", "clock_gettime", "fsync", NIHIL
};

/* LIV nomina Windows sola (M6 2b.3, 2b.4, 2b.6). Lineae eorum in
 * omni hospite stant; in hospite POSIX tabula nativa eas CELAT
 * (programma POSIX quod tale nomen ipsum definit suum habet), tabula
 * "windows" posita ostendit. */
hic_manens constans character* constans NOMINA_WINDOWS_SOLA[] = {
    "_open", "_close", "_write", "_chmod", "_mkdir", "_rmdir",
    "_getcwd", "_lseek", "_commit", "_locking", "GetLastError",
    "Sleep", "FindFirstFileA", "FindNextFileA", "FindClose",
    "GetFileAttributesA", "GetFileAttributesExA", "GetFullPathNameA",
    "DeleteFileA", "MoveFileExA", "RemoveDirectoryA",
    "SetFileAttributesA", "GetSystemTimeAsFileTime",
    "GetCurrentProcessId", "GetCurrentProcess", "CreateDirectoryA",
    "GetProcessMemoryInfo", "_putenv_s", "QueryPerformanceCounter",
    "QueryPerformanceFrequency",
    "QueryUnbiasedInterruptTime", "GetSystemDirectoryA", "_stricmp",
    "CloseHandle", "CreatePipe", "CreateFileA", "ReadFile",
    "PeekNamedPipe", "SetHandleInformation", "WaitForSingleObject",
    "GetExitCodeProcess", "GetProcessTimes", "OpenProcess",
    "TerminateProcess", "ResumeThread", "CreateJobObjectA",
    "SetInformationJobObject", "QueryInformationJobObject",
    "AssignProcessToJobObject", "TerminateJobObject",
    "InitializeProcThreadAttributeList", "UpdateProcThreadAttribute",
    "DeleteProcThreadAttributeList", "CreateProcessA",
    "BCryptGenRandom",
    NIHIL
};

/* tabula hospitis posita: VERUM = nomina POSIX sola celantur */
hic_manens b32 tabula_windows_posita = FALSUM;

b32
machinula_tabulam_hospitis_ponere (
    constans character* hospes)
{
    si (hospes == NIHIL)
    {
        tabula_windows_posita = FALSUM;
        redde VERUM;
    }
    si (strcmp(hospes, "windows") == ZEPHYRUM)
    {
        tabula_windows_posita = VERUM;
        redde VERUM;
    }
#ifndef _WIN32
    si (   strcmp(hospes, "macos") == ZEPHYRUM
        || strcmp(hospes, "linux") == ZEPHYRUM)
    {
        tabula_windows_posita = FALSUM;
        redde VERUM;
    }
#endif
    redde FALSUM;
}

s32
machinula_aedificatum_quaerere (
    chorda titulus)
{
    i32 a;

    si (tabula_windows_posita)
    {
        per (a = ZEPHYRUM; NOMINA_POSIX_SOLA[a] != NIHIL; a++)
        {
            si (chorda_aequalis_literis(titulus, NOMINA_POSIX_SOLA[a]))
            {
                redde -I;
            }
        }
    }
#ifndef _WIN32
    si (!tabula_windows_posita)
    {
        per (a = ZEPHYRUM; NOMINA_WINDOWS_SOLA[a] != NIHIL; a++)
        {
            si (chorda_aequalis_literis(titulus,
                NOMINA_WINDOWS_SOLA[a]))
            {
                redde -I;
            }
        }
    }
#endif
    per (a = ZEPHYRUM; a < (i32)AEDIFICATA_NUMERUS; a++)
    {
        si (chorda_aequalis_literis(titulus, AEDIFICATA[a].titulus))
        {
            redde (s32)a;
        }
    }
    redde -I;
}

constans character*
machinula_aedificatum_titulus (
    s32 aedificatum)
{
    si (   aedificatum < ZEPHYRUM
        || (i32)aedificatum >= (i32)AEDIFICATA_NUMERUS)
    {
        redde NIHIL;
    }
    redde AEDIFICATA[aedificatum].titulus;
}

b32
machinula_aedificatum_purum (
    s32 aedificatum)
{
    redde aedificatum >= ZEPHYRUM
        && (i32)aedificatum < (i32)AEDIFICATA_NUMERUS
        && AEDIFICATA[aedificatum].purum != NIHIL;
}

b32
machinula_aedificatum_interpretis (
    s32 aedificatum)
{
    redde aedificatum >= ZEPHYRUM
        && (i32)aedificatum < (i32)AEDIFICATA_NUMERUS
        && (   AEDIFICATA[aedificatum].pons == _aed_setjmp
            || AEDIFICATA[aedificatum].pons == _aed_longjmp
            || AEDIFICATA[aedificatum].pons == _aed_qsort);
}

vacuum*
machinula_aedificatum_inscriptio (
    s32 aedificatum)
{
    AedificatumPurum  purum;
              vacuum* inscriptio = NIHIL;

    si (!machinula_aedificatum_purum(aedificatum))
    {
        redde NIHIL;
    }
    /* C89 -pedantic conversionem functionis in obiectum vetat */
    purum = AEDIFICATA[aedificatum].purum;
    memcpy(&inscriptio, &purum, magnitudo(inscriptio));
    redde inscriptio;
}

vacuum
machinula_nativum_machinulam_ponere (
    Machinula* machinula)
{
    _machinula_nativa = machinula;
}

/* pons: codex nativus aedificatum cum statu vocat. Argumenta ut
 * verba canonica LXIV (ut machinula ea praebet). Aedificatum quod
 * halitum ponit (exit, free insanum, recusatio sessionis) ad
 * machinulam per effugium redit - pc/fp vocantis nativi tabulata
 * restituunt. */
s64
machinula_pons_nativus (
               s64  aedificatum,
      constans i64* argumenta,
               s64  numerus,
    memoriae_index  pc,
    memoriae_index  fp)
{
    Machinula* m        = _machinula_nativa;
          i64  fructus  = ZEPHYRUM;

    si (   m           == NIHIL || aedificatum < ZEPHYRUM
        || aedificatum >= (s64)AEDIFICATA_NUMERUS)
    {
        officina_effugium_salire(
            (s64)((i64)DORSUM_SALTUS_PONS << XXXII), pc, fp);
        redde ZEPHYRUM;
    }
    si (!_aedificatum_vocare(m, aedificatum, argumenta, (s32)numerus,
            &fructus))
    {
        officina_effugium_salire(
            (s64)((i64)DORSUM_SALTUS_PONS << XXXII), pc, fp);
    }
    redde (s64)fructus;
}

/* tabulata nativa quae halitus reconstruit (recursio profundior:
 * extima truncantur) */
#define CATENA_NATIVA_MAXIMA 256

/* tabulata functionum nativarum ad pc/fp halitus restituit: a
 * functione halitus per catenam x29 ([fp] = fp vocantis, [fp + 8] =
 * inscriptio reditus) usque ad vocantem extra codicem dorsi
 * (trampolinum). Vocans nativa in positione POST vocationem stat, ut
 * vocans interpretata (inscriptio reditus - IV = verbum 'blr' intra
 * codicem instructionis vocare). FALSUM (nihil impulsum) si pc extra
 * codicem dorsi; functio_index_out = functio halitus. */
interior b32
_nativum_tabulata_restituere (
         Machinula* m,
    memoriae_index  pc,
    memoriae_index  fp,
    memoriae_index  lr,
               s32* functio_index_out)
{
    s32 catena_functio[CATENA_NATIVA_MAXIMA];
    i32 catena_instructio[CATENA_NATIVA_MAXIMA];
    s32 numerus_catenae  = ZEPHYRUM;
    s32 functio_index    = -I;
    i32 instructio       = ZEPHYRUM;

    si (   m->dorsum == NIHIL
        || !officina_dorsum_positio(m->dorsum, pc, &functio_index,
               &instructio))
    {
        redde FALSUM;
    }
    catena_functio[ZEPHYRUM]     = functio_index;
    catena_instructio[ZEPHYRUM]  = instructio;
    numerus_catenae              = I;
    /* vitium ante tabulatum positum (stp prologi: stiva exhausta):
     * vocans in x30 stat, x29 adhuc tabulatum VOCANTIS monstrat */
    si (lr != ZEPHYRUM && officina_dorsum_ante_tabulatum(m->dorsum, pc))
    {
        s32 f_vocans = -I;
        i32 i_vocans = ZEPHYRUM;

        si (officina_dorsum_positio(m->dorsum, lr - IV, &f_vocans,
                &i_vocans))
        {
            catena_functio[numerus_catenae]     = f_vocans;
            catena_instructio[numerus_catenae]  = i_vocans + I;
            numerus_catenae++;
        }
    }
    dum (fp != ZEPHYRUM && numerus_catenae < CATENA_NATIVA_MAXIMA)
    {
        constans memoriae_index* tabula = (constans memoriae_index*)fp;
                            s32  f_vocans = -I;
                            i32  i_vocans = ZEPHYRUM;

        si (!officina_dorsum_positio(m->dorsum, tabula[I] - IV,
                &f_vocans, &i_vocans))
        {
            frange;
        }
        catena_functio[numerus_catenae]     = f_vocans;
        catena_instructio[numerus_catenae]  = i_vocans + I;
        numerus_catenae++;
        fp = tabula[ZEPHYRUM];
    }
    /* tabulata impelluntur ab extima ad intimam */
    dum (numerus_catenae > ZEPHYRUM)
    {
        constans ConexioFunctioNexa* membrum;

        numerus_catenae--;
        membrum = conexio_functionem_obtinere(m->conexio,
            (s64)catena_functio[numerus_catenae]);
        si (   membrum == NIHIL
            || !_tabulatum_impellere(m, membrum->functio,
                   &m->planae[catena_functio[numerus_catenae]],
                   membrum->modulus_index, -I, NIHIL, ZEPHYRUM))
        {
            frange;
        }
        m->tabulatum_summum->instructio =
            catena_instructio[numerus_catenae];
        m->tabulatum_summum->nativum = VERUM;
    }
    si (functio_index_out != NIHIL)
    {
        *functio_index_out = functio_index;
    }
    redde VERUM;
}

/* saltus ex codice nativo in halitum machinulae vertit. Codex dorsi
 * ((genus << 32) | index) cum pc in codice dorsi: halitus IDEM ac
 * interpretatus - genus, nuntius, et tabulata functionum nativarum
 * ad positiones halitus impulsa (inspectio et relatio paritatem
 * vident). Aliter: VITIUM cum codice crudo. */
interior vacuum
_nativum_saltum_tractare (
                   Machinula* m,
    constans EffugiumFructus* fructus)
{
    s32 genus          = (s32)(((i64)fructus->codex >> XXXII)
        & (i64)0xFFFFFFFF);
    s32 index = (s32)((i64)fructus->codex & (i64)0xFFFFFFFF);
    s32 functio_index = -I;
    constans ConexioFunctioNexa* nexa = NIHIL;

    si (genus == DORSUM_SALTUS_INDIRECTA)
    {
        /* vocatio per descriptorem non nativum (limes C9): halitus
         * nominatus cum positione vocantis */
        (vacuum)_nativum_tabulata_restituere(m, fructus->pc,
            fructus->fp, ZEPHYRUM, NIHIL);
        _vitium(m, "vocatio indirecta non nativa");
        redde;
    }
    si (genus == DORSUM_SALTUS_PONS)
    {
        /* aedificatum per pontem halitum iam posuit (exit: BENE;
         * vitium; recusatio): tabulata solum restituuntur - functio
         * vocans in instructione vocare stat, ut interpretata */
        (vacuum)_nativum_tabulata_restituere(m, fructus->pc,
            fructus->fp, ZEPHYRUM, NIHIL);
        si (m->currens)
        {
            _vitium(m, "nativum: pons sine machinula");
        }
        redde;
    }
    si (   (   genus != DORSUM_SALTUS_SISTERE
            && genus != DORSUM_SALTUS_DIVISIO_ZEPHYRUM
            && genus != DORSUM_SALTUS_DIVISIO_SUPERFLUXUS)
        || !_nativum_tabulata_restituere(m, fructus->pc, fructus->fp,
               ZEPHYRUM, &functio_index))
    {
        _halitum_ponere(m, MACHINULA_VITIUM, fructus->codex,
            "nativum: saltus ex codice nativo");
        redde;
    }
    nexa = conexio_functionem_obtinere(m->conexio,
        (s64)functio_index);
    si (genus == DORSUM_SALTUS_SISTERE)
    {
        constans chorda* causa = (nexa != NIHIL)
            ? medulla_causam_obtinere(_modulum(m, nexa->modulus_index),
                  index)
            : NIHIL;

        _halitum_ponere(m, MACHINULA_SISTERE, I, NIHIL);
        si (causa != NIHIL)
        {
            m->halitus_nuntius = *causa;
        }
        redde;
    }
    _vitium(m, (genus == DORSUM_SALTUS_DIVISIO_ZEPHYRUM)
        ? "divisio per zephyrum" : "divisio: superfluxus");
}

/* argumenta in registra AAPCS64 ordinat (integra in x, fluitantia in
 * d - classes separatae), vocat, fructum per typum vocationis
 * reddit. typi = limina loci vocationis (NIHIL licet solum sine
 * argumentis). FALSUM = halitus positus.
 * Aggregata (B5, eadem lex ac _limen_collocare dorsi): <= XVI
 * octetorum verba I aut II in x continuis, aut totum in stiva
 * (ordinatio VIII; x reliqua vacant); maius inscriptione. %reditus
 * <= XVI octetorum non transit - x0:x1 post reditum in locum
 * vocantis conduntur; maior in x8. */
interior b32
_nativum_vocare (
                         Machinula* m,
                               s64  introitus,
    constans MedullaTypusLiminis* typi,
                      constans i64* argumenta,
                               s32  numerus,
                               b32  variadica,
                               s32  typus_reditus,
                               i64* fructus_out)
{
    EffugiumArgumenta ordinata;
      EffugiumFructus fructus;
                  i64 stiva[ARGUMENTA_MAXIMA];
       memoriae_index octeti_stivae       = ZEPHYRUM;
                  i64 reditus_inscriptio  = ZEPHYRUM;
       memoriae_index reditus_octeti      = ZEPHYRUM;
                  s32 reditus_membra      = ZEPHYRUM;
       memoriae_index reditus_mag_membri  = ZEPHYRUM;
                  s32 k;

    memset(&ordinata, ZEPHYRUM, magnitudo(ordinata));
    memset(stiva, ZEPHYRUM, magnitudo(stiva));
    *fructus_out = ZEPHYRUM;
    si (variadica)
    {
        _vitium(m, "nativum: vocatio variadica (Opus VIII)");
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        s32 typus = (typi != NIHIL) ? typi[k].typus
            : MEDULLA_TYPUS_NIHIL;

        si (typus < ZEPHYRUM)
        {
            /* sine typo classis ignota: f64 in x iret */
            _vitium(m, "nativum: argumentum sine typo");
            redde FALSUM;
        }
        si (typus == MEDULLA_TYPUS_AGGREGATUM || typi[k].est_reditus)
        {
            memoriae_index mag = (memoriae_index)
                typi[k].magnitudo_octetorum;
            memoriae_index verba = (mag + VII) / VIII;

            si (mag == ZEPHYRUM)
            {
                _vitium(m, "nativum: aggregatum sine magnitudine");
                redde FALSUM;
            }
            si (typi[k].hfa_typus >= ZEPHYRUM)
            {
                /* HFA (lex _limen_collocare dorsi): membra in d
                 * continuis; aliter totum in stivam ordinatione
                 * membri, octetis exactis, et d reliqua vacant;
                 * %reditus HFA in d0 - d3 redit */
                memoriae_index mag_membri =
                    (typi[k].hfa_typus == MEDULLA_TYPUS_F32)
                    ? IV : VIII;
                           s32 membra = (s32)(mag / mag_membri);
                           s32 v;

                si (typi[k].est_reditus)
                {
                    reditus_inscriptio  = argumenta[k];
                    reditus_octeti      = mag;
                    reditus_membra      = membra;
                    reditus_mag_membri  = mag_membri;
                    perge;
                }
                si (!_memoriam_probare(m, argumenta[k], mag))
                {
                    redde FALSUM;
                }
                si (ordinata.numerus_d + membra <= VIII)
                {
                    per (v = ZEPHYRUM; v < membra; v++)
                    {
                        unio { i64 v; f64 f; } u;

                        u.v = ZEPHYRUM;
                        memcpy(&u.v, (constans i8*)(memoriae_index)
                            argumenta[k] + (memoriae_index)v
                            * mag_membri, mag_membri);
                        ordinata.d[ordinata.numerus_d] = u.f;
                        ordinata.numerus_d++;
                    }
                    perge;
                }
                ordinata.numerus_d = VIII;
                octeti_stivae = (octeti_stivae + mag_membri - I)
                    & ~(mag_membri - I);
                si (octeti_stivae + mag > magnitudo(stiva))
                {
                    _vitium(m, "nativum: argumenta nimia");
                    redde FALSUM;
                }
                memcpy((i8*)stiva + octeti_stivae,
                    (constans vacuum*)(memoriae_index)argumenta[k],
                    mag);
                octeti_stivae += mag;
                perge;
            }
            si (typi[k].est_reditus)
            {
                si (mag > XVI)
                {
                    ordinata.x8 = argumenta[k];
                }
                alioquin
                {
                    reditus_inscriptio  = argumenta[k];
                    reditus_octeti      = mag;
                }
                perge;
            }
            si (mag <= XVI)
            {
                si (!_memoriam_probare(m, argumenta[k], mag))
                {
                    redde FALSUM;
                }
                si ((memoriae_index)ordinata.numerus_x + verba <= VIII)
                {
                    memcpy(&ordinata.x[ordinata.numerus_x],
                        (constans vacuum*)(memoriae_index)argumenta[k],
                        mag);
                    ordinata.numerus_x += (s32)verba;
                    perge;
                }
                ordinata.numerus_x = VIII;
                octeti_stivae = (octeti_stivae + VII)
                    & ~(memoriae_index)VII;
                si (octeti_stivae + verba * VIII > magnitudo(stiva))
                {
                    _vitium(m, "nativum: argumenta nimia");
                    redde FALSUM;
                }
                memcpy((i8*)stiva + octeti_stivae,
                    (constans vacuum*)(memoriae_index)argumenta[k],
                    mag);
                octeti_stivae += verba * VIII;
                perge;
            }
            /* aggregatum maius: inscriptio copiae, ut i64 (infra) */
        }
        si (typus == MEDULLA_TYPUS_F64 || typus == MEDULLA_TYPUS_F32)
        {
            unio { i64 v; f64 f; } u;

            si (ordinata.numerus_d >= VIII)
            {
                /* ultra octavum: in stivam magnitudine NATURALI (f32
                 * octeti IV), ut integra - lex _limen_collocare */
                memoriae_index mag = (typus == MEDULLA_TYPUS_F32)
                    ? IV : VIII;

                octeti_stivae = (octeti_stivae + mag - I) & ~(mag - I);
                si (octeti_stivae + mag > magnitudo(stiva))
                {
                    _vitium(m, "nativum: argumenta nimia");
                    redde FALSUM;
                }
                memcpy((i8*)stiva + octeti_stivae, &argumenta[k], mag);
                octeti_stivae += mag;
                perge;
            }
            /* figura cruda: f32 in dimidio inferiore d */
            u.v = (typus == MEDULLA_TYPUS_F32)
                ? (argumenta[k] & (i64)0xFFFFFFFF) : argumenta[k];
            ordinata.d[ordinata.numerus_d] = u.f;
            ordinata.numerus_d++;
        }
        alioquin
        {
            si (ordinata.numerus_x >= VIII)
            {
                /* ultra octavum: in stivam, magnitudine et
                 * ordinatione NATURALI (Apple AAPCS64) - verba
                 * trampolino data octetim implentur */
                memoriae_index mag = (memoriae_index)
                    (_latitudo_typi(typus) / 8);

                octeti_stivae = (octeti_stivae + mag - I) & ~(mag - I);
                si (octeti_stivae + mag > magnitudo(stiva))
                {
                    _vitium(m, "nativum: argumenta nimia");
                    redde FALSUM;
                }
                memcpy((i8*)stiva + octeti_stivae, &argumenta[k], mag);
                octeti_stivae += mag;
                perge;
            }
            ordinata.x[ordinata.numerus_x] = argumenta[k];
            ordinata.numerus_x++;
        }
    }
    si (octeti_stivae > ZEPHYRUM)
    {
        ordinata.stiva           = stiva;
        ordinata.numerus_stivae  = (s32)((octeti_stivae + VII) / VIII);
    }
    {
        Machinula* prior = _machinula_nativa;

        _machinula_nativa = m;
        fructus = officina_effugium_vocare(
            (vacuum*)(memoriae_index)introitus, &ordinata);
        _machinula_nativa = prior;
    }
    si (fructus.genus == EFFUGIUM_SALTUS)
    {
        _nativum_saltum_tractare(m, &fructus);
        redde FALSUM;
    }
    si (fructus.genus != EFFUGIUM_REDDITUM)
    {
        character nuntius[CXXVIII];

        si (fructus.signum_systematis == ZEPHYRUM)
        {
            _vitium(m, "nativum: effugium non paratum");
            redde FALSUM;
        }
        /* vitium in codice dorsi: tabulata restituuntur (positio
         * ut in halitu interpretato; nuntius machinulae severioris
         * differt - memoria nativa non probatur) */
        (vacuum)_nativum_tabulata_restituere(m, fructus.pc, fructus.fp,
            fructus.lr, NIHIL);
        si (fructus.stiva_exhausta)
        {
            /* recursio sine fine (aut tabulata nimis magna): stiva
             * hospitis exhausta, in stiva alterna capta - nominata,
             * ut "stiva vocationum exhausta" interpretata */
            _vitium(m, "stiva nativa exhausta");
            redde FALSUM;
        }
        sprintf(nuntius, "nativum: signum %d ad pc 0x%lx",
            (int)fructus.signum_systematis,
            (insignatus longus)fructus.pc);
        _vitium(m, nuntius);
        redde FALSUM;
    }
    si (reditus_octeti > ZEPHYRUM)
    {
        /* x0:x1 in locum vocantis, octetos exacte */
        si (!_memoriam_probare(m, reditus_inscriptio, reditus_octeti))
        {
            redde FALSUM;
        }
        si (reditus_membra > ZEPHYRUM)
        {
            /* HFA: d0 - d3 membratim (f32 in dimidio inferiore) */
            s32 v;

            per (v = ZEPHYRUM; v < reditus_membra; v++)
            {
                memcpy((i8*)(memoriae_index)reditus_inscriptio
                    + (memoriae_index)v * reditus_mag_membri,
                    &fructus.d[v], reditus_mag_membri);
            }
        }
        alioquin
        {
            memcpy((vacuum*)(memoriae_index)reditus_inscriptio,
                fructus.x, reditus_octeti);
        }
    }
    si (typus_reditus == MEDULLA_TYPUS_F64)
    {
        unio { i64 v; f64 f; } u;

        u.f           = fructus.d[ZEPHYRUM];
        *fructus_out  = u.v;
    }
    alioquin si (typus_reditus == MEDULLA_TYPUS_F32)
    {
        unio { i64 v; f64 f; } u;

        u.f           = fructus.d[ZEPHYRUM];
        *fructus_out  = u.v & (i64)0xFFFFFFFF;
    }
    alioquin si (typus_reditus >= ZEPHYRUM)
    {
        *fructus_out = _canonicum(fructus.x[ZEPHYRUM], typus_reditus);
    }
    redde VERUM;
}

b32
machinula_nativum_ponere (
    Machinula* m,
       chorda  titulus_functionis,
       vacuum* introitus)
{
                         s32  index;
    constans ConexioSymbolum* symbolum;
           ConexioDescriptor* descriptor;

    si (m == NIHIL || introitus == NIHIL)
    {
        redde FALSUM;
    }
    index = conexio_symbolum_quaerere(m->conexio, titulus_functionis);
    si (index < ZEPHYRUM)
    {
        redde FALSUM;
    }
    symbolum = conexio_symbolum_obtinere(m->conexio, index);
    si (symbolum->genus != CONEXIO_SYMBOLUM_FUNCTIO)
    {
        redde FALSUM;
    }
    /* signum in situ (ut aedificata): inscriptio descriptoris, iam
     * in relocationibus sarcita, immota manet */
    descriptor          = (ConexioDescriptor*)symbolum->sedes;
    descriptor->signum  = CONEXIO_SIGNUM_NATIVUM;
    descriptor->index   = (s64)(memoriae_index)introitus;
    redde VERUM;
}

/* tergum nativum (officina_dorsum) arm64 solum emittit: in alio
 * hospite codex scriptus exsequi non posset */
interior b32
_hospes_arm64 (vacuum)
{
#if defined(__aarch64__) || defined(__arm64__)
    redde VERUM;
#else
    redde FALSUM;
#endif
}

b32
machinula_nativum_compilare (
    Machinula* m,
       chorda  titulus_functionis,
       chorda* causa_out)
{
                           s32  index;
      constans ConexioSymbolum* symbolum;
    constans ConexioDescriptor* descriptor;
                           s32  functio_index;
                        vacuum* introitus;

    si (causa_out != NIHIL)
    {
        causa_out->datum    = NIHIL;
        causa_out->mensura  = ZEPHYRUM;
    }
    si (m == NIHIL)
    {
        redde FALSUM;
    }
    si (!_hospes_arm64())
    {
        si (causa_out != NIHIL)
        {
            *causa_out = chorda_ex_literis(
                "hospes non arm64 (tergum nativum arm64 solum emittit)",
                m->piscina);
        }
        redde FALSUM;
    }
    index = conexio_symbolum_quaerere(m->conexio, titulus_functionis);
    si (index < ZEPHYRUM)
    {
        si (causa_out != NIHIL)
        {
            *causa_out = chorda_ex_literis("functio ignota",
                m->piscina);
        }
        redde FALSUM;
    }
    symbolum = conexio_symbolum_obtinere(m->conexio, index);
    si (symbolum->genus != CONEXIO_SYMBOLUM_FUNCTIO)
    {
        si (causa_out != NIHIL)
        {
            *causa_out = chorda_ex_literis("symbolum non functio",
                m->piscina);
        }
        redde FALSUM;
    }
    descriptor = symbolum->sedes;
    si (descriptor->signum == CONEXIO_SIGNUM_NATIVUM)
    {
        redde VERUM;   /* iam nativa */
    }
    si (!officina_effugium_parare(m->piscina, causa_out))
    {
        redde FALSUM;
    }
    si (m->dorsum == NIHIL)
    {
        m->dorsum = officina_dorsum_creare(m->piscina, m->conexio,
            officina_effugium_area());
        si (m->dorsum == NIHIL)
        {
            si (causa_out != NIHIL)
            {
                *causa_out = chorda_ex_literis(
                    "dorsum creari nequit", m->piscina);
            }
            redde FALSUM;
        }
    }
    functio_index = (s32)descriptor->index;
    si (!officina_dorsum_compilare(m->dorsum, functio_index,
            causa_out))
    {
        redde FALSUM;
    }
    introitus = officina_dorsum_introitus(m->dorsum, functio_index);
    si (introitus == NIHIL)
    {
        redde FALSUM;
    }
    /* clausura: omnis functio quam dorsum compilavit (haec et vocatae
     * eius) nativa fit - vocantes interpretati quoque eam adhibent */
    {
        i32 numerus_symbolorum = conexio_numerus_symbolorum(m->conexio);
        i32 g;

        per (g = ZEPHYRUM; g < numerus_symbolorum; g++)
        {
            constans ConexioSymbolum* membrum =
                conexio_symbolum_obtinere(m->conexio, (s32)g);
            ConexioDescriptor* d = (ConexioDescriptor*)membrum->sedes;
                       vacuum* locus;

            si (   membrum->genus != CONEXIO_SYMBOLUM_FUNCTIO
                || d              == NIHIL
                || d->signum      != CONEXIO_SIGNUM_INTERPRETATUM)
            {
                perge;
            }
            locus = officina_dorsum_introitus(m->dorsum, (s32)d->index);
            si (locus != NIHIL)
            {
                d->signum  = CONEXIO_SIGNUM_NATIVUM;
                d->index   = (s64)(memoriae_index)locus;
            }
        }
    }
    redde VERUM;
}

/* verba argumentorum contra parametra functionis initialis. FALSUM +
 * halitus si numerus dispar */
interior b32
_argumenta_initii_probare (
                  Machinula* m,
    constans MedullaFunctio* functio,
                        s32  numerus)
{
    si (numerus != (s32)xar_numerus(functio->parametra))
    {
        _vitium(m, "initium: numerus argumentorum dispar");
        redde FALSUM;
    }
    redde VERUM;
}

/* argumenta NIHIL = parametra zephyro implentur; 'main' tunc
 * argumenta programmatis accipit, si posita sunt */
interior b32
_aperire_cum (
       Machinula* m,
          chorda  titulus_functionis,
    constans i64* argumenta,
             s32  numerus)
{
    i64 programmatis[II];
    b32 est_programma = argumenta == NIHIL
        && m->programmatis_vector != NIHIL
        && chorda_aequalis_literis(titulus_functionis, "main");

    si (est_programma)
    {
        programmatis[ZEPHYRUM]  = (i64)m->programmatis_numerus;
        programmatis[I]         = (i64)(memoriae_index)
            m->programmatis_vector;
    }
    /* status purgatus - aperire iterabile */
    xar_truncare(m->tabulata, ZEPHYRUM);
    m->tabulatum_summum         = NIHIL;
    m->stiva_cursor             = ZEPHYRUM;
    m->currens                  = VERUM;
    m->halitus_genus            = MACHINULA_BENE;
    m->halitus_codex            = ZEPHYRUM;
    m->halitus_nuntius.datum    = NIHIL;
    m->halitus_nuntius.mensura  = ZEPHYRUM;

    /* initium */
    {
        s32 index = conexio_symbolum_quaerere(m->conexio,
            titulus_functionis);
           constans ConexioSymbolum* symbolum;
         constans ConexioDescriptor* descriptor;
        constans ConexioFunctioNexa* nexa;

        si (index < ZEPHYRUM)
        {
            _vitium(m, "initium: functio non inventa");
        }
        alioquin
        {
            symbolum = conexio_symbolum_obtinere(m->conexio, index);
            si (symbolum->genus != CONEXIO_SYMBOLUM_FUNCTIO)
            {
                _vitium(m, "initium: non functio");
            }
            alioquin
            {
                descriptor = symbolum->sedes;
                si (descriptor->signum == CONEXIO_SIGNUM_NATIVUM)
                {
                    /* principalis nativa: statim perficitur
                     * (parametra zephyro, ut interpretata); typus
                     * reditus ex definitore symboli - index
                     * descriptoris iam introitus est */
                    constans MedullaModulus* modulus = _modulum(m,
                        symbolum->modulus_index);
                    constans MedullaFunctio* functio  = NIHIL;
                                        i64  fructus   =
                                            ZEPHYRUM;

                    si (   modulus                 != NIHIL
                        && symbolum->index_localis >= ZEPHYRUM
                        && symbolum->index_localis
                            < (s32)xar_numerus(modulus->functiones))
                    {
                        functio = *(MedullaFunctio**)xar_obtinere(
                            modulus->functiones,
                            (i32)symbolum->index_localis);
                    }
                    si (functio == NIHIL)
                    {
                        _vitium(m, "initium: nativa sine definitore");
                    }
                    alioquin si (   argumenta == NIHIL
                                 || _argumenta_initii_probare(m,
                                        functio, numerus))
                    {
                        MedullaTypusLiminis typi[ARGUMENTA_MAXIMA];
                                        s32 k;

                        si (est_programma)
                        {
                            argumenta  = programmatis;
                            numerus    =
                                xar_numerus(functio->parametra) < II
                                ? (s32)xar_numerus(functio->parametra)
                                : II;
                        }
                        per (k = ZEPHYRUM; k < numerus
                            && k < (s32)ARGUMENTA_MAXIMA; k++)
                        {
                            typi[k] = ((constans MedullaParametrum*)
                                xar_obtinere(functio->parametra,
                                    (i32)k))->limen;
                        }
                        si (numerus > (s32)ARGUMENTA_MAXIMA)
                        {
                            _vitium(m, "initium: argumenta nimia");
                        }
                        alioquin si (_nativum_vocare(m,
                                     descriptor->index, typi, argumenta,
                                     numerus, FALSUM,
                                     functio->typus_reditus, &fructus))
                        {
                            _halitum_ponere(m, MACHINULA_BENE,
                                (s64)fructus, NIHIL);
                        }
                    }
                    redde FALSUM;   /* iam finita - non gradibilis */
                }
                nexa = conexio_functionem_obtinere(m->conexio,
                    descriptor->index);
                si (   argumenta == NIHIL
                    || _argumenta_initii_probare(m, nexa->functio,
                           numerus))
                {
                    /* impellere parametra declarata sola implet: main
                     * sine parametris argumenta neglegit */
                    (vacuum)_tabulatum_impellere(m, nexa->functio,
                        &m->planae[descriptor->index],
                        nexa->modulus_index, -I,
                        est_programma ? programmatis : argumenta,
                        est_programma ? II : numerus);
                }
            }
        }
    }

    redde m->currens;
}

b32
machinula_aperire (
    Machinula* m,
       chorda  titulus_functionis)
{
    redde _aperire_cum(m, titulus_functionis, NIHIL, ZEPHYRUM);
}

b32
machinula_argumenta_programmatis_ponere (
                      Machinula* m,
                            i32  numerus,
    constans character* constans* argumenta)
{
     character** vector;
           i32   i;

    si (m == NIHIL || argumenta == NIHIL)
    {
        redde FALSUM;
    }
    vector = (character**)regio_globalia_allocare(m->regio,
        ((memoriae_index)numerus + I) * magnitudo(character*), XVI);
    si (vector == NIHIL)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        memoriae_index mensura = strlen(argumenta[i]) + I;

        vector[i] = (character*)regio_globalia_allocare(m->regio,
            mensura, I);
        si (vector[i] == NIHIL)
        {
            redde FALSUM;
        }
        memcpy(vector[i], argumenta[i], mensura);
    }
    vector[numerus]          = NIHIL;
    m->programmatis_numerus  = numerus;
    m->programmatis_vector   = vector;
    redde VERUM;
}

/* instructio UNA - corpus ansae dispensationis extractum (M3 chunk
 * 4; indentatio corporis ex ansa originali servata). VERUM =
 * pergendum. Pausa (punctum tactum) currens exstinguit positione
 * INTACTA - resumptio per pergere. */
b32
machinula_gradus (Machinula* m)
{
    i64 argumenta[ARGUMENTA_MAXIMA];

    si (m == NIHIL)
    {
        redde FALSUM;
    }
    /* resumptio ex pausa IN GRADU (inventum vectis M3): gressus a
     * statu pausato = exsecutio instructionis sub puncto
     * (restitue-grade-repone), tum status currens. pergere = ansa
     * super gradus - sedes resumptionis UNA. */
    si (   m->halitus_genus == MACHINULA_PAUSA && !m->currens
        && xar_numerus(m->tabulata) > ZEPHYRUM)
    {
               Tabulatum* t              = m->tabulatum_summum;
                     s32  functio_index  = (s32)(t->plana - m->planae);
                     i32  sedes          = t->instructio;
        MachinulaPunctum* punctum = _punctum_invenire(m,
            functio_index, sedes);

        m->currens        = VERUM;
        m->halitus_genus  = MACHINULA_BENE;
        m->halitus_codex  = ZEPHYRUM;
        si (punctum != NIHIL)
        {
            b32 pergendum;

            m->planae[functio_index].instructiones[sedes].op =
                punctum->op_originalis;
            pergendum = machinula_gradus(m);
            m->planae[functio_index].instructiones[sedes].op =
                (s32)MACHINULA_OP_PAUSA;
            redde pergendum;
        }
    }
    si (!m->currens)
    {
        redde FALSUM;
    }
    {
                         Tabulatum* t      =
                             m->tabulatum_summum;
             constans FunctioPlana* plana  = t->plana;
        constans MedullaInstructio* instructio;
                               s32  op;

        si (t->instructio >= plana->numerus)
        {
            _vitium(m, "fluxus extra bloccum");
            redde FALSUM;
        }
        instructio  = &plana->instructiones[t->instructio];
        op          = instructio->op;

        /* anulus + numeratores (semper) */
        {
            AnulusFigura* figura =
                &m->anulus[m->anulus_cursor & (i64)ANULUS_LARVA];

            figura->functio        = t->functio;
            figura->plana          = plana;
            figura->modulus_index  = t->modulus_index;
            figura->instructio     = t->instructio;
            m->anulus_cursor       += I;
        }
        m->numeri_op[op]        += I;
        m->summa_instructionum  += I;

        commutatio (op)
        {
        casus MEDULLA_OP_MOVERE:
            t->registra[instructio->destinatio] = _canonicum(
                _valor_operandi(m, t, &instructio->a,
                    instructio->typus), instructio->typus);
            t->instructio += I;
            frange;

        casus MEDULLA_OP_ADDERE:
        casus MEDULLA_OP_SUBTRAHERE:
        casus MEDULLA_OP_MULTIPLICARE:
        casus MEDULLA_OP_DIVIDERE:
        casus MEDULLA_OP_RESIDUUM:
        {
            s32 typus = instructio->typus;
            i64 a = _valor_canonicus(m, t, &instructio->a, typus);
            i64 b = _valor_canonicus(m, t, &instructio->b, typus);
            i64 fructus = ZEPHYRUM;

            si (typus == MEDULLA_TYPUS_F64)
            {
                f64 fa = _f64_de_verbo(a);
                f64 fb = _f64_de_verbo(b);
                f64 fr = 0.0;

                commutatio (op)
                {
                casus MEDULLA_OP_ADDERE:       fr = fa + fb; frange;
                casus MEDULLA_OP_SUBTRAHERE:   fr = fa - fb; frange;
                casus MEDULLA_OP_MULTIPLICARE: fr = fa * fb; frange;
                ordinarius:                    fr = fa / fb; frange;
                }
                fructus = _verbum_de_f64(fr);
            }
            alioquin si (typus == MEDULLA_TYPUS_F32)
            {
                f32 fa = _f32_de_verbo(a);
                f32 fb = _f32_de_verbo(b);
                f32 fr = 0.0f;

                commutatio (op)
                {
                casus MEDULLA_OP_ADDERE:       fr = fa + fb; frange;
                casus MEDULLA_OP_SUBTRAHERE:   fr = fa - fb; frange;
                casus MEDULLA_OP_MULTIPLICARE: fr = fa * fb; frange;
                ordinarius:                    fr = fa / fb; frange;
                }
                fructus = _verbum_de_f32(fr);
            }
            alioquin si (   op == MEDULLA_OP_DIVIDERE
                         || op == MEDULLA_OP_RESIDUUM)
            {
                si (b == ZEPHYRUM)
                {
                    _vitium(m, "divisio per zephyrum");
                    frange;
                }
                si (_typus_signatus(typus))
                {
                    s64 sa = (s64)a;
                    s64 sb = (s64)b;

                    /* minimum / -1 (et residuum): C mores indefinitos
                     * dicit - halitus. Minimum TYPI: verba canonica
                     * signo extensa sunt, ergo s32 minimum suum habet
                     * (olim LXIV solum probabatur; s32 tacite
                     * involvebat - 2026-11-13). s8/s16: C ante
                     * divisionem in int promovet, nullus superfluxus */
                    si (   sb == (s64)-I
                        && (   sa == (s64)((i64)I << 63)
                            || (   typus == MEDULLA_TYPUS_S32
                                && sa == -(s64)0x80000000L)))
                    {
                        _vitium(m, "divisio: superfluxus");
                        frange;
                    }
                    fructus = (op == MEDULLA_OP_DIVIDERE)
                        ? (i64)(sa / sb) : (i64)(sa % sb);
                }
                alioquin
                {
                    fructus = (op == MEDULLA_OP_DIVIDERE)
                        ? a / b : a % b;
                }
                fructus = _canonicum(fructus, typus);
            }
            alioquin
            {
                commutatio (op)
                {
                casus MEDULLA_OP_ADDERE:       fructus = a + b; frange;
                casus MEDULLA_OP_SUBTRAHERE:   fructus = a - b; frange;
                ordinarius:                    fructus = a * b; frange;
                }
                fructus = _canonicum(fructus, typus);
            }
            si (m->currens)
            {
                t->registra[instructio->destinatio]  = fructus;
                t->instructio                        += I;
            }
            frange;
        }

        casus MEDULLA_OP_NEGARE:
        {
            s32 typus  = instructio->typus;
            i64 a      = _valor_operandi(m, t, &instructio->a, typus);

            si (typus == MEDULLA_TYPUS_F64)
            {
                t->registra[instructio->destinatio] =
                    _verbum_de_f64(-_f64_de_verbo(a));
            }
            alioquin si (typus == MEDULLA_TYPUS_F32)
            {
                t->registra[instructio->destinatio] =
                    _verbum_de_f32(-_f32_de_verbo(a));
            }
            alioquin
            {
                t->registra[instructio->destinatio] = _canonicum(
                    (i64)ZEPHYRUM - a, typus);
            }
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_ET:
        casus MEDULLA_OP_VEL:
        casus MEDULLA_OP_AUT:
        {
            s32 typus  = instructio->typus;
            i64 a      = _valor_operandi(m, t, &instructio->a, typus);
            i64 b      = _valor_operandi(m, t, &instructio->b, typus);
            i64 fructus;

            si (op == MEDULLA_OP_ET)
            {
                fructus = a & b;
            }
            alioquin si (op == MEDULLA_OP_VEL)
            {
                fructus = a | b;
            }
            alioquin
            {
                fructus = a ^ b;
            }
            t->registra[instructio->destinatio] = _canonicum(
                fructus, typus);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_COMPLEMENTUM:
        {
            s32 typus  = instructio->typus;
            i64 a      = _valor_operandi(m, t, &instructio->a, typus);

            t->registra[instructio->destinatio] = _canonicum(~a,
                typus);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_SINISTRORSUM:
        casus MEDULLA_OP_DEXTRORSUM:
        {
            s32 typus  = instructio->typus;
            i64 a      = _valor_canonicus(m, t, &instructio->a, typus);
            i64 b = _valor_operandi(m, t, &instructio->b,
                MEDULLA_TYPUS_S32);
            i64 n = b & (i64)(_latitudo_typi(typus) - I);
            i64 fructus;

            si (op == MEDULLA_OP_SINISTRORSUM)
            {
                fructus = a << n;
            }
            alioquin si (_typus_signatus(typus))
            {
                fructus = (i64)((s64)a >> n);   /* arithmeticum */
            }
            alioquin
            {
                fructus = a >> n;               /* logicum */
            }
            t->registra[instructio->destinatio] = _canonicum(
                fructus, typus);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_AEQUALIS:
        casus MEDULLA_OP_INAEQUALIS:
        casus MEDULLA_OP_MINOR:
        casus MEDULLA_OP_MINOR_AEQUALIS:
        casus MEDULLA_OP_MAIOR:
        casus MEDULLA_OP_MAIOR_AEQUALIS:
        {
            s32 typus = instructio->typus;
            i64 a = _valor_canonicus(m, t, &instructio->a, typus);
            i64 b = _valor_canonicus(m, t, &instructio->b, typus);
            b32 verum_est = FALSUM;

            si (   typus == MEDULLA_TYPUS_F64
                || typus == MEDULLA_TYPUS_F32)
            {
                f64 fa = (typus == MEDULLA_TYPUS_F32)
                    ? (f64)_f32_de_verbo(a) : _f64_de_verbo(a);
                f64 fb = (typus == MEDULLA_TYPUS_F32)
                    ? (f64)_f32_de_verbo(b) : _f64_de_verbo(b);

                commutatio (op)
                {
                casus MEDULLA_OP_AEQUALIS:
                    verum_est = (b32)(fa == fb); frange;
                casus MEDULLA_OP_INAEQUALIS:
                    verum_est = (b32)(fa != fb); frange;
                casus MEDULLA_OP_MINOR:
                    verum_est = (b32)(fa < fb); frange;
                casus MEDULLA_OP_MINOR_AEQUALIS:
                    verum_est = (b32)(fa <= fb); frange;
                casus MEDULLA_OP_MAIOR:
                    verum_est = (b32)(fa > fb); frange;
                ordinarius:
                    verum_est = (b32)(fa >= fb); frange;
                }
            }
            alioquin si (_typus_signatus(typus))
            {
                s64 sa = (s64)a;
                s64 sb = (s64)b;

                commutatio (op)
                {
                casus MEDULLA_OP_AEQUALIS:
                    verum_est = (b32)(sa == sb); frange;
                casus MEDULLA_OP_INAEQUALIS:
                    verum_est = (b32)(sa != sb); frange;
                casus MEDULLA_OP_MINOR:
                    verum_est = (b32)(sa < sb); frange;
                casus MEDULLA_OP_MINOR_AEQUALIS:
                    verum_est = (b32)(sa <= sb); frange;
                casus MEDULLA_OP_MAIOR:
                    verum_est = (b32)(sa > sb); frange;
                ordinarius:
                    verum_est = (b32)(sa >= sb); frange;
                }
            }
            alioquin
            {
                commutatio (op)
                {
                casus MEDULLA_OP_AEQUALIS:
                    verum_est = (b32)(a == b); frange;
                casus MEDULLA_OP_INAEQUALIS:
                    verum_est = (b32)(a != b); frange;
                casus MEDULLA_OP_MINOR:
                    verum_est = (b32)(a < b); frange;
                casus MEDULLA_OP_MINOR_AEQUALIS:
                    verum_est = (b32)(a <= b); frange;
                casus MEDULLA_OP_MAIOR:
                    verum_est = (b32)(a > b); frange;
                ordinarius:
                    verum_est = (b32)(a >= b); frange;
                }
            }
            t->registra[instructio->destinatio] =
                verum_est ? (i64)I : (i64)ZEPHYRUM;
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_EXTENDERE:
            t->registra[instructio->destinatio] = _canonicum(
                _valor_operandi(m, t, &instructio->a,
                    instructio->typus), instructio->typus);
            t->instructio += I;
            frange;

        casus MEDULLA_OP_AMPUTARE:
            t->registra[instructio->destinatio] = _canonicum(
                _valor_operandi(m, t, &instructio->a,
                    instructio->typus), instructio->typus_secundus);
            t->instructio += I;
            frange;

        casus MEDULLA_OP_FLUITARE:
        {
            i64 a = _valor_canonicus(m, t, &instructio->a,
                instructio->typus);
            f64 valor;

            si (_typus_signatus(instructio->typus))
            {
                valor = (f64)(s64)a;
            }
            alioquin
            {
                valor = (f64)a;
            }
            si (instructio->typus_secundus == MEDULLA_TYPUS_F32)
            {
                /* rotundatio UNA ex integro (lex C): per f64 bis
                 * rotundaretur (s64 magnum aliud f32 daret) */
                t->registra[instructio->destinatio] =
                    _verbum_de_f32(_typus_signatus(instructio->typus)
                        ? (f32)(s64)a : (f32)a);
            }
            alioquin
            {
                t->registra[instructio->destinatio] =
                    _verbum_de_f64(valor);
            }
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_INTEGRARE:
        {
            i64 a = _valor_operandi(m, t, &instructio->a,
                instructio->typus);
            f64 valor = (instructio->typus == MEDULLA_TYPUS_F32)
                ? (f64)_f32_de_verbo(a) : _f64_de_verbo(a);
            i64 fructus;

            si (_typus_signatus(instructio->typus_secundus))
            {
                fructus = (i64)(s64)valor;
            }
            alioquin
            {
                fructus = (i64)valor;
            }
            t->registra[instructio->destinatio] = _canonicum(
                fructus, instructio->typus_secundus);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_DILATARE:
            t->registra[instructio->destinatio] = _verbum_de_f64(
                (f64)_f32_de_verbo(_valor_operandi(m, t,
                    &instructio->a, MEDULLA_TYPUS_F32)));
            t->instructio += I;
            frange;

        casus MEDULLA_OP_ARTARE:
            t->registra[instructio->destinatio] = _verbum_de_f32(
                (f32)_f64_de_verbo(_valor_operandi(m, t,
                    &instructio->a, MEDULLA_TYPUS_F64)));
            t->instructio += I;
            frange;

        casus MEDULLA_OP_LEGERE:
        {
            i64 inscriptio = _valor_operandi(m, t, &instructio->a,
                MEDULLA_TYPUS_I64);
                       s32 typus = instructio->typus;
            memoriae_index latitudo = (memoriae_index)
                (_latitudo_typi(typus) / 8);
            i64 verbum = ZEPHYRUM;

            si (!_memoriam_probare(m, inscriptio, latitudo))
            {
                frange;
            }
            memcpy(&verbum, (constans vacuum*)(memoriae_index)
                inscriptio, latitudo);
            t->registra[instructio->destinatio] = _canonicum(
                verbum, typus);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_SCRIBERE:
        {
            i64 inscriptio = _valor_operandi(m, t, &instructio->a,
                MEDULLA_TYPUS_I64);
                       s32 typus = instructio->typus;
            memoriae_index latitudo = (memoriae_index)
                (_latitudo_typi(typus) / 8);
            i64 verbum = _valor_operandi(m, t, &instructio->b,
                typus);

            si (!_memoriam_probare(m, inscriptio, latitudo))
            {
                frange;
            }
            memcpy((vacuum*)(memoriae_index)inscriptio, &verbum,
                latitudo);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_ARCA:
        {
            /* locellus staticus (M5 E14): offset in congelatione
             * computatum, regio in impulsu tabulati - nullus
             * motus cursoris hic */
            s32 offset = (plana->arcae_offset != NIHIL)
                ? plana->arcae_offset[t->instructio] : -I;

            si (offset < ZEPHYRUM)
            {
                _vitium(m, "arca sine magnitudine immediata");
                frange;
            }
            t->registra[instructio->destinatio] =
                (i64)(memoriae_index)(m->stiva_basis
                    + t->basis_arcarum + (memoriae_index)offset);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_LOCUS:
        {
            s32 globale = conexio_symbolum_globale(m->conexio,
                t->modulus_index, instructio->a.datum.index);
            constans ConexioSymbolum* symbolum;

            si (globale < ZEPHYRUM)
            {
                _vitium(m, "locus: symbolum insanum");
                frange;
            }
            symbolum = conexio_symbolum_obtinere(m->conexio,
                globale);
            t->registra[instructio->destinatio] =
                (i64)(memoriae_index)symbolum->sedes;
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_COPIA:
        {
            i64 finis = _valor_operandi(m, t, &instructio->a,
                MEDULLA_TYPUS_I64);
            i64 fons = _valor_operandi(m, t, &instructio->b,
                MEDULLA_TYPUS_I64);
            memoriae_index mag = (memoriae_index)_valor_operandi(m,
                t, &instructio->c, MEDULLA_TYPUS_I64);

            si (   !_memoriam_probare(m, finis, mag)
                || !_memoriam_probare(m, fons, mag))
            {
                frange;
            }
            memmove((vacuum*)(memoriae_index)finis,
                (constans vacuum*)(memoriae_index)fons, mag);
            t->instructio += I;
            frange;
        }

        casus MEDULLA_OP_SALIRE:
            si ((i32)instructio->a.datum.index
                >= plana->blocci_numerus)
            {
                _vitium(m, "fluxus extra bloccum");
                frange;
            }
            t->instructio =
                plana->blocci_initia[instructio->a.datum.index];
            frange;

        casus MEDULLA_OP_RAMUS:
        {
            i64 conditio = _valor_operandi(m, t, &instructio->a,
                MEDULLA_TYPUS_I64);
            s32 scopus = (conditio != ZEPHYRUM)
                ? instructio->b.datum.index
                : instructio->c.datum.index;

            si ((i32)scopus >= plana->blocci_numerus)
            {
                _vitium(m, "fluxus extra bloccum");
                frange;
            }
            t->instructio = plana->blocci_initia[scopus];
            frange;
        }

        casus MEDULLA_OP_REDDE:
        {
            i64 verbum      = ZEPHYRUM;
            s32 destinatio  = t->destinatio_vocantis;
            b32 valorem_habet =
                (b32)(instructio->a.genus
                    != MEDULLA_OPERANDUM_NIHIL);

            si (valorem_habet)
            {
                /* valor reditus canonicus per typum signaturae -
                 * symmetria cum parametris (vide _tabulatum_addere) */
                verbum = _valor_canonicus(m, t, &instructio->a,
                    t->functio->typus_reditus);
            }
            /* tabulatum solvere */
            m->stiva_cursor = t->basis_stivae;
            si (t->series == m->revocatio_series)
            {
                /* tabulatum ab aedificato revocatum: valor
                 * aedificato, non registro vocantis */
                m->revocatio_fructus  = verbum;
                m->revocatio_series   = ZEPHYRUM;
                (vacuum)xar_removere_ultimum(m->tabulata);
                m->tabulatum_summum = xar_obtinere(m->tabulata,
                    (i32)xar_numerus(m->tabulata) - I);
                frange;
            }
            si (xar_numerus(m->tabulata) == I)
            {
                _halitum_ponere(m, MACHINULA_BENE, (s64)verbum,
                    NIHIL);
                frange;
            }
            (vacuum)xar_removere_ultimum(m->tabulata);
            m->tabulatum_summum = xar_obtinere(m->tabulata,
                (i32)xar_numerus(m->tabulata) - I);
            si (destinatio >= ZEPHYRUM && valorem_habet)
            {
                m->tabulatum_summum->registra[destinatio] = verbum;
            }
            frange;
        }

        casus MEDULLA_OP_VOCARE:
        {
            constans ConexioDescriptor* descriptor = NIHIL;
            s32 numerus_argumentorum = instructio->extra_numerus;
            s32 k;

            si (instructio->a.genus == MEDULLA_OPERANDUM_SYMBOLUM)
            {
                s32 globale = conexio_symbolum_globale(m->conexio,
                    t->modulus_index, instructio->a.datum.index);
                constans ConexioSymbolum* symbolum;

                si (globale < ZEPHYRUM)
                {
                    _vitium(m, "vocatio: symbolum insanum");
                    frange;
                }
                symbolum = conexio_symbolum_obtinere(m->conexio,
                    globale);
                si (   symbolum->genus != CONEXIO_SYMBOLUM_FUNCTIO
                    && symbolum->genus != CONEXIO_SYMBOLUM_DECIPULA)
                {
                    _vitium(m, "vocatio: non functio");
                    frange;
                }
                descriptor = symbolum->sedes;
            }
            alioquin
            {
                i64 inscriptio = _valor_operandi(m, t,
                    &instructio->a, MEDULLA_TYPUS_I64);

                si (!_memoriam_probare(m, inscriptio,
                        magnitudo(ConexioDescriptor)))
                {
                    frange;
                }
                descriptor = (constans ConexioDescriptor*)
                    (memoriae_index)inscriptio;
                si (   descriptor->signum
                        != CONEXIO_SIGNUM_INTERPRETATUM
                    && descriptor->signum != CONEXIO_SIGNUM_DECIPULA
                    && descriptor->signum
                        != CONEXIO_SIGNUM_AEDIFICATUM
                    && descriptor->signum != CONEXIO_SIGNUM_NATIVUM)
                {
                    _vitium(m,
                        "vocatio per monstratorem insanum");
                    frange;
                }
            }

            si (numerus_argumentorum > (s32)ARGUMENTA_MAXIMA)
            {
                _vitium(m, "vocatio: argumenta nimia");
                frange;
            }
            {
                /* typus argumenti: LOCUS VOCATIONIS primum (B4 -
                 * aggregata = inscriptio i64); typus ignotus
                 * (fabrica vetus) -> PARAMETRI vocati ubi nota
                 * (litera f32 ut IMMEDIATUM_F sub S64 figuram f64
                 * pareret - dimidium falsum in parametro f32;
                 * inventum nuntium EXITUS-1). Ignota (aedificata/
                 * decipulae/argumenta supra parametra) -> S64 ut
                 * ante (promotiones variadicae: f64 recte). */
                constans MedullaFunctio* functio_nexae = NIHIL;

                si (descriptor->signum
                    == CONEXIO_SIGNUM_INTERPRETATUM)
                {
                    functio_nexae = conexio_functionem_obtinere(
                        m->conexio, descriptor->index)->functio;
                }
                per (k = ZEPHYRUM; k < numerus_argumentorum; k++)
                {
                    constans MedullaOperandum* operandum =
                        &plana->operanda[instructio->extra_index
                            + k];
                    s32 typus_argumenti = MEDULLA_TYPUS_S64;
                    s32 typus_loci = (plana->operanda_typi != NIHIL)
                        ? plana->operanda_typi[instructio->extra_index
                              + k].typus
                        : MEDULLA_TYPUS_NIHIL;

                    si (typus_loci == MEDULLA_TYPUS_AGGREGATUM)
                    {
                        typus_argumenti = MEDULLA_TYPUS_I64;
                    }
                    alioquin si (typus_loci >= ZEPHYRUM)
                    {
                        typus_argumenti = typus_loci;
                    }
                    alioquin si (   functio_nexae != NIHIL
                                 && k < (s32)xar_numerus(
                                 functio_nexae->parametra))
                    {
                        typus_argumenti =
                            ((constans MedullaParametrum*)
                                xar_obtinere(
                                    functio_nexae->parametra,
                                    (i32)k))->typus;
                    }
                    argumenta[k] = _valor_operandi(m, t, operandum,
                        typus_argumenti);
                }
            }
            si (!m->currens)
            {
                frange;   /* vitium in argumentis */
            }

            si (descriptor->signum == CONEXIO_SIGNUM_INTERPRETATUM)
            {
                constans ConexioFunctioNexa* nexa =
                    conexio_functionem_obtinere(m->conexio,
                        descriptor->index);

                t->instructio += I;   /* resumptio post redde */
                si (!_tabulatum_impellere(m, nexa->functio,
                        &m->planae[descriptor->index],
                        nexa->modulus_index, instructio->destinatio,
                        argumenta, numerus_argumentorum))
                {
                    frange;
                }
            }
            alioquin si (descriptor->signum == CONEXIO_SIGNUM_NATIVUM)
            {
                i64 fructus = ZEPHYRUM;

                /* resumptio post reditum ANTE vocationem ponitur, ut
                 * in vocatione interpretata: halitus in vocata
                 * tabulatum vocantis in eadem positione relinquit */
                t->instructio += I;
                si (!_nativum_vocare(m, descriptor->index,
                        (plana->operanda_typi != NIHIL)
                            ? &plana->operanda_typi[
                                instructio->extra_index]
                            : NIHIL,
                        argumenta, numerus_argumentorum,
                        instructio->argumenta_fixa >= ZEPHYRUM,
                        instructio->typus, &fructus))
                {
                    frange;   /* halitus iam positus */
                }
                si (instructio->destinatio >= ZEPHYRUM)
                {
                    t->registra[instructio->destinatio] = fructus;
                }
            }
            alioquin si (descriptor->signum
                         == CONEXIO_SIGNUM_AEDIFICATUM)
            {
                i64 fructus = ZEPHYRUM;

                si (!_aedificatum_vocare(m, descriptor->index,
                        argumenta, numerus_argumentorum, &fructus))
                {
                    frange;   /* halitus iam positus */
                }
                si (m->saltus_factus)
                {
                    /* longjmp: tabulata mutata, resumptio iam
                     * posita - t fortasse iam solutum */
                    m->saltus_factus = FALSUM;
                    frange;
                }
                si (instructio->destinatio >= ZEPHYRUM)
                {
                    t->registra[instructio->destinatio] =
                        _canonicum(fructus, instructio->typus);
                }
                t->instructio += I;
            }
            alioquin
            {
                constans chorda* titulus = conexio_decipulam_obtinere(
                    m->conexio, (s32)descriptor->index);
                character nuntius[CXXVIII];

                sprintf(nuntius, "decipula vocata: %.*s",
                    (titulus != NIHIL && titulus->mensura < C)
                        ? (int)titulus->mensura : ZEPHYRUM,
                    (titulus != NIHIL)
                        ? (constans character*)titulus->datum : "");
                _vitium(m, nuntius);
                m->halitus_genus = MACHINULA_DECIPULA;
            }
            frange;
        }

        casus MEDULLA_OP_SISTERE:
        {
            constans MedullaModulus* modulus = _modulum(m,
                t->modulus_index);
            constans chorda* causa = medulla_causam_obtinere(
                modulus, instructio->a.datum.index);

            _halitum_ponere(m, MACHINULA_SISTERE, I, NIHIL);
            si (causa != NIHIL)
            {
                m->halitus_nuntius = *causa;
            }
            frange;
        }

        casus MACHINULA_OP_FLUXUS_CUSTOS:
            /* sedes post bloccum non-terminatum (congelatio) -
             * semantica hodierna: cadere de fine blocci = vitium */
            _vitium(m, "fluxus extra bloccum");
            frange;

        casus MACHINULA_OP_PAUSA:
            /* punctum tactum - ANTE exsecutionem; positio manet;
             * resumptio per pergere (restitue-grade-repone) */
            _halitum_ponere(m, MACHINULA_PAUSA, ZEPHYRUM, NIHIL);
            frange;

        ordinarius:
            _vitium(m, "operatio ignota");
            frange;
        }
    }
    redde m->currens;
}

interior MachinulaPunctum*
_punctum_invenire (
    constans Machinula* m,
                   s32  functio_index,
                   i32  instructio)
{
    i32 numerus = xar_numerus(m->puncta);
    i32 i;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        MachinulaPunctum* punctum = xar_obtinere(m->puncta, i);

        si (   punctum->functio_index == functio_index
            && punctum->instructio    == instructio)
        {
            redde punctum;
        }
    }
    redde NIHIL;
}

b32
machinula_punctum_ponere (Machinula* m, s32 functio_index,
    i32 instructio)
{
    FunctioPlana* plana;

    si (   m                  == NIHIL || functio_index < ZEPHYRUM
        || (i32)functio_index >= m->planae_numerus)
    {
        redde FALSUM;
    }
    plana = &m->planae[functio_index];
    si (instructio >= plana->numerus)
    {
        redde FALSUM;
    }
    si (_punctum_invenire(m, functio_index, instructio) != NIHIL)
    {
        redde VERUM;   /* iam positum */
    }
    {
        MachinulaPunctum* punctum = xar_addere(m->puncta);

        si (punctum == NIHIL)
        {
            redde FALSUM;
        }
        punctum->functio_index  = functio_index;
        punctum->instructio     = instructio;
        punctum->op_originalis  = plana->instructiones[instructio].op;
        plana->instructiones[instructio].op =
            (s32)MACHINULA_OP_PAUSA;
    }
    redde VERUM;
}

b32
machinula_punctum_tollere (
    Machinula* m,
          s32  functio_index,
          i32  instructio)
{
    i32 numerus;
    i32 i;

    si (m == NIHIL)
    {
        redde FALSUM;
    }
    numerus = xar_numerus(m->puncta);
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        MachinulaPunctum* punctum = xar_obtinere(m->puncta, i);

        si (   punctum->functio_index == functio_index
            && punctum->instructio    == instructio)
        {
            m->planae[functio_index].instructiones[instructio].op =
                punctum->op_originalis;
            (vacuum)xar_removere_cum_ultimo(m->puncta, i);
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* M5b II.6b: REVOCATIO - aedificatum functionem per monstratorem
 * (descriptorem) vocat et fructum eius accipit. Interpretata:
 * tabulatum impellitur et gradus currunt donec ID tabulatum redit
 * (redde series agnoscit). Nativa et aedificata directe. FALSUM =
 * halitus positus (vitium in vocata, decipula, exit, longjmp extra
 * vocatam). Punctum pausae in vocata NON sistit (transitur): pausa
 * aedificatum hospitis in medio relinqueret.
 * Solum ab interpretata: codex nativus aedificata revocantia non
 * vocat (machinula_aedificatum_interpretis) - effugium vocationem
 * pendentem UNAM tenet. */
interior b32
_functionem_revocare (
              Machinula* m,
                    i64  inscriptio,
           constans i64* argumenta,
                    s32  numerus,
    constans character*  nuntius_saltus,
                    i64* fructus)
{
    constans ConexioDescriptor* descriptor;

    *fructus = ZEPHYRUM;
    si (!_memoriam_probare(m, inscriptio, magnitudo(ConexioDescriptor)))
    {
        redde FALSUM;
    }
    descriptor = (constans ConexioDescriptor*)
        (memoriae_index)inscriptio;
    si (descriptor->signum == CONEXIO_SIGNUM_INTERPRETATUM)
    {
        constans ConexioFunctioNexa* nexa =
            conexio_functionem_obtinere(m->conexio, descriptor->index);
        i64 prior = m->revocatio_series;
        i64 series;
        i32 profunditas;

        si (!_tabulatum_impellere(m, nexa->functio,
                &m->planae[descriptor->index], nexa->modulus_index,
                -I, argumenta, numerus))
        {
            redde FALSUM;
        }
        series               = m->tabulatum_summum->series;
        profunditas          = (i32)xar_numerus(m->tabulata);
        m->revocatio_series  = series;
        dum (m->revocatio_series == series)
        {
            si (!machinula_gradus(m))
            {
                si (   m->halitus_genus == MACHINULA_PAUSA
                    && xar_numerus(m->tabulata) > ZEPHYRUM)
                {
                    perge;   /* punctum transitur */
                }
                frange;
            }
            si (   m->revocatio_series == series
                && (   (i32)xar_numerus(m->tabulata) < profunditas
                    || ((constans Tabulatum*)xar_obtinere(m->tabulata,
                           profunditas - I))->series != series))
            {
                /* longjmp tabulatum exspectatum sustulit */
                _vitium(m, nuntius_saltus);
                frange;
            }
        }
        si (m->revocatio_series != ZEPHYRUM)
        {
            m->revocatio_series = prior;
            redde FALSUM;
        }
        m->revocatio_series  = prior;
        *fructus             = m->revocatio_fructus;
        redde VERUM;
    }
    si (descriptor->signum == CONEXIO_SIGNUM_NATIVUM)
    {
        MedullaTypusLiminis typi[ARGUMENTA_MAXIMA];
                        s32 k;

        si (numerus > (s32)ARGUMENTA_MAXIMA)
        {
            _vitium(m, "revocatio: argumenta nimia");
            redde FALSUM;
        }
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            typi[k].typus                = MEDULLA_TYPUS_I64;
            typi[k].magnitudo_octetorum  = ZEPHYRUM;
            typi[k].hfa_typus            = MEDULLA_TYPUS_NIHIL;
            typi[k].est_reditus          = FALSUM;
        }
        redde _nativum_vocare(m, descriptor->index, typi, argumenta,
            numerus, FALSUM, MEDULLA_TYPUS_S64, fructus);
    }
    si (descriptor->signum == CONEXIO_SIGNUM_AEDIFICATUM)
    {
        redde _aedificatum_vocare(m, descriptor->index, argumenta,
            numerus, fructus);
    }
    si (descriptor->signum == CONEXIO_SIGNUM_DECIPULA)
    {
        constans chorda* titulus = conexio_decipulam_obtinere(
            m->conexio, (s32)descriptor->index);
        character nuntius[CXXVIII];

        sprintf(nuntius, "decipula vocata: %.*s",
            (titulus != NIHIL && titulus->mensura < C)
                ? (int)titulus->mensura : ZEPHYRUM,
            (titulus != NIHIL)
                ? (constans character*)titulus->datum : "");
        _vitium(m, nuntius);
        m->halitus_genus = MACHINULA_DECIPULA;
        redde FALSUM;
    }
    _vitium(m, "vocatio per monstratorem insanum");
    redde FALSUM;
}

s32
machinula_pergere (
    Machinula* m)
{
    si (m == NIHIL)
    {
        redde MACHINULA_VITIUM;
    }
    si (m->modus > ZEPHYRUM)
    {
        i64 finis = m->summa_instructionum + m->modus;

        dum (machinula_gradus(m))
        {
            si (m->summa_instructionum >= finis)
            {
                _vitium(m, "modus instructionum superatus");
            }
        }
        redde m->halitus_genus;
    }
    /* resumptio ex pausa in gradu ipso vivit - ansa nuda */
    dum (machinula_gradus(m))
    {
    }
    redde m->halitus_genus;
}

vacuum
machinula_modum_ponere (
    Machinula* m,
          i64  instructiones)
{
    m->modus = instructiones;
}


/* ==================================================
 * Porta hospitis
 * ================================================== */

b32
machinula_portam_ponere (
         Machinula* m,
            chorda  titulus,
    MachinulaPorta  porta,
            vacuum* contextus)
{
                         s32  index;
    constans ConexioSymbolum* symbolum;
           ConexioDescriptor* descriptor;

    si (m == NIHIL || porta == NIHIL)
    {
        redde FALSUM;
    }
    index = conexio_symbolum_quaerere(m->conexio, titulus);
    si (index < ZEPHYRUM)
    {
        redde FALSUM;
    }
    symbolum = conexio_symbolum_obtinere(m->conexio, index);
    si (symbolum->genus != CONEXIO_SYMBOLUM_DECIPULA)
    {
        redde FALSUM;
    }
    descriptor          = (ConexioDescriptor*)symbolum->sedes;
    descriptor->signum  = CONEXIO_SIGNUM_AEDIFICATUM;
    descriptor->index   = (s64)machinula_aedificatum_quaerere(
        chorda_ex_literis(PORTAE_TITULUS, m->piscina));
    m->porta            = porta;
    m->porta_contextus  = contextus;
    redde VERUM;
}

vacuum
machinula_vitium_ponere (
             Machinula* m,
    constans character* nuntius)
{
    _vitium(m, nuntius);
}

b32
machinula_memoriam_legere (
         Machinula* m,
               i64  inscriptio,
            vacuum* finis,
    memoriae_index  numerus)
{
    si (!_octetos_probare(m, inscriptio, numerus))
    {
        redde FALSUM;
    }
    memcpy(finis, (constans vacuum*)(memoriae_index)inscriptio,
        numerus);
    redde VERUM;
}

b32
machinula_memoriam_scribere (
          Machinula* m,
                i64  inscriptio,
    constans vacuum* fons,
     memoriae_index  numerus)
{
    si (!_octetos_probare(m, inscriptio, numerus))
    {
        redde FALSUM;
    }
    memcpy((vacuum*)(memoriae_index)inscriptio, fons, numerus);
    redde VERUM;
}

constans character*
machinula_textum_legere (
    Machinula* m,
          i64  inscriptio)
{
    memoriae_index k;

    /* octetus quisque ante lectionem probatur: catena sine fine ad
     * finem regionis halitu sistitur */
    per (k = ZEPHYRUM; ; k++)
    {
        si (!_memoriam_probare(m, inscriptio + (i64)k, I))
        {
            redde NIHIL;
        }
        si (((constans character*)(memoriae_index)inscriptio)[k]
            == '\0')
        {
            redde (constans character*)(memoriae_index)inscriptio;
        }
    }
}

b32
machinula_locum_inspicere (
    constans Machinula* m,
                   i32  tabulatum_index,
                chorda* via_out,
                   i32* linea_out)
{
              constans Tabulatum*  t;
      constans MedullaInstructio*  instructio;
                   MedullaLineae** lineae;
                             i32   sedes;

    si (m == NIHIL)
    {
        redde FALSUM;
    }
    t = (constans Tabulatum*)xar_obtinere_s(m->tabulata,
        (s32)tabulatum_index);
    si (t == NIHIL || t->plana == NIHIL)
    {
        redde FALSUM;
    }
    /* tabulatum quod vocavit iam ad instructionem SEQUENTEM stat
     * (resumptio post redde): locus eius vocatio ipsa est */
    sedes = t->instructio;
    si (   tabulatum_index + I < xar_numerus(m->tabulata)
        && sedes > ZEPHYRUM)
    {
        sedes--;
    }
    si (sedes >= t->plana->numerus)
    {
        redde FALSUM;
    }
    instructio  = &t->plana->instructiones[sedes];
    lineae      = (MedullaLineae**)xar_obtinere_s(m->lineae_modulorum,
        t->modulus_index);
    redde instructio->origo != NIHIL && lineae != NIHIL
        && *lineae != NIHIL
        && medulla_lineam_quaerere(*lineae, instructio->origo, via_out,
               linea_out);
}

s64
machinula_halitus_codex (
    constans Machinula* machinula)
{
    si (machinula == NIHIL)
    {
        redde ZEPHYRUM;
    }
    redde machinula->halitus_codex;
}

i32
machinula_tabulata_numerus (
    constans Machinula* machinula)
{
    si (machinula == NIHIL)
    {
        redde ZEPHYRUM;
    }
    redde xar_numerus(machinula->tabulata);
}

b32
machinula_positionem_inspicere (
    constans Machinula* machinula,
                   i32  tabulatum_index,
                   s32* functio_index_out,
                   i32* instructio_out)
{
    constans Tabulatum* t;

    si (machinula == NIHIL)
    {
        redde FALSUM;
    }
    t = (constans Tabulatum*)xar_obtinere_s(machinula->tabulata,
        (s32)tabulatum_index);
    si (t == NIHIL)
    {
        redde FALSUM;
    }
    si (functio_index_out != NIHIL)
    {
        *functio_index_out = (s32)(t->plana - machinula->planae);
    }
    si (instructio_out != NIHIL)
    {
        *instructio_out = t->instructio;
    }
    redde VERUM;
}

b32
machinula_registrum_legere (
    constans Machinula* machinula,
                   i32  tabulatum_index,
                   i32  index_registri,
                   i64* valor_out)
{
    constans Tabulatum* t;

    si (machinula == NIHIL || valor_out == NIHIL)
    {
        redde FALSUM;
    }
    t = (constans Tabulatum*)xar_obtinere_s(machinula->tabulata,
        (s32)tabulatum_index);
    si (   t              == NIHIL
        || index_registri >= xar_numerus(t->functio->registra))
    {
        redde FALSUM;
    }
    *valor_out = t->registra[index_registri];
    redde VERUM;
}

b32
machinula_anulum_inspicere (constans Machinula* machinula,
    i32 retro_index, s32* functio_index_out, i32* instructio_out)
{
    /* index s64 (2026-07-17): retro ultra initium historiae in i64
     * volvebatur - custodia "< 0" mortua, salvatio fortuita per
     * ordines anuli zephyratos */
                      s64  index;
    constans AnulusFigura* figura;

    si (   machinula   == NIHIL
        || retro_index >= (i32)ANULUS_MENSURA)
    {
        redde FALSUM;
    }
    index = (s64)machinula->anulus_cursor - I - (s64)retro_index;
    si (index < ZEPHYRUM)
    {
        redde FALSUM;
    }
    figura = &machinula->anulus[(i64)index & (i64)ANULUS_LARVA];
    si (figura->functio == NIHIL)
    {
        redde FALSUM;
    }
    si (functio_index_out != NIHIL)
    {
        *functio_index_out =
            (s32)(figura->plana - machinula->planae);
    }
    si (instructio_out != NIHIL)
    {
        *instructio_out = figura->instructio;
    }
    redde VERUM;
}

interior MachinulaExitus
_currere_cum (
       Machinula* m,
          chorda  titulus_functionis,
    constans i64* argumenta,
             s32  numerus)
{
    MachinulaExitus exitus;

    memset(&exitus, ZEPHYRUM, magnitudo(MachinulaExitus));
    exitus.genus = MACHINULA_VITIUM;
    si (_aperire_cum(m, titulus_functionis, argumenta, numerus))
    {
        (vacuum)machinula_pergere(m);
    }
    si (m->halitus_genus != MACHINULA_BENE)
    {
        _relationem_imprimere(m);
    }
    exitus.genus    = m->halitus_genus;
    exitus.codex    = m->halitus_codex;
    exitus.nuntius  = m->halitus_nuntius;
    redde exitus;
}

MachinulaExitus
machinula_currere (
    Machinula* m,
       chorda  titulus_functionis)
{
    redde _currere_cum(m, titulus_functionis, NIHIL, ZEPHYRUM);
}

MachinulaExitus
machinula_currere_cum (
       Machinula* m,
          chorda  titulus_functionis,
    constans i64* argumenta,
             s32  numerus)
{
    i64 nullum = ZEPHYRUM;

    /* NIHIL intus "zephyro implenda" significat: hic numerus semper
     * probatur */
    redde _currere_cum(m, titulus_functionis,
        argumenta != NIHIL ? argumenta : &nullum, numerus);
}


/* ==================================================
 * Census
 * ================================================== */

i64
machinula_numerus_instructionum (
    constans Machinula* machinula)
{
    redde machinula->summa_instructionum;
}

i64
machinula_numerus_op (
    constans Machinula* machinula,
                   s32  op)
{
    si (op < ZEPHYRUM || op >= (s32)MEDULLA_OP_NUMERUS)
    {
        redde ZEPHYRUM;
    }
    redde machinula->numeri_op[op];
}

i32
machinula_numerus_instructionum_planarum (
    constans Machinula* machinula,
                   s32  functio_index)
{
    si (   machinula          == NIHIL || functio_index < ZEPHYRUM
        || (i32)functio_index >= machinula->planae_numerus)
    {
        redde ZEPHYRUM;
    }
    redde machinula->planae[functio_index].numerus;
}

i64
machinula_numerus_vocationum (
    constans Machinula* machinula)
{
    redde machinula->numerus_vocationum;
}

i64
machinula_numerus_aedificatorum (
    constans Machinula* machinula)
{
    redde machinula->numerus_aedificatorum;
}

memoriae_index
machinula_stiva_apex (
    constans Machinula* machinula)
{
    redde machinula->apex_stivae;
}
