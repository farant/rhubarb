/* tools/vulcanus.c - bin/vulcanus: terra generata ex forma PROPRIA,
 * SINE ORBE et SINE AMBULATORE
 *
 * Demonstratio supellectilis terrae (Ginger Ale):
 *   terrenum           solum, plagae, plantae ex semine et loco
 *   terrenum_vivum     tesserae circa punctum quod movetur
 *   arboretum          formae plantarum ex tabula ludi
 *   diurnum            lux horae
 * Insula rotunda est: mons vulcani mortui, in cratere lacus.
 *
 * Quod ludus ipse dat hic totum videtur:
 *   _altitudo_lata, _aqua, _libra_lenis   forma terrae et aquae
 *   _loca              ubi quaeque plaga sit
 *   PLANTAE            species, et ubi crescant
 *   _regionem_facere   haec quattuor in regionem
 *
 * Usus: bin/vulcanus (-usus). Claves in fenestra scriptae sunt.
 */

/* <aedilis obiectum="build/fabrica/provenientia/vulcanus.c"/> */

#include "latina.h"
#include "arboretum.h"
#include "captura.h"
#include "chorda.h"
#include "delineare_mandata.h"
#include "diurnum.h"
#include "friatio.h"
#include "genitor_acer.h"
#include "genitor_conifera.h"
#include "genitor_culmus.h"
#include "genitor_frutex.h"
#include "gramen.h"
#include "horologium_ludi.h"
#include "ligamina.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "terrenum.h"
#include "terrenum_vivum.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_vulcanus;

#define DIRECTORIUM           "build/vulcanus"
#define TABULAE_LATITUDO      320u
#define TABULAE_ALTITUDO      180u
#define PICTIONES_MAXIMAE     16384u
#define ARBORES_MAXIMAE       8192
#define SAXA_MAXIMA           8192
#define LOCATAE_MAXIMAE       (IV * TERRENUM_TESSERAE_MAXIMAE \
                               + ARBORES_MAXIMAE + SAXA_MAXIMA \
                               + TERRENUM_LONGINQUA_MAXIMAE)
#define RADIUS_PICTURAE       IV      /* tesserae in quamque partem */
#define RADIUS_LONGE          V
#define RADIUS_GRAMINIS       II
#define ORA_FORAMINIS         32.0f
#define GRADUS_PER_SECUNDAM   60
#define GRADUS_SECUNDAE       (1.0f / (f32)GRADUS_PER_SECUNDAM)
#define GRADUS_PER_QUADRUM    X
#define STATURA               2.2f    /* oculus supra humum */

/* FORMA INSULAE, unitates a centro et supra mare */
#define CRATERIS_FUNDUS       80.0f
#define CRISTA                170.0f
#define LITUS                 400.0f
#define CRISTAE_ALTITUDO      64.0f
#define LACUS_LIBRA           26.0f
#define LACUS_PROFUNDUM       9.0f
#define MARIS_PROFUNDUM       16.0f

/* tabula librarum pictoris: cellae circa centrum */
#define LIBRARUM_LATUS        64
#define LIBRARUM_CELLA        16.0f


/* ==================================================
 * TERRA PROPRIA: functiones purae loci
 * ================================================== */

/* transitus lenis: 0 infra a, 1 supra b */
interior f32
_lenis (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = (v - a) / (b - a);

    t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    redde t * t * (3.0f - 2.0f * t);
}

/* distantia a centro, undis flexa ne insula circulus sit */
interior f32
_distantia (
    f32 x,
    f32 z)
{
    f32 r = (f32)sqrt((f64)(x * x + z * z));
    f32 a = (f32)atan2((f64)z, (f64)x);

    redde r * (1.0f + 0.07f * (f32)sin((f64)(3.0f * a + 0.6f))
        + 0.04f * (f32)sin((f64)(5.0f * a + 2.1f)));
}

/* altitudo LATA: terrenum asperitatem suam addit */
interior f32
_altitudo_lata (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    f32 r       = _distantia(x, z);
    f32 fundus  = LACUS_LIBRA - LACUS_PROFUNDUM;

    (vacuum)datum;
    si (r < CRISTA)
    {
        redde fundus + (CRISTAE_ALTITUDO - fundus)
            * _lenis(CRATERIS_FUNDUS, CRISTA, r);
    }
    redde CRISTAE_ALTITUDO - (CRISTAE_ALTITUDO + MARIS_PROFUNDUM)
        * _lenis(CRISTA, LITUS + 60.0f, r);
}

/* superficies aquae: lacus intra cristam, extra eam mare */
interior f32
_aqua (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    redde _distantia(x, z) < CRISTA ? LACUS_LIBRA : 0.0f;
}

