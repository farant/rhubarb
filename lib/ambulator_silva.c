/* ambulator_silva.c - species arborum ambulatoris; caput
 * include/ambulator_silva.h */

#include "ambulator_silva.h"
#include "genitor_acer.h"
#include "genitor_hedera.h"
#include "genitor_latifolia.h"
#include "genitor_betula.h"
#include "genitor_conifera.h"
#include "genitor_culmus.h"
#include "genitor_cupressus.h"
#include "genitor_filix.h"
#include "genitor_frutex.h"

/* forma una luteae (aetate provecta) SUPER SAXUM nata est */
#define FORMA_IN_SAXO    VII
#define SAXI_OBSTACULUM  0.95f    /* radius saxi cum radicibus */


/* ==================================================
 * Formae: petitio ex aetate et apertura
 * ================================================== */

interior vacuum
_ponere (
         ArboretumForma* f,
     constans character* titulus,
                    f32  valor)
{
    (vacuum)genitor_valorem_ponere(f->genitor, &f->petitio,
        genitor_parametrum_invenire(f->genitor, titulus), valor);
}

/* quod betulis ambabus commune est */
interior vacuum
_betulam_figurare (
    ArboretumForma* f)
{
    i32 k = f->index;

    _ponere(f, "inclinatio", 2.0f + (f32)((k * VII) % XI));
    _ponere(f, "curvatura", 0.15f + 0.07f * (f32)((k * III) % VII));
    _ponere(f, "rami", 6.0f + 13.0f * f->aetas);
    _ponere(f, "coma_initium", 0.26f + 0.22f * f->aetas);
}

interior f32
_betulam_aptare (
    ArboretumForma* f)
{
    f32 aetas       = f->aetas;
    f32 crassitudo  = 0.10f + 0.28f * aetas * aetas + 0.04f * aetas;
    i32 k           = f->index;

    _ponere(f, "altitudo", 5.0f + 10.5f * aetas);
    _ponere(f, "crassitudo", crassitudo);
    /* veteres interdum pluribus truncis */
    _ponere(f, "trunci",
        k % IV == III ? 2.0f + (f32)(k / VII) : 1.0f);
    _betulam_figurare(f);
    _ponere(f, "folia_densitas", 2.0f + 2.0f * aetas);
    redde crassitudo;
}

/* lutea: altior, crassior, furcata */
interior f32
_luteam_aptare (
    ArboretumForma* f)
{
    f32 aetas       = f->aetas;
    f32 crassitudo  = 0.14f + 0.34f * aetas * aetas + 0.05f * aetas;
    i32 k           = f->index;
    b32 in_saxo     = k == FORMA_IN_SAXO && genitor_betula_in_saxo();

    si (in_saxo)
    {
        /* genitor alter, claves eaedem */
        i32 semen        = f->petitio.semen;
        f32 tempus_anni  = f->petitio.tempus_anni;

        f->genitor = genitor_betula_in_saxo();
        genitor_petitio_ordinaria(f->genitor, &f->petitio);
        f->petitio.semen        = semen;
        f->petitio.tempus_anni  = tempus_anni;
    }
    _ponere(f, "altitudo", 6.0f + 11.5f * aetas);
    _ponere(f, "crassitudo", crassitudo);
    _ponere(f, "trunci", k % V == IV ? 2.0f : 1.0f);
    _betulam_figurare(f);
    _ponere(f, "folia_densitas", 2.0f + 1.0f * aetas);
    /* iuvenes minus furcantur */
    _ponere(f, "furcae", 0.35f + 0.5f * aetas);
    /* tertia quaeque in radicibus grallatoriis stat */
    si (k % III == II)
    {
        f32 radicum_altitudo = 0.5f + 0.9f * aetas;

        _ponere(f, "grallae", radicum_altitudo);
        crassitudo += 0.35f * radicum_altitudo;
    }
    /* obstaculum: saxum totum, cylindrus unus */
    redde in_saxo ? SAXI_OBSTACULUM : crassitudo;
}

