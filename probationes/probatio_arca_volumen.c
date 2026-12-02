/* probatio_arca_volumen.c - quae arca in plagula voluminis tangit
 * (arca-plan-2 T2: pars legens; T3: imago) */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "filum.h"
#include "moneta.h"
#include "sigillum.h"
#include "volumen.h"
#include "scrinium.h"
#include "credo.h"
#include "arca_segmentum.h"
#include "arca_volumen.h"
#include <stdio.h>
#include <string.h>

#define REPLICA_ALIENA "01M7K0QRG4AW6EX0XFECK5RV7N"
#define CROCKFORD      "0123456789ABCDEFGHJKMNPQRSTVWXYZ"

interior chorda
_lit (
    constans character* litterae,
               Piscina* p)
{
    redde chorda_ex_literis(litterae, p);
}

interior b32
_ulid_valida (
    chorda u)
{
    i32 k;

    si (u.mensura != XXVI)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < XXVI; k++)
    {
        si (   u.datum[k] == ZEPHYRUM
            || !strchr(CROCKFORD, (integer)u.datum[k]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_acta_aequalia (
    constans VolumenActum* a,
    constans VolumenActum* b)
{
    redde a->seq == b->seq
        && chorda_aequalis(a->momentum, b->momentum)
        && chorda_aequalis(a->genus, b->genus)
        && chorda_aequalis(a->datum, b->datum)
        && a->identitas.hora == b->identitas.hora
        && chorda_aequalis(a->identitas.machina, b->identitas.machina)
        && chorda_aequalis(a->identitas.replica, b->identitas.replica)
        && a->basis.hora == b->basis.hora
        && chorda_aequalis(a->basis.machina, b->basis.machina)
        && chorda_aequalis(a->basis.replica, b->basis.replica)
        && a->seq_originis == b->seq_originis;
}

/* volumen cum actis VI: actum I voluminis ipsius (in creatione
 * scriptum), III propria (unum cum basi), I alienum importatum, I
 * plagula condita (quae et massam ponit). datum vacuum volumen
 * recusat (NOT NULL) - ergo nullum tale actum exsistit. */
interior Volumen*
_volumen_cum_actis (
    Piscina* p)
{
             Volumen* v = volumen_temporarium(p, "arca_volumen");
    VolumenIdentitas  prima;
        VolumenActum  alienum;

    si (!v)
    {
        redde NIHIL;
    }
    si (   volumen_seq_ultimum(v) != I
        || volumen_actum_appendere(v, "nota.scripta",
               _lit("{\"textus\":\"salve \\\"munde\\\"\"}", p)) != II
        || !volumen_actum_identitas(v, II, p, &prima)
        || volumen_actum_super_appendere(v, "nota.scripta",
               _lit("{\"textus\":\"iterum\"}", p), prima) != III
        || volumen_actum_appendere(v, "nota.deleta", _lit("{}", p))
            != IV)
    {
        redde NIHIL;
    }
    memset(&alienum, ZEPHYRUM, magnitudo(alienum));
    alienum.momentum           = _lit("2026-11-30T08:00:00.000Z", p);
    alienum.genus              = _lit("pictor.linea", p);
    alienum.datum              = _lit("{\"x\":1}", p);
    alienum.identitas.hora     = prima.hora + I;
    alienum.identitas.machina  = _lit("machina-aliena", p);
    alienum.identitas.replica  = _lit(REPLICA_ALIENA, p);
    alienum.basis.hora         = prima.hora;
    alienum.basis.machina      = prima.machina;
    alienum.basis.replica      = prima.replica;
    alienum.seq_originis       = (s64)LXXVII;
    si (volumen_actum_importare(v, &alienum) != VOLUMEN_IMPORTATUM)
    {
        redde NIHIL;
    }
    si (!volumen_plagulam_condere(v, _lit("imagines/a.txt", p),
            _lit("contentum primum", p), "genita"))
    {
        redde NIHIL;
    }
    redde v;
}


interior vacuum
_sectio_incarnatio (
    CredoContextus* c)
{
      Piscina* p = c->piscina;
    character  n[MONETA_NANOID_PLAGULAE_MENSURA];
    character  via[CXXVIII];
    character  comes[CLX];
      Volumen* v;
       chorda  replica;
       chorda  prima;
       chorda  nova;
       chorda  altera;
          b32  inventum = VERUM;

    (vacuum)moneta_nanoid_plagulae(n);
    sprintf(via, "/tmp/arca_volumen_inc_%s.volumen", n);
    v = volumen_aperire_aut_creare(p, via);
    CREDO_NECESSE_NON_NIHIL(v);
    replica = volumen_replica(v);

    CREDO_GRADUS("volumen novum: incarnatio = replica, nihil scriptum");
    prima = arca_volumen_incarnatio(v, p);
    CREDO_VERUM(_ulid_valida(prima));
    CREDO_VERUM(chorda_aequalis(prima, replica));
    (vacuum)volumen_praesens_legere(v,
        _lit(ARCA_CLAVIS_INCARNATIONIS, p), p, &inventum);
    CREDO_FALSUM(inventum);

    CREDO_GRADUS("novare");
    CREDO_NECESSE(arca_volumen_incarnationem_novare(v));
    nova = arca_volumen_incarnatio(v, p);
    CREDO_VERUM(_ulid_valida(nova));
    CREDO_FALSUM(chorda_aequalis(nova, replica));
    CREDO_VERUM(chorda_aequalis(volumen_replica(v), replica));
    CREDO_NECESSE(arca_volumen_incarnationem_novare(v));
    altera = arca_volumen_incarnatio(v, p);
    CREDO_VERUM(_ulid_valida(altera));
    CREDO_FALSUM(chorda_aequalis(altera, nova));

    CREDO_GRADUS("post reapertionem manet");
    volumen_claudere(v);
    v = volumen_aperire_aut_creare(p, via);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_VERUM(chorda_aequalis(arca_volumen_incarnatio(v, p), altera));
    CREDO_VERUM(chorda_aequalis(volumen_replica(v), replica));
    volumen_claudere(v);
    (vacuum)filum_delere(via);
    sprintf(comes, "%s-wal", via);
    (vacuum)filum_delere(comes);
    sprintf(comes, "%s-shm", via);
    (vacuum)filum_delere(comes);

    CREDO_GRADUS("NIHIL");
    CREDO_AEQUALIS_I32((i32)arca_volumen_incarnatio(NIHIL, p).mensura,
        ZEPHYRUM);
    CREDO_FALSUM(arca_volumen_incarnationem_novare(NIHIL));
}

interior vacuum
_sectio_acta_post (
    CredoContextus* c)
{
      Piscina* p = c->piscina;
      Volumen* v = _volumen_cum_actis(p);
          Xar* omnia;
          Xar* lecta;
          i32  k;
          i32  duo;

    CREDO_NECESSE_NON_NIHIL(v);
    omnia = volumen_acta_legere(v, ZEPHYRUM, p);
    CREDO_NECESSE(omnia && xar_numerus(omnia) == VI);

    CREDO_GRADUS("omnia: columnae ut volumen_acta_legere");
    lecta = arca_volumen_acta_post(v, ZEPHYRUM, C, M * M, p);
    CREDO_NECESSE(lecta && xar_numerus(lecta) == VI);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        CREDO_VERUM(_acta_aequalia((VolumenActum*)xar_obtinere(omnia,
            k),
            (VolumenActum*)xar_obtinere(lecta, k)));
    }
    /* quae exemplum pinnare debet */
    {
        VolumenActum* secundum = (VolumenActum*)xar_obtinere(lecta, II);
        VolumenActum* alienum = (VolumenActum*)xar_obtinere(lecta, IV);
        VolumenActum* plagula = (VolumenActum*)xar_obtinere(lecta, V);

        CREDO_VERUM(secundum->basis.hora > ZEPHYRUM);
        CREDO_VERUM(chorda_aequalis(secundum->basis.replica,
            volumen_replica(v)));
        CREDO_CHORDA_AEQUALIS_LITERIS(alienum->identitas.replica,
            REPLICA_ALIENA);
        CREDO_VERUM(alienum->seq == (s64)V);
        CREDO_VERUM(alienum->seq_originis == (s64)LXXVII);
        CREDO_CHORDA_AEQUALIS_LITERIS(alienum->identitas.machina,
            "machina-aliena");
        CREDO_CHORDA_AEQUALIS_LITERIS(plagula->genus,
            "plagula-condita");
        CREDO_VERUM(plagula->seq_originis == (s64)VI);
    }

    CREDO_GRADUS("post seq medium");
    lecta = arca_volumen_acta_post(v, IV, C, M * M, p);
    CREDO_NECESSE(lecta && xar_numerus(lecta) == II);
    CREDO_VERUM(((VolumenActum*)xar_obtinere(lecta, ZEPHYRUM))->seq
        == (s64)V);

    CREDO_GRADUS("limes actorum");
    lecta = arca_volumen_acta_post(v, ZEPHYRUM, II, M * M, p);
    CREDO_NECESSE(lecta && xar_numerus(lecta) == II);
    CREDO_VERUM(((VolumenActum*)xar_obtinere(lecta, I))->seq
        == (s64)II);
    lecta = arca_volumen_acta_post(v, ZEPHYRUM, ZEPHYRUM, M * M, p);
    CREDO_NECESSE(lecta && xar_numerus(lecta) == I);

    CREDO_GRADUS("limes octetorum");
    duo = arca_segmentum_actum_metiri((VolumenActum*)xar_obtinere(omnia,
              ZEPHYRUM))
        + arca_segmentum_actum_metiri((VolumenActum*)xar_obtinere(omnia,
              I));
    lecta = arca_volumen_acta_post(v, ZEPHYRUM, C, duo, p);
    CREDO_NECESSE(lecta && xar_numerus(lecta) == II);
    lecta = arca_volumen_acta_post(v, ZEPHYRUM, C, duo - I, p);
    CREDO_NECESSE(lecta && xar_numerus(lecta) == I);
    lecta = arca_volumen_acta_post(v, ZEPHYRUM, C, duo + I, p);
    CREDO_NECESSE(lecta && xar_numerus(lecta) == II);
    /* actum fine maius: tamen unum */
    lecta = arca_volumen_acta_post(v, ZEPHYRUM, C, I, p);
    CREDO_NECESSE(lecta && xar_numerus(lecta) == I);
    lecta = arca_volumen_acta_post(v, ZEPHYRUM, C, ZEPHYRUM, p);
    CREDO_NECESSE(lecta && xar_numerus(lecta) == I);

    CREDO_GRADUS("ultra finem; NIHIL");
    lecta = arca_volumen_acta_post(v, VI, C, M * M, p);
    CREDO_NECESSE_NON_NIHIL(lecta);
    CREDO_AEQUALIS_I32(xar_numerus(lecta), ZEPHYRUM);
    lecta = arca_volumen_acta_post(v, (s64)M * M, C, M * M, p);
    CREDO_NECESSE_NON_NIHIL(lecta);
    CREDO_AEQUALIS_I32(xar_numerus(lecta), ZEPHYRUM);
    CREDO_NIHIL(arca_volumen_acta_post(NIHIL, ZEPHYRUM, C, M * M, p));

    CREDO_GRADUS("acta lecta in segmentum eunt et redeunt");
    {
        ArcaSegmentiCaput  caput;
        ArcaSegmentiCaput  lectum;
                      Xar* reversa  = NIHIL;
                      Xar* massae   = NIHIL;
                   chorda  textus;

        lecta = arca_volumen_acta_post(v, ZEPHYRUM, C, M * M, p);
        caput.replica = volumen_replica(v);
        caput.incarnatio = arca_volumen_incarnatio(v, p);
        caput.k = I;
        caput.ab = I;
        caput.ad = VI;
        caput.massae_ab = ZEPHYRUM;
        caput.massae_ad = ZEPHYRUM;
        textus = arca_segmentum_scribere(&caput, lecta, NIHIL, p);
        CREDO_NECESSE(textus.mensura > ZEPHYRUM);
        CREDO_NECESSE(arca_segmentum_legere(textus, &lectum, &reversa,
            &massae, p));
        CREDO_NECESSE(xar_numerus(reversa) == VI);
        per (k = ZEPHYRUM; k < VI; k++)
        {
            CREDO_VERUM(_acta_aequalia(
                (VolumenActum*)xar_obtinere(omnia, k),
                (VolumenActum*)xar_obtinere(reversa, k)));
        }
    }
    volumen_claudere(v);
}

interior vacuum
_sectio_massae_post (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
        Volumen* v = volumen_temporarium(p, "arca_massae");
      character  hex_a[SIGILLUM_HEX_MENSURA];
      character  hex_b[SIGILLUM_HEX_MENSURA];
      character  hex_c[SIGILLUM_HEX_MENSURA];
      character  hex_d[SIGILLUM_HEX_MENSURA];
            Xar* massae;
  ArcaMassaNota* m;
            s64  ad = -I;

    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_GRADUS("volumen sine massis");
    massae = arca_volumen_massae_post(v, ZEPHYRUM, C, &ad, p);
    CREDO_NECESSE_NON_NIHIL(massae);
    CREDO_AEQUALIS_I32(xar_numerus(massae), ZEPHYRUM);
    CREDO_VERUM(ad == ZEPHYRUM);

    CREDO_NECESSE(volumen_massam_condere(v, _lit("tertia longior", p),
        hex_a));
    CREDO_NECESSE(volumen_massam_condere(v, _lit("a", p), hex_b));
    CREDO_NECESSE(volumen_massam_condere(v, _lit("", p), hex_c));

    CREDO_GRADUS("ordine quo conditae sunt, cum mensuris");
    massae = arca_volumen_massae_post(v, ZEPHYRUM, C, &ad, p);
    CREDO_NECESSE(massae && xar_numerus(massae) == III);
    m = (ArcaMassaNota*)xar_obtinere(massae, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(m->sigillum, hex_a);
    CREDO_VERUM(m->mensura == (i64)XIV);
    m = (ArcaMassaNota*)xar_obtinere(massae, I);
    CREDO_CHORDA_AEQUALIS_LITERIS(m->sigillum, hex_b);
    CREDO_VERUM(m->mensura == (i64)I);
    m = (ArcaMassaNota*)xar_obtinere(massae, II);
    CREDO_CHORDA_AEQUALIS_LITERIS(m->sigillum, hex_c);
    CREDO_VERUM(m->mensura == (i64)ZEPHYRUM);
    CREDO_VERUM(ad == (s64)III);

    CREDO_GRADUS("massa iterata nihil addit");
    CREDO_NECESSE(volumen_massam_condere(v, _lit("a", p), hex_d));
    CREDO_LITERAE_AEQUALES(hex_d, hex_b);
    massae = arca_volumen_massae_post(v, ZEPHYRUM, C, &ad, p);
    CREDO_NECESSE(massae && xar_numerus(massae) == III);
    CREDO_VERUM(ad == (s64)III);

    CREDO_GRADUS("post ordinem; limes; ultra finem");
    massae = arca_volumen_massae_post(v, I, C, &ad, p);
    CREDO_NECESSE(massae && xar_numerus(massae) == II);
    CREDO_CHORDA_AEQUALIS_LITERIS(((ArcaMassaNota*)xar_obtinere(massae,
        ZEPHYRUM))->sigillum, hex_b);
    CREDO_VERUM(ad == (s64)III);
    massae = arca_volumen_massae_post(v, ZEPHYRUM, II, &ad, p);
    CREDO_NECESSE(massae && xar_numerus(massae) == II);
    CREDO_VERUM(ad == (s64)II);
    massae = arca_volumen_massae_post(v, III, C, &ad, p);
    CREDO_NECESSE_NON_NIHIL(massae);
    CREDO_AEQUALIS_I32(xar_numerus(massae), ZEPHYRUM);
    CREDO_VERUM(ad == (s64)III);

    CREDO_GRADUS("massa plagulae conditae quoque");
    CREDO_NECESSE(volumen_plagulam_condere(v, _lit("via/b.txt", p),
        _lit("contentum plagulae", p), "genita"));
    massae = arca_volumen_massae_post(v, III, C, &ad, p);
    CREDO_NECESSE(massae && xar_numerus(massae) == I);
    CREDO_VERUM(((ArcaMassaNota*)xar_obtinere(massae,
        ZEPHYRUM))->mensura
        == (i64)XVIII);
    CREDO_VERUM(ad == (s64)IV);

    CREDO_NIHIL(arca_volumen_massae_post(NIHIL, ZEPHYRUM, C, &ad, p));
    volumen_claudere(v);
}

interior vacuum
_sectio_termini (
    CredoContextus* c)
{
      Piscina* p      = c->piscina;
      Volumen* v      = volumen_temporarium(p, "arca_termini");
          s64  seq    = -I;
          s64  massa  = -I;
    character  hex[SIGILLUM_HEX_MENSURA];

    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_GRADUS("volumen novum: actum creationis solum");
    CREDO_NECESSE(arca_volumen_terminos(v, &seq, &massa));
    CREDO_VERUM(seq == (s64)I && massa == ZEPHYRUM);
    volumen_claudere(v);

    v = _volumen_cum_actis(p);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_GRADUS("cum actis et massa");
    CREDO_NECESSE(arca_volumen_terminos(v, &seq, &massa));
    CREDO_VERUM(seq == volumen_seq_ultimum(v));
    CREDO_VERUM(seq == (s64)VI);
    CREDO_VERUM(massa == (s64)I);
    CREDO_NECESSE(volumen_massam_condere(v, _lit("altera", p), hex));
    CREDO_NECESSE(arca_volumen_terminos(v, &seq, &massa));
    CREDO_VERUM(seq == (s64)VI && massa == (s64)II);
    CREDO_FALSUM(arca_volumen_terminos(NIHIL, &seq, &massa));
    volumen_claudere(v);
}

/* lectores nihil scribunt: numeri actorum et massarum et claves
 * praesentiae immutatae */
interior vacuum
_sectio_lector_solus (
    CredoContextus* c)
{
      Piscina* p         = c->piscina;
      Volumen* v         = _volumen_cum_actis(p);
          s64  seq       = ZEPHYRUM;
          s64  massa     = ZEPHYRUM;
          s64  ad        = ZEPHYRUM;
          b32  inventum  = VERUM;
          i32  k;

    CREDO_NECESSE_NON_NIHIL(v);
    per (k = ZEPHYRUM; k < III; k++)
    {
        (vacuum)arca_volumen_incarnatio(v, p);
        (vacuum)arca_volumen_acta_post(v, ZEPHYRUM, C, M * M, p);
        (vacuum)arca_volumen_massae_post(v, ZEPHYRUM, C, &ad, p);
        (vacuum)arca_volumen_terminos(v, &seq, &massa);
    }
    CREDO_VERUM(volumen_seq_ultimum(v) == (s64)VI);
    CREDO_AEQUALIS_I32(xar_numerus(volumen_acta_legere(v, ZEPHYRUM, p)),
        VI);
    CREDO_AEQUALIS_I32(xar_numerus(arca_volumen_massae_post(v, ZEPHYRUM,
        C, &ad, p)), I);
    (vacuum)volumen_praesens_legere(v,
        _lit(ARCA_CLAVIS_INCARNATIONIS, p), p, &inventum);
    CREDO_FALSUM(inventum);
    /* lectores transactionem apertam non relinquunt: scriptor pergit */
    CREDO_VERUM(volumen_actum_appendere(v, "nota.scripta", _lit("{}",
        p))
        == (s64)VII);
    CREDO_FALSUM(volumen_in_transactione(v));
    volumen_claudere(v);
}


/* ==================================================
 * T3: imago
 * ================================================== */

interior vacuum
_plagulam_delere (
    constans character* via)
{
    character comes[CCLVI];

    (vacuum)filum_delere(via);
    sprintf(comes, "%s-wal", via);
    (vacuum)filum_delere(comes);
    sprintf(comes, "%s-shm", via);
    (vacuum)filum_delere(comes);
}

interior vacuum
_via_nova (
             character* via,
    constans character* titulus)
{
    character n[MONETA_NANOID_PLAGULAE_MENSURA];

    (vacuum)moneta_nanoid_plagulae(n);
    sprintf(via, "/tmp/arca_%s_%s.volumen", titulus, n);
}

/* SELECT unius numeri; -I si vitium */
interior s64
_numerus (
               Volumen* v,
    constans character* sql)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(volumen_scrinium(v),
                              sql);
                   s64 valor = -I;

    si (!e)
    {
        redde -I;
    }
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        valor = scrinium_columna_numerus(e, 0);
    }
    scrinium_finire(e);
    redde valor;
}

interior b32
_exsequi (
               Volumen* v,
    constans character* sql)
{
    redde scrinium_exsequi(volumen_scrinium(v), sql);
}

/* fons imaginis: _volumen_cum_actis + massae II nudae + praesentia +
 * tabulae applicationis (cum indice, conspectu, incitamento et
 * numeratore AUTOINCREMENT cuius cauda deleta est) */
interior Volumen*
_fons_imaginis (
    Piscina* p)
{
      Volumen* v = _volumen_cum_actis(p);
    character  hex[SIGILLUM_HEX_MENSURA];

    si (!v)
    {
        redde NIHIL;
    }
    si (   !volumen_massam_condere(v, _lit("massa nuda magna satis", p),
               hex)
        || !volumen_massam_condere(v, _lit("altera massa nuda", p), hex)
        || !volumen_praesens_ponere(v, _lit("status/proba", p),
               _lit("valor status", p))
        || !_exsequi(v, "CREATE TABLE IF NOT EXISTS proba_cives"
               " (id TEXT PRIMARY KEY, titulus TEXT NOT NULL,"
               " aetas INTEGER NOT NULL)")
        || !_exsequi(v, "CREATE INDEX proba_cives_aetas ON proba_cives"
               " (aetas)")
        || !_exsequi(v, "INSERT INTO proba_cives VALUES"
               " ('c1', 'Franciscus', 40), ('c2', 'Amanda', 39),"
               " ('c3', 'it''s \"quoted\"', 7)")
        || !_exsequi(v, "CREATE TABLE proba_numerata"
               " (n INTEGER PRIMARY KEY AUTOINCREMENT, t TEXT)")
        || !_exsequi(v, "INSERT INTO proba_numerata (t) VALUES ('a'),"
               " ('b'), ('c'), ('d')")
        || !_exsequi(v, "DELETE FROM proba_numerata WHERE n >= 3")
        || !_exsequi(v, "CREATE VIEW proba_adulti AS SELECT id FROM"
               " proba_cives WHERE aetas >= 18")
        || !_exsequi(v, "CREATE TABLE proba_acta_log (id TEXT)")
        || !_exsequi(v, "CREATE TRIGGER proba_incitamentum AFTER INSERT"
               " ON proba_cives BEGIN INSERT INTO proba_acta_log VALUES"
               " (NEW.id); END"))
    {
        redde NIHIL;
    }
    redde v;
}

interior vacuum
_sectio_imago_tota (
    CredoContextus* c)
{
      Piscina* p     = c->piscina;
      Volumen* fons  = _fons_imaginis(p);
      Volumen* imago;
    character  via[CXXVIII];
          Xar* acta_fontis;
          Xar* acta_imaginis;
          Xar* plica_fontis;
          Xar* plica_imaginis;
          s64  seq    = -I;
          s64  massa  = -I;
          i32  k;
          b32  inventum = FALSUM;

    CREDO_NECESSE_NON_NIHIL(fons);
    _via_nova(via, "imago");
    CREDO_NECESSE(arca_volumen_imaginem_scribere(fons, via, &seq,
        &massa));

    CREDO_GRADUS("termini");
    CREDO_VERUM(seq == volumen_seq_ultimum(fons));
    CREDO_VERUM(seq == (s64)VI);
    CREDO_VERUM(massa == (s64)III);

    CREDO_GRADUS("imago ut volumen aperitur; replica eadem");
    imago = volumen_aperire_aut_creare(p, via);
    CREDO_NECESSE_NON_NIHIL(imago);
    CREDO_VERUM(chorda_aequalis(volumen_replica(imago),
        volumen_replica(fons)));
    /* apertio nullum actum addidit (migrationes iam notatae) */
    CREDO_VERUM(volumen_seq_ultimum(imago) == (s64)VI);

    CREDO_GRADUS("acta ordine et seq eadem");
    acta_fontis    = volumen_acta_legere(fons, ZEPHYRUM, p);
    acta_imaginis  = volumen_acta_legere(imago, ZEPHYRUM, p);
    CREDO_NECESSE(acta_fontis && acta_imaginis);
    CREDO_NECESSE(xar_numerus(acta_imaginis) == VI);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        CREDO_VERUM(_acta_aequalia(
            (VolumenActum*)xar_obtinere(acta_fontis, k),
            (VolumenActum*)xar_obtinere(acta_imaginis, k)));
    }
    /* columnae NULL ut in fonte (seq_originis propriorum, basis) */
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM acta WHERE"
        " seq_originis IS NULL")
        == _numerus(fons, "SELECT COUNT(*) FROM acta WHERE"
        " seq_originis IS NULL"));
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM acta WHERE"
        " basis_hora IS NULL")
        == _numerus(fons, "SELECT COUNT(*) FROM acta WHERE"
        " basis_hora IS NULL"));

    CREDO_GRADUS("manifestum et praesentia");
    plica_fontis    = volumen_plicam_ad(fons, ZEPHYRUM, p);
    plica_imaginis  = volumen_plicam_ad(imago, ZEPHYRUM, p);
    CREDO_NECESSE(plica_fontis && plica_imaginis);
    CREDO_NECESSE(xar_numerus(plica_imaginis) == I);
    CREDO_VERUM(chorda_aequalis(
        ((VolumenPlagula*)xar_obtinere(plica_fontis, ZEPHYRUM))->via,
        ((VolumenPlagula*)xar_obtinere(plica_imaginis,
        ZEPHYRUM))->via));
    CREDO_VERUM(chorda_aequalis(
        ((VolumenPlagula*)xar_obtinere(plica_fontis,
            ZEPHYRUM))->sigillum_hex,
        ((VolumenPlagula*)xar_obtinere(plica_imaginis,
            ZEPHYRUM))->sigillum_hex));
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM plagulae")
        == (s64)I);
    CREDO_CHORDA_AEQUALIS_LITERIS(volumen_praesens_legere(imago,
        _lit("status/proba", p), p, &inventum), "valor status");
    CREDO_VERUM(inventum);
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM praesentia")
        == _numerus(fons, "SELECT COUNT(*) FROM praesentia"));

    CREDO_GRADUS("tabulae applicationis: ordines, index, conspectus");
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM proba_cives")
        == (s64)III);
    CREDO_VERUM(_numerus(imago, "SELECT aetas FROM proba_cives WHERE"
        " id = 'c2'") == (s64)XXXIX);
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM proba_cives WHERE"
        " titulus = 'it''s \"quoted\"'") == (s64)I);
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM sqlite_master"
        " WHERE type = 'index' AND name = 'proba_cives_aetas'")
        == (s64)I);
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM proba_adulti")
        == (s64)II);
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM proba_numerata")
        == (s64)II);
    /* incitamentum in copia non arsit */
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM proba_acta_log")
        == ZEPHYRUM);
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM sqlite_master"
        " WHERE type = 'trigger' AND name = 'proba_incitamentum'")
        == (s64)I);
    /* numerus rerum in sqlite_master idem (tabulae, indices, ...) */
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM sqlite_master")
        == _numerus(fons, "SELECT COUNT(*) FROM sqlite_master"));
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM _migrationes")
        == _numerus(fons, "SELECT COUNT(*) FROM _migrationes"));

    CREDO_GRADUS("fons intactus");
    CREDO_VERUM(volumen_seq_ultimum(fons) == (s64)VI);
    CREDO_FALSUM(volumen_in_transactione(fons));
    CREDO_VERUM(volumen_actum_appendere(fons, "nota.scripta",
        _lit("{}", p)) == (s64)VII);
    volumen_claudere(imago);
    _plagulam_delere(via);
    volumen_claudere(fons);
}

