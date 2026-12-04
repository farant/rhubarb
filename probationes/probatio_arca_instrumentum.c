/* probatio_arca_instrumentum.c - quae bin/arca agit (arca-plan-2
 * T10): profilum, lineae relationis, et cursus totus mandatorum
 * contra S3 fictum (init, seal, snapshot, status, verify, rotate,
 * phrase, restore cum anulo et cum phrasi). */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "xar.h"
#include "filum.h"
#include "volumen.h"
#include "credo.h"
#include "arca_anulus.h"
#include "arca_phrasis.h"
#include "arca_volumen.h"
#include "arca_situla.h"
#include "arca.h"
#include "arca_instrumentum.h"
#include "arca_orbis.h"
#include <stdio.h>
#include <string.h>

#define ARCA_EXEMPLI      "01ARCA0RB1S000000000000000"
#define REPLICA_EXEMPLI   "01M7K0QRG4AW6EX0XFECK5RV7N"
#define INCARNATIO_EXEMPLI "01M7K0QRG4AW6EX0XFECK5RV8P"

interior chorda
_lit (
    constans character* litterae,
               Piscina* p)
{
    redde chorda_ex_literis(litterae, p);
}

interior b32
_continet (
                chorda  fenum,
    constans character* acus,
               Piscina* p)
{
    redde chorda_continet(fenum, _lit(acus, p));
}

/* filum textus cum "@D" per directorium substituto */
interior b32
_filum_scribere (
    constans character* via,
    constans character* forma,
    constans character* directorium,
               Piscina* p)
{
    ChordaAedificator* a = chorda_aedificator_creare(p, DXII);
        FilumScriptor* scriptor;
                  b32  bene;

    dum (*forma)
    {
        si (forma[ZEPHYRUM] == '@' && forma[I] == 'D')
        {
            chorda_aedificator_appendere_literis(a, directorium);
            forma += II;
            perge;
        }
        chorda_aedificator_appendere_character(a, *forma);
        forma++;
    }
    scriptor = filum_scriptor_aperire(via, FILUM_MODUS_CREARE, p);
    si (!scriptor)
    {
        redde FALSUM;
    }
    bene = filum_scriptor_scribere(scriptor,
        chorda_aedificator_spectare(
        a));
    filum_scriptor_claudere(scriptor);
    redde bene;
}

/* directorium temporarium cum "opus" intus */
interior b32
_directorium (
    ArcaOrbis* o,
    character* d)
{
    character opus[CCLVI];

    sprintf(d, "%s/domus", o->opus);
    sprintf(opus, "%s/opus", d);
    redde filum_directorium_creare(d) && filum_directorium_creare(opus);
}

/* ===== profilum ===== */

nomen structura {
    constans character* forma;
    constans character* nominatum;
} ProfilumMalum;

hic_manens constans ProfilumMalum PROFILA_MALA[] = {
    { "<arca situla=\"s\" anulus=\"@D/anulus\" opus=\"@D/opus\"/>",
        "horreum" },
    { "<arca horreum=\"h\" situla=\"\" anulus=\"@D/anulus\""
        " opus=\"@D/opus\"/>", "situla" },
    { "<arca horreum=\"h\" situla=\"s\" anulus=\"@D/anulus\"/>",
        "opus" },
    { "<arca horreum=\"h\" situla=\"s\" anulus=\"@D/anulus\""
        " opus=\"@D/nullum\"/>", "opus" },
    { "<arca horreum=\"h\" situla=\"s\" anulus=\"@D/anulus\""
        " opus=\"@D/opus\" clavis=\"x\"/>", "clavis" },
    { "<arca horreum=\"h\" situla=\"s\" anulus=\"@D/anulus\""
        " opus=\"@D/opus\"><massa via=\"x\"/></arca>", "massa" },
    { "<arca horreum=\"h\" situla=\"s\" anulus=\"@D/anulus\""
        " opus=\"@D/opus\"><volumen/></arca>", "via" },
    { "<arca horreum=\"h\" situla=\"s\" anulus=\"@D/anulus\""
        " opus=\"@D/opus\"><volumen via=\"x\" replica=\"y\"/></arca>",
        "replica" },
    { "<arca horreum=\"h\" situla=\"s\" arca=\"BREVIS\""
        " opus=\"@D/opus\"/>", "arca" },
    { "<arca horreum=\"h\" situla=\"s\" opus=\"@D/opus\"/>", "anulus" },
    { "<arca horreum=\"h\" situla=\"s\" anulus=\"@D/apertus\""
        " opus=\"@D/opus\"/>", "0600" },
    { "<arca horreum=\"h\" situla=\"s\" anulus=\"@D/opus\""
        " opus=\"@D/opus\"/>", "anulus" },
    { "<horreum horreum=\"h\" situla=\"s\" anulus=\"@D/anulus\""
        " opus=\"@D/opus\"/>", "radix" },
    { "<arca horreum=\"h\" situla=\"s\" anulus=\"@D/anulus\""
        " opus=\"@D/opus\"", "STML" },
    { NIHIL, NIHIL }
};

