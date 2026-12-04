/* probatio_arca_situla.c - quae arca in situla tangit (arca-plan-2
 * T5): tituli, enumerationes paginatae, obiecta sigillata sursum et
 * deorsum (memoria et fila), genus alienum, obiecta laesa, vitia
 * transitoria, obiecta anuli (claves/<n>), memoria localis. Omnia
 * contra S3 fictum (arca_orbis.h); nihil dormit, nihil rete tangit. */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "filum.h"
#include "iter_directoria.h"
#include "moneta.h"
#include "sigillum.h"
#include "credo.h"
#include "arca_anulus.h"
#include "arca_forma.h"
#include "arca_phrasis.h"
#include "arca_situla.h"
#include "arca_orbis.h"
#include <stdio.h>
#include <string.h>

#define REPLICA          "01M7K0QRG4AW6EX0XFECK5RV7N"
#define REPLICA_ALTERA   "01M7K0QRG4AW6EX0XFECK5RV7P"
#define INCARNATIO       "01N0000000000000000000000A"
#define INCARNATIO_II    "01N0000000000000000000000B"
#define INCARNATIO_III   "01N0000000000000000000000C"
#define SEGMENTA_MULTA   MMD
#define MIB              (MXXIV * MXXIV)

interior chorda
_lit (
    constans character* litterae,
               Piscina* p)
{
    redde chorda_ex_literis(litterae, p);
}

/* octeti determinati (non periodici per frusta) */
interior chorda
_exemplum (
    Piscina* p,
        i32  n,
        i32  semen)
{
     i8* d = (i8*)piscina_allocare(p, (memoriae_index)(n + I));
    i32  k;
    i32  status = semen * 2654435 + XVII;

    per (k = ZEPHYRUM; k < n; k++)
    {
        status  = status * 1103515245 + 12345;
        d[k]    = (i8)((status >> XVI) & 0xff);
    }
    redde chorda_ex_buffer(d, n);
}

/* filum n octetorum determinatorum, per partes I MiB scriptum */
interior b32
_filum_exempli (
    constans character* via,
                   i32  n,
                   i32  semen)
{
          Piscina* p = piscina_generare_dynamicum("arca_exemplum",
                          II * MIB);
    FilumScriptor* scriptor = filum_scriptor_aperire(via,
                                 FILUM_MODUS_CREARE, p);
              i32  locus  = ZEPHYRUM;
              i32  pars   = ZEPHYRUM;
              b32  bene   = scriptor != NIHIL;
               i8* capsa = (i8*)piscina_allocare(p,
                               (memoriae_index)MIB);
              i32 status = semen * 2654435 + XVII;

    dum (bene && locus < n)
    {
        i32 k;

        pars = n - locus > MIB ? MIB : n - locus;
        per (k = ZEPHYRUM; k < pars; k++)
        {
            status    = status * 1103515245 + 12345;
            capsa[k]  = (i8)((status >> XVI) & 0xff);
        }
        bene   = filum_scriptor_octetos_scribere(scriptor, capsa, pars);
        locus  += pars;
    }
    si (scriptor)
    {
        filum_scriptor_claudere(scriptor);
    }
    piscina_destruere(p);
    redde bene;
}

/* SHA-256 fili (hex); vacuum si non legitur */
interior vacuum
_sigillum_fili (
    constans character* via,
             character* hex)
{
                 Piscina* p = piscina_generare_dynamicum("arca_sig",
                                 II * MIB);
     FilumOctetorumLector* lector = filum_octeti_aperire(via, p);
        SigillumContextus  contextus;
                 Sigillum  s;
                       i8* capsa = (i8*)piscina_allocare(p,
                                      (memoriae_index)MIB);
                     s32 lecta;

    hex[ZEPHYRUM] = '\0';
    si (lector)
    {
        sigillum_incipere(&contextus);
        dum ((lecta = filum_octeti_legere(lector, capsa, MIB))
            > ZEPHYRUM)
        {
            sigillum_addere(&contextus, capsa, (memoriae_index)lecta);
        }
        filum_octeti_claudere(lector);
        si (lecta == ZEPHYRUM)
        {
            s = sigillum_finire(&contextus);
            sigillum_hex(&s, hex);
        }
    }
    piscina_destruere(p);
}

/* quot introitus directorium tenet (-I si non aperitur) */
interior s32
_introitus (
    constans character* via,
               Piscina* p)
{
    DirectoriumIterator* iterator = directorium_iterator_aperire(via,
                                       p);
                    s32 n = ZEPHYRUM;

    si (!iterator)
    {
        redde -I;
    }
    dum (directorium_iterator_proximum(iterator))
    {
        n++;
    }
    directorium_iterator_claudere(iterator);
    redde n;
}

interior chorda
_titulus_k (
    constans character* incarnatio,
                   i32  k,
               Piscina* p)
{
    ArcaTerminus t;

    t.k = k;
    t.m = (s64)k * III;
    t.b = (s64)(k / X);
    redde arca_titulus_segmenti(_lit(ARCA_ORBIS_ARCA, p), _lit(REPLICA,
        p), _lit(incarnatio, p), &t, p);
}

interior SimulacrumVitium
_vitium (
    SimulacrumVitiumGenus  genus,
             HttpMethodus  methodus,
       constans character* clavis,
                      i32  status,
       constans character* codex,
                      i32  numerus)
{
    SimulacrumVitium v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.genus     = genus;
    v.methodus  = methodus;
    v.clavis    = clavis;
    v.status    = status;
    v.codex     = codex;
    v.numerus   = numerus;
    redde v;
}

/* ===== tituli ===== */
interior vacuum
_sectio_tituli (
    CredoContextus* c)
{
               Piscina* p           = c->piscina;
                chorda  arca        = _lit(ARCA_ORBIS_ARCA, p);
                chorda  replica     = _lit(REPLICA, p);
                chorda  incarnatio  = _lit(INCARNATIO, p);
          ArcaTerminus  t;
          ArcaTerminus  lectus;
            ArcaAnulus  anulus;
             character  nomen_massae[ARCA_TITULUS_MASSAE_MENSURA];
             character  speratus[CCLVI];
                   s64  m;
                   s64  b;
    constans character* sigillum =
        "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855";

    CREDO_GRADUS("segmentum");
    t.k = VII;
    t.m = (s64)1234;
    t.b = (s64)56;
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_titulus_segmenti(arca, replica,
        incarnatio, &t, p),
        ARCA_ORBIS_ARCA "/" REPLICA "/acta/" INCARNATIO
        "/00000007-0000000000001234-0000000000000056");
    t.k = ARCA_K_MAXIMUS;
    t.m = (s64)9999999999999999L;
    t.b = ZEPHYRUM;
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_titulus_segmenti(arca, replica,
        incarnatio, &t, p),
        ARCA_ORBIS_ARCA "/" REPLICA "/acta/" INCARNATIO
        "/99999999-9999999999999999-0000000000000000");

    CREDO_GRADUS("imago");
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_titulus_imaginis(arca, replica,
        incarnatio, (s64)1234, (s64)56, p),
        ARCA_ORBIS_ARCA "/" REPLICA "/imagines/" INCARNATIO
        "/0000000000001234-0000000000000056");

    CREDO_GRADUS("claves");
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_titulus_clavium(arca, XII, p),
        ARCA_ORBIS_ARCA "/claves/12");
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_titulus_clavium(arca, I, p),
        ARCA_ORBIS_ARCA "/claves/1");

    CREDO_GRADUS("massa");
    arca_orbis_anulum_fingere(&anulus, I);
    CREDO_NECESSE(arca_anulum_titulum_massae(&anulus, sigillum,
        nomen_massae));
    sprintf(speratus, "%s/massae/%s", ARCA_ORBIS_ARCA, nomen_massae);
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_titulus_massae(&anulus, _lit(
        sigillum, p), p), speratus);
    /* titulus massae sigillum ipsum NON continet */
    CREDO_FALSUM(chorda_continet(arca_titulus_massae(&anulus, _lit(
        sigillum, p), p), _lit(sigillum, p)));
    CREDO_CHORDA_VACUA(arca_titulus_massae(&anulus, _lit("e3b0", p),
        p));
    CREDO_CHORDA_VACUA(arca_titulus_massae(NIHIL, _lit(sigillum, p),
        p));

    CREDO_GRADUS("argumenta mala -> vacua");
    t.k = VII;
    t.m = (s64)I;
    t.b = (s64)I;
    CREDO_CHORDA_VACUA(arca_titulus_segmenti(arca, _lit("a/b", p),
        incarnatio, &t, p));
    CREDO_CHORDA_VACUA(arca_titulus_segmenti(arca, _lit("abc", p),
        incarnatio, &t, p));
    CREDO_CHORDA_VACUA(arca_titulus_segmenti(arca, replica,
        chorda_ex_buffer(NIHIL, ZEPHYRUM), &t, p));
    CREDO_CHORDA_VACUA(arca_titulus_segmenti(_lit("..", p), replica,
        incarnatio, &t, p));
    t.k = ZEPHYRUM;
    CREDO_CHORDA_VACUA(arca_titulus_segmenti(arca, replica, incarnatio,
        &t, p));
    t.k = ARCA_K_MAXIMUS + I;
    CREDO_CHORDA_VACUA(arca_titulus_segmenti(arca, replica, incarnatio,
        &t, p));
    t.k = VII;
    t.m = (s64)-I;
    CREDO_CHORDA_VACUA(arca_titulus_segmenti(arca, replica, incarnatio,
        &t, p));
    t.m  = (s64)10000000000000000L;
    CREDO_CHORDA_VACUA(arca_titulus_segmenti(arca, replica, incarnatio,
        &t, p));
    CREDO_CHORDA_VACUA(arca_titulus_imaginis(arca, replica, incarnatio,
        (s64)I, (s64)-I, p));
    CREDO_CHORDA_VACUA(arca_titulus_clavium(arca, ZEPHYRUM, p));
    CREDO_CHORDA_VACUA(arca_titulus_clavium(arca, ARCA_VERSIO_MAXIMA
        + I, p));

    CREDO_GRADUS("lectio: iter");
    CREDO_VERUM(arca_titulum_segmenti_legere(_lit(
        "00000007-0000000000001234-0000000000000056", p), &lectus));
    CREDO_AEQUALIS_I32(lectus.k, VII);
    CREDO_VERUM(lectus.m == (s64)1234);
    CREDO_VERUM(lectus.b == (s64)56);
    CREDO_VERUM(arca_titulum_segmenti_legere(_lit(
        "99999999-9999999999999999-0000000000000000", p), &lectus));
    CREDO_AEQUALIS_I32(lectus.k, ARCA_K_MAXIMUS);
    CREDO_VERUM(lectus.m == (s64)9999999999999999L);
    CREDO_VERUM(arca_titulum_imaginis_legere(_lit(
        "0000000000001234-0000000000000056", p), &m, &b));
    CREDO_VERUM(m == (s64)1234 && b == (s64)56);

    CREDO_GRADUS("lectio: recusationes");
    /* numerus brevis */
    CREDO_FALSUM(arca_titulum_segmenti_legere(_lit(
        "0000007-0000000000001234-0000000000000056", p), &lectus));
    CREDO_FALSUM(arca_titulum_segmenti_legere(_lit(
        "00000007-000000000001234-0000000000000056", p), &lectus));
    /* signum */
    CREDO_FALSUM(arca_titulum_segmenti_legere(_lit(
        "-0000007-0000000000001234-0000000000000056", p), &lectus));
    CREDO_FALSUM(arca_titulum_segmenti_legere(_lit(
        "+0000007-0000000000001234-0000000000000056", p), &lectus));
    /* textus additus */
    CREDO_FALSUM(arca_titulum_segmenti_legere(_lit(
        "00000007-0000000000001234-0000000000000056.x", p), &lectus));
    CREDO_FALSUM(arca_titulum_segmenti_legere(_lit(
        "00000007-0000000000001234-00000000000000560", p), &lectus));
    /* separator alius, signum non decimale, k = 0, vacua */
    CREDO_FALSUM(arca_titulum_segmenti_legere(_lit(
        "00000007_0000000000001234-0000000000000056", p), &lectus));
    CREDO_FALSUM(arca_titulum_segmenti_legere(_lit(
        "0000000a-0000000000001234-0000000000000056", p), &lectus));
    CREDO_FALSUM(arca_titulum_segmenti_legere(_lit(
        "00000000-0000000000001234-0000000000000056", p), &lectus));
    CREDO_FALSUM(arca_titulum_segmenti_legere(chorda_ex_buffer(NIHIL,
        ZEPHYRUM), &lectus));
    CREDO_FALSUM(arca_titulum_imaginis_legere(_lit(
        "000000000001234-0000000000000056", p), &m, &b));
    CREDO_FALSUM(arca_titulum_imaginis_legere(_lit(
        "0000000000001234-0000000000000056x", p), &m, &b));
    CREDO_FALSUM(arca_titulum_imaginis_legere(_lit(
        "00000007-0000000000001234-0000000000000056", p), &m, &b));
    arca_anulum_delere(&anulus);
}