interior vacuum
_sectio_massae_vacuae (
    CredoContextus* c)
{
      Piscina* p     = c->piscina;
      Volumen* fons  = volumen_temporarium(p, "arca_imago_massae");
      Volumen* imago;
    character  via[CXXVIII];
    character  hex[SIGILLUM_HEX_MENSURA];
       chorda  magna;
          s64  seq    = -I;
          s64  massa  = -I;
  FilumStatus  status_fontis;
  FilumStatus  status_imaginis;

    CREDO_NECESSE_NON_NIHIL(fons);
    magna.mensura  = II * M * M;
    magna.datum    = (i8*)piscina_allocare(p,
        (memoriae_index)magna.mensura);
    memset(magna.datum, 0x5a, (size_t)magna.mensura);
    CREDO_NECESSE(volumen_massam_condere(fons, magna, hex));
    CREDO_NECESSE(volumen_plagulam_condere(fons, _lit("a.txt", p),
        _lit("parva", p), "genita"));
    _via_nova(via, "vacuae");
    CREDO_NECESSE(arca_volumen_imaginem_scribere(fons, via, &seq,
        &massa));
    CREDO_VERUM(massa == (s64)II);
    imago = volumen_aperire_aut_creare(p, via);
    CREDO_NECESSE_NON_NIHIL(imago);

    CREDO_GRADUS("sigilla et ordines adsunt, contenta vacua");
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM massae")
        == (s64)II);
    CREDO_VERUM(_numerus(imago,
        "SELECT COALESCE(SUM(length(contentum)),"
        " -1) FROM massae") == ZEPHYRUM);
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM massae WHERE"
        " contentum IS NULL") == ZEPHYRUM);
    CREDO_VERUM(_numerus(imago, "SELECT rowid FROM massae WHERE"
        " sigillum = (SELECT sigillum FROM plagulae)") == (s64)II);
    CREDO_VERUM(volumen_massam_habet(imago, _lit(hex, p)));
    /* fons contenta sua tenet */
    CREDO_VERUM(_numerus(fons, "SELECT SUM(length(contentum)) FROM"
        " massae") == (s64)(II * M * M + V));

    CREDO_GRADUS("plagula imaginis sine octetis massarum");
    volumen_claudere(imago);
    CREDO_NECESSE(filum_status(via, &status_imaginis));
    CREDO_NECESSE(filum_status(volumen_via(fons), &status_fontis));
    CREDO_VERUM(status_imaginis.mensura < (memoriae_index)(M * M));
    _plagulam_delere(via);
    volumen_claudere(fons);
}

