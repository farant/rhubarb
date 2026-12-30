/* probatio_officina_machinula.c - Machinula: interpres (M2b)
 *
 * Fixturae per-familiam EXSECUTANTUR (omnes $main -> 42); halitus
 * honesti: sistere (causa), decipula (vocata), exit (aedificatum),
 * stiva exhausta (recursio infinita); numeratores. */

#include "postulata_posix.h"
#include "officina_systema_windows.h"
#include "officina_machinula.h"
#include "officina_medulla_textus.h"
#include "credo.h"
#include "filum.h"
#include "lectiones.h"

#ifndef _WIN32
#include <dirent.h>
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef _WIN32
#include <unistd.h>
#endif
#include <sys/stat.h>

interior chorda
_ch (
    constans character* literis)
{
    chorda c;
    unio { constans character* c; i8* m; } u;

    u.c        = literis;
    c.datum    = u.m;
    c.mensura  = (i32)strlen(literis);
    redde c;
}

interior chorda
_plagulam_legere (
               Piscina* piscina,
    constans character* via_partis)
{
    character via[CCLVI];
    FILE* plagula;
    chorda fructus;
    long longitudo;
    constans character* radix = getenv("RHUBARB_RADIX");

    fructus.datum    = NIHIL;
    fructus.mensura  = ZEPHYRUM;
    sprintf(via, "%s/%s", (radix != NIHIL) ? radix : ".",
        via_partis);
    plagula = lectiones_fopen(via, "rb");
    si (plagula == NIHIL)
    {
        redde fructus;
    }
    fseek(plagula, 0L, SEEK_END);
    longitudo = ftell(plagula);
    fseek(plagula, 0L, SEEK_SET);
    si (longitudo > 0L)
    {
        fructus.datum = (i8*)piscina_allocare(piscina,
            (memoriae_index)longitudo);
        si (   fructus.datum != NIHIL
            && fread(fructus.datum, I, (memoriae_index)longitudo,
                   plagula) == (memoriae_index)longitudo)
        {
            fructus.mensura = (i32)longitudo;
        }
        alioquin
        {
            fructus.datum = NIHIL;
        }
    }
    fclose(plagula);
    redde fructus;
}

/* textus -> machinula parata (regio/conexio recentes) */
interior Machinula*
_machinulam_parare (
    Piscina*  piscina,
     chorda   textus,
      Regio** regio_out)
{
               i32  linea_erroris = ZEPHYRUM;
    MedullaModulus* modulus = medulla_textum_legere(piscina, textus,
        &linea_erroris);
      Regio* regio;
    Conexio* conexio;

    si (modulus == NIHIL)
    {
        imprimere("FRACTA lectio (linea %d)\n", (int)linea_erroris);
        redde NIHIL;
    }
    regio    = regio_generare(piscina);
    conexio  = conexio_creare(piscina, regio);
    si (   !conexio_modulum_addere(conexio, modulus)
        || !conexio_nectere(conexio))
    {
        redde NIHIL;
    }
    *regio_out = regio;
    redde machinula_creare(piscina, conexio, regio);
}


/* ==================================================
 * PROBARE: fixturae per-familiam - omnes $main -> 42
 * ================================================== */

interior vacuum
_sectio_prima (
    CredoContextus* c)
{
    Piscina* piscina;

    /* semel in suita: sectiones in Windows omissae NOMINANTUR */
#ifdef _WIN32
    imprimere("OMISSA: sectiones 'aedificata directorii', 'aedificata "
        "directorii custodita', 'aedificata processuum', 'proles', "
        "'processus recusati' (aedificata POSIX in Windows absunt: "
        "opendir, symlink, setenv, fork, waitpid, kill)\n");
    imprimere("OMISSA: sectiones 'descriptores', 'descriptores "
        "recusati', 'sscanf', 'libc II' (fixurae POSIX "
        "descriptores.c et libc_altera.c - pipe, poll, fcntl, "
        "clock_gettime - variantem Windows non habent)\n");
    imprimere("OMISSUS: gradus 'mensura_superfluens' sectionis "
        "'qsort' (fixura 'unsigned long' declarat)\n");
#endif
    piscina = c->piscina;
    {
        constans character* fixturae[] = {
            "officina/probationes/fixa/machinula/arithmetica.medulla",
            "officina/probationes/fixa/machinula/bitalia.medulla",
            "officina/probationes/fixa/machinula/comparationes.medulla",
            "officina/probationes/fixa/machinula/conversiones.medulla",
            "officina/probationes/fixa/machinula/memoria.medulla",
            "officina/probationes/fixa/machinula/fluxus.medulla",
            "officina/probationes/fixa/machinula/vocationes.medulla",
            "officina/probationes/fixa/machinula/data.medulla",
            "officina/probationes/fixa/machinula/sistere.medulla",
            "officina/probationes/fixa/machinula/saltus.medulla"
        };
        i32 numerus_fixturarum = X;
        i32 i;

        per (i = ZEPHYRUM; i < numerus_fixturarum; i++)
        {
            chorda  textus  = _plagulam_legere(piscina, fixturae[i]);
             Regio* regio   = NIHIL;
            Machinula* machinula;
            MachinulaExitus exitus;

            CREDO_VERUM (textus.mensura > ZEPHYRUM);
            machinula = _machinulam_parare(piscina, textus, &regio);
            CREDO_NON_NIHIL (machinula);
            si (machinula == NIHIL)
            {
                perge;
            }
            exitus = machinula_currere(machinula, _ch("main"));
            si (   exitus.genus != MACHINULA_BENE
                || exitus.codex != (s64)XLII)
            {
                imprimere("FRACTA fixtura %s (genus %d codex"
                    " %ld)\n", fixturae[i], (int)exitus.genus,
                    (long)exitus.codex);
            }
            CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
            CREDO_VERUM (exitus.codex == (s64)XLII);
            CREDO_VERUM (machinula_numerus_instructionum(machinula)
                > ZEPHYRUM);
            regio_destruere(regio);
        }
    }
}


/* ==================================================
 * PROBARE: sistere exsecutum - halitus cum causa
 * ================================================== */

interior vacuum
_sectio_secunda (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        chorda textus = _plagulam_legere(piscina,
            "officina/probationes/fixa/machinula/sistere.medulla");
            Regio* regio = NIHIL;
        Machinula* machinula = _machinulam_parare(piscina, textus,
            &regio);
        MachinulaExitus exitus;

        CREDO_NON_NIHIL (machinula);
        exitus = machinula_currere(machinula, _ch("cade"));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_SISTERE);
        CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
            "probatio halitus"));
        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: decipula vocata + exit aedificatum + stiva
 * ================================================== */

interior vacuum
_sectio_tertia (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* textus_literis =
            "modulus \"halitus.medulla\"\n"
            "\n"
            "functio $main () -> s32\n"
            "@initium:\n"
            "    %t1 = vocare.s32 $ignotus_omnino\n"
            "    redde %t1\n"
            "\n"
            "functio $exiens () -> s32\n"
            "@initium:\n"
            "    vocare $exit, s32 7\n"
            "    redde 0\n"
            "\n"
            "functio $abyssus () -> s32\n"
            "@initium:\n"
            "    %t1 = vocare.s32 $abyssus\n"
            "    redde %t1\n";
           chorda  textus  = _ch(textus_literis);
            Regio* regio   = NIHIL;
        Machinula* machinula = _machinulam_parare(piscina, textus,
            &regio);
        MachinulaExitus exitus;

        CREDO_NON_NIHIL (machinula);

        exitus = machinula_currere(machinula, _ch("main"));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_DECIPULA);

        exitus = machinula_currere(machinula, _ch("exiens"));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == (s64)VII);

        exitus = machinula_currere(machinula, _ch("abyssus"));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);

        /* functio absens */
        exitus = machinula_currere(machinula, _ch("nusquam"));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);

        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: aedificata memoriae + formator (snprintf in
 * regionem)
 * ================================================== */

interior vacuum
_sectio_quarta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* textus_literis =
            "modulus \"aedificata.medulla\"\n"
            "\n"
            "functio $main () -> s32\n"
            "@initium:\n"
            "    %p = vocare.i64 $malloc, i64 64\n"
            "    %n = vocare.s32 $snprintf, i64 %p, i64 64,"
            " i64 $forma ... s32 6, s32 7\n"
            "    %l = vocare.i64 $strlen, i64 %p\n"
            "    %t1 = amputare.i64.s32 %l\n"
            "    %t2 = addere.s32 %t1, %n\n"
            "    vocare $free, i64 %p\n"
            "    %t3 = multiplicare.s32 %t2, 3\n"
            "    redde %t3\n"
            "\n"
            "datum $forma magnitudo 8 ordinatio 1\n"
            "    octeti 25642b25 64000000\n";
        /* forma = \"%d+%d\" -> \"6+7\" (3 octeti); 3+... n=3, l=3;
         * (3+3)*3 = 18... immo XVIII non XLII - proba directa */
           chorda  textus  = _ch(textus_literis);
            Regio* regio   = NIHIL;
        Machinula* machinula = _machinulam_parare(piscina, textus,
            &regio);
        MachinulaExitus exitus;

        CREDO_NON_NIHIL (machinula);
        exitus = machinula_currere(machinula, _ch("main"));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == (s64)XVIII);
        CREDO_VERUM (machinula_numerus_aedificatorum(machinula)
            == IV);
        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: time aedificatum (ISO) - scriptura per
 * monstratorem eodem valore ac fructus (vocatio UNA, ergo
 * determinatum); valor post 2020; ordo monotonus
 * ================================================== */

interior vacuum
_sectio_quinta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* textus_literis =
            "modulus \"tempus.medulla\"\n"
            "\n"
            "functio $main () -> s32\n"
            "@initium:\n"
            "    %v1 = vocare.s64 $time, i64 0\n"
            "    %p = arca 8, 8\n"
            "    %v2 = vocare.s64 $time, i64 %p\n"
            "    %w = legere.s64 %p\n"
            "    %aeq = aequalis.s64 %v2, %w\n"
            "    %post = maior.s64 %v1, 1577836800\n"
            "    %ordo = maior_aequalis.s64 %v2, %v1\n"
            "    %t1 = et.i32 %aeq, %post\n"
            "    %t2 = et.i32 %t1, %ordo\n"
            "    %t3 = multiplicare.s32 %t2, 42\n"
            "    redde %t3\n";
           chorda  textus  = _ch(textus_literis);
            Regio* regio   = NIHIL;
        Machinula* machinula = _machinulam_parare(piscina, textus,
            &regio);
        MachinulaExitus exitus;

        CREDO_NON_NIHIL (machinula);
        exitus = machinula_currere(machinula, _ch("main"));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == (s64)XLII);
        CREDO_VERUM (machinula_numerus_aedificatorum(machinula)
            == II);
        regio_destruere(regio);
    }
}


/* ==================================================
 * HOSPES: offsets structurarum libc et fixurae compilatae per
 * hospitem (M6 I.5). Textus medullae signa '{st_size}' et cetera
 * ferunt; valores ex capitibus VERIS hospitis veniunt (offsetof),
 * non ex numeris Darwin manu scriptis - machinula structuras
 * hospitis ipsas legit.
 * ================================================== */

/* aureum qsort: sub forma Windows (long IV octetorum) pictum aliud
 * est; fixurae POSIX (descriptores, libc_altera) variantem Windows
 * non habent - sectiones earum ibi OMITTUNTUR */
#ifdef _WIN32
#define FIXURA_ORDINATIONIS \
    "officina/probationes/fixa/ordinatio.windows.medulla"
#else
#define FIXURA_ORDINATIONIS \
    "officina/probationes/fixa/ordinatio.medulla"
#endif

#if defined(__linux__)
#define FIXURA_HOSPITIS(t) "officina/probationes/fixa/" t ".linux.medulla"
/* ENOTEMPTY (lexicon domus nomen non habet; auspex non certificat) */
#define ERROR_NON_VACUUM XXXIX
#else
#define FIXURA_HOSPITIS(t) "officina/probationes/fixa/" t ".medulla"
#define ERROR_NON_VACUUM LXVI
#endif

/* omnes occurrentias signi numero decimali in loco substituit */
interior vacuum
_signum_supplere (
             character* textus,
    constans character* signum,
                  long  valor)
{
         character  numerus[XXXII];
    memoriae_index  mensura_signi   = strlen(signum);
    memoriae_index  mensura_numeri;
         character* locus;

    sprintf(numerus, "%ld", valor);
    mensura_numeri = strlen(numerus);
    locus = strstr(textus, signum);
    dum (locus != NIHIL)
    {
        memmove(locus + mensura_numeri, locus + mensura_signi,
            strlen(locus + mensura_signi) + I);
        memcpy(locus, numerus, mensura_numeri);
        locus = strstr(locus + mensura_numeri, signum);
    }
}

/* signa hospitis in textu (capsa satis ampla esse debet: numeri
 * signis breviores sunt, textus non crescit) */
interior vacuum
_signa_hospitis_supplere (
    character* textus)
{
    structura stat status;

    _signum_supplere(textus, "{st_size}",
        (long)offsetof(structura stat, st_size));
    _signum_supplere(textus, "{st_mode_lat}",
        (long)(magnitudo(status.st_mode) * VIII));
    _signum_supplere(textus, "{st_mode}",
        (long)offsetof(structura stat, st_mode));
#ifndef _WIN32
    _signum_supplere(textus, "{d_type}",
        (long)offsetof(structura dirent, d_type));
    _signum_supplere(textus, "{d_name}",
        (long)offsetof(structura dirent, d_name));
#endif
    (vacuum)status;
}

interior character*
_textum_hospitis (
               Piscina* piscina,
    constans character* literae)
{
    character* textus = (character*)piscina_allocare(piscina,
        (memoriae_index)(strlen(literae) + I));

    si (textus == NIHIL)
    {
        redde NIHIL;
    }
    strcpy(textus, literae);
    _signa_hospitis_supplere(textus);
    redde textus;
}