/* ===== enumeratio paginata (Review Focus 4) ===== */
interior vacuum
_sectio_enumeratio_per_paginas (
    CredoContextus* c)
{
         Piscina* p = c->piscina;
       ArcaOrbis  orbis;
          chorda  replica     = _lit(REPLICA, p);
          chorda  incarnatio  = _lit(INCARNATIO, p);
          chorda  causa;
          chorda  mutatus;
    ArcaTerminus  finis;
    ArcaTerminus  notus;
             Xar* segmenta;
             i32  k;
             i32  ante;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    per (k = I; k <= SEGMENTA_MULTA; k++)
    {
        simulacrum_obiectum_ponere(orbis.simulacrum, _titulus_k(
            INCARNATIO, k, p), _lit("x", p));
    }
    /* nomen sine forma et rivus alius: neglecta */
    simulacrum_obiectum_ponere(orbis.simulacrum, _lit(ARCA_ORBIS_ARCA
        "/" REPLICA "/acta/" INCARNATIO "/nota.txt", p), _lit("?", p));
    simulacrum_obiectum_ponere(orbis.simulacrum, _titulus_k(
        INCARNATIO_II, I, p), _lit("x", p));

    CREDO_GRADUS("rivus totus: tres paginae");
    ante = simulacrum_petitiones(orbis.simulacrum);
    CREDO_NECESSE(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, NIHIL, &finis, &causa, p));
    CREDO_AEQUALIS_I32(finis.k, SEGMENTA_MULTA);
    CREDO_VERUM(finis.m == (s64)SEGMENTA_MULTA * III);
    CREDO_VERUM(finis.b == (s64)(SEGMENTA_MULTA / X));
    CREDO_AEQUALIS_I32(simulacrum_petitiones(orbis.simulacrum) - ante,
        III);

    CREDO_GRADUS("segmenta omnia");
    segmenta = arca_situla_segmenta(&orbis.situla, replica, incarnatio,
        &causa, p);
    CREDO_NECESSE_NON_NIHIL(segmenta);
    CREDO_AEQUALIS_I32((i32)xar_numerus(segmenta), SEGMENTA_MULTA);
    CREDO_AEQUALIS_I32(((ArcaInscriptio*)xar_obtinere(segmenta,
        ZEPHYRUM))->terminus.k, I);
    CREDO_AEQUALIS_I32(((ArcaInscriptio*)xar_obtinere(segmenta,
        SEGMENTA_MULTA - I))->terminus.k, SEGMENTA_MULTA);
    CREDO_VERUM(((ArcaInscriptio*)xar_obtinere(segmenta, MCC))->mensura
        == (i64)I);
    CREDO_VERUM(((ArcaInscriptio*)xar_obtinere(segmenta, MCC))->mutatum
        == SIMULACRUM_TEMPUS);

    CREDO_GRADUS("a noto: pagina una");
    notus.k  = 2400;
    notus.m  = (s64)7200;
    notus.b  = (s64)240;
    ante     = simulacrum_petitiones(orbis.simulacrum);
    CREDO_NECESSE(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, &notus, &finis, &causa, p));
    CREDO_AEQUALIS_I32(finis.k, SEGMENTA_MULTA);
    CREDO_VERUM(finis.m == (s64)SEGMENTA_MULTA * III);
    CREDO_AEQUALIS_I32(simulacrum_petitiones(orbis.simulacrum) - ante,
        I);

    CREDO_GRADUS("a noto in fine millenarii: millenarius proximus");
    notus.k  = 1999;
    notus.m  = (s64)5997;
    notus.b  = (s64)199;
    ante     = simulacrum_petitiones(orbis.simulacrum);
    CREDO_NECESSE(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, &notus, &finis, &causa, p));
    CREDO_AEQUALIS_I32(finis.k, SEGMENTA_MULTA);
    CREDO_AEQUALIS_I32(simulacrum_petitiones(orbis.simulacrum) - ante,
        II);

    CREDO_GRADUS("notus est finis ipse");
    notus.k = SEGMENTA_MULTA;
    notus.m = (s64)SEGMENTA_MULTA * III;
    notus.b = (s64)(SEGMENTA_MULTA / X);
    CREDO_NECESSE(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, &notus, &finis, &causa, p));
    CREDO_AEQUALIS_I32(finis.k, SEGMENTA_MULTA);

    CREDO_GRADUS("notus non congruit: enumeratio vincit");
    notus.k  = 2400;
    notus.m  = (s64)7201;
    notus.b  = (s64)240;
    ante     = simulacrum_petitiones(orbis.simulacrum);
    CREDO_NECESSE(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, &notus, &finis, &causa, p));
    CREDO_AEQUALIS_I32(finis.k, SEGMENTA_MULTA);
    CREDO_AEQUALIS_I32(simulacrum_petitiones(orbis.simulacrum) - ante,
        IV);
    notus.k = 2600;
    notus.m = (s64)7800;
    notus.b = (s64)260;
    CREDO_NECESSE(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, &notus, &finis, &causa, p));
    CREDO_AEQUALIS_I32(finis.k, SEGMENTA_MULTA);

    CREDO_GRADUS("rivus vacuus");
    CREDO_NECESSE(arca_situla_finem_rivi(&orbis.situla, replica, _lit(
        INCARNATIO_III, p), NIHIL, &finis, &causa, p));
    CREDO_AEQUALIS_I32(finis.k, ZEPHYRUM);
    CREDO_VERUM(finis.m == ZEPHYRUM && finis.b == ZEPHYRUM);

    CREDO_GRADUS("lacuna: k nominatur");
    _sim_removere(orbis.simulacrum, _titulus_k(INCARNATIO, 1700, p));
    finis.k = 99;
    CREDO_FALSUM(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, NIHIL, &finis, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("00001700", p));
    CREDO_NIHIL(arca_situla_segmenta(&orbis.situla, replica, incarnatio,
        &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("00001700", p));
    /* a noto ANTE lacunam: lacuna videtur */
    notus.k = 1650;
    notus.m = (s64)4950;
    notus.b = (s64)165;
    CREDO_FALSUM(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, &notus, &finis, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("00001700", p));
    /* a noto POST lacunam: non videtur (verificare id facit) */
    notus.k = 2400;
    notus.m = (s64)7200;
    notus.b = (s64)240;
    CREDO_VERUM(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, &notus, &finis, &causa, p));
    CREDO_AEQUALIS_I32(finis.k, SEGMENTA_MULTA);
    simulacrum_obiectum_ponere(orbis.simulacrum, _titulus_k(INCARNATIO,
        1700, p), _lit("x", p));
    CREDO_VERUM(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, NIHIL, &finis, &causa, p));

    CREDO_GRADUS("k iteratum: error");
    mutatus = _lit(ARCA_ORBIS_ARCA "/" REPLICA "/acta/" INCARNATIO
        "/00001800-0000000000005401-0000000000000180", p);
    simulacrum_obiectum_ponere(orbis.simulacrum, mutatus, _lit("x", p));
    CREDO_FALSUM(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, NIHIL, &finis, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("00001800", p));
    _sim_removere(orbis.simulacrum, mutatus);

    CREDO_GRADUS("M decrescens: error");
    _sim_removere(orbis.simulacrum, _titulus_k(INCARNATIO, 1900, p));
    mutatus = _lit(ARCA_ORBIS_ARCA "/" REPLICA "/acta/" INCARNATIO
        "/00001900-0000000000000005-0000000000000190", p);
    simulacrum_obiectum_ponere(orbis.simulacrum, mutatus, _lit("x", p));
    CREDO_FALSUM(arca_situla_finem_rivi(&orbis.situla, replica,
        incarnatio, NIHIL, &finis, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("00001900", p));

    CREDO_GRADUS("enumeratio deficiens: FALSUM, non rivus vacuus");
    simulacrum_vitium_addere(orbis.simulacrum, _vitium(
        SIMULACRUM_VITIUM_STATUS, HTTP_GET, NIHIL, D, "InternalError",
        III));
    CREDO_FALSUM(arca_situla_finem_rivi(&orbis.situla, replica, _lit(
        INCARNATIO_III, p), NIHIL, &finis, &causa, p));
    CREDO_CHORDA_NON_VACUA(causa);
    arca_orbis_claudere(&orbis);
}

