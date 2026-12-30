/* ambulator_aves.c - vide ambulator_aves.h */

#include "ambulator_aves.h"
#include "constitutio_mores.h"
#include "mathematica.h"
#include "sonus_loci.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define COLLIGENDI_QUADRA  XXX       /* inter collectiones ramorum */
#define SALTUS_LONGUS      30.0f     /* persona translata est */
#define OCULO_NIMIS_PROPE  1.2f      /* avis ante oculum non pingitur */
#define SILVA_DENSA        0.85f     /* pars bonitatis quam silva tollit */
#define CLIVUS_SUMMUS      0.7f
#define SAXETUM_SUMMUM     0.5f
#define TEMPESTAS          0.35f     /* pluvia: nemo cantat */
#define VOX_PROPE          9.0f
#define VOX_PROCUL         65.0f
#define VOX_MINIMA         0.02f

hic_manens constans character* constans VOCUM_TITULI[VOCUM_AVIUM] = {
    "avis_turdi_cantus", "avis_turdi_metus", "avis_garruli_clamor",
    "avis_garruli_campana"
};

/* quam fortiter quaeque inter se sonent */
hic_manens constans f32 VOCUM_VIRES[VOCUM_AVIUM] = {
    0.30f, 0.30f, 0.34f, 0.26f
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
    { "aves.radius", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorAvesMores, aves.radius),
      "25", "80", "5",
      "How far around you robins and jays live" },
    { "aves.metus_turdi", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorAvesMores, aves.metus_turdi),
      "0", "20", "1",
      "How close you can run before robins fly off" },
    { "aves.metus_garruli", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorAvesMores, aves.metus_garruli),
      "0", "20", "1",
      "How close you can run before blue jays fly off" },
    { "aves.scala", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorAvesMores, scala),
      "0.4", "2.5", "0.1",
      "Size of robins and jays; 0.5 is about life size" },
    { "aves.vox", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorAvesMores, vox),
      "0", "1", "0.05",
      "How loud robins and jays are" }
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
            n = aves_vocis_longitudo((AvisVoxGenus)genus, k);
            exempla = (f32*)piscina_allocare(ambiens->piscina,
                ((memoriae_index)n + I) * magnitudo(f32));
            si (!exempla)
            {
                perge;
            }
            s->longitudo  = aves_vocem_reddere((AvisVoxGenus)genus, k,
                exempla, n);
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
    redde terrenum_altitudo((constans TerrenumRegio*)contextus, x, z);
}

interior f32
_bonitas (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    constans TerrenumRegio* regio = (constans TerrenumRegio*)contextus;

    si (   terrenum_aqua_loci(regio, x, z) > terrenum_altitudo(regio, x,
               z) - 0.1f
        || terrenum_clivus(regio, x, z) > CLIVUS_SUMMUS
        || terrenum_saxetum(regio, x, z) > SAXETUM_SUMMUM)
    {
        redde 0.0f;
    }
    redde 1.0f - SILVA_DENSA * terrenum_silva(regio, x, z);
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

        a->vocum_ordo++;
        si (!a->ambiens || !(mores->vox > 0.0f))
        {
            perge;
        }
        sonus_loci_fontem_locare(vox.locus.x - a->persona.x,
            vox.locus.z - a->persona.z, a->ante_x, a->ante_z, VOX_PROPE,
            VOX_PROCUL, &lucrum, &positio);
        si (lucrum < VOX_MINIMA)
        {
            perge;
        }
        (vacuum)sonus_brevis_sonare(a->ambiens,
            &a->voces[vox.genus][(a->vocum_ordo * VII)
                % AVIUM_VARIETATES],
            lucrum * mores->vox * VOCUM_VIRES[vox.genus], positio);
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
    a->persona.x  = x;
    a->persona.y  = y;
    a->persona.z  = z;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.persona          = a->persona;
    l.celeritas        = a->celeritas;
    l.ante_x           = a->ante_x;
    l.ante_z           = a->ante_z;
    l.hora             = tempus->hora;
    l.tempus_anni      = tempus->tempus_anni;
    l.umor             = tempus->umor;
    l.tempestas        = tempus->pluvia > TEMPESTAS;
    /* regio non mutatur; contextus communis constans non est */
    a->regio           = regio;
    l.terra.contextus  = (vacuum*)(memoriae_index)a->regio;
    l.terra.altitudo   = _altitudo;
    l.terra.bonitas    = _bonitas;
    l.rami             = a->rami.rami;
    l.ramorum          = a->rami.numerus;
    aves_gradi(&a->aves, &mores->aves, &l, secundae);
    _voces_sonare(a, mores);
    redde aves_numerus(&a->aves, AVIS_TURDUS) > ZEPHYRUM
        || aves_numerus(&a->aves, AVIS_GARRULUS) > ZEPHYRUM;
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
        "in humo", "in ramo", "volat"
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
            " supra personam %.1f\n",
            b->genus == AVIS_TURDUS ? "turdus" : "garrulus",
            SEDES[b->sedes],
            mathematica_arcus_tangens((f64)d_x, (f64)-d_z) * 57.29578
                + (d_x < 0.0f ? 360.0 : 0.0),
            sqrt((f64)(d_x * d_x + d_z * d_z)),
            (f64)(b->y - a->persona.y));
    }
}
