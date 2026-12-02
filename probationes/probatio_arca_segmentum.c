/* probatio_arca_segmentum.c - textus planus segmenti (arca-plan-2 T1) */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "volumen.h"
#include "credo.h"
#include "arca_segmentum.h"
#include <stdio.h>
#include <string.h>

#define REPLICA_A    "01M7K0QRG4AW6EX0XFECK5RV6M"
#define REPLICA_B    "01M7K0QRG4AW6EX0XFECK5RV7N"
#define INCARNATIO   "01M8A0QRG4AW6EX0XFECK5RV8P"
#define SIGILLUM_I \
    "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
#define SIGILLUM_II \
    "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"

interior chorda
_lit (
    constans character* litterae,
               Piscina* p)
{
    redde chorda_ex_literis(litterae, p);
}

interior chorda
_octeti (
    constans character* datum,
                   i32  n,
               Piscina* p)
{
    chorda c;

    c.datum    = (i8*)piscina_allocare(p, (memoriae_index)(n + I));
    c.mensura  = n;
    memcpy(c.datum, datum, (size_t)n);
    redde c;
}

/* actum addere; basis_hora 0 = sine basi */
interior VolumenActum*
_actum (
                   Xar* acta,
               Piscina* p,
                   s64  seq,
    constans character* genus,
                chorda  datum,
    constans character* replica,
                   s64  hora,
                   s64  basis_hora,
                   s64  seq_originis)
{
    VolumenActum* a = (VolumenActum*)xar_addere(acta);

    memset(a, ZEPHYRUM, magnitudo(*a));
    a->seq                = seq;
    a->momentum           = _lit("2026-12-01T10:00:00.000Z", p);
    a->genus              = _lit(genus, p);
    a->datum              = datum;
    a->identitas.hora     = hora;
    a->identitas.machina  = _lit("machina-una", p);
    a->identitas.replica  = _lit(replica, p);
    si (basis_hora > ZEPHYRUM)
    {
        a->basis.hora     = basis_hora;
        a->basis.machina  = _lit("machina-altera", p);
        a->basis.replica  = _lit(REPLICA_B, p);
    }
    alioquin
    {
        a->basis.machina = _lit("", p);
        a->basis.replica = _lit("", p);
    }
    a->seq_originis = seq_originis;
    redde a;
}

interior vacuum
_massa (
                   Xar* massae,
               Piscina* p,
    constans character* sigillum,
                   i64  mensura)
{
    ArcaMassaNota* m = (ArcaMassaNota*)xar_addere(massae);

    m->sigillum  = _lit(sigillum, p);
    m->mensura   = mensura;
}