/* ===== incarnationes et imagines ===== */
interior vacuum
_sectio_incarnationes (
    CredoContextus* c)
{
      Piscina* p = c->piscina;
    ArcaOrbis  orbis;
       chorda  arca     = _lit(ARCA_ORBIS_ARCA, p);
       chorda  replica  = _lit(REPLICA, p);
       chorda  causa;
          Xar* x;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    simulacrum_obiectum_ponere(orbis.simulacrum, _titulus_k(INCARNATIO,
        I, p), _lit("x", p));
    simulacrum_obiectum_ponere(orbis.simulacrum, _titulus_k(INCARNATIO,
        II, p), _lit("x", p));
    simulacrum_obiectum_ponere(orbis.simulacrum, _titulus_k(
        INCARNATIO_II, I, p), _lit("x", p));
    simulacrum_obiectum_ponere(orbis.simulacrum, arca_titulus_imaginis(
        arca, replica, _lit(INCARNATIO_II, p), (s64)III, ZEPHYRUM, p),
        _lit("im", p));
    /* incarnatio III: imago sola, segmentum nullum */
    simulacrum_obiectum_ponere(orbis.simulacrum, arca_titulus_imaginis(
        arca, replica, _lit(INCARNATIO_III, p), (s64)XX, (s64)III, p),
        _lit("imago", p));
    simulacrum_obiectum_ponere(orbis.simulacrum, arca_titulus_imaginis(
        arca, replica, _lit(INCARNATIO_III, p), (s64)V, (s64)I, p),
        _lit("im", p));
    simulacrum_obiectum_ponere(orbis.simulacrum, _lit(ARCA_ORBIS_ARCA
        "/" REPLICA "/imagines/" INCARNATIO_III "/alia", p), _lit("?",
        p));
    /* replica alia et claves: non huius replicae */
    simulacrum_obiectum_ponere(orbis.simulacrum, _lit(ARCA_ORBIS_ARCA
        "/" REPLICA_ALTERA "/acta/01N0000000000000000000000Z/"
        "00000001-0000000000000001-0000000000000000", p), _lit("x",
        p));
    simulacrum_obiectum_ponere(orbis.simulacrum, _lit(ARCA_ORBIS_ARCA
        "/claves/1", p), _lit("x", p));

    CREDO_GRADUS("incarnationes ordine, ex actis et imaginibus");
    x = arca_situla_incarnationes(&orbis.situla, replica, &causa, p);
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_AEQUALIS_I32((i32)xar_numerus(x), III);
    CREDO_CHORDA_AEQUALIS_LITERIS(*(chorda*)xar_obtinere(x, ZEPHYRUM),
        INCARNATIO);
    CREDO_CHORDA_AEQUALIS_LITERIS(*(chorda*)xar_obtinere(x, I),
        INCARNATIO_II);
    CREDO_CHORDA_AEQUALIS_LITERIS(*(chorda*)xar_obtinere(x, II),
        INCARNATIO_III);

    CREDO_GRADUS("replica sine obiectis: index vacuus");
    x = arca_situla_incarnationes(&orbis.situla, _lit(
        "01M7K0QRG4AW6EX0XFECK5RV7Q", p), &causa, p);
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_AEQUALIS_I32((i32)xar_numerus(x), ZEPHYRUM);

    CREDO_GRADUS("imagines ordine");
    x = arca_situla_imagines(&orbis.situla, replica, _lit(
        INCARNATIO_III, p), &causa, p);
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_AEQUALIS_I32((i32)xar_numerus(x), II);
    CREDO_VERUM(((ArcaInscriptio*)xar_obtinere(x, ZEPHYRUM))->terminus.m
        == (s64)V);
    CREDO_VERUM(((ArcaInscriptio*)xar_obtinere(x, I))->terminus.m
        == (s64)XX);
    CREDO_VERUM(((ArcaInscriptio*)xar_obtinere(x, I))->terminus.b
        == (s64)III);
    CREDO_AEQUALIS_I32(((ArcaInscriptio*)xar_obtinere(x,
        I))->terminus.k,
        ZEPHYRUM);
    CREDO_VERUM(((ArcaInscriptio*)xar_obtinere(x, I))->mensura
        == (i64)V);
    x = arca_situla_imagines(&orbis.situla, replica, _lit(INCARNATIO,
        p), &causa, p);
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_AEQUALIS_I32((i32)xar_numerus(x), ZEPHYRUM);

    CREDO_GRADUS("defectus: NIHIL cum causa");
    simulacrum_vitium_addere(orbis.simulacrum, _vitium(
        SIMULACRUM_VITIUM_STATUS, HTTP_GET, NIHIL, D, "InternalError",
        III));
    CREDO_NIHIL(arca_situla_incarnationes(&orbis.situla, replica,
        &causa, p));
    CREDO_CHORDA_NON_VACUA(causa);
    arca_orbis_claudere(&orbis);
}

