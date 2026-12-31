/* ambulator_aves.c - vide ambulator_aves.h */

#include "ambulator_aves.h"
#include "constitutio_mores.h"
#include "gramen.h"
#include "mathematica.h"
#include "sonus_loci.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define COLLIGENDI_QUADRA  XXX       /* inter collectiones ramorum */
#define SALTUS_LONGUS      30.0f     /* persona translata est */
#define OCULO_NIMIS_PROPE  1.2f      /* avis ante oculum non pingitur */
#define SILVA_DENSA        0.85f     /* quantum silva tollat */
#define CLIVUS_SUMMUS      0.7f
#define SAXETUM_SUMMUM     0.5f
#define LITORIS_IMUM       0.10f     /* supra mare */
#define LITORIS_SUMMUM     3.0f
#define LITORIS_CLIVUS     0.45f
#define LITORIS_BONITAS    0.4f      /* infra quam turdus poscit */
#define MARE_PROPE         16.0f
#define MARE_LONGE         42.0f
#define TEMPESTAS          0.35f     /* pluvia: nemo cantat */
#define VOX_PROPE          9.0f
#define VOX_PROCUL         65.0f
#define VOX_MINIMA         0.02f
#define LACUS_PROPE        25.0f     /* gavia super aquam auditur */
#define LACUS_PROCUL       240.0f
#define AQUA_NULLA         (-100.0f)
#define MARIS_LIBRA        0.05f     /* tam prope mari: mare est */
#define MERSA_NON_PINGITUR 0.7f

hic_manens constans character* constans VOCUM_TITULI[VOCUM_AVIUM] = {
    "avis_turdi_cantus", "avis_turdi_metus", "avis_garruli_clamor",
    "avis_garruli_campana", "avis_cardinalis_cantus",
    "avis_carduelis_volatus", "avis_pari_cantus", "avis_pari_vocatio",
    "avis_lari_clamor", "avis_pici_tympanum", "avis_pici_vocatio",
    "avis_gaviae_ululatus", "avis_gaviae_tremor",
    "avis_gaviae_iubilus", "avis_gaviae_echo",
    "avis_anatis_tetrinnitus", "avis_anatis_murmur",
    "avis_ardeae_clamor", "avis_alcedinis_crepitus"
};

hic_manens constans ConstitutioMos MORES[] = {
    { "aves.turdi", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorAvesMores, aves.turdi),
      "0", "14", "1",
      "Robins around you in spring and summer; 0 for none" },
    { "aves.garruli", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorAvesMores, aves.garruli),
      "0", "8", "1",
      "Blue jays in the group that follows the trees around you" },
    { "aves.cardinales", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorAvesMores, aves.cardinales),
      "0", "6", "1",
      "Cardinals in the trees around you" },
    { "aves.cardueles", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorAvesMores, aves.cardueles),
      "0", "10", "1",
      "Goldfinches in the flock on the meadow, not in winter" },
    { "aves.pari", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorAvesMores, aves.pari),
      "0", "10", "1",
      "Chickadees in the flock in the trees" },
    { "aves.lari", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorAvesMores, aves.lari),
      "0", "12", "1",
      "Gulls around you at the sea" },
    { "aves.pici", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorAvesMores, aves.pici),
      "0", "3", "1",
      "Woodpeckers on the tree trunks around you" },
    { "aves.gaviae", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorAvesMores, aves.gaviae),
      "0", "4", "1",
      "Loons on the lakes, not in winter" },
    { "aves.anates", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorAvesMores, aves.anates),
      "0", "10", "1",
      "Mallards in the flock on the lake, not in winter" },
    { "aves.ardeae", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorAvesMores, aves.ardeae),
      "0", "3", "1",
      "Great blue herons in the shallows, not in winter" },
    { "aves.alcedines", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorAvesMores, aves.alcedines),
      "0", "3", "1",
      "Kingfishers in trees by lakes and streams, not in winter" },
    { "aves.radius", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorAvesMores, aves.radius),
      "25", "80", "5",
      "How far around you birds live" },
    { "aves.metus_turdi", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorAvesMores, aves.metus_turdi),
      "0", "20", "1",
      "How close you can run before robins and most birds fly off" },
    { "aves.metus_garruli", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorAvesMores, aves.metus_garruli),
      "0", "20", "1",
      "How close you can run before blue jays fly off" },
    { "aves.scala", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorAvesMores, scala),
      "0.4", "2.5", "0.1",
      "Size of all these birds; 0.5 is about life size" },
    { "aves.vox", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorAvesMores, vox),
      "0", "1", "0.05",
      "How loud these birds are" }
};

