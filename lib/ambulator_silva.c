/* ambulator_silva.c - species arborum ambulatoris; caput
 * include/ambulator_silva.h */

#include "ambulator_silva.h"
#include "genitor_acer.h"
#include "genitor_betula.h"
#include "genitor_conifera.h"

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


/* ==================================================
 * Tabula
 *
 * Ordo: titulus, ex; lata, nuda_hieme, procul, folium, varium;
 * turmae semen, sors, unda, infra, supra; favor: basis, densitas,
 * altum, humidum, ora; aqua supra, infra; area nova, vetus; sedes.
 * Deinde genitor, aetates, gradus, seminis passus et initium,
 * truncus, aptare.
 * ================================================== */

#define DOMINANS(f)    { TERRENUM_FORMULA_##f, \
    TERRENUM_CRESCIT_DOMINANS, 0.0f }
#define PARS(f, n)     { TERRENUM_FORMULA_##f, \
    TERRENUM_CRESCIT_PARS, n }

constans ArboretumSpecies AMBULATOR_SPECIES[] = {
    /* PINUS STROBUS: solum siccum, loca humilia et aperta */
    { { "pinus", NIHIL,
        FALSUM, FALSUM, VERUM, 0, FALSUM,
        0, 0, 60.0f, -0.4f, 0.4f,
        1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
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
        0.0f, 0.0f,
        0.0f, 0.0f,
        { PARS(PINETUM, 0.40f), PARS(LUCUS, 0.55f),
          PARS(PRATUM, 0.10f), PARS(SAXETUM, 0.40f),
          PARS(SILVA_ALTA, 0.40f), PARS(ULIGO, 0.50f) } },
      genitor_betula_lutea, X, I, XLI, VII,
      { 0.0f, 0.0f }, _luteam_aptare }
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
