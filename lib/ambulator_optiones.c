/* ambulator_optiones.c - vide ambulator_optiones.h */

#include "ambulator_optiones.h"
#include "ambulator_mundi.h"
#include "orbis_insula.h"
#include "terrenum_graniti_locus.h"
#include "terrenum_tofi_loca.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define PARTES_MAXIMAE  XXXII
#define OPTIONIS_VIA_MAXIMA  (M - XXXII)   /* titulus plagulae sequitur */

hic_manens constans OptioLudi OPTIONES_FENESTRA[] = {
    { "-fenestra", OPTIO_VEXILLUM,
      offsetof(OptionesFenestrae, in_fenestra),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "an ordinary window" },
    { "-schirmus", OPTIO_NEGATIO,
      offsetof(OptionesFenestrae, in_fenestra),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "the full screen" },
    { "-occulta", OPTIO_MAGNITUDO,
      offsetof(OptionesFenestrae, occulta),
      "64", "8192", NIHIL, "WxH",
      "draw at this size without showing a window" },
    { "-altitudo", OPTIO_LONGUS,
      offsetof(OptionesFenestrae, altitudo),
      "64", "4320", "540", "N",
      "our own pixels from bottom to top" },
    { "-moderamen", OPTIO_LONGUS,
      offsetof(OptionesFenestrae, moderamen),
      "0", "1", NIHIL, "0/1",
      "read the gamepad" },
    { "-limen", OPTIO_TEXTUS,
      offsetof(OptionesFenestrae, via_liminis),
      NIHIL, NIHIL, "tools/ambulator_limen.png", "FILE",
      "the picture shown while the world is made" },
    { "-limen-imago", OPTIO_TEXTUS,
      offsetof(OptionesFenestrae, via_liminis_imaginis),
      NIHIL, NIHIL, NIHIL, "FILE",
      "write that picture as shown" }
};

hic_manens constans OptioLudi OPTIONES_OCULUS[] = {
    { "-liber", OPTIO_VEXILLUM,
      offsetof(OptionesOculi, liber),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "the free camera from the start" },
    { "-gyrus", OPTIO_LONGUS,
      offsetof(OptionesOculi, gyrus),
      "0", "359", NIHIL, "DEGREES",
      "where the free camera looks first" },
    { "-inclinatio", OPTIO_LONGUS,
      offsetof(OptionesOculi, inclinatio),
      "-80", "60", NIHIL, "DEGREES",
      "how far it looks up or down" },
    { "-suspicere", OPTIO_LONGUS,
      offsetof(OptionesOculi, suspicere),
      "0", "90", "0", "DEGREES",
      "look at the sky from above the trees" },
    { "-specula", OPTIO_LONGUS,
      offsetof(OptionesOculi, specula),
      "0", "500", "0", "N",
      "lift the camera by this much" }
};

hic_manens constans OptioLudi OPTIONES_CURSUS[] = {
    { "-secundae", OPTIO_LONGUS,
      offsetof(OptionesCursus, secundae),
      "1", "1000000", NIHIL, "N",
      "end after this many seconds" },
    { "-fumus", OPTIO_LONGUS,
      offsetof(OptionesCursus, fumus),
      "1", "1000000", NIHIL, "N",
      "this many frames without a window" },
    { "-iter", OPTIO_LONGUS,
      offsetof(OptionesCursus, iter),
      "0", "1000", "0", "N",
      "travel at this many units per second" },
    { "-ficta", OPTIO_TEXTUS,
      offsetof(OptionesCursus, ficta),
      NIHIL, NIHIL, NIHIL, "MOVES",
      "a made-up gamepad, or @FILE" },
    { "-passus", OPTIO_LONGUS,
      offsetof(OptionesCursus, passus_ms),
      "0", "100", NIHIL, "MS",
      "fixed time per frame; 0: 16" },
    { "-quadra", OPTIO_LONGUS,
      offsetof(OptionesCursus, quadra),
      "1", "1000000", NIHIL, "N",
      "with -passus: end after this frame" },
    { "-capturae", OPTIO_TEXTUS,
      offsetof(OptionesCursus, capturae),
      NIHIL, NIHIL, NIHIL, "FRAMES",
      "with -passus: frames to write, as 30,60" },
    { "-capturae-via", OPTIO_TEXTUS,
      offsetof(OptionesCursus, capturarum_basis),
      NIHIL, NIHIL, NIHIL, "BASE",
      "with -passus: where to write them" },
    { "-signatura", OPTIO_TEXTUS,
      offsetof(OptionesCursus, via_signaturae),
      NIHIL, NIHIL, NIHIL, "FILE",
      "with -passus: write the checksum of the game" }
};

