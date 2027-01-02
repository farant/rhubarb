/* ambulator_nexus_terrenum.c - vide ambulator_nexus_terrenum.h */

#include "ambulator_nexus_terrenum.h"
#include "ambulator_cursus.h"
#include "ambulator_mundi.h"
#include "ambulator_nexus_castella.h"
#include "ambulator_nexus_oppidum.h"
#include "ambulator_nexus_oves.h"
#include "ambulator_nexus_petrae.h"
#include "ambulator_optiones.h"
#include "ambulator_silva.h"
#include "fenestra_tempus.h"
#include "terrenum.h"
#include "terrenum_tofi_loca.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-terrenum", OPTIO_LONGUS,
      offsetof(OptionesTerreni, semen),
      "0", "2000000000", NIHIL, "SEED",
      "the seed of an endless land" },
    { "-orbis", OPTIO_LONGUS,
      offsetof(OptionesTerreni, orbis),
      "0", "4096", "0", "N",
      "an island this many wide cells across; 0: none" },
    { "-insula", OPTIO_LONGUS,
      offsetof(OptionesTerreni, insula),
      "0", "1", NIHIL, "0/1",
      "the old or the new island" },
    { "-radius", OPTIO_LONGUS,
      offsetof(OptionesTerreni, radius),
      "1", "5", "5", "N",
      "tiles drawn in each direction" },
    { "-plaga", OPTIO_TEXTUS,
      offsetof(OptionesTerreni, plaga_dicta),
      NIHIL, NIHIL, NIHIL, "NAME",
      "pinetum or palus (pinetum)" },
    { "-initium-x", OPTIO_LONGUS,
      offsetof(OptionesTerreni, initium_x),
      "-100000", "100000", "128", "X",
      "where the character starts" },
    { "-initium-z", OPTIO_LONGUS,
      offsetof(OptionesTerreni, initium_z),
      "-100000", "100000", "128", "Z",
      "where the character starts" },
    { "-vestita", OPTIO_VEXILLUM,
      offsetof(OptionesTerreni, vestita),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "clad the cliffs with rock" },
    { "-schistus", OPTIO_LONGUS,
      offsetof(OptionesTerreni, schistus),
      "0", "100", "0", "N",
      "how much of the land is schist" },
    { "-tofus", OPTIO_LONGUS,
      offsetof(OptionesTerreni, tofus),
      "0", "100", "0", "N",
      "how much of the land is tuff" },
    { "-calor", OPTIO_LONGUS,
      offsetof(OptionesTerreni, calor),
      "0", "100", "0", "N",
      "from cold to warm" },
    { "-locus-tofi", OPTIO_TEXTUS,
      offsetof(OptionesTerreni, locus_tofi_dictus),
      NIHIL, NIHIL, NIHIL, "NAME",
      "one tuff place: vallis, lingua, mons, cava, coni" },
    { "-locus-graniti", OPTIO_VERITAS,
      offsetof(OptionesTerreni, locus_graniti),
      NIHIL, NIHIL, "0", "0/1",
      "one granite place" },
    { "-fontes-clari", OPTIO_VEXILLUM,
      offsetof(OptionesTerreni, fontes_clari),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "the older, light springs on the new island" },
    { "-rupes-durae", OPTIO_VEXILLUM,
      offsetof(OptionesTerreni, rupes_durae),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "the older, hard edge from ground to rock there" },
    { "-gramen", OPTIO_LONGUS,
      offsetof(OptionesTerreni, gramen),
      "0", "5", "2", "N",
      "how many tiles away grass grows; 0: none" },
    { "-gramen-densitas", OPTIO_LONGUS,
      offsetof(OptionesTerreni, gramen_densitas),
      "0", "16", "0", "N",
      "tufts per square unit; 0: as usual" },
    { "-longinqua", OPTIO_LONGUS,
      offsetof(OptionesTerreni, longinqua),
      "0", "8", "8", "N",
      "how far the distant land reaches; 0: none" },
    { "-transitus", OPTIO_LONGUS,
      offsetof(OptionesTerreni, transitus),
      "0", "128", "32", "N",
      "how wide near land fades into far land" },
    { "-operarii", OPTIO_LONGUS,
      offsetof(OptionesTerreni, operarii),
      "-1", "8", "-1", "N",
      "worker threads for the land; -1: by processor" }
};