interior ArcaSegmentiCaput
_caput (
    Piscina* p,
        i32  k,
        s64  ab,
        s64  ad,
        s64  massae_ab,
        s64  massae_ad)
{
    ArcaSegmentiCaput c;

    c.replica     = _lit(REPLICA_A, p);
    c.incarnatio  = _lit(INCARNATIO, p);
    c.k           = k;
    c.ab          = ab;
    c.ad          = ad;
    c.massae_ab   = massae_ab;
    c.massae_ad   = massae_ad;
    redde c;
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

/* exemplum trium actorum et duarum massarum */
interior chorda
_exemplum (
              Piscina*  p,
    ArcaSegmentiCaput*  caput,
                  Xar** acta,
                  Xar** massae)
{
    *acta    = xar_creare(p, (i32)magnitudo(VolumenActum));
    *massae  = xar_creare(p, (i32)magnitudo(ArcaMassaNota));
    (vacuum)_actum(*acta, p, CI, "pictor.linea", _lit("{\"x\":1}", p),
        REPLICA_A, (s64)116047330508800001L, (s64)116047330508800000L,
        CI);
    (vacuum)_actum(*acta, p, CII, "plagula-condita",
        _lit("{\"via\":\"a.png\"}", p), REPLICA_B,
        (s64)116047330508800002L, ZEPHYRUM, XLII);
    (vacuum)_actum(*acta, p, CIII, "nota.scripta", _lit("", p),
        REPLICA_A, (s64)116047330508800003L, ZEPHYRUM, CIII);
    _massa(*massae, p, SIGILLUM_I, III);
    _massa(*massae, p, SIGILLUM_II, ZEPHYRUM);
    *caput = _caput(p, VII, CI, CIII, IX, XI);
    redde arca_segmentum_scribere(caput, *acta, *massae, p);
}


interior vacuum
_sectio_iter (
    CredoContextus* c)
{
    ArcaSegmentiCaput  caput;
    ArcaSegmentiCaput  lectum;
                  Xar* acta;
                  Xar* massae;
                  Xar* acta_lecta     = NIHIL;
                  Xar* massae_lectae  = NIHIL;
               chorda  textus;
                  i32  k;

    textus = _exemplum(c->piscina, &caput, &acta, &massae);
    CREDO_NECESSE(textus.mensura > ZEPHYRUM);
    CREDO_NECESSE(arca_segmentum_legere(textus, &lectum, &acta_lecta,
        &massae_lectae, c->piscina));
    CREDO_CHORDA_AEQUALIS_LITERIS(lectum.replica, REPLICA_A);
    CREDO_CHORDA_AEQUALIS_LITERIS(lectum.incarnatio, INCARNATIO);
    CREDO_AEQUALIS_I32(lectum.k, VII);
    CREDO_VERUM(lectum.ab == (s64)CI && lectum.ad == (s64)CIII);
    CREDO_VERUM(lectum.massae_ab == (s64)IX
        && lectum.massae_ad == (s64)XI);
    CREDO_NECESSE(xar_numerus(acta_lecta) == III);
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_VERUM(_acta_aequalia(
            (VolumenActum*)xar_obtinere(acta, k),
            (VolumenActum*)xar_obtinere(acta_lecta, k)));
    }
    CREDO_NECESSE(xar_numerus(massae_lectae) == II);
    {
        ArcaMassaNota* m = (ArcaMassaNota*)xar_obtinere(massae_lectae,
            ZEPHYRUM);

        CREDO_CHORDA_AEQUALIS_LITERIS(m->sigillum, SIGILLUM_I);
        CREDO_VERUM(m->mensura == (i64)III);
        m = (ArcaMassaNota*)xar_obtinere(massae_lectae, I);
        CREDO_CHORDA_AEQUALIS_LITERIS(m->sigillum, SIGILLUM_II);
        CREDO_VERUM(m->mensura == (i64)ZEPHYRUM);
    }
}

#define TEXTUS_FIXUS \
    "{\"arca\":\"segmentum\",\"forma\":\"1\",\"replica\":\"" REPLICA_A \
    "\",\"incarnatio\":\"" INCARNATIO "\",\"k\":\"7\",\"ab\":\"101\"," \
    "\"ad\":\"103\",\"massae_ab\":\"9\",\"massae_ad\":\"11\"}\n" \
    "{\"seq\":\"101\",\"momentum\":\"2026-12-01T10:00:00.000Z\"," \
    "\"genus\":\"pictor.linea\",\"datum\":\"{\\\"x\\\":1}\"," \
    "\"hora\":\"116047330508800001\",\"machina\":\"machina-una\"," \
    "\"replica\":\"" REPLICA_A "\"," \
    "\"basis_hora\":\"116047330508800000\"," \
    "\"basis_machina\":\"machina-altera\"," \
    "\"basis_replica\":\"" REPLICA_B "\",\"seq_originis\":\"101\"}\n" \
    "{\"seq\":\"102\",\"momentum\":\"2026-12-01T10:00:00.000Z\"," \
    "\"genus\":\"plagula-condita\"," \
    "\"datum\":\"{\\\"via\\\":\\\"a.png\\\"}\"," \
    "\"hora\":\"116047330508800002\",\"machina\":\"machina-una\"," \
    "\"replica\":\"" REPLICA_B "\",\"basis_hora\":\"0\"," \
    "\"basis_machina\":\"\",\"basis_replica\":\"\"," \
    "\"seq_originis\":\"42\"}\n" \
    "{\"seq\":\"103\",\"momentum\":\"2026-12-01T10:00:00.000Z\"," \
    "\"genus\":\"nota.scripta\",\"datum\":\"\"," \
    "\"hora\":\"116047330508800003\",\"machina\":\"machina-una\"," \
    "\"replica\":\"" REPLICA_A "\",\"basis_hora\":\"0\"," \
    "\"basis_machina\":\"\",\"basis_replica\":\"\"," \
    "\"seq_originis\":\"103\"}\n" \
    "{\"massae\":[{\"sigillum\":\"" SIGILLUM_I "\",\"mensura\":\"3\"}," \
    "{\"sigillum\":\"" SIGILLUM_II "\",\"mensura\":\"0\"}]}\n"