/* eadem sine gradu ad cristam */
interior f32
_libra_lenis (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    redde LACUS_LIBRA * (1.0f - _lenis(CRISTA, CRISTA + 80.0f,
        _distantia(x, z)));
}

/* loca huius ludi: ordo in serie ponderum */
enumeratio {
    LOCUS_HARENAE = 0,
    LOCUS_PRATI,
    LOCUS_SILVAE_ALTAE,
    LOCUS_SAXI,
    LOCUS_PALUDIS
};

interior vacuum
_loca (
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* pondera)
{
    f32 r = _distantia(x, z);
    f32 h = _altitudo_lata(datum, x, z);
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_LOCI_MAXIMI; k++)
    {
        pondera[k] = 0.0f;
    }
    si (r < CRISTA)
    {
        /* crater: ripa paludis, supra eam prati fascia */
        pondera[LOCUS_PALUDIS]  = 1.0f - _lenis(LACUS_LIBRA + 1.0f,
            LACUS_LIBRA + 3.0f, h);
        pondera[LOCUS_PRATI]    = 1.0f - _lenis(LACUS_LIBRA + 9.0f,
            LACUS_LIBRA + 13.0f, h);
    }
    alioquin
    {
        pondera[LOCUS_HARENAE] = 1.0f - _lenis(2.0f, 4.0f, h);
        /* prata ad meridiem, silva ad septentrionem */
        pondera[LOCUS_PRATI] = _lenis(-20.0f, 20.0f, z)
            * (1.0f - _lenis(24.0f, 32.0f, h));
    }
    pondera[LOCUS_SILVAE_ALTAE] = _lenis(38.0f, 44.0f, h)
        * (1.0f - _lenis(54.0f, 58.0f, h));
    pondera[LOCUS_SAXI] = _lenis(54.0f, 58.0f, h);
}


/* ==================================================
 * PLANTAE: tabula ludi (arboretum.h)
 * ================================================== */

#define SEDES(formula, modus, numerus) \
    { TERRENUM_FORMULA_##formula, TERRENUM_CRESCIT_##modus, numerus }

/* titulus, ex; lata, nuda hieme, procul, folium, varium; turmae
 * (semen, sors, unda, infra, supra); favor (basis, densitas, altum,
 * humidum, ora); aqua supra, infra; area nova, vetus; sedes. Deinde
 * genitor, aetates, gradus, semina, truncus, aptare */
hic_manens constans ArboretumSpecies PLANTAE[] = {
    { { "acer", NIHIL, VERUM, VERUM, VERUM, II, VERUM,
        0, 0, 50.0f, -0.4f, 0.4f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_NIHIL, 0.0f, 0.0f,
        0.0f, NIHIL,
        0.0f, 0.0f, 1.0f, 1.0f,
        { SEDES(PINETUM, DOMINANS, 0.0f) } },
      genitor_acer, IV, II, VII, III, { 0.15f, 0.45f }, NIHIL },

    { { "abies", "acer", FALSUM, FALSUM, VERUM, 0, FALSUM,
        0, 0, 60.0f, -0.4f, 0.4f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_NIHIL, 0.0f, 0.0f,
        0.0f, NIHIL,
        0.0f, 0.0f, 0.0f, 1.0f,
        { SEDES(PINETUM, PARS, 0.35f),
          SEDES(SILVA_ALTA, DOMINANS, 0.0f) } },
      genitor_abies, V, I, VII, V, { 0.12f, 0.3f }, NIHIL },

    /* plantae sine trunco: corpus eas transit */
    { { "typha", NIHIL, FALSUM, FALSUM, FALSUM, 0, FALSUM,
        0, 0, 18.0f, -0.6f, 0.2f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_NIHIL,
        0.0f, 0.0f, 0.0f, NIHIL,
        -0.9f, 0.3f, 0.0f, 0.0f,
        { SEDES(PALUS, COPIA, 0.9f), SEDES(PRATUM, COPIA, 0.5f) } },
      genitor_typha, IV, I, VII, I, { 0.0f, 0.0f }, NIHIL },

    { { "vaccinium", NIHIL, VERUM, VERUM, FALSUM, 0, FALSUM,
        0, 0, 25.0f, -0.5f, 0.3f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_NIHIL,
        0.0f, 0.0f, 0.0f, NIHIL,
        0.5f, 200.0f, 0.0f, 0.0f,
        { SEDES(PRATUM, COPIA, 0.12f), SEDES(PALUS, COPIA, 0.2f) } },
      genitor_vaccinium, IV, I, VII, II, { 0.0f, 0.0f }, NIHIL },

    { { "ammophila", NIHIL, FALSUM, FALSUM, FALSUM, 0, FALSUM,
        0, 0, 20.0f, -0.5f, 0.3f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, TERRENUM_POSCIT_NIHIL,
        0.0f, 0.0f, 0.0f, NIHIL,
        0.8f, 8.0f, 0.0f, 0.0f,
        { SEDES(LITUS, COPIA, 0.6f) } },
      genitor_ammophila, IV, I, VII, IV, { 0.0f, 0.0f }, NIHIL }
};

#define PLANTARUM \
    ((i32)(magnitudo(PLANTAE) / magnitudo(PLANTAE[ZEPHYRUM])))

/* regio: semen asperitatem et sortes dat, functiones supra formam */
interior b32
_regionem_facere (
              i32  semen,
    TerrenumRegio* regio)
{
    *regio = terrenum_regio(semen, TERRENUM_PLAGA_PINETUM);
    regio->fundamentum.altitudo = _altitudo_lata;
    regio->fundamentum.aqua = _aqua;
    regio->fundamentum.libra_lenis = _libra_lenis;
    regio->fundamentum.libra = regio->aqua;
    regio->aqua = 0.0f;
    regio->loca.pondera = _loca;
    regio->loca.flexus = 9.0f;
    regio->sine_plano_aquae = VERUM;   /* pictor aquam pingit */
    /* formula posterior priorem tegit */
    redde terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_PRATUM,
            LOCUS_PRATI)
        && terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_PALUS,
            LOCUS_PALUDIS)
        && terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_LITUS,
            LOCUS_HARENAE)
        && terrenum_minorem_loci_addere(regio,
            TERRENUM_LOCUS_SILVA_ALTA, LOCUS_SILVAE_ALTAE)
        && terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_RUPES,
            LOCUS_SAXI)
        && arboretum_regioni_dare(PLANTAE, PLANTARUM, regio);
}