interior vacuum
_sectio_profilum (
    CredoContextus* c)
{
         Piscina* p = c->piscina;
       ArcaOrbis  orbis;
    ArcaProfilum  profilum;
       character  d[CCLVI];
       character  via[CCCLXXXIV];
       character  alia[CCCLXXXIV];
          chorda  causa;
             i32  k;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    CREDO_NECESSE(_directorium(&orbis, d));
    sprintf(via, "%s/profilum.stml", d);

    CREDO_GRADUS("profilum bonum");
    CREDO_NECESSE(_filum_scribere(via,
        "<arca horreum=\"r2-arca\" situla=\"domus-arca\"\n"
        "      anulus=\"@D/anulus\" opus=\"~/opus\">\n"
        "  <!-- servus -->\n"
        "  <volumen via=\"@D/a.volumen\"/>\n"
        "  <volumen via=\"~/b.volumen\"/>\n"
        "</arca>\n", d, p));
    CREDO_NECESSE(arca_profilum_legere(via, d, &profilum, &causa, p));
    CREDO_CHORDA_AEQUALIS_LITERIS(profilum.horreum, "r2-arca");
    CREDO_CHORDA_AEQUALIS_LITERIS(profilum.situla, "domus-arca");
    CREDO_AEQUALIS_S32((s32)profilum.arca.mensura, ZEPHYRUM);
    sprintf(alia, "%s/anulus", d);
    CREDO_NECESSE_NON_NIHIL(profilum.anulus);
    CREDO_LITERAE_AEQUALES(profilum.anulus, alia);
    sprintf(alia, "%s/opus", d);
    CREDO_LITERAE_AEQUALES(profilum.opus, alia);
    CREDO_NECESSE(profilum.volumina && xar_numerus(profilum.volumina)
        == II);
    sprintf(alia, "%s/a.volumen", d);
    CREDO_CHORDA_AEQUALIS_LITERIS(*(chorda*)xar_obtinere(
        profilum.volumina, ZEPHYRUM), alia);
    sprintf(alia, "%s/b.volumen", d);
    CREDO_CHORDA_AEQUALIS_LITERIS(*(chorda*)xar_obtinere(
        profilum.volumina, I), alia);

    CREDO_GRADUS("tilde sine domo recusatur");
    CREDO_FALSUM(arca_profilum_legere(via, NIHIL, &profilum, &causa,
        p));
    CREDO_VERUM(_continet(causa, "~", p));

    CREDO_GRADUS("anulus exsistens modi 0600; machina sine anulo");
    sprintf(alia, "%s/anulus", d);
    CREDO_NECESSE(_filum_scribere(alia, "x\n", d, p));
    CREDO_NECESSE(filum_modum_ponere(alia, 0600));
    CREDO_VERUM(arca_profilum_legere(via, d, &profilum, &causa, p));
    (vacuum)filum_delere(alia);
    CREDO_NECESSE(_filum_scribere(via,
        "<arca horreum=\"h\" situla=\"s\" arca=\"" ARCA_EXEMPLI "\""
        " opus=\"@D/opus\"/>", d, p));
    CREDO_NECESSE(arca_profilum_legere(via, d, &profilum, &causa, p));
    CREDO_NIHIL(profilum.anulus);
    CREDO_CHORDA_AEQUALIS_LITERIS(profilum.arca, ARCA_EXEMPLI);
    CREDO_VERUM(profilum.volumina && xar_numerus(profilum.volumina)
        == ZEPHYRUM);

    CREDO_GRADUS("profila mala: causa nominat, viam tacet");
    sprintf(alia, "%s/apertus", d);
    CREDO_NECESSE(_filum_scribere(alia, "x\n", d, p));
    CREDO_NECESSE(filum_modum_ponere(alia, 0644));
    per (k = ZEPHYRUM; PROFILA_MALA[k].forma; k++)
    {
        CREDO_NECESSE(_filum_scribere(via, PROFILA_MALA[k].forma, d,
            p));
        causa.mensura = ZEPHYRUM;
        CREDO_FALSUM(arca_profilum_legere(via, d, &profilum, &causa,
            p));
        CREDO_VERUM(_continet(causa, PROFILA_MALA[k].nominatum, p));
        CREDO_FALSUM(_continet(causa, d, p));
    }

    CREDO_GRADUS("filum absens");
    sprintf(via, "%s/nullum.stml", d);
    CREDO_FALSUM(arca_profilum_legere(via, d, &profilum, &causa, p));
    CREDO_VERUM(causa.mensura > ZEPHYRUM);
    CREDO_FALSUM(_continet(causa, d, p));

    arca_orbis_claudere(&orbis);
}

/* ===== lineae ===== */