/* ===== ponere et capere (memoria) ===== */
interior vacuum
_sectio_ponere_capere (
    CredoContextus* c)
{
      Piscina* p = c->piscina;
    ArcaOrbis  orbis;
    ArcaOrbis  alter;
       chorda  titulus;
       chorda  titulus_alter;
       chorda  planum;
       chorda  repositum;
       chorda  denuo;
       chorda  apertum;
       chorda  causa;
    ArcaGenus  genus  = ARCA_ANULUS;
          b32  iam    = VERUM;
          i32  n      = III * MIB + XVII;
          i32  ante;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    titulus        = _titulus_k(INCARNATIO, I, p);
    titulus_alter  = _titulus_k(INCARNATIO, II, p);
    planum         = _exemplum(p, n, I);

    CREDO_GRADUS("ponere: obiectum sigillatum sub titulo suo");
    CREDO_NECESSE(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        titulus, planum, &iam, &causa, p));
    CREDO_FALSUM(iam);
    repositum = simulacrum_obiectum_corpus(orbis.simulacrum, titulus);
    CREDO_AEQUALIS_I32((i32)repositum.mensura, ARCA_CAPUT_MENSURA + n
        + IV * ARCA_SIGNUM);
    CREDO_FALSUM(chorda_continet(repositum, chorda_sectio(planum,
        ZEPHYRUM, LXIV)));
    CREDO_VERUM(arca_aperire_totum(&orbis.anulus, titulus, repositum, p,
        &apertum, &genus));
    CREDO_AEQUALIS_I32((i32)genus, (i32)ARCA_SEGMENTUM);
    CREDO_VERUM(chorda_aequalis(apertum, planum));
    CREDO_FALSUM(arca_aperire_totum(&orbis.anulus, titulus_alter,
        repositum, p, &apertum, &genus));
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);

    CREDO_GRADUS("capere");
    CREDO_NECESSE(arca_situla_capere(&orbis.situla, titulus,
        ARCA_SEGMENTUM, &apertum, &causa, p));
    CREDO_VERUM(chorda_aequalis(apertum, planum));

    CREDO_GRADUS("ponere iterum: iam aderat, octeti intacti");
    ante = simulacrum_petitiones(orbis.simulacrum);
    CREDO_VERUM(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        titulus, _lit("aliud planum", p), &iam, &causa, p));
    CREDO_VERUM(iam);
    denuo = simulacrum_obiectum_corpus(orbis.simulacrum, titulus);
    CREDO_VERUM(chorda_aequalis(denuo, repositum));
    CREDO_VERUM(arca_situla_capere(&orbis.situla, titulus,
        ARCA_SEGMENTUM, &apertum, &causa, p));
    CREDO_VERUM(chorda_aequalis(apertum, planum));

    CREDO_GRADUS("fortuita nova: idem planum, octeti alii");
    CREDO_NECESSE(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        titulus_alter, planum, &iam, &causa, p));
    CREDO_FALSUM(iam);
    denuo = simulacrum_obiectum_corpus(orbis.simulacrum, titulus_alter);
    CREDO_AEQUALIS_I32((i32)denuo.mensura, (i32)repositum.mensura);
    CREDO_FALSUM(chorda_aequalis(chorda_sectio(denuo, XVI, LX),
        chorda_sectio(repositum, XVI, LX)));
    CREDO_FALSUM(chorda_aequalis(chorda_sectio(denuo,
        ARCA_CAPUT_MENSURA, ARCA_CAPUT_MENSURA + LXIV), chorda_sectio(
        repositum, ARCA_CAPUT_MENSURA, ARCA_CAPUT_MENSURA + LXIV)));

    CREDO_GRADUS("planum vacuum");
    titulus_alter = _titulus_k(INCARNATIO, III, p);
    CREDO_NECESSE(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        titulus_alter, chorda_ex_buffer(NIHIL, ZEPHYRUM), &iam, &causa,
        p));
    apertum = planum;
    CREDO_VERUM(arca_situla_capere(&orbis.situla, titulus_alter,
        ARCA_SEGMENTUM, &apertum, &causa, p));
    CREDO_AEQUALIS_I32((i32)apertum.mensura, ZEPHYRUM);

    CREDO_GRADUS("recusationes");
    titulus_alter = _titulus_k(INCARNATIO, IV, p);
    /* obiectum absens: causa titulum nominat */
    CREDO_FALSUM(arca_situla_capere(&orbis.situla, titulus_alter,
        ARCA_SEGMENTUM, &apertum, &causa, p));
    CREDO_CHORDA_CONTINET(causa, titulus_alter);
    CREDO_AEQUALIS_I32((i32)apertum.mensura, ZEPHYRUM);
    /* planum nimium pro memoria */
    ante = simulacrum_petitiones(orbis.simulacrum);
    CREDO_FALSUM(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        titulus_alter, chorda_ex_buffer((i8*)piscina_allocare(p,
        (memoriae_index)(XVI * MIB)), XVI * MIB), &iam, &causa, p));
    CREDO_CHORDA_NON_VACUA(causa);
    CREDO_AEQUALIS_I32(simulacrum_petitiones(orbis.simulacrum), ante);
    /* genus anuli hic non ponitur; titulus vacuus */
    CREDO_FALSUM(arca_situla_ponere(&orbis.situla, ARCA_ANULUS,
        titulus_alter, planum, &iam, &causa, p));
    CREDO_FALSUM(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        chorda_ex_buffer(NIHIL, ZEPHYRUM), planum, &iam, &causa, p));
    /* sine anulo: nec sigillat nec aperit */
    orbis.situla.anulus = NIHIL;
    CREDO_FALSUM(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        titulus_alter, planum, &iam, &causa, p));
    CREDO_FALSUM(arca_situla_capere(&orbis.situla, titulus,
        ARCA_SEGMENTUM, &apertum, &causa, p));
    orbis.situla.anulus = &orbis.anulus;
    /* identitas arcae in situla alia quam in anulo */
    orbis.situla.arca = _lit("01ARCA0RB1S000000000000001", p);
    CREDO_FALSUM(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        titulus_alter, planum, &iam, &causa, p));
    orbis.situla.arca = _lit(ARCA_ORBIS_ARCA, p);
    CREDO_AEQUALIS_I32(simulacrum_petitiones(orbis.simulacrum), ante);
    CREDO_FALSUM(simulacrum_obiectum_corpus(orbis.simulacrum,
        titulus_alter).mensura > ZEPHYRUM);

    CREDO_GRADUS("anulus alius non aperit");
    CREDO_NECESSE(arca_orbis_creare(&alter, p));
    alter.anulus.magistrae[ZEPHYRUM][ZEPHYRUM] ^= (i8)I;
    simulacrum_obiectum_ponere(alter.simulacrum, titulus, repositum);
    CREDO_FALSUM(arca_situla_capere(&alter.situla, titulus,
        ARCA_SEGMENTUM, &apertum, &causa, p));
    CREDO_CHORDA_CONTINET(causa, titulus);
    arca_orbis_claudere(&alter);
    arca_orbis_claudere(&orbis);
}

/* ===== ponere et capere per fila ===== */
interior vacuum
_sectio_per_fila (
    CredoContextus* c)
{
                    Piscina* p = c->piscina;
                  ArcaOrbis  orbis;
                  character  fons[CCLVI];
                  character  via[CCLVI];
                  character  meta[CCLVI];
                  character  sigillum_fontis[SIGILLUM_HEX_MENSURA];
                  character  sigillum_metae[SIGILLUM_HEX_MENSURA];
                FilumStatus  status;
                     chorda  titulus;
                     chorda  repositum;
                     chorda  causa;
                        b32  iam  = VERUM;
                        i32  n    = XL * MIB + V;
                        i32  ante;
                        i32  k;
    hic_manens constans i32  mensurae[] = {
        ZEPHYRUM, I, MIB - I, MIB, MIB + III, II * MIB
    };

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    sprintf(fons, "%s_fons", orbis.opus);
    CREDO_NECESSE(filum_directorium_creare(fons));
    sprintf(via, "%s/magnum", fons);
    sprintf(meta, "%s/magnum.captum", fons);
    CREDO_NECESSE(_filum_exempli(via, n, VII));
    _sigillum_fili(via, sigillum_fontis);
    titulus = arca_titulus_massae(&orbis.anulus, _lit(sigillum_fontis,
        p), p);
    CREDO_CHORDA_NON_VACUA(titulus);

    CREDO_GRADUS("XL MiB: multipars, pars una in memoria");
    CREDO_NECESSE(arca_situla_ponere_ex_filo(&orbis.situla, ARCA_MASSA,
        titulus, via, &iam, &causa, p));
    CREDO_FALSUM(iam);
    repositum = simulacrum_obiectum_corpus(orbis.simulacrum, titulus);
    CREDO_AEQUALIS_I32((i32)repositum.mensura, ARCA_CAPUT_MENSURA + n
        + XLI * ARCA_SIGNUM);
    CREDO_MINOR_AUT_AEQUALIS_I32(simulacrum_corpus_maximum(
        orbis.simulacrum), (i32)HORREUM_PARS_ORDINARIA);
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);

    CREDO_GRADUS("capere in filum: idem contentum, modus 0600");
    CREDO_NECESSE(arca_situla_capere_in_filum(&orbis.situla, titulus,
        ARCA_MASSA, meta, &causa, p));
    _sigillum_fili(meta, sigillum_metae);
    CREDO_LITERAE_AEQUALES(sigillum_metae, sigillum_fontis);
    CREDO_NECESSE(filum_status(meta, &status));
    CREDO_AEQUALIS_I32((i32)status.modus, 0600);
    CREDO_VERUM((i32)status.mensura == n);
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);

    CREDO_GRADUS("meta exsistens: recusatur, intacta");
    CREDO_FALSUM(arca_situla_capere_in_filum(&orbis.situla, titulus,
        ARCA_MASSA, meta, &causa, p));
    _sigillum_fili(meta, sigillum_metae);
    CREDO_LITERAE_AEQUALES(sigillum_metae, sigillum_fontis);
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);

    CREDO_GRADUS("ponere iterum: HEAD solum, octeti intacti");
    ante = simulacrum_petitiones(orbis.simulacrum);
    CREDO_VERUM(arca_situla_ponere_ex_filo(&orbis.situla, ARCA_MASSA,
        titulus, via, &iam, &causa, p));
    CREDO_VERUM(iam);
    CREDO_AEQUALIS_I32(simulacrum_petitiones(orbis.simulacrum) - ante,
        I);
    CREDO_VERUM(simulacrum_obiectum_corpus(orbis.simulacrum,
        titulus).datum == repositum.datum);
    (vacuum)filum_delere(via);
    (vacuum)filum_delere(meta);

    CREDO_GRADUS("mensurae in finibus frustorum");
    per (k = ZEPHYRUM; k < (i32)(magnitudo(mensurae)
        / magnitudo(mensurae[ZEPHYRUM])); k++)
    {
        character gradus[LXIV];
              i32 frusta = mensurae[k] == ZEPHYRUM ? I
                         : (mensurae[k] + MIB - I) / MIB;

        sprintf(gradus, "mensura %u", (insignatus integer)mensurae[k]);
        CREDO_GRADUS(gradus);
        sprintf(via, "%s/parvum_%u", fons, (insignatus integer)k);
        sprintf(meta, "%s/parvum_%u.captum", fons,
            (insignatus integer)k);
        CREDO_NECESSE(_filum_exempli(via, mensurae[k], k + XX));
        _sigillum_fili(via, sigillum_fontis);
        titulus = arca_titulus_massae(&orbis.anulus, _lit(
            sigillum_fontis, p), p);
        iam = VERUM;
        CREDO_VERUM(arca_situla_ponere_ex_filo(&orbis.situla,
            ARCA_MASSA, titulus, via, &iam, &causa, p));
        CREDO_FALSUM(iam);
        CREDO_AEQUALIS_I32((i32)simulacrum_obiectum_corpus(
            orbis.simulacrum, titulus).mensura, ARCA_CAPUT_MENSURA
            + mensurae[k] + frusta * ARCA_SIGNUM);
        CREDO_VERUM(arca_situla_capere_in_filum(&orbis.situla, titulus,
            ARCA_MASSA, meta, &causa, p));
        _sigillum_fili(meta, sigillum_metae);
        CREDO_LITERAE_AEQUALES(sigillum_metae, sigillum_fontis);
        /* obiectum parvum iterum: condicio, non HEAD - iam aderat */
        CREDO_VERUM(arca_situla_ponere_ex_filo(&orbis.situla,
            ARCA_MASSA, titulus, via, &iam, &causa, p));
        CREDO_VERUM(iam);
    }
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);

    CREDO_GRADUS("recusationes");
    sprintf(via, "%s/abest", fons);
    CREDO_FALSUM(arca_situla_ponere_ex_filo(&orbis.situla, ARCA_MASSA,
        _titulus_k(INCARNATIO, IX, p), via, &iam, &causa, p));
    CREDO_CHORDA_NON_VACUA(causa);
    orbis.situla.opus = "/tmp/arca_opus_quod_non_est";
    sprintf(via, "%s/parvum_1", fons);
    CREDO_FALSUM(arca_situla_ponere_ex_filo(&orbis.situla, ARCA_MASSA,
        _titulus_k(INCARNATIO, IX, p), via, &iam, &causa, p));
    orbis.situla.opus = orbis.opus;
    CREDO_FALSUM(simulacrum_obiectum_corpus(orbis.simulacrum,
        _titulus_k(INCARNATIO, IX, p)).mensura > ZEPHYRUM);
    (vacuum)filum_arborem_delere(fons);
    arca_orbis_claudere(&orbis);
}