/* ==================================================
 * Cursus
 * ================================================== */

nomen enumeratio {
    ACTIO_SINISTRORSUM = ZEPHYRUM,
    ACTIO_DEXTRORSUM,
    ACTIO_SURSUM,
    ACTIO_DEORSUM,
    ACTIO_OCULUS_SINISTRORSUM,
    ACTIO_OCULUS_DEXTRORSUM,
    ACTIO_OCULUS_SURSUM,
    ACTIO_OCULUS_DEORSUM,
    ACTIO_CURRIT,
    ACTIO_TEMPUS,
    ACTIO_EXI,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { ACTIO_OCULUS_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_OCULUS_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_OCULUS_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_OCULUS_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { ACTIO_CURRIT, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_CURRIT, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_TEMPUS, LIGAMEN_RUNA, 't' },
    { ACTIO_TEMPUS, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { ACTIO_EXI, LIGAMEN_RUNA, 'q' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

nomen structura {
    constans character* capturae;
    constans character* basis;
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;       /* 0: sine fine */
                   i32  semen;
                   i32  tempus;       /* 0 ver .. III hiems */
                   f32  hora;
                   f32  locus[IV];    /* x, z, gyrus, inclinatio */
                   f32  iter;         /* unitates per secundam */
                   f32  specula;      /* oculus supra humum altius */
                   b32  occulta;
                   b32  fixus;
} Optiones;

nomen structura {
               Piscina* piscina;
               Piscina* quadri;        /* scriptura quadri unius */
           Proscaenium  pro;
              Ligamina  ligamina;
        HorologiumLudi  tempus;
           GradusAequi  gradus;
               Captura  captura;
       TabulaPixelorum* scriptura;
         TerrenumRegio  regio;
         TerrenumVivum  terra;
             Arboretum  arboretum;
        PictrixTextura  aquae_librae;
                   f32  x;
                   f32  z;
                   f32  gyrus;
                   f32  inclinatio;
                   f32  iter;
                   f32  specula;
                   f32  hora;
                   i32  tempus_anni;
                   i32  tempora_nata;  /* bit quodque tempus genitum */
                   i32  quadra;
                   i32  graduum;
                   i32  sigillum;      /* loci omnium graduum */
                   i32  arbores_maximae;
                   b32  fractum;
} Cursus;

hic_manens constans character* constans TEMPORUM_TITULI[] = {
    "spring", "summer", "autumn", "winter"
};


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: vulcanus [-semen N] [-tempus 0..3] [-hora H]\n"
        "                [-locus X,Z,TURN,PITCH] [-iter SPEED]\n"
        "                [-specula HEIGHT] [-magnitudo WxH]\n"
        "                [-occulta] [-fixus] [-quadra N]\n"
        "                [-capturae A,B] [-basis PATH]\n");
    fprintf(stderr,
        "An island with a crater lake: generated terrain on its own\n"
        "height function. -iter walks forward by itself, -specula\n"
        "lifts the camera, -fixus gives the same frames twice.\n");
    redde II;
}

interior b32
_optionem_legere (
              Optiones* o,
    constans character* titulus,
    constans character* valor)
{
    integer latitudo;
    integer altitudo;

    si (strcmp(titulus, "-capturae") == ZEPHYRUM)
    {
        o->capturae = valor;
    }
    alioquin si (strcmp(titulus, "-basis") == ZEPHYRUM)
    {
        o->basis = valor;
    }
    alioquin si (strcmp(titulus, "-quadra") == ZEPHYRUM)
    {
        o->quadra = (i32)atoi(valor);
        redde o->quadra > ZEPHYRUM && o->quadra < 1000000u;
    }
    alioquin si (strcmp(titulus, "-semen") == ZEPHYRUM)
    {
        o->semen = (i32)atoi(valor);
    }
    alioquin si (strcmp(titulus, "-tempus") == ZEPHYRUM)
    {
        o->tempus = (i32)atoi(valor);
        redde o->tempus < ARBORETUM_TEMPORA;
    }
    alioquin si (strcmp(titulus, "-hora") == ZEPHYRUM)
    {
        o->hora = (f32)atof(valor);
    }
    alioquin si (strcmp(titulus, "-iter") == ZEPHYRUM)
    {
        o->iter = (f32)atof(valor);
    }
    alioquin si (strcmp(titulus, "-specula") == ZEPHYRUM)
    {
        o->specula = (f32)atof(valor);
    }
    alioquin si (strcmp(titulus, "-locus") == ZEPHYRUM)
    {
        redde sscanf(valor, "%f,%f,%f,%f", &o->locus[ZEPHYRUM],
            &o->locus[I], &o->locus[II], &o->locus[III]) == IV;
    }
    alioquin si (   strcmp(titulus, "-magnitudo") == ZEPHYRUM
                 && sscanf(valor, "%dx%d", &latitudo, &altitudo) == II
                 && latitudo >= 160 && altitudo >= 90
                 && latitudo <= 7680
                 && altitudo <= 4320)
    {
        o->latitudo = (i32)latitudo;
        o->altitudo = (i32)altitudo;
    }
    alioquin
    {
        redde FALSUM;
    }
    redde VERUM;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->basis     = DIRECTORIUM "/quadrum";
    o->latitudo  = 1280u;
    o->altitudo  = 720u;
    o->semen     = VII;
    o->tempus    = I;
    o->hora      = 10.0f;
    /* in crista, ad lacum spectans */
    o->locus[ZEPHYRUM]  = 0.0f;
    o->locus[I]         = 178.0f;
    o->locus[II]        = 0.0f;
    o->locus[III]       = 14.0f;
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-occulta") == ZEPHYRUM)
        {
            o->occulta = VERUM;
        }
        alioquin si (strcmp(argv[k], "-fixus") == ZEPHYRUM)
        {
            o->fixus = VERUM;
        }
        alioquin si (   k + I < argc
                     && _optionem_legere(o, argv[k], argv[k + I]))
        {
            k++;
        }
        alioquin
        {
            fprintf(stderr, "vulcanus: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Terra viva
 * ================================================== */

/* tessera moritur: pictor statuam eius obliviscatur */
interior vacuum
_tessera_dimissa (
             vacuum* ctx,
    constans Statua* statua)
{
    Cursus* cursus = (Cursus*)ctx;

    si (cursus->pro.sp)
    {
        statua_pictrix_dimittere(cursus->pro.sp, statua);
    }
}

/* formas temporis gignere (semel) et terrae dare; gramen hieme
 * nullum */
interior vacuum
_tempus_ponere (
    Cursus* cursus,
       i32  tempus)
{
    TerrenumArboresLonginquae tabula;
                  GramenMores mores = gramen_mores_ordinarii();
                          i32 k;

    cursus->tempus_anni = tempus % ARBORETUM_TEMPORA;
    si (!(cursus->tempora_nata & ((i32)I << cursus->tempus_anni)))
    {
        per (k = ZEPHYRUM; k < PLANTARUM; k++)
        {
            si (arboretum_genus_gignere(&cursus->arboretum,
                cursus->piscina, k, cursus->tempus_anni) == ZEPHYRUM)
            {
                fprintf(stderr, "vulcanus: plant '%s' has no models\n",
                    PLANTAE[k].terra.titulus);
                cursus->fractum = VERUM;
            }
        }
        cursus->tempora_nata |= (i32)I << cursus->tempus_anni;
    }
    arboretum_tesseris_dare(&cursus->arboretum, cursus->tempus_anni,
        cursus->terra.tesserae);
    si (cursus->terra.longinqua)
    {
        arboretum_longinquas_legere(&cursus->arboretum,
            cursus->tempus_anni, &tabula);
        terrenum_longinqua_arbores_ponere(cursus->terra.longinqua,
            &tabula);
    }
    (vacuum)terrenum_tesserae_gramen_ponere(cursus->terra.tesserae,
        cursus->tempus_anni == III ? NIHIL : &mores, RADIUS_GRAMINIS);
}

interior b32
_terram_struere (
               Cursus* cursus,
    constans Optiones* o)
{
    i32 saxorum;

    terrenum_vivum_initiare(&cursus->terra, cursus->piscina,
        _tessera_dimissa, cursus, fenestra_tempus_ms);
    arboretum_initiare(&cursus->arboretum, PLANTAE, PLANTARUM);
    si (   !_regionem_facere(o->semen, &cursus->regio)
        || !terrenum_vivum_parare(&cursus->terra, &cursus->regio,
               RADIUS_PICTURAE))
    {
        redde FALSUM;
    }
    (vacuum)terrenum_vivum_longinquam_parare(&cursus->terra,
        &cursus->regio, RADIUS_LONGE);
    saxorum = arboretum_saxa_gignere(&cursus->arboretum,
        cursus->piscina);
    (vacuum)terrenum_tesserae_saxa_ponere(cursus->terra.tesserae,
        cursus->arboretum.saxa, saxorum);
    /* species formas AESTATIS pro mensuris longinquis poscunt */
    _tempus_ponere(cursus, I);
    _tempus_ponere(cursus, o->tempus);
    /* passu fixo ordo idem sine filis: quadra eadem bis */
    (vacuum)terrenum_vivum_operarios_parare(&cursus->terra,
        o->fixus ? ZEPHYRUM : -I);
    redde terrenum_vivum_solum_circa(&cursus->terra, cursus->x,
        cursus->z) != NIHIL;
}

/* libra aquae cuiusque cellae ut textura: pictor lacum supra mare
 * pingit */
interior b32
_libras_pingere (
    Cursus* cursus)
{
    i32* pixela = (i32*)piscina_allocare(cursus->quadri,
        LIBRARUM_LATUS * LIBRARUM_LATUS * magnitudo(i32));
    s32 i;
    s32 j;

    si (!pixela)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < LIBRARUM_LATUS; j++)
    {
        per (i = ZEPHYRUM; i < LIBRARUM_LATUS; i++)
        {
            f32 libra = _aqua(NIHIL, ((f32)(i - LIBRARUM_LATUS / II)
                + 0.5f) * LIBRARUM_CELLA, ((f32)(j - LIBRARUM_LATUS
                / II) + 0.5f) * LIBRARUM_CELLA);

            pixela[j * LIBRARUM_LATUS + i]
                = statua_pictrix_libram_scribere(libra, libra > 0.0f);
        }
    }
    cursus->aquae_librae = pictrix_texturam_creare(cursus->pro.pictrix,
        "librae aquae", LIBRARUM_LATUS, LIBRARUM_LATUS,
        PICTRIX_TEXTURA_RGBA8, FALSUM, pixela);
    redde cursus->aquae_librae.ansa != ZEPHYRUM;
}

/* VERUM si quid structum est */
interior b32
_terram_curare (
    Cursus* cursus)
{
    terrenum_vivum_incipere(&cursus->terra);
    si (cursus->terra.longinqua)
    {
        terrenum_vivum_longe_curare(&cursus->terra, cursus->x,
            cursus->z, horologium_ludi_nunc(&cursus->tempus),
            ORA_FORAMINIS);
    }
    redde terrenum_vivum_prope_curare(&cursus->terra, cursus->x,
        cursus->z, cursus->x, cursus->z);
}


/* ==================================================
 * Gradus
 * ================================================== */

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
            Ligamina* l = &cursus->ligamina;
             Eventus  e;
    ModeramenNotitia  notitia;

    fenestra_perscrutari_eventus(cursus->pro.fenestra);
    dum (fenestra_obtinere_eventus(cursus->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            redde FALSUM;
        }
        (vacuum)ligamina_eventum_accipere(l, &e);
    }
    proscaenium_moderamen_colligere(&cursus->pro);
    dum (proscaenium_notitiam_haurire(&cursus->pro, &notitia))
    {
        ligamina_notitiam_accipere(l, &notitia);
    }
    si (ligamina_ictum(l, ACTIO_TEMPUS))
    {
        _tempus_ponere(cursus, cursus->tempus_anni + I);
    }
    redde !ligamina_ictum(l, ACTIO_EXI)
        && !fenestra_debet_claudere(cursus->pro.fenestra);
}

/* oculus per terram it: gyrus 0 septentrionem (-z) spectat */
interior vacuum
_gradi (
    Cursus* cursus)
{
             Ligamina* l        = &cursus->ligamina;
    ModeramenIntentum  ambulat  = ligamina_baculus(l);
    ModeramenIntentum  spectat  = moderamen_lusor_intentum_dexter(
        &l->lusor);
                  f32 celeritas = ligamina_tenta(l, ACTIO_CURRIT)
                      ? 24.0f : 8.0f;
                  f32 latus = celeritas * ligamina_axis(l,
                      ACTIO_SINISTRORSUM, ACTIO_DEXTRORSUM,
                      ambulat.dextrorsum);
                  f32 ante = celeritas * ligamina_axis(l,
                      ACTIO_DEORSUM, ACTIO_SURSUM, ambulat.sursum)
                          + cursus->iter;
                  f64 angulus;
    structura {
        f32 locus[IV];
        i32 prius;
    } vestigium;
              chorda octeti;

    cursus->gyrus += 90.0f * GRADUS_SECUNDAE * ligamina_axis(l,
        ACTIO_OCULUS_SINISTRORSUM, ACTIO_OCULUS_DEXTRORSUM,
        spectat.dextrorsum);
    cursus->inclinatio -= 60.0f * GRADUS_SECUNDAE * ligamina_axis(l,
        ACTIO_OCULUS_DEORSUM, ACTIO_OCULUS_SURSUM, spectat.sursum);
    cursus->inclinatio = cursus->inclinatio < -60.0f ? -60.0f
        : (cursus->inclinatio > 80.0f ? 80.0f : cursus->inclinatio);
    angulus    = (f64)cursus->gyrus * 3.14159265358979 / 180.0;
    cursus->x += GRADUS_SECUNDAE * (latus * (f32)cos(angulus)
        + ante * (f32)sin(angulus));
    cursus->z += GRADUS_SECUNDAE * (latus * (f32)sin(angulus)
        - ante * (f32)cos(angulus));

    vestigium.locus[ZEPHYRUM]  = cursus->x;
    vestigium.locus[I]         = cursus->z;
    vestigium.locus[II]        = cursus->gyrus;
    vestigium.locus[III]       = cursus->inclinatio;
    vestigium.prius            = cursus->sigillum;
    octeti.datum               = (i8*)&vestigium;
    octeti.mensura             = (i32)magnitudo(vestigium);
    cursus->sigillum           = friatio_fnv1a(octeti);
    cursus->graduum++;
}


/* ==================================================
 * Pictura
 * ================================================== */

nomen i32 (*Series)(
    constans TerrenumTesserae* tesserae,
                 StatuaLocata* locatae,
                          i32  capacitas);

interior i32
_seriem_addere (
    Cursus* cursus,
    Series  series,
       i32  maximum)
{
             i32  liberae;
    StatuaLocata* locus = statua_locatae_spatium(cursus->pro.index,
        maximum, &liberae);

    redde statua_locatae_capere(cursus->pro.index, series(
        cursus->terra.tesserae, locus, liberae));
}

interior vacuum
_scaenam_implere (
    Cursus* cursus)
{
    StatuaLocata* locus;
             i32  liberae;
             i32  arbores;

    statua_locatae_vacare(cursus->pro.index);
    (vacuum)_seriem_addere(cursus, terrenum_tesserae_locatas,
        TERRENUM_TESSERAE_MAXIMAE);
    (vacuum)_seriem_addere(cursus, terrenum_tesserae_moles_locatas,
        TERRENUM_TESSERAE_MAXIMAE);
    (vacuum)_seriem_addere(cursus, terrenum_tesserae_gramen_locatas,
        TERRENUM_TESSERAE_MAXIMAE);
    (vacuum)_seriem_addere(cursus, terrenum_tesserae_saxa_locatas,
        SAXA_MAXIMA);
    arbores = _seriem_addere(cursus, terrenum_tesserae_arbores_locatas,
        ARBORES_MAXIMAE);
    si (arbores > cursus->arbores_maximae)
    {
        cursus->arbores_maximae = arbores;
    }
    si (cursus->terra.longinqua)
    {
        locus = statua_locatae_spatium(cursus->pro.index,
            TERRENUM_LONGINQUA_MAXIMAE, &liberae);
        (vacuum)statua_locatae_capere(cursus->pro.index,
            terrenum_longinqua_locatas(cursus->terra.longinqua, locus,
            liberae));
    }
}

interior StatuaPictrixLux
_lucem_facere (
    constans Cursus* cursus)
{
    StatuaPictrixLux lux = diurnum_status(cursus->hora).lux;

    lux.tempus              = (f32)((f64)horologium_ludi_nunc(
        &cursus->tempus) / 1000.0);
    lux.ventus[0]       = 0.12f;
    lux.ventus[I]       = 0.09f;
    lux.nix             = cursus->tempus_anni == III ? 0.8f : 0.0f;
    lux.aqua            = 1.0f;
    lux.aquae_altitudo  = 0.0f;
    lux.aquae_librae    = cursus->aquae_librae;
    lux.aquae_tabula[0]     = -0.5f * (f32)LIBRARUM_LATUS
        * LIBRARUM_CELLA;
    lux.aquae_tabula[I]    = lux.aquae_tabula[0];
    lux.aquae_tabula[II]   = LIBRARUM_CELLA;
    lux.aquae_tabula[III]  = (f32)LIBRARUM_LATUS;
    si (cursus->terra.longinqua)
    {
        /* ubi tesserae propinquae vivunt longinqua tacet */
        memcpy(lux.foramen, cursus->terra.foramen,
            magnitudo(lux.foramen));
        lux.foraminis_ora = ORA_FORAMINIS;
    }
    redde lux;
}

interior StatuaOculus
_oculum_ponere (
    constans Cursus* cursus)
{
    StatuaOculus o;
             f32 humus = terrenum_altitudo(&cursus->regio, cursus->x,
                 cursus->z);
             f32 aqua  = terrenum_aqua_loci(&cursus->regio, cursus->x,
                 cursus->z);

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.locus.x     = cursus->x;
    o.locus.y     = (humus > aqua ? humus : aqua) + STATURA
        + cursus->specula;
    o.locus.z      = cursus->z;
    o.gyrus        = cursus->gyrus;
    o.inclinatio   = cursus->inclinatio;
    o.campus       = 60.0f;
    o.prope        = 0.1f;
    o.illuminatum  = VERUM;
    o.lux          = diurnum_status(cursus->hora).ad_lucem;
    redde o;
}

interior vacuum
_scribere (
                Cursus* cursus,
                   i32  y,
    constans character* textus)
{
    chorda c = chorda_ex_literis(textus, cursus->quadri);

    tabula_pixelorum_pingere_chordam(cursus->scriptura, VII, y + I, c,
        RGB(XX, XXV, XXXV));
    tabula_pixelorum_pingere_chordam(cursus->scriptura, VI, y, c,
        RGB(CCL, CCL, CCXL));
}

interior vacuum
_scripturam_pingere (
    Cursus* cursus)
{
    character textus[C];

    sprintf(textus, "%s  %.0f, %.0f", TEMPORUM_TITULI[
        cursus->tempus_anni], (f64)cursus->x, (f64)cursus->z);
    tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
    _scribere(cursus, V, textus);
    _scribere(cursus, TABULAE_ALTITUDO - XII,
        "WASD walk  Space run  Arrows look  T season  Q quit");
    (vacuum)pictrix_tabulam_pingere(cursus->pro.pictrix,
        cursus->scriptura, VERUM);
}

interior b32
_capere (
                vacuum* ctx,
    constans character* via)
{
    Cursus* cursus = (Cursus*)ctx;

    redde captura_quadrum_scribere(&cursus->captura,
        cursus->pro.pictrix, cursus->piscina, via);
}

interior vacuum
_pingere (
    Cursus* cursus)
{
    StatuaPictrixLux lux     = _lucem_facere(cursus);
        StatuaOculus oculus  = _oculum_ponere(cursus);
                 i32 latitudo;
                 i32 altitudo;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXXX, CLXX,
        CCX)))
    {
        redde;       /* fenestra minuta */
    }
    piscina_vacare(cursus->quadri);
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    _scaenam_implere(cursus);
    si (   statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
           > ZEPHYRUM
        || !statua_locatae_scaenam_pingere(cursus->pro.index,
            cursus->pro.sp, &oculus, ZEPHYRUM, ZEPHYRUM, latitudo,
            altitudo, &lux, NIHIL))
    {
        cursus->fractum = VERUM;
    }
    _scripturam_pingere(cursus);
    si (captura_indicis_curare(&cursus->captura, &cursus->tempus.passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
}


/* ==================================================
 * Principale
 * ================================================== */

interior b32
_fenestram_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "Vulcanus";
    configuratio.latitudo  = o->latitudo;
    configuratio.altitudo  = o->altitudo;
    configuratio.vexilla   = o->occulta ? FENESTRA_OCCULTA
        : (FENESTRA_ORDINARIA | FENESTRA_CENTRATA);
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictiones                 = PICTIONES_MAXIMAE;
    optiones.locatae                   = LOCATAE_MAXIMAE;
    si (o->occulta)
    {
        optiones.pictrix.latitudo = o->latitudo;
        optiones.pictrix.altitudo = o->altitudo;
    }
    si (   !ligamina_initiare(&cursus->ligamina, LIGAMINA, LIGAMINUM,
            ACTIONES)
        || !proscaenium_fenestram_aperire(&cursus->pro, cursus->piscina,
            &configuratio)
        || !proscaenium_pictricem_aperire(&cursus->pro, cursus->piscina,
            &optiones))
    {
        redde FALSUM;
    }
    /* sine moderamine claves manent */
    (vacuum)proscaenium_moderamen_aperire(&cursus->pro,
        cursus->piscina);
    si (!o->occulta)
    {
        fenestra_monstrare(cursus->pro.fenestra);
        fenestra_focus(cursus->pro.fenestra);
    }
    redde VERUM;
}

interior vacuum
_ansa (
               Cursus* cursus,
    constans Optiones* o)
{
    s64 ms;
    i32 gradus;

    horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
    dum (   _iussa_curare(cursus) && !cursus->fractum
         && !horologium_ludi_finitum(&cursus->tempus))
    {
        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            fenestra_expectare_eventus(cursus->pro.fenestra,
                (Mora)horologium_ludi_mora(&cursus->tempus));
            perge;
        }
        per (gradus = gradus_aequi_quot(&cursus->gradus, ms);
            gradus > ZEPHYRUM; gradus--)
        {
            _gradi(cursus);
        }
        (vacuum)_terram_curare(cursus);
        _pingere(cursus);
        cursus->quadra++;
        si (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
        {
            frange;
        }
    }
}

interior integer
_ludere (
               Cursus* cursus,
    constans Optiones* o)
{
    TerrenumTesseraeNumeri n;
               PassusFixus passus;
                       i32 relictae;
                       b32 paratus;

    memset(&passus, ZEPHYRUM, magnitudo(passus));
    si (   o->fixus && (!passus_fixus_initiare(&passus,
        PASSUS_FIXUS_ORDINARIUS) || (o->capturae
        && !passus_fixus_capturas_legere(&passus, o->capturae))))
    {
        redde _usus();
    }
    horologium_ludi_initiare(&cursus->tempus, &passus, XVI, NIHIL);
    cursus->captura.basis  = o->basis;
    cursus->x              = o->locus[ZEPHYRUM];
    cursus->z              = o->locus[I];
    cursus->gyrus          = o->locus[II];
    cursus->inclinatio     = o->locus[III];
    cursus->iter           = o->iter;
    cursus->specula        = o->specula;
    cursus->hora           = o->hora;
    gradus_aequi_initiare(&cursus->gradus, GRADUS_PER_SECUNDAM,
        GRADUS_PER_QUADRUM);
    cursus->scriptura = tabula_pixelorum_creare_nuda(cursus->piscina,
        TABULAE_LATITUDO, TABULAE_ALTITUDO);
    paratus = cursus->scriptura != NIHIL
        && _fenestram_parare(cursus, o) && _libras_pingere(cursus)
        && _terram_struere(cursus, o);
    si (paratus)
    {
        _ansa(cursus, o);
        terrenum_tesserae_numeri(cursus->terra.tesserae, &n);
        imprimere("vulcanus: finis: quadra %u gradus %u locus"
            " %.2f %.2f sigillum %08x tesserae %u plantae %u\n",
            cursus->quadra, cursus->graduum, (f64)cursus->x,
            (f64)cursus->z, cursus->sigillum, n.vivae,
            cursus->arbores_maximae);
    }
    alioquin
    {
        fprintf(stderr, "vulcanus: cannot start (window, graphics"
            " card or memory)\n");
    }
    /* terra ANTE machinam: tesserae pictori nuntiantur */
    terrenum_vivum_claudere(&cursus->terra);
    si (cursus->aquae_librae.ansa)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix,
            cursus->aquae_librae);
    }
    relictae = proscaenium_claudere(&cursus->pro);
    si (relictae > ZEPHYRUM)
    {
        fprintf(stderr, "vulcanus: res machinae relictae: %u\n",
            relictae);
        redde I;
    }
    redde paratus && !cursus->fractum ? ZEPHYRUM : I;
}

integer
principale (
      integer   argc,
    character** argv)
{
    Optiones  o;
     Piscina* piscina;
      Cursus* cursus;
     integer  exitus;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_vulcanus))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("vulcanus", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina  = piscina;
    cursus->quadri   = piscina_generare_dynamicum("vulcanus.quadri",
        LXIV * M);
    exitus           = _ludere(cursus, &o);
    piscina_destruere(cursus->quadri);
    piscina_destruere(piscina);
    redde exitus;
}