interior f32
_acer_aptare (
    ArboretumForma* f)
{
    GenitorAcerMensurae mensurae;

    _ponere(f, "aetas", f->aetas);
    _ponere(f, "apertura", f->apertura);
    genitor_acer_mensurae(&f->petitio, &mensurae);
    redde mensurae.radius_trunci;
}

interior f32
_phyllitidem_aptare (
    ArboretumForma* f)
{
    _ponere(f, "altitudo", 1.0f + 0.5f * f->aetas);
    _ponere(f, "frondes", 6.0f + 6.0f * f->aetas);
    redde 0.0f;
}

interior f32
_hederam_aptare (
    ArboretumForma* f)
{
    _ponere(f, "latitudo", 0.7f + 0.6f * f->aetas);
    _ponere(f, "rami", 6.0f + 4.0f * f->aetas);
    redde 0.0f;
}

interior f32
_castaneam_aptare (
    ArboretumForma* f)
{
    GenitorLatifoliaMensurae mensurae;

    _ponere(f, "aetas", f->aetas);
    _ponere(f, "apertura", f->apertura);
    genitor_castanea_mensurae(&f->petitio, &mensurae);
    redde mensurae.radius_trunci;
}

interior f32
_ilicem_aptare (
    ArboretumForma* f)
{
    GenitorLatifoliaMensurae mensurae;

    _ponere(f, "aetas", f->aetas);
    _ponere(f, "apertura", f->apertura);
    genitor_ilex_mensurae(&f->petitio, &mensurae);
    redde mensurae.radius_trunci;
}

interior f32
_pineam_aptare (
    ArboretumForma* f)
{
    GenitorLatifoliaMensurae mensurae;

    _ponere(f, "aetas", f->aetas);
    _ponere(f, "apertura", f->apertura);
    genitor_pinea_mensurae(&f->petitio, &mensurae);
    redde mensurae.radius_trunci;
}

interior f32
_cupressum_aptare (
    ArboretumForma* f)
{
    _ponere(f, "aetas", 0.2f + 0.8f * f->aetas);
    _ponere(f, "apertura", f->apertura);
    _ponere(f, "latitudo", 0.85f + 0.1f * (f32)(f->index % IV));
    /* coma ipsa a solo fere surgit: columna tota solida */
    redde 0.45f + 0.35f * f->aetas;
}

interior f32
_genistam_aptare (
    ArboretumForma* f)
{
    _ponere(f, "aetas", 0.2f + 0.8f * f->aetas);
    redde 0.0f;
}

/* frutex: corpus transitur */
interior f32
_corylum_aptare (
    ArboretumForma* f)
{
    _ponere(f, "aetas", 0.15f + 0.85f * f->aetas);
    _ponere(f, "trunci", 3.0f + (f32)(f->index % III));
    redde 0.0f;
}

/* fagus, fraxinus, tilia: aetas et apertura omnia dant */
interior f32
_fagum_aptare (
    ArboretumForma* f)
{
    GenitorLatifoliaMensurae mensurae;

    _ponere(f, "aetas", f->aetas);
    _ponere(f, "apertura", f->apertura);
    genitor_fagus_mensurae(&f->petitio, &mensurae);
    redde mensurae.radius_trunci;
}

interior f32
_fraxinum_aptare (
    ArboretumForma* f)
{
    GenitorLatifoliaMensurae mensurae;

    _ponere(f, "aetas", f->aetas);
    _ponere(f, "apertura", f->apertura);
    genitor_fraxinus_mensurae(&f->petitio, &mensurae);
    redde mensurae.radius_trunci;
}

interior f32
_tiliam_aptare (
    ArboretumForma* f)
{
    GenitorLatifoliaMensurae mensurae;

    _ponere(f, "aetas", f->aetas);
    _ponere(f, "apertura", f->apertura);
    _ponere(f, "trunci", 1.0f + (f32)(f->index % III));
    genitor_tilia_mensurae(&f->petitio, &mensurae);
    redde mensurae.radius_trunci;
}

