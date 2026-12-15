/* probatio_arca.c - volumen in situlam sigillatum (arca-plan-2 T6):
 * sigillatio prima, nihil novi, sine memoria, limites segmenti, massa
 * sine acto, ruina in quoque gradu, scriptor vivus, memoria finita,
 * volumen solum lectum, imago iterata. Omnia contra S3 fictum. */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "filum.h"
#include "iter_directoria.h"
#include "moneta.h"
#include "sigillum.h"
#include "volumen.h"
#include "scrinium.h"
#include "credo.h"
#include "arca_anulus.h"
#include "arca_forma.h"
#include "arca_segmentum.h"
#include "arca_volumen.h"
#include "arca_situla.h"
#include "arca.h"
#include "arca_orbis.h"
#include "communio.h"
#include "communio_orbis.h"
#include <stdio.h>
#include <string.h>

#define MIB  (MXXIV * MXXIV)

interior chorda
_lit (
    constans character* litterae,
               Piscina* p)
{
    redde chorda_ex_literis(litterae, p);
}

interior vacuum
_vacuare_chordam (
    chorda* c)
{
    c->datum    = NIHIL;
    c->mensura  = ZEPHYRUM;
}

/* filum n octetorum determinatorum; sigillum eius in hex */
interior b32
_filum_exempli (
    constans character* via,
                   i32  n,
                   i32  semen,
             character* hex)
{
              Piscina* p = piscina_generare_dynamicum("arca_exemplum",
                              II * MIB);
        FilumScriptor* scriptor = filum_scriptor_aperire(via,
                                     FILUM_MODUS_CREARE, p);
    SigillumContextus  contextus;
             Sigillum  s;
                  i32  locus  = ZEPHYRUM;
                  b32  bene   = scriptor != NIHIL;
                   i8* capsa = (i8*)piscina_allocare(p,
                                   (memoriae_index)MIB);
                  i32 status = semen * 2654435 + XVII;

    sigillum_incipere(&contextus);
    dum (bene && locus < n)
    {
        i32 pars = n - locus > MIB ? MIB : n - locus;
        i32 k;

        per (k = ZEPHYRUM; k < pars; k++)
        {
            status    = status * 1103515245 + 12345;
            capsa[k]  = (i8)((status >> XVI) & 0xff);
        }
        sigillum_addere(&contextus, capsa, (memoriae_index)pars);
        bene   = filum_scriptor_octetos_scribere(scriptor, capsa, pars);
        locus  += pars;
    }
    si (scriptor)
    {
        filum_scriptor_claudere(scriptor);
    }
    s = sigillum_finire(&contextus);
    sigillum_hex(&s, hex);
    piscina_destruere(p);
    redde bene;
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

/* SHA-256 fili (hex); vacuum si filum abest */
interior vacuum
_sigillum_fili (
    constans character* via,
             character* hex)
{
     Piscina* p = piscina_generare_dynamicum("arca_sig", II * MIB);
      chorda  totum;
    Sigillum  s;

    hex[ZEPHYRUM] = '\0';
    si (filum_existit(via))
    {
        totum  = filum_legere_totum(via, p);
        s      = sigillum_computare(totum.datum,
            (memoriae_index)totum.mensura);
        sigillum_hex(&s, hex);
    }
    piscina_destruere(p);
}

interior chorda
_titulus_segmenti (
    Volumen* v,
        i32  k,
        s64  m,
        s64  b,
    Piscina* p)
{
    ArcaTerminus t;

    t.k = k;
    t.m = m;
    t.b = b;
    redde arca_titulus_segmenti(_lit(ARCA_ORBIS_ARCA, p),
        volumen_replica(v), arca_volumen_incarnatio(v, p), &t, p);
}

interior b32
_adest (
    ArcaOrbis* o,
       chorda  titulus)
{
    redde simulacrum_obiectum_corpus(o->simulacrum, titulus).mensura
        > ZEPHYRUM;
}

/* segmentum ex situla captum et lectum */
interior b32
_segmentum (
            ArcaOrbis*  o,
               chorda   titulus,
    ArcaSegmentiCaput*  caput,
                  Xar** acta,
                  Xar** massae,
               chorda*  planum,
              Piscina*  p)
{
    chorda causa;

    redde arca_situla_capere(&o->situla, titulus, ARCA_SEGMENTUM,
        planum, &causa, p)
        && arca_segmentum_legere(*planum, caput, acta, massae, p);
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
        && a->seq_originis == b->seq_originis;
}

interior vacuum
_via_memoriae (
    constans ArcaOrbis* o,
             character* via)
{
    sprintf(via, "%s.memoria", o->opus);
}

/* ===== prima sigillatio ===== */
interior vacuum
_sectio_prima (
    CredoContextus* c)
{
              Piscina* p = c->piscina;
            ArcaOrbis  orbis;
              Volumen* v;
              Volumen* imago;
          ArcaRelatio  relatio;
    ArcaSegmentiCaput  caput;
         ArcaTerminus  notus;
            character  memoria[CCLVI];
            character  via_imaginis[CCLVI];
               chorda  causa;
               chorda  planum;
               chorda  titulus;
               chorda  incarnatio;
                  Xar* acta;
                  Xar* massae;
                  Xar* fontis;
                  Xar* massae_fontis;
                  s64  ad;
                  i32  k;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    _via_memoriae(&orbis, memoria);
    v = arca_orbis_volumen(p, XXV, III);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_VERUM(volumen_seq_ultimum(v) == (s64)XXV);

    CREDO_GRADUS("cursus primus: relatio");
    memset(&relatio, 0x55, magnitudo(relatio));
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_VERUM(relatio.imago);
    CREDO_AEQUALIS_I32(relatio.segmenta, I);
    CREDO_VERUM(relatio.acta == (s64)XXV);
    CREDO_AEQUALIS_I32(relatio.massae, III);
    CREDO_AEQUALIS_I32(relatio.massae_iam, ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.finis.k, I);
    CREDO_VERUM(relatio.finis.m == (s64)XXV);
    CREDO_VERUM(relatio.finis.b == (s64)III);
    CREDO_VERUM(relatio.octeti > ZEPHYRUM);

    /* nec plagula imaginis nec massa plana in directorio operis */
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);

    CREDO_GRADUS("tituli exacti: imago, III massae, segmentum");
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, V);
    /* volumen numquam restitutum: incarnatio = replica */
    CREDO_VERUM(chorda_aequalis(arca_volumen_incarnatio(v, p),
        volumen_replica(v)));
    titulus = arca_titulus_imaginis(_lit(ARCA_ORBIS_ARCA, p),
        volumen_replica(v), volumen_replica(v), (s64)XXV, (s64)III, p);
    CREDO_VERUM(_adest(&orbis, titulus));
    CREDO_CHORDA_TERMINATUR(titulus, _lit(
        "/0000000000000025-0000000000000003", p));
    massae_fontis = arca_volumen_massae_post(v, ZEPHYRUM, C, &ad, p);
    CREDO_NECESSE(massae_fontis && xar_numerus(massae_fontis) == III);
    per (k = ZEPHYRUM; k < III; k++)
    {
        ArcaMassaNota* nota = (ArcaMassaNota*)xar_obtinere(
                                massae_fontis, k);
               chorda contentum;
                  b32 inventum = FALSUM;

        titulus = arca_titulus_massae(&orbis.anulus, nota->sigillum, p);
        CREDO_VERUM(_adest(&orbis, titulus));
        CREDO_VERUM(arca_situla_capere(&orbis.situla, titulus,
            ARCA_MASSA, &planum, &causa, p));
        contentum = volumen_massam_promere(v, nota->sigillum, p,
            &inventum);
        CREDO_VERUM(inventum && chorda_aequalis(planum, contentum));
    }
    titulus = _titulus_segmenti(v, I, (s64)XXV, (s64)III, p);
    CREDO_VERUM(_adest(&orbis, titulus));
    CREDO_CHORDA_TERMINATUR(titulus, _lit(
        "/00000001-0000000000000025-0000000000000003", p));

    CREDO_GRADUS("segmentum: caput, acta omnia, massae");
    CREDO_NECESSE(_segmentum(&orbis, titulus, &caput, &acta, &massae,
        &planum, p));
    CREDO_AEQUALIS_I32(caput.k, I);
    CREDO_VERUM(caput.ab == (s64)I && caput.ad == (s64)XXV);
    CREDO_VERUM(caput.massae_ab == ZEPHYRUM
        && caput.massae_ad == (s64)III);
    CREDO_VERUM(chorda_aequalis(caput.replica, volumen_replica(v)));
    CREDO_VERUM(chorda_aequalis(caput.incarnatio, volumen_replica(v)));
    fontis = arca_volumen_acta_post(v, ZEPHYRUM, M, VIII * MIB, p);
    CREDO_NECESSE(fontis && xar_numerus(fontis) == XXV);
    CREDO_NECESSE(xar_numerus(acta) == XXV);
    per (k = ZEPHYRUM; k < XXV; k++)
    {
        CREDO_VERUM(_acta_aequalia((VolumenActum*)xar_obtinere(acta, k),
            (VolumenActum*)xar_obtinere(fontis, k)));
    }
    CREDO_NECESSE(xar_numerus(massae) == III);
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_VERUM(chorda_aequalis(((ArcaMassaNota*)xar_obtinere(
            massae, k))->sigillum, ((ArcaMassaNota*)xar_obtinere(
            massae_fontis, k))->sigillum));
    }

    CREDO_GRADUS("imago ut volumen aperitur");
    sprintf(via_imaginis, "%s.imago.volumen", orbis.opus);
    CREDO_NECESSE(arca_situla_capere_in_filum(&orbis.situla,
        arca_titulus_imaginis(_lit(ARCA_ORBIS_ARCA, p),
        volumen_replica(v), volumen_replica(v), (s64)XXV, (s64)III, p),
        ARCA_IMAGO, via_imaginis, &causa, p));
    imago = volumen_aperire_aut_creare(p, via_imaginis);
    CREDO_NECESSE_NON_NIHIL(imago);
    CREDO_VERUM(volumen_seq_ultimum(imago) == (s64)XXV);
    CREDO_VERUM(chorda_aequalis(volumen_replica(imago),
        volumen_replica(v)));
    CREDO_AEQUALIS_S32(arca_volumen_massae_vacuae(imago), III);
    volumen_claudere(imago);
    (vacuum)filum_delere(via_imaginis);
    sprintf(via_imaginis, "%s.imago.volumen-wal", orbis.opus);
    (vacuum)filum_delere(via_imaginis);
    sprintf(via_imaginis, "%s.imago.volumen-shm", orbis.opus);
    (vacuum)filum_delere(via_imaginis);

    CREDO_GRADUS("memoria scripta; nihil in directorio operis");
    CREDO_NECESSE(arca_memoria_legere(memoria, &incarnatio, &notus, p));
    CREDO_VERUM(chorda_aequalis(incarnatio, volumen_replica(v)));
    CREDO_AEQUALIS_I32(notus.k, I);
    CREDO_VERUM(notus.m == (s64)XXV && notus.b == (s64)III);
    CREDO_FALSUM(filum_existit(via_imaginis));

    CREDO_GRADUS("nihil novi: nulla scriptio; enumeratio una et cauda"
        " rivi semel capta");
    {
        i32 scripturae  = orbis.scripturae;
        i32 lectiones   = orbis.lectiones;

        memset(&relatio, 0x55, magnitudo(relatio));
        CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
            &relatio, &causa, p));
        CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
        CREDO_AEQUALIS_I32(orbis.lectiones - lectiones, II);
        CREDO_FALSUM(relatio.imago);
        CREDO_AEQUALIS_I32(relatio.segmenta, ZEPHYRUM);
        CREDO_VERUM(relatio.acta == ZEPHYRUM);
        CREDO_AEQUALIS_I32(relatio.massae, ZEPHYRUM);
        CREDO_VERUM(relatio.octeti == ZEPHYRUM);
        CREDO_AEQUALIS_I32(relatio.finis.k, I);
        CREDO_VERUM(relatio.finis.m == (s64)XXV);
        CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, V);
    }
    (vacuum)filum_delere(memoria);
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== sine memoria ===== */
interior vacuum
_sectio_sine_memoria (
    CredoContextus* c)
{
              Piscina* p = c->piscina;
            ArcaOrbis  orbis;
              Volumen* v;
          ArcaRelatio  relatio;
    ArcaSegmentiCaput  caput;
         ArcaTerminus  notus;
            character  memoria[CCLVI];
               chorda  causa;
               chorda  planum;
               chorda  incarnatio;
               chorda  speratum;
                  Xar* acta;
                  Xar* massae;
                  i32  scripturae;
                  i32  k;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    _via_memoriae(&orbis, memoria);
    v = arca_orbis_volumen(p, XXV, III);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    scripturae = orbis.scripturae;

    CREDO_GRADUS("memoria deleta: nihil novum ponitur, memoria redit");
    CREDO_NECESSE(filum_delere(memoria));
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    CREDO_AEQUALIS_I32(relatio.finis.k, I);
    CREDO_NECESSE(arca_memoria_legere(memoria, &incarnatio, &notus, p));
    CREDO_AEQUALIS_I32(notus.k, I);
    CREDO_VERUM(notus.m == (s64)XXV && notus.b == (s64)III);

    CREDO_GRADUS("memoria mendax (retro, ultra, incarnatio alia)");
    notus.k = I;
    notus.m = (s64)XXIV;
    notus.b = (s64)III;
    CREDO_NECESSE(arca_memoria_scribere(memoria, volumen_replica(v),
        &notus));
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    CREDO_VERUM(relatio.finis.m == (s64)XXV);
    notus.k = IX;
    notus.m = (s64)XC;
    notus.b = (s64)III;
    CREDO_NECESSE(arca_memoria_scribere(memoria, volumen_replica(v),
        &notus));
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    CREDO_AEQUALIS_I32(relatio.finis.k, I);
    notus.k = I;
    notus.m = (s64)XXV;
    notus.b = (s64)III;
    CREDO_NECESSE(arca_memoria_scribere(memoria, _lit(
        "01N0000000000000000000000Z", p), &notus));
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    CREDO_NECESSE(arca_memoria_legere(memoria, &incarnatio, &notus, p));
    CREDO_VERUM(chorda_aequalis(incarnatio, volumen_replica(v)));
    CREDO_AEQUALIS_I32(notus.k, I);

    CREDO_GRADUS("sine via memoriae: idem");
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, NIHIL,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    CREDO_AEQUALIS_I32(relatio.finis.k, I);

    CREDO_GRADUS("acta nova: segmentum k + I, textus ut T1 dat");
    per (k = ZEPHYRUM; k < IV; k++)
    {
        CREDO_VERUM(volumen_actum_appendere(v, "nota.scripta", _lit(
            "{\"post\":\"\\u00e9 \\\"x\\\"\"}", p)) > ZEPHYRUM);
    }
    CREDO_NECESSE(filum_delere(memoria));
    memset(&relatio, 0x55, magnitudo(relatio));
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(orbis.scripturae - scripturae, I);
    CREDO_FALSUM(relatio.imago);
    CREDO_AEQUALIS_I32(relatio.segmenta, I);
    CREDO_VERUM(relatio.acta == (s64)IV);
    CREDO_AEQUALIS_I32(relatio.massae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.finis.k, II);
    CREDO_VERUM(relatio.finis.m == (s64)XXIX);
    CREDO_NECESSE(_segmentum(&orbis, _titulus_segmenti(v, II,
        (s64)XXIX, (s64)III, p), &caput, &acta, &massae, &planum, p));
    memset(&caput, ZEPHYRUM, magnitudo(caput));
    caput.replica     = volumen_replica(v);
    caput.incarnatio  = arca_volumen_incarnatio(v, p);
    caput.k           = II;
    caput.ab          = (s64)XXVI;
    caput.ad          = (s64)XXIX;
    caput.massae_ab   = (s64)III;
    caput.massae_ad   = (s64)III;
    speratum = arca_segmentum_scribere(&caput, arca_volumen_acta_post(v,
        (s64)XXV, M, VIII * MIB, p), xar_creare(p,
        (i32)magnitudo(ArcaMassaNota)), p);
    CREDO_CHORDA_NON_VACUA(speratum);
    CREDO_VERUM(chorda_aequalis(planum, speratum));
    CREDO_VERUM(relatio.octeti == (i64)speratum.mensura);

    CREDO_GRADUS("lacuna in situla: recusatur, k nominatur, nihil"
        " ponitur");
    CREDO_VERUM(volumen_actum_appendere(v, "nota.scripta", _lit("{}",
        p)) > ZEPHYRUM);
    _sim_removere(orbis.simulacrum, _titulus_segmenti(v, I, (s64)XXV,
        (s64)III, p));
    CREDO_NECESSE(filum_delere(memoria));
    scripturae = orbis.scripturae;
    CREDO_FALSUM(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("00000001", p));
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    CREDO_FALSUM(filum_existit(memoria));
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== limites ===== */
interior vacuum
_sectio_limites (
    CredoContextus* c)
{
              Piscina* p = c->piscina;
            ArcaOrbis  orbis;
              Volumen* v;
          ArcaRelatio  relatio;
    ArcaSegmentiCaput  caput;
            character  memoria[CCLVI];
               chorda  causa;
               chorda  planum;
                  Xar* acta;
                  Xar* massae;
                  i32  n = XXV * M;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    _via_memoriae(&orbis, memoria);
    v = arca_orbis_volumen(p, n, ZEPHYRUM);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(relatio.segmenta, III);
    CREDO_VERUM(relatio.acta == (s64)n);
    CREDO_AEQUALIS_I32(relatio.finis.k, III);
    CREDO_VERUM(relatio.finis.m == (s64)n);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, IV);
    CREDO_VERUM(_adest(&orbis, _titulus_segmenti(v, I, (s64)(X * M),
        ZEPHYRUM, p)));
    CREDO_VERUM(_adest(&orbis, _titulus_segmenti(v, II, (s64)(XX * M),
        ZEPHYRUM, p)));
    CREDO_NECESSE(_segmentum(&orbis, _titulus_segmenti(v, III, (s64)n,
        ZEPHYRUM, p), &caput, &acta, &massae, &planum, p));
    CREDO_VERUM(caput.ab == (s64)(XX * M + I) && caput.ad == (s64)n);
    CREDO_AEQUALIS_I32((i32)xar_numerus(acta), V * M);
    (vacuum)filum_delere(memoria);
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== massa sine acto ===== */
interior vacuum
_sectio_massa_sine_acto (
    CredoContextus* c)
{
              Piscina* p = c->piscina;
            ArcaOrbis  orbis;
              Volumen* v;
          ArcaRelatio  relatio;
    ArcaSegmentiCaput  caput;
            character  memoria[CCLVI];
            character  hex[SIGILLUM_HEX_MENSURA];
               chorda  causa;
               chorda  planum;
               chorda  titulus;
                  Xar* acta;
                  Xar* massae;
                  b32  iam;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    _via_memoriae(&orbis, memoria);
    v = arca_orbis_volumen(p, X, II);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));

    CREDO_GRADUS("massa nuda: segmentum sine actis (ad = ab - I)");
    CREDO_NECESSE(volumen_massam_condere(v, _lit("massa nuda sine acto",
        p), hex));
    memset(&relatio, 0x55, magnitudo(relatio));
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(relatio.segmenta, I);
    CREDO_VERUM(relatio.acta == ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.massae, I);
    CREDO_AEQUALIS_I32(relatio.finis.k, II);
    CREDO_VERUM(relatio.finis.m == (s64)X && relatio.finis.b
        == (s64)III);
    CREDO_NECESSE(_segmentum(&orbis, _titulus_segmenti(v, II, (s64)X,
        (s64)III, p), &caput, &acta, &massae, &planum, p));
    CREDO_VERUM(caput.ab == (s64)XI && caput.ad == (s64)X);
    CREDO_VERUM(caput.massae_ab == (s64)II && caput.massae_ad
        == (s64)III);
    CREDO_AEQUALIS_I32((i32)xar_numerus(acta), ZEPHYRUM);
    CREDO_NECESSE(xar_numerus(massae) == I);
    CREDO_CHORDA_AEQUALIS_LITERIS(((ArcaMassaNota*)xar_obtinere(massae,
        ZEPHYRUM))->sigillum, hex);
    titulus = arca_titulus_massae(&orbis.anulus, _lit(hex, p), p);
    CREDO_VERUM(arca_situla_capere(&orbis.situla, titulus, ARCA_MASSA,
        &planum, &causa, p));
    CREDO_CHORDA_AEQUALIS_LITERIS(planum, "massa nuda sine acto");

    CREDO_GRADUS("massa iam in situla: non iterum ponitur");
    CREDO_NECESSE(volumen_massam_condere(v, _lit("massa iam posita", p),
        hex));
    titulus = arca_titulus_massae(&orbis.anulus, _lit(hex, p), p);
    CREDO_NECESSE(arca_situla_ponere(&orbis.situla, ARCA_MASSA, titulus,
        _lit("massa iam posita", p), &iam, &causa, p));
    planum = chorda_transcribere(simulacrum_obiectum_corpus(
        orbis.simulacrum, titulus), p);
    memset(&relatio, 0x55, magnitudo(relatio));
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(relatio.massae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.massae_iam, I);
    CREDO_AEQUALIS_I32(relatio.segmenta, I);
    CREDO_VERUM(chorda_aequalis(simulacrum_obiectum_corpus(
        orbis.simulacrum, titulus), planum));
    CREDO_VERUM(_adest(&orbis, _titulus_segmenti(v, III, (s64)X,
        (s64)IV, p)));
    (vacuum)filum_delere(memoria);
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== ruina in quoque gradu (Review Focus 1) ===== */
nomen structura {
    chorda clavis;
    chorda etag;
} Vestigium;