/* ===== genus alienum ===== */
interior vacuum
_sectio_genus_alienum (
    CredoContextus* c)
{
      Piscina* p = c->piscina;
    ArcaOrbis  orbis;
    character  meta[CCLVI];
       chorda  titulus;
       chorda  planum;
       chorda  apertum;
       chorda  causa;
          b32  iam;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    sprintf(meta, "%s_captum", orbis.opus);
    titulus  = _titulus_k(INCARNATIO, I, p);
    planum   = _exemplum(p, MM, III);
    CREDO_NECESSE(arca_situla_ponere(&orbis.situla, ARCA_MASSA, titulus,
        planum, &iam, &causa, p));
    apertum = planum;
    CREDO_FALSUM(arca_situla_capere(&orbis.situla, titulus,
        ARCA_SEGMENTUM, &apertum, &causa, p));
    CREDO_AEQUALIS_I32((i32)apertum.mensura, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(causa, titulus);
    CREDO_FALSUM(arca_situla_capere_in_filum(&orbis.situla, titulus,
        ARCA_IMAGO, meta, &causa, p));
    CREDO_CHORDA_CONTINET(causa, titulus);
    CREDO_FALSUM(filum_existit(meta));
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);
    /* genus rectum: ambo aperiunt */
    CREDO_VERUM(arca_situla_capere(&orbis.situla, titulus, ARCA_MASSA,
        &apertum, &causa, p));
    CREDO_VERUM(chorda_aequalis(apertum, planum));
    CREDO_VERUM(arca_situla_capere_in_filum(&orbis.situla, titulus,
        ARCA_MASSA, meta, &causa, p));
    CREDO_VERUM(filum_existit(meta));
    (vacuum)filum_delere(meta);
    arca_orbis_claudere(&orbis);
}

/* ===== obiectum laesum ===== */
interior vacuum
_sectio_obiectum_laesum (
    CredoContextus* c)
{
      Piscina* p = c->piscina;
    ArcaOrbis  orbis;
    character  meta[CCLVI];
       chorda  titulus;
       chorda  planum;
       chorda  sanum;
       chorda  apertum;
       chorda  causa;
          b32  iam;
          i32  n       = II * MIB + D * MXXIV;
          i32  plenum  = ARCA_FRUSTUM + ARCA_SIGNUM;
          i32  k;
    /* loci octeti mutandi: genus in capite, clavis involuta, frustum
     * I, frustum II, signum frusti ultimi */
    i32 loci[V];
    /* mensurae sectionis: in capite, post caput, in fine frusti I,
     * in fine frusti II (finis frusti pleni), medio frusto II, uno
     * octeto ante finem, V octeti post frustum I (minus signo) */
    i32 sectiones[VII];

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    sprintf(meta, "%s_captum", orbis.opus);
    titulus  = _titulus_k(INCARNATIO, I, p);
    planum   = _exemplum(p, n, IX);
    CREDO_NECESSE(arca_situla_ponere(&orbis.situla, ARCA_MASSA, titulus,
        planum, &iam, &causa, p));
    sanum = chorda_transcribere(simulacrum_obiectum_corpus(
        orbis.simulacrum, titulus), p);
    CREDO_AEQUALIS_I32((i32)sanum.mensura, ARCA_CAPUT_MENSURA + n + III
        * ARCA_SIGNUM);
    loci[ZEPHYRUM]       = V;
    loci[I]              = XXX;
    loci[II]             = ARCA_CAPUT_MENSURA + C;
    loci[III]            = ARCA_CAPUT_MENSURA + plenum + C;
    loci[IV]             = (i32)sanum.mensura - I;
    sectiones[ZEPHYRUM]  = L;
    sectiones[I]         = ARCA_CAPUT_MENSURA;
    sectiones[II]        = ARCA_CAPUT_MENSURA + plenum;
    sectiones[III]       = ARCA_CAPUT_MENSURA + II * plenum;
    sectiones[IV]        = ARCA_CAPUT_MENSURA + plenum + M;
    sectiones[V]         = (i32)sanum.mensura - I;
    sectiones[VI]        = ARCA_CAPUT_MENSURA + plenum + V;

    per (k = ZEPHYRUM; k < V; k++)
    {
           chorda laesum = chorda_transcribere(sanum, p);
        character gradus[LXIV];

        sprintf(gradus, "octetus %u mutatus",
            (insignatus integer)loci[k]);
        CREDO_GRADUS(gradus);
        laesum.datum[loci[k]] ^= (i8)I;
        simulacrum_obiectum_ponere(orbis.simulacrum, titulus, laesum);
        apertum = planum;
        CREDO_FALSUM(arca_situla_capere(&orbis.situla, titulus,
            ARCA_MASSA, &apertum, &causa, p));
        CREDO_AEQUALIS_I32((i32)apertum.mensura, ZEPHYRUM);
        CREDO_CHORDA_CONTINET(causa, titulus);
        CREDO_FALSUM(arca_situla_capere_in_filum(&orbis.situla, titulus,
            ARCA_MASSA, meta, &causa, p));
        CREDO_CHORDA_CONTINET(causa, titulus);
        CREDO_FALSUM(filum_existit(meta));
        CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);
    }
    per (k = ZEPHYRUM; k < VII; k++)
    {
        character gradus[LXIV];

        sprintf(gradus, "sectum ad %u",
            (insignatus integer)sectiones[k]);
        CREDO_GRADUS(gradus);
        simulacrum_obiectum_ponere(orbis.simulacrum, titulus,
            chorda_sectio(sanum, ZEPHYRUM, sectiones[k]));
        CREDO_FALSUM(arca_situla_capere(&orbis.situla, titulus,
            ARCA_MASSA, &apertum, &causa, p));
        CREDO_FALSUM(arca_situla_capere_in_filum(&orbis.situla, titulus,
            ARCA_MASSA, meta, &causa, p));
        CREDO_CHORDA_CONTINET(causa, titulus);
        CREDO_FALSUM(filum_existit(meta));
        CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);
    }

    CREDO_GRADUS("octeti additi post finem");
    simulacrum_obiectum_ponere(orbis.simulacrum, titulus,
        chorda_concatenare(sanum, _exemplum(p, XXXII, II), p));
    CREDO_FALSUM(arca_situla_capere(&orbis.situla, titulus, ARCA_MASSA,
        &apertum, &causa, p));
    CREDO_FALSUM(arca_situla_capere_in_filum(&orbis.situla, titulus,
        ARCA_MASSA, meta, &causa, p));
    CREDO_FALSUM(filum_existit(meta));

    CREDO_GRADUS("sub titulo alio");
    simulacrum_obiectum_ponere(orbis.simulacrum, _titulus_k(INCARNATIO,
        II, p), sanum);
    CREDO_FALSUM(arca_situla_capere_in_filum(&orbis.situla, _titulus_k(
        INCARNATIO, II, p), ARCA_MASSA, meta, &causa, p));
    CREDO_FALSUM(filum_existit(meta));

    CREDO_GRADUS("sanum restitutum aperit");
    simulacrum_obiectum_ponere(orbis.simulacrum, titulus, sanum);
    CREDO_VERUM(arca_situla_capere(&orbis.situla, titulus, ARCA_MASSA,
        &apertum, &causa, p));
    CREDO_VERUM(chorda_aequalis(apertum, planum));
    CREDO_VERUM(arca_situla_capere_in_filum(&orbis.situla, titulus,
        ARCA_MASSA, meta, &causa, p));
    CREDO_VERUM(filum_mensura(meta) == (memoriae_index)n);
    (vacuum)filum_delere(meta);
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);
    arca_orbis_claudere(&orbis);
}