AmbulatorAvesMores
ambulator_aves_mores_ordinarii (vacuum)
{
    AmbulatorAvesMores m;

    m.aves   = aves_mores_ordinarii();
    m.scala  = 1.25f;
    m.vox    = 0.6f;
    redde m;
}

b32
ambulator_aves_constitutio_instituere (
           Constitutio* tabula,
    AmbulatorAvesMores* mores,
      ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "aves", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

b32
ambulator_aves_incipere (
    AmbulatorAves* a,
          Piscina* piscina,
              i64  semen)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->semen   = semen;
    a->ante_z  = 1.0f;
    aves_ramos_initiare(&a->rami);
    aves_incipere(&a->aves, semen);
    a->valet = aves_picturam_struere(&a->pictura, piscina);
    redde a->valet;
}

vacuum
ambulator_aves_sonare (
    AmbulatorAves* a,
     SonusAmbiens* ambiens)
{
    character titulus[LXIV];
          i32 genus;
          i32 k;

    si (!ambiens->piscina)
    {
        redde;
    }
    a->ambiens = ambiens;
    (vacuum)aves_voces_aperire(&a->liber_vocum, ambiens->piscina);
    per (genus = ZEPHYRUM; genus < (i32)VOCUM_AVIUM; genus++)
    {
        per (k = ZEPHYRUM; k < AVIUM_VARIETATES; k++)
        {
            SonusBrevis* s = &a->voces[genus][k];
                    f32* exempla;
                    i32  n;

            sprintf(titulus, "%s_%u", VOCUM_TITULI[genus],
                (insignatus integer)k);
            si (sonus_brevis_parare(ambiens, titulus, NIHIL, ZEPHYRUM,
                s))
            {
                perge;
            }
            n = aves_vocis_longitudo(&a->liber_vocum,
                (AvisVoxGenus)genus, k);
            exempla = (f32*)piscina_allocare(ambiens->piscina,
                ((memoriae_index)n + I) * magnitudo(f32));
            si (!exempla)
            {
                perge;
            }
            s->longitudo  = aves_vocem_reddere(&a->liber_vocum,
                (AvisVoxGenus)genus, k, exempla, n);
            s->exempla    = exempla;
        }
    }
}

vacuum
ambulator_aves_arbores (
            AmbulatorAves* a,
    constans StatuaLocata* arbores,
                      i32  numerus)
{
    si (!a->valet)
    {
        redde;
    }
    a->ramorum_mora--;
    si (a->ramorum_mora > ZEPHYRUM)
    {
        redde;
    }
    aves_ramos_colligere(&a->rami, arbores, numerus, a->persona.x,
        a->persona.z, 60.0f);
    a->ramorum_mora = a->rami.deest ? I : COLLIGENDI_QUADRA;
}

interior f32
_altitudo (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    /* super aquam: superficies eius, ne quis volans mergatur */
    constans TerrenumRegio* regio  = (constans TerrenumRegio*)contextus;
                       f32  solum  = terrenum_altitudo(regio, x, z);
                       f32  aqua   = terrenum_aqua_loci(regio, x, z);

    redde aqua > solum ? aqua : solum;
}

/* litus maris: terra humilis et plana, aqua maris (regio.aqua, non
 * lacus altioris) et prope et longius in eadem directione */