interior Xar*
_vestigia (
    ArcaOrbis* o,
      Piscina* p)
{
    Xar* x = xar_creare(p, (i32)magnitudo(Vestigium));
    i32  k;

    per (k = ZEPHYRUM; k < o->simulacrum->numerus; k++)
    {
        Vestigium* vestigium = (Vestigium*)xar_addere(x);

        vestigium->clavis  = chorda_transcribere(
            o->simulacrum->obiecta[k].clavis, p);
        vestigium->etag    = chorda_transcribere(
            o->simulacrum->obiecta[k].etag, p);
    }
    redde x;
}

interior vacuum
_sectio_ruina (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  integer_orbis;
        Volumen* v;
    ArcaRelatio  relatio;
      character  memoria[CCLVI];
      character  magna[CCLVI];
      character  hex[SIGILLUM_HEX_MENSURA];
         chorda  causa;
            Xar* sperata;
            i32  scripturae_integrae;
            i32  modus;
            i32  conatus = ZEPHYRUM;

    /* fons: XXV acta, III massae parvae, I massa XVII MiB
     * (multipars) */
    v = arca_orbis_volumen(p, XXV, III);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_NECESSE(arca_orbis_creare(&integer_orbis, p));
    sprintf(magna, "%s.magna", integer_orbis.opus);
    CREDO_NECESSE(_filum_exempli(magna, XVII * MIB, III, hex));
    CREDO_NECESSE(volumen_massam_condere_ex_filo(v, magna, (i64)(XVII
        * MIB), hex));
    (vacuum)filum_delere(magna);

    CREDO_GRADUS("cursus integer: quid situla tenere debet");
    _via_memoriae(&integer_orbis, memoria);
    CREDO_NECESSE(arca_volumen_sigillare(&integer_orbis.situla, v,
        memoria, &relatio, &causa, p));
    (vacuum)filum_delere(memoria);
    sperata              = _vestigia(&integer_orbis, p);
    scripturae_integrae  = integer_orbis.scripturae;
    CREDO_AEQUALIS_I32((i32)xar_numerus(sperata), VI);
    /* imago I + massae III + multipars IV + segmentum I */
    CREDO_AEQUALIS_I32(scripturae_integrae, IX);
    arca_orbis_claudere(&integer_orbis);

    per (modus = ZEPHYRUM; modus < II; modus++)
    {
        i32 gradus;

        per (gradus = I; gradus <= scripturae_integrae; gradus++)
        {
              Piscina* pp = piscina_generare_dynamicum("arca_ruina",
                               MIB);
            ArcaOrbis  orbis;
            character  titulus[LXIV];
                  Xar* post_ruinam;
                  Xar* finalia;
                  i32  k;
                  i32  j;
                  i32  scripturae;

            sprintf(titulus, "ruina %s scriptionem %u", modus
                ? "post" : "ante", (insignatus integer)gradus);
            CREDO_GRADUS(titulus);
            CREDO_NECESSE(arca_orbis_creare(&orbis, pp));
            _via_memoriae(&orbis, memoria);
            orbis.ruina_ad    = gradus;
            orbis.ruina_post  = modus == I;
            CREDO_FALSUM(arca_volumen_sigillare(&orbis.situla, v,
                memoria, &relatio, &causa, pp));
            CREDO_VERUM(orbis.mortuus);
            CREDO_CHORDA_NON_VACUA(causa);
            post_ruinam = _vestigia(&orbis, pp);
            arca_orbis_resurgere(&orbis);
            CREDO_VERUM(arca_volumen_sigillare(&orbis.situla, v,
                memoria, &relatio, &causa, pp));
            CREDO_AEQUALIS_I32(relatio.finis.k, I);
            CREDO_VERUM(relatio.finis.m == (s64)XXV);
            CREDO_VERUM(relatio.finis.b == (s64)IV);
            /* eadem nomina ac cursus integer */
            finalia = _vestigia(&orbis, pp);
            CREDO_AEQUALIS_I32((i32)xar_numerus(finalia),
                (i32)xar_numerus(sperata));
            per (k = ZEPHYRUM; k < (i32)xar_numerus(finalia)
                && k < (i32)xar_numerus(sperata); k++)
            {
                CREDO_VERUM(chorda_aequalis(((Vestigium*)xar_obtinere(
                    finalia, k))->clavis, ((Vestigium*)xar_obtinere(
                    sperata, k))->clavis));
            }
            /* nullum obiectum post ruinam exstans mutatum est */
            per (k = ZEPHYRUM; k < (i32)xar_numerus(post_ruinam); k++)
            {
                Vestigium* vetus = (Vestigium*)xar_obtinere(post_ruinam,
                                      k);
                      b32 inventum = FALSUM;

                per (j = ZEPHYRUM; j < (i32)xar_numerus(finalia); j++)
                {
                    Vestigium* novum = (Vestigium*)xar_obtinere(finalia,
                                          j);

                    si (chorda_aequalis(vetus->clavis, novum->clavis))
                    {
                        inventum = chorda_aequalis(vetus->etag,
                            novum->etag);
                    }
                }
                CREDO_VERUM(inventum);
            }
            /* rivus sine lacuna, et cursus tertius nihil scribit */
            CREDO_NON_NIHIL(arca_situla_segmenta(&orbis.situla,
                volumen_replica(v), arca_volumen_incarnatio(v, pp),
                &causa, pp));
            scripturae = orbis.scripturae;
            CREDO_VERUM(arca_volumen_sigillare(&orbis.situla, v,
                memoria, &relatio, &causa, pp));
            CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
            CREDO_AEQUALIS_S32((s32)relatio.segmenta, ZEPHYRUM);
            (vacuum)filum_delere(memoria);
            arca_orbis_claudere(&orbis);
            piscina_destruere(pp);
            conatus++;
        }
    }
    CREDO_AEQUALIS_I32(conatus, XVIII);
    volumen_claudere(v);
}

/* ===== scriptor vivus (Review Focus 2) ===== */
nomen structura {
    Volumen* volumen;
    Piscina* piscina;
        b32  bene;
} Scriptor;

interior vacuum
_scriptor_vivus (
    vacuum* datum)
{
     Scriptor* s = (Scriptor*)datum;
    character  hex[SIGILLUM_HEX_MENSURA];

    s->bene = volumen_actum_appendere(s->volumen, "nota.scripta", _lit(
        "{\"vivus\":\"1\"}", s->piscina)) > ZEPHYRUM
        && volumen_actum_appendere(s->volumen, "nota.scripta", _lit(
            "{\"vivus\":\"2\"}", s->piscina)) > ZEPHYRUM
        && volumen_massam_condere(s->volumen, _lit(
            "massa scriptoris vivi", s->piscina), hex);
}

interior vacuum
_sectio_scriptor_vivus (
    CredoContextus* c)
{
              Piscina* p = c->piscina;
          ArcaRelatio  relatio;
    ArcaSegmentiCaput  caput;
            character  memoria[CCLVI];
               chorda  causa;
               chorda  planum;
                  Xar* acta;
                  Xar* massae;
                  i32  ad;

    /* uncus ante scriptionem I (imago), II (massa prima), V
     * (segmentum) */
    per (ad = I; ad <= V; ad += (ad == II ? III : I))
    {
        ArcaOrbis  orbis;
         Scriptor  scriptor;
          Volumen* v;
        character  titulus[XLVIII];
              b32  ante_lectionem = ad == I;

        sprintf(titulus, "uncus ante scriptionem %u",
            (insignatus integer)ad);
        CREDO_GRADUS(titulus);
        CREDO_NECESSE(arca_orbis_creare(&orbis, p));
        _via_memoriae(&orbis, memoria);
        v = arca_orbis_volumen(p, XXV, III);
        CREDO_NECESSE_NON_NIHIL(v);
        scriptor.volumen  = v;
        scriptor.piscina  = p;
        scriptor.bene     = FALSUM;
        orbis.uncus       = _scriptor_vivus;
        orbis.unci_datum  = &scriptor;
        orbis.uncus_ad    = ad;
        CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
            &relatio, &causa, p));
        CREDO_VERUM(scriptor.bene);
        CREDO_VERUM(relatio.acta == (s64)XXVII);
        CREDO_AEQUALIS_I32(relatio.massae, IV);
        CREDO_VERUM(relatio.finis.m == (s64)XXVII);
        CREDO_VERUM(relatio.finis.b == (s64)IV);
        /* imago statum ANTE uncum tenet (plagula imaginis ante
         * positionem scripta est) */
        CREDO_VERUM(_adest(&orbis, arca_titulus_imaginis(_lit(
            ARCA_ORBIS_ARCA, p), volumen_replica(v), volumen_replica(v),
            (s64)XXV, (s64)III, p)));
        si (ante_lectionem)
        {
            /* acta post imaginem lecta: segmentum unum cum omnibus */
            CREDO_AEQUALIS_I32(relatio.segmenta, I);
            CREDO_VERUM(_adest(&orbis, _titulus_segmenti(v, I,
                (s64)XXVII, (s64)IV, p)));
        }
        alioquin
        {
            /* acta ante uncum lecta: nova in segmento PROXIMO, et in
             * nullo alio */
            CREDO_AEQUALIS_I32(relatio.segmenta, II);
            CREDO_NECESSE(_segmentum(&orbis, _titulus_segmenti(v, I,
                (s64)XXV, (s64)III, p), &caput, &acta, &massae, &planum,
                p));
            CREDO_AEQUALIS_I32((i32)xar_numerus(acta), XXV);
            CREDO_AEQUALIS_I32((i32)xar_numerus(massae), III);
            CREDO_NECESSE(_segmentum(&orbis, _titulus_segmenti(v, II,
                (s64)XXVII, (s64)IV, p), &caput, &acta, &massae,
                &planum, p));
            CREDO_VERUM(caput.ab == (s64)XXVI && caput.ad
                == (s64)XXVII);
            CREDO_VERUM(caput.massae_ab == (s64)III && caput.massae_ad
                == (s64)IV);
            CREDO_AEQUALIS_I32((i32)xar_numerus(acta), II);
            CREDO_AEQUALIS_I32((i32)xar_numerus(massae), I);
            CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, VII);
        }
        (vacuum)filum_delere(memoria);
        volumen_claudere(v);
        arca_orbis_claudere(&orbis);
    }
}