interior vacuum
_sectio_relatio (
    CredoContextus* c)
{
          Piscina* p = c->piscina;
      ArcaRelatio  relatio;
    ArcaInspectio  inspectio;
       ArcaStatus  status;
           chorda  replica = _lit(REPLICA_EXEMPLI, p);

    memset(&relatio, ZEPHYRUM, magnitudo(relatio));
    relatio.segmenta    = II;
    relatio.acta        = (s64)CXXXVII;
    relatio.massae      = IV;
    relatio.massae_iam  = I;
    relatio.octeti      = (i64)5242880;
    relatio.finis.k     = XII;
    relatio.finis.m     = (s64)CXXXVII;
    relatio.finis.b     = (s64)IV;
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_relationem_formare("seal",
        replica, &relatio, p),
        "arca seal " REPLICA_EXEMPLI ": segmenta 2 acta 137 massae 4"
        " (iam 1) octeti 5242880 imago 0 finis"
        " 00000012-0000000000000137-0000000000000004");
    relatio.imago = VERUM;
    CREDO_VERUM(_continet(arca_relationem_formare("snapshot", replica,
        &relatio, p), "arca snapshot " REPLICA_EXEMPLI ": ", p));
    CREDO_VERUM(_continet(arca_relationem_formare("snapshot", replica,
        &relatio, p), " imago 1 finis ", p));

    memset(&inspectio, ZEPHYRUM, magnitudo(inspectio));
    inspectio.incarnatio  = _lit(INCARNATIO_EXEMPLI, p);
    inspectio.segmenta    = III;
    inspectio.massae      = IV;
    inspectio.imagines    = I;
    inspectio.specimen    = V;
    inspectio.finis.k     = III;
    inspectio.finis.m     = (s64)CXXXVII;
    inspectio.finis.b     = (s64)IV;
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_inspectionem_formare(replica,
        &inspectio, (s64)CXXXVII, ZEPHYRUM, p),
        "arca verify " REPLICA_EXEMPLI ": incarnatio "
        INCARNATIO_EXEMPLI " segmenta 3 massae 4 imagines 1 specimen 5"
        " acta 137 vitia 0 finis"
        " 00000003-0000000000000137-0000000000000004");
    CREDO_VERUM(_continet(arca_inspectionem_formare(replica, &inspectio,
        (s64)-I, II, p), " specimen 5 acta - vitia 2 finis ", p));

    memset(&status, ZEPHYRUM, magnitudo(status));
    status.incarnatio            = _lit(INCARNATIO_EXEMPLI, p);
    status.finis                 = inspectio.finis;
    status.segmentum_novissimum  = (MomentumSec)996400L;
    status.claves_versio         = II;
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_statum_formare(replica, &status,
        (MomentumSec)1000000L, p),
        "arca status " REPLICA_EXEMPLI ": incarnatio "
        INCARNATIO_EXEMPLI " finis"
        " 00000003-0000000000000137-0000000000000004 segmentum 3600 s"
        " imago nulla claves 2");
    status.imago_novissima = (MomentumSec)1000050L;
    CREDO_VERUM(_continet(arca_statum_formare(replica, &status,
        (MomentumSec)1000000L, p), " imago 0 s claves 2", p));
    status.segmentum_novissimum = ZEPHYRUM;
    CREDO_VERUM(_continet(arca_statum_formare(replica, &status,
        (MomentumSec)1000000L, p), " segmentum nullum imago ", p));

    CREDO_GRADUS("linea defectus vias celat");
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_defectum_formare("seal", replica,
        _lit("anulus /Users/x/.rhubarb/arca/domus.anulus legi\nnequit",
        p), p),
        "arca seal " REPLICA_EXEMPLI ": DEFECTUS anulus (via celata)"
        " legi nequit");
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_defectum_formare("status",
        replica, _lit("/a/.rhubarb/b", p), p),
        "arca status " REPLICA_EXEMPLI ": DEFECTUS (via celata)");
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_defectum_formare("status",
        replica, _lit("enumeratio defecit", p), p),
        "arca status " REPLICA_EXEMPLI ": DEFECTUS enumeratio defecit");
}

/* ===== cursus totus ===== */

nomen structura {
            ArcaOrbis orbis;
         ArcaProfilum profilum;
     ArcaInstrumentum instrumentum;
            character d[CCLVI];
            character anulus[CCCLXXXIV];
            character opus[CCCLXXXIV];
            character vivum[CCCLXXXIV];
} Cursus;

interior chorda
_exitus (
    Cursus* u)
{
    redde chorda_aedificator_spectare(u->instrumentum.exitus);
}

interior chorda
_monita (
    Cursus* u)
{
    redde chorda_aedificator_spectare(u->instrumentum.monita);
}

interior vacuum
_purgare (
    Cursus* u)
{
    chorda_aedificator_reset(u->instrumentum.exitus);
    chorda_aedificator_reset(u->instrumentum.monita);
}

/* nec exitus nec monita secretum continent */
interior b32
_tacet (
                Cursus* u,
    constans character* secretum,
               Piscina* p)
{
    redde !_continet(_exitus(u), secretum, p) && !_continet(_monita(u),
        secretum, p);
}