/* scriptor alius (connexio secunda) transactionem APERTAM tenet cum
 * acto nondum commisso: imago statum commissum solum capit, nec
 * scriptorem impedit nec ab eo impeditur */
interior vacuum
_sectio_imago_iuxta_scriptorem (
    CredoContextus* c)
{
      Piscina* p     = c->piscina;
      Volumen* fons  = _volumen_cum_actis(p);
      Volumen* scriptor;
      Volumen* imago;
    character  via[CXXVIII];
          s64  seq    = -I;
          s64  massa  = -I;

    CREDO_NECESSE_NON_NIHIL(fons);
    scriptor = volumen_aperire_aut_creare(p, volumen_via(fons));
    CREDO_NECESSE_NON_NIHIL(scriptor);
    CREDO_NECESSE(volumen_transactionem_incipere(scriptor));
    CREDO_NECESSE(volumen_actum_appendere(scriptor, "nota.scripta",
        _lit("{\"pendens\":1}", p)) == (s64)VII);

    _via_nova(via, "iuxta");
    CREDO_NECESSE(arca_volumen_imaginem_scribere(fons, via, &seq,
        &massa));
    CREDO_VERUM(seq == (s64)VI);

    CREDO_GRADUS("scriptor committit post imaginem");
    CREDO_NECESSE(volumen_transactionem_committere(scriptor));
    CREDO_VERUM(volumen_seq_ultimum(fons) == (s64)VII);

    CREDO_GRADUS("imago acta usque ad seq redditum tenet, nulla alia");
    imago = volumen_aperire_aut_creare(p, via);
    CREDO_NECESSE_NON_NIHIL(imago);
    CREDO_VERUM(volumen_seq_ultimum(imago) == (s64)VI);
    CREDO_VERUM(_numerus(imago, "SELECT COUNT(*) FROM acta")
        == (s64)VI);
    volumen_claudere(imago);
    _plagulam_delere(via);

    CREDO_GRADUS("imago altera actum commissum videt");
    _via_nova(via, "iuxta_b");
    CREDO_NECESSE(arca_volumen_imaginem_scribere(fons, via, &seq,
        &massa));
    CREDO_VERUM(seq == (s64)VII);
    _plagulam_delere(via);
    volumen_claudere(scriptor);
    volumen_claudere(fons);
}