/* ===== memoria finita ===== */
interior vacuum
_sectio_memoria_finita (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
        Piscina* cursus = piscina_generare_dynamicum("arca_cursus",
                             LXIV * MXXIV);
      ArcaOrbis  orbis;
        Volumen* v;
    ArcaRelatio  relatio;
      character  memoria[CCLVI];
      character  magna[CCLVI];
      character  hex[SIGILLUM_HEX_MENSURA];
         chorda  causa;
         chorda  titulus;
            i32  n = XL * MIB + VII;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    _via_memoriae(&orbis, memoria);
    v = arca_orbis_volumen(p, V, I);
    CREDO_NECESSE_NON_NIHIL(v);
    sprintf(magna, "%s.magna", orbis.opus);
    CREDO_NECESSE(_filum_exempli(magna, n, V, hex));
    CREDO_NECESSE(volumen_massam_condere_ex_filo(v, magna, (i64)n,
        hex));
    (vacuum)filum_delere(magna);
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, cursus));
    CREDO_AEQUALIS_I32(relatio.massae, II);
    CREDO_VERUM(relatio.octeti > (i64)n);
    titulus = arca_titulus_massae(&orbis.anulus, _lit(hex, p), p);
    CREDO_AEQUALIS_I32((i32)simulacrum_obiectum_corpus(orbis.simulacrum,
        titulus).mensura, ARCA_CAPUT_MENSURA + n + XLI * ARCA_SIGNUM);
    /* pars una horrei in memoria; piscina vocantis fere intacta */
    CREDO_MINOR_AUT_AEQUALIS_I32(simulacrum_corpus_maximum(
        orbis.simulacrum), (i32)HORREUM_PARS_ORDINARIA);
    CREDO_VERUM(piscina_summa_apex_usus(cursus) < (memoriae_index)MIB);
    /* imago massam magnam NON continet */
    CREDO_VERUM(simulacrum_obiectum_corpus(orbis.simulacrum,
        arca_titulus_imaginis(_lit(ARCA_ORBIS_ARCA, p),
        volumen_replica(v), volumen_replica(v), (s64)V, (s64)II,
        p)).mensura > ZEPHYRUM);
    CREDO_VERUM(simulacrum_obiectum_corpus(orbis.simulacrum,
        arca_titulus_imaginis(_lit(ARCA_ORBIS_ARCA, p),
        volumen_replica(v), volumen_replica(v), (s64)V, (s64)II,
        p)).mensura < II * MIB);
    (vacuum)filum_delere(memoria);
    piscina_destruere(cursus);
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== volumen solum lectum ===== */
interior vacuum
_sectio_solum_lectum (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
        Volumen* v;
    ArcaRelatio  relatio;
      character  memoria[CCLVI];
      character  comes[DXII];
      character  ante[SIGILLUM_HEX_MENSURA];
      character  post[SIGILLUM_HEX_MENSURA];
      character  comes_ante[SIGILLUM_HEX_MENSURA];
      character  comes_post[SIGILLUM_HEX_MENSURA];
         chorda  causa;
         chorda  incarnatio;
            b32  inventum = VERUM;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    _via_memoriae(&orbis, memoria);
    v = arca_orbis_volumen(p, XXV, III);
    CREDO_NECESSE_NON_NIHIL(v);
    sprintf(comes, "%s-wal", volumen_via(v));
    _sigillum_fili(volumen_via(v), ante);
    _sigillum_fili(comes, comes_ante);
    CREDO_VERUM(ante[ZEPHYRUM] != '\0');
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_NECESSE(arca_volumen_imaginem_sigillare(&orbis.situla, v,
        &relatio, &causa, p));
    _sigillum_fili(volumen_via(v), post);
    _sigillum_fili(comes, comes_post);
    CREDO_LITERAE_AEQUALES(post, ante);
    CREDO_LITERAE_AEQUALES(comes_post, comes_ante);
    /* nec incarnatio notata est */
    incarnatio = volumen_praesens_legere(v,
        _lit(ARCA_CLAVIS_INCARNATIONIS, p),
        p, &inventum);
    CREDO_FALSUM(inventum);
    (vacuum)incarnatio;
    CREDO_VERUM(volumen_seq_ultimum(v) == (s64)XXV);
    CREDO_FALSUM(volumen_in_transactione(v));
    (vacuum)filum_delere(memoria);
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== imago iterata; incarnatio nova; recusationes ===== */
interior vacuum
_sectio_imago_et_incarnatio (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
        Volumen* v;
    ArcaRelatio  relatio;
      character  memoria[CCLVI];
         chorda  causa;
         chorda  vetus;
         chorda  nova;
            Xar* imagines;
            i32  scripturae;
            i32  obiecta;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    _via_memoriae(&orbis, memoria);
    v = arca_orbis_volumen(p, XXV, III);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));

    CREDO_GRADUS("imago in eodem statu: iam adest, nihil mutatur");
    memset(&relatio, ZEPHYRUM, magnitudo(relatio));
    obiecta = orbis.simulacrum->numerus;
    CREDO_VERUM(arca_volumen_imaginem_sigillare(&orbis.situla, v,
        &relatio, &causa, p));
    CREDO_FALSUM(relatio.imago);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, obiecta);

    CREDO_GRADUS("imago post acta nova: obiectum alterum");
    CREDO_VERUM(volumen_actum_appendere(v, "nota.scripta", _lit("{}",
        p)) > ZEPHYRUM);
    CREDO_VERUM(arca_volumen_imaginem_sigillare(&orbis.situla, v,
        &relatio, &causa, p));
    CREDO_VERUM(relatio.imago);
    CREDO_VERUM(relatio.octeti > ZEPHYRUM);
    imagines = arca_situla_imagines(&orbis.situla, volumen_replica(v),
        volumen_replica(v), &causa, p);
    CREDO_NECESSE(imagines && xar_numerus(imagines) == II);
    CREDO_VERUM(((ArcaInscriptio*)xar_obtinere(imagines, I))->terminus.m
        == (s64)XXVI);
    /* sigillatio ordinaria imaginem non iterat */
    obiecta = orbis.simulacrum->numerus;
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_FALSUM(relatio.imago);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, obiecta + I);

    CREDO_GRADUS("incarnatio nova: rivus suus ab acto I, imago sua,"
        " massae non iterum");
    vetus = arca_volumen_incarnatio(v, p);
    CREDO_NECESSE(arca_volumen_incarnationem_novare(v));
    nova = arca_volumen_incarnatio(v, p);
    CREDO_FALSUM(chorda_aequalis(vetus, nova));
    obiecta     = orbis.simulacrum->numerus;
    scripturae  = orbis.scripturae;
    memset(&relatio, 0x55, magnitudo(relatio));
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_VERUM(relatio.imago);
    CREDO_AEQUALIS_I32(relatio.segmenta, I);
    CREDO_VERUM(relatio.acta == volumen_seq_ultimum(v));
    CREDO_AEQUALIS_I32(relatio.massae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.massae_iam, III);
    /* scripturae II solae: imago et segmentum; massae per HEAD */
    CREDO_AEQUALIS_I32(orbis.scripturae - scripturae, II);
    CREDO_AEQUALIS_I32(relatio.finis.k, I);
    CREDO_AEQUALIS_I32(orbis.simulacrum->numerus, obiecta + II);
    CREDO_VERUM(_adest(&orbis, _titulus_segmenti(v, I,
        volumen_seq_ultimum(v), (s64)III, p)));
    CREDO_CHORDA_CONTINET(_titulus_segmenti(v, I, (s64)I, (s64)I, p),
        nova);

    CREDO_GRADUS("incarnatio tertia cum imagine iam posita: imago non"
        " iteratur");
    CREDO_NECESSE(arca_volumen_incarnationem_novare(v));
    nova = arca_volumen_incarnatio(v, p);
    memset(&relatio, ZEPHYRUM, magnitudo(relatio));
    CREDO_NECESSE(arca_volumen_imaginem_sigillare(&orbis.situla, v,
        &relatio, &causa, p));
    CREDO_VERUM(relatio.imago);
    scripturae = orbis.scripturae;
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_FALSUM(relatio.imago);
    CREDO_AEQUALIS_I32(relatio.segmenta, I);
    CREDO_AEQUALIS_I32(orbis.scripturae - scripturae, I);

    CREDO_GRADUS("memoria scribi nequit: FALSUM, segmentum in situla");
    CREDO_VERUM(volumen_actum_appendere(v, "nota.scripta", _lit("{}",
        p)) > ZEPHYRUM);
    CREDO_FALSUM(arca_volumen_sigillare(&orbis.situla, v,
        "/tmp/arca_directorium_quod_non_est/memoria", &relatio, &causa,
        p));
    CREDO_CHORDA_CONTINET(causa, _lit("memoria", p));
    CREDO_AEQUALIS_I32(relatio.segmenta, I);
    CREDO_AEQUALIS_I32(relatio.finis.k, II);
    CREDO_VERUM(_adest(&orbis, _titulus_segmenti(v, II,
        volumen_seq_ultimum(v), (s64)III, p)));
    /* cursus proximus cum via bona: nihil novum, memoria scripta */
    scripturae = orbis.scripturae;
    CREDO_NECESSE(filum_delere(memoria));
    CREDO_VERUM(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    CREDO_VERUM(filum_existit(memoria));

    CREDO_GRADUS("volumen retro iit: situla superat, recusatur");
    {
          Volumen* retro;
        character  via_retro[CCLVI];

        sprintf(via_retro, "%s.retro.volumen", orbis.opus);
        retro = arca_volumen_condere(p, via_retro, volumen_replica(v));
        CREDO_NECESSE_NON_NIHIL(retro);
        /* eadem incarnatio ac fontis, acta nulla */
        CREDO_NECESSE(volumen_praesens_ponere(retro, _lit(
            ARCA_CLAVIS_INCARNATIONIS, p), nova));
        scripturae = orbis.scripturae;
        CREDO_FALSUM(arca_volumen_sigillare(&orbis.situla, retro, NIHIL,
            &relatio, &causa, p));
        CREDO_CHORDA_CONTINET(causa, _lit("retro", p));
        CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
        volumen_claudere(retro);
        (vacuum)filum_delere(via_retro);
        sprintf(via_retro, "%s.retro.volumen-wal", orbis.opus);
        (vacuum)filum_delere(via_retro);
        sprintf(via_retro, "%s.retro.volumen-shm", orbis.opus);
        (vacuum)filum_delere(via_retro);
    }

    CREDO_GRADUS("recusationes: nihil scribitur");
    scripturae = orbis.scripturae;
    CREDO_FALSUM(arca_volumen_sigillare(&orbis.situla, NIHIL, memoria,
        &relatio, &causa, p));
    CREDO_FALSUM(arca_volumen_sigillare(NIHIL, v, memoria, &relatio,
        &causa, p));
    CREDO_FALSUM(arca_volumen_imaginem_sigillare(&orbis.situla, NIHIL,
        &relatio, &causa, p));
    orbis.situla.anulus = NIHIL;
    CREDO_VERUM(volumen_actum_appendere(v, "nota.scripta", _lit("{}",
        p)) > ZEPHYRUM);
    CREDO_FALSUM(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_CHORDA_NON_VACUA(causa);
    CREDO_FALSUM(arca_volumen_imaginem_sigillare(&orbis.situla, v,
        &relatio, &causa, p));
    orbis.situla.anulus = &orbis.anulus;
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    /* relatio NIHIL licet */
    CREDO_VERUM(arca_volumen_sigillare(&orbis.situla, v, memoria, NIHIL,
        &causa, p));
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae + I);
    (vacuum)filum_delere(memoria);
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}


/* ==================================================
 * RESTITUTIO (T7)
 * ================================================== */

#define REPLICA_ALIENA "01M7K0QRG4AW6EX0XFECK5RV7N"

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
        valor = scrinium_columna_numerus(e, ZEPHYRUM);
    }
    scrinium_finire(e);
    redde valor;
}

interior vacuum
_volumen_delere (
    constans character* via)
{
    character comes[DXII];

    (vacuum)filum_delere(via);
    sprintf(comes, "%s-wal", via);
    (vacuum)filum_delere(comes);
    sprintf(comes, "%s-shm", via);
    (vacuum)filum_delere(comes);
}

/* nec meta nec ".restituens" nec comites eorum */
interior b32
_nihil_relictum (
    constans character* via)
{
    character alia[DXII];

    si (filum_existit(via))
    {
        redde FALSUM;
    }
    sprintf(alia, "%s-wal", via);
    si (filum_existit(alia))
    {
        redde FALSUM;
    }
    sprintf(alia, "%s.restituens", via);
    si (filum_existit(alia))
    {
        redde FALSUM;
    }
    sprintf(alia, "%s.restituens-wal", via);
    si (filum_existit(alia))
    {
        redde FALSUM;
    }
    sprintf(alia, "%s.restituens-shm", via);
    redde !filum_existit(alia);
}

interior b32
_acta_tota_aequalia (
    constans VolumenActum* a,
    constans VolumenActum* b)
{
    redde _acta_aequalia(a, b) && a->basis.hora == b->basis.hora
        && chorda_aequalis(a->basis.machina, b->basis.machina)
        && chorda_aequalis(a->basis.replica, b->basis.replica);
}

/* fons et meta aequalia usque ad actum 'ad' fontis (0 = omnia):
 * acta omni columna, manifestum, tabula plagularum, columnae NULL,
 * massae ordine cum contentis, replica */
interior vacuum
_volumina_aequalia (
    CredoContextus* c,
           Volumen* fons,
           Volumen* meta,
               s64  ad,
           Piscina* p)
{
    Xar* acta_fontis   = volumen_acta_legere(fons, ZEPHYRUM, p);
    Xar* acta_metae    = volumen_acta_legere(meta, ZEPHYRUM, p);
    Xar* plica_fontis  = volumen_plicam_ad(fons, ad, p);
    Xar* plica_metae   = volumen_plicam_ad(meta, ZEPHYRUM, p);
    Xar* massae_fontis;
    Xar* massae_metae;
    s64  ultima;
    i32  n;
    i32  k;
    i32  discrepantia = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE(acta_fontis && acta_metae && plica_fontis
        && plica_metae);
    n = ad > ZEPHYRUM ? (i32)ad : (i32)xar_numerus(acta_fontis);
    CREDO_AEQUALIS_I32((i32)xar_numerus(acta_metae), n);
    per (k = ZEPHYRUM; k < n && k < (i32)xar_numerus(acta_metae); k++)
    {
        si (!_acta_tota_aequalia((VolumenActum*)xar_obtinere(
                acta_fontis, k), (VolumenActum*)xar_obtinere(acta_metae,
                k)))
        {
            discrepantia++;
        }
    }
    CREDO_AEQUALIS_I32(discrepantia, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)xar_numerus(plica_metae),
        (i32)xar_numerus(plica_fontis));
    discrepantia = ZEPHYRUM;
    per (k = ZEPHYRUM; k < (i32)xar_numerus(plica_fontis)
        && k < (i32)xar_numerus(plica_metae); k++)
    {
        VolumenPlagula* a = (VolumenPlagula*)xar_obtinere(plica_fontis,
                                k);
        VolumenPlagula* b = (VolumenPlagula*)xar_obtinere(plica_metae,
                                k);

        si (   !chorda_aequalis(a->via, b->via)
            || !chorda_aequalis(a->sigillum_hex, b->sigillum_hex)
            || !chorda_aequalis(a->origo, b->origo))
        {
            discrepantia++;
        }
    }
    CREDO_AEQUALIS_I32(discrepantia, ZEPHYRUM);
    CREDO_VERUM(_numerus(meta, "SELECT COUNT(*) FROM plagulae")
        == (s64)xar_numerus(plica_fontis));
    CREDO_VERUM(chorda_aequalis(volumen_replica(meta),
        volumen_replica(fons)));
    si (ad <= ZEPHYRUM)
    {
        CREDO_VERUM(_numerus(meta, "SELECT COUNT(*) FROM acta WHERE"
            " seq_originis IS NULL")
            == _numerus(fons, "SELECT COUNT(*) FROM acta WHERE"
            " seq_originis IS NULL"));
        CREDO_VERUM(_numerus(meta, "SELECT COUNT(*) FROM acta WHERE"
            " basis_hora IS NULL")
            == _numerus(fons, "SELECT COUNT(*) FROM acta WHERE"
            " basis_hora IS NULL"));
        CREDO_VERUM(_numerus(meta, "SELECT COUNT(*) FROM acta WHERE"
            " basis_replica IS NULL")
            == _numerus(fons, "SELECT COUNT(*) FROM acta WHERE"
            " basis_replica IS NULL"));
    }
    /* massae: ordo, sigilla, mensurae, contenta */
    massae_metae   = arca_volumen_massae_post(meta, ZEPHYRUM, M,
        &ultima,
        p);
    massae_fontis  = arca_volumen_massae_post(fons, ZEPHYRUM,
        massae_metae ? (i32)xar_numerus(massae_metae) : I, &ultima, p);
    CREDO_NECESSE(massae_fontis && massae_metae);
    CREDO_AEQUALIS_I32((i32)xar_numerus(massae_metae),
        (i32)xar_numerus(massae_fontis));
    CREDO_VERUM(xar_numerus(massae_metae) > ZEPHYRUM);
    si (ad <= ZEPHYRUM)
    {
        CREDO_VERUM(_numerus(meta, "SELECT COUNT(*) FROM massae")
            == _numerus(fons, "SELECT COUNT(*) FROM massae"));
    }
    discrepantia = ZEPHYRUM;
    per (k = ZEPHYRUM; k < (i32)xar_numerus(massae_fontis)
        && k < (i32)xar_numerus(massae_metae); k++)
    {
        ArcaMassaNota* a = (ArcaMassaNota*)xar_obtinere(massae_fontis,
                              k);
        ArcaMassaNota* b = (ArcaMassaNota*)xar_obtinere(massae_metae,
                              k);
                  b32 inventum_a = FALSUM;
                  b32 inventum_b = FALSUM;

        si (   !chorda_aequalis(a->sigillum, b->sigillum)
            || a->mensura != b->mensura
            || !chorda_aequalis(volumen_massam_promere(fons,
                   a->sigillum, p, &inventum_a), volumen_massam_promere(
                   meta, b->sigillum, p, &inventum_b))
            || !inventum_a || !inventum_b)
        {
            discrepantia++;
        }
    }
    CREDO_AEQUALIS_I32(discrepantia, ZEPHYRUM);
    CREDO_AEQUALIS_S32(arca_volumen_massae_vacuae(meta), ZEPHYRUM);
}

/* MUNDUS RESTITUTIONIS: volumen cum actis propriis (uno cum basi) et
 * alieno importato, plagulis conditis, superscriptis, remotis, massa
 * nuda, massa chordae vacuae, tabula applicationis; sigillatum TER
 * cum imagine media quae finem rivi tunc superabat:
 *   cursus I   imago (M1) + segmentum 1
 *   cursus II  segmentum 2
 *   imago media (ultra finem rivi; tabula applicationis III ordines)
 *   cursus III segmentum 3 (imaginem mediam transit)
 * Post imaginem mediam ordo IV tabulae applicationis additur. */
interior Volumen*
_mundus (
    ArcaOrbis* o,
      Piscina* p)
{
             Volumen* v = arca_orbis_volumen(p, XXV, III);
    VolumenIdentitas  prima;
        VolumenActum  alienum;
         ArcaRelatio  relatio;
              chorda  causa;
           character  hex[SIGILLUM_HEX_MENSURA];
           character  datum[CCLVI];
                 i32  k;
                 b32  bene;

    si (!v)
    {
        redde NIHIL;
    }
    bene = scrinium_exsequi(volumen_scrinium(v),
            "CREATE TABLE rationes (id INTEGER PRIMARY KEY, titulus"
            " TEXT NOT NULL)")
        && scrinium_exsequi(volumen_scrinium(v),
            "CREATE INDEX rationes_titulus ON rationes (titulus)")
        && scrinium_exsequi(volumen_scrinium(v),
            "INSERT INTO rationes (titulus) VALUES ('prima'),"
            " ('secunda')")
        && volumen_actum_identitas(v, XX, p, &prima)
        && volumen_actum_super_appendere(v, "nota.scripta", _lit(
            "{\"super\":\"1\"}", p), prima) > ZEPHYRUM
        && volumen_massam_condere(v, _lit("pictura aliena", p), hex);
    si (bene)
    {
        sprintf(datum,
            "{\"via\":\"communia/b.png\",\"sigillum\":\"%s\","
            "\"origo\":\"genita\"}", hex);
        memset(&alienum, ZEPHYRUM, magnitudo(alienum));
        alienum.momentum = _lit("2026-11-30T09:00:00.000Z",
            p);
        alienum.genus              = _lit("plagula-condita", p);
        alienum.datum              = _lit(datum, p);
        alienum.identitas.hora     = prima.hora + II;
        alienum.identitas.machina  = _lit("machina-aliena", p);
        alienum.identitas.replica  = _lit(REPLICA_ALIENA, p);
        alienum.basis              = prima;
        alienum.seq_originis       = (s64)LXXVIII;
        bene = volumen_actum_importare(v, &alienum)
            == VOLUMEN_IMPORTATUM;
    }
    /* cursus I */
    bene = bene
        && arca_volumen_sigillare(&o->situla, v, NIHIL, &relatio,
        &causa, p) && relatio.imago && relatio.segmenta == I;
    /* cursus II: superscriptio, remotio, plagula nova, massa vacua */
    bene = bene
        && volumen_plagulam_condere(v, _lit("massae/0.txt", p), _lit(
            "contentum superscriptum", p), "genita")
        && volumen_plagulam_removere(v, _lit("massae/1.txt", p))
        && volumen_plagulam_condere(v, _lit("novae/vacua.txt", p),
            chorda_ex_buffer(NIHIL, ZEPHYRUM), "genita");
    per (k = ZEPHYRUM; bene && k < V; k++)
    {
        bene = volumen_actum_appendere(v, "nota.scripta", _lit(
            "{\"cursus\":\"2\"}", p)) > ZEPHYRUM;
    }
    bene = bene
        && arca_volumen_sigillare(&o->situla, v, NIHIL, &relatio,
        &causa, p) && relatio.segmenta == I && !relatio.imago;
    /* imago media: III acta ultra finem rivi */
    per (k = ZEPHYRUM; bene && k < III; k++)
    {
        bene = volumen_actum_appendere(v, "nota.scripta", _lit(
            "{\"ante\":\"imaginem\"}", p)) > ZEPHYRUM;
    }
    bene = bene
        && scrinium_exsequi(volumen_scrinium(v),
            "INSERT INTO rationes (titulus) VALUES ('tertia')")
        && arca_volumen_imaginem_sigillare(&o->situla, v, &relatio,
            &causa, p)
        && scrinium_exsequi(volumen_scrinium(v),
            "INSERT INTO rationes (titulus) VALUES ('quarta')")
        && volumen_massam_condere(v, _lit("massa nuda post imaginem",
            p), hex)
        && volumen_plagulam_condere(v, _lit("novae/ultima.txt", p),
            _lit("contentum ultimum", p), "genita");
    per (k = ZEPHYRUM; bene && k < IV; k++)
    {
        bene = volumen_actum_appendere(v, "nota.scripta", _lit(
            "{\"cursus\":\"3\"}", p)) > ZEPHYRUM;
    }
    /* cursus III */
    bene = bene
        && arca_volumen_sigillare(&o->situla, v, NIHIL, &relatio,
        &causa, p) && relatio.segmenta == I && relatio.finis.k == III;
    si (!bene)
    {
        volumen_claudere(v);
        redde NIHIL;
    }
    redde v;
}