hic_manens constans OptioLudi OPTIONES_CONSTITUTIO[] = {
    { "-volumen", OPTIO_TEXTUS,
      offsetof(OptionesConstitutionis, via_voluminis),
      NIHIL, NIHIL, NIHIL, "FILE",
      "places and characters" },
    { "-res", OPTIO_TEXTUS,
      offsetof(OptionesConstitutionis, via_rerum),
      NIHIL, NIHIL, NIHIL, "DIR",
      "the asset library" },
    { "-additamentum", OPTIO_SERIES,
      offsetof(OptionesConstitutionis, additamenta),
      NIHIL, NIHIL, NIHIL, "FILE",
      "an add-on; may be given 8 times" },
    { "-editiones", OPTIO_LONGUS,
      offsetof(OptionesConstitutionis, editiones),
      "0", "1", NIHIL, "0/1",
      "read and keep the player's settings" },
    { "-memora", OPTIO_VEXILLUM,
      offsetof(OptionesConstitutionis, memoranda),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "remember the other options and end" }
};


/* partes omnes, ordine auxilii; valores quos homo tacet ponuntur */
interior i32
_partes (
    Optiones* o,
    OptionesPars partes[PARTES_MAXIMAE])
{
    i32 n = ZEPHYRUM;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->fenestra.moderamen     = -I;
    o->oculus.gyrus           = -I;
    o->oculus.inclinatio      = AMBULATOR_INCLINATIO_NULLA;
    o->cursus.passus_ms       = -I;
    o->constitutio.editiones  = -I;
#define PARS_COMMUNIS(nom, tabula_partis, campus) \
    partes[n].titulus = nom; \
    partes[n].tabula = tabula_partis; \
    partes[n].numerus = OPTIONES_NUMERUS(tabula_partis); \
    partes[n++].sedes = &o->campus
    PARS_COMMUNIS("Window", OPTIONES_FENESTRA, fenestra);
    PARS_COMMUNIS("Camera", OPTIONES_OCULUS, oculus);
    partes[n++] = ambulator_nexus_electio_optiones(&o->electio);
    partes[n++] = ambulator_nexus_servata_optiones(&o->servata);
    partes[n++] = ambulator_nexus_terrenum_optiones(&o->terrenum);
    partes[n++] = ambulator_nexus_castella_optiones(&o->castella);
    partes[n++] = ambulator_nexus_antra_optiones(&o->antra);
    partes[n++] = ambulator_nexus_castra_optiones(&o->castra);
    partes[n++] = ambulator_nexus_stelae_optiones(&o->stelae);
    partes[n++] = ambulator_nexus_oppidum_optiones(&o->oppidum);
    partes[n++] = ambulator_nexus_conclavia_optiones(&o->conclavia);
    partes[n++] = ambulator_nexus_viae_optiones(&o->viae);
    partes[n++] = ambulator_nexus_alites_optiones(&o->alites);
    partes[n++] = ambulator_nexus_oves_optiones(&o->oves);
    partes[n++] = ambulator_nexus_pugna_optiones(&o->pugna);
    partes[n++] = ambulator_nexus_aliger_optiones(&o->aliger);
    partes[n++] = ambulator_nexus_scansio_optiones(&o->scansio);
    partes[n++] = ambulator_nexus_unda_optiones(&o->unda);
    partes[n++] = ambulator_nexus_charta_optiones(&o->charta);
    partes[n++] = ambulator_nexus_tactus_optiones(&o->tactus);
    partes[n++] = ambulator_nexus_persona_optiones(&o->persona);
    partes[n++] = ambulator_nexus_tempus_optiones(&o->tempus);
    partes[n++] = ambulator_nexus_aura_optiones(&o->aura);
    partes[n++] = ambulator_nexus_sonus_optiones(&o->sonus);
    partes[n++] = ambulator_nexus_pictura_optiones(&o->pictura);
    partes[n++] = ambulator_nexus_relatio_optiones(&o->relatio);
    partes[n++] = ambulator_nexus_rogationes_optiones(&o->rogationes);
    partes[n++] = ambulator_nexus_officina_optiones(&o->officina);
    PARS_COMMUNIS("Files and settings", OPTIONES_CONSTITUTIO,
        constitutio);
    PARS_COMMUNIS("Test runs", OPTIONES_CURSUS, cursus);
#undef PARS_COMMUNIS
    redde n;
}