interior vacuum
_sectio_numeri_servati (
    CredoContextus* c)
{
      Piscina* p     = c->piscina;
      Volumen* fons  = _fons_imaginis(p);
      Volumen* imago;
    character  via[CXXVIII];
          s64  seq    = -I;
          s64  massa  = -I;

    CREDO_NECESSE_NON_NIHIL(fons);
    _via_nova(via, "numeri");
    CREDO_NECESSE(arca_volumen_imaginem_scribere(fons, via, &seq,
        &massa));
    imago = volumen_aperire_aut_creare(p, via);
    CREDO_NECESSE_NON_NIHIL(imago);

    CREDO_GRADUS("actum novum in imagine: seq + I");
    CREDO_VERUM(volumen_actum_appendere(imago, "nota.scripta",
        _lit("{}", p)) == seq + I);

    CREDO_GRADUS("numerator AUTOINCREMENT cum cauda deleta");
    /* fons n = 1, 2 tenet sed numerator IV est: proximum V */
    CREDO_NECESSE(_exsequi(imago,
        "INSERT INTO proba_numerata (t) VALUES"
        " ('e')"));
    CREDO_VERUM(_numerus(imago, "SELECT MAX(n) FROM proba_numerata")
        == (s64)V);
    CREDO_NECESSE(_exsequi(fons, "INSERT INTO proba_numerata (t) VALUES"
        " ('e')"));
    CREDO_VERUM(_numerus(fons, "SELECT MAX(n) FROM proba_numerata")
        == (s64)V);

    CREDO_GRADUS("massa nova in imagine: ordo post ultimam");
    {
        character hex[SIGILLUM_HEX_MENSURA];

        CREDO_NECESSE(volumen_massam_condere(imago, _lit("nova massa",
            p), hex));
        CREDO_VERUM(_numerus(imago, "SELECT MAX(rowid) FROM massae")
            == massa + I);
    }
    volumen_claudere(imago);
    _plagulam_delere(via);
    volumen_claudere(fons);
}