/* situlam in orbem alterum copiare, praeter claves quae 'sine'
 * continent (NIHIL = omnia) */
interior vacuum
_situlam_copiare (
             ArcaOrbis* fons,
             ArcaOrbis* meta,
    constans character* sine,
               Piscina* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < fons->simulacrum->numerus; k++)
    {
        SimulacrumObiectum* o = &fons->simulacrum->obiecta[k];

        si (sine && chorda_continet(o->clavis, _lit(sine, p)))
        {
            perge;
        }
        simulacrum_obiectum_ponere(meta->simulacrum, o->clavis,
            o->corpus);
    }
}

/* ===== restitutio tota; sine imagine; bis ===== */
interior vacuum
_sectio_restitutio_tota (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
      ArcaOrbis  nudus;
        Volumen* v;
        Volumen* meta;
        Volumen* altera;
    ArcaRelatio  relatio;
    FilumStatus  status;
      character  via[CCLVI];
      character  via_altera[CCLVI];
         chorda  causa;
         chorda  vacua;
         chorda  incarnatio;
         chorda  incarnatio_altera;
            Xar* segmenta;
            i32  scripturae;
            s64  finis_m;

    _vacuare_chordam(&vacua);
    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    CREDO_NECESSE(arca_orbis_creare(&nudus, p));
    v = _mundus(&orbis, p);
    CREDO_NECESSE_NON_NIHIL(v);
    sprintf(via, "%s.restitutum.volumen", orbis.opus);
    sprintf(via_altera, "%s.alterum.volumen", orbis.opus);
    segmenta = arca_situla_segmenta(&orbis.situla, volumen_replica(v),
        volumen_replica(v), &causa, p);
    CREDO_NECESSE(segmenta && xar_numerus(segmenta) == III);
    finis_m = volumen_seq_ultimum(v);

    CREDO_GRADUS("restitutio ex imagine media et segmento III");
    scripturae = orbis.scripturae;
    memset(&relatio, 0x55, magnitudo(relatio));
    CREDO_NECESSE(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), vacua, via, &relatio, &causa, p));
    /* situla numquam scribitur */
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    CREDO_VERUM(relatio.imago);
    CREDO_AEQUALIS_I32(relatio.segmenta, I);
    CREDO_VERUM(relatio.acta > ZEPHYRUM && relatio.acta < finis_m);
    CREDO_VERUM(relatio.massae > ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.finis.k, III);
    CREDO_VERUM(relatio.finis.m == finis_m);
    CREDO_NECESSE(filum_status(via, &status));
    CREDO_AEQUALIS_I32((i32)status.modus, 0600);
    sprintf(via_altera, "%s.restituens", via);
    CREDO_FALSUM(filum_existit(via_altera));
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);
    meta = volumen_aperire(p, via);
    CREDO_NECESSE_NON_NIHIL(meta);
    _volumina_aequalia(c, v, meta, ZEPHYRUM, p);
    /* apertio nullum actum addidit */
    CREDO_VERUM(volumen_seq_ultimum(meta) == finis_m);
    /* replica eadem, incarnatio nova et valida */
    incarnatio = arca_volumen_incarnatio(meta, p);
    CREDO_FALSUM(chorda_aequalis(incarnatio, volumen_replica(v)));
    CREDO_AEQUALIS_I32((i32)incarnatio.mensura, XXVI);
    /* tabula applicationis ut in imagine media: III ordines, index */
    CREDO_VERUM(_numerus(meta, "SELECT COUNT(*) FROM rationes")
        == (s64)III);
    CREDO_VERUM(_numerus(meta, "SELECT COUNT(*) FROM sqlite_master"
        " WHERE name = 'rationes_titulus'") == (s64)I);
    /* actum novum numerum proximum accipit */
    CREDO_VERUM(volumen_actum_appendere(meta, "nota.scripta", _lit(
        "{}", p)) == finis_m + I);

    CREDO_GRADUS("sine imagine: segmenta sola");
    _situlam_copiare(&orbis, &nudus, "/imagines/", p);
    sprintf(via_altera, "%s.alterum.volumen", orbis.opus);
    memset(&relatio, 0x55, magnitudo(relatio));
    CREDO_NECESSE(arca_volumen_restituere(&nudus.situla,
        volumen_replica(v), vacua, via_altera, &relatio, &causa, p));
    CREDO_FALSUM(relatio.imago);
    CREDO_AEQUALIS_I32(relatio.segmenta, III);
    CREDO_VERUM(relatio.acta == finis_m);
    CREDO_NECESSE(filum_status(via_altera, &status));
    CREDO_AEQUALIS_I32((i32)status.modus, 0600);
    altera = volumen_aperire(p, via_altera);
    CREDO_NECESSE_NON_NIHIL(altera);
    _volumina_aequalia(c, v, altera, ZEPHYRUM, p);
    CREDO_VERUM(_numerus(altera, "SELECT COUNT(*) FROM sqlite_master"
        " WHERE name = 'rationes'") == ZEPHYRUM);

    CREDO_GRADUS("imago et segmenta = segmenta sola; incarnationes"
        " diversae");
    /* meta actum unum post restitutionem accepit: usque ad finem
     * rivi comparatur */
    _volumina_aequalia(c, meta, altera, finis_m, p);
    incarnatio_altera = arca_volumen_incarnatio(altera, p);
    CREDO_FALSUM(chorda_aequalis(incarnatio, incarnatio_altera));
    CREDO_FALSUM(chorda_aequalis(incarnatio_altera, volumen_replica(
        v)));
    volumen_claudere(altera);
    volumen_claudere(meta);
    _volumen_delere(via);
    _volumen_delere(via_altera);
    volumen_claudere(v);
    arca_orbis_claudere(&nudus);
    arca_orbis_claudere(&orbis);
}

/* ===== incarnatio nominata; sigillare post restitutionem ===== */
interior vacuum
_sectio_incarnationes (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
        Volumen* v;
        Volumen* meta;
        Volumen* tertia;
    ArcaRelatio  relatio;
      character  via[CCLVI];
      character  via_tertia[CCLVI];
         chorda  causa;
         chorda  vacua;
         chorda  incarnatio;
            Xar* incarnationes;
            i32  scripturae;
            i32  massae;
            s64  finis_m;

    _vacuare_chordam(&vacua);
    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    v = _mundus(&orbis, p);
    CREDO_NECESSE_NON_NIHIL(v);
    finis_m  = volumen_seq_ultimum(v);
    massae   = (i32)_numerus(v, "SELECT COUNT(*) FROM massae");
    sprintf(via, "%s.restitutum.volumen", orbis.opus);
    sprintf(via_tertia, "%s.tertium.volumen", orbis.opus);
    CREDO_NECESSE(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), vacua, via, &relatio, &causa, p));
    meta = volumen_aperire(p, via);
    CREDO_NECESSE_NON_NIHIL(meta);
    incarnatio = arca_volumen_incarnatio(meta, p);

    CREDO_GRADUS("sigillare post restitutionem: rivus suus, massae non"
        " iterum");
    CREDO_VERUM(volumen_actum_appendere(meta, "nota.scripta", _lit(
        "{\"post\":\"restitutionem\"}", p)) == finis_m + I);
    CREDO_VERUM(volumen_actum_appendere(meta, "nota.scripta", _lit(
        "{\"post\":\"restitutionem\"}", p)) == finis_m + II);
    scripturae = orbis.scripturae;
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, meta, NIHIL,
        &relatio, &causa, p));
    CREDO_VERUM(relatio.imago);
    CREDO_AEQUALIS_I32(relatio.segmenta, I);
    CREDO_VERUM(relatio.acta == finis_m + II);
    CREDO_AEQUALIS_I32(relatio.massae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.massae_iam, massae);
    CREDO_AEQUALIS_I32(orbis.scripturae - scripturae, II);
    incarnationes = arca_situla_incarnationes(&orbis.situla,
        volumen_replica(v), &causa, p);
    CREDO_NECESSE(incarnationes && xar_numerus(incarnationes) == II);
    CREDO_VERUM(chorda_aequalis(*(chorda*)xar_obtinere(incarnationes,
        ZEPHYRUM), volumen_replica(v)));
    CREDO_VERUM(chorda_aequalis(*(chorda*)xar_obtinere(incarnationes,
        I), incarnatio));

    CREDO_GRADUS("ordinaria = novissima");
    CREDO_NECESSE(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), vacua, via_tertia, &relatio, &causa, p));
    tertia = volumen_aperire(p, via_tertia);
    CREDO_NECESSE_NON_NIHIL(tertia);
    _volumina_aequalia(c, meta, tertia, ZEPHYRUM, p);
    CREDO_VERUM(volumen_seq_ultimum(tertia) == finis_m + II);
    volumen_claudere(tertia);
    _volumen_delere(via_tertia);

    CREDO_GRADUS("incarnatio prima nominata: status suus");
    CREDO_NECESSE(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), volumen_replica(v), via_tertia, &relatio,
        &causa, p));
    tertia = volumen_aperire(p, via_tertia);
    CREDO_NECESSE_NON_NIHIL(tertia);
    _volumina_aequalia(c, v, tertia, ZEPHYRUM, p);
    CREDO_VERUM(volumen_seq_ultimum(tertia) == finis_m);
    volumen_claudere(tertia);
    _volumen_delere(via_tertia);

    CREDO_GRADUS("incarnatio ignota; replica ignota");
    CREDO_FALSUM(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), _lit("01N0000000000000000000000Z", p),
        via_tertia, &relatio, &causa, p));
    CREDO_CHORDA_NON_VACUA(causa);
    CREDO_VERUM(_nihil_relictum(via_tertia));
    CREDO_FALSUM(arca_volumen_restituere(&orbis.situla, _lit(
        REPLICA_ALIENA, p), vacua, via_tertia, &relatio, &causa, p));
    CREDO_CHORDA_NON_VACUA(causa);
    CREDO_VERUM(_nihil_relictum(via_tertia));
    volumen_claudere(meta);
    _volumen_delere(via);
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== situla laesa (Review Focus 3) ===== */
interior vacuum
_sectio_situla_laesa (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
        Volumen* v;
    ArcaRelatio  relatio;
      character  via[CCLVI];
         chorda  causa;
         chorda  vacua;
         chorda  replica;
         chorda  segmentum_ii;
         chorda  segmentum_iii;
         chorda  imago;
         chorda  massa;
         chorda  corpus;
            Xar* segmenta;
            Xar* imagines;
            Xar* massae;
            s64  ultima;
            i32  casus_laesionis;

    _vacuare_chordam(&vacua);
    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    v = _mundus(&orbis, p);
    CREDO_NECESSE_NON_NIHIL(v);
    replica   = volumen_replica(v);
    segmenta  = arca_situla_segmenta(&orbis.situla, replica, replica,
        &causa, p);
    imagines  = arca_situla_imagines(&orbis.situla, replica, replica,
        &causa, p);
    massae    = arca_volumen_massae_post(v, ZEPHYRUM, M, &ultima, p);
    CREDO_NECESSE(segmenta && xar_numerus(segmenta) == III);
    CREDO_NECESSE(imagines && xar_numerus(imagines) == II);
    CREDO_NECESSE(massae && xar_numerus(massae) > III);
    segmentum_ii   = arca_titulus_segmenti(_lit(ARCA_ORBIS_ARCA, p),
        replica, replica, &((ArcaInscriptio*)xar_obtinere(segmenta,
        I))->terminus, p);
    segmentum_iii  = arca_titulus_segmenti(_lit(ARCA_ORBIS_ARCA, p),
        replica, replica, &((ArcaInscriptio*)xar_obtinere(segmenta,
        II))->terminus, p);
    imago = arca_titulus_imaginis(_lit(ARCA_ORBIS_ARCA, p), replica,
        replica, ((ArcaInscriptio*)xar_obtinere(imagines,
        I))->terminus.m, ((ArcaInscriptio*)xar_obtinere(imagines,
        I))->terminus.b, p);
    /* massa prima: in imagine media ordo eius vacuus est */
    massa = arca_titulus_massae(&orbis.anulus, ((ArcaMassaNota*)
        xar_obtinere(massae, ZEPHYRUM))->sigillum, p);
    CREDO_NECESSE(_adest(&orbis, segmentum_ii) && _adest(&orbis,
        segmentum_iii) && _adest(&orbis, imago) && _adest(&orbis,
        massa));

    per (casus_laesionis = ZEPHYRUM; casus_laesionis < X;
        casus_laesionis++)
    {
          Piscina* pp = piscina_generare_dynamicum("arca_laesa", MIB);
        ArcaOrbis  laesus;
           chorda  nominandum = vacua;
           chorda  mutatum;
        character  gradus[LXIV];
              b32  iam;

        CREDO_NECESSE(arca_orbis_creare(&laesus, pp));
        _situlam_copiare(&orbis, &laesus, NIHIL, pp);
        sprintf(via, "%s.laesum.volumen", laesus.opus);
        commutatio (casus_laesionis)
        {
            casus ZEPHYRUM:
                sprintf(gradus, "segmentum medium remotum");
                _sim_removere(laesus.simulacrum, segmentum_ii);
                nominandum = _lit("00000002", pp);
                frange;
            casus I:
                sprintf(gradus, "segmentum: octetus mutatus");
                mutatum = chorda_transcribere(
                    simulacrum_obiectum_corpus(laesus.simulacrum,
                    segmentum_iii), pp);
                mutatum.datum[mutatum.mensura / II] ^= (i8)I;
                simulacrum_obiectum_ponere(laesus.simulacrum,
                    segmentum_iii, mutatum);
                nominandum = segmentum_iii;
                frange;
            casus II:
                sprintf(gradus, "massa remota");
                _sim_removere(laesus.simulacrum, massa);
                nominandum = massa;
                frange;
            casus III:
                sprintf(gradus, "massa: octetus mutatus");
                mutatum = chorda_transcribere(
                    simulacrum_obiectum_corpus(laesus.simulacrum,
                    massa), pp);
                mutatum.datum[mutatum.mensura - I] ^= (i8)I;
                simulacrum_obiectum_ponere(laesus.simulacrum, massa,
                    mutatum);
                nominandum = massa;
                frange;
            casus IV:
                sprintf(gradus, "imago: octetus mutatus");
                mutatum = chorda_transcribere(
                    simulacrum_obiectum_corpus(laesus.simulacrum,
                    imago), pp);
                mutatum.datum[mutatum.mensura / II] ^= (i8)I;
                simulacrum_obiectum_ponere(laesus.simulacrum, imago,
                    mutatum);
                nominandum = imago;
                frange;
            casus V:
                /* obiectum RITE sigillatum sub nomine massae, sed
                 * contentum aliud: solum sigillum massae id dicit */
                sprintf(gradus,
                    "massa: contentum aliud rite sigillatum");
                _sim_removere(laesus.simulacrum, massa);
                CREDO_NECESSE(arca_situla_ponere(&laesus.situla,
                    ARCA_MASSA, massa, _lit("contentum falsum", pp),
                    &iam, &causa, pp));
                nominandum = massa;
                frange;
            casus VI:
                /* segmentum I rite sigillatum sub titulo segmenti III */
                sprintf(gradus, "segmentum: textus alterius segmenti");
                CREDO_NECESSE(arca_situla_capere(&orbis.situla,
                    arca_titulus_segmenti(_lit(ARCA_ORBIS_ARCA, pp),
                    replica, replica, &((ArcaInscriptio*)xar_obtinere(
                    segmenta, ZEPHYRUM))->terminus, pp), ARCA_SEGMENTUM,
                    &corpus, &causa, pp));
                _sim_removere(laesus.simulacrum, segmentum_iii);
                CREDO_NECESSE(arca_situla_ponere(&laesus.situla,
                    ARCA_SEGMENTUM, segmentum_iii, corpus, &iam, &causa,
                    pp));
                nominandum = segmentum_iii;
                frange;
            casus VII:
                sprintf(gradus, "anulus alius");
                laesus.anulus.magistrae[ZEPHYRUM][ZEPHYRUM] ^= (i8)I;
                nominandum = imago;
                frange;
            casus VIII:
                /* textus segmenti III rite sigillatus sub titulo suo,
                 * sed caput k aliud dicit: solum comparatio capitis
                 * cum titulo id videt */
                sprintf(gradus,
                    "segmentum: k capitis a titulo differt");
                {
                    ArcaSegmentiCaput  caput;
                                  Xar* acta_segmenti;
                                  Xar* massae_segmenti;

                    CREDO_NECESSE(_segmentum(&orbis, segmentum_iii,
                        &caput, &acta_segmenti, &massae_segmenti,
                        &corpus, pp));
                    caput.k = VII;
                    corpus  = arca_segmentum_scribere(&caput,
                        acta_segmenti, massae_segmenti, pp);
                    CREDO_CHORDA_NON_VACUA(corpus);
                    _sim_removere(laesus.simulacrum, segmentum_iii);
                    CREDO_NECESSE(arca_situla_ponere(&laesus.situla,
                        ARCA_SEGMENTUM, segmentum_iii, corpus, &iam,
                        &causa, pp));
                }
                nominandum = segmentum_iii;
                frange;
            ordinarius:
                sprintf(gradus, "captio imaginis deficit (rete)");
                {
                    SimulacrumVitium vitium;

                    memset(&vitium, ZEPHYRUM, magnitudo(vitium));
                    vitium.genus     = SIMULACRUM_VITIUM_STATUS;
                    vitium.methodus  = HTTP_GET;
                    vitium.clavis    = chorda_ut_cstr(imago, pp);
                    vitium.status    = D;
                    vitium.codex     = "InternalError";
                    vitium.numerus   = III;
                    simulacrum_vitium_addere(laesus.simulacrum, vitium);
                }
                nominandum = imago;
                frange;
        }
        CREDO_GRADUS(gradus);
        CREDO_FALSUM(arca_volumen_restituere(&laesus.situla, replica,
            vacua, via, &relatio, &causa, pp));
        CREDO_CHORDA_CONTINET(causa, nominandum);
        CREDO_VERUM(_nihil_relictum(via));
        CREDO_AEQUALIS_S32(_introitus(laesus.opus, pp), ZEPHYRUM);
        CREDO_AEQUALIS_I32(laesus.scripturae, casus_laesionis == V
            || casus_laesionis == VI || casus_laesionis == VIII ? I
            : ZEPHYRUM);
        arca_orbis_claudere(&laesus);
        piscina_destruere(pp);
    }
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== meta exsistens; relictum; imago ultra finem; recusationes ===== */
interior vacuum
_sectio_meta_et_fines (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
        Volumen* v;
        Volumen* meta;
    ArcaRelatio  relatio;
      character  via[CCLVI];
      character  relictum[CCLXXX];
      character  hex[SIGILLUM_HEX_MENSURA];
         chorda  causa;
         chorda  vacua;
            Xar* imagines;
            s64  finis_m;
            i32  lectiones;

    _vacuare_chordam(&vacua);
    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    v = _mundus(&orbis, p);
    CREDO_NECESSE_NON_NIHIL(v);
    finis_m = volumen_seq_ultimum(v);
    sprintf(via, "%s.restitutum.volumen", orbis.opus);
    sprintf(relictum, "%s.restituens", via);

    CREDO_GRADUS("meta exsistens: recusatur ante ullam petitionem");
    CREDO_NECESSE(filum_scribere_literis(via, "non tangendum"));
    lectiones = orbis.lectiones;
    CREDO_FALSUM(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), vacua, via, &relatio, &causa, p));
    CREDO_AEQUALIS_I32(orbis.lectiones, lectiones);
    CREDO_CHORDA_AEQUALIS_LITERIS(filum_legere_totum(via, p),
        "non tangendum");
    CREDO_FALSUM(filum_existit(relictum));
    CREDO_NECESSE(filum_delere(via));

    CREDO_GRADUS("'.restituens' relictum: restitutio ab initio");
    CREDO_NECESSE(filum_scribere_literis(relictum, "relictum vetus"));
    CREDO_NECESSE(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), vacua, via, &relatio, &causa, p));
    CREDO_FALSUM(filum_existit(relictum));
    meta = volumen_aperire(p, via);
    CREDO_NECESSE_NON_NIHIL(meta);
    _volumina_aequalia(c, v, meta, ZEPHYRUM, p);
    volumen_claudere(meta);
    _volumen_delere(via);

    CREDO_GRADUS("imago ultra finem rivi (massa eius nondum posita):"
        " status sigillationis ultimae");
    CREDO_NECESSE(volumen_massam_condere(v, _lit(
        "massa numquam sigillata", p), hex));
    CREDO_VERUM(volumen_actum_appendere(v, "nota.scripta", _lit(
        "{\"non\":\"sigillatum\"}", p)) == finis_m + I);
    CREDO_NECESSE(arca_volumen_imaginem_sigillare(&orbis.situla, v,
        &relatio, &causa, p));
    imagines = arca_situla_imagines(&orbis.situla, volumen_replica(v),
        volumen_replica(v), &causa, p);
    CREDO_NECESSE(imagines && xar_numerus(imagines) == III);
    CREDO_NECESSE(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), vacua, via, &relatio, &causa, p));
    CREDO_VERUM(relatio.imago);
    CREDO_VERUM(relatio.finis.m == finis_m);
    meta = volumen_aperire(p, via);
    CREDO_NECESSE_NON_NIHIL(meta);
    CREDO_VERUM(volumen_seq_ultimum(meta) == finis_m);
    _volumina_aequalia(c, v, meta, finis_m, p);
    volumen_claudere(meta);
    _volumen_delere(via);

    CREDO_GRADUS("recusationes");
    CREDO_FALSUM(arca_volumen_restituere(NIHIL, volumen_replica(v),
        vacua, via, &relatio, &causa, p));
    CREDO_FALSUM(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), vacua, NIHIL, &relatio, &causa, p));
    CREDO_FALSUM(arca_volumen_restituere(&orbis.situla, _lit("a/b", p),
        vacua, via, &relatio, &causa, p));
    orbis.situla.anulus = NIHIL;
    CREDO_FALSUM(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), vacua, via, &relatio, &causa, p));
    CREDO_CHORDA_NON_VACUA(causa);
    orbis.situla.anulus = &orbis.anulus;
    CREDO_VERUM(_nihil_relictum(via));
    /* relatio NIHIL licet */
    CREDO_VERUM(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), vacua, via, NIHIL, &causa, p));
    _volumen_delere(via);
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}