interior f32
_litus (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    hic_manens constans f32 VERSUS[VIII][II] = {
        { 1.0f, 0.0f }, { -1.0f, 0.0f }, { 0.0f, 1.0f }, { 0.0f,
            -1.0f },
        { 0.7f, 0.7f }, { -0.7f, 0.7f }, { 0.7f, -0.7f },
        { -0.7f, -0.7f }
    };
    constans TerrenumRegio* regio = (constans TerrenumRegio*)contextus;
                       f32  supra = terrenum_altitudo(regio, x, z)
                           - regio->aqua;
                       i32 k;
                       i32 j;

    si (   supra < LITORIS_IMUM || supra > LITORIS_SUMMUM
        || terrenum_clivus(regio, x, z) > LITORIS_CLIVUS)
    {
        redde 0.0f;
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        per (j = I; j <= II; j++)
        {
            f32 r     = j == I ? MARE_PROPE : MARE_LONGE;
            f32 m_x   = x + VERSUS[k][ZEPHYRUM] * r;
            f32 m_z   = z + VERSUS[k][I] * r;
            f32 aqua  = terrenum_aqua_loci(regio, m_x, m_z);

            si (   aqua > regio->aqua + 0.5f
                || aqua < regio->aqua - 0.5f
                || terrenum_altitudo(regio, m_x, m_z) > aqua - 0.1f)
            {
                frange;
            }
        }
        si (j > II)
        {
            redde 1.0f;
        }
    }
    redde 0.0f;
}

interior f32
_bonitas (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    constans TerrenumRegio* regio = (constans TerrenumRegio*)contextus;
                       f32  bonitas;

    si (   terrenum_aqua_loci(regio, x, z) > terrenum_altitudo(regio, x,
               z) - 0.1f
        || terrenum_clivus(regio, x, z) > CLIVUS_SUMMUS
        || terrenum_saxetum(regio, x, z) > SAXETUM_SUMMUM)
    {
        redde 0.0f;
    }
    bonitas = 1.0f - SILVA_DENSA * terrenum_silva(regio, x, z);
    /* litus laris relinquitur */
    si (bonitas > LITORIS_BONITAS && _litus(contextus, x, z) > 0.0f)
    {
        redde LITORIS_BONITAS;
    }
    redde bonitas;
}

interior f32
_gramen (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    redde gramen_tegimen((constans TerrenumRegio*)contextus, x, z);
}

interior f32
_lacus (
    vacuum* contextus,
       f32  x,
       f32  z,
       f32* libra)
{
    constans TerrenumRegio* regio  = (constans TerrenumRegio*)contextus;
                       f32  aqua   = terrenum_aqua_loci(regio, x, z);
                       f32  altum;

    si (   aqua < AQUA_NULLA
        || fabs((f64)(aqua - regio->aqua)) < (f64)MARIS_LIBRA)
    {
        redde 0.0f;
    }
    altum   = aqua - terrenum_altitudo(regio, x, z);
    *libra  = aqua;
    redde altum > 0.0f ? altum : 0.0f;
}

interior vacuum
_voces_sonare (
                  AmbulatorAves* a,
    constans AmbulatorAvesMores* mores)
{
    AvisVox vox;

    dum (aves_vocem_haurire(&a->aves, &vox))
    {
        f32 lucrum   = 0.0f;
        f32 positio  = 0.0f;
        b32 gavia    = vox.genus >= VOX_GAVIAE_ULULATUS
            && vox.genus <= VOX_GAVIAE_ECHO;

        a->vocum_ordo++;
        si (!a->ambiens || !(mores->vox > 0.0f))
        {
            perge;
        }
        sonus_loci_fontem_locare(vox.locus.x - a->persona.x,
            vox.locus.z - a->persona.z, a->ante_x, a->ante_z,
            gavia ? LACUS_PROPE : VOX_PROPE,
            gavia ? LACUS_PROCUL : VOX_PROCUL, &lucrum, &positio);
        si (lucrum < VOX_MINIMA)
        {
            perge;
        }
        (vacuum)sonus_brevis_sonare(a->ambiens,
            &a->voces[vox.genus][(a->vocum_ordo * VII)
                % AVIUM_VARIETATES],
            lucrum * mores->vox
                * aves_vocis_amplitudo(&a->liber_vocum, vox.genus),
            positio);
    }
}