/* ===== vitia transitoria ===== */
interior vacuum
_sectio_vitia_transitoria (
    CredoContextus* c)
{
      Piscina* p = c->piscina;
    ArcaOrbis  orbis;
       chorda  titulus;
       chorda  planum;
       chorda  apertum;
       chorda  causa;
          b32  iam = VERUM;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    planum = _exemplum(p, MM, IV);

    CREDO_GRADUS("503 semel, deinde successus: obiectum unum");
    titulus = _titulus_k(INCARNATIO, I, p);
    simulacrum_vitium_addere(orbis.simulacrum, _vitium(
        SIMULACRUM_VITIUM_STATUS, HTTP_PUT, NIHIL, DIII, "SlowDown",
        I));
    CREDO_VERUM(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        titulus, planum, &iam, &causa, p));
    CREDO_FALSUM(iam);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, I);
    CREDO_VERUM(arca_situla_capere(&orbis.situla, titulus,
        ARCA_SEGMENTUM, &apertum, &causa, p));
    CREDO_VERUM(chorda_aequalis(apertum, planum));

    CREDO_GRADUS("responsum perditum: nostrum est, non 'iam aderat'");
    titulus = _titulus_k(INCARNATIO, II, p);
    simulacrum_vitium_addere(orbis.simulacrum, _vitium(
        SIMULACRUM_VITIUM_SCRIBERE_ABRUMPERE, HTTP_PUT, NIHIL,
        ZEPHYRUM, NIHIL, I));
    iam = VERUM;
    CREDO_VERUM(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        titulus, planum, &iam, &causa, p));
    CREDO_FALSUM(iam);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, II);
    CREDO_VERUM(arca_situla_capere(&orbis.situla, titulus,
        ARCA_SEGMENTUM, &apertum, &causa, p));
    CREDO_VERUM(chorda_aequalis(apertum, planum));

    CREDO_GRADUS("GET 503 semel");
    simulacrum_vitium_addere(orbis.simulacrum, _vitium(
        SIMULACRUM_VITIUM_STATUS, HTTP_GET, NIHIL, DIII, "SlowDown",
        I));
    CREDO_VERUM(arca_situla_capere(&orbis.situla, titulus,
        ARCA_SEGMENTUM, &apertum, &causa, p));
    CREDO_VERUM(chorda_aequalis(apertum, planum));

    CREDO_GRADUS("defectus durus: FALSUM, causa titulum nominat");
    titulus = _titulus_k(INCARNATIO, III, p);
    simulacrum_vitium_addere(orbis.simulacrum, _vitium(
        SIMULACRUM_VITIUM_STATUS, HTTP_PUT, NIHIL, D, "InternalError",
        III));
    CREDO_FALSUM(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        titulus, planum, &iam, &causa, p));
    CREDO_CHORDA_CONTINET(causa, titulus);
    CREDO_FALSUM(chorda_continet(causa, _lit(ARCA_ORBIS_SECRETUM, p)));
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, II);
    /* conatus proximus succedit */
    CREDO_VERUM(arca_situla_ponere(&orbis.situla, ARCA_SEGMENTUM,
        titulus, planum, &iam, &causa, p));
    CREDO_FALSUM(iam);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, III);
    arca_orbis_claudere(&orbis);
}

/* ===== adest ===== */
interior vacuum
_sectio_adest (
    CredoContextus* c)
{
      Piscina* p = c->piscina;
    ArcaOrbis  orbis;
       chorda  titulus;
       chorda  causa;
          b32  adest    = FALSUM;
          i64  mensura  = ZEPHYRUM;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    titulus = _titulus_k(INCARNATIO, I, p);
    simulacrum_obiectum_ponere(orbis.simulacrum, titulus, _lit(
        "quinque", p));
    CREDO_VERUM(arca_situla_adest(&orbis.situla, titulus, &adest,
        &mensura, &causa, p));
    CREDO_VERUM(adest);
    CREDO_VERUM(mensura == (i64)VII);
    CREDO_VERUM(arca_situla_adest(&orbis.situla, titulus, &adest, NIHIL,
        &causa, p));
    CREDO_VERUM(adest);
    /* sine anulo quoque (lector solus) */
    orbis.situla.anulus = NIHIL;
    CREDO_VERUM(arca_situla_adest(&orbis.situla, _titulus_k(INCARNATIO,
        II, p), &adest, &mensura, &causa, p));
    CREDO_FALSUM(adest);
    CREDO_VERUM(mensura == ZEPHYRUM);
    /* quaestio deficiens absentia NON est */
    adest = VERUM;
    simulacrum_vitium_addere(orbis.simulacrum, _vitium(
        SIMULACRUM_VITIUM_STATUS, HTTP_HEAD, NIHIL, D, "InternalError",
        III));
    CREDO_FALSUM(arca_situla_adest(&orbis.situla, titulus, &adest,
        &mensura, &causa, p));
    CREDO_FALSUM(adest);
    CREDO_CHORDA_CONTINET(causa, titulus);
    arca_orbis_claudere(&orbis);
}