interior vacuum
_sectio_forma_fixa (
    CredoContextus* c)
{
    ArcaSegmentiCaput  caput;
                  Xar* acta;
                  Xar* massae;
               chorda  textus;

    textus = _exemplum(c->piscina, &caput, &acta, &massae);
    CREDO_CHORDA_AEQUALIS_LITERIS(textus, TEXTUS_FIXUS);
    /* et textus manu scriptus legitur */
    CREDO_VERUM(arca_segmentum_legere(_lit(TEXTUS_FIXUS, c->piscina),
        &caput, &acta, &massae, c->piscina));
    CREDO_AEQUALIS_I32(xar_numerus(acta), III);
}

interior vacuum
_sectio_octeti_difficiles (
    CredoContextus* c)
{
              Piscina* p = c->piscina;
    ArcaSegmentiCaput  caput;
    ArcaSegmentiCaput  lectum;
                  Xar* acta   = xar_creare(p,
                           (i32)magnitudo(VolumenActum));
                              Xar* lecta   = NIHIL;
                              Xar* massae  = NIHIL;
                           chorda  textus;
                           chorda  omnes;
                              i32  k;
    hic_manens constans character  DIFFICILE[] =
        "a\"b\\c\nd\re\tf\0g\x01\x1f\x7f\xc3\xa9\xff\xfe {\"\\u0041\"}";

    /* omnes CCLVI octeti */
    omnes.datum    = (i8*)piscina_allocare(p, CCLVI);
    omnes.mensura  = CCLVI;
    per (k = ZEPHYRUM; k < CCLVI; k++)
    {
        omnes.datum[k] = (i8)k;
    }
    (vacuum)_actum(acta, p, I, "g\"enus\\", _octeti(DIFFICILE,
        (i32)magnitudo(DIFFICILE) - I, p), REPLICA_A, (s64)V, ZEPHYRUM,
        I);
    (vacuum)_actum(acta, p, II, "omnes", omnes, REPLICA_A, (s64)VI,
        ZEPHYRUM, II);
    caput   = _caput(p, I, I, II, ZEPHYRUM, ZEPHYRUM);
    textus  = arca_segmentum_scribere(&caput, acta, NIHIL, p);
    CREDO_NECESSE(textus.mensura > ZEPHYRUM);

    CREDO_GRADUS("textus: linea una per actum, sine octetis nudis");
    {
        i32 lineae  = ZEPHYRUM;
        i32 nudi    = ZEPHYRUM;

        per (k = ZEPHYRUM; k < (i32)textus.mensura; k++)
        {
            si (textus.datum[k] == '\n')
            {
                lineae++;
            }
            alioquin si (   textus.datum[k] < 0x20
                         || textus.datum[k] == 0x7f)
            {
                nudi++;
            }
        }
        CREDO_AEQUALIS_I32(lineae, IV);
        CREDO_AEQUALIS_I32(nudi, ZEPHYRUM);
    }
    CREDO_CHORDA_CONTINET(textus, _lit("\\u0000g\\u0001\\u001f\\u007f",
        p));
    CREDO_CHORDA_CONTINET(textus, _lit("\"genus\":\"g\\\"enus\\\\\"",
        p));

    CREDO_GRADUS("iter octetim");
    CREDO_NECESSE(arca_segmentum_legere(textus, &lectum, &lecta,
        &massae,
        p));
    CREDO_NECESSE(xar_numerus(lecta) == II);
    per (k = ZEPHYRUM; k < II; k++)
    {
        CREDO_VERUM(_acta_aequalia((VolumenActum*)xar_obtinere(acta, k),
            (VolumenActum*)xar_obtinere(lecta, k)));
    }
    CREDO_AEQUALIS_I32(xar_numerus(massae), ZEPHYRUM);
}