OptionesPars
ambulator_nexus_terrenum_optiones (
    OptionesTerreni* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->semen      = -I;
    o->insula     = AMBULATOR_INSULA_TACITA;
    pars.titulus  = "Land and island";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

b32
ambulator_nexus_terrenum_perficere (
    OptionesTerreni* o,
      OptionesCausa* causa)
{
    o->plaga       = TERRENUM_PLAGA_PINETUM;
    o->locus_tofi  = TERRENUM_TOFI_LOCORUM;
    si (o->plaga_dicta && strcmp(o->plaga_dicta, "palus") == ZEPHYRUM)
    {
        o->plaga = TERRENUM_PLAGA_PALUS;
    }
    alioquin si (   o->plaga_dicta
                 && strcmp(o->plaga_dicta, "pinetum") != ZEPHYRUM)
    {
        sprintf(causa->textus, "-plaga: takes pinetum or palus, not"
            " %.80s", o->plaga_dicta);
        redde FALSUM;
    }
    si (o->locus_tofi_dictus)
    {
        o->locus_tofi = terrenum_tofi_locus_ex_titulo(
            o->locus_tofi_dictus);
        si (o->locus_tofi >= TERRENUM_TOFI_LOCORUM)
        {
            sprintf(causa->textus, "-locus-tofi: takes vallis, lingua,"
                " mons, cava or coni, not %.80s", o->locus_tofi_dictus);
            redde FALSUM;
        }
    }
    redde VERUM;
}

vacuum
ambulator_nexus_terrenum_aliena_tradere (
    Cursus* cursus)
{
    TerrenumApertura viae[ANTRA_VICINA + AMBULATOR_VIAE_APERTURAE];
                 i32 n = ZEPHYRUM;
                 i32 k;
                 i32 j;

    /* rupes vestitae ostia et pontes vacuos servant */
    k = ambulator_antra_aperturae(&cursus->antra, viae, ANTRA_VICINA);
    per (j = ZEPHYRUM; j < cursus->viae_opera.aperturarum; j++)
    {
        viae[k++] = cursus->viae_opera.aperturae[j];
    }
    (vacuum)terrenum_tesserae_aperturas_mutare(cursus->terra.tesserae,
        viae, k);
    /* oppidum primum: locos suos semper habet */
    n = ambulator_oppidum_opera(&cursus->oppidi_onus, cursus->aliena,
        cursus->alienorum_gressus, AMBULATOR_OPPIDUM_PARTES);
    /* magnae quoque: ubi hae adsunt figura procul omitti potest */
    per (k = ZEPHYRUM; k < cursus->graniti.formae.numerus; k++, n++)
    {
        cursus->aliena[n] = cursus->graniti.formae.picturae[k];
        cursus->alienorum_gressus[n]
            = cursus->graniti.formae.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->antra.numerus; k++, n++)
    {
        cursus->aliena[n]             = cursus->antra.picturae[k];
        cursus->alienorum_gressus[n]  = cursus->antra.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->castra.numerus; k++, n++)
    {
        cursus->aliena[n]             = cursus->castra.picturae[k];
        cursus->alienorum_gressus[n]  = cursus->castra.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->stelae.numerus; k++, n++)
    {
        cursus->aliena[n]             = cursus->stelae.picturae[k];
        cursus->alienorum_gressus[n]  = cursus->stelae.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->viae_opera.numerus; k++, n++)
    {
        cursus->aliena[n]             = cursus->viae_opera.picturae[k];
        cursus->alienorum_gressus[n]  = cursus->viae_opera.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->schisti.numerus; k++, n++)
    {
        cursus->aliena[n]             = cursus->schisti.picturae[k];
        cursus->alienorum_gressus[n]  = cursus->schisti.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->graniti.strues.numerus; k++, n++)
    {
        cursus->aliena[n] = cursus->graniti.strues.picturae[k];
        cursus->alienorum_gressus[n]
            = cursus->graniti.strues.gressus[k];
    }
    ambulator_castella_aliena_ponere(&cursus->castella, cursus->aliena,
        cursus->alienorum_gressus, n);
    ambulator_castella_opera_dare(&cursus->castella,
        cursus->tempus_anni);
}

vacuum
ambulator_nexus_terrenum_tessera_dimissa (
             vacuum* ctx,
    constans Statua* statua)
{
    Cursus* cursus = (Cursus*)ctx;

    si (cursus->pro.sp)
    {
        statua_pictrix_dimittere(cursus->pro.sp, statua);
    }
    lumen_campi_statuam_dimittere(cursus->lumina.campi, statua);
}

b32
ambulator_nexus_terrenum_solum_procul (
    vacuum* ctx,
       f32  x,
       f32  z,
       f32* y)
{
    redde terrenum_tesserae_descensus(
        (constans TerrenumTesserae*)ctx, x, z, y);
}

vacuum
ambulator_nexus_terrenum_gramen_ponere (
    Cursus* cursus)
{
    i32 radius = ambulator_radium_tuberis(cursus,
        cursus->graminis_radius, PICTURA_TUBERIS_GRAMEN);

    si (!cursus->terra.tesserae)
    {
        redde;
    }
    si (radius == ZEPHYRUM)
    {
        (vacuum)terrenum_tesserae_gramen_ponere(cursus->terra.tesserae,
            NIHIL, ZEPHYRUM);
    }
    alioquin si (cursus->tempus_anni == III)
    {
        GramenMores stipulae = cursus->graminis_mores;

        stipulae.densitas  *= 0.35f;
        si (stipulae.densitas < GRAMEN_DENSITAS_MINIMA)
        {
            stipulae.densitas = GRAMEN_DENSITAS_MINIMA;
        }
        stipulae.altitudo  *= 0.45f;
        si (stipulae.laminae > III)
        {
            stipulae.laminae = III;
        }
        (vacuum)terrenum_tesserae_gramen_ponere(cursus->terra.tesserae,
            &stipulae, radius);
    }
    alioquin
    {
        (vacuum)terrenum_tesserae_gramen_ponere(cursus->terra.tesserae,
            &cursus->graminis_mores, radius);
    }
}

/* color arborum longinquarum tempus anni sequitur */
interior vacuum
_arbores_longinquas_ponere (
    Cursus* cursus)
{
    TerrenumArboresLonginquae tabula;
                          i32 genus;

    si (!cursus->terra.longinqua || cursus->tempus_anni >= IV)
    {
        redde;
    }
    arboretum_longinquas_legere(&cursus->arboretum,
        cursus->tempus_anni, &tabula);
    per (genus = ZEPHYRUM; genus < cursus->arboretum.specierum; genus++)
    {
        constans TerrenumArborLonginqua* a = &tabula.genera[genus];

        si (!a->adest)
        {
            perge;
        }
        fprintf(stderr, "ambulator: arbor longinqua %u: altitudo"
            " %.1f .. %.1f, coma %.1f .. %.1f, color %.3f %.3f"
            " %.3f\n", (insignatus integer)genus,
            (f64)a->altitudo[ZEPHYRUM], (f64)a->altitudo[I],
            (f64)a->latitudo[ZEPHYRUM], (f64)a->latitudo[I],
            (f64)a->color[ZEPHYRUM], (f64)a->color[I],
            (f64)a->color[II]);
    }
    terrenum_longinqua_arbores_ponere(cursus->terra.longinqua, &tabula);
}

vacuum
ambulator_nexus_terrenum_arbores_ponere (
    Cursus* cursus)
{
    si (!cursus->terra.tesserae || cursus->tempus_anni >= IV)
    {
        redde;
    }
    arboretum_tesseris_dare(&cursus->arboretum, cursus->tempus_anni,
        cursus->terra.tesserae);
    _arbores_longinquas_ponere(cursus);
}

/* sine regula sua species numquam nascitur, ergo nec gignitur */
interior b32
_species_locum_habet (
    constans Cursus* cursus,
                i32  poscit)
{
    commutatio (poscit)
    {
        casus TERRENUM_POSCIT_PETRAM:
            redde cursus->petrae.schistus > 0.0f
                || cursus->tofus.pars > 0.0f;
        casus TERRENUM_POSCIT_TOFUM:
            redde cursus->tofus.pars > 0.0f;
        casus TERRENUM_POSCIT_CALOREM:
            redde cursus->calor > 0.0f;
        ordinarius:
            redde VERUM;
    }
}

vacuum
ambulator_nexus_terrenum_arbores_parare (
    Cursus* cursus,
       i32  tempus)
{
    i32 k;

    per (k = ZEPHYRUM; k < cursus->arboretum.specierum; k++)
    {
        s64 ante = fenestra_tempus_ms();
        i32 numerus;

        /* sine regula petrae species eam poscentes numquam nascuntur */
        si (!_species_locum_habet(cursus,
                AMBULATOR_SPECIES[k].terra.petram_poscit))
        {
            perge;
        }
        numerus = arboretum_genus_gignere(&cursus->arboretum,
            cursus->piscina, k, tempus);

        si (tempus == cursus->tempus_anni)
        {
            imprimere("ambulator: %s: formae %u, %ld ms\n",
                AMBULATOR_SPECIES[k].terra.titulus,
                (insignatus integer)numerus,
                (longus)(fenestra_tempus_ms() - ante));
        }
    }
}

b32
ambulator_nexus_terrenum_orbem_parare (
               Cursus* cursus,
    constans Optiones* optiones,
        TerrenumRegio* regio)
{
         OrbisTerrenum* o;
           OrbisMundus  mundus = orbis_mundus(optiones->terrenum.semen);
               Piscina* piscina;
    constans character* vitium  = NIHIL;
                   s32  latus   = (s32)optiones->terrenum.orbis;
                   s32  p;

    mundus.formula.insulae_latus = latus;
    piscina = piscina_generare_dynamicum("ambulator_orbis",
        (memoriae_index)64 * MXXIV * MXXIV);
    si (!piscina)
    {
        redde FALSUM;
    }
    /* insula ex saxis: mare circa eam quoque computatur */
    o = optiones->terrenum.insula > ZEPHYRUM
        ? orbis_terrenum_insulam_parare(piscina, &mundus, latus
              + latus / XVI * II, regio, &vitium)
        : orbis_terrenum_parare(piscina, &mundus, latus, regio,
            &vitium);
    si (!o)
    {
        fprintf(stderr, "ambulator: %s\n", vitium);
        redde FALSUM;
    }
    /* ubi quaeque plaga latissima sit (ad eundum: -initium-x X
     * -initium-z Z) */
    per (p = ZEPHYRUM; p < ORBIS_PLAGAE_NUMERUS; p++)
    {
        f32 x        = 0.0f;
        f32 z        = 0.0f;
        s32 numerus  = orbis_terrenum_plagam_quaerere(o, p, &x, &z);

        si (numerus > ZEPHYRUM)
        {
            printf("orbis: plaga %s latissima: %.0f %.0f"
                " (%d ex 49)\n", orbis_plagae_titulus(p), (f64)x,
                (f64)z, numerus);
        }
    }
    cursus->orbis_libra  = o->libra;
    cursus->orbis        = o;
    cursus->aquae_maris  = 0.0f;
    printf("orbis: insula %d cellarum, lacus %d, initium %.1f"
        " unitates supra mare\n", latus, o->aqua->lacuum,
        (f64)orbis_aquae_solum_in(o->aqua,
        (f32)optiones->terrenum.initium_x,
        (f32)optiones->terrenum.initium_z));
    redde VERUM;
}

vacuum
ambulator_nexus_terrenum_quaestiones_probare (
    Cursus* cursus)
{
    OpificesNumeri operum;

    si (   !cursus->terra.opifices || !cursus->castella_loca
        || castella_loca_opifices(cursus->castella_loca))
    {
        redde;
    }
    opifices_numeri(cursus->terra.opifices, &operum);
    si (operum.operarii > ZEPHYRUM)
    {
        fprintf(stderr, "ambulator: VITIUM: operarii adsunt, sed loca"
            " in filo ludi quaeruntur\n");
    }
}

b32
ambulator_nexus_terrenum_ad_locum_ponere (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    MundusSolum* solum = terrenum_vivum_solum_circa(&cursus->terra, x,
        z);

    mundus_latus_solum_procul_ponere(&cursus->ambulator.latus,
        ambulator_nexus_terrenum_solum_procul, cursus->terra.tesserae);
    redde solum && mundus_latus_locum_dare(&cursus->ambulator.latus,
        terrenum_tesserae_locus_vacuus(cursus->terra.tesserae), solum,
        x, z);
}

vacuum
ambulator_nexus_terrenum_saltum_incipere (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    cursus->saltus_x        = x;
    cursus->saltus_z        = z;
    cursus->saltus_initium  = ambulator_nunc(cursus);
    cursus->saltus_pendet   = VERUM;
    cursus->saltus_fractus  = FALSUM;
    cursus->quadra_quieta   = ZEPHYRUM;
}

b32
ambulator_nexus_terrenum_curare (
    Cursus* cursus)
{
    constans MundusLatusMontatio* m      = &cursus->ambulator.latus;
                             s64  nunc   = ambulator_nunc(cursus);
                             f32  x      = 0.0f;
                             f32  z      = 0.0f;
                             f32  motus  = 0.0f;
                             f32  gressus_x;
                             f32  gressus_z;
                             b32  aliena;
                             b32  structum;

    /* saltus fractus personam sine loco reliquit: saltus sequens metam
     * suam tamen struit, ne velum in aeternum maneat */
    si (   !ambulator_in_terra(cursus)
        || (!mundus_latus_focus(m, &x, &z) && !cursus->saltus_pendet))
    {
        redde FALSUM;
    }
    terrenum_vivum_incipere(&cursus->terra);
    si (cursus->iter > ZEPHYRUM)
    {
        /* MENSURA: centrum tesserarum sine clavibus orientem versus
         * it; persona loco manet (tesserae struuntur, parantur,
         * pinguntur et dimittuntur ut in itinere vero) */
        si (cursus->iter_initium == ZEPHYRUM)
        {
            cursus->iter_initium = nunc;
        }
        motus = (f32)cursus->iter
            * (f32)(nunc - cursus->iter_initium) / 1000.0f;
        x += motus;
    }
    gressus_x = m->lusor.corpus.x + motus;
    gressus_z = m->lusor.corpus.z;
    si (cursus->saltus_pendet)
    {
        /* saltus iussus: omnia circa METAM struuntur; fenestra
         * gressus eo transit cum tesserae eius adsunt
         * (_saltum_curare personam tunc ponit) */
        x          = cursus->saltus_x;
        z          = cursus->saltus_z;
        gressus_x  = x;
        gressus_z  = z;
    }
    commentarius_incipere(cursus->notae, "quaerere: castra");
    aliena = ambulator_castra_curare(&cursus->castra,
        &cursus->regio_limacum, gressus_x, gressus_z);
    commentarius_finire(cursus->notae);
    si (   !cursus->castra.index.quaeritur
        || cursus->electio_ponit != ZEPHYRUM)
    {
        /* quaestiones pretiosae: numquam ambae eodem quadro, nisi sub
         * velo nigro: ibi antra exspectantur */
        commentarius_incipere(cursus->notae, "quaerere: antra");
        aliena = ambulator_antra_curare(&cursus->antra,
            &cursus->regio_limacum, gressus_x, gressus_z) || aliena;
        commentarius_finire(cursus->notae);
    }
    si (   !cursus->castra.index.quaeritur
        && (!cursus->antra.valet || antra_quieta(&cursus->antra.antra)))
    {
        commentarius_incipere(cursus->notae, "quaerere: stelae");
        aliena = ambulator_stelae_curare(&cursus->stelae,
            &cursus->regio_limacum, cursus->castra.valet
                ? &cursus->castra.index : NIHIL, gressus_x, gressus_z)
            || aliena;
        commentarius_finire(cursus->notae);
    }
    aliena = ambulator_viae_opera_curare(&cursus->viae_opera, gressus_x,
        gressus_z) || aliena;
    commentarius_incipere(cursus->notae, "quaerere: nidi corvorum");
    (vacuum)ambulator_corvi_curare(&cursus->corvi,
        &cursus->regio_limacum, &cursus->antra.antra, gressus_x,
        gressus_z, CORVORUM_PUNCTA);
    commentarius_finire(cursus->notae);
    commentarius_incipere(cursus->notae, "oppidum");
    aliena = ambulator_nexus_oppidum_curare(cursus, x, z,
        gressus_x, gressus_z)
        || aliena;
    commentarius_finire(cursus->notae);
    commentarius_incipere(cursus->notae, "schisti");
    si (ambulator_nexus_petrae_curare(cursus, x, z))
    {
        aliena = VERUM;
    }
    commentarius_finire(cursus->notae);
    si (aliena)
    {
        ambulator_nexus_terrenum_aliena_tradere(cursus);
    }
    ambulator_nexus_oppidum_purgare(cursus);
    commentarius_incipere(cursus->notae, "castella");
    ambulator_nexus_castella_curare(cursus, x, z, gressus_x, gressus_z);
    commentarius_finire(cursus->notae);
    commentarius_incipere(cursus->notae, "charta");
    (vacuum)ambulator_chartam_curare(&cursus->charta_insulae,
        cursus->piscina, cursus->terra.opifices, &cursus->regio_limacum,
        cursus->orbis, gressus_x, gressus_z, !cursus->saltus_pendet
            && cursus->veli_status == VELUM_NULLUM
            && !mundus_latus_intus(m));
    commentarius_finire(cursus->notae);
    si (cursus->terra.longinqua)
    {
        commentarius_incipere(cursus->notae, "castella longe");
        ambulator_castella_longe_curare(&cursus->castella,
            cursus->terra.opifices, x, z);
        commentarius_finire(cursus->notae);
        commentarius_incipere(cursus->notae, "terra longinqua");
        /* sub velo nigro foramen statim ad metam it: postea terra
         * longinqua super propinquam iam structam manet dum crescit */
        terrenum_vivum_longe_curare(&cursus->terra, x, z, nunc,
            cursus->saltus_pendet || cursus->velum > 0.0f ? 0.0f
                : cursus->transitus);
        commentarius_finire(cursus->notae);
        commentarius_incipere(cursus->notae, "schisti longe");
        ambulator_schisti_procul_curare(&cursus->schisti, x, z,
            cursus->schisti_radius, cursus->terra.foramen_horizontis);
        ambulator_schisti_procul_curare(&cursus->graniti.formae, x, z,
            cursus->schisti_radius, cursus->terra.foramen_horizontis);
        ambulator_schisti_procul_curare(&cursus->graniti.strues, x, z,
            cursus->schisti_radius, cursus->terra.foramen_horizontis);
        commentarius_finire(cursus->notae);
    }
    /* pictura circa focum (tormentum: medium iactus), gressus circa
     * personam */
    commentarius_incipere(cursus->notae, "terra propinqua");
    structum = terrenum_vivum_prope_curare(&cursus->terra, x, z,
        gressus_x, gressus_z);
    commentarius_finire(cursus->notae);
    redde structum;
}

/* series rerum quas tesserae terrae ferunt; formam unam habent */
nomen i32 (*TesseraeSeries)(
    constans TerrenumTesserae* tesserae,
                 StatuaLocata* locatae,
                          i32  capacitas);

/* Redde: quot additae */
interior i32
_e_tesseris_addere (
            Cursus* cursus,
    TesseraeSeries  series,
               i32  maximum)
{
             i32  liberae;
    StatuaLocata* locus = statua_locatae_spatium(cursus->pro.index,
        maximum, &liberae);

    redde statua_locatae_capere(cursus->pro.index, series(
        cursus->terra.tesserae, locus, liberae));
}

interior vacuum
_longinquam_addere (
                        Cursus* cursus,
    constans TerrenumLonginqua* longinqua)
{
             i32  liberae;
    StatuaLocata* locus = statua_locatae_spatium(cursus->pro.index,
        TERRENUM_LONGINQUA_MAXIMAE, &liberae);

    (vacuum)statua_locatae_capere(cursus->pro.index,
        terrenum_longinqua_locatas(longinqua, locus, liberae));
}

vacuum
ambulator_nexus_terrenum_locare (
    Cursus* cursus)
{
    StatuaLocata* locus;
             i32  liberae;
             i32  k;

    (vacuum)_e_tesseris_addere(cursus, terrenum_tesserae_locatas,
        TERRENUM_TESSERAE_MAXIMAE);
    ambulator_partem_finire(cursus, PARS_SOLUM);
    (vacuum)_e_tesseris_addere(cursus, terrenum_tesserae_moles_locatas,
        TERRENUM_TESSERAE_MAXIMAE);
    ambulator_partem_finire(cursus, PARS_RUPES);
    (vacuum)_e_tesseris_addere(cursus, terrenum_tesserae_gramen_locatas,
        TERRENUM_TESSERAE_MAXIMAE);
    ambulator_partem_finire(cursus, PARS_GRAMEN);
    k = _e_tesseris_addere(cursus, terrenum_tesserae_saxa_locatas,
        SAXA_LOCATA_MAXIMA);
    si (k > cursus->saxa_maxima)
    {
        cursus->saxa_maxima = k;
    }
    ambulator_partem_finire(cursus, PARS_SAXA);
    k = _e_tesseris_addere(cursus, terrenum_tesserae_arbores_locatas,
        ARBORES_LOCATAE_MAXIMAE);
    si (k > cursus->arbores_maximae)
    {
        cursus->arbores_maximae = k;
    }
    si (cursus->aliger_valet)
    {
        i32 omnes;

        constans StatuaLocata* index = statua_locatae_omnes(
            cursus->pro.index, &omnes);

        ambulator_aligerum_arbores(&cursus->aliger, index + (omnes - k),
            k);
    }
    {
        i32 omnes;

        constans StatuaLocata* index = statua_locatae_omnes(
            cursus->pro.index, &omnes);

        ambulator_aves_arbores(&cursus->aves, index + (omnes - k), k);
    }
    ambulator_partem_finire(cursus, PARS_ARBORES);
    locus = statua_locatae_spatium(cursus->pro.index,
        GREX_ANIMALIA_MAXIMA, &liberae);
    (vacuum)statua_locatae_capere(cursus->pro.index,
        ambulator_nexus_oves_locare(cursus,
        locus, liberae));
    ambulator_partem_finire(cursus, PARS_OVES);
    cursus->operum_primum   = cursus->partium_fines[PARS_OVES];
    cursus->operum_fixorum  = _e_tesseris_addere(cursus,
        terrenum_tesserae_opera_locatas,
        TERRENUM_TESSERAE_OPERA_MAXIMA);
    ambulator_nexus_oppidum_lumina_locare(cursus);
    per (k = ZEPHYRUM; cursus->asseclarum_pictura
        && cursus->castra.proxima != ZEPHYRUM && k < ASSECLAE_FORMAE;
        k++)
    {
        asseclae_simulacrum_movere(cursus->asseclarum_pictura,
            (AsseclaForma)k, cursus->castra.mundi);
    }
    ambulator_castra_locare(&cursus->castra, cursus->pro.index);
    ambulator_stelas_locare(&cursus->stelae, cursus->pro.index);
    si (!cursus->tuber)
    {
        ambulator_lapides_locare(&cursus->oppidi_lapides,
            cursus->pro.index);
    }
    ambulator_partem_finire(cursus, PARS_OPERA);
    _longinquam_addere(cursus, cursus->terra.longinqua);
    _longinquam_addere(cursus, cursus->terra.horizon);
    ambulator_partem_finire(cursus, PARS_LONGINQUA);
    locus = statua_locatae_spatium(cursus->pro.index,
        CASTELLA_SITUS_LOCI, &liberae);
    (vacuum)statua_locatae_capere(cursus->pro.index,
        ambulator_castella_longe_locare(&cursus->castella, locus,
            liberae));
    ambulator_nexus_petrae_formas_procul_addere(cursus,
        &cursus->schisti);
    ambulator_nexus_petrae_formas_procul_addere(cursus,
        &cursus->graniti.formae);
    ambulator_nexus_petrae_formas_procul_addere(cursus,
        &cursus->graniti.strues);
}
