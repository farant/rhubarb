/* tools/avium_specimen.c - bin/avium_specimen: aves parvae
 * (aves_pictura.h) in plagulam PNG
 *
 * Usus: bin/avium_specimen [-series] [-gyrus GRADUS]
 *       [-inclinatio GRADUS]
 *           [-visa UNITATES] [-magnitudo LxA] [-basis VIA]
 *   sine -series: turdus et garrulus stantes, prope
 *   -novae:       cardinalis, carduelis, parus, larus, picus
 *   -lacus:       gavia in aqua et volans
 *   -aquaticae:   anates, ardea, alcedo
 *   -series:      positurae omnes, ordo unus vel plures per genus
 * Fenestra semper occulta est; exitus VIA.png.
 */

/* <aedilis obiectum="build/fabrica/provenientia/avium_specimen.c"/> */

#include "latina.h"
#include "aves_pictura.h"
#include "captura.h"
#include "delineare_mandata.h"
#include "filum.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_avium_specimen;

#define PI            3.14159265f
#define DIRECTORIUM   "build/aves"
#define LOCATAE       CXXVIII
#define CAMPUS        16.0f

nomen structura {
         Piscina* piscina;
     Proscaenium  pro;
         Captura  captura;
     AvesPictura  aves;
    FormaLocanda  humus;
    FormaLocanda  ramus;
    FormaLocanda  truncus;
} Cursus;