interior vacuum
_sectio_imago_recusationes (
    CredoContextus* c)
{
      Piscina* p     = c->piscina;
      Volumen* fons  = _volumen_cum_actis(p);
    character  via[CXXVIII];
          s64  seq    = -I;
          s64  massa  = -I;

    CREDO_NECESSE_NON_NIHIL(fons);

    CREDO_GRADUS("meta iam exsistit: intacta manet");
    _via_nova(via, "recusata");
    CREDO_NECESSE(filum_scribere_literis(via, "non volumen"));
    CREDO_FALSUM(arca_volumen_imaginem_scribere(fons, via, &seq,
        &massa));
    CREDO_CHORDA_AEQUALIS_LITERIS(filum_legere_totum(via, p),
        "non volumen");
    CREDO_VERUM(strlen(arca_volumen_causa()) > ZEPHYRUM);
    _plagulam_delere(via);

    CREDO_GRADUS("directorium absens: nihil relictum");
    CREDO_FALSUM(arca_volumen_imaginem_scribere(fons,
        "/tmp/arca_directorium_absens/imago.volumen", &seq, &massa));

    CREDO_GRADUS("argumenta nulla");
    _via_nova(via, "nulla");
    CREDO_FALSUM(arca_volumen_imaginem_scribere(NIHIL, via, &seq,
        &massa));
    CREDO_FALSUM(arca_volumen_imaginem_scribere(fons, NIHIL, &seq,
        &massa));
    CREDO_FALSUM(filum_existit(via));

    CREDO_GRADUS("tabula virtualis: recusata et nominata");
    si (_exsequi(fons, "CREATE VIRTUAL TABLE proba_virtualis USING"
            " fts5(textus)"))
    {
        CREDO_FALSUM(arca_volumen_imaginem_scribere(fons, via, &seq,
            &massa));
        /* causa PROPRIA (non defectus fortuitus tabularum umbrae) */
        CREDO_LITERAE_AEQUALES(arca_volumen_causa(),
            "tabula virtualis: proba_virtualis");
        CREDO_FALSUM(filum_existit(via));
    }
    alioquin
    {
        /* sqlite sine fts5: gradus non applicabilis - notatur */
        imprimere("  (fts5 abest: tabula virtualis non probata)\n");
    }
    CREDO_FALSUM(volumen_in_transactione(fons));
    volumen_claudere(fons);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "incarnatio", _sectio_incarnatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "acta post", _sectio_acta_post, NIHIL, NIHIL, NIHIL, NIHIL },
    { "massae post", _sectio_massae_post, NIHIL, NIHIL, NIHIL, NIHIL },
    { "termini", _sectio_termini, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lector solus", _sectio_lector_solus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "imago tota", _sectio_imago_tota, NIHIL, NIHIL, NIHIL, NIHIL },
    { "massae vacuae", _sectio_massae_vacuae, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "imago iuxta scriptorem", _sectio_imago_iuxta_scriptorem, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "numeri servati", _sectio_numeri_servati, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "imago: recusationes", _sectio_imago_recusationes, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("arca_volumen", SECTIONES);
}