/* ===== claves ===== */
interior b32
_anuli_aequales (
    constans ArcaAnulus* a,
    constans ArcaAnulus* b)
{
    redde memcmp(a, b, magnitudo(ArcaAnulus)) == ZEPHYRUM;
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
       Piscina* p = c->piscina;
     ArcaOrbis  orbis;
    ArcaAnulus  primus;
    ArcaAnulus  secundus;
    ArcaAnulus  lectus;
    ArcaAnulus  tertius;
     character  via[CCLVI];
     character  phrasis[ARCA_PHRASIS_MENSURA];
     character  phrasis_nova[ARCA_PHRASIS_MENSURA];
     character  phrasis_aliena[ARCA_PHRASIS_MENSURA];
     character  canonica[ARCA_PHRASIS_MENSURA];
   FilumStatus  status;
        chorda  situla;
        chorda  arca;
        chorda  causa;
        chorda  obiectum;
           i32  versio  = ZEPHYRUM;
           i32  summa   = ZEPHYRUM;
           i32  obiecta;
           i32  ante;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    situla = _lit(SIMULACRUM_SITULA, p);
    sprintf(via, "%s/anulus", orbis.opus);

    CREDO_GRADUS("condere cum vitio positionis: nec filum nec phrasis");
    simulacrum_vitium_addere(orbis.simulacrum, _vitium(
        SIMULACRUM_VITIUM_STATUS, HTTP_PUT, NIHIL, D, "InternalError",
        III));
    phrasis[ZEPHYRUM] = 'x';
    CREDO_FALSUM(arca_claves_condere(orbis.horreum, situla, via,
        phrasis, &causa, p));
    CREDO_AEQUALIS_I32((i32)phrasis[ZEPHYRUM], ZEPHYRUM);
    CREDO_FALSUM(filum_existit(via));
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, ZEPHYRUM);
    CREDO_CHORDA_NON_VACUA(causa);

    CREDO_GRADUS("condere: claves/1 et filum 0600 congruunt");
    CREDO_NECESSE(arca_claves_condere(orbis.horreum, situla, via,
        phrasis, &causa, p));
    CREDO_VERUM(arca_phrasim_normare(_lit(phrasis, p), canonica));
    CREDO_LITERAE_AEQUALES(canonica, phrasis);
    CREDO_NECESSE(arca_anulum_ex_filo(via, &primus));
    CREDO_NECESSE(filum_status(via, &status));
    CREDO_AEQUALIS_I32((i32)status.modus, 0600);
    CREDO_AEQUALIS_I32(primus.numerus, I);
    arca = _lit(primus.arca, p);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, I);
    obiectum = simulacrum_obiectum_corpus(orbis.simulacrum,
        arca_titulus_clavium(arca, I, p));
    CREDO_AEQUALIS_I32(arca_anuli_versionem_legere(obiectum), I);
    /* phrasis forma monstrata lecta (cum lineola et minusculis) */
    CREDO_NECESSE(arca_claves_aperire(orbis.horreum, situla, arca,
        arca_phrasim_monstrare(phrasis, p), &lectus, &versio, &summa,
        &causa, p));
    CREDO_AEQUALIS_I32(versio, I);
    CREDO_AEQUALIS_I32(summa, I);
    CREDO_VERUM(_anuli_aequales(&lectus, &primus));

    CREDO_GRADUS("condere iterum: recusatur, nihil mutatur");
    obiecta = orbis.simulacrum->numerus;
    CREDO_FALSUM(arca_claves_condere(orbis.horreum, situla, via,
        phrasis_nova, &causa, p));
    CREDO_AEQUALIS_I32((i32)phrasis_nova[ZEPHYRUM], ZEPHYRUM);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, obiecta);
    CREDO_NECESSE(arca_anulum_ex_filo(via, &lectus));
    CREDO_VERUM(_anuli_aequales(&lectus, &primus));

    CREDO_GRADUS("phrasis male scripta: nulla petitio");
    memcpy(phrasis_aliena, phrasis, ARCA_PHRASIS_MENSURA);
    /* signum VIII probatio est: mutatum SEMPER recusatur (signum
     * aliud mutatum una vice ex XXXII fortuito congrueret) */
    phrasis_aliena[VII]  = phrasis[VII] == '2' ? '3' : '2';
    ante                 = simulacrum_petitiones(orbis.simulacrum);
    CREDO_FALSUM(arca_claves_aperire(orbis.horreum, situla, arca, _lit(
        phrasis_aliena, p), &lectus, &versio, &summa, &causa, p));
    CREDO_AEQUALIS_I32(simulacrum_petitiones(orbis.simulacrum), ante);
    CREDO_FALSUM(chorda_continet(causa, _lit(phrasis_aliena, p)));

    CREDO_GRADUS("magistram addere cum phrasi aliena: recusatur");
    CREDO_NECESSE(arca_phrasim_generare(phrasis_aliena));
    CREDO_FALSUM(arca_claves_magistram_addere(orbis.horreum, situla,
        via, _lit(phrasis_aliena, p), &versio, &causa, p));
    CREDO_FALSUM(chorda_continet(causa, _lit(phrasis_aliena, p)));
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, obiecta);
    CREDO_NECESSE(arca_anulum_ex_filo(via, &lectus));
    CREDO_VERUM(_anuli_aequales(&lectus, &primus));

    CREDO_GRADUS("magistram addere: claves/2 et filum, ambo cum II");
    CREDO_NECESSE(arca_claves_magistram_addere(orbis.horreum, situla,
        via, _lit(phrasis, p), &versio, &causa, p));
    CREDO_AEQUALIS_I32(versio, II);
    CREDO_NECESSE(arca_anulum_ex_filo(via, &secundus));
    CREDO_AEQUALIS_I32(secundus.numerus, II);
    CREDO_VERUM(memcmp(secundus.magistrae[ZEPHYRUM],
        primus.magistrae[ZEPHYRUM], ARCA_CLAVIS) == ZEPHYRUM);
    CREDO_VERUM(memcmp(secundus.magistrae[I], primus.magistrae[
        ZEPHYRUM], ARCA_CLAVIS) != ZEPHYRUM);
    CREDO_VERUM(memcmp(secundus.nomina, primus.nomina, ARCA_CLAVIS)
        == ZEPHYRUM);
    CREDO_LITERAE_AEQUALES(secundus.arca, primus.arca);
    CREDO_NECESSE(filum_status(via, &status));
    CREDO_AEQUALIS_I32((i32)status.modus, 0600);
    CREDO_NECESSE(arca_claves_aperire(orbis.horreum, situla, arca, _lit(
        phrasis, p), &lectus, &versio, &summa, &causa, p));
    CREDO_AEQUALIS_I32(versio, II);
    CREDO_AEQUALIS_I32(summa, II);
    CREDO_VERUM(_anuli_aequales(&lectus, &secundus));

    CREDO_GRADUS("phrasim mutare: claves/3 nova aperit; vetus II");
    CREDO_NECESSE(arca_claves_phrasim_mutare(orbis.horreum, situla, via,
        phrasis_nova, &versio, &causa, p));
    CREDO_AEQUALIS_I32(versio, III);
    CREDO_VERUM(strcmp(phrasis_nova, phrasis) != ZEPHYRUM);
    CREDO_NECESSE(arca_anulum_ex_filo(via, &lectus));
    CREDO_VERUM(_anuli_aequales(&lectus, &secundus));
    CREDO_NECESSE(arca_claves_aperire(orbis.horreum, situla, arca, _lit(
        phrasis_nova, p), &lectus, &versio, &summa, &causa, p));
    CREDO_AEQUALIS_I32(versio, III);
    CREDO_AEQUALIS_I32(summa, III);
    CREDO_VERUM(_anuli_aequales(&lectus, &secundus));
    /* phrasis vetus versionem III NON aperit, sed II adhuc */
    CREDO_NECESSE(arca_claves_aperire(orbis.horreum, situla, arca, _lit(
        phrasis, p), &lectus, &versio, &summa, &causa, p));
    CREDO_AEQUALIS_I32(versio, II);
    CREDO_AEQUALIS_I32(summa, III);
    CREDO_VERUM(_anuli_aequales(&lectus, &secundus));
    /* phrasis vetus magistram addere non potest (summam non aperit) */
    obiecta = orbis.simulacrum->numerus;
    CREDO_FALSUM(arca_claves_magistram_addere(orbis.horreum, situla,
        via, _lit(phrasis, p), &versio, &causa, p));
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, obiecta);

    CREDO_GRADUS("vitium in positione: filum intactum, nihil novum");
    simulacrum_vitium_addere(orbis.simulacrum, _vitium(
        SIMULACRUM_VITIUM_STATUS, HTTP_PUT, NIHIL, D, "InternalError",
        III));
    CREDO_FALSUM(arca_claves_magistram_addere(orbis.horreum, situla,
        via, _lit(phrasis_nova, p), &versio, &causa, p));
    CREDO_FALSUM(chorda_continet(causa, _lit(phrasis_nova, p)));
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, obiecta);
    CREDO_NECESSE(arca_anulum_ex_filo(via, &lectus));
    CREDO_VERUM(_anuli_aequales(&lectus, &secundus));
    simulacrum_vitium_addere(orbis.simulacrum, _vitium(
        SIMULACRUM_VITIUM_STATUS, HTTP_PUT, NIHIL, D, "InternalError",
        III));
    phrasis_aliena[ZEPHYRUM] = 'x';
    CREDO_FALSUM(arca_claves_phrasim_mutare(orbis.horreum, situla, via,
        phrasis_aliena, &versio, &causa, p));
    CREDO_AEQUALIS_I32((i32)phrasis_aliena[ZEPHYRUM], ZEPHYRUM);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, obiecta);

    CREDO_GRADUS("situla filum una magistra superat: filum completur");
    tertius = secundus;
    CREDO_NECESSE(arca_anulum_magistram_addere(&tertius));
    {
        Piscina* curta = piscina_generare_dynamicum("arca_claves_pr",
            LXXII * MIB);

        obiectum = chorda_transcribere(arca_anulum_sigillare(&tertius,
            phrasis_nova, IV, curta), p);
        piscina_destruere(curta);
    }
    CREDO_CHORDA_NON_VACUA(obiectum);
    simulacrum_obiectum_ponere(orbis.simulacrum, arca_titulus_clavium(
        arca, IV, p), obiectum);
    obiecta = orbis.simulacrum->numerus;
    CREDO_NECESSE(arca_claves_magistram_addere(orbis.horreum, situla,
        via, _lit(phrasis_nova, p), &versio, &causa, p));
    CREDO_AEQUALIS_I32(versio, IV);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, obiecta);
    CREDO_NECESSE(arca_anulum_ex_filo(via, &lectus));
    CREDO_VERUM(_anuli_aequales(&lectus, &tertius));

    CREDO_GRADUS("obiecta aliena supra: neglecta, summa monstrata");
    simulacrum_obiectum_ponere(orbis.simulacrum, arca_titulus_clavium(
        arca, IX, p), _lit("non est obiectum arcae", p));
    simulacrum_obiectum_ponere(orbis.simulacrum, chorda_concatenare(
        arca, _lit("/claves/x", p), p), _lit("?", p));
    simulacrum_obiectum_ponere(orbis.simulacrum, chorda_concatenare(
        arca, _lit("/claves/010", p), p), _lit("?", p));
    CREDO_NECESSE(arca_claves_aperire(orbis.horreum, situla, arca, _lit(
        phrasis_nova, p), &lectus, &versio, &summa, &causa, p));
    CREDO_AEQUALIS_I32(versio, IV);
    CREDO_AEQUALIS_I32(summa, IX);
    CREDO_VERUM(_anuli_aequales(&lectus, &tertius));

    CREDO_GRADUS("defectus retis ad versionem veterem NON labitur");
    simulacrum_vitium_addere(orbis.simulacrum, _vitium(
        SIMULACRUM_VITIUM_STATUS, HTTP_GET, chorda_ut_cstr(
        arca_titulus_clavium(arca, IX, p), p), D, "InternalError",
        III));
    CREDO_FALSUM(arca_claves_aperire(orbis.horreum, situla, arca, _lit(
        phrasis_nova, p), &lectus, &versio, &summa, &causa, p));
    CREDO_AEQUALIS_I32(lectus.numerus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(causa, _lit("claves/9", p));

    CREDO_GRADUS("arca alia: claves desunt");
    CREDO_FALSUM(arca_claves_aperire(orbis.horreum, situla, _lit(
        ARCA_ORBIS_ARCA, p), _lit(phrasis_nova, p), &lectus, &versio,
        &summa, &causa, p));
    CREDO_CHORDA_NON_VACUA(causa);

    CREDO_GRADUS("obiectum arcae alterius sub arca nostra: recusatur");
    /* claves/1 (versio I, phrasis prima) sub identitate alia copiatum */
    simulacrum_obiectum_ponere(orbis.simulacrum, arca_titulus_clavium(
        _lit(ARCA_ORBIS_ARCA, p), I, p), simulacrum_obiectum_corpus(
        orbis.simulacrum, arca_titulus_clavium(arca, I, p)));
    CREDO_FALSUM(arca_claves_aperire(orbis.horreum, situla, _lit(
        ARCA_ORBIS_ARCA, p), _lit(phrasis, p), &lectus, &versio, &summa,
        &causa, p));
    CREDO_AEQUALIS_I32(lectus.numerus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(versio, ZEPHYRUM);

    CREDO_GRADUS("anulus fili a situla discrepat: nihil additur");
    _sim_removere(orbis.simulacrum, arca_titulus_clavium(arca, IX, p));
    _sim_removere(orbis.simulacrum, chorda_concatenare(arca, _lit(
        "/claves/010", p), p));
    obiecta = orbis.simulacrum->numerus;
    sprintf(via, "%s/anulus_alter", orbis.opus);
    lectus                   = tertius;
    lectus.nomina[ZEPHYRUM]  ^= (i8)I;
    CREDO_NECESSE(arca_anulum_in_filum(&lectus, via));
    CREDO_FALSUM(arca_claves_magistram_addere(orbis.horreum, situla,
        via, _lit(phrasis_nova, p), &versio, &causa, p));
    lectus                                = tertius;
    lectus.magistrae[ZEPHYRUM][ZEPHYRUM]  ^= (i8)I;
    CREDO_NECESSE(arca_anulum_in_filum(&lectus, via));
    CREDO_FALSUM(arca_claves_magistram_addere(orbis.horreum, situla,
        via, _lit(phrasis_nova, p), &versio, &causa, p));
    /* filum situlam superat (magistra quam situla nescit) */
    lectus = tertius;
    CREDO_NECESSE(arca_anulum_magistram_addere(&lectus));
    CREDO_NECESSE(arca_anulum_in_filum(&lectus, via));
    CREDO_FALSUM(arca_claves_magistram_addere(orbis.horreum, situla,
        via, _lit(phrasis_nova, p), &versio, &causa, p));
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, obiecta);
    /* anulus congruens: additur (versio V) */
    CREDO_NECESSE(arca_anulum_in_filum(&tertius, via));
    CREDO_VERUM(arca_claves_magistram_addere(orbis.horreum, situla,
        via, _lit(phrasis_nova, p), &versio, &causa, p));
    CREDO_AEQUALIS_I32(versio, V);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, obiecta + I);

    CREDO_GRADUS("sine filo anuli: addere et mutare recusantur");
    sprintf(via, "%s/abest", orbis.opus);
    CREDO_FALSUM(arca_claves_magistram_addere(orbis.horreum, situla,
        via, _lit(phrasis_nova, p), &versio, &causa, p));
    CREDO_FALSUM(arca_claves_phrasim_mutare(orbis.horreum, situla, via,
        phrasis_aliena, &versio, &causa, p));
    CREDO_FALSUM(filum_existit(via));
    arca_anulum_delere(&primus);
    arca_anulum_delere(&secundus);
    arca_anulum_delere(&tertius);
    arca_anulum_delere(&lectus);
    arca_orbis_claudere(&orbis);
}