nomen structura {
    constans character* basis;
                   i32  latitudo;
                   i32  altitudo;
                duplex  gyrus;
                duplex  inclinatio;
                duplex  visa;
                   b32  series;
                   b32  novae;
                   b32  lacus;
                   b32  aquaticae;
} Optiones;

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: avium_specimen [-series] [-novae] [-lacus]\n"
        "       [-aquaticae] [-gyrus DEG]\n"
        "       [-inclinatio DEG] [-visa UNITS]\n"
        "       [-magnitudo WxH] [-basis PATH]\n"
        "Draws the robin and the blue jay (-novae: the other five)\n"
        "to PATH.png (-lacus: the loon on water), hidden window.\n"
        "-series shows every pose of both.\n");
    redde II;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer k;
    integer l;
    integer a;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->basis       = DIRECTORIUM "/aves";
    o->latitudo    = 1600u;
    o->altitudo    = 900u;
    o->gyrus       = 0.0;
    o->inclinatio  = 12.0;
    per (k = I; k < argc; k++)
    {
        constans character* valor = k + I < argc ? argv[k + I] : NIHIL;

        si (strcmp(argv[k], "-series") == ZEPHYRUM)
        {
            o->series = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-novae") == ZEPHYRUM)
        {
            o->novae = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-aquaticae") == ZEPHYRUM)
        {
            o->lacus      = VERUM;
            o->aquaticae  = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-lacus") == ZEPHYRUM)
        {
            o->lacus = VERUM;
            perge;
        }
        si (!valor)
        {
            redde FALSUM;
        }
        si (strcmp(argv[k], "-basis") == ZEPHYRUM)
        {
            o->basis = valor;
        }
        alioquin si (   strcmp(argv[k], "-magnitudo") == ZEPHYRUM
                     && sscanf(valor, "%dx%d", &l, &a) == II && l >= 160
                     && a >= 90 && l <= 7680 && a <= 4320)
        {
            o->latitudo = (i32)l;
            o->altitudo = (i32)a;
        }
        alioquin si (!(   (strcmp(argv[k], "-gyrus") == ZEPHYRUM
                           && sscanf(valor, "%lf", &o->gyrus) == I)
                       || (strcmp(argv[k], "-inclinatio") == ZEPHYRUM
                           && sscanf(valor, "%lf", &o->inclinatio) == I)
                       || (strcmp(argv[k], "-visa") == ZEPHYRUM
                           && sscanf(valor, "%lf", &o->visa) == I)))
        {
            redde FALSUM;
        }
        k++;
    }
    si (o->visa <= 0.0)
    {
        o->visa =
            o->series ? 5.4 : o->lacus ? 5.6 : o->novae ? 3.4 : 1.25;
    }
    redde VERUM;
}

interior b32
_locum_struere (
    Cursus* cursus,
       b32  lacus)
{
    StatuaStructor* s = statua_structor_creare(cursus->piscina);
               s32  m = lacus
                   ? statua_structor_materia(s, 74.0f, 104.0f, 124.0f,
                       FALSUM)
                   : statua_structor_materia(s, 108.0f, 128.0f, 74.0f,
                       FALSUM);

    statua_structor_capsa(s, m, stereometria_vector(0.0f, -1.0f, 0.0f),
        stereometria_vector(120.0f, 1.0f, 120.0f));
    si (!forma_locanda_finire(cursus->piscina, s, &cursus->humus))
    {
        redde FALSUM;
    }
    s = statua_structor_creare(cursus->piscina);
    m = statua_structor_materia(s, 112.0f, 98.0f, 82.0f, FALSUM);
    statua_structor_tubus(s, m, stereometria_vector(-0.42f, -0.10f,
        0.02f), 0.05f, stereometria_vector(0.42f, -0.08f, 0.02f),
        0.036f,
        VII, 0.0f, 1.0f, VERUM);
    si (!forma_locanda_finire(cursus->piscina, s, &cursus->ramus))
    {
        redde FALSUM;
    }
    s = statua_structor_creare(cursus->piscina);
    m = statua_structor_materia(s, 112.0f, 98.0f, 82.0f, FALSUM);
    statua_structor_tubus(s, m, stereometria_vector(0.0f, 0.0f, 0.0f),
        0.21f, stereometria_vector(0.0f, 2.4f, 0.0f), 0.19f, XII, 0.0f,
        1.0f, VERUM);
    redde forma_locanda_finire(cursus->piscina, s, &cursus->truncus);
}

interior vacuum
_avem (
       Cursus* cursus,
    AvisGenus  genus,
          i32  forma,
          f32  x,
          f32  y,
          f32  z,
          f32  gradus,
          b32  glans)
{
    aves_picturam_locare(&cursus->aves, genus, forma, aves_locatio(x, y,
        z, gradus * PI / 180.0f, 0.0f, 0.0f, 1.0f), glans,
        cursus->pro.index);
}

interior vacuum
_scaenam_ponere (
               Cursus* cursus,
    constans Optiones* o)
{
    i32 genus;
    i32 k;

    forma_locanda_addere(cursus->pro.index, &cursus->humus, 0.0f, 0.0f,
        0.0f, 0.0f);
    si (o->aquaticae)
    {
        /* anates a sinistra, ardeae in medio, alcedines in palo */
        _avem(cursus, AVIS_ANAS, AVIS_STANS, -2.55f, 0.0f, 1.0f, 60.0f,
            FALSUM);
        _avem(cursus, AVIS_ANAS_FEMINA, AVIS_STANS_SINISTRORSUM, -1.55f,
            0.0f, 0.9f, 55.0f, FALSUM);
        _avem(cursus, AVIS_ANAS, AVIS_PRONA, -2.5f, 0.0f, -0.6f, 70.0f,
            FALSUM);
        _avem(cursus, AVIS_ANAS_FEMINA, AVIS_CANTANS, -1.5f, 0.0f,
            -0.6f, 75.0f, FALSUM);
        _avem(cursus, AVIS_ANAS, I, -2.5f, 1.25f, -0.6f, 60.0f, FALSUM);
        _avem(cursus, AVIS_ANAS_FEMINA, IV, -1.45f, 1.45f, -0.6f, 60.0f,
            FALSUM);
        _avem(cursus, AVIS_ARDEA, AVIS_STANS, -0.35f, 0.0f, 0.4f, 72.0f,
            FALSUM);
        _avem(cursus, AVIS_ARDEA, AVIS_PRONA, 0.65f, 0.0f, 0.4f, 72.0f,
            FALSUM);
        _avem(cursus, AVIS_ARDEA, I, 0.25f, 1.75f, -0.6f, 65.0f,
            FALSUM);
        forma_locanda_addere(cursus->pro.index, &cursus->ramus, 2.1f,
            0.62f, 0.4f, 0.0f);
        _avem(cursus, AVIS_ALCEDO, AVIS_STANS, 1.78f, 0.575f, 0.4f,
            62.0f, FALSUM);
        _avem(cursus, AVIS_ALCEDO, AVIS_CANTANS, 2.44f, 0.575f, 0.4f,
            -50.0f, FALSUM);
        _avem(cursus, AVIS_ALCEDO, II, 2.2f, 1.6f, 0.0f, 62.0f, FALSUM);
        redde;
    }
    si (o->lacus)
    {
        /* in aqua: prope ordo unus, longius alter; supra volantes */
        _avem(cursus, AVIS_GAVIA, AVIS_STANS, -1.75f, 0.0f, 0.9f, 62.0f,
            FALSUM);
        _avem(cursus, AVIS_GAVIA, AVIS_STANS_SINISTRORSUM, -0.35f, 0.0f,
            0.9f, -50.0f, FALSUM);
        _avem(cursus, AVIS_GAVIA, AVIS_CANTANS, 1.25f, 0.0f, 0.9f,
            78.0f, FALSUM);
        _avem(cursus, AVIS_GAVIA, AVIS_CURRENS_SINISTRO, -1.9f, 0.0f,
            -1.3f, 40.0f, FALSUM);
        _avem(cursus, AVIS_GAVIA, AVIS_TRAHENS, 0.0f, 0.0f, -1.3f,
            70.0f, FALSUM);
        _avem(cursus, AVIS_GAVIA, AVIS_PRONA, 1.75f, 0.0f, -1.3f, 74.0f,
            FALSUM);
        _avem(cursus, AVIS_GAVIA, I, -1.0f, 1.55f, -2.0f, 60.0f,
            FALSUM);
        _avem(cursus, AVIS_GAVIA, IV, 1.2f, 1.65f, -2.0f, 60.0f,
            FALSUM);
        redde;
    }
    si (o->novae && !o->series)
    {
        hic_manens constans f32 LOCI[V] = { -0.95f, -0.42f, 0.0f, 0.55f,
            1.22f };

        per (k = ZEPHYRUM; k < IV; k++)
        {
            _avem(cursus, (AvisGenus)((i32)AVIS_CARDINALIS + k),
                AVIS_STANS, LOCI[k], 0.0f, 0.0f, k < II ? 52.0f
                    : -52.0f, FALSUM);
        }
        forma_locanda_addere(cursus->pro.index, &cursus->truncus,
            LOCI[IV], 0.0f, 0.0f, 0.0f);
        _avem(cursus, AVIS_PICUS, AVIS_HAERENS, LOCI[IV] - 0.20f, 0.55f,
            0.0f, 90.0f, FALSUM);
        redde;
    }
    si (!o->series)
    {
        _avem(cursus, AVIS_TURDUS, AVIS_STANS, -0.46f, 0.0f, 0.0f,
            52.0f, FALSUM);
        forma_locanda_addere(cursus->pro.index, &cursus->ramus, 0.46f,
            0.10f, 0.0f, 0.0f);
        _avem(cursus, AVIS_GARRULUS, AVIS_STANS, 0.46f, 0.055f, 0.0f,
            -52.0f, FALSUM);
        redde;
    }
    per (genus = o->novae ? (i32)AVIS_CARDINALIS : ZEPHYRUM;
        genus < (o->novae ? (i32)AVIS_GAVIA : (i32)AVIS_CARDINALIS);
        genus++)
    {
        f32 z = o->novae ? ((f32)genus - 4.0f) * 2.0f
            : genus ? 1.3f : -1.3f;

        per (k = ZEPHYRUM; k <= (i32)AVIS_LABENS; k++)
        {
            _avem(cursus, (AvisGenus)genus, k, ((f32)k - 4.0f) * 1.02f,
                1.15f, z, 35.0f, FALSUM);
        }
        per (k = (i32)AVIS_STANS; k < (i32)AVIS_HAERENS; k++)
        {
            _avem(cursus, (AvisGenus)genus, k, ((f32)(k
                - (i32)AVIS_STANS) - 3.5f) * 0.95f, 0.0f, z, 60.0f,
                genus == (i32)AVIS_GARRULUS
                    && k == (i32)AVIS_STANS);
        }
    }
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

interior b32
_pingere (
               Cursus* cursus,
    constans Optiones* o)
{
      StatuaPictrixLux lux        = statua_pictrix_lux_ordinaria();
    StereometriaVector axis       = statua_oculi_axis((f32)o->gyrus,
        (f32)o->inclinatio);
                   f32 distantia  = (f32)o->visa * 0.5f / (f32)tan(
                       (f64)(CAMPUS * 0.5f * PI / 180.0f));
                   f32 medium     = o->series || o->lacus ? 0.75f
                       : o->novae ? 0.50f : 0.30f;
          StatuaOculus oculus;
             character via[CCLVI];
                   b32 bene;

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = stereometria_vector(-axis.x * distantia,
        medium - axis.y * distantia, -axis.z * distantia);
    oculus.gyrus            = (f32)o->gyrus;
    oculus.inclinatio       = (f32)o->inclinatio;
    oculus.campus           = CAMPUS;
    oculus.prope            = 0.2f;
    oculus.illuminatum      = VERUM;
    oculus.lux              = stereometria_vector(-0.45f, 1.0f, 0.65f);
    lux.nebulae_densitas    = 0.0f;
    lux.umbrarum_distantia  = (f32)o->visa * 1.6f + distantia;
    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXX, CL,
        CLXXX)))
    {
        redde FALSUM;
    }
    bene = statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
        == ZEPHYRUM && statua_locatae_scaenam_pingere(cursus->pro.index,
        cursus->pro.sp, &oculus, ZEPHYRUM, ZEPHYRUM, o->latitudo,
        o->altitudo, &lux, NIHIL);
    sprintf(via, "%.240s.png", o->basis);
    bene = bene && _capere(cursus, via);
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
    imprimere("avium_specimen: %s\n", bene ? via : "fractum");
    redde bene;
}