/* ==================================================
 * PROBARE: ansae plagularum (M2d) - vita tota: fopen/fputc/
 * fwrite/ftell/fclose -> stat(st_size hospitis) -> fopen/fread
 * + ferror ->
 * remove -> gettimeofday/getcwd. 'A'+'B'+'C' = 198; omnia
 * recta -> 42. Via sub officina/build/ (CWD = radix).
 * ================================================== */

/* per hospitem: in Windows st_size 'long' IV octetorum est et
 * gettimeofday abest (gradus XI et XII ibi gradum II repetunt) */
#ifdef _WIN32
#define ANSAE_MAGNITUDO \
    "    %sz = legere.s32 %p_sz\n" \
    "    %ok7 = aequalis.s32 %sz, 3\n"
#define ANSAE_TEMPUS \
    "    %ok11 = aequalis.s32 %c, 65\n" \
    "    %ok12 = aequalis.s32 %c, 65\n"
#define ANSAE_AEDIFICATA XII
#else
#define ANSAE_MAGNITUDO \
    "    %sz = legere.s64 %p_sz\n" \
    "    %ok7 = aequalis.s64 %sz, 3\n"
#define ANSAE_TEMPUS \
    "    %tv = arca 16, 8\n" \
    "    %g = vocare.s32 $gettimeofday, i64 %tv\n" \
    "    %ok11 = aequalis.s32 %g, 0\n" \
    "    %sec = legere.s64 %tv\n" \
    "    %ok12 = maior.s64 %sec, 0\n"
#define ANSAE_AEDIFICATA XIII
#endif

interior vacuum
_sectio_sexta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* textus_literis =
            "modulus \"ansae.medulla\"\n"
            "\n"
            "functio $main () -> s32\n"
            "@initium:\n"
            "    %via = locus $via_pr\n"
            "    %mw = locus $modus_w\n"
            "    %pl = vocare.s64 $fopen, i64 %via, i64 %mw\n"
            "    %ok1 = maior_aequalis.s64 %pl, 3\n"
            "    %c = vocare.s32 $fputc, s32 65, i64 %pl\n"
            "    %ok2 = aequalis.s32 %c, 65\n"
            "    %bc = locus $bc_datum\n"
            "    %w = vocare.s64 $fwrite, i64 %bc, i64 1, i64 2,"
            " i64 %pl\n"
            "    %ok3 = aequalis.s64 %w, 2\n"
            "    %t = vocare.s64 $ftell, i64 %pl\n"
            "    %ok4 = aequalis.s64 %t, 3\n"
            "    %f1 = vocare.s32 $fclose, i64 %pl\n"
            "    %ok5 = aequalis.s32 %f1, 0\n"
            "    %arca_st = arca 144, 8\n"
            "    %st = vocare.s32 $stat, i64 %via, i64 %arca_st\n"
            "    %ok6 = aequalis.s32 %st, 0\n"
            "    %p_sz = addere.i64 %arca_st, {st_size}\n"
            ANSAE_MAGNITUDO
            "    %mr = locus $modus_r\n"
            "    %pl2 = vocare.s64 $fopen, i64 %via, i64 %mr\n"
            "    %buf = arca 8, 8\n"
            "    %r = vocare.s64 $fread, i64 %buf, i64 1, i64 3,"
            " i64 %pl2\n"
            "    %ok8 = aequalis.s64 %r, 3\n"
            "    %fe = vocare.s32 $ferror, i64 %pl2\n"
            "    %ok14 = aequalis.s32 %fe, 0\n"
            "    %b0 = legere.i8 %buf\n"
            "    %p1 = addere.i64 %buf, 1\n"
            "    %b1 = legere.i8 %p1\n"
            "    %p2 = addere.i64 %buf, 2\n"
            "    %b2 = legere.i8 %p2\n"
            "    %s01 = addere.s32 %b0, %b1\n"
            "    %sum = addere.s32 %s01, %b2\n"
            "    %ok9 = aequalis.s32 %sum, 198\n"
            "    %f2 = vocare.s32 $fclose, i64 %pl2\n"
            "    %rm = vocare.s32 $remove, i64 %via\n"
            "    %ok10 = aequalis.s32 %rm, 0\n"
            ANSAE_TEMPUS
            "    %cwb = arca 256, 8\n"
            "    %cw = vocare.s64 $getcwd, i64 %cwb, i64 256\n"
            "    %ok13 = inaequalis.s64 %cw, 0\n"
            "    %e1 = et.i32 %ok1, %ok2\n"
            "    %e2 = et.i32 %e1, %ok3\n"
            "    %e3 = et.i32 %e2, %ok4\n"
            "    %e4 = et.i32 %e3, %ok5\n"
            "    %e5 = et.i32 %e4, %ok6\n"
            "    %e6 = et.i32 %e5, %ok7\n"
            "    %e7 = et.i32 %e6, %ok8\n"
            "    %e8 = et.i32 %e7, %ok9\n"
            "    %e9 = et.i32 %e8, %ok10\n"
            "    %e10 = et.i32 %e9, %ok11\n"
            "    %e11 = et.i32 %e10, %ok12\n"
            "    %e12 = et.i32 %e11, %ok13\n"
            "    %e13 = et.i32 %e12, %ok14\n"
            "    %fr = multiplicare.s32 %e13, 42\n"
            "    redde %fr\n"
            "\n"
            "datum $via_pr magnitudo 24 ordinatio 1\n"
            "    octeti 6f666669 63696e61 2f627569 6c642f70"
            " 612e7478 74000000\n"
            "datum $modus_w magnitudo 4 ordinatio 1\n"
            "    octeti 77000000\n"
            "datum $modus_r magnitudo 4 ordinatio 1\n"
            "    octeti 72000000\n"
            "datum $bc_datum magnitudo 4 ordinatio 1\n"
            "    octeti 42430000\n";
           chorda  textus  = _ch(_textum_hospitis(piscina,
               textus_literis));
            Regio* regio   = NIHIL;
        Machinula* machinula = _machinulam_parare(piscina, textus,
            &regio);
        MachinulaExitus exitus;

        constans character* liber   =
            "officina/build/probatio_machinula_lectiones.tsv";
        constans character* prior   = getenv("FABRICA_LECTIONES");
                 character  servatum[DXII];
                    chorda  lectum;

        /* liber lectionum proprius (fabrica-8, 2026-10-27): libc
         * hospitis per librum notatur - S scriptura et deletio, L
         * lectio, X stat; variabilis vocantis restituitur (porta
         * fabricae eam ponere potest) */
        servatum[ZEPHYRUM] = '\0';
        si (prior != NIHIL && strlen(prior) < magnitudo(servatum))
        {
            strcpy(servatum, prior);
        }
        (vacuum)filum_delere(liber);
        setenv("FABRICA_LECTIONES", liber, I);
        CREDO_NON_NIHIL (machinula);
        exitus = machinula_currere(machinula, _ch("main"));
        si (servatum[ZEPHYRUM] != '\0')
        {
            setenv("FABRICA_LECTIONES", servatum, I);
        }
        alioquin
        {
            unsetenv("FABRICA_LECTIONES");
        }
        /* notatio sequens descriptorem libri proprii claudit */
        lectiones_notare(LECTIO_LEGIT, "officina/build/nihil");
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == (s64)XLII);
        CREDO_VERUM (machinula_numerus_aedificatorum(machinula)
            == ANSAE_AEDIFICATA);
        lectum = filum_legere_totum(liber, piscina);
        CREDO_VERUM (chorda_continet(lectum,
            _ch("S\tofficina/build/pa.txt\n")));
        CREDO_VERUM (chorda_continet(lectum,
            _ch("L\tofficina/build/pa.txt\n")));
        CREDO_VERUM (chorda_continet(lectum,
            _ch("X\tofficina/build/pa.txt\n")));
        (vacuum)filum_delere(liber);
        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: numeratores + apex stivae
 * ================================================== */

interior vacuum
_sectio_septima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        chorda textus = _plagulam_legere(piscina,
            "officina/probationes/fixa/machinula/fluxus.medulla");
            Regio* regio = NIHIL;
        Machinula* machinula = _machinulam_parare(piscina, textus,
            &regio);
        MachinulaExitus exitus;

        exitus = machinula_currere(machinula, _ch("main"));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        /* ansa 6 iterationum: addere bis per iterationem + semel */
        CREDO_VERUM (machinula_numerus_op(machinula,
            MEDULLA_OP_ADDERE) >= (i64)XII);
        CREDO_VERUM (machinula_numerus_op(machinula,
            MEDULLA_OP_RAMUS) == (i64)VII);
        CREDO_VERUM (machinula_numerus_vocationum(machinula)
            == (i64)I);
        CREDO_VERUM (machinula_stiva_apex(machinula) > ZEPHYRUM);
        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: litera f32 per typum loci vocationis (M5 B4) - typus
 * argumenti ex vocatione, non ex parametris vocati
 * ================================================== */

interior vacuum
_sectio_f32 (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    constans character* textus_literis =
        "modulus \"f32.medulla\"\n"
        "\n"
        "functio $dimidium (f32 %x) -> f32\n"
        "@initium:\n"
        "    %y = multiplicare.f32 %x, 0.5\n"
        "    redde %y\n"
        "\n"
        "functio $main () -> s32\n"
        "@initium:\n"
        "    %r = vocare.f32 $dimidium, f32 4.0\n"
        "    %i = integrare.f32.s32 %r\n"
        "    redde %i\n";
        Regio* regio = NIHIL;
    Machinula* machinula = _machinulam_parare(piscina,
        _ch(textus_literis), &regio);
    MachinulaExitus exitus;

    CREDO_NON_NIHIL (machinula);
    si (machinula == NIHIL)
    {
        redde;
    }
    exitus = machinula_currere(machinula, _ch("main"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)II);
    regio_destruere(regio);
}


/* ==================================================
 * PROBARE: arca = locellus staticus per instructionem (M5 E14)
 * - arca in ansa eundem locellum reddit, ergo apex stivae post
 * M iterationes idem ac post unam; recursio: locellus proprius
 * per tabulatum (scriptura ante vocationem post eam manet)
 * ================================================== */