/* quod optio una in parte alia mutat, et fines verborum communium */
interior b32
_communia_perficere (
    Optiones* o,
    OptionesCausa* causa)
{
    si (o->fenestra.occulta[ZEPHYRUM] > ZEPHYRUM)
    {
        /* pictura per machinam in fenestra quae non monstratur */
        o->fenestra.in_fenestra  = VERUM;
        o->pictura.machina       = VERUM;
    }
    si (o->cursus.passus_ms >= ZEPHYRUM)
    {
        (vacuum)passus_fixus_initiare(&o->cursus.passus,
            o->cursus.passus_ms > ZEPHYRUM ? o->cursus.passus_ms
            : PASSUS_FIXUS_ORDINARIUS);
    }
    si (   o->cursus.capturarum_basis
        && strlen(o->cursus.capturarum_basis) >= OPTIONIS_VIA_MAXIMA)
    {
        strcpy(causa->textus, "-capturae-via: the path is too long");
        redde FALSUM;
    }
    si (o->constitutio.additamenta.numerus
        > AMBULATOR_ADDITAMENTA_MAXIMA)
    {
        strcpy(causa->textus, "-additamentum: given too often");
        redde FALSUM;
    }
    redde VERUM;
}

b32
ambulator_optiones_legere (
          integer   argc,
        character** argv,
         Optiones*  optiones,
    OptionesCausa*  causa)
{
    OptionesPars partes[PARTES_MAXIMAE];
             i32 n = _partes(optiones, partes);

    optiones->programma     = argc > ZEPHYRUM ? argv[ZEPHYRUM] : NIHIL;
    optiones->argumentorum  = argc;
    optiones->argumenta     = argv;
    redde optiones_ludi_legere(partes, n, argc, argv, causa)
        && ambulator_nexus_terrenum_perficere(&optiones->terrenum,
        causa)
        && ambulator_nexus_castella_perficere(&optiones->castella)
        && ambulator_nexus_electio_perficere(&optiones->electio, causa)
        && ambulator_nexus_pictura_perficere(&optiones->pictura, causa)
        && ambulator_nexus_relatio_perficere(&optiones->relatio, causa)
        && _communia_perficere(optiones, causa);
}

chorda
ambulator_optiones_usus (
    Piscina* piscina)
{
    OptionesPars partes[PARTES_MAXIMAE];
        Optiones optiones;
             i32 n = _partes(&optiones, partes);

    redde optiones_ludi_usus("ambulator", partes, n, piscina);
}


/* ==================================================
 * Quid ex optionibus sequatur
 * ================================================== */

b32
ambulator_optiones_homo (
    constans Optiones* optiones)
{
    redde optiones->fenestra.occulta[ZEPHYRUM] == ZEPHYRUM
        && !optiones->cursus.ficta
        && optiones->cursus.secundae == ZEPHYRUM
        && optiones->cursus.fumus == ZEPHYRUM
        && !optiones->cursus.passus.activus;
}

/* homo aut mandatum mundum ipse nominat? -insula sola non nominat */
b32
ambulator_optiones_mundus_dictus (
    constans Optiones* optiones)
{
    redde optiones->terrenum.semen >= ZEPHYRUM
        || optiones->officina.genitor
        || optiones->officina.mundus
        || optiones->castella.semen >= ZEPHYRUM
        || optiones->constitutio.via_voluminis
        || optiones->castella.ad_castellum
        || optiones->pictura.sine_machina
        || optiones->pictura.machina_plana;
}

/* OPPIDUM in rupe fluminis in insula nova ordinarium est (ut viae); cum
 * -passus tacet, et ubi optiones moles alias poscunt. Dictum vincit */
vacuum
ambulator_optiones_oppidum (
    Optiones* optiones)
{
    constans AmbulatorMundusDatum* d = ambulator_mundus_datum(
        ambulator_mundus_notus(optiones->terrenum.semen,
        optiones->terrenum.orbis,
            optiones->terrenum.insula > ZEPHYRUM));

    si (optiones->oppidum.semen < ZEPHYRUM)
    {
        optiones->oppidum.semen = d && !optiones->cursus.passus.activus
            && !optiones->terrenum.locus_graniti
            && !optiones->officina.genitor
            && optiones->oppidum.sedes != ZEPHYRUM
            && optiones->terrenum.locus_tofi >= TERRENUM_TOFI_LOCORUM
            ? (s64)d->oppidum : ZEPHYRUM;
        si (optiones->oppidum.sedes < ZEPHYRUM)
        {
            optiones->oppidum.sedes = optiones->oppidum.semen
                > ZEPHYRUM ? I
                : ZEPHYRUM;
        }
    }
    /* -oppidum N sine sede: mundus probationis, ut semper */
    si (optiones->oppidum.sedes < ZEPHYRUM)
    {
        optiones->oppidum.sedes = ZEPHYRUM;
    }
}