interior Xar*
_viae (
    constans character* prima,
    constans character* secunda,
               Piscina* p)
{
       Xar* x = xar_creare(p, magnitudo(chorda));
    chorda* locus;

    locus   = (chorda*)xar_addere(x);
    *locus  = _lit(prima, p);
    si (secunda)
    {
        locus   = (chorda*)xar_addere(x);
        *locus  = _lit(secunda, p);
    }
    redde x;
}

interior b32
_cursum_parare (
     Cursus* u,
    Piscina* p)
{
    Volumen* v;
        i32  k;
        b32  bene;

    memset(u, ZEPHYRUM, magnitudo(*u));
    si (   !arca_orbis_creare(&u->orbis, p) || !_directorium(&u->orbis,
        u->d))
    {
        redde FALSUM;
    }
    sprintf(u->anulus, "%s/anulus", u->d);
    sprintf(u->opus, "%s/opus", u->d);
    sprintf(u->vivum, "%s/vivum.volumen", u->d);
    v     = volumen_creare(p, u->vivum);
    bene  = v != NIHIL
        && volumen_plagulam_condere(v, _lit("a.txt", p), _lit(
            "contentum primum", p), "genita")
        && volumen_plagulam_condere(v, _lit("b.txt", p), _lit(
            "contentum secundum", p), "genita");
    per (k = ZEPHYRUM; bene && k < VII; k++)
    {
        bene = volumen_actum_appendere(v, "nota.scripta", _lit(
            "{\"n\":\"1\"}", p)) > ZEPHYRUM;
    }
    si (v)
    {
        volumen_claudere(v);
    }
    u->profilum.horreum       = _lit("fictum", p);
    u->profilum.situla        = _lit(SIMULACRUM_SITULA, p);
    u->profilum.anulus        = u->anulus;
    u->profilum.opus          = u->opus;
    u->profilum.volumina      = _viae(u->vivum, NIHIL, p);
    u->instrumentum.profilum  = &u->profilum;
    u->instrumentum.horreum   = u->orbis.horreum;
    u->instrumentum.exitus    = chorda_aedificator_creare(p, DXII);
    u->instrumentum.monita    = chorda_aedificator_creare(p, DXII);
    u->instrumentum.nunc      = (MomentumSec)(1710504000L + 100L);
    redde bene;
}

interior b32
_acta_addere (
    constans character* via,
                   i32  n,
               Piscina* p)
{
    Volumen* v     = volumen_aperire(p, via);
        b32  bene  = v != NIHIL;
        i32  k;

    per (k = ZEPHYRUM; bene && k < n; k++)
    {
        bene = volumen_actum_appendere(v, "nota.scripta", _lit(
            "{\"n\":\"2\"}", p)) > ZEPHYRUM;
    }
    si (v)
    {
        volumen_claudere(v);
    }
    redde bene;
}