interior vacuum
_sectio_arca_ansa (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    constans character* textus_literis =
        "modulus \"arca_ansa.medulla\"\n"
        "\n"
        "functio $par () -> s32\n"
        "@initium:\n"
        "    %p = arca 16, 8\n"
        "    scribere.s32 %p, 42\n"
        "    %v = legere.s32 %p\n"
        "    redde %v\n"
        "\n"
        "functio $ansa (s32 %n) -> s32\n"
        "@initium:\n"
        "    %i = movere.s32 0\n"
        "    %v = movere.s32 0\n"
        "    salire @proba\n"
        "@proba:\n"
        "    %c = minor.s32 %i, %n\n"
        "    ramus %c -> @corpus | @finis\n"
        "@corpus:\n"
        "    %q = arca 16, 8\n"
        "    %v = vocare.s32 $par\n"
        "    scribere.s32 %q, %v\n"
        "    %v = legere.s32 %q\n"
        "    %i = addere.s32 %i, 1\n"
        "    salire @proba\n"
        "@finis:\n"
        "    redde %v\n"
        "\n"
        "functio $unus () -> s32\n"
        "@initium:\n"
        "    %r = vocare.s32 $ansa, s32 1\n"
        "    redde %r\n"
        "\n"
        "functio $mille () -> s32\n"
        "@initium:\n"
        "    %r = vocare.s32 $ansa, s32 1000\n"
        "    redde %r\n";
        Regio* regio = NIHIL;
    Machinula* machinula = _machinulam_parare(piscina,
        _ch(textus_literis), &regio);
    MachinulaExitus exitus;
     memoriae_index apex_unius;

    CREDO_NON_NIHIL (machinula);
    si (machinula == NIHIL)
    {
        redde;
    }
    exitus = machinula_currere(machinula, _ch("unus"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XLII);
    apex_unius  = machinula_stiva_apex(machinula);
    exitus      = machinula_currere(machinula, _ch("mille"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XLII);
    si (machinula_stiva_apex(machinula) != apex_unius)
    {
        imprimere("FRACTA apex: unus %lu, mille %lu\n",
            (unsigned long)apex_unius,
            (unsigned long)machinula_stiva_apex(machinula));
    }
    CREDO_VERUM (machinula_stiva_apex(machinula) == apex_unius);
    regio_destruere(regio);
}

interior vacuum
_sectio_arca_recursio (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    constans character* textus_literis =
        "modulus \"arca_recursio.medulla\"\n"
        "\n"
        "functio $gradus (s32 %n, i64 %prior) -> s32\n"
        "@initium:\n"
        "    %p = arca 16, 8\n"
        "    scribere.s32 %p, %n\n"
        "    %dist = inaequalis.i64 %p, %prior\n"
        "    %z = aequalis.s32 %n, 0\n"
        "    ramus %z -> @fundus | @altius\n"
        "@fundus:\n"
        "    %r0 = multiplicare.s32 %dist, 42\n"
        "    redde %r0\n"
        "@altius:\n"
        "    %m = subtrahere.s32 %n, 1\n"
        "    %r = vocare.s32 $gradus, s32 %m, i64 %p\n"
        "    %w = legere.s32 %p\n"
        "    %idem = aequalis.s32 %w, %n\n"
        "    %t1 = multiplicare.s32 %r, %dist\n"
        "    %t2 = multiplicare.s32 %t1, %idem\n"
        "    redde %t2\n"
        "\n"
        "functio $main () -> s32\n"
        "@initium:\n"
        "    %r = vocare.s32 $gradus, s32 5, i64 0\n"
        "    redde %r\n";
        Regio* regio = NIHIL;
    Machinula* machinula = _machinulam_parare(piscina,
        _ch(textus_literis), &regio);
    MachinulaExitus exitus;

    CREDO_NON_NIHIL (machinula);
    si (machinula == NIHIL)
    {
        redde;
    }
    exitus = machinula_currere(machinula, _ch("main"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XLII);
    regio_destruere(regio);
}


/* ==================================================
 * PROBARE: saltus non locales - ambitus obsoletus et insanus
 * (M5b I.1)
 * ================================================== */

#define TEXTUS_SALTUS_OBSOLETI \
    "modulus \"saltus_obsoletus.medulla\"\n" \
    "\n" \
    "externum $setjmp (i64) -> s32\n" \
    "externum $longjmp (i64, s32) -> vacuum\n" \
    "\n" \
    "functio $pone (i64 %b) -> s32\n" \
    "@initium:\n" \
    "    %r = vocare.s32 $setjmp, i64 %b\n" \
    "    redde %r\n" \
    "\n" \
    "functio $salit (i64 %b) -> s32\n" \
    "@initium:\n" \
    "    vocare $longjmp, i64 %b, s32 9\n" \
    "    redde 0\n" \
    "\n" \
    "functio $brevis () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 192, 8\n" \
    "    %r = vocare.s32 $pone, i64 %b\n" \
    "    vocare $longjmp, i64 %b, s32 9\n" \
    "    redde 41\n" \
    "\n" \
    "functio $series () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 192, 8\n" \
    "    %r = vocare.s32 $pone, i64 %b\n" \
    "    %r = vocare.s32 $salit, i64 %b\n" \
    "    redde 41\n" \
    "\n" \
    "functio $insanus () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 192, 8\n" \
    "    scribere.i64 %b, 0\n" \
    "    %p = addere.i64 %b, 8\n" \
    "    scribere.i64 %p, 0\n" \
    "    %p = addere.i64 %b, 16\n" \
    "    scribere.i64 %p, 0\n" \
    "    %p = addere.i64 %b, 24\n" \
    "    scribere.i64 %p, 0\n" \
    "    %p = addere.i64 %b, 32\n" \
    "    scribere.i64 %p, 0\n" \
    "    %p = addere.i64 %b, 40\n" \
    "    scribere.i64 %p, 0\n" \
    "    vocare $longjmp, i64 %b, s32 9\n" \
    "    redde 41\n" \
    "\n" \
    "functio $numeratus () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 192, 8\n" \
    "    %r = vocare.s32 $setjmp, i64 %b\n" \
    "    %p = addere.i64 %b, 40\n" \
    "    scribere.i64 %p, 0\n" \
    "    vocare $longjmp, i64 %b, s32 9\n" \
    "    redde 41\n" \
    "\n" \
    "functio $sine_numero () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 192, 8\n" \
    "    %r = vocare.s32 $setjmp, i64 %b\n" \
    "    scribere.i64 %b, 0\n" \
    "    vocare $longjmp, i64 %b, s32 9\n" \
    "    redde 41\n" \
    "\n" \
    "functio $corruptus () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 192, 8\n" \
    "    %r = vocare.s32 $setjmp, i64 %b\n" \
    "    %p = addere.i64 %b, 16\n" \
    "    scribere.i64 %p, 1000000\n" \
    "    vocare $longjmp, i64 %b, s32 9\n" \
    "    redde 41\n" \
    "\n" \
    "functio $nullus_capit () -> s32\n" \
    "@initium:\n" \
    "    %r = vocare.s32 $setjmp, i64 0\n" \
    "    redde 41\n" \
    "\n" \
    "functio $nullus_iacit () -> s32\n" \
    "@initium:\n" \
    "    vocare $longjmp, i64 0, s32 9\n" \
    "    redde 41\n" \
    "\n" \
    "functio $descendit (i64 %b, s32 %n, s32 %v) -> vacuum\n" \
    "@initium:\n" \
    "    %z = aequalis.s32 %n, 0\n" \
    "    ramus %z -> @salit | @infra\n" \
    "@salit:\n" \
    "    vocare $longjmp, i64 %b, s32 %v\n" \
    "    redde\n" \
    "@infra:\n" \
    "    %m = subtrahere.s32 %n, 1\n" \
    "    vocare $descendit, i64 %b, s32 %m, s32 %v\n" \
    "    redde\n" \
    "\n" \
    "functio $iterat (s32 %k) -> s32\n" \
    "@initium:\n" \
    "    %b = arca 192, 8\n" \
    "    %r = vocare.s32 $setjmp, i64 %b\n" \
    "    %z = minor.s32 %r, %k\n" \
    "    ramus %z -> @iterum | @finis\n" \
    "@iterum:\n" \
    "    %w = addere.s32 %r, 1\n" \
    "    vocare $descendit, i64 %b, s32 8, s32 %w\n" \
    "    redde 0\n" \
    "@finis:\n" \
    "    redde %r\n" \
    "\n" \
    "functio $semel () -> s32\n" \
    "@initium:\n" \
    "    %r = vocare.s32 $iterat, s32 1\n" \
    "    redde %r\n" \
    "\n" \
    "functio $saepe () -> s32\n" \
    "@initium:\n" \
    "    %r = vocare.s32 $iterat, s32 40\n" \
    "    redde %r\n" \
    "\n" \
    "functio $sanus () -> s32\n" \
    "@initium:\n" \
    "    redde 42\n"

interior vacuum
_sectio_saltus_obsoletus (
    CredoContextus* c)
{
            Regio* regio = NIHIL;
        Machinula* machinula = _machinulam_parare(c->piscina,
            _ch(TEXTUS_SALTUS_OBSOLETI), &regio);
    MachinulaExitus exitus;
     memoriae_index apex_semel;

    CREDO_NECESSE_NON_NIHIL (machinula);

    /* tabulatum quod setjmp vocavit iam rediit: numerus
     * tabulatorum minor */
    exitus = machinula_currere(machinula, _ch("brevis"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "longjmp: ambitus obsoletus"));

    /* numerus tabulatorum idem, tabulatum ALIUD (series differt) */
    exitus = machinula_currere(machinula, _ch("series"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "longjmp: ambitus obsoletus"));

    /* ambitus a setjmp numquam scriptus */
    exitus = machinula_currere(machinula, _ch("insanus"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "longjmp: ambitus insanus"));

    /* signum deletum, numerus tabulatorum validus: insanus (non
     * obsoletus - signum ANTE seriem probatur) */
    exitus = machinula_currere(machinula, _ch("numeratus"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "longjmp: ambitus insanus"));

    /* ambitus verus, numerus tabulatorum in nihilum versus */
    exitus = machinula_currere(machinula, _ch("sine_numero"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "longjmp: ambitus insanus"));

    /* ambitus verus, instructio resumptionis corrupta */
    exitus = machinula_currere(machinula, _ch("corruptus"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "longjmp: ambitus insanus"));

    /* monstrator nullus: vitium memoriae, non ruina */
    exitus = machinula_currere(machinula, _ch("nullus_capit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "memoria: monstrator nullus/humilis"));
    exitus = machinula_currere(machinula, _ch("nullus_iacit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "memoria: monstrator nullus/humilis"));

    /* cursor stivae restituitur: saltus XL ex octo tabulatis
     * profundioribus apicem stivae saltus unius non superant */
    exitus = machinula_currere(machinula, _ch("semel"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)I);
    apex_semel  = machinula_stiva_apex(machinula);
    exitus      = machinula_currere(machinula, _ch("saepe"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XL);
    CREDO_VERUM (machinula_stiva_apex(machinula) == apex_semel);

    /* machinula post halitus adhuc currit */
    exitus = machinula_currere(machinula, _ch("sanus"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XLII);

    regio_destruere(regio);
}


#ifndef _WIN32 /* sectiones POSIX: directorii et processuum */


/* ==================================================
 * PROBARE: aedificata directorii, ambitus et identitatis
 * (M5b I.2)
 * ================================================== */

/* offsets per hospitem (_signa_hospitis_supplere): stat.st_mode
 * (Darwin 4, i16; Linux 24, i32), dirent.d_type (20; 18),
 * dirent.d_name (21; 19); S_IFMT 61440 utrobique */
#define TEXTUS_DIRECTORII \
    "modulus \"directorium.medulla\"\n" \
    "\n" \
    "externum $getpid () -> s32\n" \
    "externum $lstat (i64, i64) -> s32\n" \
    "externum $opendir (i64) -> i64\n" \
    "externum $readdir (i64) -> i64\n" \
    "externum $closedir (i64) -> s32\n" \
    "externum $rmdir (i64) -> s32\n" \
    "externum $setenv (i64, i64, s32) -> s32\n" \
    "externum $unsetenv (i64) -> s32\n" \
    "externum $getenv (i64) -> i64\n" \
    "externum $symlink (i64, i64) -> s32\n" \
    "\n" \
    "functio $numerat () -> s32\n" \
    "@initium:\n" \
    "    %v = locus $via_dir\n" \
    "    %d = vocare.i64 $opendir, i64 %v\n" \
    "    %n = movere.s32 0\n" \
    "    %z = aequalis.i64 %d, 0\n" \
    "    ramus %z -> @defectus | @proba\n" \
    "@defectus:\n" \
    "    redde -1\n" \
    "@proba:\n" \
    "    %e = vocare.i64 $readdir, i64 %d\n" \
    "    %z = aequalis.i64 %e, 0\n" \
    "    ramus %z -> @finis | @corpus\n" \
    "@corpus:\n" \
    "    %p = addere.i64 %e, {d_name}\n" \
    "    %c = legere.i8 %p\n" \
    "    %z = aequalis.s32 %c, 46\n" \
    "    ramus %z -> @proba | @numera\n" \
    "@numera:\n" \
    "    %n = addere.s32 %n, 1\n" \
    "    %p = addere.i64 %e, {d_type}\n" \
    "    %c = legere.i8 %p\n" \
    "    %z = aequalis.s32 %c, 4\n" \
    "    ramus %z -> @directorium | @proba\n" \
    "@directorium:\n" \
    "    %n = addere.s32 %n, 10\n" \
    "    salire @proba\n" \
    "@finis:\n" \
    "    %r = vocare.s32 $closedir, i64 %d\n" \
    "    %n = addere.s32 %n, %r\n" \
    "    redde %n\n" \
    "\n" \
    "functio $nectit () -> s32\n" \
    "@initium:\n" \
    "    %v = locus $via_dir\n" \
    "    %w = locus $via_nexus\n" \
    "    %r = vocare.s32 $symlink, i64 %v, i64 %w\n" \
    "    redde %r\n" \
    "\n" \
    "functio $aperit_nullum () -> s32\n" \
    "@initium:\n" \
    "    %v = locus $via_nulla\n" \
    "    %d = vocare.i64 $opendir, i64 %v\n" \
    "    %z = aequalis.i64 %d, 0\n" \
    "    ramus %z -> @bene | @male\n" \
    "@male:\n" \
    "    redde -1\n" \
    "@bene:\n" \
    "    %e = locus $errno\n" \
    "    %r = legere.s32 %e\n" \
    "    redde %r\n" \
    "\n" \
    "functio $relinquit () -> s32\n" \
    "@initium:\n" \
    "    %v = locus $via_dir\n" \
    "    %d = vocare.i64 $opendir, i64 %v\n" \
    "    %z = inaequalis.i64 %d, 0\n" \
    "    redde %z\n" \
    "\n" \
    "functio $genus_sub () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 144, 8\n" \
    "    %v = locus $via_sub\n" \
    "    %r = vocare.s32 $lstat, i64 %v, i64 %b\n" \
    "    %p = addere.i64 %b, {st_mode}\n" \
    "    %m = legere.i{st_mode_lat} %p\n" \
    "    %m = et.s32 %m, 61440\n" \
    "    %m = addere.s32 %m, %r\n" \
    "    redde %m\n" \
    "\n" \
    "functio $genus_nexus () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 144, 8\n" \
    "    %v = locus $via_nexus\n" \
    "    %r = vocare.s32 $lstat, i64 %v, i64 %b\n" \
    "    %p = addere.i64 %b, {st_mode}\n" \
    "    %m = legere.i{st_mode_lat} %p\n" \
    "    %m = et.s32 %m, 61440\n" \
    "    %m = addere.s32 %m, %r\n" \
    "    redde %m\n" \
    "\n" \
    "functio $status_nullius () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 144, 8\n" \
    "    %v = locus $via_nulla\n" \
    "    %r = vocare.s32 $lstat, i64 %v, i64 %b\n" \
    "    %e = locus $errno\n" \
    "    %f = legere.s32 %e\n" \
    "    %r = multiplicare.s32 %r, 1000\n" \
    "    %r = addere.s32 %r, %f\n" \
    "    redde %r\n" \
    "\n" \
    "functio $status_trans_filum () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 144, 8\n" \
    "    %v = locus $via_trans\n" \
    "    %r = vocare.s32 $lstat, i64 %v, i64 %b\n" \
    "    %e = locus $errno\n" \
    "    %f = legere.s32 %e\n" \
    "    %r = multiplicare.s32 %r, 1000\n" \
    "    %r = addere.s32 %r, %f\n" \
    "    redde %r\n" \
    "\n" \
    "functio $delet_sub () -> s32\n" \
    "@initium:\n" \
    "    %v = locus $via_sub\n" \
    "    %r = vocare.s32 $rmdir, i64 %v\n" \
    "    redde %r\n" \
    "\n" \
    "functio $delet_nullum () -> s32\n" \
    "@initium:\n" \
    "    %v = locus $via_nulla\n" \
    "    %r = vocare.s32 $rmdir, i64 %v\n" \
    "    %e = locus $errno\n" \
    "    %f = legere.s32 %e\n" \
    "    %r = multiplicare.s32 %r, 1000\n" \
    "    %r = addere.s32 %r, %f\n" \
    "    redde %r\n" \
    "\n" \
    "functio $delet_plenum () -> s32\n" \
    "@initium:\n" \
    "    %v = locus $via_dir\n" \
    "    %r = vocare.s32 $rmdir, i64 %v\n" \
    "    %e = locus $errno\n" \
    "    %f = legere.s32 %e\n" \
    "    %r = multiplicare.s32 %r, 1000\n" \
    "    %r = addere.s32 %r, %f\n" \
    "    redde %r\n" \
    "\n" \
    "functio $legit_alienam () -> s32\n" \
    "@initium:\n" \
    "    %v = locus $via_dir\n" \
    "    %d = vocare.i64 $opendir, i64 %v\n" \
    "    %b = arca 1100, 8\n" \
    "    scribere.i64 %b, 0\n" \
    "    %e = vocare.i64 $readdir, i64 %b\n" \
    "    redde 41\n" \
    "\n" \
    "functio $ponit () -> s32\n" \
    "@initium:\n" \
    "    %t = locus $titulus_ambitus\n" \
    "    %w = locus $valor_ambitus\n" \
    "    %r = vocare.s32 $setenv, i64 %t, i64 %w, s32 1\n" \
    "    %g = vocare.i64 $getenv, i64 %t\n" \
    "    %z = aequalis.i64 %g, 0\n" \
    "    ramus %z -> @male | @bene\n" \
    "@male:\n" \
    "    redde -1\n" \
    "@bene:\n" \
    "    %c = legere.i8 %g\n" \
    "    %c = addere.s32 %c, %r\n" \
    "    redde %c\n" \
    "\n" \
    "functio $ponit_caece () -> s32\n" \
    "@initium:\n" \
    "    %t = locus $titulus_ambitus\n" \
    "    %w = locus $valor_ambitus\n" \
    "    %r = vocare.s32 $setenv, i64 %t, i64 %w, s32 1\n" \
    "    %g = vocare.i64 $getenv, i64 %t\n" \
    "    %z = inaequalis.i64 %g, 0\n" \
    "    %z = addere.s32 %z, %r\n" \
    "    redde %z\n" \
    "\n" \
    "functio $tollit () -> s32\n" \
    "@initium:\n" \
    "    %t = locus $titulus_ambitus\n" \
    "    %r = vocare.s32 $unsetenv, i64 %t\n" \
    "    %g = vocare.i64 $getenv, i64 %t\n" \
    "    %z = aequalis.i64 %g, 0\n" \
    "    %z = addere.s32 %z, %r\n" \
    "    redde %z\n" \
    "\n" \
    "functio $quis () -> s32\n" \
    "@initium:\n" \
    "    %r = vocare.s32 $getpid\n" \
    "    redde %r\n" \
    "\n" \
    "functio $legit_malam () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 1100, 8\n" \
    "    scribere.i64 %b, 0\n" \
    "    %p = addere.i64 %b, 8\n" \
    "    scribere.i64 %p, 0\n" \
    "    %e = vocare.i64 $readdir, i64 %b\n" \
    "    redde 41\n" \
    "\n" \
    "functio $claudit_malam () -> s32\n" \
    "@initium:\n" \
    "    %b = arca 1100, 8\n" \
    "    scribere.i64 %b, 0\n" \
    "    %p = addere.i64 %b, 8\n" \
    "    scribere.i64 %p, 0\n" \
    "    %r = vocare.s32 $closedir, i64 %b\n" \
    "    redde 41\n" \
    "\n" \
    "functio $claudit_nullam () -> s32\n" \
    "@initium:\n" \
    "    %r = vocare.s32 $closedir, i64 0\n" \
    "    redde 41\n" \
    "\n" \
    "functio $bis_claudit () -> s32\n" \
    "@initium:\n" \
    "    %v = locus $via_dir\n" \
    "    %d = vocare.i64 $opendir, i64 %v\n" \
    "    %r = vocare.s32 $closedir, i64 %d\n" \
    "    %r = vocare.s32 $closedir, i64 %d\n" \
    "    redde 41\n" \
    "\n"

/* 'datum $titulus' cum literis (NUL inclusum) textui appendit */
interior vacuum
_datum_literarum_addere (
             character* textus,
    constans character* titulus,
    constans character* literae)
{
    memoriae_index  longitudo  = strlen(literae) + I;
    memoriae_index  k;
         character* cursor    = textus + strlen(textus);

    cursor += sprintf(cursor, "datum $%s magnitudo %lu ordinatio 1\n",
        titulus, (unsigned long)longitudo);
    per (k = ZEPHYRUM; k < longitudo; k++)
    {
        si (k % XVI == ZEPHYRUM)
        {
            cursor += sprintf(cursor, "%s    octeti",
                (k > ZEPHYRUM) ? "\n" : "");
        }
        cursor += sprintf(cursor, " %02x",
            (unsigned)(insignatus character)literae[k]);
    }
    sprintf(cursor, "\n\n");
}

/* numerus descriptoris proximi liberi (effluxum descriptorum
 * detegit) */
interior s32
_descriptor_proximus (vacuum)
{
    s32 numerus = (s32)dup(ZEPHYRUM);

    si (numerus >= ZEPHYRUM)
    {
        close((integer)numerus);
    }
    redde numerus;
}

interior vacuum
_directorium_probare (
    CredoContextus* c,
               b32  custodia)
{
               Regio* regio = NIHIL;
           Machinula* machinula;
     MachinulaExitus  exitus;
           character* textus = piscina_allocare(c->piscina,
               (memoriae_index)32768);
           character  via_dir[DXII];
           character  via[DC];
           character  via_nexus[DC];
    constans character* radix = getenv("RHUBARB_RADIX");
                 s32  descriptor_ante;
                 s32  k;

    CREDO_NECESSE_NON_NIHIL (textus);
    sprintf(via_dir, "%s/build/proba_directorii_%ld_%d",
        (radix != NIHIL) ? radix : ".", (long)getpid(),
        (int)custodia);
    (vacuum)filum_arborem_delere(via_dir);
    CREDO_NECESSE (filum_directorium_creare(via_dir));
    sprintf(via, "%s/alpha", via_dir);
    CREDO_NECESSE (filum_scribere_literis(via, "a"));
    sprintf(via, "%s/beta", via_dir);
    CREDO_NECESSE (filum_scribere_literis(via, "b"));
    sprintf(via, "%s/sub", via_dir);
    CREDO_NECESSE (filum_directorium_creare(via));

    strcpy(textus, TEXTUS_DIRECTORII);
    _signa_hospitis_supplere(textus);
    _datum_literarum_addere(textus, "via_dir", via_dir);
    _datum_literarum_addere(textus, "via_sub", via);
    sprintf(via, "%s/nulla", via_dir);
    _datum_literarum_addere(textus, "via_nulla", via);
    sprintf(via, "%s/alpha/trans", via_dir);
    _datum_literarum_addere(textus, "via_trans", via);
    /* nexus symbolicus PROPRIUS (olim "/tmp": in macOS nexus ad
     * private/tmp, in Linux directorium verum) - extra via_dir, ne
     * numerum introituum mutet */
    sprintf(via_nexus, "%s/build/proba_nexus_%ld_%d",
        (radix != NIHIL) ? radix : ".", (long)getpid(),
        (int)custodia);
    (vacuum)filum_delere(via_nexus);
    _datum_literarum_addere(textus, "via_nexus", via_nexus);
    _datum_literarum_addere(textus, "titulus_ambitus",
        "RHUBARB_PROBA_AMBITUS");
    _datum_literarum_addere(textus, "valor_ambitus", "valor");

    machinula = _machinulam_parare(c->piscina, _ch(textus), &regio);
    CREDO_NECESSE_NON_NIHIL (machinula);
    regio_custodiam_ponere(regio, custodia);
    descriptor_ante = _descriptor_proximus();

    /* SESSIO: scripturae recusantur nominatim, lectiones licent */
    machinula_recusationes_ponere(machinula,
        MACHINULA_RECUSARE_SCRIPTURAS);
    exitus = machinula_currere(machinula, _ch("delet_sub"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "rmdir in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("ponit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "setenv in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("tollit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "unsetenv in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("nectit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "symlink in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("numerat"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XIII);
    exitus = machinula_currere(machinula, _ch("genus_sub"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)16384);
    machinula_recusationes_ponere(machinula, ZEPHYRUM);

    /* tres introitus (alpha, beta, sub), unus directorium: 3 + 10;
     * closedir 0 */
    exitus = machinula_currere(machinula, _ch("numerat"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XIII);

    /* opendir viae absentis: NIHIL et errno ENOENT (2) */
    exitus = machinula_currere(machinula, _ch("aperit_nullum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)II);

    /* lstat: directorium S_IFDIR (0040000); nexus IPSE S_IFLNK
     * (0120000), non destinatio; absens -1 et ENOENT */
    exitus = machinula_currere(machinula, _ch("genus_sub"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)16384);
    /* nexus a PROGRAMMATE interpretato creatur (aedificatum symlink,
     * M6 I.6): 0, et iterum -1 cum EEXIST (17 utrobique) */
    exitus = machinula_currere(machinula, _ch("nectit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)ZEPHYRUM);
    exitus = machinula_currere(machinula, _ch("nectit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)-I);
    exitus = machinula_currere(machinula, _ch("genus_nexus"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)40960);
    (vacuum)filum_delere(via_nexus);
    exitus = machinula_currere(machinula, _ch("status_nullius"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)-998);

    /* via trans filum ordinarium: -1 et ENOTDIR (20) - errno
     * huius vocationis, non ENOENT prioris */
    exitus = machinula_currere(machinula, _ch("status_trans_filum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)-980);

    /* rmdir: vacuum 0 (et vere abest); absens -1 et ENOENT */
    exitus = machinula_currere(machinula, _ch("delet_sub"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)ZEPHYRUM);
    sprintf(via, "%s/sub", via_dir);
    CREDO_FALSUM (filum_directorium_existit(via));
    exitus = machinula_currere(machinula, _ch("delet_nullum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)-998);

    /* rmdir directorii NON vacui: -1 et ENOTEMPTY (Darwin 66,
     * Linux 39: ERROR_NON_VACUUM) - errno
     * huius vocationis, non reliquiae prioris */
    exitus = machinula_currere(machinula, _ch("delet_plenum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)ERROR_NON_VACUUM - (s64)M);

    /* setenv -> getenv 'v' (118) + 0; hospes idem videt; unsetenv
     * -> getenv NIHIL (1) + 0. Sub custodia valor getenv NON
     * legitur: monstrator hospitis extra regionem est (limes
     * getenv notus, non huius operis) */
    si (custodia)
    {
        exitus = machinula_currere(machinula, _ch("ponit_caece"));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == (s64)I);
    }
    alioquin
    {
        exitus = machinula_currere(machinula, _ch("ponit"));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == (s64)118);
    }
    CREDO_NON_NIHIL (getenv("RHUBARB_PROBA_AMBITUS"));
    exitus = machinula_currere(machinula, _ch("tollit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)I);
    CREDO_NIHIL (getenv("RHUBARB_PROBA_AMBITUS"));

    /* getpid = hospitis */
    exitus = machinula_currere(machinula, _ch("quis"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)getpid());

    /* ansae insanae: vitium nominatum, non ruina */
    exitus = machinula_currere(machinula, _ch("legit_malam"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "readdir: ansa insana"));
    exitus = machinula_currere(machinula, _ch("claudit_malam"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "closedir: ansa insana"));
    exitus = machinula_currere(machinula, _ch("claudit_nullam"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "closedir: ansa insana"));
    exitus = machinula_currere(machinula, _ch("bis_claudit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "closedir: ansa insana"));

    /* omnia aperta clausa sunt: descriptor nullus effluxit */
    CREDO_AEQUALIS_S32 (_descriptor_proximus(), descriptor_ante);

    /* ansa aliena DUM directorium apertum est: non ansa aperti
     * pro ea sumitur (directorium hic relinquitur - infra
     * clauditur) */
    exitus = machinula_currere(machinula, _ch("legit_alienam"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "readdir: ansa insana"));

    /* directoria aperta relicta: machinula_ansas_claudere ea
     * claudit (descriptores non effluunt) */
    per (k = ZEPHYRUM; k < XX; k++)
    {
        exitus = machinula_currere(machinula, _ch("relinquit"));
        CREDO_VERUM (exitus.codex == (s64)I);
    }
    CREDO_VERUM (_descriptor_proximus() >= descriptor_ante + XXI);
    machinula_ansas_claudere(machinula);
    CREDO_AEQUALIS_S32 (_descriptor_proximus(), descriptor_ante);

    CREDO_VERUM (filum_arborem_delere(via_dir));
    regio_destruere(regio);
}

interior vacuum
_sectio_directorium (
    CredoContextus* c)
{
    _directorium_probare(c, FALSUM);
}

/* sub custodia: introitus readdir in REGIONE est (exemplar in ansa
 * directorii), ergo lectio d_name non 'extra regionem' */
interior vacuum
_sectio_directorium_custoditum (
    CredoContextus* c)
{
    _directorium_probare(c, VERUM);
}


/* ==================================================
 * PROBARE: aedificata processuum, signum prolis, recusationes
 * (M5b I.3)
 * ================================================== */

/* $summa: WIFEXITED * 10000 + WIFSIGNALED * 1000 + (codex exitus
 * aut signum): exitus 7 -> 10007, occisus signo 9 -> 1009.
 * timespec: tv_sec 0 (i64), tv_nsec 8 (i64). */
#define TEXTUS_PROCESSUUM \
    "modulus \"processus.medulla\"\n" \
    "\n" \
    "externum $fork () -> s32\n" \
    "externum $waitpid (s32, i64, s32) -> s32\n" \
    "externum $kill (s32, s32) -> s32\n" \
    "externum $nanosleep (i64, i64) -> s32\n" \
    "externum $_exit (s32) -> vacuum\n" \
    "externum $getpid () -> s32\n" \
    "externum $WIFEXITED (s32) -> s32\n" \
    "externum $WIFSIGNALED (s32) -> s32\n" \
    "externum $WTERMSIG (s32) -> s32\n" \
    "externum $WEXITSTATUS (s32) -> s32\n" \
    "\n" \
    "functio $summa (s32 %s) -> s32\n" \
    "@initium:\n" \
    "    %e = vocare.s32 $WIFEXITED, s32 %s\n" \
    "    %g = vocare.s32 $WIFSIGNALED, s32 %s\n" \
    "    %r = multiplicare.s32 %e, 10000\n" \
    "    %t = multiplicare.s32 %g, 1000\n" \
    "    %r = addere.s32 %r, %t\n" \
    "    %z = inaequalis.s32 %e, 0\n" \
    "    ramus %z -> @exiit | @occisus\n" \
    "@exiit:\n" \
    "    %x = vocare.s32 $WEXITSTATUS, s32 %s\n" \
    "    %r = addere.s32 %r, %x\n" \
    "    redde %r\n" \
    "@occisus:\n" \
    "    %x = vocare.s32 $WTERMSIG, s32 %s\n" \
    "    %r = addere.s32 %r, %x\n" \
    "    redde %r\n" \
    "\n" \
    "functio $lectores () -> s32\n" \
    "@initium:\n" \
    "    %a = vocare.s32 $summa, s32 1792\n" \
    "    %b = vocare.s32 $summa, s32 9\n" \
    "    %a = addere.s32 %a, %b\n" \
    "    redde %a\n" \
    "\n" \
    "functio $exit_septem () -> s32\n" \
    "@initium:\n" \
    "    %s = arca 8, 8\n" \
    "    scribere.i64 %s, 0\n" \
    "    %p = vocare.s32 $fork\n" \
    "    %z = aequalis.s32 %p, 0\n" \
    "    ramus %z -> @proles | @parens\n" \
    "@proles:\n" \
    "    vocare $_exit, s32 7\n" \
    "    redde 99\n" \
    "@parens:\n" \
    "    %z = minor.s32 %p, 0\n" \
    "    ramus %z -> @defectus | @exspecta\n" \
    "@defectus:\n" \
    "    redde -2\n" \
    "@exspecta:\n" \
    "    %r = vocare.s32 $waitpid, s32 %p, i64 %s, s32 0\n" \
    "    %z = aequalis.s32 %r, %p\n" \
    "    ramus %z -> @lege | @male\n" \
    "@male:\n" \
    "    redde -1\n" \
    "@lege:\n" \
    "    %v = legere.s32 %s\n" \
    "    %r = vocare.s32 $summa, s32 %v\n" \
    "    redde %r\n" \
    "\n" \
    "functio $occisus () -> s32\n" \
    "@initium:\n" \
    "    %s = arca 8, 8\n" \
    "    scribere.i64 %s, 0\n" \
    "    %t = arca 16, 8\n" \
    "    scribere.i64 %t, 30\n" \
    "    %q = addere.i64 %t, 8\n" \
    "    scribere.i64 %q, 0\n" \
    "    %p = vocare.s32 $fork\n" \
    "    %z = aequalis.s32 %p, 0\n" \
    "    ramus %z -> @proles | @parens\n" \
    "@proles:\n" \
    "    %r = vocare.s32 $nanosleep, i64 %t, i64 0\n" \
    "    vocare $_exit, s32 3\n" \
    "    redde 99\n" \
    "@parens:\n" \
    "    %z = minor.s32 %p, 0\n" \
    "    ramus %z -> @defectus | @vivit\n" \
    "@defectus:\n" \
    "    redde -2\n" \
    "@vivit:\n" \
    "    %r = vocare.s32 $waitpid, s32 %p, i64 %s, s32 1\n" \
    "    %z = aequalis.s32 %r, 0\n" \
    "    ramus %z -> @neca | @non_vivit\n" \
    "@non_vivit:\n" \
    "    redde -3\n" \
    "@neca:\n" \
    "    %k = vocare.s32 $kill, s32 %p, s32 9\n" \
    "    %z = aequalis.s32 %k, 0\n" \
    "    ramus %z -> @exspecta | @non_necat\n" \
    "@non_necat:\n" \
    "    redde -4\n" \
    "@exspecta:\n" \
    "    %r = vocare.s32 $waitpid, s32 %p, i64 %s, s32 0\n" \
    "    %z = aequalis.s32 %r, %p\n" \
    "    ramus %z -> @lege | @male\n" \
    "@male:\n" \
    "    redde -1\n" \
    "@lege:\n" \
    "    %v = legere.s32 %s\n" \
    "    %r = vocare.s32 $summa, s32 %v\n" \
    "    redde %r\n" \
    "\n" \
    "functio $dormit () -> s32\n" \
    "@initium:\n" \
    "    %t = arca 16, 8\n" \
    "    %m = arca 16, 8\n" \
    "    scribere.i64 %t, 0\n" \
    "    %q = addere.i64 %t, 8\n" \
    "    scribere.i64 %q, 1000000\n" \
    "    %r = vocare.s32 $nanosleep, i64 %t, i64 %m\n" \
    "    redde %r\n" \
    "\n" \
    "functio $dormit_male () -> s32\n" \
    "@initium:\n" \
    "    %t = arca 16, 8\n" \
    "    scribere.i64 %t, 0\n" \
    "    %q = addere.i64 %t, 8\n" \
    "    scribere.i64 %q, 2000000000\n" \
    "    %r = vocare.s32 $nanosleep, i64 %t, i64 0\n" \
    "    %e = locus $errno\n" \
    "    %f = legere.s32 %e\n" \
    "    %r = multiplicare.s32 %r, 1000\n" \
    "    %r = addere.s32 %r, %f\n" \
    "    redde %r\n" \
    "\n" \
    "functio $dormit_nullum () -> s32\n" \
    "@initium:\n" \
    "    %r = vocare.s32 $nanosleep, i64 0, i64 0\n" \
    "    redde 41\n" \
    "\n" \
    "functio $exspectat_nullum () -> s32\n" \
    "@initium:\n" \
    "    %r = vocare.s32 $waitpid, s32 1, i64 0, s32 0\n" \
    "    %e = locus $errno\n" \
    "    %f = legere.s32 %e\n" \
    "    %r = multiplicare.s32 %r, 1000\n" \
    "    %r = addere.s32 %r, %f\n" \
    "    redde %r\n" \
    "\n" \
    "functio $exspectat_male () -> s32\n" \
    "@initium:\n" \
    "    %r = vocare.s32 $waitpid, s32 1, i64 8, s32 0\n" \
    "    redde 41\n" \
    "\n" \
    "functio $necat_nullum () -> s32\n" \
    "@initium:\n" \
    "    %r = vocare.s32 $kill, s32 99999999, s32 0\n" \
    "    %e = locus $errno\n" \
    "    %f = legere.s32 %e\n" \
    "    %r = multiplicare.s32 %r, 1000\n" \
    "    %r = addere.s32 %r, %f\n" \
    "    redde %r\n" \
    "\n" \
    "functio $exit_extra () -> s32\n" \
    "@initium:\n" \
    "    vocare $_exit, s32 17\n" \
    "    redde 41\n" \
    "\n" \
    "functio $partitur () -> s32\n" \
    "@initium:\n" \
    "    %s = arca 8, 8\n" \
    "    scribere.i64 %s, 0\n" \
    "    %p = vocare.s32 $fork\n" \
    "    %z = aequalis.s32 %p, 0\n" \
    "    ramus %z -> @proles | @parens\n" \
    "@proles:\n" \
    "    redde 5\n" \
    "@parens:\n" \
    "    %r = vocare.s32 $waitpid, s32 %p, i64 %s, s32 0\n" \
    "    %z = aequalis.s32 %r, %p\n" \
    "    ramus %z -> @lege | @male\n" \
    "@male:\n" \
    "    redde -1\n" \
    "@lege:\n" \
    "    %v = legere.s32 %s\n" \
    "    %r = vocare.s32 $summa, s32 %v\n" \
    "    redde %r\n" \
    "\n" \
    "functio $furcat_tute () -> s32\n" \
    "@initium:\n" \
    "    %p = vocare.s32 $fork\n" \
    "    %z = aequalis.s32 %p, 0\n" \
    "    ramus %z -> @proles | @parens\n" \
    "@proles:\n" \
    "    vocare $_exit, s32 0\n" \
    "    redde 99\n" \
    "@parens:\n" \
    "    %r = vocare.s32 $waitpid, s32 %p, i64 0, s32 0\n" \
    "    redde 41\n" \
    "\n" \
    "functio $quis () -> s32\n" \
    "@initium:\n" \
    "    %r = vocare.s32 $getpid\n" \
    "    redde %r\n" \
    "\n" \
    "functio $sanus () -> s32\n" \
    "@initium:\n" \
    "    redde 42\n"

/* custos: si latus PROLIS fork interpretati in probationem hospitis
 * rediit (aedificatum fractum), proles HIC finitur - ne suitam
 * iterum currat et exitum duplicet. Parens codicem 99 legit. */
interior vacuum
_prolem_erraticam_finire (
    s32 hospes)
{
    si ((s32)getpid() != hospes)
    {
        _exit(XCIX);
    }
}

interior vacuum
_sectio_processus (
    CredoContextus* c)
{
              Regio* regio = NIHIL;
          Machinula* machinula = _machinulam_parare(c->piscina,
              _ch(TEXTUS_PROCESSUUM), &regio);
    MachinulaExitus exitus;
                s32 hospes = (s32)getpid();

    CREDO_NECESSE_NON_NIHIL (machinula);

    /* lectores status: exitus 7 (7 << 8 = 1792) et signum 9 */
    exitus = machinula_currere(machinula, _ch("lectores"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)11016);

    /* proles _exit(7): parens WIFEXITED 1, WEXITSTATUS 7 */
    exitus = machinula_currere(machinula, _ch("exit_septem"));
    _prolem_erraticam_finire(hospes);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)10007);

    /* proles in nanosleep dormit: waitpid WNOHANG 0; kill(pid, 9)
     * -> WIFSIGNALED 1, WTERMSIG 9 */
    exitus = machinula_currere(machinula, _ch("occisus"));
    _prolem_erraticam_finire(hospes);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)1009);

    /* nanosleep: millisecunda una 0; tv_nsec insanum -1 et EINVAL
     * (22); monstrator nullus vitium nominatum */
    exitus = machinula_currere(machinula, _ch("dormit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)ZEPHYRUM);
    exitus = machinula_currere(machinula, _ch("dormit_male"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)-978);
    exitus = machinula_currere(machinula, _ch("dormit_nullum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "memoria: monstrator nullus/humilis"));

    /* waitpid non prolis: -1 et ECHILD (10), status NIHIL licet;
     * monstrator status humilis vitium nominatum */
    exitus = machinula_currere(machinula, _ch("exspectat_nullum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)-990);
    exitus = machinula_currere(machinula, _ch("exspectat_male"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "memoria: monstrator nullus/humilis"));

    /* kill processus absentis: -1 et ESRCH (3) */
    exitus = machinula_currere(machinula, _ch("necat_nullum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)-997);

    /* _exit EXTRA prolem: halitus BENE cum codice (hospes vivit) */
    exitus = machinula_currere(machinula, _ch("exit_extra"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XVII);

    exitus = machinula_currere(machinula, _ch("sanus"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XLII);

    regio_destruere(regio);
}

/* latus prolis $partitur 5 HOSPITI reddit: hospes in prole statim
 * exit - 21 si signum prolis VERUM (et post cursum alterum manet),
 * 22 si non. Parens codicem per waitpid interpretatum legit. */
interior vacuum
_sectio_proles (
    CredoContextus* c)
{
              Regio* regio = NIHIL;
          Machinula* machinula = _machinulam_parare(c->piscina,
              _ch(TEXTUS_PROCESSUUM), &regio);
    MachinulaExitus exitus;
    MachinulaExitus alter;
                s32 hospes = (s32)getpid();

    CREDO_NECESSE_NON_NIHIL (machinula);
    CREDO_FALSUM (machinula_est_proles(machinula));

    exitus = machinula_currere(machinula, _ch("partitur"));
    si ((s32)getpid() != hospes)
    {
        b32 signum = machinula_est_proles(machinula);

        alter = machinula_currere(machinula, _ch("sanus"));
        _exit((   signum
               && machinula_est_proles(machinula)
               && exitus.genus == MACHINULA_BENE
               && exitus.codex == (s64)V
               && alter.codex == (s64)XLII) ? XXI : XXII);
    }
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)10021);
    CREDO_FALSUM (machinula_est_proles(machinula));

    regio_destruere(regio);
}

interior vacuum
_sectio_processus_recusati (
    CredoContextus* c)
{
              Regio* regio = NIHIL;
          Machinula* machinula = _machinulam_parare(c->piscina,
              _ch(TEXTUS_PROCESSUUM), &regio);
    MachinulaExitus exitus;
                s32 hospes = (s32)getpid();

    CREDO_NECESSE_NON_NIHIL (machinula);

    /* vexillum processuum: quinque recusantur nominatim */
    machinula_recusationes_ponere(machinula,
        MACHINULA_RECUSARE_PROCESSUS);
    exitus = machinula_currere(machinula, _ch("furcat_tute"));
    _prolem_erraticam_finire(hospes);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "fork in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("exspectat_nullum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "waitpid in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("necat_nullum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "kill in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("exit_extra"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "_exit in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("quis"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "getpid in sessione recusatum"));
    /* ... nanosleep et lectores status sub eo licent */
    exitus = machinula_currere(machinula, _ch("dormit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)ZEPHYRUM);
    exitus = machinula_currere(machinula, _ch("lectores"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)11016);

    /* vexillum temporis: nanosleep recusatur; getpid NON eius est */
    machinula_recusationes_ponere(machinula,
        MACHINULA_RECUSARE_TEMPUS);
    exitus = machinula_currere(machinula, _ch("dormit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "nanosleep in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("quis"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)hospes);

    /* vexillum scripturarum: aedificata processuum NON eius sunt */
    machinula_recusationes_ponere(machinula,
        MACHINULA_RECUSARE_SCRIPTURAS);
    exitus = machinula_currere(machinula, _ch("exit_extra"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XVII);
    exitus = machinula_currere(machinula, _ch("necat_nullum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)-997);
    machinula_recusationes_ponere(machinula, ZEPHYRUM);

    regio_destruere(regio);
}
#endif /* !_WIN32 */


/* ==================================================
 * PROBARE: aedificata pura II - memchr, strcat, strrchr, exp, ceil,
 * fputs, fgetc, uncus assert (M5b I.5)
 * ================================================== */

interior vacuum
_sectio_pura_altera (
    CredoContextus* c)
{
    hic_manens constans structura {
        constans character* titulus;
                       s64  codex;
    } casus_boni[] = {
        { "quaerit_c", 2 },          /* memchr: ictus */
        { "quaerit_nullum", 1 },     /* absens */
        { "quaerit_breve", 1 },      /* longitudo servatur */
        { "quaerit_vacuum", 1 },     /* longitudo 0 */
        { "quaerit_nul", 6 },        /* terminator */
        { "iungit", 811 },           /* strcat in vacuum et plenum */
        { "ultimum", 4 },            /* strrchr: ultimum, non primum */
        { "ultimum_nul", 6 },        /* terminator */
        { "ultimum_nullum", 1 },     /* absens */
        { "exp_zephyri", 1000 },
        { "tectum", 3200 },          /* ceil(-0.5), (2.0), (2.25) */
        { "tectum_negativum", -1 },  /* ceil(-1.5) */
        { "scribit_legit", 6842635 }, /* fputs, fgetc x 3, EOF */
        { "legit_ad_finem", 3 },      /* feof ante 0, post non 0 */
        { "longum_absolutum", 7 },    /* labs(-7) */
        { "arcus", 1570 },            /* acos(0) * 1000 */
        { "arcus_sinus", 1570 },      /* asin(1) * 1000 */
        { "tangens", 1557 },          /* tan(1) * 1000 */
        { "tangens_hyperbolica", 761 }, /* tanh(1) * 1000 */
        { "spatium", 3 },             /* strspn: praefixum */
        { "spatium_nullum", 0 },
        { "spatium_totum", 6 },       /* ad terminatorem */
        { "sors_repetita", 3 },       /* srand, rand */
        { "revolvit", 3 }             /* rewind */
    };
              Regio* regio = NIHIL;
             chorda  textus = _plagulam_legere(c->piscina,
                 "officina/probationes/fixa/machinula/pura_altera.medulla");
          Machinula* machinula;
    MachinulaExitus  exitus;
               FILE* captura;
             chorda  captum;
                s32  k;
    constans character* via_capturae =
        "officina/build/pura_altera_captura.txt";

    CREDO_NECESSE (textus.mensura > ZEPHYRUM);
    machinula = _machinulam_parare(c->piscina, textus, &regio);
    CREDO_NECESSE_NON_NIHIL (machinula);

    per (k = ZEPHYRUM;
        k < (s32)(magnitudo(casus_boni)
            / magnitudo(casus_boni[ZEPHYRUM]));
        k++)
    {
        exitus = machinula_currere(machinula,
            _ch(casus_boni[k].titulus));
        si (   exitus.genus != MACHINULA_BENE
            || exitus.codex != casus_boni[k].codex)
        {
            imprimere("DISPAR %s: genus %d codex %ld (speratus %ld)\n",
                casus_boni[k].titulus, (int)exitus.genus,
                (long)exitus.codex, (long)casus_boni[k].codex);
        }
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == casus_boni[k].codex);
    }

    /* exp(1) contra hospitem */
    exitus = machinula_currere(machinula, _ch("exp_unius"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)(s32)(exp(1.0) * 1000000.0));
    CREDO_VERUM (exitus.codex == (s64)2718281);

    /* fputs in flumen 1 per ansam machinulae it (captura) */
    /* "wb": in Windows modus textus '\n' in CR LF verteret */
    captura = lectiones_fopen(via_capturae, "wb");
    CREDO_NECESSE_NON_NIHIL (captura);
    machinula_ansam_ponere(machinula, I, captura);
    exitus = machinula_currere(machinula, _ch("dicit"));
    machinula_ansam_ponere(machinula, I, NIHIL);
    fclose(captura);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)I);
    captum = filum_legere_totum(via_capturae, c->piscina);
    CREDO_VERUM (chorda_aequalis_literis(captum, "hi\n"));
    (vacuum)filum_delere(via_capturae);

    /* ansae ignotae: vitium nominatum */
    exitus = machinula_currere(machinula, _ch("scribit_male"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "fputs: ansa ignota"));
    exitus = machinula_currere(machinula, _ch("legit_male"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "fgetc: ansa ignota"));

    /* setbuf (M6 II.8): consilium capsae acceptum, flumen postea
     * scribit; ansa ignota vitium nominatum */
    captura = lectiones_fopen(via_capturae, "wb");
    CREDO_NECESSE_NON_NIHIL (captura);
    machinula_ansam_ponere(machinula, I, captura);
    exitus = machinula_currere(machinula, _ch("sine_capsa"));
    machinula_ansam_ponere(machinula, I, NIHIL);
    fclose(captura);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)I);
    captum = filum_legere_totum(via_capturae, c->piscina);
    CREDO_VERUM (chorda_aequalis_literis(captum, "hi\n"));
    (vacuum)filum_delere(via_capturae);
    exitus = machinula_currere(machinula, _ch("finis_male"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "feof: ansa ignota"));
    exitus = machinula_currere(machinula, _ch("revolvit_male"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "rewind: ansa ignota"));
    exitus = machinula_currere(machinula, _ch("capsa_male"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "setbuf: ansa ignota"));

    /* uncus assert: halitus SISTERE (in prole SIGABRT, ut nativum)
     * cum textu expressionis et loci */
    exitus = machinula_currere(machinula, _ch("m_asserit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_SISTERE);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "assertio fracta: x > 0 (via.c:17)"));
    exitus = machinula_currere(machinula, _ch("asserit_nullum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "memoria: monstrator nullus/humilis"));

    /* SESSIO: fgetc ex stdin recusatur; cetera licent */
    machinula_recusationes_ponere(machinula,
        MACHINULA_RECUSARE_SCRIPTURAS | MACHINULA_RECUSARE_TEMPUS
        | MACHINULA_RECUSARE_INITUM | MACHINULA_RECUSARE_PROCESSUS);
    exitus = machinula_currere(machinula, _ch("legit_initum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "lectio stdin in sessione recusata"
        " - dilatio nominata (acta)"));
    exitus = machinula_currere(machinula, _ch("quaerit_c"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    exitus = machinula_currere(machinula, _ch("iungit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    exitus = machinula_currere(machinula, _ch("tectum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    exitus = machinula_currere(machinula, _ch("m_asserit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_SISTERE);
    machinula_recusationes_ponere(machinula, ZEPHYRUM);

    /* machinula post halitus adhuc currit */
    exitus = machinula_currere(machinula, _ch("ultimum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)IV);

    regio_destruere(regio);
}


/* ==================================================
 * PROBARE: sizeof operandi localis (M5b I.6) - aureum demissionis
 * fixa/magnitudines.medulla currit; valores = quos clang pro
 * fixa/magnitudines.c dat (extra arborem computati, hic fixi)
 * ================================================== */

interior vacuum
_sectio_magnitudines (
    CredoContextus* c)
{
    hic_manens constans structura {
        constans character* titulus;
                       s64  codex;
    } casus_clang[] = {
        { "in_condicione_vel", 16 },
        { "in_condicione_vocationis", 24 },
        { "in_initiatore", 40 },
        { "in_ternario", 256 },
        { "tabulae_longitudo", 603 },
        { "litterae", 6 },
        { "structurae", 2412 },
        { "per_monstratorem", 36 },
        { "static_localis", 8 },
        { "in_dum", 10 },
        { "in_per", 5 },
        /* typi intra functionem declarati (I.6b) */
        { "typi_localis", 12 },
        { "typi_localis_initiator", 13 },
        { "typi_scalaris_localis", 4 },
        { "signi_localis", 8 },
        { "aciei_localis", 12 },
        { "in_blocco_interiore", 16 }
    };
              Regio* regio = NIHIL;
             chorda  textus = _plagulam_legere(c->piscina,
                 "officina/probationes/fixa/magnitudines.medulla");
          Machinula* machinula;
    MachinulaExitus  exitus;
                s32  k;

    CREDO_NECESSE (textus.mensura > ZEPHYRUM);
    machinula = _machinulam_parare(c->piscina, textus, &regio);
    CREDO_NECESSE_NON_NIHIL (machinula);
    per (k = ZEPHYRUM;
        k < (s32)(magnitudo(casus_clang)
            / magnitudo(casus_clang[ZEPHYRUM]));
        k++)
    {
        exitus = machinula_currere(machinula,
            _ch(casus_clang[k].titulus));
        si (   exitus.genus != MACHINULA_BENE
            || exitus.codex != casus_clang[k].codex)
        {
            imprimere("DISPAR %s: genus %d codex %ld (clang %ld)\n",
                casus_clang[k].titulus, (int)exitus.genus,
                (long)exitus.codex, (long)casus_clang[k].codex);
        }
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == casus_clang[k].codex);
    }
    regio_destruere(regio);
}


/* ==================================================
 * PROBARE: constans fluitans conversa (M6 2b.6) - aureum
 * demissionis fixa/constantes.medulla currit; valores = quos clang
 * pro fixa/constantes.c dat
 * ================================================== */

interior vacuum
_sectio_constantes (
    CredoContextus* c)
{
    hic_manens constans structura {
        constans character* titulus;
                       s64  codex;
    } casus_clang[] = {
        { "scripta_f", 8 },
        { "scripta_d", 8 },
        { "scripta_negativa", 8 },
        { "scripta_signo_carens", 67 },
        { "scripta_brevis", 65 },
        { "scripta_duplex", 8 },
        { "tacita_initiator", 8 },
        { "tacita_assignatio", 5 },
        { "tacita_argumentum", 3 },
        { "tacita_fructus", 7 },
        { "tacita_composita", 6 },
        { "dilatata", 1 },
        { "dilatata_statica", 1 },
        { "integra_statica", 1 }
    };
              Regio* regio = NIHIL;
             chorda  textus = _plagulam_legere(c->piscina,
                 "officina/probationes/fixa/constantes.medulla");
          Machinula* machinula;
    MachinulaExitus  exitus;
                s32  k;

    CREDO_NECESSE (textus.mensura > ZEPHYRUM);
    machinula = _machinulam_parare(c->piscina, textus, &regio);
    CREDO_NECESSE_NON_NIHIL (machinula);
    per (k = ZEPHYRUM;
        k < (s32)(magnitudo(casus_clang)
            / magnitudo(casus_clang[ZEPHYRUM]));
        k++)
    {
        exitus = machinula_currere(machinula,
            _ch(casus_clang[k].titulus));
        si (   exitus.genus != MACHINULA_BENE
            || exitus.codex != casus_clang[k].codex)
        {
            imprimere("DISPAR %s: genus %d codex %ld (clang %ld)\n",
                casus_clang[k].titulus, (int)exitus.genus,
                (long)exitus.codex, (long)casus_clang[k].codex);
        }
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == casus_clang[k].codex);
    }
    regio_destruere(regio);
}


/* ==================================================
 * PROBARE: constantes inscriptionis staticae (M5b II.1) - aureum
 * fixa/inscriptiones.medulla currit; valores = quos clang pro
 * fixa/inscriptiones.c dat (extra arborem computati, hic fixi)
 * ================================================== */

interior vacuum
_sectio_inscriptiones (
    CredoContextus* c)
{
    hic_manens constans structura {
        constans character* titulus;
                       s64  codex;
    } casus_clang[] = {
        { "loci_solius", 8 },
        { "campi_summa", 12 },
        { "campi_imum", 3 },
        { "loci_nidi", 16 },
        { "loci_in_functione", 8 },
        { "segmentorum_summa", 54 },
        { "segmenti_secundum", 14 },
        { "ad_quintum_legere", 15 },
        { "statici_localis", 22 }
    };
              Regio* regio = NIHIL;
             chorda  textus = _plagulam_legere(c->piscina,
                 "officina/probationes/fixa/inscriptiones.medulla");
          Machinula* machinula;
    MachinulaExitus  exitus;
                s32  k;

    CREDO_NECESSE (textus.mensura > ZEPHYRUM);
    machinula = _machinulam_parare(c->piscina, textus, &regio);
    CREDO_NECESSE_NON_NIHIL (machinula);
    per (k = ZEPHYRUM;
        k < (s32)(magnitudo(casus_clang)
            / magnitudo(casus_clang[ZEPHYRUM]));
        k++)
    {
        exitus = machinula_currere(machinula,
            _ch(casus_clang[k].titulus));
        si (   exitus.genus != MACHINULA_BENE
            || exitus.codex != casus_clang[k].codex)
        {
            imprimere("DISPAR %s: genus %d codex %ld (clang %ld)\n",
                casus_clang[k].titulus, (int)exitus.genus,
                (long)exitus.codex, (long)casus_clang[k].codex);
        }
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == casus_clang[k].codex);
    }
    regio_destruere(regio);
}


#ifndef _WIN32 /* fixurae POSIX: descriptores, libc altera */


/* ==================================================
 * PROBARE: aedificata descriptorum et processuum (M5b II.5) - aureum
 * fixa/descriptores.medulla (ex fixa/descriptores.c): open, close,
 * read, write, pipe, dup2, chmod, fcntl, poll, system. Functio
 * quaeque 0 reddit aut numerum gradus qui cecidit.
 * ================================================== */

/* aureum descriptorum paratum; via_areae fixurae impletur */
interior Machinula*
_fixuram_areae_parare (
         CredoContextus*  c,
     constans character*  via_aurei,
                  Regio** regio_out)
{
                chorda textus = _plagulam_legere(c->piscina, via_aurei);
                   i32 linea_erroris = ZEPHYRUM;
        MedullaModulus* modulus;
                 Regio* regio;
               Conexio* conexio;
             character* via_areae;
    constans character* area = credo_area(c);

    si (textus.mensura == ZEPHYRUM || strlen(area) >= DXII)
    {
        redde NIHIL;
    }
    modulus = medulla_textum_legere(c->piscina, textus,
        &linea_erroris);
    si (modulus == NIHIL)
    {
        imprimere("FRACTA lectio (linea %d)\n", (int)linea_erroris);
        redde NIHIL;
    }
    regio    = regio_generare(c->piscina);
    conexio  = conexio_creare(c->piscina, regio);
    si (   !conexio_modulum_addere(conexio, modulus)
        || !conexio_nectere(conexio))
    {
        redde NIHIL;
    }
    via_areae = conexio_sedes_quaerere(conexio, _ch("via_areae"));
    si (via_areae == NIHIL)
    {
        redde NIHIL;
    }
    strcpy(via_areae, area);
    *regio_out = regio;
    redde machinula_creare(c->piscina, conexio, regio);
}

interior Machinula*
_descriptores_parare (
    CredoContextus*  c,
             Regio** regio_out)
{
    redde _fixuram_areae_parare(c,
        FIXURA_HOSPITIS("descriptores"), regio_out);
}

interior vacuum
_sectio_descriptores (
    CredoContextus* c)
{
    hic_manens constans character* constans sanae[] = {
        "fistula_circuitus", "plagula_circuitus", "plagula_absens",
        "modus_ponere", "fistula_parata", "vexilla_fossae",
        "fossa_duplicata", "mandatum_systematis"
    };
              Regio* regio      = NIHIL;
          Machinula* machinula  = _descriptores_parare(c, &regio);
    MachinulaExitus  exitus;
     structura stat  status;
          character via[DCCLXVIII];
                s32 k;

    CREDO_NECESSE_NON_NIHIL (machinula);
    per (k = ZEPHYRUM;
        k < (s32)(magnitudo(sanae) / magnitudo(sanae[ZEPHYRUM])); k++)
    {
        exitus = machinula_currere(machinula, _ch(sanae[k]));
        si (   exitus.genus != MACHINULA_BENE
            || exitus.codex != (s64)ZEPHYRUM)
        {
            imprimere("DISPAR %s: genus %d gradus %ld (%.*s)\n",
                sanae[k], (int)exitus.genus, (long)exitus.codex,
                (int)exitus.nuntius.mensura,
                (constans character*)exitus.nuntius.datum);
        }
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == (s64)ZEPHYRUM);
    }
    /* chmod per hospitem visus: modus 0640 */
    sprintf(via, "%s/descriptor.txt", credo_area(c));
    memset(&status, ZEPHYRUM, magnitudo(status));
    CREDO_AEQUALIS_S32 ((s32)lectiones_stat(via, &status), ZEPHYRUM);
    CREDO_AEQUALIS_I32 ((i32)(status.st_mode & 0777), (i32)0640);

    /* fcntl: mandatum extra quattuor sustenta - halitus nominatus */
    exitus = machinula_currere(machinula, _ch("mandatum_ignotum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "fcntl: mandatum non sustentum: 99"));
    /* sedes lectionis insana: vitium memoriae, non scriptura
     * hospitis */
    exitus = machinula_currere(machinula, _ch("lectio_in_nihilum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_CHORDA_CONTINET (exitus.nuntius, _ch("memoria"));
    regio_destruere(regio);
}

/* sessio: descriptores sub vexillo proprio, chmod sub scripturis,
 * system sub processibus - quisque nominatim */
interior vacuum
_sectio_descriptores_recusati (
    CredoContextus* c)
{
    hic_manens constans structura {
        constans character* functio;
        constans character* nuntius;
    } descriptorum[] = {
        { "claudit", "close in sessione recusatum" },
        { "aperit", "open in sessione recusatum" },
        { "legit", "read in sessione recusatum" },
        { "scribit", "write in sessione recusatum" },
        { "fistulat", "pipe in sessione recusatum" },
        { "duplicat", "dup2 in sessione recusatum" },
        { "vexillat", "fcntl in sessione recusatum" },
        { "exspectat", "poll in sessione recusatum" }
    };
              Regio* regio      = NIHIL;
          Machinula* machinula  = _descriptores_parare(c, &regio);
    MachinulaExitus  exitus;
                s32  k;

    CREDO_NECESSE_NON_NIHIL (machinula);
    machinula_recusationes_ponere(machinula,
        MACHINULA_RECUSARE_DESCRIPTORES);
    per (k = ZEPHYRUM;
        k < (s32)(magnitudo(descriptorum)
            / magnitudo(descriptorum[ZEPHYRUM]));
        k++)
    {
        exitus = machinula_currere(machinula,
            _ch(descriptorum[k].functio));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
        CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
            descriptorum[k].nuntius));
    }
    /* chmod et system vexilli descriptorum NON sunt */
    exitus = machinula_currere(machinula, _ch("modum_mutat"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)-I);
    exitus = machinula_currere(machinula, _ch("mandat"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)ZEPHYRUM);

    machinula_recusationes_ponere(machinula,
        MACHINULA_RECUSARE_SCRIPTURAS);
    exitus = machinula_currere(machinula, _ch("modum_mutat"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "chmod in sessione recusatum"));
    /* ... descriptores sub scripturis licent */
    exitus = machinula_currere(machinula, _ch("claudit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)-I);

    machinula_recusationes_ponere(machinula,
        MACHINULA_RECUSARE_PROCESSUS);
    exitus = machinula_currere(machinula, _ch("mandat"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "system in sessione recusatum"));
    machinula_recusationes_ponere(machinula, ZEPHYRUM);
    regio_destruere(regio);
}


/* ==================================================
 * PROBARE: aedificata libc altera (M5b II.6) per aureum
 * fixa/libc_altera.medulla (ex fixa/libc_altera.c): sscanf,
 * clock_gettime, strncat, strpbrk, log, log10, atan2, calloc, ungetc,
 * tmpfile, fsync
 * ================================================== */

interior Machinula*
_aedificata_altera_parare (
    CredoContextus*  c,
             Regio** regio_out)
{
    redde _fixuram_areae_parare(c,
        FIXURA_HOSPITIS("libc_altera"), regio_out);
}
#endif /* !_WIN32 */

/* functiones fixurae quae 0 reddere debent */
interior vacuum
_sanas_currere (
              Machinula*         machinula,
    constans character* constans* sanae,
                    s32          numerus)
{
    MachinulaExitus exitus;
                s32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        exitus = machinula_currere(machinula, _ch(sanae[k]));
        si (   exitus.genus != MACHINULA_BENE
            || exitus.codex != (s64)ZEPHYRUM)
        {
            imprimere("DISPAR %s: genus %d gradus %ld (%.*s)\n",
                sanae[k], (int)exitus.genus, (long)exitus.codex,
                (int)exitus.nuntius.mensura,
                (constans character*)exitus.nuntius.datum);
        }
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == (s64)ZEPHYRUM);
    }
}

#ifndef _WIN32 /* fixura POSIX libc_altera */
interior vacuum
_sectio_sscanf (
    CredoContextus* c)
{
    hic_manens constans character* constans sanae[] = {
        "scansio_integrorum", "scansio_longorum", "scansio_fluitantium",
        "scansio_signorum", "scansio_mixta", "scansio_brevis",
        "scansio_omissa"
    };
    hic_manens constans structura {
        constans character* functio;
        constans character* nuntius;
    } vitia[] = {
        { "conversio_numeri", "sscanf: conversio non sustenta: %n" },
        { "conversio_classis", "sscanf: conversio non sustenta: %[" },
        { "conversio_brevis", "sscanf: conversio non sustenta: %h" },
        { "verbum_sine_latitudine", "sscanf: %s sine latitudine" },
        { "argumenta_desunt", "sscanf: argumenta desunt" }
    };
              Regio* regio      = NIHIL;
          Machinula* machinula  = _aedificata_altera_parare(c, &regio);
    MachinulaExitus  exitus;
                s32  k;

    CREDO_NECESSE_NON_NIHIL (machinula);
    _sanas_currere(machinula, sanae,
        (s32)(magnitudo(sanae) / magnitudo(sanae[ZEPHYRUM])));
    per (k = ZEPHYRUM;
        k < (s32)(magnitudo(vitia) / magnitudo(vitia[ZEPHYRUM])); k++)
    {
        exitus = machinula_currere(machinula, _ch(vitia[k].functio));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
        CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
            vitia[k].nuntius));
    }
    /* meta insana: vitium memoriae, non scriptura hospitis */
    exitus = machinula_currere(machinula, _ch("scansio_in_nihilum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_CHORDA_CONTINET (exitus.nuntius, _ch("memoria"));
    regio_destruere(regio);
}

interior vacuum
_sectio_aedificata_altera (
    CredoContextus* c)
{
    hic_manens constans character* constans sanae[] = {
        "horologia", "catenae", "mathematica", "memoria_nulla",
        "plagula_temporaria", "firmatio"
    };
              Regio* regio      = NIHIL;
          Machinula* machinula  = _aedificata_altera_parare(c, &regio);
    MachinulaExitus  exitus;

    CREDO_NECESSE_NON_NIHIL (machinula);
    _sanas_currere(machinula, sanae,
        (s32)(magnitudo(sanae) / magnitudo(sanae[ZEPHYRUM])));

    /* sessio: horologium sub tempore, fsync sub descriptoribus,
     * tmpfile sub scripturis - quisque nominatim, et sub vexillo
     * ALIENO licet */
    machinula_recusationes_ponere(machinula, MACHINULA_RECUSARE_TEMPUS);
    exitus = machinula_currere(machinula, _ch("horologium_legit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_CHORDA_CONTINET (exitus.nuntius,
        _ch("clock_gettime in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("firmat"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)-I);

    machinula_recusationes_ponere(machinula,
        MACHINULA_RECUSARE_DESCRIPTORES);
    exitus = machinula_currere(machinula, _ch("firmat"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "fsync in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("temporariam_aperit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)I);

    machinula_recusationes_ponere(machinula,
        MACHINULA_RECUSARE_SCRIPTURAS);
    exitus = machinula_currere(machinula, _ch("temporariam_aperit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "tmpfile in sessione recusatum"));
    exitus = machinula_currere(machinula, _ch("horologium_legit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)ZEPHYRUM);
    machinula_recusationes_ponere(machinula, ZEPHYRUM);
    regio_destruere(regio);
}
#endif /* !_WIN32 */


/* ==================================================
 * PROBARE: qsort (M5b II.6b) per aureum fixa/ordinatio.medulla -
 * aedificatum quod comparatorem interpretatum, aedificatum aut
 * absentem REVOCAT; ordo aequalium idem ac qsort hospitis
 * ================================================== */

nomen structura {
    s32 clavis;
    s32 index;
} ParOrdinationis;

interior integer
_claves_hospitis_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    redde (integer)(((constans ParOrdinationis*)a)->clavis
        - ((constans ParOrdinationis*)b)->clavis);
}

interior vacuum
_sectio_qsort (
    CredoContextus* c)
{
    hic_manens constans character* constans sanae[] = {
        "integri_ascendentes", "vacua_et_singula",
        "catenae_per_aedificatum", "ordinatio_interior",
        "multa_ordinata", "paria_ordinat"
    };
                chorda textus = _plagulam_legere(c->piscina,
                    FIXURA_ORDINATIONIS);
                   i32 linea_erroris = ZEPHYRUM;
        MedullaModulus* modulus;
                 Regio* regio;
               Conexio* conexio;
             Machinula* machinula;
       MachinulaExitus  exitus;
       ParOrdinationis  hospitis[LXIV];
       constans vacuum* paria;
          constans s32* vocationes;
                   s32  k;

    CREDO_NECESSE (textus.mensura > ZEPHYRUM);
    modulus = medulla_textum_legere(c->piscina, textus,
        &linea_erroris);
    CREDO_NECESSE_NON_NIHIL (modulus);
    regio    = regio_generare(c->piscina);
    conexio  = conexio_creare(c->piscina, regio);
    CREDO_NECESSE (conexio_modulum_addere(conexio, modulus)
        && conexio_nectere(conexio));
    machinula = machinula_creare(c->piscina, conexio, regio);
    CREDO_NECESSE_NON_NIHIL (machinula);
    _sanas_currere(machinula, sanae,
        (s32)(magnitudo(sanae) / magnitudo(sanae[ZEPHYRUM])));

    /* ordo aequalium: idem ac qsort hospitis super eadem data */
    per (k = ZEPHYRUM; k < LXIV; k++)
    {
        hospitis[k].clavis  = (k * VII) % V;
        hospitis[k].index   = k;
    }
    qsort(hospitis, LXIV, magnitudo(ParOrdinationis),
        _claves_hospitis_comparare);
    paria = conexio_sedes_quaerere(conexio, _ch("paria"));
    CREDO_NECESSE_NON_NIHIL (paria);
    CREDO_AEQUALIS_S32 ((s32)memcmp(paria, hospitis,
        magnitudo(hospitis)), ZEPHYRUM);

    /* comparator ruit: halitus eius stat, interpres superest */
    exitus = machinula_currere(machinula, _ch("comparator_ruit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "divisio per zephyrum"));
    /* post halitum comparator NON iterum vocatur */
    vocationes = conexio_sedes_quaerere(conexio, _ch("vocationes"));
    CREDO_NECESSE_NON_NIHIL (vocationes);
    CREDO_AEQUALIS_S32 (*vocationes, I);
    exitus = machinula_currere(machinula, _ch("post_ruinam"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)ZEPHYRUM);

    /* comparator absens: decipula nominata */
    exitus = machinula_currere(machinula, _ch("comparator_abest"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_DECIPULA);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "decipula vocata: ignota_comparatio"));

    /* longjmp ex comparatore: nominatim */
    exitus = machinula_currere(machinula, _ch("comparator_salit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "qsort: longjmp ex comparatore"));

    /* tabula non mappata: vitium ANTE comparationem ullam */
    exitus = machinula_currere(machinula, _ch("tabula_insana"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_CHORDA_CONTINET (exitus.nuntius, _ch("memoria"));
    vocationes = conexio_sedes_quaerere(conexio, _ch("vocationes"));
    CREDO_NECESSE_NON_NIHIL (vocationes);
    CREDO_AEQUALIS_S32 (*vocationes, ZEPHYRUM);

#ifndef _WIN32
    /* fixura numerum ut 'unsigned long' declarat: sub forma Windows
     * (IV octeti) 0x8000000000000001 in 1 truncatur et nihil
     * superfluit - gradus ibi sensum non habet */
    exitus = machinula_currere(machinula, _ch("mensura_superfluens"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
        "qsort: mensura superfluens"));
#endif /* !_WIN32 */

    exitus = machinula_currere(machinula, _ch("post_ruinam"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)ZEPHYRUM);
    regio_destruere(regio);
}


/* ==================================================
 * PROBARE: datum externum absens (M5b II.1b) - lectio, scriptura et
 * index longinquus per symbolum datorum insolutum HALITU NOMINATO
 * finiuntur (olim: octeti descriptoris decipulae, globalia vicina,
 * aut ruina interpretis)
 * ================================================== */

interior vacuum
_sectio_datum_absens (
    CredoContextus* c)
{
    constans character* textus =
        "modulus \"absens.c\"\n"
        "\n"
        "functio $legit () -> s64\n"
        "@initium:\n"
        "    %p = locus $tabula_absens\n"
        "    %v = legere.i64 %p\n"
        "    redde %v\n"
        "\n"
        "functio $scribit () -> s64\n"
        "@initium:\n"
        "    %p = locus $tabula_absens\n"
        "    %k = movere.i64 7\n"
        "    scribere.i64 %p, %k\n"
        "    redde %k\n"
        "\n"
        "functio $procul () -> s64\n"
        "@initium:\n"
        "    %p = locus $tabula_absens\n"
        "    %q = addere.i64 %p, 5000000\n"
        "    %v = legere.i64 %q\n"
        "    redde %v\n"
        "\n"
        "functio $altera () -> s64\n"
        "@initium:\n"
        "    %p = locus $altera_absens\n"
        "    %v = legere.i64 %p\n"
        "    redde %v\n"
        "\n"
        "functio $sana () -> s64\n"
        "@initium:\n"
        "    %k = movere.i64 42\n"
        "    redde %k\n";
    hic_manens constans structura {
        constans character* functio;
        constans character* nuntius;
    } casus_absentes[] = {
        { "legit", "datum externum non solutum: tabula_absens" },
        { "scribit", "datum externum non solutum: tabula_absens" },
        { "procul", "datum externum non solutum: tabula_absens" },
        { "altera", "datum externum non solutum: altera_absens" }
    };
              Regio* regio = NIHIL;
          Machinula* machinula = _machinulam_parare(c->piscina,
              _ch(textus), &regio);
    MachinulaExitus exitus;
                s32 k;

    CREDO_NECESSE_NON_NIHIL (machinula);
    per (k = ZEPHYRUM;
        k < (s32)(magnitudo(casus_absentes)
            / magnitudo(casus_absentes[ZEPHYRUM]));
        k++)
    {
        exitus = machinula_currere(machinula,
            _ch(casus_absentes[k].functio));
        si (   exitus.genus != MACHINULA_VITIUM
            || !chorda_aequalis_literis(exitus.nuntius,
                   casus_absentes[k].nuntius))
        {
            imprimere("DISPAR %s: genus %d '%.*s'\n",
                casus_absentes[k].functio, (int)exitus.genus,
                (int)exitus.nuntius.mensura,
                (constans character*)exitus.nuntius.datum);
        }
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
        CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius,
            casus_absentes[k].nuntius));
    }
    /* functio quae absentia non tangit integra currit */
    exitus = machinula_currere(machinula, _ch("sana"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == 42);
    regio_destruere(regio);
}

/* functio cum valoribus datis currit (currere_cum), saepius super
 * eodem mundo; numerus dispar halitus honestus est */
interior vacuum
_sectio_currere_cum (
    CredoContextus* c)
{
    constans character* textus_literis =
        "modulus \"fixa/cum\"\n"
        "\n"
        "functio $differentia (s32 %a, s32 %b) -> s32\n"
        "@initium:\n"
        "    %t = subtrahere.s32 %a, %b\n"
        "    redde %t\n";
              Regio* regio = NIHIL;
          Machinula* m = _machinulam_parare(c->piscina,
                              _ch(textus_literis), &regio);
    MachinulaExitus  exitus;
                i64  argumenta[III];

    CREDO_NECESSE_NON_NIHIL (m);
    argumenta[ZEPHYRUM]  = L;
    argumenta[I]         = VIII;
    argumenta[II]        = I;
    exitus = machinula_currere_cum(m, _ch("differentia"), argumenta,
        II);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XLII);
    argumenta[I] = XL;
    exitus = machinula_currere_cum(m, _ch("differentia"), argumenta,
        II);
    CREDO_VERUM (exitus.codex == (s64)X);

    exitus = machinula_currere_cum(m, _ch("differentia"), argumenta,
        III);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_CHORDA_CONTINET (exitus.nuntius, _ch("numerus argumentorum"));
    exitus = machinula_currere_cum(m, _ch("differentia"), argumenta, I);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);

    /* currere vetus: parametra zephyro implentur, ut semper */
    exitus = machinula_currere(m, _ch("differentia"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == ZEPHYRUM);
    regio_destruere(regio);
}

/* porta hospitis: decipula nominata functionem hospitis vocat; hospes
 * memoriam per machinulam solam tangit; modus ansam infinitam sistit */
interior b32
_porta_probationis (
      Machinula* m,
         vacuum* contextus,
    constans i64* argumenta,
            s32  numerus,
            i64* fructus)
{
                   i32* vocata  = (i32*)contextus;
    constans character* textus;
                   s32  par[II];

    (*vocata)++;
    si (numerus != II)
    {
        machinula_vitium_ponere(m, "porta: numerus");
        redde FALSUM;
    }
    textus = machinula_textum_legere(m, argumenta[ZEPHYRUM]);
    si (   textus == NIHIL
        || !machinula_memoriam_legere(m, argumenta[I], par,
               magnitudo(par)))
    {
        redde FALSUM;
    }
    *fructus  = (i64)(strcmp(textus, "summa") == ZEPHYRUM
        ? par[ZEPHYRUM] + par[I] : ZEPHYRUM);
    par[I]    = VII;
    redde machinula_memoriam_scribere(m, argumenta[I], par,
        magnitudo(par));
}

interior vacuum
_sectio_porta_hospitis (
    CredoContextus* c)
{
    constans character* textus_literis =
        "modulus \"fixa/porta\"\n"
        "externum $porta (i64, i64) -> s32\n"
        "datum $titulus magnitudo 6 ordinatio 1\n"
        "    octeti 73756d6d 6100\n"
        "datum $par magnitudo 8 ordinatio 4\n"
        "    octeti 28000000 02000000\n"
        "\n"
        "functio $bona () -> s32\n"
        "@initium:\n"
        "    %t = vocare.s32 $porta, i64 $titulus, i64 $par\n"
        "    redde %t\n"
        "\n"
        "functio $prava () -> s32\n"
        "@initium:\n"
        "    %t = vocare.s32 $porta, i64 $titulus, i64 64\n"
        "    redde %t\n"
        "\n"
        "functio $infinita () -> s32\n"
        "@initium:\n"
        "    salire @ansa\n"
        "@ansa:\n"
        "    salire @ansa\n";
              Regio* regio = NIHIL;
          Machinula* m = _machinulam_parare(c->piscina,
                              _ch(textus_literis), &regio);
    MachinulaExitus  exitus;
                i64  prior;
                i32  vocata = ZEPHYRUM;

    CREDO_NECESSE_NON_NIHIL (m);
    regio_custodiam_ponere(regio, VERUM);

    /* sine porta: decipula nominata, ut semper */
    exitus = machinula_currere(m, _ch("bona"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_DECIPULA);
    CREDO_FALSUM (machinula_portam_ponere(m, _ch("ignota"),
        _porta_probationis, &vocata));
    CREDO_FALSUM (machinula_portam_ponere(m, _ch("bona"),
        _porta_probationis, &vocata));

    CREDO_VERUM (machinula_portam_ponere(m, _ch("porta"),
        _porta_probationis, &vocata));
    exitus = machinula_currere(m, _ch("bona"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XLII);
    /* hospes in memoriam programmatis scripsit: XL + VII */
    exitus = machinula_currere(m, _ch("bona"));
    CREDO_VERUM (exitus.codex == (s64)47);
    CREDO_AEQUALIS_I32 (vocata, II);

    exitus = machinula_currere(m, _ch("prava"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_CHORDA_CONTINET (exitus.nuntius, _ch("memoria"));

    machinula_modum_ponere(m, M);
    prior   = machinula_numerus_instructionum(m);
    exitus  = machinula_currere(m, _ch("infinita"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_CHORDA_CONTINET (exitus.nuntius, _ch("modus"));
    CREDO_VERUM (machinula_numerus_instructionum(m) - prior == (i64)M);
    /* modus per cursum est, non per vitam */
    exitus = machinula_currere(m, _ch("bona"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    regio_destruere(regio);
}

/* argumenta programmatis: 'main' argc et argv accipit; aliae
 * functiones non mutantur; 'main' sine parametris etiam currit */
interior vacuum
_sectio_argumenta_programmatis (
    CredoContextus* c)
{
    constans character* textus_literis =
        "modulus \"fixa/argumenta\"\n"
        "\n"
        "functio $main (s32 %argc, i64 %argv) -> s32\n"
        "@initium:\n"
        "    %l = addere.i64 %argv, 8\n"
        "    %v = legere.i64 %l\n"
        "    %o = legere.i8 %v\n"
        "    %f = addere.i64 %argv, 16\n"
        "    %z = legere.i64 %f\n"
        "    %n = amputare.i64.s32 %z\n"
        "    %s = addere.s32 %o, %argc\n"
        "    %t = addere.s32 %s, %n\n"
        "    redde %t\n"
        "\n"
        "functio $alia (s32 %x) -> s32\n"
        "@initium:\n"
        "    redde %x\n";
    constans character* datae[II];
              Regio* regio = NIHIL;
          Machinula* m = _machinulam_parare(c->piscina,
                              _ch(textus_literis), &regio);
    MachinulaExitus  exitus;

    CREDO_NECESSE_NON_NIHIL (m);
    datae[ZEPHYRUM]  = "programma";
    datae[I]         = "(";       /* 40 */
    CREDO_VERUM (machinula_argumenta_programmatis_ponere(m, II,
        datae));
    exitus = machinula_currere(m, _ch("main"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XLII);
    exitus = machinula_currere(m, _ch("alia"));
    CREDO_VERUM (exitus.codex == ZEPHYRUM);
    regio_destruere(regio);

    m = _machinulam_parare(c->piscina, _ch(
        "modulus \"fixa/sine\"\n\nfunctio $main () -> s32\n"
        "@initium:\n    redde 42\n"), &regio);
    CREDO_NECESSE_NON_NIHIL (m);
    CREDO_VERUM (machinula_argumenta_programmatis_ponere(m, II,
        datae));
    exitus = machinula_currere(m, _ch("main"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XLII);
    regio_destruere(regio);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "porta hospitis", _sectio_porta_hospitis, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "currere cum argumentis", _sectio_currere_cum, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "argumenta programmatis", _sectio_argumenta_programmatis, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "fixturas (exsecutio -> 42)", _sectio_prima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "sistere exsecutum", _sectio_secunda, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "halitus honestos", _sectio_tertia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aedificata + formatorem", _sectio_quarta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "time aedificatum", _sectio_quinta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ansas plagularum", _sectio_sexta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "numeratores", _sectio_septima, NIHIL, NIHIL, NIHIL, NIHIL },
    { "f32 immediatum", _sectio_f32, NIHIL, NIHIL, NIHIL, NIHIL },
    { "arca in ansa", _sectio_arca_ansa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "arca recursio", _sectio_arca_recursio, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "saltus obsoletus", _sectio_saltus_obsoletus, NIHIL, NIHIL,
        NIHIL, NIHIL },
#ifndef _WIN32
    { "aedificata directorii", _sectio_directorium, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "aedificata directorii custodita",
        _sectio_directorium_custoditum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aedificata processuum", _sectio_processus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "proles", _sectio_proles, NIHIL, NIHIL, NIHIL, NIHIL },
    { "processus recusati", _sectio_processus_recusati, NIHIL, NIHIL,
        NIHIL, NIHIL },
#endif /* !_WIN32 */
    { "aedificata pura II", _sectio_pura_altera, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "magnitudines", _sectio_magnitudines, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "constantes fluitantes", _sectio_constantes, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "inscriptiones", _sectio_inscriptiones, NIHIL, NIHIL, NIHIL,
        NIHIL },
#ifndef _WIN32
    { "descriptores", _sectio_descriptores, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "descriptores recusati", _sectio_descriptores_recusati, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "sscanf", _sectio_sscanf, NIHIL, NIHIL, NIHIL, NIHIL },
    { "libc II", _sectio_aedificata_altera, NIHIL, NIHIL, NIHIL,
        NIHIL },
#endif /* !_WIN32 */
    { "qsort", _sectio_qsort, NIHIL, NIHIL, NIHIL, NIHIL },
    { "datum externum absens", _sectio_datum_absens, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_machinula", SECTIONES);
}