/* optiones passus fixi inter se: sine -passus ceterae nihil valent,
 * et quae tempus verum aut fila poscunt cum eo recusantur (causa
 * nominatur). VERUM si concordant */
b32
ambulator_optiones_passum (
    Optiones* optiones)
{
    constans character* causa = NIHIL;

    /* coni tofi opera tesserarum sola tenent (_conos_parare): portae
     * antrorum et castra ea tollerent */
    /* castella etiam opera tenent: sedes eorum moles tollerent */
    si (optiones->terrenum.locus_graniti)
    {
        optiones->castella.castella = ZEPHYRUM;
    }
    si (   optiones->terrenum.locus_tofi == TERRENUM_TOFI_CONI
        || optiones->terrenum.locus_graniti)
    {
        optiones->antra.antra    = ZEPHYRUM;
        optiones->castra.castra  = ZEPHYRUM;
    }
    /* oppidum: idem, et castella alia in clivo eius non stent */
    si (optiones->oppidum.semen > ZEPHYRUM)
    {
        si (!optiones->oppidum.sedes)
        {
            optiones->antra.antra        = ZEPHYRUM;
            optiones->castra.castra      = ZEPHYRUM;
            optiones->castella.castella  = ZEPHYRUM;
        }
        /* moles et domus eandem tabulam operum implerent */
        si (optiones->terrenum.locus_graniti)
        {
            causa = "-oppidum et -locus-graniti simul non stant";
        }
    }
    si (optiones->terrenum.insula > ZEPHYRUM)
    {
        /* sola: mundus communis novus (_optiones_electionem) */
        b32 sola = !ambulator_optiones_mundus_dictus(optiones)
            && optiones->terrenum.orbis == ZEPHYRUM;

        si (   (!sola && (optiones->terrenum.semen < ZEPHYRUM
                || optiones->terrenum.orbis
                    < ORBIS_INSULAE_LATUS_MINIMUM))
            || optiones->terrenum.locus_tofi < TERRENUM_TOFI_LOCORUM)
        {
            causa = "-insula -terrenum et -orbis non minorem quam 256"
                " poscit, sine -locus-tofi";
        }
        /* ubi quodque saxum sit insula ipsa dicit */
        optiones->terrenum.schistus  = C;
        optiones->terrenum.tofus     = C;
    }
    si (optiones->antra.antra < ZEPHYRUM)
    {
        optiones->antra.antra =
            optiones->cursus.passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->castra.castra < ZEPHYRUM)
    {
        optiones->castra.castra =
            optiones->cursus.passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->persona.pedes < ZEPHYRUM)
    {
        optiones->persona.pedes =
            optiones->cursus.passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->viae.viae < ZEPHYRUM)
    {
        optiones->viae.viae =
            optiones->cursus.passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->viae.viatores < ZEPHYRUM)
    {
        optiones->viae.viatores =
            optiones->cursus.passus.activus ? ZEPHYRUM
            : XLVIII;
    }
    si (optiones->persona.pannus < ZEPHYRUM)
    {
        optiones->persona.pannus =
            optiones->cursus.passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->stelae.stelae < ZEPHYRUM)
    {
        optiones->stelae.stelae =
            optiones->cursus.passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->alites.lampyrides < ZEPHYRUM)
    {
        optiones->alites.lampyrides =
            optiones->cursus.passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->alites.corvi < ZEPHYRUM)
    {
        optiones->alites.corvi =
            optiones->cursus.passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->alites.aves < ZEPHYRUM)
    {
        optiones->alites.aves =
            optiones->cursus.passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->pugna.pugna < ZEPHYRUM)
    {
        /* imagines comparandae sine limacibus manent */
        optiones->pugna.pugna =
            optiones->cursus.passus.activus ? ZEPHYRUM : I;
    }
    si (   optiones->pictura.acies_vis < ZEPHYRUM
        && optiones->cursus.passus.activus)
    {
        /* imagines comparandae vim priorem tenent */
        optiones->pictura.acies_vis = C;
    }
    si (optiones->fenestra.moderamen < ZEPHYRUM)
    {
        /* cursus sine homine: manubrium hominis non audit */
        optiones->fenestra.moderamen =
            (   optiones->fenestra.occulta[ZEPHYRUM] > ZEPHYRUM
            || optiones->cursus.ficta) ? ZEPHYRUM : I;
    }
    si (!optiones->cursus.passus.activus)
    {
        si (   optiones->cursus.capturae
            || optiones->cursus.capturarum_basis
            || optiones->cursus.quadra > ZEPHYRUM
            || optiones->cursus.via_signaturae)
        {
            causa = "-capturae, -capturae-via, -quadra et -signatura"
                " -passus poscunt";
        }
    }
    alioquin si (optiones->cursus.fumus > ZEPHYRUM)
    {
        causa = "-fumus et -passus simul non dantur";
    }
    alioquin si (optiones->terrenum.operarii > ZEPHYRUM)
    {
        causa = "-passus sine filis currit: -operarii N recusatur";
    }
    alioquin si ((optiones->cursus.capturae != NIHIL)
                 != (optiones->cursus.capturarum_basis != NIHIL))
    {
        causa = "-capturae et -capturae-via simul dentur";
    }
    alioquin si (   optiones->cursus.capturae
                 && !passus_fixus_capturas_legere(
                        &optiones->cursus.passus,
                        optiones->cursus.capturae))
    {
        causa = "-capturae: quadra crescentia, ut 30,60,120";
    }
    alioquin si (   optiones->cursus.quadra > ZEPHYRUM
                 && !passus_fixus_finem_ponere(&optiones->cursus.passus,
                        optiones->cursus.quadra))
    {
        causa = "-quadra: ante capturam ultimam";
    }
    si (causa)
    {
        fprintf(stderr, "ambulator: %s\n", causa);
    }
    redde causa == NIHIL;
}

