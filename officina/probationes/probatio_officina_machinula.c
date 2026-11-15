/* probatio_officina_machinula.c - Machinula: interpres (M2b)
 *
 * Fixturae per-familiam EXSECUTANTUR (omnes $main -> 42); halitus
 * honesti: sistere (causa), decipula (vocata), exit (aedificatum),
 * stiva exhausta (recursio infinita); numeratores. */

#include "postulata_posix.h"
#include "officina_machinula.h"
#include "officina_medulla_textus.h"
#include "credo.h"
#include "filum.h"
#include "lectiones.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
 * PROBARE: ansae plagularum (M2d) - vita tota: fopen/fputc/
 * fwrite/ftell/fclose -> stat(st_size @96!) -> fopen/fread ->
 * remove -> gettimeofday/getcwd. 'A'+'B'+'C' = 198; omnia
 * recta -> 42. Via sub officina/build/ (CWD = radix).
 * ================================================== */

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
            "    %p_sz = addere.i64 %arca_st, 96\n"
            "    %sz = legere.s64 %p_sz\n"
            "    %ok7 = aequalis.s64 %sz, 3\n"
            "    %mr = locus $modus_r\n"
            "    %pl2 = vocare.s64 $fopen, i64 %via, i64 %mr\n"
            "    %buf = arca 8, 8\n"
            "    %r = vocare.s64 $fread, i64 %buf, i64 1, i64 3,"
            " i64 %pl2\n"
            "    %ok8 = aequalis.s64 %r, 3\n"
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
            "    %tv = arca 16, 8\n"
            "    %g = vocare.s32 $gettimeofday, i64 %tv\n"
            "    %ok11 = aequalis.s32 %g, 0\n"
            "    %sec = legere.s64 %tv\n"
            "    %ok12 = maior.s64 %sec, 0\n"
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
            "    %fr = multiplicare.s32 %e12, 42\n"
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
           chorda  textus  = _ch(textus_literis);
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
            == XII);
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

hic_manens constans CredoSectio SECTIONES[] = {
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
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_machinula", SECTIONES);
}