interior f32
_piceam_aptare (
    ArboretumForma* f)
{
    GenitorConiferaMensurae mensurae;

    _ponere(f, "aetas", f->aetas);
    _ponere(f, "apertura", f->apertura);
    genitor_picea_mensurae(&f->petitio, &mensurae);
    redde mensurae.radius_trunci;
}

interior f32
_pinum_aptare (
    ArboretumForma* f)
{
    GenitorConiferaMensurae mensurae;

    _ponere(f, "aetas", f->aetas);
    _ponere(f, "apertura", f->apertura);
    genitor_pinus_mensurae(&f->petitio, &mensurae);
    redde mensurae.radius_trunci;
}

interior f32
_abietem_aptare (
    ArboretumForma* f)
{
    GenitorConiferaMensurae mensurae;

    _ponere(f, "aetas", f->aetas);
    _ponere(f, "apertura", f->apertura);
    genitor_abies_mensurae(&f->petitio, &mensurae);
    redde mensurae.radius_trunci;
}

/* abies supra limitem silvae: gradus primus arbor curva quae vexillum
 * fert, secundus tapes humilis quem persona transit */
interior f32
_abietem_curvam_aptare (
    ArboretumForma* f)
{
    GenitorConiferaMensurae mensurae;

    f->ventosa = VERUM;
    _ponere(f, "aetas", 0.35f + 0.5f * f->aetas);
    _ponere(f, "apertura", 1.0f);
    _ponere(f, "ventus", 1.0f - 0.4f * f->aetas);
    genitor_abies_mensurae(&f->petitio, &mensurae);
    redde f->aetas < 0.5f ? 0.0f : mensurae.radius_trunci;
}

interior f32
_ammophilam_aptare (
    ArboretumForma* f)
{
    f->ventosa = VERUM;
    _ponere(f, "altitudo", 0.8f + 0.5f * f->aetas);
    _ponere(f, "folia", 34.0f + 26.0f * f->aetas);
    _ponere(f, "diffusio", 1.2f + 0.8f * f->aetas);
    _ponere(f, "ventus", 0.45f);
    redde 0.0f;
}

interior f32
_typham_aptare (
    ArboretumForma* f)
{
    _ponere(f, "altitudo", 0.8f + 0.35f * f->aetas);
    _ponere(f, "folia", 26.0f + 20.0f * f->aetas);
    _ponere(f, "diffusio", 1.4f + 0.9f * f->aetas);
    redde 0.0f;
}

/* frutex prati et ripae */
interior f32
_vaccinium_aptare (
    ArboretumForma* f)
{
    _ponere(f, "statura", 0.45f + 0.5f * f->aetas);
    redde 0.0f;
}

interior f32
_athyrium_aptare (
    ArboretumForma* f)
{
    _ponere(f, "altitudo", 0.75f + 0.45f * f->aetas);
    _ponere(f, "frondes", 6.0f + 6.0f * f->aetas);
    _ponere(f, "patentia", 0.25f + 0.05f * (f32)((f->index * III)
        % V));
    redde 0.0f;
}

interior f32
_polystichum_aptare (
    ArboretumForma* f)
{
    _ponere(f, "altitudo", 0.70f + 0.45f * f->aetas);
    _ponere(f, "frondes", 7.0f + 7.0f * f->aetas);
    redde 0.0f;
}

/* tapes montanus */
interior f32
_vaccinium_montanum_aptare (
    ArboretumForma* f)
{
    _ponere(f, "statura", 0.22f * f->aetas);
    _ponere(f, "latitudo", 1.0f + 0.5f * f->aetas);
    redde 0.0f;
}


/* ==================================================
 * Tabula
 *
 * Ordo: titulus, ex; lata, nuda_hieme, procul, folium, varium;
 * turmae semen, sors, unda, infra, supra; favor: basis, densitas,
 * altum, humidum, ora; in schisto, in granito, petram poscit;
 * aqua supra, infra; area nova, vetus; sedes. Deinde genitor, aetates,
 * gradus, seminis passus et initium, truncus, aptare.
 * ================================================== */

#define DOMINANS(f)    { TERRENUM_FORMULA_##f, \
    TERRENUM_CRESCIT_DOMINANS, 0.0f }