/* ===== memoria localis ===== */
interior vacuum
_sectio_memoria (
    CredoContextus* c)
{
         Piscina* p = c->piscina;
       character  via[CCLVI];
       character  novum[CCLXXX];
       character  signum[MONETA_NANOID_PLAGULAE_MENSURA];
    ArcaTerminus  t;
    ArcaTerminus  lectus;
          chorda  incarnatio;
             i32  k;
    hic_manens constans character* laesa[] = {
        "",
        "arca-memoria 2\nincarnatio " INCARNATIO "\nk 7\nm 1234\nb 56\n",
        "arca-memoria 1\nincarnatio " INCARNATIO "\nk 7\nm 1234\n",
        "arca-memoria 1\nincarnatio " INCARNATIO "\nk 7\nm 1234\nb 56",
        "arca-memoria 1\nincarnatio " INCARNATIO "\nk 7\nm 1234\nb 56\n\n",
        "arca-memoria 1\nincarnatio " INCARNATIO "\nk 07\nm 1234\nb 56\n",
        "arca-memoria 1\nincarnatio " INCARNATIO "\nk 7\nm -1\nb 56\n",
        "arca-memoria 1\nincarnatio " INCARNATIO "\nk 7\nm +1\nb 56\n",
        "arca-memoria 1\nincarnatio " INCARNATIO "\nm 1234\nk 7\nb 56\n",
        "arca-memoria 1\nincarnatio a/b\nk 7\nm 1234\nb 56\n",
        "arca-memoria 1\nincarnatio \nk 7\nm 1234\nb 56\n",
        "arca-memoria 1\nincarnatio " INCARNATIO "\nk 7 \nm 1234\nb 56\n",
        "arca-memoria 1\nincarnatio " INCARNATIO "\nk 100000000\nm 1\nb 1\n",
        "arca-memoria 1\nincarnatio " INCARNATIO
            "\nk 7\nm 99999999999999999999\nb 1\n",
        "arca-memoria 1\r\nincarnatio " INCARNATIO "\r\nk 7\r\nm 1\r\nb 1\r\n"
    };

    (vacuum)moneta_nanoid_plagulae(signum);
    sprintf(via, "/tmp/arca_memoria_%s.arca", signum);
    sprintf(novum, "%s.novum", via);

    CREDO_GRADUS("absens");
    CREDO_FALSUM(arca_memoria_legere(via, &incarnatio, &lectus, p));

    CREDO_GRADUS("iter et forma exacta");
    t.k = VII;
    t.m = (s64)1234;
    t.b = (s64)56;
    CREDO_NECESSE(arca_memoria_scribere(via, _lit(INCARNATIO, p), &t));
    CREDO_FALSUM(filum_existit(novum));
    CREDO_CHORDA_AEQUALIS_LITERIS(filum_legere_totum(via, p),
        "arca-memoria 1\nincarnatio " INCARNATIO "\nk 7\nm 1234\nb 56\n");
    memset(&lectus, ZEPHYRUM, magnitudo(lectus));
    CREDO_NECESSE(arca_memoria_legere(via, &incarnatio, &lectus, p));
    CREDO_CHORDA_AEQUALIS_LITERIS(incarnatio, INCARNATIO);
    CREDO_AEQUALIS_I32(lectus.k, VII);
    CREDO_VERUM(lectus.m == (s64)1234 && lectus.b == (s64)56);

    CREDO_GRADUS("superscribitur; zephyri et maxima");
    t.k = ZEPHYRUM;
    t.m = ZEPHYRUM;
    t.b = ZEPHYRUM;
    CREDO_NECESSE(arca_memoria_scribere(via, _lit(INCARNATIO_II, p),
        &t));
    CREDO_NECESSE(arca_memoria_legere(via, &incarnatio, &lectus, p));
    CREDO_CHORDA_AEQUALIS_LITERIS(incarnatio, INCARNATIO_II);
    CREDO_AEQUALIS_I32(lectus.k, ZEPHYRUM);
    t.k = ARCA_K_MAXIMUS;
    t.m = (s64)9999999999999999L;
    t.b = (s64)9999999999999999L;
    CREDO_NECESSE(arca_memoria_scribere(via, _lit(INCARNATIO, p), &t));
    CREDO_NECESSE(arca_memoria_legere(via, &incarnatio, &lectus, p));
    CREDO_AEQUALIS_I32(lectus.k, ARCA_K_MAXIMUS);
    CREDO_VERUM(lectus.b == (s64)9999999999999999L);

    CREDO_GRADUS("argumenta mala: nihil scribitur");
    (vacuum)filum_delere(via);
    t.k = ARCA_K_MAXIMUS + I;
    t.m = ZEPHYRUM;
    t.b = ZEPHYRUM;
    CREDO_FALSUM(arca_memoria_scribere(via, _lit(INCARNATIO, p), &t));
    t.k = I;
    t.m = (s64)-I;
    CREDO_FALSUM(arca_memoria_scribere(via, _lit(INCARNATIO, p), &t));
    t.m  = ZEPHYRUM;
    CREDO_FALSUM(arca_memoria_scribere(via, _lit("a b", p), &t));
    CREDO_FALSUM(filum_existit(via));
    CREDO_FALSUM(filum_existit(novum));

    CREDO_GRADUS("filum laesum ut absens");
    per (k = ZEPHYRUM; k < (i32)(magnitudo(laesa)
        / magnitudo(laesa[ZEPHYRUM])); k++)
    {
        character gradus[XXXII];

        sprintf(gradus, "laesum %u", (insignatus integer)k);
        CREDO_GRADUS(gradus);
        CREDO_NECESSE(filum_scribere_literis(via, laesa[k]));
        lectus.k = 77;
        CREDO_FALSUM(arca_memoria_legere(via, &incarnatio, &lectus, p));
    }
    (vacuum)filum_delere(via);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tituli", _sectio_tituli, NIHIL, NIHIL, NIHIL, NIHIL },
    { "enumeratio paginata", _sectio_enumeratio_per_paginas, NIHIL,
        NIHIL,
        NIHIL, NIHIL },
    { "incarnationes et imagines", _sectio_incarnationes, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "ponere et capere", _sectio_ponere_capere, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "per fila", _sectio_per_fila, NIHIL, NIHIL, "gravis", NIHIL },
    { "genus alienum", _sectio_genus_alienum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "obiectum laesum", _sectio_obiectum_laesum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "vitia transitoria", _sectio_vitia_transitoria, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "adest", _sectio_adest, NIHIL, NIHIL, NIHIL, NIHIL },
    { "claves", _sectio_claves, NIHIL, NIHIL, "gravis", NIHIL },
    { "memoria", _sectio_memoria, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("arca_situla", SECTIONES);
}