interior vacuum
_sectio_determinismus (
    CredoContextus* c)
{
    ArcaSegmentiCaput  caput;
                  Xar* acta;
                  Xar* massae;
               chorda  primus;
               chorda  alter;

    primus  = _exemplum(c->piscina, &caput, &acta, &massae);
    alter   = arca_segmentum_scribere(&caput, acta, massae, c->piscina);
    CREDO_NECESSE(primus.mensura > ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis(primus, alter));
    alter  = _exemplum(c->piscina, &caput, &acta, &massae);
    CREDO_VERUM(chorda_aequalis(primus, alter));
}

interior vacuum
_sectio_vacua (
    CredoContextus* c)
{
              Piscina* p = c->piscina;
    ArcaSegmentiCaput  caput;
    ArcaSegmentiCaput  lectum;
                  Xar* acta   = xar_creare(p,
                           (i32)magnitudo(VolumenActum));
                 Xar* massae = xar_creare(p,
                           (i32)magnitudo(ArcaMassaNota));
                 Xar* lecta   = NIHIL;
                 Xar* lectae  = NIHIL;
              chorda  textus;

    CREDO_GRADUS("massae sine actis: ad = ab - 1");
    _massa(massae, p, SIGILLUM_I, (i64)5000000000UL);
    caput   = _caput(p, II, CIV, CIII, XI, XII);
    textus  = arca_segmentum_scribere(&caput, NIHIL, massae, p);
    CREDO_NECESSE(textus.mensura > ZEPHYRUM);
    CREDO_NECESSE(arca_segmentum_legere(textus, &lectum, &lecta,
        &lectae,
        p));
    CREDO_AEQUALIS_I32(xar_numerus(lecta), ZEPHYRUM);
    CREDO_AEQUALIS_I32(xar_numerus(lectae), I);
    CREDO_VERUM(lectum.ab == (s64)CIV && lectum.ad == (s64)CIII);
    CREDO_VERUM(((ArcaMassaNota*)xar_obtinere(lectae,
        ZEPHYRUM))->mensura
        == (i64)5000000000UL);

    CREDO_GRADUS("acta sine massis");
    (vacuum)_actum(acta, p, I, "g", _lit("d", p), REPLICA_A, (s64)V,
        ZEPHYRUM, I);
    caput   = _caput(p, I, I, I, ZEPHYRUM, ZEPHYRUM);
    textus  = arca_segmentum_scribere(&caput, acta, NIHIL, p);
    CREDO_NECESSE(textus.mensura > ZEPHYRUM);
    CREDO_CHORDA_TERMINATUR(textus, _lit("{\"massae\":[]}\n", p));
    CREDO_VERUM(arca_segmentum_legere(textus, &lectum, &lecta, &lectae,
        p));

    CREDO_GRADUS("scriptor recusat: caput et acta discrepant");
    caput = _caput(p, I, I, II, ZEPHYRUM, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)arca_segmentum_scribere(&caput, acta, NIHIL,
        p).mensura, ZEPHYRUM);
    caput = _caput(p, I, II, II, ZEPHYRUM, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)arca_segmentum_scribere(&caput, acta, NIHIL,
        p).mensura, ZEPHYRUM);
    caput = _caput(p, ZEPHYRUM, I, I, ZEPHYRUM, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)arca_segmentum_scribere(&caput, acta, NIHIL,
        p).mensura, ZEPHYRUM);
    caput = _caput(p, I, I, I, V, IV);
    CREDO_AEQUALIS_I32((i32)arca_segmentum_scribere(&caput, acta, NIHIL,
        p).mensura, ZEPHYRUM);
    CREDO_GRADUS("scriptor recusat: sigillum malum");
    _massa(massae, p, "ba7816bf", I);
    caput = _caput(p, I, I, I, ZEPHYRUM, II);
    CREDO_AEQUALIS_I32((i32)arca_segmentum_scribere(&caput, acta,
        massae,
        p).mensura, ZEPHYRUM);
}

#define CAPUT_BONUM \
    "{\"arca\":\"segmentum\",\"forma\":\"1\",\"replica\":\"" REPLICA_A \
    "\",\"incarnatio\":\"" INCARNATIO "\",\"k\":\"1\",\"ab\":\"1\"," \
    "\"ad\":\"2\",\"massae_ab\":\"0\",\"massae_ad\":\"0\"}\n"