/* ==================================================
 * VERIFICATIO ET STATUS (T8)
 * ================================================== */

interior ArcaVitium*
_vitium (
    Xar* vitia,
    i32  k)
{
    redde (ArcaVitium*)xar_obtinere(vitia, k);
}

/* estne vitium cuius titulus EXACTE hic est? */
interior b32
_vitium_nominat (
       Xar* vitia,
    chorda  titulus)
{
    i32 k;

    per (k = ZEPHYRUM; vitia && k < (i32)xar_numerus(vitia); k++)
    {
        si (chorda_aequalis(_vitium(vitia, k)->titulus, titulus))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* textus vitii cuius titulus hic est (vacuus si nullum) */
interior chorda
_vitium_de (
       Xar* vitia,
    chorda  titulus)
{
    chorda vacua;
       i32 k;

    _vacuare_chordam(&vacua);
    per (k = ZEPHYRUM; vitia && k < (i32)xar_numerus(vitia); k++)
    {
        si (chorda_aequalis(_vitium(vitia, k)->titulus, titulus))
        {
            redde _vitium(vitia, k)->vitium;
        }
    }
    redde vacua;
}

/* octetum medium obiecti in situla mutare */
interior vacuum
_octetum_mutare (
    ArcaOrbis* o,
       chorda  titulus,
      Piscina* p)
{
    chorda mutatum = chorda_transcribere(simulacrum_obiectum_corpus(
                         o->simulacrum, titulus), p);

    mutatum.datum[mutatum.mensura / II] ^= (i8)I;
    simulacrum_obiectum_ponere(o->simulacrum, titulus, mutatum);
}

/* tituli omnium massarum voluminis (Xar de chorda) */
interior Xar*
_tituli_massarum (
    ArcaOrbis* o,
      Volumen* v,
      Piscina* p)
{
    Xar* tituli = xar_creare(p, (i32)magnitudo(chorda));
    Xar* massae;
    s64  ultima;
    i32  k;

    massae = arca_volumen_massae_post(v, ZEPHYRUM, M, &ultima, p);
    per (k = ZEPHYRUM; massae && k < (i32)xar_numerus(massae); k++)
    {
        *(chorda*)xar_addere(tituli) = arca_titulus_massae(&o->anulus,
            ((ArcaMassaNota*)xar_obtinere(massae, k))->sigillum, p);
    }
    redde tituli;
}

/* ===== verificatio sana ===== */
interior vacuum
_sectio_verificatio_sana (
    CredoContextus* c)
{
          Piscina* p = c->piscina;
        ArcaOrbis  orbis;
          Volumen* v;
          Volumen* meta;
    ArcaInspectio  inspectio;
      ArcaRelatio  relatio;
              Xar* vitia;
        character  via[CCLVI];
           chorda  causa;
           chorda  vacua;
              i32  scripturae;
              i32  massae;
              s64  finis_m;

    _vacuare_chordam(&vacua);
    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    v = _mundus(&orbis, p);
    CREDO_NECESSE_NON_NIHIL(v);
    massae      = (i32)_numerus(v, "SELECT COUNT(*) FROM massae");
    finis_m     = volumen_seq_ultimum(v);
    scripturae  = orbis.scripturae;

    CREDO_GRADUS("enumeratio sola");
    memset(&inspectio, 0x55, magnitudo(inspectio));
    vitia = NIHIL;
    CREDO_NECESSE(arca_volumen_verificare(&orbis.situla,
        volumen_replica(v), ZEPHYRUM, &inspectio, &vitia, &causa, p));
    CREDO_NECESSE_NON_NIHIL(vitia);
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis(inspectio.incarnatio, volumen_replica(
        v)));
    CREDO_AEQUALIS_I32(inspectio.segmenta, III);
    CREDO_AEQUALIS_I32(inspectio.massae, massae);
    CREDO_AEQUALIS_I32(inspectio.imagines, II);
    CREDO_AEQUALIS_I32(inspectio.specimen, ZEPHYRUM);
    CREDO_AEQUALIS_I32(inspectio.finis.k, III);
    CREDO_VERUM(inspectio.finis.m == finis_m);

    CREDO_GRADUS("specimen totum: omnis massa et omnis imago");
    CREDO_NECESSE(arca_volumen_verificare(&orbis.situla,
        volumen_replica(v), M, &inspectio, &vitia, &causa, p));
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), ZEPHYRUM);
    CREDO_AEQUALIS_I32(inspectio.specimen, massae + II);

    CREDO_GRADUS("specimen partiale");
    CREDO_NECESSE(arca_volumen_verificare(&orbis.situla,
        volumen_replica(v), III, &inspectio, &vitia, &causa, p));
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), ZEPHYRUM);
    CREDO_AEQUALIS_I32(inspectio.specimen, III);
    /* inspectio NIHIL licet */
    CREDO_VERUM(arca_volumen_verificare(&orbis.situla, volumen_replica(
        v), I, NIHIL, &vitia, &causa, p));
    /* situla numquam scribitur, nihil in opere relinquitur */
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);

    CREDO_GRADUS("incarnatio novissima verificatur");
    sprintf(via, "%s.restitutum.volumen", orbis.opus);
    CREDO_NECESSE(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), vacua, via, &relatio, &causa, p));
    meta = volumen_aperire(p, via);
    CREDO_NECESSE_NON_NIHIL(meta);
    CREDO_VERUM(volumen_actum_appendere(meta, "nota.scripta", _lit(
        "{}", p)) == finis_m + I);
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, meta, NIHIL,
        &relatio, &causa, p));
    CREDO_NECESSE(arca_volumen_verificare(&orbis.situla,
        volumen_replica(v), M, &inspectio, &vitia, &causa, p));
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis(inspectio.incarnatio,
        arca_volumen_incarnatio(meta, p)));
    CREDO_AEQUALIS_I32(inspectio.segmenta, I);
    CREDO_AEQUALIS_I32(inspectio.imagines, I);
    CREDO_AEQUALIS_I32(inspectio.massae, massae);
    CREDO_VERUM(inspectio.finis.m == finis_m + I);
    /* comparatio rivum incarnationis VIVI sequitur, non replicae */
    {
        Xar* differentiae  = NIHIL;
        s64  comparata     = -I;

        CREDO_NECESSE(arca_volumen_acta_comparare(&orbis.situla, meta,
            &comparata, &differentiae, &causa, p));
        CREDO_AEQUALIS_I32((i32)xar_numerus(differentiae), ZEPHYRUM);
        CREDO_VERUM(comparata == finis_m + I);
        CREDO_NECESSE(arca_volumen_acta_comparare(&orbis.situla, v,
            &comparata, &differentiae, &causa, p));
        CREDO_AEQUALIS_I32((i32)xar_numerus(differentiae), ZEPHYRUM);
        CREDO_VERUM(comparata == finis_m);
    }
    volumen_claudere(meta);
    _volumen_delere(via);

    CREDO_GRADUS("recusationes");
    CREDO_FALSUM(arca_volumen_verificare(NIHIL, volumen_replica(v),
        ZEPHYRUM, &inspectio, &vitia, &causa, p));
    CREDO_FALSUM(arca_volumen_verificare(&orbis.situla, volumen_replica(
        v), ZEPHYRUM, &inspectio, NIHIL, &causa, p));
    CREDO_FALSUM(arca_volumen_verificare(&orbis.situla, _lit(
        REPLICA_ALIENA, p), ZEPHYRUM, &inspectio, &vitia, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("nulla incarnatio", p));
    orbis.situla.anulus = NIHIL;
    CREDO_FALSUM(arca_volumen_verificare(&orbis.situla, volumen_replica(
        v), ZEPHYRUM, &inspectio, &vitia, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("anulum", p));
    orbis.situla.anulus = &orbis.anulus;
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== obiectum absens; lacuna ===== */
interior vacuum
_sectio_verificatio_absentia (
    CredoContextus* c)
{
      Piscina* p = c->piscina;
    ArcaOrbis  orbis;
      Volumen* v;
       chorda  causa;
       chorda  replica;
       chorda  directorium;
       chorda  segmentum_i;
       chorda  segmentum_ii;
       chorda  massa;
          Xar* segmenta;
          Xar* tituli;
          i32  massae;
          i32  casus_absentiae;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    v = _mundus(&orbis, p);
    CREDO_NECESSE_NON_NIHIL(v);
    replica  = volumen_replica(v);
    massae   = (i32)_numerus(v, "SELECT COUNT(*) FROM massae");
    segmenta  = arca_situla_segmenta(&orbis.situla, replica, replica,
        &causa, p);
    tituli    = _tituli_massarum(&orbis, v, p);
    CREDO_NECESSE(segmenta && xar_numerus(segmenta) == III);
    CREDO_NECESSE((i32)xar_numerus(tituli) == massae);
    segmentum_i   = arca_titulus_segmenti(_lit(ARCA_ORBIS_ARCA, p),
        replica, replica, &((ArcaInscriptio*)xar_obtinere(segmenta,
        ZEPHYRUM))->terminus, p);
    segmentum_ii  = arca_titulus_segmenti(_lit(ARCA_ORBIS_ARCA, p),
        replica, replica, &((ArcaInscriptio*)xar_obtinere(segmenta,
        I))->terminus, p);
    /* "<arca>/<replica>/acta/<incarnatio>/" */
    directorium = chorda_sectio(segmentum_i, ZEPHYRUM,
        segmentum_i.mensura - XLII);
    /* massa prima: in segmento I nominatur */
    massa = *(chorda*)xar_obtinere(tituli, ZEPHYRUM);
    CREDO_NECESSE(_adest(&orbis, segmentum_i) && _adest(&orbis,
        segmentum_ii) && _adest(&orbis, massa));

    per (casus_absentiae = ZEPHYRUM; casus_absentiae < VI;
        casus_absentiae++)
    {
              Piscina* pp = piscina_generare_dynamicum("arca_absens",
                               MIB);
            ArcaOrbis  laesus;
        ArcaInspectio  inspectio;
                  Xar* vitia = NIHIL;
            character  titulus_k[CCLVI];

        CREDO_NECESSE(arca_orbis_creare(&laesus, pp));
        _situlam_copiare(&orbis, &laesus, NIHIL, pp);
        commutatio (casus_absentiae)
        {
            casus ZEPHYRUM:
                CREDO_GRADUS("massa abest");
                _sim_removere(laesus.simulacrum, massa);
                CREDO_NECESSE(arca_volumen_verificare(&laesus.situla,
                    replica, ZEPHYRUM, &inspectio, &vitia, &causa, pp));
                CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), I);
                CREDO_VERUM(_vitium_nominat(vitia, massa));
                CREDO_CHORDA_CONTINET(_vitium(vitia, ZEPHYRUM)->vitium,
                    _lit("abest", pp));
                CREDO_AEQUALIS_I32(inspectio.massae, massae - I);
                CREDO_AEQUALIS_I32(inspectio.segmenta, III);
                frange;
            casus I:
                CREDO_GRADUS("segmentum medium abest: k nominatur");
                _sim_removere(laesus.simulacrum, segmentum_ii);
                CREDO_NECESSE(arca_volumen_verificare(&laesus.situla,
                    replica, ZEPHYRUM, &inspectio, &vitia, &causa, pp));
                CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), I);
                sprintf(titulus_k, "%s00000002", chorda_ut_cstr(
                    directorium, pp));
                CREDO_VERUM(_vitium_nominat(vitia, _lit(titulus_k,
                    pp)));
                CREDO_CHORDA_CONTINET(_vitium(vitia, ZEPHYRUM)->vitium,
                    _lit("deest", pp));
                CREDO_AEQUALIS_I32(inspectio.segmenta, II);
                frange;
            casus II:
                CREDO_GRADUS("lacuna duorum: uterque numerus");
                _sim_removere(laesus.simulacrum, segmentum_i);
                _sim_removere(laesus.simulacrum, segmentum_ii);
                CREDO_NECESSE(arca_volumen_verificare(&laesus.situla,
                    replica, ZEPHYRUM, &inspectio, &vitia, &causa, pp));
                CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), II);
                sprintf(titulus_k, "%s00000001", chorda_ut_cstr(
                    directorium, pp));
                CREDO_VERUM(_vitium_nominat(vitia, _lit(titulus_k,
                    pp)));
                sprintf(titulus_k, "%s00000002", chorda_ut_cstr(
                    directorium, pp));
                CREDO_VERUM(_vitium_nominat(vitia, _lit(titulus_k,
                    pp)));
                CREDO_AEQUALIS_I32(inspectio.segmenta, I);
                frange;
            casus III:
                CREDO_GRADUS("massa et segmentum simul");
                _sim_removere(laesus.simulacrum, massa);
                _sim_removere(laesus.simulacrum, segmentum_ii);
                CREDO_NECESSE(arca_volumen_verificare(&laesus.situla,
                    replica, M, &inspectio, &vitia, &causa, pp));
                CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), II);
                CREDO_VERUM(_vitium_nominat(vitia, massa));
                sprintf(titulus_k, "%s00000002", chorda_ut_cstr(
                    directorium, pp));
                CREDO_VERUM(_vitium_nominat(vitia, _lit(titulus_k,
                    pp)));
                frange;
            casus IV:
                CREDO_GRADUS("M decrescens");
                sprintf(titulus_k,
                    "%s00000004-0000000000000001-0000000000000001",
                    chorda_ut_cstr(directorium, pp));
                simulacrum_obiectum_ponere(laesus.simulacrum, _lit(
                    titulus_k, pp), _lit("alienum", pp));
                CREDO_NECESSE(arca_volumen_verificare(&laesus.situla,
                    replica, ZEPHYRUM, &inspectio, &vitia, &causa, pp));
                CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), I);
                CREDO_CHORDA_CONTINET(_vitium_de(vitia, _lit(titulus_k,
                    pp)), _lit("decrescit", pp));
                CREDO_AEQUALIS_I32(inspectio.segmenta, III);
                frange;
            ordinarius:
                CREDO_GRADUS("k iteratum");
                sprintf(titulus_k,
                    "%s00000002-0000000000009999-0000000000009999",
                    chorda_ut_cstr(directorium, pp));
                simulacrum_obiectum_ponere(laesus.simulacrum, _lit(
                    titulus_k, pp), _lit("alienum", pp));
                CREDO_NECESSE(arca_volumen_verificare(&laesus.situla,
                    replica, ZEPHYRUM, &inspectio, &vitia, &causa, pp));
                CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), I);
                CREDO_CHORDA_CONTINET(_vitium_de(vitia, _lit(titulus_k,
                    pp)), _lit("iteratum", pp));
                CREDO_AEQUALIS_I32(inspectio.segmenta, III);
                frange;
        }
        CREDO_AEQUALIS_I32(laesus.scripturae, ZEPHYRUM);
        CREDO_AEQUALIS_S32(_introitus(laesus.opus, pp), ZEPHYRUM);
        arca_orbis_claudere(&laesus);
        piscina_destruere(pp);
    }
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== obiectum mutatum ===== */
interior vacuum
_sectio_verificatio_mutata (
    CredoContextus* c)
{
      Piscina* p = c->piscina;
    ArcaOrbis  orbis;
      Volumen* v;
       chorda  causa;
       chorda  replica;
       chorda  segmentum_i;
       chorda  segmentum_iii;
       chorda  imago;
       chorda  imago_ii;
       chorda  massa;
       chorda  corpus;
          Xar* segmenta;
          Xar* imagines;
          Xar* tituli;
    character  via_plana[CCLVI];
          i32  massae;
          i32  casus_mutationis;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    v = _mundus(&orbis, p);
    CREDO_NECESSE_NON_NIHIL(v);
    replica  = volumen_replica(v);
    massae   = (i32)_numerus(v, "SELECT COUNT(*) FROM massae");
    segmenta  = arca_situla_segmenta(&orbis.situla, replica, replica,
        &causa, p);
    imagines  = arca_situla_imagines(&orbis.situla, replica, replica,
        &causa, p);
    tituli    = _tituli_massarum(&orbis, v, p);
    CREDO_NECESSE(segmenta && xar_numerus(segmenta) == III);
    CREDO_NECESSE(imagines && xar_numerus(imagines) == II);
    CREDO_NECESSE((i32)xar_numerus(tituli) == massae);
    segmentum_i    = arca_titulus_segmenti(_lit(ARCA_ORBIS_ARCA, p),
        replica, replica, &((ArcaInscriptio*)xar_obtinere(segmenta,
        ZEPHYRUM))->terminus, p);
    segmentum_iii  = arca_titulus_segmenti(_lit(ARCA_ORBIS_ARCA, p),
        replica, replica, &((ArcaInscriptio*)xar_obtinere(segmenta,
        II))->terminus, p);
    imago = arca_titulus_imaginis(_lit(ARCA_ORBIS_ARCA, p), replica,
        replica, ((ArcaInscriptio*)xar_obtinere(imagines,
        ZEPHYRUM))->terminus.m, ((ArcaInscriptio*)xar_obtinere(imagines,
        ZEPHYRUM))->terminus.b, p);
    imago_ii = arca_titulus_imaginis(_lit(ARCA_ORBIS_ARCA, p), replica,
        replica, ((ArcaInscriptio*)xar_obtinere(imagines,
        I))->terminus.m, ((ArcaInscriptio*)xar_obtinere(imagines,
        I))->terminus.b, p);
    /* massa secunda: "contentum massae 1 orbis arcae" */
    massa = *(chorda*)xar_obtinere(tituli, I);

    per (casus_mutationis = ZEPHYRUM; casus_mutationis < IX;
        casus_mutationis++)
    {
              Piscina* pp = piscina_generare_dynamicum("arca_mutata",
                               MIB);
            ArcaOrbis  laesus;
        ArcaInspectio  inspectio;
                  Xar* vitia = NIHIL;
                  i32  scripturae;
                  i32  k;
                  i32  j;
                  b32  iam;

        CREDO_NECESSE(arca_orbis_creare(&laesus, pp));
        _situlam_copiare(&orbis, &laesus, NIHIL, pp);
        commutatio (casus_mutationis)
        {
            casus ZEPHYRUM:
                CREDO_GRADUS("massa: octetus mutatus - solum specimen"
                    " videt");
                _octetum_mutare(&laesus, massa, pp);
                frange;
            casus I:
                CREDO_GRADUS("massa: contentum aliud rite sigillatum");
                _sim_removere(laesus.simulacrum, massa);
                /* mensura EADEM: solum sigillum id dicit */
                CREDO_NECESSE(arca_situla_ponere(&laesus.situla,
                    ARCA_MASSA, massa, _lit(
                    "contentum massae X orbis arcae", pp), &iam, &causa,
                    pp));
                frange;
            casus II:
                CREDO_GRADUS("imago: octetus mutatus");
                _octetum_mutare(&laesus, imago, pp);
                frange;
            casus III:
                CREDO_GRADUS("imago: imago altera rite sigillata sub"
                    " titulo eius");
                sprintf(via_plana, "%s.imago.plana", laesus.opus);
                CREDO_NECESSE(arca_situla_capere_in_filum(&orbis.situla,
                    imago, ARCA_IMAGO, via_plana, &causa, pp));
                _sim_removere(laesus.simulacrum, imago_ii);
                CREDO_NECESSE(arca_situla_ponere_ex_filo(&laesus.situla,
                    ARCA_IMAGO, imago_ii, via_plana, &iam, &causa, pp));
                (vacuum)filum_delere(via_plana);
                frange;
            casus IV:
                CREDO_GRADUS("segmentum: octetus mutatus - semper"
                    " videtur");
                _octetum_mutare(&laesus, segmentum_iii, pp);
                frange;
            casus V:
                CREDO_GRADUS("segmentum: actum primum omissum (solum"
                    " segmentum prius id dicit)");
                {
                    ArcaSegmentiCaput  caput;
                                  Xar* acta_segmenti;
                                  Xar* massae_segmenti;
                                  Xar* minus;

                    CREDO_NECESSE(_segmentum(&orbis, segmentum_iii,
                        &caput, &acta_segmenti, &massae_segmenti,
                        &corpus, pp));
                    CREDO_NECESSE(xar_numerus(acta_segmenti) > II);
                    minus = xar_creare(pp, (i32)magnitudo(
                        VolumenActum));
                    per (k = I; k < (i32)xar_numerus(acta_segmenti);
                        k++)
                    {
                        *(VolumenActum*)xar_addere(minus) =
                            *(VolumenActum*)xar_obtinere(acta_segmenti,
                            k);
                    }
                    caput.ab  = caput.ab + I;
                    corpus    = arca_segmentum_scribere(&caput, minus,
                        massae_segmenti, pp);
                    CREDO_CHORDA_NON_VACUA(corpus);
                    _sim_removere(laesus.simulacrum, segmentum_iii);
                    CREDO_NECESSE(arca_situla_ponere(&laesus.situla,
                        ARCA_SEGMENTUM, segmentum_iii, corpus, &iam,
                        &causa, pp));
                }
                frange;
            casus VI:
                CREDO_GRADUS("segmentum: k capitis a titulo differt");
                {
                    ArcaSegmentiCaput  caput;
                                  Xar* acta_segmenti;
                                  Xar* massae_segmenti;

                    CREDO_NECESSE(_segmentum(&orbis, segmentum_iii,
                        &caput, &acta_segmenti, &massae_segmenti,
                        &corpus, pp));
                    caput.k = VII;
                    corpus  = arca_segmentum_scribere(&caput,
                        acta_segmenti, massae_segmenti, pp);
                    _sim_removere(laesus.simulacrum, segmentum_iii);
                    CREDO_NECESSE(arca_situla_ponere(&laesus.situla,
                        ARCA_SEGMENTUM, segmentum_iii, corpus, &iam,
                        &causa, pp));
                }
                frange;
            casus VII:
                CREDO_GRADUS("segmentum: textus alterius segmenti");
                CREDO_NECESSE(arca_situla_capere(&orbis.situla,
                    segmentum_i, ARCA_SEGMENTUM, &corpus, &causa, pp));
                _sim_removere(laesus.simulacrum, segmentum_iii);
                CREDO_NECESSE(arca_situla_ponere(&laesus.situla,
                    ARCA_SEGMENTUM, segmentum_iii, corpus, &iam, &causa,
                    pp));
                frange;
            ordinarius:
                CREDO_GRADUS("omnia mutata, specimen uno minus:"
                    " obiecta distincta");
                per (k = ZEPHYRUM; k < massae; k++)
                {
                    _octetum_mutare(&laesus, *(chorda*)xar_obtinere(
                        tituli, k), pp);
                }
                per (k = ZEPHYRUM; k < II; k++)
                {
                    ArcaInscriptio* i = (ArcaInscriptio*)xar_obtinere(
                                           imagines, k);

                    _octetum_mutare(&laesus, arca_titulus_imaginis(_lit(
                        ARCA_ORBIS_ARCA, pp), replica, replica,
                        i->terminus.m, i->terminus.b, pp), pp);
                }
                frange;
        }
        scripturae = laesus.scripturae;
        /* sine specimine */
        CREDO_NECESSE(arca_volumen_verificare(&laesus.situla, replica,
            ZEPHYRUM, &inspectio, &vitia, &causa, pp));
        si (casus_mutationis >= IV && casus_mutationis <= VII)
        {
            CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), I);
            CREDO_VERUM(_vitium_nominat(vitia, segmentum_iii));
            CREDO_CHORDA_NON_VACUA(_vitium(vitia, ZEPHYRUM)->vitium);
            CREDO_AEQUALIS_I32(inspectio.segmenta, II);
        }
        alioquin
        {
            CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), ZEPHYRUM);
            CREDO_AEQUALIS_I32(inspectio.segmenta, III);
        }
        /* cum specimine */
        si (casus_mutationis <= III)
        {
            CREDO_NECESSE(arca_volumen_verificare(&laesus.situla,
                replica, M, &inspectio, &vitia, &causa, pp));
            CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), I);
            CREDO_VERUM(_vitium_nominat(vitia, casus_mutationis == II
                ? imago : casus_mutationis == III ? imago_ii : massa));
            CREDO_CHORDA_NON_VACUA(_vitium(vitia, ZEPHYRUM)->vitium);
            CREDO_AEQUALIS_I32(inspectio.specimen, massae + II);
        }
        si (casus_mutationis == VIII)
        {
            CREDO_NECESSE(arca_volumen_verificare(&laesus.situla,
                replica, massae + I, &inspectio, &vitia, &causa, pp));
            CREDO_AEQUALIS_I32(inspectio.specimen, massae + I);
            CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), massae + I);
            per (k = ZEPHYRUM; k < (i32)xar_numerus(vitia); k++)
            {
                per (j = ZEPHYRUM; j < k; j++)
                {
                    CREDO_FALSUM(chorda_aequalis(_vitium(vitia,
                        k)->titulus, _vitium(vitia, j)->titulus));
                }
            }
        }
        CREDO_AEQUALIS_I32(laesus.scripturae, scripturae);
        CREDO_AEQUALIS_S32(_introitus(laesus.opus, pp), ZEPHYRUM);
        arca_orbis_claudere(&laesus);
        piscina_destruere(pp);
    }
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== acta comparata ===== */
interior vacuum
_sectio_acta_comparata (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
      ArcaOrbis  laesus;
      ArcaOrbis  vacuus;
        Volumen* v;
        Volumen* magnum;
    ArcaRelatio  relatio;
            Xar* vitia = NIHIL;
            Xar* segmenta;
         chorda  causa;
         chorda  segmentum_ii;
      character  sql[CXXVIII];
            s64  comparata;
            s64  finis_m;
            i32  scripturae;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    CREDO_NECESSE(arca_orbis_creare(&laesus, p));
    CREDO_NECESSE(arca_orbis_creare(&vacuus, p));
    v = _mundus(&orbis, p);
    CREDO_NECESSE_NON_NIHIL(v);
    finis_m     = volumen_seq_ultimum(v);
    scripturae  = orbis.scripturae;
    segmenta = arca_situla_segmenta(&orbis.situla, volumen_replica(v),
        volumen_replica(v), &causa, p);
    CREDO_NECESSE(segmenta && xar_numerus(segmenta) == III);
    segmentum_ii  = arca_titulus_segmenti(_lit(ARCA_ORBIS_ARCA, p),
        volumen_replica(v), volumen_replica(v), &((ArcaInscriptio*)
        xar_obtinere(segmenta, I))->terminus, p);
    _situlam_copiare(&orbis, &laesus, NIHIL, p);

    CREDO_GRADUS("aequalia: nullum vitium");
    comparata = -I;
    CREDO_NECESSE(arca_volumen_acta_comparare(&orbis.situla, v,
        &comparata, &vitia, &causa, p));
    CREDO_NECESSE_NON_NIHIL(vitia);
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), ZEPHYRUM);
    CREDO_VERUM(comparata == finis_m);
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);
    CREDO_VERUM(volumen_seq_ultimum(v) == finis_m);

    CREDO_GRADUS("acta viva ultra finem rivi non comparantur");
    CREDO_VERUM(volumen_actum_appendere(v, "nota.scripta", _lit(
        "{\"non\":\"sigillatum\"}", p)) == finis_m + I);
    CREDO_NECESSE(arca_volumen_acta_comparare(&orbis.situla, v,
        &comparata, &vitia, &causa, p));
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), ZEPHYRUM);
    CREDO_VERUM(comparata == finis_m);
    /* comparata NIHIL licet */
    CREDO_VERUM(arca_volumen_acta_comparare(&orbis.situla, v, NIHIL,
        &vitia, &causa, p));

    CREDO_GRADUS("datum unius acti in vivo mutatum: seq nominatur");
    CREDO_NECESSE(scrinium_exsequi(volumen_scrinium(v),
        "UPDATE acta SET datum = '{\"mutatum\":\"1\"}' WHERE seq = 7"));
    CREDO_NECESSE(arca_volumen_acta_comparare(&orbis.situla, v,
        &comparata, &vitia, &causa, p));
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_vitium(vitia, ZEPHYRUM)->titulus,
        "actum 7");
    CREDO_CHORDA_CONTINET(_vitium(vitia, ZEPHYRUM)->vitium, _lit(
        "differt", p));
    CREDO_VERUM(comparata == finis_m);

    CREDO_GRADUS("momentum alterius mutatum: ambo");
    CREDO_NECESSE(scrinium_exsequi(volumen_scrinium(v),
        "UPDATE acta SET momentum = '2020-01-01T00:00:00.000Z' WHERE"
        " seq = 30"));
    CREDO_NECESSE(arca_volumen_acta_comparare(&orbis.situla, v,
        &comparata, &vitia, &causa, p));
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), II);
    CREDO_CHORDA_AEQUALIS_LITERIS(_vitium(vitia, ZEPHYRUM)->titulus,
        "actum 7");
    CREDO_CHORDA_AEQUALIS_LITERIS(_vitium(vitia, I)->titulus,
        "actum 30");

    CREDO_GRADUS("volumen vivum brevius quam rivus");
    sprintf(sql, "DELETE FROM acta WHERE seq >= %ld", (longus)finis_m);
    CREDO_NECESSE(scrinium_exsequi(volumen_scrinium(v), sql));
    CREDO_NECESSE(arca_volumen_acta_comparare(&orbis.situla, v,
        &comparata, &vitia, &causa, p));
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), III);
    sprintf(sql, "actum %ld", (longus)finis_m);
    CREDO_CHORDA_AEQUALIS_LITERIS(_vitium(vitia, II)->titulus, sql);
    CREDO_CHORDA_CONTINET(_vitium(vitia, II)->vitium, _lit("abest",
        p));
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);

    CREDO_GRADUS("segmentum in situla laesum: segmentum nominatur");
    _octetum_mutare(&laesus, segmentum_ii, p);
    CREDO_NECESSE(arca_volumen_acta_comparare(&laesus.situla, v,
        &comparata, &vitia, &causa, p));
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), I);
    CREDO_VERUM(_vitium_nominat(vitia, segmentum_ii));
    CREDO_VERUM(comparata == ZEPHYRUM);
    CREDO_AEQUALIS_S32(_introitus(laesus.opus, p), ZEPHYRUM);
    CREDO_AEQUALIS_I32(laesus.scripturae, ZEPHYRUM);

    CREDO_GRADUS("recusationes: rivus nullus, lacuna, anulus absens");
    CREDO_FALSUM(arca_volumen_acta_comparare(&vacuus.situla, v,
        &comparata, &vitia, &causa, p));
    CREDO_CHORDA_NON_VACUA(causa);
    _sim_removere(laesus.simulacrum, segmentum_ii);
    CREDO_FALSUM(arca_volumen_acta_comparare(&laesus.situla, v,
        &comparata, &vitia, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("00000002", p));
    orbis.situla.anulus = NIHIL;
    CREDO_FALSUM(arca_volumen_acta_comparare(&orbis.situla, v,
        &comparata, &vitia, &causa, p));
    orbis.situla.anulus = &orbis.anulus;
    CREDO_FALSUM(arca_volumen_acta_comparare(&orbis.situla, NIHIL,
        &comparata, &vitia, &causa, p));
    CREDO_FALSUM(arca_volumen_acta_comparare(&orbis.situla, v,
        &comparata, NIHIL, &causa, p));
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);
    volumen_claudere(v);

    CREDO_GRADUS("vitia plurima: enumeratio sistit");
    magnum = arca_orbis_volumen(p, CCL, I);
    CREDO_NECESSE_NON_NIHIL(magnum);
    CREDO_NECESSE(arca_volumen_sigillare(&vacuus.situla, magnum, NIHIL,
        &relatio, &causa, p));
    CREDO_NECESSE(scrinium_exsequi(volumen_scrinium(magnum),
        "UPDATE acta SET genus = 'aliud'"));
    CREDO_NECESSE(arca_volumen_acta_comparare(&vacuus.situla, magnum,
        &comparata, &vitia, &causa, p));
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), ARCA_VITIA_MAXIMA + I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_vitium(vitia, ZEPHYRUM)->titulus,
        "actum 1");
    CREDO_CHORDA_CONTINET(_vitium(vitia, ARCA_VITIA_MAXIMA)->vitium,
        _lit("plura", p));
    CREDO_AEQUALIS_S32(_introitus(vacuus.opus, p), ZEPHYRUM);
    volumen_claudere(magnum);
    arca_orbis_claudere(&vacuus);
    arca_orbis_claudere(&laesus);
    arca_orbis_claudere(&orbis);
}

