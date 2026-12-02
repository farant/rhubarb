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
#include "credo.h"
#include "arca_anulus.h"
#include "arca_forma.h"
#include "arca_segmentum.h"
#include "arca_volumen.h"
#include "arca_situla.h"
#include "arca.h"
#include "arca_orbis.h"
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

    CREDO_GRADUS("nihil novi: nulla scriptio, enumeratio una");
    {
        i32 scripturae  = orbis.scripturae;
        i32 lectiones   = orbis.lectiones;

        memset(&relatio, 0x55, magnitudo(relatio));
        CREDO_NECESSE(arca_volumen_sigillare(&orbis.situla, v, memoria,
            &relatio, &causa, p));
        CREDO_AEQUALIS_I32(orbis.scripturae, scripturae);
        CREDO_AEQUALIS_I32(orbis.lectiones - lectiones, I);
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
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("arca", SECTIONES);
}