#define ACTUM_CUM(seq) \
    "{\"seq\":\"" seq "\",\"momentum\":\"m\",\"genus\":\"g\"," \
    "\"datum\":\"d\",\"hora\":\"5\",\"machina\":\"x\",\"replica\":\"" \
    REPLICA_A "\",\"basis_hora\":\"0\",\"basis_machina\":\"\"," \
    "\"basis_replica\":\"\",\"seq_originis\":\"1\"}\n"
#define MASSAE_NULLAE "{\"massae\":[]}\n"

interior vacuum
_recusatur (
               Piscina* p,
    constans character* textus)
{
    ArcaSegmentiCaput  caput;
                  Xar* acta    = NIHIL;
                  Xar* massae  = NIHIL;

    CREDO_FALSUM(arca_segmentum_legere(_lit(textus, p), &caput, &acta,
        &massae, p));
}

interior vacuum
_sectio_lectio_stricta (
    CredoContextus* c)
{
              Piscina* p = c->piscina;
    ArcaSegmentiCaput  caput;
                  Xar* acta    = NIHIL;
                  Xar* massae  = NIHIL;

    CREDO_GRADUS("bonum");
    CREDO_NECESSE(arca_segmentum_legere(_lit(CAPUT_BONUM ACTUM_CUM("1")
        ACTUM_CUM("2") MASSAE_NULLAE, p), &caput, &acta, &massae, p));
    CREDO_AEQUALIS_I32(xar_numerus(acta), II);

    CREDO_GRADUS("seq saliens; seq iteratum; ad non congruit");
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("3")
        MASSAE_NULLAE);
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("1")
        MASSAE_NULLAE);
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("1") MASSAE_NULLAE);
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("2")
        ACTUM_CUM("3") MASSAE_NULLAE);
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("2") ACTUM_CUM("3")
        MASSAE_NULLAE);

    CREDO_GRADUS("linea massarum: absens, bis, non ultima");
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("2"));
    _recusatur(p,
        CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("2") MASSAE_NULLAE
        MASSAE_NULLAE);
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("1") MASSAE_NULLAE
        ACTUM_CUM("2"));

    CREDO_GRADUS("cauda; linea ultima non finita; vacuus");
    _recusatur(p,
        CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("2") MASSAE_NULLAE
        "\n");
    _recusatur(p,
        CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("2") MASSAE_NULLAE
        "x");
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("2")
        "{\"massae\":[]}");
    _recusatur(p, "");
    _recusatur(p, CAPUT_BONUM);

    CREDO_GRADUS("caput: forma 2; genus aliud; clavis ignota; ordo");
    _recusatur(p, "{\"arca\":\"segmentum\",\"forma\":\"2\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":\"1\",\"ab\":\"1\",\"ad\":\"0\",\"massae_ab\":\"0\","
        "\"massae_ad\":\"0\"}\n" MASSAE_NULLAE);
    _recusatur(p, "{\"arca\":\"imago\",\"forma\":\"1\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":\"1\",\"ab\":\"1\",\"ad\":\"0\",\"massae_ab\":\"0\","
        "\"massae_ad\":\"0\"}\n" MASSAE_NULLAE);
    _recusatur(p, "{\"arca\":\"segmentum\",\"forma\":\"1\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":\"1\",\"ab\":\"1\",\"ad\":\"0\",\"massae_ab\":\"0\","
        "\"massae_ad\":\"0\",\"novum\":\"1\"}\n" MASSAE_NULLAE);
    _recusatur(p, "{\"forma\":\"1\",\"arca\":\"segmentum\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":\"1\",\"ab\":\"1\",\"ad\":\"0\",\"massae_ab\":\"0\","
        "\"massae_ad\":\"0\"}\n" MASSAE_NULLAE);
    CREDO_GRADUS("caput vacuum bonum (ad = ab - 1) legitur");
    CREDO_VERUM(arca_segmentum_legere(_lit(
        "{\"arca\":\"segmentum\",\"forma\":\"1\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":\"1\",\"ab\":\"1\",\"ad\":\"0\",\"massae_ab\":\"0\","
        "\"massae_ad\":\"0\"}\n" MASSAE_NULLAE, p), &caput, &acta,
        &massae, p));

    CREDO_GRADUS("numeri: signum, zephyrus praevius, vacuus, nudus");
    _recusatur(p, "{\"arca\":\"segmentum\",\"forma\":\"1\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":\"01\",\"ab\":\"1\",\"ad\":\"0\",\"massae_ab\":\"0\","
        "\"massae_ad\":\"0\"}\n" MASSAE_NULLAE);
    _recusatur(p, "{\"arca\":\"segmentum\",\"forma\":\"1\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":\"1\",\"ab\":\"+1\",\"ad\":\"0\",\"massae_ab\":\"0\","
        "\"massae_ad\":\"0\"}\n" MASSAE_NULLAE);
    _recusatur(p, "{\"arca\":\"segmentum\",\"forma\":\"1\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":\"1\",\"ab\":\"1\",\"ad\":\"-1\",\"massae_ab\":\"0\","
        "\"massae_ad\":\"0\"}\n" MASSAE_NULLAE);
    _recusatur(p, "{\"arca\":\"segmentum\",\"forma\":\"1\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":\"\",\"ab\":\"1\",\"ad\":\"0\",\"massae_ab\":\"0\","
        "\"massae_ad\":\"0\"}\n" MASSAE_NULLAE);
    _recusatur(p, "{\"arca\":\"segmentum\",\"forma\":\"1\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":1,\"ab\":\"1\",\"ad\":\"0\",\"massae_ab\":\"0\","
        "\"massae_ad\":\"0\"}\n" MASSAE_NULLAE);
    _recusatur(p, "{\"arca\":\"segmentum\",\"forma\":\"1\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":\"1\",\"ab\":\"99999999999999999999\",\"ad\":\"0\","
        "\"massae_ab\":\"0\",\"massae_ad\":\"0\"}\n" MASSAE_NULLAE);
    _recusatur(p, "{\"arca\":\"segmentum\",\"forma\":\"1\","
        "\"replica\":\"" REPLICA_A "\",\"incarnatio\":\"" INCARNATIO
        "\",\"k\":\"0\",\"ab\":\"1\",\"ad\":\"0\",\"massae_ab\":\"0\","
        "\"massae_ad\":\"0\"}\n" MASSAE_NULLAE);

    CREDO_GRADUS("evasiones alienae; spatia");
    _recusatur(p, CAPUT_BONUM
        "{\"seq\":\"1\",\"momentum\":\"m\",\"genus\":\"g\","
        "\"datum\":\"a\\nb\",\"hora\":\"5\",\"machina\":\"x\","
        "\"replica\":\"" REPLICA_A "\",\"basis_hora\":\"0\","
        "\"basis_machina\":\"\",\"basis_replica\":\"\","
        "\"seq_originis\":\"1\"}\n" ACTUM_CUM("2") MASSAE_NULLAE);
    _recusatur(p, CAPUT_BONUM
        "{\"seq\":\"1\",\"momentum\":\"m\",\"genus\":\"g\","
        "\"datum\":\"a\\u000Ab\",\"hora\":\"5\",\"machina\":\"x\","
        "\"replica\":\"" REPLICA_A "\",\"basis_hora\":\"0\","
        "\"basis_machina\":\"\",\"basis_replica\":\"\","
        "\"seq_originis\":\"1\"}\n" ACTUM_CUM("2") MASSAE_NULLAE);
    _recusatur(p, CAPUT_BONUM
        "{\"seq\":\"1\",\"momentum\":\"m\",\"genus\":\"g\","
        "\"datum\":\"a\\u0041b\",\"hora\":\"5\",\"machina\":\"x\","
        "\"replica\":\"" REPLICA_A "\",\"basis_hora\":\"0\","
        "\"basis_machina\":\"\",\"basis_replica\":\"\","
        "\"seq_originis\":\"1\"}\n" ACTUM_CUM("2") MASSAE_NULLAE);
    _recusatur(p, CAPUT_BONUM
        "{\"seq\": \"1\",\"momentum\":\"m\",\"genus\":\"g\","
        "\"datum\":\"d\",\"hora\":\"5\",\"machina\":\"x\","
        "\"replica\":\"" REPLICA_A "\",\"basis_hora\":\"0\","
        "\"basis_machina\":\"\",\"basis_replica\":\"\","
        "\"seq_originis\":\"1\"}\n" ACTUM_CUM("2") MASSAE_NULLAE);

    CREDO_GRADUS("actum: hora 0; genus vacuum");
    _recusatur(p, CAPUT_BONUM
        "{\"seq\":\"1\",\"momentum\":\"m\",\"genus\":\"g\","
        "\"datum\":\"d\",\"hora\":\"0\",\"machina\":\"x\","
        "\"replica\":\"" REPLICA_A "\",\"basis_hora\":\"0\","
        "\"basis_machina\":\"\",\"basis_replica\":\"\","
        "\"seq_originis\":\"1\"}\n" ACTUM_CUM("2") MASSAE_NULLAE);
    _recusatur(p, CAPUT_BONUM
        "{\"seq\":\"1\",\"momentum\":\"m\",\"genus\":\"\","
        "\"datum\":\"d\",\"hora\":\"5\",\"machina\":\"x\","
        "\"replica\":\"" REPLICA_A "\",\"basis_hora\":\"0\","
        "\"basis_machina\":\"\",\"basis_replica\":\"\","
        "\"seq_originis\":\"1\"}\n" ACTUM_CUM("2") MASSAE_NULLAE);

    CREDO_GRADUS("massae: sigillum breve, maiusculum; mensura mala");
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("2")
        "{\"massae\":[{\"sigillum\":\"ba7816bf\",\"mensura\":\"3\"}]}\n");
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("2")
        "{\"massae\":[{\"sigillum\":\"BA7816bf8f01cfea414140de5dae2223b00"
        "361a396177a9cb410ff61f20015ad\",\"mensura\":\"3\"}]}\n");
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("2")
        "{\"massae\":[{\"sigillum\":\"" SIGILLUM_I
        "\",\"mensura\":\"03\"}]}\n");
    _recusatur(p, CAPUT_BONUM ACTUM_CUM("1") ACTUM_CUM("2")
        "{\"massae\":[{\"sigillum\":\"" SIGILLUM_I
        "\",\"mensura\":\"3\"},]}\n");
}