/* ===== status ===== */
interior vacuum
_sectio_status (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
      ArcaOrbis  vacuus;
        Volumen* v;
        Volumen* solum;
     ArcaStatus  status;
    ArcaRelatio  relatio;
         chorda  causa;
         chorda  replica;
         chorda  segmentum_ii;
            Xar* segmenta;
      character  titulus[CXXVIII];
            s64  finis_m;
            i32  scripturae;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    CREDO_NECESSE(arca_orbis_creare(&vacuus, p));
    v = _mundus(&orbis, p);
    CREDO_NECESSE_NON_NIHIL(v);
    replica = volumen_replica(v);
    finis_m = volumen_seq_ultimum(v);

    CREDO_GRADUS("aetates ex horologio situlae");
    /* hora post: actum novum, segmentum IV */
    orbis.tempus = SIMULACRUM_TEMPUS + (MomentumSec)MMMDC;
    simulacrum_horam_ponere(orbis.simulacrum, orbis.tempus);
    CREDO_VERUM(volumen_actum_appendere(v, "nota.scripta", _lit("{}",
        p)) == finis_m + I);
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, NIHIL,
        &relatio, &causa, p));
    CREDO_NECESSE(relatio.segmenta == I && !relatio.imago);
    /* duabus horis post: imago tertia */
    orbis.tempus = SIMULACRUM_TEMPUS + (MomentumSec)(II * MMMDC);
    simulacrum_horam_ponere(orbis.simulacrum, orbis.tempus);
    CREDO_NECESSE(arca_volumen_imaginem_sigillare(&orbis.situla, v,
        &relatio, &causa, p));
    scripturae = orbis.scripturae;
    memset(&status, 0x55, magnitudo(status));
    CREDO_NECESSE(arca_volumen_status(&orbis.situla, replica, &status,
        &causa, p));
    CREDO_VERUM(chorda_aequalis(status.incarnatio, replica));
    CREDO_AEQUALIS_I32(status.finis.k, IV);
    CREDO_VERUM(status.finis.m == finis_m + I);
    CREDO_VERUM(status.segmentum_novissimum == SIMULACRUM_TEMPUS
        + (MomentumSec)MMMDC);
    CREDO_VERUM(status.imago_novissima == SIMULACRUM_TEMPUS
        + (MomentumSec)(II * MMMDC));
    CREDO_AEQUALIS_I32(status.claves_versio, ZEPHYRUM);

    CREDO_GRADUS("versio clavium summa; nomina aliena neglecta");
    sprintf(titulus, "%s/claves/1", ARCA_ORBIS_ARCA);
    simulacrum_obiectum_ponere(orbis.simulacrum, _lit(titulus, p), _lit(
        "x", p));
    sprintf(titulus, "%s/claves/12", ARCA_ORBIS_ARCA);
    simulacrum_obiectum_ponere(orbis.simulacrum, _lit(titulus, p), _lit(
        "x", p));
    sprintf(titulus, "%s/claves/3", ARCA_ORBIS_ARCA);
    simulacrum_obiectum_ponere(orbis.simulacrum, _lit(titulus, p), _lit(
        "x", p));
    sprintf(titulus, "%s/claves/99x", ARCA_ORBIS_ARCA);
    simulacrum_obiectum_ponere(orbis.simulacrum, _lit(titulus, p), _lit(
        "x", p));
    CREDO_NECESSE(arca_volumen_status(&orbis.situla, replica, &status,
        &causa, p));
    CREDO_AEQUALIS_I32(status.claves_versio, XII);

    CREDO_GRADUS("sine anulo (credentiale solum legens)");
    orbis.situla.anulus = NIHIL;
    memset(&status, 0x55, magnitudo(status));
    CREDO_NECESSE(arca_volumen_status(&orbis.situla, replica, &status,
        &causa, p));
    CREDO_VERUM(chorda_aequalis(status.incarnatio, replica));
    CREDO_AEQUALIS_I32(status.finis.k, IV);
    CREDO_AEQUALIS_I32(status.claves_versio, XII);
    orbis.situla.anulus = &orbis.anulus;
    /* nulla scriptio (praeter IV positiones probationis ipsius) */
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
    CREDO_AEQUALIS_S32(_introitus(orbis.opus, p), ZEPHYRUM);

    CREDO_GRADUS("situla vacua et replica ignota: causa plana");
    CREDO_FALSUM(arca_volumen_status(&vacuus.situla, replica, &status,
        &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("nulla incarnatio", p));
    CREDO_FALSUM(arca_volumen_status(&orbis.situla, _lit(REPLICA_ALIENA,
        p), &status, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("nulla incarnatio", p));
    CREDO_FALSUM(arca_volumen_status(NIHIL, replica, &status, &causa,
        p));
    CREDO_FALSUM(arca_volumen_status(&orbis.situla, replica, NIHIL,
        &causa, p));

    CREDO_GRADUS("imago sola, nullum segmentum");
    solum = arca_orbis_volumen(p, V, I);
    CREDO_NECESSE_NON_NIHIL(solum);
    CREDO_NECESSE(arca_volumen_imaginem_sigillare(&vacuus.situla, solum,
        &relatio, &causa, p));
    memset(&status, 0x55, magnitudo(status));
    CREDO_NECESSE(arca_volumen_status(&vacuus.situla, volumen_replica(
        solum), &status, &causa, p));
    CREDO_AEQUALIS_I32(status.finis.k, ZEPHYRUM);
    CREDO_VERUM(status.finis.m == ZEPHYRUM);
    CREDO_VERUM(status.segmentum_novissimum == ZEPHYRUM);
    CREDO_VERUM(status.imago_novissima == SIMULACRUM_TEMPUS);
    volumen_claudere(solum);

    CREDO_GRADUS("lacuna: status recusat et numerum nominat");
    segmenta = arca_situla_segmenta(&orbis.situla, replica, replica,
        &causa, p);
    CREDO_NECESSE(segmenta && xar_numerus(segmenta) == IV);
    segmentum_ii = arca_titulus_segmenti(_lit(ARCA_ORBIS_ARCA, p),
        replica, replica, &((ArcaInscriptio*)xar_obtinere(segmenta,
        I))->terminus, p);
    _sim_removere(orbis.simulacrum, segmentum_ii);
    CREDO_FALSUM(arca_volumen_status(&orbis.situla, replica, &status,
        &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("00000002", p));
    volumen_claudere(v);
    arca_orbis_claudere(&vacuus);
    arca_orbis_claudere(&orbis);
}


/* ==================================================
 * RESTITUTIO PER ORBEM (T9; Review Focus 5)
 * ================================================== */

interior i32
_acta_replicae (
    Volumen* v,
     chorda  replica,
    Piscina* p)
{
    Xar* l = volumen_acta_legere(v, ZEPHYRUM, p);
    i32  n = ZEPHYRUM;
    i32  k;

    per (k = ZEPHYRUM; l && k < (i32)xar_numerus(l); k++)
    {
        si (chorda_aequalis(((VolumenActum*)xar_obtinere(l,
                k))->identitas.replica, replica))
        {
            n++;
        }
    }
    redde n;
}

/* acta propria non derivata (quae communicantur) */
interior i32
_acta_communicanda (
    Volumen* v,
    Piscina* p)
{
    Xar* l = volumen_acta_propria_legere(v, ZEPHYRUM, p);
    i32  n = ZEPHYRUM;
    i32  k;

    per (k = ZEPHYRUM; l && k < (i32)xar_numerus(l); k++)
    {
        si (!communio_actum_derivatum((VolumenActum*)xar_obtinere(l, k),
                p))
        {
            n++;
        }
    }
    redde n;
}

/* A mittit, deinde B trahit; bis (B quoque mittit, A trahit) */
interior b32
_synchronizare (
             Orbis* o,
    CommunioCliens* ca,
    CommunioCliens* cb)
{
    CommunioCliens* ordo[IV];
               i32  k;
               i32  gyri;

    ordo[ZEPHYRUM]  = ca;
    ordo[I]         = cb;
    ordo[II]        = ca;
    ordo[III]       = cb;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        communio_cliens_excitare(ordo[k]);
        per (gyri = ZEPHYRUM; !communio_cliens_otiosus(ordo[k])
            && gyri < D; gyri++)
        {
            (vacuum)reactor_poll(o->reactor, X);
        }
        si (!communio_cliens_otiosus(ordo[k]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_sectio_restitutio_per_orbem (
    CredoContextus* c)
{
           Piscina* p = c->piscina;
             Orbis  o;
         ArcaOrbis  orbis;
           Volumen* va;
           Volumen* vb;
    CommunioCliens* ca;
    CommunioCliens* cb;
       ArcaRelatio  relatio;
         character  tessera_a[XLIV];
         character  tessera_b[XLIV];
         character  via[CCLVI];
         character  hex_ante[SIGILLUM_HEX_MENSURA];
            chorda  causa;
            chorda  vacua;
            chorda  replica_servi;
            chorda  replica_a;
            chorda  replica_b;
            chorda  incarnatio;
               i32  propria_a;
               i32  propria_b;
               i32  tota_a;
               i32  tota_b;
               i32  missa_a;
               i32  missa_b;
               i32  k;
               b32  inventum = FALSUM;

    _vacuare_chordam(&vacua);
    CREDO_NECESSE(orbem_parare(&o, p, "arca_per_orbem"));
    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    va = volumen_temporarium(p, "arca_per_orbem_a");
    vb = volumen_temporarium(p, "arca_per_orbem_b");
    CREDO_NECESSE(va && vb);
    replica_servi  = chorda_transcribere(volumen_replica(o.vs), p);
    replica_a      = volumen_replica(va);
    replica_b      = volumen_replica(vb);
    CREDO_NECESSE(communio_tesseram_legere(o.via_a, tessera_a));
    CREDO_NECESSE(communio_tesseram_legere(o.via_b, tessera_b));
    ca = communio_clientem_creare(p, o.reactor, &o.notans.v, va,
        o.basis, _lit(tessera_a, p), NIHIL, NIHIL);
    cb = communio_clientem_creare(p, o.reactor, &o.notans.v, vb,
        o.basis, _lit(tessera_b, p), NIHIL, NIHIL);
    CREDO_NECESSE(ca && cb);
    communio_cliens_moram_ponere(ca, ZEPHYRUM);
    communio_cliens_moram_ponere(cb, ZEPHYRUM);
    communio_cliens_incipere(ca);
    communio_cliens_incipere(cb);

    CREDO_GRADUS("duo apparatus pingunt et synchronizant");
    CREDO_NECESSE(volumen_plagulam_condere(va, _lit("picturae/a.png",
        p), _lit("pictura apparatus A", p), "genita"));
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_NECESSE(volumen_actum_appendere(va, "x/actum", _lit(
            "{\"a\":\"1\"}", p)) > ZEPHYRUM);
    }
    CREDO_NECESSE(volumen_plagulam_condere(vb, _lit("picturae/b.png",
        p), _lit("pictura apparatus B", p), "genita"));
    CREDO_NECESSE(volumen_actum_appendere(vb, "x/actum", _lit(
        "{\"b\":\"1\"}", p)) > ZEPHYRUM);
    CREDO_NECESSE(_synchronizare(&o, ca, cb));
    propria_a = _acta_communicanda(va, p);
    propria_b = _acta_communicanda(vb, p);
    CREDO_VERUM(propria_a >= IV && propria_b >= II);
    CREDO_AEQUALIS_I32(_acta_replicae(o.vs, replica_a, p), propria_a);
    CREDO_AEQUALIS_I32(_acta_replicae(o.vs, replica_b, p), propria_b);
    CREDO_AEQUALIS_I32(_acta_replicae(vb, replica_a, p), propria_a);
    CREDO_AEQUALIS_I32(_acta_replicae(va, replica_b, p), propria_b);

    CREDO_GRADUS("volumen servi sigillatur; A deinde actum serum"
        " mittit");
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, o.vs, NIHIL,
        &relatio, &causa, p));
    CREDO_VERUM(relatio.imago && relatio.segmenta == I);
    CREDO_NECESSE(volumen_actum_appendere(va, "x/actum", _lit(
        "{\"a\":\"serum\"}", p)) > ZEPHYRUM);
    CREDO_NECESSE(_synchronizare(&o, ca, cb));
    propria_a++;
    CREDO_AEQUALIS_I32(_acta_communicanda(va, p), propria_a);
    CREDO_AEQUALIS_I32(_acta_replicae(o.vs, replica_a, p), propria_a);
    CREDO_AEQUALIS_I32(_acta_replicae(vb, replica_a, p), propria_a);
    tota_a   = (i32)volumen_seq_ultimum(va);
    tota_b   = (i32)volumen_seq_ultimum(vb);
    missa_a  = communio_cliens_status(ca).missa;
    missa_b  = communio_cliens_status(cb).missa;
    _sigillum_fili(volumen_via(o.vs), hex_ante);

    CREDO_GRADUS("servus perit; volumen eius ex situla restituitur");
    communio_servum_destruere(o.servus);
    hospitium_destruere(o.hospitium);
    o.hospitium = NIHIL;
    volumen_claudere(o.vs);
    /* apparatus interim servum absentem pulsant */
    (vacuum)veredarius_pulsus_corpus;
    communio_cliens_excitare(ca);
    communio_cliens_excitare(cb);
    agere(&o, CC);
    sprintf(via, "%s.servus.volumen", orbis.opus);
    CREDO_NECESSE(arca_volumen_restituere(&orbis.situla, replica_servi,
        vacua, via, &relatio, &causa, p));
    o.vs = volumen_aperire(p, via);
    CREDO_NECESSE_NON_NIHIL(o.vs);
    o.cives = cives_aperire(o.vs, NIHIL, p);
    CREDO_NECESSE_NON_NIHIL(o.cives);
    /* replica eadem, incarnatio nova; actum serum PERIIT */
    CREDO_VERUM(chorda_aequalis(volumen_replica(o.vs), replica_servi));
    incarnatio = arca_volumen_incarnatio(o.vs, p);
    CREDO_FALSUM(chorda_aequalis(incarnatio, replica_servi));
    CREDO_AEQUALIS_I32(_acta_replicae(o.vs, replica_a, p), propria_a
        - I);
    CREDO_AEQUALIS_I32(_acta_replicae(o.vs, replica_b, p), propria_b);
    o.servus = communio_servum_creare(p, o.vs, o.cives, NIHIL);
    CREDO_NECESSE(o.servus && hospitium_aperire(&o));

    CREDO_GRADUS("apparatus servum novum agnoscunt et ab initio"
        " synchronizant");
    CREDO_NECESSE(_synchronizare(&o, ca, cb));
    CREDO_NECESSE(_synchronizare(&o, ca, cb));
    /* actum serum iterum in servo */
    CREDO_AEQUALIS_I32(_acta_replicae(o.vs, replica_a, p), propria_a);
    CREDO_AEQUALIS_I32(_acta_replicae(o.vs, replica_b, p), propria_b);
    /* apparatus eadem acta tenent ac prius: nihil bis importatum */
    CREDO_VERUM(volumen_seq_ultimum(va) == (s64)tota_a);
    CREDO_VERUM(volumen_seq_ultimum(vb) == (s64)tota_b);
    CREDO_AEQUALIS_I32(_acta_replicae(vb, replica_a, p), propria_a);
    CREDO_AEQUALIS_I32(_acta_replicae(va, replica_b, p), propria_b);
    /* sine errore, non recusati, et OMNIA propria iterum missa
     * (positiones ad zephyrum redierunt) */
    CREDO_CHORDA_VACUA(communio_cliens_status(ca).error);
    CREDO_CHORDA_VACUA(communio_cliens_status(cb).error);
    CREDO_FALSUM(communio_cliens_status(ca).recusata);
    CREDO_FALSUM(communio_cliens_status(cb).recusata);
    CREDO_VERUM(communio_cliens_status(ca).missa >= missa_a
        + propria_a);
    CREDO_VERUM(communio_cliens_status(cb).missa >= missa_b
        + propria_b);
    /* massa picturae A in servo restituto, cum contento */
    {
         Sigillum sigillum = sigillum_computare((constans i8*)
                                "pictura apparatus A", XIX);
        character hex[SIGILLUM_HEX_MENSURA];

        sigillum_hex(&sigillum, hex);
        CREDO_CHORDA_AEQUALIS_LITERIS(volumen_massam_promere(o.vs, _lit(
            hex, p), p, &inventum), "pictura apparatus A");
        CREDO_VERUM(inventum);
    }
    CREDO_AEQUALIS_S32(arca_volumen_massae_vacuae(o.vs), ZEPHYRUM);

    CREDO_GRADUS("servus restitutus rivum suum sigillat");
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, o.vs, NIHIL,
        &relatio, &causa, p));
    CREDO_VERUM(relatio.imago && relatio.segmenta == I);
    CREDO_AEQUALIS_I32(relatio.massae, ZEPHYRUM);

    communio_clientem_destruere(ca);
    communio_clientem_destruere(cb);
    volumen_claudere(va);
    volumen_claudere(vb);
    orbem_purgare(&o);
    _volumen_delere(via);
    arca_orbis_claudere(&orbis);
}