interior b32
_aperire (
               Cursus* cursus,
    constans Optiones* o)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus               = "Aves";
    configuratio.latitudo              = o->latitudo;
    configuratio.altitudo              = o->altitudo;
    configuratio.vexilla               = FENESTRA_OCCULTA;
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictrix.latitudo          = o->latitudo;
    optiones.pictrix.altitudo          = o->altitudo;
    optiones.pictiones                 = 1024u;
    optiones.locatae                   = LOCATAE;
    redde filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        && proscaenium_fenestram_aperire(&cursus->pro, cursus->piscina,
            &configuratio)
        && proscaenium_pictricem_aperire(&cursus->pro, cursus->piscina,
            &optiones);
}

integer
principale (
      integer   argc,
    character** argv)
{
    Optiones  o;
      Cursus* cursus;
     Piscina* piscina;
         i32  genus;
         i32  k;
         b32  bene = FALSUM;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_avium_specimen))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("avium_specimen", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina = piscina;
    si (   _aperire(cursus, &o)
        && aves_picturam_struere(&cursus->aves, piscina)
        && _locum_struere(cursus, o.lacus))
    {
        per (genus = ZEPHYRUM; genus < (i32)AVIUM_GENERA; genus++)
        {
            i32 stantis = cursus->aves.formae[genus][AVIS_STANS]
                .statua->indicum / III;
            i32 volantis = ZEPHYRUM;

            per (k = ZEPHYRUM; k < AVIS_ICTUS; k++)
            {
                i32 n = cursus->aves.formae[genus][k].statua->indicum
                    / III;

                volantis = n > volantis ? n : volantis;
            }
            imprimere("genus %u: triangula %u stans, %u volans\n",
                (insignatus integer)genus, (insignatus integer)stantis,
                (insignatus integer)volantis);
        }
        _scaenam_ponere(cursus, &o);
        bene = _pingere(cursus, &o);
    }
    alioquin
    {
        fprintf(stderr, "avium_specimen: cannot open graphics\n");
    }
    (vacuum)proscaenium_claudere(&cursus->pro);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