/* an index personarum ante mundum pateat. Homo qui nihil de mundo
 * dicit mundum ordinarium accipit; quaevis optio mundi recta ducit */
vacuum
ambulator_optiones_electionem (
    Optiones* optiones)
{
    b32 dictus         = ambulator_optiones_mundus_dictus(optiones);
    b32 insula_petita  = optiones->terrenum.insula >= ZEPHYRUM;
    constans AmbulatorMundusDatum* d;

    si (optiones->charta.mappa < ZEPHYRUM)
    {
        /* homini semper; mensurae et cursus occulti eam petunt. Sine
         * operariis filum ludi eam pingeret */
        optiones->charta.mappa = ambulator_optiones_homo(optiones)
            && optiones->terrenum.operarii != ZEPHYRUM ? I : ZEPHYRUM;
    }
    si (optiones->electio.electio < ZEPHYRUM)
    {
        optiones->electio.electio = ambulator_optiones_homo(optiones)
            && !dictus
            && !optiones->servata.possessiones
            && !optiones->electio.persona
            ? I : ZEPHYRUM;
    }
    /* -electio I cursus occulti eundem mundum accipit: sic via hominis
     * sine fenestra probatur */
    si (   dictus
        || (optiones->electio.electio == ZEPHYRUM && !insula_petita))
    {
        /* mundus nominatus sine -insula: vetus, ut semper */
        optiones->terrenum.insula =
            insula_petita ? optiones->terrenum.insula : ZEPHYRUM;
        redde;
    }
    d = ambulator_mundus_datum(ambulator_mundus_petitus(
        optiones->terrenum.insula));
    optiones->terrenum.semen   = d->semen;
    optiones->terrenum.orbis   = d->latus;
    optiones->terrenum.insula  = d->ex_saxis ? I : ZEPHYRUM;
    optiones->terrenum.calor        = optiones->terrenum.calor
        > ZEPHYRUM
        ? optiones->terrenum.calor : d->calor;
    si (d->ex_saxis)
    {
        optiones->terrenum.schistus  = C;
        optiones->terrenum.tofus     = C;
    }
    optiones->terrenum.vestita  = VERUM;
    optiones->pictura.machina   = VERUM;
    optiones->oculus.liber      = VERUM;
    optiones->tempus.hora         = optiones->tempus.hora >= ZEPHYRUM
        ? optiones->tempus.hora : XI;
    optiones->terrenum.initium_x = d->initium_x;
    optiones->terrenum.initium_z = d->initium_z;
    optiones->oculus.gyrus        = optiones->oculus.gyrus >= ZEPHYRUM
        ? optiones->oculus.gyrus : d->gyrus;
}

/* homo mundum LUCE pictum et oculo libero accipit: tabula tremore
 * puncti (via vetus) solum petita datur (-sine-machina, aut clavis P).
 * Cursus occulti, passus fixi et imagines scriptae ut dicti manent */
vacuum
ambulator_optiones_pictorem (
    Optiones* optiones)
{
    si (   !ambulator_optiones_homo(optiones)
        || optiones->relatio.via_imaginis
        || optiones->pictura.machina || optiones->pictura.machina_plana
        || optiones->pictura.sine_machina)
    {
        redde;
    }
    optiones->pictura.machina  = VERUM;
    optiones->oculus.liber     = VERUM;
}