/* ==================================================
 * RECENSIO RAMI (post T10): C1-C3, I1, I4
 * ================================================== */

#define INCARNATIO_FUTURA "5000000000ZZZZZZZZZZZZZZZZ"
#define INCARNATIO_PRISCA "0000000001AAAAAAAAAAAAAAAA"

interior b32
_incarnationem_ponere (
               Volumen* v,
    constans character* incarnatio,
               Piscina* p)
{
    redde volumen_praesens_ponere(v, _lit(ARCA_CLAVIS_INCARNATIONIS, p),
        _lit(incarnatio, p));
}

/* ===== C1: plures massae quam segmentum unum capit ===== */
interior vacuum
_sectio_massae_ultra_limitem (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
      ArcaOrbis  nudus;
        Volumen* v;
        Volumen* meta;
    ArcaRelatio  relatio;
      character  via[CCLVI];
      character  titulus[LXIV];
      character  datum[LXXX];
         chorda  causa;
         chorda  vacua;
            Xar* vitia;
            s64  comparata;
            i32  n = ARCA_SEGMENTI_MASSAE_MAXIMAE + CC;
            i32  k;
            b32  bene;

    _vacuare_chordam(&vacua);
    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    CREDO_NECESSE(arca_orbis_creare(&nudus, p));
    v = arca_orbis_volumen(p, X, III);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, NIHIL,
        &relatio, &causa, p));

    CREDO_GRADUS("plagulae multae in fenestra una sigillantur");
    bene = volumen_transactionem_incipere(v);
    per (k = ZEPHYRUM; bene && k < n; k++)
    {
        sprintf(titulus, "multae/%u.txt", (insignatus integer)k);
        sprintf(datum, "contentum plagulae %u ultra limitem",
            (insignatus integer)k);
        bene = volumen_plagulam_condere(v, _lit(titulus, p), _lit(datum,
            p), "genita");
    }
    bene = bene && volumen_transactionem_committere(v);
    CREDO_NECESSE(bene);
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, NIHIL,
        &relatio, &causa, p));
    CREDO_VERUM(relatio.acta == (s64)n);
    CREDO_AEQUALIS_I32(relatio.massae, n);
    CREDO_VERUM(relatio.finis.m == (s64)(X + n));
    CREDO_VERUM(relatio.finis.b == (s64)(III + n));

    CREDO_GRADUS("restitutio ordinaria (imago prima et segmenta)");
    sprintf(via, "%s.restitutum.volumen", orbis.opus);
    CREDO_VERUM(arca_volumen_restituere(&orbis.situla, volumen_replica(
        v), vacua, via, &relatio, &causa, p));
    CREDO_CHORDA_VACUA(causa);
    meta = volumen_aperire(p, via);
    CREDO_NECESSE_NON_NIHIL(meta);
    _volumina_aequalia(c, v, meta, ZEPHYRUM, p);
    volumen_claudere(meta);
    _volumen_delere(via);

    CREDO_GRADUS("segmenta sola");
    _situlam_copiare(&orbis, &nudus, "/imagines/", p);
    CREDO_VERUM(arca_volumen_restituere(&nudus.situla, volumen_replica(
        v), vacua, via, &relatio, &causa, p));
    CREDO_CHORDA_VACUA(causa);
    meta = volumen_aperire(p, via);
    CREDO_NECESSE_NON_NIHIL(meta);
    _volumina_aequalia(c, v, meta, ZEPHYRUM, p);
    volumen_claudere(meta);
    _volumen_delere(via);

    CREDO_GRADUS("acta comparata: nullum vitium");
    CREDO_NECESSE(arca_volumen_acta_comparare(&orbis.situla, v,
        &comparata, &vitia, &causa, p));
    CREDO_AEQUALIS_I32((i32)xar_numerus(vitia), ZEPHYRUM);
    CREDO_VERUM(comparata == (s64)(X + n));
    volumen_claudere(v);
    arca_orbis_claudere(&nudus);
    arca_orbis_claudere(&orbis);
}