/* index obiecti primi cuius clavis 'pars' continet; -I si nullum */
interior s32
_obiectum_cum (
             ArcaOrbis* o,
    constans character* pars,
               Piscina* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < o->simulacrum->numerus; k++)
    {
        si (_continet(o->simulacrum->obiecta[k].clavis, pars, p))
        {
            redde (s32)k;
        }
    }
    redde -I;
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
         Cursus  u;
     ArcaAnulus  anulus;
     ArcaAnulus  alter;
    FilumStatus  status_fili;
      FilumSera* sera;
        Volumen* v;
        Volumen* r;
      character  phrasis[ARCA_PHRASIS_MENSURA];
      character  nova[ARCA_PHRASIS_MENSURA];
      character  monstrata[ARCA_PHRASIS_MENSURA + VIII];
      character  linea[DXII];
      character  via[CCCLXXXIV];
      character  alia[CCCLXXXIV];
      character  replica[MONETA_ULID_MENSURA];
      character  arca[MONETA_ULID_MENSURA];
         chorda  vacua;
         chorda  clavis;
         chorda  corpus;
            s64  m;
            s32  k;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    CREDO_NECESSE(_cursum_parare(&u, p));
    v = volumen_aperire(p, u.vivum);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_NECESSE(volumen_replica(v).mensura == XXVI);
    memcpy(replica, volumen_replica(v).datum, XXVI);
    replica[XXVI] = '\0';
    volumen_claudere(v);

    CREDO_GRADUS("init");
    memset(phrasis, ZEPHYRUM, magnitudo(phrasis));
    CREDO_AEQUALIS_S32(arca_instrumentum_condere(&u.instrumentum,
        phrasis, p), ARCA_EXITUS_BENE);
    CREDO_NECESSE(phrasis[ZEPHYRUM] != '\0');
    CREDO_NECESSE(filum_status(u.anulus, &status_fili));
    CREDO_AEQUALIS_S32((s32)(status_fili.modus & 0777), (s32)0600);
    CREDO_NECESSE(arca_anulum_ex_filo(u.anulus, &anulus));
    memcpy(arca, anulus.arca, MONETA_ULID_MENSURA);
    arca_anulum_delere(&anulus);
    sprintf(linea, "arca init %s: claves 1\n", arca);
    CREDO_CHORDA_AEQUALIS_LITERIS(_exitus(&u), linea);
    {
        chorda forma = arca_phrasim_monstrare(phrasis, p);

        CREDO_NECESSE(forma.mensura > ZEPHYRUM && forma.mensura
            < (s32)magnitudo(monstrata));
        memcpy(monstrata, forma.datum, (size_t)forma.mensura);
        monstrata[forma.mensura] = '\0';
    }
    CREDO_VERUM(_tacet(&u, phrasis, p) && _tacet(&u, monstrata, p));

    CREDO_GRADUS("init iterum recusatur");
    _purgare(&u);
    memset(nova, ZEPHYRUM, magnitudo(nova));
    CREDO_AEQUALIS_S32(arca_instrumentum_condere(&u.instrumentum, nova,
        p), ARCA_EXITUS_DEFECTUS);
    CREDO_VERUM(_continet(_exitus(&u), "DEFECTUS", p));
    CREDO_VERUM(nova[ZEPHYRUM] == '\0');

    CREDO_GRADUS("init: profilum quod arcam iam nominat recusatur");
    {
        ArcaProfilum nominans = u.profilum;

        sprintf(alia, "%s/anulus.alter", u.d);
        nominans.anulus          = alia;
        nominans.arca            = _lit(ARCA_EXEMPLI, p);
        u.instrumentum.profilum  = &nominans;
        k                        = (s32)u.orbis.scripturae;
        _purgare(&u);
        CREDO_AEQUALIS_S32(arca_instrumentum_condere(&u.instrumentum,
            nova, p), ARCA_EXITUS_DEFECTUS);
        CREDO_FALSUM(filum_existit(alia));
        CREDO_AEQUALIS_S32((s32)u.orbis.scripturae, k);

        CREDO_GRADUS("arca profili ab arca anuli differt: recusatur");
        nominans.anulus = u.anulus;
        _purgare(&u);
        CREDO_AEQUALIS_S32(arca_instrumentum_sigillare(&u.instrumentum,
            p), ARCA_EXITUS_DEFECTUS);
        CREDO_VERUM(_continet(_exitus(&u), "differunt", p));
        CREDO_AEQUALIS_S32((s32)u.orbis.scripturae, k);
        nominans.arca = _lit(arca, p);
        _purgare(&u);
        CREDO_AEQUALIS_S32(arca_instrumentum_statum(&u.instrumentum,
            _lit(REPLICA_EXEMPLI, p), p), ARCA_EXITUS_DEFECTUS);
        CREDO_FALSUM(_continet(_exitus(&u), "differunt", p));
        u.instrumentum.profilum = &u.profilum;
    }

    CREDO_GRADUS("seal: cursus primus, deinde nihil novi");
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_sigillare(&u.instrumentum, p),
        ARCA_EXITUS_BENE);
    sprintf(linea, "arca seal %s: segmenta 1 acta ", replica);
    CREDO_VERUM(chorda_incipit(_exitus(&u), _lit(linea, p)));
    CREDO_VERUM(_continet(_exitus(&u), " imago 1 finis 00000001-", p));
    sprintf(alia, "%s.arca", u.vivum);
    CREDO_VERUM(filum_existit(alia));
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_sigillare(&u.instrumentum, p),
        ARCA_EXITUS_BENE);
    sprintf(linea, "arca seal %s: segmenta 0 acta 0 massae 0 (iam 0)"
        " octeti 0 imago 0 finis 00000001-", replica);
    CREDO_VERUM(chorda_incipit(_exitus(&u), _lit(linea, p)));
    CREDO_AEQUALIS_S32((s32)_monita(&u).mensura, ZEPHYRUM);

    CREDO_GRADUS("sera occupata: defectus, nihil scriptum");
    sprintf(alia, "%s.arca.sera", u.vivum);
    sera = filum_seram_capere(alia, ZEPHYRUM, p);
    CREDO_NECESSE_NON_NIHIL(sera);
    CREDO_NECESSE(_acta_addere(u.vivum, III, p));
    _purgare(&u);
    k = (s32)u.orbis.scripturae;
    CREDO_AEQUALIS_S32(arca_instrumentum_sigillare(&u.instrumentum, p),
        ARCA_EXITUS_DEFECTUS);
    CREDO_VERUM(_continet(_exitus(&u), "DEFECTUS", p));
    CREDO_VERUM(_continet(_exitus(&u), "sera", p));
    CREDO_AEQUALIS_S32((s32)u.orbis.scripturae, k);
    filum_seram_liberare(sera);

    CREDO_GRADUS("volumen absens cetera non impedit");
    sprintf(via, "%s/absens.volumen", u.d);
    u.profilum.volumina = _viae(via, u.vivum, p);
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_imaginem(&u.instrumentum, p),
        ARCA_EXITUS_DEFECTUS);
    CREDO_VERUM(_continet(_exitus(&u), "DEFECTUS", p));
    sprintf(linea, "arca snapshot %s: segmenta 1 acta 3 ", replica);
    CREDO_VERUM(_continet(_exitus(&u), linea, p));
    CREDO_VERUM(_continet(_exitus(&u), " imago 1 finis 00000002-", p));
    CREDO_FALSUM(filum_existit(via));
    sprintf(alia, "%s.arca.sera", via);
    CREDO_FALSUM(filum_existit(alia));
    u.profilum.volumina = _viae(u.vivum, NIHIL, p);

    CREDO_GRADUS("status: aetates et versio clavium");
    v = volumen_aperire(p, u.vivum);
    CREDO_NECESSE_NON_NIHIL(v);
    m = volumen_seq_ultimum(v);
    volumen_claudere(v);
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_statum(&u.instrumentum, vacua,
        p), ARCA_EXITUS_BENE);
    sprintf(linea, "arca status %s: incarnatio %s finis"
        " 00000002-%016ld-%016ld segmentum 100 s imago 100 s"
        " claves 1\n",
        replica, replica, (longus)m, (longus)II);
    CREDO_CHORDA_AEQUALIS_LITERIS(_exitus(&u), linea);

    CREDO_GRADUS("status sine anulo, replica nominata");
    {
        ArcaProfilum sine = u.profilum;

        sine.anulus              = NIHIL;
        sine.arca                = _lit(arca, p);
        sine.volumina            = xar_creare(p, magnitudo(chorda));
        u.instrumentum.profilum  = &sine;
        _purgare(&u);
        CREDO_AEQUALIS_S32(arca_instrumentum_statum(&u.instrumentum,
            _lit(replica, p), p), ARCA_EXITUS_BENE);
        CREDO_CHORDA_AEQUALIS_LITERIS(_exitus(&u), linea);
        _purgare(&u);
        CREDO_AEQUALIS_S32(arca_instrumentum_statum(&u.instrumentum,
            _lit(REPLICA_EXEMPLI, p), p), ARCA_EXITUS_DEFECTUS);
        CREDO_VERUM(_continet(_exitus(&u), "arca status "
            REPLICA_EXEMPLI ": DEFECTUS", p));
        u.instrumentum.profilum = &u.profilum;
    }

    CREDO_GRADUS("verify sana, cum specimine et actis");
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_verificare(&u.instrumentum,
        vacua, V, VERUM, p), ARCA_EXITUS_BENE);
    sprintf(linea, "arca verify %s: incarnatio %s segmenta 2 massae 2"
        " imagines 2 specimen 4 acta %ld vitia 0 finis 00000002-",
        replica, replica, (longus)m);
    CREDO_VERUM(chorda_incipit(_exitus(&u), _lit(linea, p)));
    CREDO_AEQUALIS_S32((s32)_monita(&u).mensura, ZEPHYRUM);
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_verificare(&u.instrumentum,
        _lit(replica, p), ZEPHYRUM, VERUM, p), ARCA_EXITUS_USUS);

    CREDO_GRADUS("verify: massa absens nominatur, exitus I");
    k = _obiectum_cum(&u.orbis, "/massae/", p);
    CREDO_NECESSE(k >= ZEPHYRUM);
    clavis = u.orbis.simulacrum->obiecta[k].clavis;
    corpus = u.orbis.simulacrum->obiecta[k].corpus;
    _sim_removere(u.orbis.simulacrum, clavis);
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_verificare(&u.instrumentum,
        _lit(replica, p), ZEPHYRUM, FALSUM, p), ARCA_EXITUS_DEFECTUS);
    CREDO_VERUM(_continet(_exitus(&u), " vitia 1 finis ", p));
    CREDO_VERUM(_continet(_exitus(&u), " acta - ", p));
    CREDO_VERUM(chorda_incipit(_monita(&u), _lit("vitium ", p)));
    CREDO_VERUM(chorda_continet(_monita(&u), clavis));
    simulacrum_obiectum_ponere(u.orbis.simulacrum, clavis, corpus);

    CREDO_GRADUS("rotate: phrasis mala recusatur et tacetur");
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_magistram(&u.instrumentum,
        _lit("0000-0000 arca arca arca arca arca", p), p),
        ARCA_EXITUS_DEFECTUS);
    CREDO_VERUM(_continet(_exitus(&u), "DEFECTUS", p));
    CREDO_VERUM(_tacet(&u, "0000-0000", p));
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_magistram(&u.instrumentum,
        _lit(monstrata, p), p), ARCA_EXITUS_BENE);
    sprintf(linea, "arca rotate %s: claves 2\n", arca);
    CREDO_CHORDA_AEQUALIS_LITERIS(_exitus(&u), linea);
    CREDO_VERUM(_tacet(&u, phrasis, p) && _tacet(&u, monstrata, p));
    CREDO_NECESSE(arca_anulum_ex_filo(u.anulus, &anulus));
    CREDO_AEQUALIS_I32(anulus.numerus, II);
    arca_anulum_delere(&anulus);

    CREDO_GRADUS("seal post rotationem");
    CREDO_NECESSE(_acta_addere(u.vivum, II, p));
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_sigillare(&u.instrumentum, p),
        ARCA_EXITUS_BENE);
    sprintf(linea, "arca seal %s: segmenta 1 acta 2 ", replica);
    CREDO_VERUM(chorda_incipit(_exitus(&u), _lit(linea, p)));

    CREDO_GRADUS("phrase: nova, vetus non revocatur");
    _purgare(&u);
    memset(nova, ZEPHYRUM, magnitudo(nova));
    CREDO_AEQUALIS_S32(arca_instrumentum_phrasim(&u.instrumentum, nova,
        p), ARCA_EXITUS_BENE);
    CREDO_NECESSE(nova[ZEPHYRUM] != '\0');
    CREDO_VERUM(strcmp(nova, phrasis) != ZEPHYRUM);
    sprintf(linea, "arca phrase %s: claves 3\n", arca);
    CREDO_CHORDA_AEQUALIS_LITERIS(_exitus(&u), linea);
    CREDO_VERUM(_continet(_monita(&u), "vetus", p));
    CREDO_VERUM(_tacet(&u, nova, p) && _tacet(&u, phrasis, p));

    CREDO_GRADUS("restore cum anulo fili");
    v = volumen_aperire(p, u.vivum);
    CREDO_NECESSE_NON_NIHIL(v);
    m = volumen_seq_ultimum(v);
    sprintf(via, "%s/restitutum.volumen", u.d);
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_restituere(&u.instrumentum,
        _lit(replica, p), via, vacua, FALSUM, vacua, p),
        ARCA_EXITUS_BENE);
    sprintf(linea, "arca restore %s: segmenta ", replica);
    CREDO_VERUM(chorda_incipit(_exitus(&u), _lit(linea, p)));
    CREDO_VERUM(_continet(_exitus(&u), " imago 1 finis 00000003-", p));
    CREDO_VERUM(_continet(_monita(&u), "imagin", p));
    r = volumen_aperire(p, via);
    CREDO_NECESSE_NON_NIHIL(r);
    CREDO_AEQUALIS_S64(volumen_seq_ultimum(r), m);
    CREDO_VERUM(chorda_aequalis(volumen_replica(r), volumen_replica(
        v)));
    CREDO_FALSUM(chorda_aequalis(arca_volumen_incarnatio(r, p),
        arca_volumen_incarnatio(v, p)));
    volumen_claudere(r);
    volumen_claudere(v);

    CREDO_GRADUS("restore in viam exsistentem recusatur");
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_restituere(&u.instrumentum,
        _lit(replica, p), via, vacua, FALSUM, vacua, p),
        ARCA_EXITUS_DEFECTUS);
    CREDO_VERUM(_continet(_exitus(&u), "DEFECTUS", p));

    CREDO_GRADUS("machina nova: sine anulo phrasis poscitur");
    {
        ArcaProfilum novum = u.profilum;
           character anulus_novus[CCCLXXXIV];

        sprintf(anulus_novus, "%s/anulus.novus", u.d);
        novum.anulus             = anulus_novus;
        novum.arca               = _lit(arca, p);
        novum.volumina           = xar_creare(p, magnitudo(chorda));
        u.instrumentum.profilum  = &novum;
        sprintf(via, "%s/novum-a.volumen", u.d);
        _purgare(&u);
        k = (s32)u.orbis.lectiones;
        CREDO_AEQUALIS_S32(arca_instrumentum_restituere(
            &u.instrumentum, _lit(replica, p), via, vacua, FALSUM,
            vacua, p),
            ARCA_EXITUS_DEFECTUS);
        CREDO_VERUM(_continet(_exitus(&u), "phrasis ex introitu", p));
        CREDO_AEQUALIS_S32((s32)u.orbis.lectiones, k);
        CREDO_FALSUM(filum_existit(via));

        CREDO_GRADUS("phrasis mala: recusatur et tacetur");
        _purgare(&u);
        CREDO_AEQUALIS_S32(arca_instrumentum_restituere(
            &u.instrumentum, _lit(replica, p), via, vacua, FALSUM, _lit(
            "0000-0000 arca arca arca arca arca", p), p),
            ARCA_EXITUS_DEFECTUS);
        CREDO_VERUM(_tacet(&u, "0000-0000", p));
        CREDO_FALSUM(filum_existit(via));
        CREDO_FALSUM(filum_existit(anulus_novus));

        CREDO_GRADUS("phrasis vetus: versio II, monitum, anulus non"
            " scribitur");
        _purgare(&u);
        CREDO_AEQUALIS_S32(arca_instrumentum_restituere(
            &u.instrumentum, _lit(replica, p), via, vacua, FALSUM, _lit(
            monstrata, p), p), ARCA_EXITUS_BENE);
        CREDO_VERUM(filum_existit(via));
        CREDO_VERUM(_continet(_monita(&u), "versio", p));
        CREDO_FALSUM(filum_existit(anulus_novus));
        CREDO_VERUM(_tacet(&u, phrasis, p) && _tacet(&u, monstrata,
            p));

        CREDO_GRADUS("phrasis nova: anulus scribitur 0600, idem");
        sprintf(via, "%s/novum-b.volumen", u.d);
        _purgare(&u);
        CREDO_AEQUALIS_S32(arca_instrumentum_restituere(
            &u.instrumentum, _lit(replica, p), via, vacua, FALSUM,
            _lit(nova,
            p), p), ARCA_EXITUS_BENE);
        CREDO_VERUM(_tacet(&u, nova, p));
        CREDO_NECESSE(filum_status(anulus_novus, &status_fili));
        CREDO_AEQUALIS_S32((s32)(status_fili.modus & 0777), (s32)0600);
        CREDO_NECESSE(arca_anulum_ex_filo(anulus_novus, &alter));
        CREDO_NECESSE(arca_anulum_ex_filo(u.anulus, &anulus));
        CREDO_VERUM(memcmp(&anulus, &alter, magnitudo(anulus))
            == ZEPHYRUM);
        arca_anulum_delere(&anulus);
        arca_anulum_delere(&alter);

        CREDO_GRADUS("servus restitutus iterum sigillat");
        novum.volumina = _viae(via, NIHIL, p);
        _purgare(&u);
        CREDO_AEQUALIS_S32(arca_instrumentum_sigillare(&u.instrumentum,
            p), ARCA_EXITUS_BENE);
        sprintf(linea, "arca seal %s: segmenta 1 acta %ld massae 0"
            " (iam 2) ", replica, (longus)m);
        CREDO_VERUM(chorda_incipit(_exitus(&u), _lit(linea, p)));
        u.instrumentum.profilum = &u.profilum;
    }

    CREDO_GRADUS("verify: volumen vivum non est incarnatio novissima");
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_verificare(&u.instrumentum,
        vacua, ZEPHYRUM, FALSUM, p), ARCA_EXITUS_DEFECTUS);
    CREDO_VERUM(_continet(_monita(&u), "incarnatio", p));
    CREDO_VERUM(_continet(_monita(&u), "volumen vivum", p));

    CREDO_GRADUS("claves summae laesae: monitum obiectum nominat");
    {
        ArcaProfilum novum = u.profilum;
           character anulus_novus[CCCLXXXIV];

        k = _obiectum_cum(&u.orbis, "/claves/3", p);
        CREDO_NECESSE(k >= ZEPHYRUM);
        clavis  = u.orbis.simulacrum->obiecta[k].clavis;
        corpus  = chorda_transcribere(
            u.orbis.simulacrum->obiecta[k].corpus, p);
        corpus.datum[corpus.mensura / II] ^= (i8)I;
        simulacrum_obiectum_ponere(u.orbis.simulacrum, clavis, corpus);
        sprintf(anulus_novus, "%s/anulus.tertius", u.d);
        novum.anulus             = anulus_novus;
        novum.arca               = _lit(arca, p);
        novum.volumina           = xar_creare(p, magnitudo(chorda));
        u.instrumentum.profilum  = &novum;
        sprintf(via, "%s/novum-c.volumen", u.d);
        _purgare(&u);
        CREDO_AEQUALIS_S32(arca_instrumentum_restituere(
            &u.instrumentum, _lit(replica, p), via, vacua, FALSUM, _lit(
            monstrata, p), p), ARCA_EXITUS_BENE);
        CREDO_VERUM(_continet(_monita(&u), "/claves/3", p));
        CREDO_VERUM(_continet(_monita(&u), "laesum", p));
        CREDO_FALSUM(filum_existit(anulus_novus));
        u.instrumentum.profilum = &u.profilum;
    }

    CREDO_GRADUS("imago laesa: monitum -sine-imagine; deinde ex"
        " segmentis");
    per (k = ZEPHYRUM; k < (s32)u.orbis.simulacrum->numerus; k++)
    {
        si (_continet(u.orbis.simulacrum->obiecta[k].clavis,
            "/imagines/", p))
        {
            clavis  = u.orbis.simulacrum->obiecta[k].clavis;
            corpus  = chorda_transcribere(
                u.orbis.simulacrum->obiecta[k].corpus, p);
            corpus.datum[corpus.mensura / II] ^= (i8)I;
            simulacrum_obiectum_ponere(u.orbis.simulacrum, clavis,
                corpus);
        }
    }
    sprintf(via, "%s/novum-d.volumen", u.d);
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_restituere(&u.instrumentum,
        _lit(replica, p), via, vacua, FALSUM, vacua, p),
        ARCA_EXITUS_DEFECTUS);
    CREDO_VERUM(_continet(_monita(&u), "-sine-imagine", p));
    CREDO_FALSUM(filum_existit(via));
    _purgare(&u);
    CREDO_AEQUALIS_S32(arca_instrumentum_restituere(&u.instrumentum,
        _lit(replica, p), via, vacua, VERUM, vacua, p),
        ARCA_EXITUS_BENE);
    CREDO_VERUM(_continet(_exitus(&u), " imago 0 finis ", p));
    CREDO_VERUM(filum_existit(via));

    arca_orbis_claudere(&u.orbis);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "profilum", _sectio_profilum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "relatio", _sectio_relatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus instrumenti", _sectio_cursus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("arca_instrumentum", SECTIONES);
}