interior vacuum
_sectio_metiri (
    CredoContextus* c)
{
              Piscina* p = c->piscina;
    ArcaSegmentiCaput  caput;
                  Xar* acta;
                  Xar* massae;
               chorda  textus;
                  i32  k;
                  i32  locus = ZEPHYRUM;
                  i32  linea = ZEPHYRUM;

    textus = _exemplum(p, &caput, &acta, &massae);
    CREDO_NECESSE(textus.mensura > ZEPHYRUM);
    /* linea 0 caput; lineae 1..3 acta */
    per (k = ZEPHYRUM; k < (i32)textus.mensura; k++)
    {
        si (textus.datum[k] == '\n')
        {
            si (linea >= I && linea <= III)
            {
                CREDO_AEQUALIS_I32(arca_segmentum_actum_metiri(
                    (VolumenActum*)xar_obtinere(acta, linea - I)),
                    k + I - locus);
            }
            linea++;
            locus = k + I;
        }
    }
    CREDO_AEQUALIS_I32(linea, V);
    {
        /* octeti evadendi sexies crescunt */
        Xar* difficilia = xar_creare(p, (i32)magnitudo(VolumenActum));
        VolumenActum* a = _actum(difficilia, p, I, "g", _octeti(
            "\0\0\"\\x", V, p), REPLICA_A, (s64)V, ZEPHYRUM, I);
        VolumenActum* b = _actum(difficilia, p, II, "g", _lit("xxxxx",
            p), REPLICA_A, (s64)V, ZEPHYRUM, II);

        CREDO_AEQUALIS_I32(arca_segmentum_actum_metiri(a),
            arca_segmentum_actum_metiri(b) + V + V + I + I);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "iter", _sectio_iter, NIHIL, NIHIL, NIHIL, NIHIL },
    { "forma fixa", _sectio_forma_fixa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "octeti difficiles", _sectio_octeti_difficiles, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "determinismus", _sectio_determinismus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "vacua", _sectio_vacua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lectio stricta", _sectio_lectio_stricta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "metiri", _sectio_metiri, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("arca_segmentum", SECTIONES);
}