/* ===== C2: volumen cuius historia a rivo discedit ===== */
interior vacuum
_sectio_volumen_discedens (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
        Volumen* v;
        Volumen* alienum;
    ArcaRelatio  relatio;
      character  via[CCLVI];
      character  memoria[CCLVI];
      character  hex[SIGILLUM_HEX_MENSURA];
         chorda  causa;
            i32  scripturae;
            i32  k;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    _via_memoriae(&orbis, memoria);
    v = arca_orbis_volumen(p, XII, ZEPHYRUM);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_VERUM(relatio.finis.m == (s64)XII);

    /* volumen ALIUD cum eadem replica (ut plagula vetus manu
     * reposita quae deinde aliter crevit): XIV acta alia */
    sprintf(via, "%s.alienum.volumen", orbis.opus);
    alienum = arca_volumen_condere(p, via, volumen_replica(v));
    CREDO_NECESSE_NON_NIHIL(alienum);
    per (k = ZEPHYRUM; k < XIV; k++)
    {
        CREDO_VERUM(volumen_actum_appendere(alienum, "nota.scripta",
            _lit("{\"alia\":\"historia\"}", p)) > ZEPHYRUM);
    }
    CREDO_VERUM(volumen_seq_ultimum(alienum) == (s64)XIV);

    CREDO_GRADUS("recusatur, nihil ponitur (sine memoria et cum ea)");
    scripturae = orbis.scripturae;
    CREDO_FALSUM(arca_volumen_sigillare(&orbis.situla, alienum, NIHIL,
        &relatio, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("discedit", p));
    CREDO_FALSUM(arca_volumen_sigillare(&orbis.situla, alienum, memoria,
        &relatio, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("discedit", p));
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);

    CREDO_GRADUS("cauda rivi sine actis: retro ad acta itur");
    CREDO_NECESSE(volumen_massam_condere(v, _lit("massa nuda communis",
        p), hex));
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(relatio.finis.k, II);
    CREDO_VERUM(relatio.finis.m == (s64)XII);
    CREDO_NECESSE(volumen_massam_condere(alienum, _lit(
        "massa nuda communis", p), hex));
    scripturae = orbis.scripturae;
    CREDO_FALSUM(arca_volumen_sigillare(&orbis.situla, alienum, NIHIL,
        &relatio, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("discedit", p));
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);

    CREDO_GRADUS("volumen verum pergit");
    CREDO_VERUM(volumen_actum_appendere(v, "nota.scripta", _lit("{}",
        p)) > ZEPHYRUM);
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
        &relatio, &causa, p));
    CREDO_AEQUALIS_I32(relatio.segmenta, I);
    CREDO_AEQUALIS_I32(relatio.finis.k, III);
    (vacuum)filum_delere(memoria);
    volumen_claudere(alienum);
    _volumen_delere(via);
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== I1, I4: fons vitiosus ante segmentum recusatur ===== */
interior vacuum
_sectio_fons_vitiosus (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
      ArcaOrbis  alter;
        Volumen* v;
    ArcaRelatio  relatio;
         chorda  causa;
            Xar* segmenta;

    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    CREDO_NECESSE(arca_orbis_creare(&alter, p));

    CREDO_GRADUS("massa cuius contentum sigillo non congruit");
    v = arca_orbis_volumen(p, X, III);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_NECESSE(scrinium_exsequi(volumen_scrinium(v),
        "UPDATE massae SET contentum = x'00' WHERE rowid = 2"));
    CREDO_FALSUM(arca_volumen_sigillare(&orbis.situla, v, NIHIL,
        &relatio, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("sigillo suo non congruit", p));
    segmenta = arca_situla_segmenta(&orbis.situla, volumen_replica(v),
        volumen_replica(v), &causa, p);
    CREDO_NECESSE_NON_NIHIL(segmenta);
    CREDO_AEQUALIS_I32((i32)xar_numerus(segmenta), ZEPHYRUM);
    /* nec massa mutata sub nomine sigilli sui in situla est */
    CREDO_VERUM(orbis.simulacrum->numerus <= II);
    volumen_claudere(v);

    CREDO_GRADUS("lacuna in ordine massarum");
    v = arca_orbis_volumen(p, X, III);
    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_NECESSE(scrinium_exsequi(volumen_scrinium(v),
        "DELETE FROM plagulae WHERE sigillum = (SELECT sigillum FROM"
        " massae WHERE rowid = 2)"));
    CREDO_NECESSE(scrinium_exsequi(volumen_scrinium(v),
        "DELETE FROM massae WHERE rowid = 2"));
    CREDO_FALSUM(arca_volumen_sigillare(&alter.situla, v, NIHIL,
        &relatio, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit("lacunam", p));
    segmenta = arca_situla_segmenta(&alter.situla, volumen_replica(v),
        volumen_replica(v), &causa, p);
    CREDO_NECESSE_NON_NIHIL(segmenta);
    CREDO_AEQUALIS_I32((i32)xar_numerus(segmenta), ZEPHYRUM);
    volumen_claudere(v);
    arca_orbis_claudere(&alter);
    arca_orbis_claudere(&orbis);
}

/* ===== C3: incarnatio nova supra omnes situlae ===== */
interior vacuum
_sectio_incarnatio_supra (
    CredoContextus* c)
{
        Piscina* p = c->piscina;
      ArcaOrbis  orbis;
        Volumen* v;
        Volumen* meta;
    ArcaRelatio  relatio;
      character  via[CCLVI];
         chorda  causa;
         chorda  vacua;
         chorda  incarnatio;
            Xar* incarnationes;
            i32  scripturae;

    _vacuare_chordam(&vacua);
    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    v = arca_orbis_volumen(p, X, II);
    CREDO_NECESSE_NON_NIHIL(v);
    /* incarnatio cuius tempus horologium huius machinae superat
     * (ut restitutio in machina cuius horologium retro est) */
    CREDO_NECESSE(_incarnationem_ponere(v, INCARNATIO_FUTURA, p));
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, NIHIL,
        &relatio, &causa, p));

    CREDO_GRADUS("restitutio: incarnatio nova supra omnes situlae");
    sprintf(via, "%s.restitutum.volumen", orbis.opus);
    CREDO_NECESSE(arca_volumen_restituere(&orbis.situla,
        volumen_replica(v), vacua, via, &relatio, &causa, p));
    meta = volumen_aperire(p, via);
    CREDO_NECESSE_NON_NIHIL(meta);
    incarnatio = arca_volumen_incarnatio(meta, p);
    CREDO_NECESSE(incarnatio.mensura == XXVI);
    CREDO_VERUM(memcmp(incarnatio.datum, INCARNATIO_FUTURA, XXVI)
        > ZEPHYRUM);

    CREDO_GRADUS("rivus vacuus sub incarnatione vetustiore recusatur");
    CREDO_NECESSE(_incarnationem_ponere(v, INCARNATIO_PRISCA, p));
    scripturae = orbis.scripturae;
    CREDO_FALSUM(arca_volumen_sigillare(&orbis.situla, v, NIHIL,
        &relatio, &causa, p));
    CREDO_CHORDA_CONTINET(causa, _lit(INCARNATIO_FUTURA, p));
    CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);

    CREDO_GRADUS("volumen restitutum sigillat et novissimum est");
    CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, meta, NIHIL,
        &relatio, &causa, p));
    incarnationes = arca_situla_incarnationes(&orbis.situla,
        volumen_replica(v), &causa, p);
    CREDO_NECESSE(incarnationes && xar_numerus(incarnationes) == II);
    CREDO_VERUM(chorda_aequalis(*(chorda*)xar_obtinere(incarnationes,
        I), incarnatio));
    volumen_claudere(meta);
    _volumen_delere(via);
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}

/* ===== I1: imago laesa; segmenta sola iussu ===== */
interior vacuum
_sectio_sine_imagine (
    CredoContextus* c)
{
           Piscina* p = c->piscina;
         ArcaOrbis  orbis;
           Volumen* v;
           Volumen* meta;
       ArcaRelatio  relatio;
    ArcaInscriptio* imago;
         character  via[CCLVI];
            chorda  causa;
            chorda  vacua;
            chorda  titulus;
               Xar* imagines;

    _vacuare_chordam(&vacua);
    CREDO_NECESSE(arca_orbis_creare(&orbis, p));
    v = _mundus(&orbis, p);
    CREDO_NECESSE_NON_NIHIL(v);
    sprintf(via, "%s.restitutum.volumen", orbis.opus);
    imagines = arca_situla_imagines(&orbis.situla, volumen_replica(v),
        volumen_replica(v), &causa, p);
    CREDO_NECESSE(imagines && xar_numerus(imagines) == II);
    imago    = (ArcaInscriptio*)xar_obtinere(imagines, I);
    titulus  = arca_titulus_imaginis(_lit(ARCA_ORBIS_ARCA, p),
        volumen_replica(v), volumen_replica(v), imago->terminus.m,
        imago->terminus.b, p);
    _octetum_mutare(&orbis, titulus, p);

    CREDO_GRADUS("ordinaria: imago laesa recusatio est");
    CREDO_FALSUM(arca_volumen_restituere(&orbis.situla, volumen_replica(
        v), vacua, via, &relatio, &causa, p));
    CREDO_VERUM(_nihil_relictum(via));

    CREDO_GRADUS("sine imagine: ex segmentis solis, fonti aequale");
    memset(&relatio, 0x55, magnitudo(relatio));
    CREDO_NECESSE(arca_volumen_restituere_sine_imagine(&orbis.situla,
        volumen_replica(v), vacua, via, &relatio, &causa, p));
    CREDO_FALSUM(relatio.imago);
    CREDO_AEQUALIS_I32(relatio.segmenta, III);
    meta = volumen_aperire(p, via);
    CREDO_NECESSE_NON_NIHIL(meta);
    _volumina_aequalia(c, v, meta, ZEPHYRUM, p);
    volumen_claudere(meta);
    _volumen_delere(via);
    volumen_claudere(v);
    arca_orbis_claudere(&orbis);
}


hic_manens constans CredoSectio SECTIONES[] = {
    { "prima sigillatio et nihil novi", _sectio_prima, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "sine memoria", _sectio_sine_memoria, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "limites", _sectio_limites, NIHIL, NIHIL, NIHIL, NIHIL },
    { "massa sine acto", _sectio_massa_sine_acto, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "ruina in quoque gradu", _sectio_ruina, NIHIL, NIHIL, "gravis",
        NIHIL },
    { "scriptor vivus", _sectio_scriptor_vivus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "memoria finita", _sectio_memoria_finita, NIHIL, NIHIL, "gravis",
        NIHIL },
    { "volumen solum lectum", _sectio_solum_lectum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "imago iterata et incarnatio nova", _sectio_imago_et_incarnatio,
        NIHIL, NIHIL, NIHIL, NIHIL },
    { "restitutio tota", _sectio_restitutio_tota, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "incarnatio nominata", _sectio_incarnationes, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "situla laesa", _sectio_situla_laesa, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "meta exsistens et fines", _sectio_meta_et_fines, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "verificatio sana", _sectio_verificatio_sana, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "obiectum absens et lacuna", _sectio_verificatio_absentia, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "obiectum mutatum", _sectio_verificatio_mutata, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "acta comparata", _sectio_acta_comparata, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "restitutio per orbem", _sectio_restitutio_per_orbem, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "massae ultra limitem segmenti", _sectio_massae_ultra_limitem,
        NIHIL, NIHIL, "gravis", NIHIL },
    { "volumen a rivo discedens", _sectio_volumen_discedens, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "fons vitiosus", _sectio_fons_vitiosus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "incarnatio supra omnes", _sectio_incarnatio_supra, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "restitutio sine imagine", _sectio_sine_imagine, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("arca", SECTIONES);
}