#define PARS(f, n)     { TERRENUM_FORMULA_##f, \
    TERRENUM_CRESCIT_PARS, n }
#define COPIA(f, n)    { TERRENUM_FORMULA_##f, \
    TERRENUM_CRESCIT_COPIA, n }

constans ArboretumSpecies AMBULATOR_SPECIES[] = {
    /* PINUS STROBUS: solum siccum, loca humilia et aperta */
    { { "pinus", NIHIL,
        FALSUM, FALSUM, VERUM, 0, FALSUM,
        0, 0, 60.0f, -0.4f, 0.4f,
        1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_NIHIL, -0.7f, 0.2f,
        0.0f, NIHIL,
        0.0f, 0.0f,
        0.45f, 0.0f,
        { DOMINANS(PINETUM), DOMINANS(LUCUS), DOMINANS(PRATUM),
          DOMINANS(SAXETUM), DOMINANS(SILVA_ALTA) } },
      genitor_pinus, VIII, II, XLIII, XIII,
      { 0.0f, 0.0f }, _pinum_aptare },

    /* BETULA alba: locum apertum prima occupat, in turmis et magis
     * in ora silvae; in palude sola */
    { { "betula", "pinus",
        VERUM, VERUM, VERUM, 0, FALSUM,
        6000, VIII, 55.0f, -0.35f, 0.45f,
        1.0f, 0.0f, 0.0f, 0.0f, 0.8f,
        2.5f, 0.0f, TERRENUM_POSCIT_NIHIL, 4.0f, -0.4f,
        -1.0f, NIHIL,
        0.0f, 0.0f,
        0.55f, 0.25f,
        { PARS(PINETUM, 0.18f), PARS(LUCUS, 0.22f),
          PARS(PRATUM, 0.75f), PARS(SAXETUM, 0.18f),
          PARS(SILVA_ALTA, 0.06f), DOMINANS(ULIGO),
          DOMINANS(PALUS), DOMINANS(TUMULUS) } },
      genitor_betula, X, I, XLI, VII,
      { 0.0f, 0.0f }, _betulam_aptare },

    /* ACER SACCHARUM: umbram fert, silvam interiorem tenet; in solo
     * madido non crescit */
    { { "acer", "betula",
        VERUM, VERUM, VERUM, II, VERUM,
        8000, X, 70.0f, -0.4f, 0.4f,
        0.45f, 0.75f, 0.0f, 0.0f, 0.0f,
        0.5f, -0.5f, TERRENUM_POSCIT_NIHIL, 1.0f, -0.8f,
        -1.0f, NIHIL,
        0.0f, 0.0f,
        0.0f, 0.45f,
        { PARS(PINETUM, 0.5f), PARS(LUCUS, 0.92f),
          PARS(PRATUM, 0.2f), PARS(SAXETUM, 0.5f),
          PARS(SILVA_ALTA, 0.5f) } },
      genitor_acer, VIII, II, XXXVII, XI,
      { 0.0f, 0.0f }, _acer_aptare },

    /* PICEA RUBENS: loca alta, frigida, silva densa */
    { { "picea", "pinus",
        FALSUM, FALSUM, VERUM, 0, FALSUM,
        9000, XI, 90.0f, -0.4f, 0.4f,
        0.35f, 0.45f, 0.45f, 0.0f, 0.0f,
        -0.6f, 0.5f, TERRENUM_POSCIT_NIHIL, -1.0f, -0.9f,
        -1.0f, NIHIL,
        0.0f, 0.0f,
        0.0f, 0.30f,
        { PARS(PINETUM, 0.6f), PARS(LUCUS, 0.85f),
          PARS(PRATUM, 0.25f), PARS(SAXETUM, 0.6f),
          PARS(SILVA_ALTA, 0.92f) } },
      genitor_picea, VIII, II, XLIII, 316,
      { 0.0f, 0.0f }, _piceam_aptare },

    /* BETULA LUTEA: silvam densam et loca humida tenet; alba oram et
     * aperta */
    { { "betula_lutea", "betula",
        VERUM, VERUM, VERUM, I, FALSUM,
        10000, XII, 80.0f, -0.4f, 0.4f,
        0.25f, 0.6f, 0.0f, 0.5f, 0.0f,
        2.5f, -0.4f, TERRENUM_POSCIT_NIHIL, -0.3f, -0.9f,
        -1.0f, NIHIL,
        0.0f, 0.0f,
        0.0f, 0.0f,
        { PARS(PINETUM, 0.40f), PARS(LUCUS, 0.55f),
          PARS(PRATUM, 0.10f), PARS(SAXETUM, 0.40f),
          PARS(SILVA_ALTA, 0.40f), PARS(ULIGO, 0.50f) } },
      genitor_betula_lutea, X, I, XLI, VII,
      { 0.0f, 0.0f }, _luteam_aptare },

    /* ABIES BALSAMEA: cum picea in silva montana, rara infra */
    { { "abies", "picea",
        FALSUM, FALSUM, VERUM, 0, FALSUM,
        0, 0, 70.0f, -0.4f, 0.4f,
        0.5f, 0.2f, 0.3f, 0.2f, 0.0f,
        -0.4f, 0.2f, TERRENUM_POSCIT_NIHIL, -1.0f, -1.0f,
        -1.0f, NIHIL,
        0.0f, 0.0f,
        0.0f, 0.15f,
        { PARS(SILVA_ALTA, 0.65f), PARS(PINETUM, 0.2f),
          PARS(LUCUS, 0.2f), PARS(ULIGO, 0.3f) } },
      genitor_abies, VIII, II, XLVII, XIX,
      { 0.0f, 0.0f }, _abietem_aptare },

    /* eadem vento curvata: insulae humiles in prato alpino */
    { { "abies_curva", NIHIL,
        FALSUM, FALSUM, FALSUM, 0, FALSUM,
        0, 0, 26.0f, -0.1f, 0.6f,
        1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_NIHIL, 0.0f, 0.0f,
        0.0f, NIHIL,
        0.0f, 0.0f,
        0.0f, 0.0f,
        { COPIA(ALPINA, 0.16f), COPIA(RUPES, 0.03f) } },
      genitor_abies, VIII, I, XXXI, V,
      { 0.0f, 0.0f }, _abietem_curvam_aptare },

    /* AMMOPHILA: harena sicca litoris, in caespitibus */
    { { "ammophila", NIHIL,
        FALSUM, VERUM, FALSUM, 0, FALSUM,
        0, 0, 18.0f, -0.35f, 0.45f,
        1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_NIHIL, 0.0f, 0.0f,
        0.0f, NIHIL,
        0.7f, 200.0f,
        0.0f, 0.0f,
        { COPIA(LITUS, 0.42f) } },
      genitor_ammophila, VI, I, XXIX, III,
      { 0.0f, 0.0f }, _ammophilam_aptare },

    /* TYPHA: in vado et in ora aquae dulcis */
    { { "typha", NIHIL,
        FALSUM, VERUM, FALSUM, 0, FALSUM,
        0, 0, 20.0f, -0.4f, 0.4f,
        1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_NIHIL, 0.0f, 0.0f,
        0.0f, NIHIL,
        -0.7f, 0.25f,
        0.0f, 0.0f,
        { COPIA(PALUS, 0.45f), COPIA(HARUNDINETUM, 0.3f),
          COPIA(STAGNUM, 0.35f), COPIA(ULIGO, 0.4f),
          COPIA(PRATUM, 0.2f) } },
      genitor_typha, VI, I, XXIII, IX,
      { 0.0f, 0.0f }, _typham_aptare },

    /* VACCINIUM: frutex prati, oras silvae et paludis amat */
    { { "vaccinium", NIHIL,
        VERUM, VERUM, FALSUM, 0, FALSUM,
        0, 0, 25.0f, -0.4f, 0.4f,
        1.0f, 0.0f, 0.0f, 0.5f, 0.0f,
        -0.6f, 1.0f, TERRENUM_POSCIT_NIHIL, -0.8f, -0.6f,
        -1.0f, NIHIL,
        0.3f, 200.0f,
        0.0f, 0.0f,
        { COPIA(PRATUM, 0.06f), COPIA(PALUS, 0.08f),
          COPIA(ULIGO, 0.12f), COPIA(TUMULUS, 0.12f),
          COPIA(PINETUM, 0.02f) } },
      genitor_vaccinium, VI, I, XXXVII, XV,
      { 0.0f, 0.0f }, _vaccinium_aptare },

    /* idem humile: tapes inter saxa montis */
    { { "vaccinium_montanum", NIHIL,
        VERUM, VERUM, FALSUM, 0, FALSUM,
        0, 0, 22.0f, -0.4f, 0.4f,
        1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, 0.6f, TERRENUM_POSCIT_NIHIL, -0.8f, -0.6f,
        -1.0f, NIHIL,
        0.5f, 200.0f,
        0.0f, 0.0f,
        { COPIA(ALPINA, 0.22f), COPIA(SAXETUM, 0.08f),
          COPIA(RUPES, 0.05f), COPIA(SILVA_ALTA, 0.04f) } },
      genitor_vaccinium, VI, I, XLI, XXV,
      { 0.0f, 0.0f }, _vaccinium_montanum_aptare },

    /* ATHYRIUM: filix alta sub arboribus latis, solum udum et
     * pingue amat */
    { { "athyrium", NIHIL,
        FALSUM, VERUM, FALSUM, 0, FALSUM,
        0, 0, 16.0f, -0.35f, 0.45f,
        0.1f, 0.8f, 0.0f, 0.5f, 0.0f,
        1.5f, -0.6f, TERRENUM_POSCIT_PETRAM, 0.2f, -1.0f,
        0.0f, NIHIL,
        0.4f, 200.0f,
        0.0f, 0.0f,
        { COPIA(LUCUS, 0.45f), COPIA(PINETUM, 0.30f),
          COPIA(ULIGO, 0.40f), COPIA(SILVA_ALTA, 0.25f),
          COPIA(PRATUM, 0.04f) } },
      genitor_athyrium, VI, I, XXIX, XXI,
      { 0.0f, 0.0f }, _athyrium_aptare },

    /* POLYSTICHUM: filix semper viridis inter saxa et in clivis */
    { { "polystichum", NIHIL,
        FALSUM, FALSUM, FALSUM, 0, FALSUM,
        0, 0, 20.0f, -0.4f, 0.4f,
        0.4f, 0.6f, 0.0f, 0.0f, 0.0f,
        1.2f, -0.6f, TERRENUM_POSCIT_PETRAM, 0.2f, -0.9f,
        -0.5f, NIHIL,
        0.8f, 200.0f,
        0.0f, 0.0f,
        { COPIA(SAXETUM, 0.09f), COPIA(PINETUM, 0.14f),
          COPIA(LUCUS, 0.20f), COPIA(SILVA_ALTA, 0.12f),
          COPIA(RUPES, 0.05f) } },
      genitor_polystichum, VI, I, XXXI, XXVII,
      { 0.0f, 0.0f }, _polystichum_aptare },

    /* FAGUS: umbram fert ut acer, cum quo crescit */
    { { "fagus", "acer",
        FALSUM, VERUM, VERUM, 0, FALSUM,
        9000, XI, 65.0f, -0.4f, 0.4f,
        0.4f, 0.7f, 0.0f, 0.0f, 0.0f,
        0.3f, -0.3f, TERRENUM_POSCIT_PETRAM, 1.6f, -1.0f,
        -0.2f, "pinus",
        0.0f, 0.0f,
        0.0f, 0.0f,
        { PARS(PINETUM, 0.32f), PARS(LUCUS, 0.35f),
          PARS(PRATUM, 0.10f), PARS(SAXETUM, 0.25f),
          PARS(SILVA_ALTA, 0.30f) } },
      genitor_fagus, VIII, II, XLI, XXIX,
      { 0.0f, 0.0f }, _fagum_aptare },

    /* FRAXINUS: solum pingue et udum, supra schistum solum */
    { { "fraxinus", "acer",
        FALSUM, VERUM, VERUM, 0, FALSUM,
        0, 0, 75.0f, -0.4f, 0.4f,
        0.6f, 0.2f, 0.0f, 0.5f, 0.0f,
        0.5f, -1.0f, TERRENUM_POSCIT_PETRAM, 0.2f, -0.6f,
        -1.0f, NIHIL,
        0.0f, 0.0f,
        0.0f, 0.0f,
        { PARS(PINETUM, 0.18f), PARS(LUCUS, 0.20f),
          PARS(PRATUM, 0.20f), PARS(SAXETUM, 0.12f) } },
      genitor_fraxinus, VIII, II, XXXI, XXXIII,
      { 0.0f, 0.0f }, _fraxinum_aptare },

    /* TILIA: eadem loca, rarior, in turmis */
    { { "tilia", "acer",
        FALSUM, VERUM, VERUM, 0, FALSUM,
        7000, IX, 60.0f, -0.4f, 0.4f,
        0.5f, 0.5f, 0.0f, 0.2f, 0.0f,
        0.5f, -1.0f, TERRENUM_POSCIT_PETRAM, 0.2f, -0.8f,
        -1.0f, NIHIL,
        0.0f, 0.0f,
        0.0f, 0.0f,
        { PARS(PINETUM, 0.12f), PARS(LUCUS, 0.18f),
          PARS(SAXETUM, 0.10f) } },
      genitor_tilia, VIII, II, XXXVII, XXXV,
      { 0.0f, 0.0f }, _tiliam_aptare },

    /* CORYLUS: frutex multorum caulium sub fagis et in ora earum */
    { { "corylus", NIHIL,
        VERUM, VERUM, FALSUM, 0, FALSUM,
        0, 0, 30.0f, -0.35f, 0.45f,
        0.7f, 0.3f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_TOFUM, 0.6f, -0.95f,
        0.0f, NIHIL,
        0.3f, 200.0f,
        0.0f, 0.0f,
        { COPIA(PINETUM, 0.055f), COPIA(LUCUS, 0.07f),
          COPIA(PRATUM, 0.04f), COPIA(SAXETUM, 0.04f) } },
      genitor_corylus, VI, I, XXXI, XXXIX,
      { 0.0f, 0.0f }, _corylum_aptare },

    /* PHYLLITIS: filix indivisa; vallis clausas et umbram poscit */
    { { "phyllitis", NIHIL,
        FALSUM, FALSUM, FALSUM, 0, FALSUM,
        0, 0, 14.0f, -0.35f, 0.45f,
        0.2f, 0.2f, 0.0f, 0.8f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_TOFUM, 0.6f, -1.0f,
        0.0f, NIHIL,
        0.2f, 200.0f,
        0.0f, 0.0f,
        { COPIA(PINETUM, 0.60f), COPIA(LUCUS, 0.65f),
          COPIA(PRATUM, 0.20f), COPIA(SAXETUM, 0.40f) } },
      genitor_phyllitis, VI, I, XXIX, XLI,
      { 0.0f, 0.0f }, _phyllitidem_aptare },

    /* HEDERA: tapes sub arboribus et ad pedem parietum; in ipsis
     * parietibus terrenum_umor eam ponit */
    { { "hedera", NIHIL,
        FALSUM, FALSUM, FALSUM, 0, FALSUM,
        0, 0, 17.0f, -0.35f, 0.45f,
        0.6f, 0.4f, 0.0f, 0.2f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_TOFUM, 0.1f, -0.9f,
        0.0f, NIHIL,
        0.2f, 200.0f,
        0.0f, 0.0f,
        { COPIA(PINETUM, 0.22f), COPIA(LUCUS, 0.24f),
          COPIA(PRATUM, 0.10f), COPIA(SAXETUM, 0.22f) } },
      genitor_hedera, VI, I, XXXVII, XLIII,
      { 0.0f, 0.0f }, _hederam_aptare },

    { { "castanea", "pinus",
        VERUM, VERUM, VERUM, 0, FALSUM,
        0, 0, 60.0f, -0.4f, 0.4f,
        0.6f, 0.4f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_TOFUM, 0.3f, -0.4f,
        0.3f, NIHIL,
        0.0f, 0.0f,
        0.0f, 0.0f,
        { PARS(PINETUM, 0.35f), PARS(LUCUS, 0.45f),
          PARS(PRATUM, 0.25f), PARS(SAXETUM, 0.20f) } },
      genitor_castanea, VIII, II, XLVII, LIII,
      { 0.0f, 0.0f }, _castaneam_aptare },

    { { "ilex", "pinus",
        VERUM, FALSUM, VERUM, 0, FALSUM,
        0, 0, 50.0f, -0.4f, 0.4f,
        0.7f, 0.5f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_CALOREM, 0.2f, 0.2f,
        0.0f, "betula",
        0.0f, 0.0f,
        0.0f, 0.0f,
        { PARS(PINETUM, 0.45f), PARS(LUCUS, 0.60f),
          PARS(PRATUM, 0.35f), PARS(SAXETUM, 0.45f),
          PARS(ULIGO, 1.0f), PARS(PALUS, 1.0f), PARS(TUMULUS, 1.0f) } },
      genitor_ilex, VIII, I, XLIX, LIX,
      { 0.0f, 0.0f }, _ilicem_aptare },

    { { "cupressus", "pinus",
        FALSUM, FALSUM, VERUM, 0, FALSUM,
        0, 0, 34.0f, -0.2f, 0.5f,
        0.7f, 0.0f, 0.4f, 0.0f, 0.6f,
        0.0f, 0.0f, TERRENUM_POSCIT_CALOREM, -0.8f, 0.6f,
        0.0f, NIHIL,
        0.0f, 0.0f,
        0.0f, 0.0f,
        { PARS(PINETUM, 0.25f), PARS(LUCUS, 0.12f),
          PARS(PRATUM, 0.75f), PARS(SAXETUM, 0.40f) } },
      genitor_cupressus, VI, I, LI, LXI,
      { 0.0f, 0.0f }, _cupressum_aptare },

    { { "pinea", "pinus",
        FALSUM, FALSUM, VERUM, 0, FALSUM,
        0, 0, 60.0f, -3.0f, -2.0f,
        1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_CALOREM, 0.0f, 0.0f,
        0.0f, "betula",
        0.0f, 0.0f,
        0.0f, 0.0f,
        { PARS(PINETUM, 1.0f), PARS(LUCUS, 1.0f),
          PARS(PRATUM, 1.0f), PARS(SAXETUM, 1.0f),
          PARS(ULIGO, 1.0f), PARS(PALUS, 1.0f), PARS(TUMULUS, 1.0f) } },
      genitor_pinea, VIII, I, LV, LXVII,
      { 0.0f, 0.0f }, _pineam_aptare },

    { { "genista", NIHIL,
        VERUM, FALSUM, FALSUM, 0, FALSUM,
        0, 0, 26.0f, -0.3f, 0.45f,
        1.0f, -0.6f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_CALOREM, -1.0f, 1.2f,
        0.0f, NIHIL,
        0.3f, 200.0f,
        0.0f, 0.0f,
        { COPIA(PINETUM, 0.02f), COPIA(PRATUM, 0.032f),
          COPIA(SAXETUM, 0.05f), COPIA(LUCUS, 0.005f) } },
      genitor_genista, VI, I, LVII, LXXI,
      { 0.0f, 0.0f }, _genistam_aptare }
};

constans i32 AMBULATOR_SPECIERUM = (i32)(magnitudo(AMBULATOR_SPECIES)
    / magnitudo(AMBULATOR_SPECIES[ZEPHYRUM]));

TerrenumRegio
ambulator_regio (
    i32 semen,
    i32 plaga)
{
    TerrenumRegio regio = terrenum_regio(semen, plaga);

    (vacuum)arboretum_regioni_dare(AMBULATOR_SPECIES,
        AMBULATOR_SPECIERUM, &regio);
    redde regio;
}