b32
ambulator_aves_gradui (
                   AmbulatorAves* a,
     constans AmbulatorAvesMores* mores,
    constans AmbulatorAvesTempus* tempus,
          constans TerrenumRegio* regio,
                             f32  x,
                             f32  y,
                             f32  z,
                             f32  secundae)
{
    AvesLocus l;
          f32 d;
          i32 k;

    si (!a->valet || !(secundae > 0.0f))
    {
        redde FALSUM;
    }
    d = (f32)sqrt((f64)((x - a->persona.x) * (x - a->persona.x)
        + (z - a->persona.z) * (z - a->persona.z)));
    si (!a->persona_nota || d > SALTUS_LONGUS)
    {
        /* translata: aves novae statim adsint */
        aves_incipere(&a->aves, a->semen);
        a->celeritas     = 0.0f;
        a->ramorum_mora  = ZEPHYRUM;
        a->persona_nota  = VERUM;
        d                = 0.0f;
    }
    a->celeritas += (d / secundae - a->celeritas)
        * (secundae > 0.2f ? 1.0f : secundae * 5.0f);
    a->persona.x = x;
    a->persona.y = y;
    a->persona.z = z;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.persona      = a->persona;
    l.celeritas    = a->celeritas;
    l.ante_x       = a->ante_x;
    l.ante_z       = a->ante_z;
    l.hora         = tempus->hora;
    l.tempus_anni  = tempus->tempus_anni;
    l.umor         = tempus->umor;
    l.tempestas    = tempus->pluvia > TEMPESTAS;
    /* regio non mutatur; contextus communis constans non est */
    a->regio           = regio;
    l.terra.contextus  = (vacuum*)(memoriae_index)a->regio;
    l.terra.altitudo   = _altitudo;
    l.terra.bonitas    = _bonitas;
    l.terra.litus      = _litus;
    l.terra.gramen     = _gramen;
    l.terra.lacus      = _lacus;
    l.rami             = a->rami.rami;
    l.ramorum          = a->rami.numerus;
    l.trunci           = a->rami.trunci;
    l.truncorum        = a->rami.truncorum;
    aves_gradi(&a->aves, &mores->aves, &l, secundae);
    _voces_sonare(a, mores);
    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        si (a->aves.aves[k].vivit)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

vacuum
ambulator_aves_locare (
                  AmbulatorAves* a,
    constans AmbulatorAvesMores* mores,
             StereometriaVector  oculus,
                  StatuaLocatae* index)
{
    f32 d_x  = a->persona.x - oculus.x;
    f32 d_z  = a->persona.z - oculus.z;
    f32 d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    i32 k;

    si (!a->valet)
    {
        redde;
    }
    si (d > 0.1f)
    {
        a->ante_x = d_x / d;
        a->ante_z = d_z / d;
    }
    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        constans Avis* b = &a->aves.aves[k];

        si (   !b->vivit
            || (b->sedes == AVIS_SUB_AQUA
                && b->ad.y - b->y > MERSA_NON_PINGITUR)
            || stereometria_longitudo(stereometria_subtrahere(
                stereometria_vector(b->x, b->y, b->z), oculus))
                < OCULO_NIMIS_PROPE)
        {
            perge;
        }
        aves_picturam_locare(&a->pictura, b->genus, aves_forma(b),
            aves_locatio(b->x, b->y, b->z, b->angulus, b->elatio,
                b->inclinatio, mores->scala), b->glans, index);
    }
}

vacuum
ambulator_aves_imprimere (
    constans AmbulatorAves* a)
{
    hic_manens constans character* constans SEDES[] = {
        "in humo", "in ramo", "volat", "in trunco", "in aqua",
        "sub aqua"
    };
    hic_manens constans character* constans GENERA[] = {
        "turdus", "garrulus", "cardinalis", "carduelis", "parus",
        "larus", "picus", "gavia", "anas", "anas femina",
        "ardea", "alcedo"
    };
    i32 k;

    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        constans Avis* b    = &a->aves.aves[k];
                  f32  d_x  = b->x - a->persona.x;
                  f32  d_z  = b->z - a->persona.z;

        si (!b->vivit)
        {
            perge;
        }
        imprimere("ambulator: aves: %s %s, gyrus %.0f, distantia %.1f,"
            " supra personam %.1f, gramen %.2f\n",
            GENERA[b->genus],
            SEDES[b->sedes],
            mathematica_arcus_tangens((f64)d_x, (f64)-d_z) * 57.29578
                + (d_x < 0.0f ? 360.0 : 0.0),
            sqrt((f64)(d_x * d_x + d_z * d_z)),
            (f64)(b->y - a->persona.y),
            a->regio && b->sedes == AVIS_IN_HUMO
                ? (f64)gramen_tegimen(a->regio, b->x, b->z) : 0.0);
    }
}
