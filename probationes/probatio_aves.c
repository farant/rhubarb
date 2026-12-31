/* probatio_aves.c - turdi in prato currunt, garruli in ramis sedent;
 * fugiunt, considunt, nocte tacent */

#include "latina.h"
#include "ambulator_aves.h"
#include "ambulator_silva.h"
#include "aves.h"
#include "aves_pictura.h"
#include "aves_rami.h"
#include "aves_voces.h"
#include "credo.h"
#include "genitor.h"
#include "genitor_betula.h"
#include "piscina.h"
#include "statua.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define TEMPUS   (1.0f / 60.0f)
#define SEMEN    VII
#define RAMORUM  LX
#define MINUTUM  3600

hic_manens AvisLocus rami[RAMORUM];

/* clivus mollis; aqua ubi x < -30 */
interior f32
_altitudo (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    redde 0.1f * x + 0.05f * z;
}

interior f32
_bonitas (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    (vacuum)z;
    redde x < -30.0f ? 0.0f : 1.0f;
}

interior AvesLocus
_locus (vacuum)
{
    AvesLocus l;
          i32 k;

    per (k = ZEPHYRUM; k < RAMORUM; k++)
    {
        /* X arbores, senis ramis */
        f32 u = (f32)(k / VI) * 0.628f;
        f32 v = (f32)(k % VI) * 1.047f;
        f32 r = 18.0f + 5.0f * (f32)((k / VI) % IV);

        rami[k].x = r * (f32)sin((f64)u) + 1.8f * (f32)sin((f64)v);
        rami[k].z = r * (f32)cos((f64)u) + 1.8f * (f32)cos((f64)v);
        rami[k].y  = _altitudo(NIHIL, rami[k].x, rami[k].z) + 5.0f
            + 0.4f * (f32)(k % VI);
    }
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.ante_z          = 1.0f;
    l.hora            = 12.0f;
    l.tempus_anni     = I;
    l.umor            = 0.3f;
    l.terra.altitudo  = _altitudo;
    l.terra.bonitas   = _bonitas;
    l.rami            = rami;
    l.ramorum         = RAMORUM;
    redde l;
}

nomen structura {
    b32 finitae;       /* nullus numerus insanus */
    b32 supra;         /* nemo infra terram */
    b32 continuae;     /* nemo per saltum movetur */
    i32 actus[AVIUM_ACTUS];
    i32 sedes[AVIUM_SEDES];
    i32 voces[VOCUM_AVIUM];
    i32 glandes;
    i32 glandes_positae;
} Testimonium;

/* @gradus gradus currere, omnia testari */
interior Testimonium
_currere (
                  Aves* a,
    constans AvesMores* m,
    constans AvesLocus* l,
                   i32  gradus)
{
    Testimonium t;
           Aves prior;
        AvisVox vox;
            i32 k;
            i32 n;

    memset(&t, ZEPHYRUM, magnitudo(t));
    t.finitae    = VERUM;
    t.supra      = VERUM;
    t.continuae  = VERUM;
    per (n = ZEPHYRUM; n < gradus; n++)
    {
        prior = *a;
        aves_gradi(a, m, l, TEMPUS);
        per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
        {
            constans Avis* b = &a->aves[k];
            constans Avis* p = &prior.aves[k];
                      f32  d;

            si (!b->vivit)
            {
                perge;
            }
            t.finitae = t.finitae && b->x == b->x && b->y == b->y
                && b->z == b->z && b->angulus == b->angulus
                && b->elatio == b->elatio
                && b->inclinatio == b->inclinatio;
            t.supra = t.supra
                && b->y > _altitudo(NIHIL, b->x, b->z) - 0.05f;
            t.actus[b->actus]++;
            t.sedes[b->sedes]++;
            t.glandes += b->glans != FALSUM;
            si (p->vivit && p->genus == b->genus && b->aetas > p->aetas)
            {
                d = (f32)fabs((f64)(b->x - p->x))
                    + (f32)fabs((f64)(b->y - p->y))
                    + (f32)fabs((f64)(b->z - p->z));
                t.continuae = t.continuae && d < 0.6f;
                t.glandes_positae += p->glans && !b->glans
                    && b->sedes == AVIS_IN_HUMO;
            }
        }
        dum (aves_vocem_haurire(a, &vox))
        {
            t.voces[vox.genus]++;
        }
    }
    redde t;
}

interior vacuum
_sectio_mores (
    CredoContextus* c)
{
          Aves a;
     AvesMores m = aves_mores_ordinarii();
     AvesLocus l = _locus();
   Testimonium t;

    (vacuum)c;
    CREDO_GRADUS("copia statim plena");
    aves_incipere(&a, SEMEN);
    (vacuum)_currere(&a, &m, &l, II);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_TURDUS), m.turdi);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_GARRULUS), m.garruli);
    CREDO_GRADUS("decem minuta: omnes actus fiunt");
    t = _currere(&a, &m, &l, X * MINUTUM);
    CREDO_VERUM(t.finitae);
    CREDO_VERUM(t.supra);
    CREDO_VERUM(t.continuae);
    CREDO_VERUM(t.actus[AVIS_QUIESCIT] > ZEPHYRUM);
    CREDO_VERUM(t.actus[AVIS_CURRIT] > ZEPHYRUM);
    CREDO_VERUM(t.actus[AVIS_PETIT] > ZEPHYRUM);
    CREDO_VERUM(t.actus[AVIS_TRAHIT] > ZEPHYRUM);
    CREDO_VERUM(t.actus[AVIS_CLAMAT] > ZEPHYRUM);
    CREDO_VERUM(t.sedes[AVIS_IN_HUMO] > ZEPHYRUM);
    CREDO_VERUM(t.sedes[AVIS_IN_RAMO] > ZEPHYRUM);
    CREDO_VERUM(t.sedes[AVIS_VOLAT] > ZEPHYRUM);
    CREDO_VERUM(t.voces[VOX_TURDI_CANTUS] > ZEPHYRUM);
    CREDO_VERUM(t.voces[VOX_GARRULI_CLAMOR] > ZEPHYRUM);
    CREDO_VERUM(t.glandes_positae > ZEPHYRUM);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_TURDUS), m.turdi);
}

interior vacuum
_sectio_metus (
    CredoContextus* c)
{
          Aves a;
     AvesMores m = aves_mores_ordinarii();
     AvesLocus l = _locus();
           i32 k;
           i32 prope;
           f32 d;

    (vacuum)c;
    CREDO_GRADUS("persona ad turdum currit: evolat et alibi considit");
    aves_incipere(&a, SEMEN);
    m.garruli = ZEPHYRUM;
    (vacuum)_currere(&a, &m, &l, II);
    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        si (a.aves[k].vivit && a.aves[k].sedes == AVIS_IN_HUMO)
        {
            frange;
        }
    }
    CREDO_VERUM(k < AVIUM_MAXIMAE);
    l.persona.x = a.aves[k].x + 2.0f;
    l.persona.y = a.aves[k].y;
    l.persona.z = a.aves[k].z;
    l.celeritas = 6.0f;
    (vacuum)_currere(&a, &m, &l, XXX);
    CREDO_AEQUALIS_I32((i32)a.aves[k].sedes, (i32)AVIS_VOLAT);
    (vacuum)_currere(&a, &m, &l, X * LX);
    prope = ZEPHYRUM;
    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        d = (f32)sqrt((f64)((a.aves[k].x - l.persona.x)
            * (a.aves[k].x - l.persona.x)
            + (a.aves[k].z - l.persona.z)
            * (a.aves[k].z - l.persona.z)));
        prope += a.aves[k].vivit && a.aves[k].sedes == AVIS_IN_HUMO
            && d < m.metus_turdi;
    }
    CREDO_AEQUALIS_I32(prope, ZEPHYRUM);
    CREDO_VERUM(aves_numerus(&a, AVIS_TURDUS) > ZEPHYRUM);
    CREDO_GRADUS("persona longe translata: aves eam sequuntur");
    l.persona.x += 500.0f;
    (vacuum)_currere(&a, &m, &l, X * LX);
    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        CREDO_VERUM(!a.aves[k].vivit
            || fabs((f64)(a.aves[k].x - l.persona.x)) < 90.0);
    }
    CREDO_VERUM(aves_numerus(&a, AVIS_TURDUS) > ZEPHYRUM);
}

interior vacuum
_sectio_tempora (
    CredoContextus* c)
{
          Aves a;
     AvesMores m = aves_mores_ordinarii();
     AvesLocus l = _locus();
   Testimonium mane;
   Testimonium meridie;
   Testimonium siccum;
   Testimonium madidum;

    (vacuum)c;
    CREDO_GRADUS("hieme pauci turdi, garruli manent");
    CREDO_VERUM(aves_petitae(&m, AVIS_TURDUS, III, 12.0f) < III);
    CREDO_AEQUALIS_I32(aves_petitae(&m, AVIS_GARRULUS, III, 12.0f),
        m.garruli);
    CREDO_AEQUALIS_I32(aves_petitae(&m, AVIS_TURDUS, I, 23.0f),
        ZEPHYRUM);
    CREDO_GRADUS("nocte nemo adest nec cantat");
    l.hora = 23.0f;
    aves_incipere(&a, SEMEN);
    mane = _currere(&a, &m, &l, MINUTUM);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_TURDUS), ZEPHYRUM);
    CREDO_AEQUALIS_I32(mane.voces[VOX_TURDI_CANTUS], ZEPHYRUM);
    CREDO_GRADUS("vere mane plus cantatur quam meridie");
    l.tempus_anni  = ZEPHYRUM;
    l.hora         = 5.5f;
    aves_incipere(&a, SEMEN);
    mane    = _currere(&a, &m, &l, X * MINUTUM);
    l.hora  = 12.0f;
    aves_incipere(&a, SEMEN);
    meridie = _currere(&a, &m, &l, X * MINUTUM);
    CREDO_VERUM(mane.voces[VOX_TURDI_CANTUS]
        > II * meridie.voces[VOX_TURDI_CANTUS]);
    CREDO_GRADUS("post pluviam plures vermes");
    l.umor = 0.0f;
    aves_incipere(&a, SEMEN);
    siccum = _currere(&a, &m, &l, X * MINUTUM);
    l.umor = 1.0f;
    aves_incipere(&a, SEMEN);
    madidum = _currere(&a, &m, &l, X * MINUTUM);
    CREDO_VERUM(madidum.actus[AVIS_TRAHIT]
        > II * siccum.actus[AVIS_TRAHIT]);
}

interior vacuum
_sectio_loca (
    CredoContextus* c)
{
          Aves a;
     AvesMores m = aves_mores_ordinarii();
     AvesLocus l = _locus();
           i32 k;

    (vacuum)c;
    CREDO_GRADUS("sine ramis nulli garruli");
    l.ramorum = ZEPHYRUM;
    aves_incipere(&a, SEMEN);
    (vacuum)_currere(&a, &m, &l, MINUTUM);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_GARRULUS), ZEPHYRUM);
    CREDO_VERUM(aves_numerus(&a, AVIS_TURDUS) > ZEPHYRUM);
    CREDO_GRADUS("in aqua nulli turdi");
    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        CREDO_VERUM(!a.aves[k].vivit
            || a.aves[k].sedes != AVIS_IN_HUMO
            || a.aves[k].x >= -30.0f);
    }
    l.persona.x = -300.0f;
    (vacuum)_currere(&a, &m, &l, MINUTUM);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_TURDUS), ZEPHYRUM);
}

interior vacuum
_sectio_determinatae (
    CredoContextus* c)
{
         Aves a;
         Aves b;
    AvesMores m = aves_mores_ordinarii();
    AvesLocus l = _locus();

    (vacuum)c;
    aves_incipere(&a, SEMEN);
    aves_incipere(&b, SEMEN);
    (vacuum)_currere(&a, &m, &l, MINUTUM);
    (vacuum)_currere(&b, &m, &l, MINUTUM);
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
    Avis a;
     i32 k;

    (vacuum)c;
    CREDO_GRADUS("ictus alarum omnes formas percurrit");
    memset(&a, ZEPHYRUM, magnitudo(a));
    a.sedes   = AVIS_VOLAT;
    a.quatit  = VERUM;
    per (k = ZEPHYRUM; k < AVIS_ICTUS; k++)
    {
        a.ala = ((f32)k + 0.5f) / (f32)AVIS_ICTUS;
        CREDO_AEQUALIS_I32(aves_forma(&a), k);
    }
    a.quatit = FALSUM;
    CREDO_AEQUALIS_I32(aves_forma(&a), (i32)AVIS_LABENS);
    a.sedes = AVIS_IN_HUMO;
    a.actus = AVIS_PETIT;
    CREDO_AEQUALIS_I32(aves_forma(&a), (i32)AVIS_PRONA);
    a.actus = AVIS_QUIESCIT;
    a.caput = -I;
    CREDO_AEQUALIS_I32(aves_forma(&a), (i32)AVIS_STANS_DEXTRORSUM);
}

/* rami ex betula vera, et in mundo ubi arbor stat */
interior vacuum
_sectio_rami (
    CredoContextus* c)
{
               Piscina* piscina = piscina_generare_dynamicum("aves",
                   (memoriae_index)MXXIV * MXXIV);
      constans Genitor* g = genitor_betula();
        GenitorPetitio  petitio;
                Statua* s;
    StereometriaMatrix  matrices[VIII];
          StatuaLocata  arbores[II];
              AvesRami* r;
         AvesRamiForma  f;
                   i32  k;
                   b32  in_coma = VERUM;

    (vacuum)c;
    CREDO_NECESSE(piscina && g);
    genitor_petitio_ordinaria(g, &petitio);
    s = genitor_gignere(g, &petitio, piscina);
    r = (AvesRami*)piscina_allocare_ordinatum(piscina, magnitudo(*r),
        VIII);
    CREDO_NECESSE(s != NIHIL && r != NIHIL && s->nodorum <= VIII);
    statua_positura(s, -I, 0.0f, matrices);
    CREDO_GRADUS("betula ramos exteriores praebet");
    CREDO_VERUM(aves_ramos_metiri(s, matrices, &f));
    CREDO_VERUM(f.numerus >= III);
    per (k = ZEPHYRUM; k < f.numerus; k++)
    {
        in_coma = in_coma && f.loca[k].y > 1.5f
            && f.loca[k].x * f.loca[k].x + f.loca[k].z * f.loca[k].z
                > 0.04f;
    }
    CREDO_VERUM(in_coma);
    CREDO_GRADUS("arbor longinqua ramos non dat; propinqua suos");
    memset(arbores, ZEPHYRUM, magnitudo(arbores));
    per (k = ZEPHYRUM; k < II; k++)
    {
        arbores[k].statua          = s;
        arbores[k].matrices        = matrices;
        arbores[k].locatio         = stereometria_identitas();
        arbores[k].locatio.e[XII]  = k == I ? 500.0f : 10.0f;
    }
    aves_ramos_initiare(r);
    aves_ramos_colligere(r, arbores, II, 0.0f, 0.0f, 60.0f);
    CREDO_AEQUALIS_I32(r->numerus, f.numerus);
    CREDO_AEQUALIS_I32(r->truncorum, f.truncorum);
    CREDO_VERUM(fabs((f64)(r->rami[ZEPHYRUM].x - f.loca[ZEPHYRUM].x
        - 10.0f)) < 0.001);
    CREDO_FALSUM(r->deest);
    piscina_destruere(piscina);
}

#define LITUS_AB   40.0f
#define TRUNCORUM  XII

interior f32
_litus (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    (vacuum)z;
    redde x > LITUS_AB && x < LITUS_AB + 12.0f ? 1.0f : 0.0f;
}

/* lari in litore solo stant et saepe volant; picus in truncis solis */
interior vacuum
_sectio_litus_et_trunci (
    CredoContextus* c)
{
           Aves a;
      AvesMores m = aves_mores_ordinarii();
      AvesLocus l = _locus();
    AvisTruncus trunci[TRUNCORUM];
    Testimonium t;
            b32 lari_recte   = VERUM;
            b32 pici_recte   = VERUM;
            b32 plures       = FALSUM;
            i32 larus_volat  = ZEPHYRUM;
            i32 k;
            i32 n;

    (vacuum)c;
    per (k = ZEPHYRUM; k < TRUNCORUM; k++)
    {
        f32 u = (f32)k * 0.52f;

        trunci[k].x = 14.0f * (f32)sin((f64)u);
        trunci[k].z = 14.0f * (f32)cos((f64)u);
        trunci[k].y  = _altitudo(NIHIL, trunci[k].x, trunci[k].z)
            + 2.8f;
        trunci[k].angulus  = u;
    }
    l.terra.litus  = _litus;
    l.trunci       = trunci;
    l.truncorum    = TRUNCORUM;
    l.persona.x    = 0.0f;
    aves_incipere(&a, SEMEN);
    memset(&t, ZEPHYRUM, magnitudo(t));
    CREDO_GRADUS("quinque minuta: quisque in loco suo");
    per (n = ZEPHYRUM; n < V * MINUTUM; n++)
    {
        t = _currere(&a, &m, &l, I);
        si (!t.finitae || !t.supra || !t.continuae)
        {
            frange;
        }
        plures = plures || aves_numerus(&a, AVIS_LARUS) >= III;
        per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
        {
            constans Avis* b = &a.aves[k];

            si (!b->vivit)
            {
                perge;
            }
            si (b->genus == AVIS_LARUS)
            {
                larus_volat += b->sedes == AVIS_VOLAT;
                lari_recte = lari_recte && (b->sedes == AVIS_VOLAT
                    || (b->sedes == AVIS_IN_HUMO
                        && b->x > LITUS_AB - 1.0f));
            }
            si (b->genus == AVIS_PICUS)
            {
                pici_recte = pici_recte && (b->sedes == AVIS_VOLAT
                    || (b->sedes == AVIS_IN_TRUNCO && _altitudo(NIHIL,
                        b->x, b->z) + 2.5f < b->y));
            }
        }
    }
    CREDO_VERUM(t.finitae);
    CREDO_VERUM(t.supra);
    CREDO_VERUM(t.continuae);
    CREDO_VERUM(plures);
    CREDO_VERUM(larus_volat > MINUTUM);
    CREDO_VERUM(lari_recte);
    CREDO_VERUM(pici_recte);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_PICUS), m.pici);
    CREDO_GRADUS("sine litore et truncis: nullus larus, nullus picus");
    l.terra.litus  = NIHIL;
    l.truncorum    = ZEPHYRUM;
    aves_incipere(&a, SEMEN);
    (vacuum)_currere(&a, &m, &l, MINUTUM);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_LARUS), ZEPHYRUM);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_PICUS), ZEPHYRUM);
    CREDO_GRADUS("hieme cardueles absunt");
    CREDO_AEQUALIS_I32(aves_petitae(&m, AVIS_CARDUELIS, III, 12.0f),
        ZEPHYRUM);
}

/* lacus rotundus radii LACUS_RADIUS circa (0, LACUS_MEDIUS) */
#define LACUS_MEDIUS  45.0f
#define LACUS_RADIUS  38.0f
#define LACUS_LIBRA   5.0f

interior f32
_lacus (
    vacuum* contextus,
       f32  x,
       f32  z,
       f32* libra)
{
    f32 r = (f32)sqrt((f64)(x * x + (z - LACUS_MEDIUS)
        * (z - LACUS_MEDIUS)));

    (vacuum)contextus;
    *libra = LACUS_LIBRA;
    redde r < LACUS_RADIUS ? (LACUS_RADIUS - r) * 0.4f : 0.0f;
}

interior f32
_fundus (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    f32 r = (f32)sqrt((f64)(x * x + (z - LACUS_MEDIUS)
        * (z - LACUS_MEDIUS)));

    (vacuum)contextus;
    redde LACUS_LIBRA + (r - LACUS_RADIUS) * 0.4f;
}

nomen structura {
    b32 in_lacu;       /* numquam in terra natat aut emergit */
    b32 continuae;
    i32 mersae;        /* gradus sub aqua */
    i32 volantes;
    i32 voces[VOCUM_AVIUM];
} Gaviae;

interior Gaviae
_gavias_currere (
                  Aves* a,
    constans AvesMores* m,
    constans AvesLocus* l,
                   i32  gradus)
{
     Gaviae g;
       Aves prior;
    AvisVox vox;
        i32 n;
        i32 k;

    memset(&g, ZEPHYRUM, magnitudo(g));
    g.in_lacu    = VERUM;
    g.continuae  = VERUM;
    per (n = ZEPHYRUM; n < gradus; n++)
    {
        prior = *a;
        aves_gradi(a, m, l, TEMPUS);
        per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
        {
            constans Avis* b      = &a->aves[k];
            constans Avis* p      = &prior.aves[k];
                      f32  libra  = 0.0f;

            si (!b->vivit || b->genus != AVIS_GAVIA)
            {
                perge;
            }
            g.mersae    += b->sedes == AVIS_SUB_AQUA;
            g.volantes  += b->sedes == AVIS_VOLAT;
            g.in_lacu = g.in_lacu && (b->sedes == AVIS_VOLAT
                || _lacus(NIHIL, b->x, b->z, &libra) > 0.0f);
            si (p->vivit && b->aetas > p->aetas)
            {
                g.continuae = g.continuae
                    && fabs((f64)(b->x - p->x)) < 0.4
                    && fabs((f64)(b->y - p->y)) < 0.4
                    && fabs((f64)(b->z - p->z)) < 0.4;
            }
        }
        dum (aves_vocem_haurire(a, &vox))
        {
            g.voces[vox.genus]++;
        }
    }
    redde g;
}

interior vacuum
_sectio_lacus (
    CredoContextus* c)
{
         Aves a;
    AvesMores m = aves_mores_ordinarii();
    AvesLocus l = _locus();
       Gaviae g;
          i32 meridie;
          i32 k;
          i32 mersae = ZEPHYRUM;

    (vacuum)c;
    l.terra.altitudo  = _fundus;
    l.terra.lacus     = _lacus;
    l.persona.y       = LACUS_LIBRA + 2.8f;
    CREDO_GRADUS("nocte solae gaviae adsunt, in lacu, et ululant");
    l.hora = 22.0f;
    aves_incipere(&a, SEMEN);
    g = _gavias_currere(&a, &m, &l, X * MINUTUM);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_GAVIA), m.gaviae);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_TURDUS), ZEPHYRUM);
    CREDO_VERUM(g.in_lacu);
    CREDO_VERUM(g.continuae);
    CREDO_VERUM(g.mersae > MINUTUM);
    CREDO_VERUM(g.voces[VOX_GAVIAE_ULULATUS] >= X);
    CREDO_VERUM(g.voces[VOX_GAVIAE_ECHO] >= IV);
    CREDO_VERUM(g.voces[VOX_GAVIAE_ECHO]
        <= g.voces[VOX_GAVIAE_ULULATUS]);
    CREDO_VERUM(g.voces[VOX_GAVIAE_IUBILUS] > ZEPHYRUM);
    CREDO_GRADUS("meridie rarius");
    l.hora = 12.0f;
    aves_incipere(&a, SEMEN);
    meridie  = g.voces[VOX_GAVIAE_ULULATUS];
    g        = _gavias_currere(&a, &m, &l, X * MINUTUM);
    CREDO_VERUM(g.voces[VOX_GAVIAE_ULULATUS] * III < meridie);
    CREDO_AEQUALIS_I32(g.voces[VOX_GAVIAE_IUBILUS], ZEPHYRUM);
    CREDO_GRADUS("persona prope: mergitur et longius emergit");
    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        Avis* b = &a.aves[k];
         f32  d;
         i32  n;

        per (n = ZEPHYRUM; n < MINUTUM && b->vivit
            && b->genus == AVIS_GAVIA && b->sedes == AVIS_SUB_AQUA; n++)
        {
            aves_gradi(&a, &m, &l, TEMPUS);
        }
        si (   !b->vivit || b->genus != AVIS_GAVIA
            || b->sedes != AVIS_IN_AQUA)
        {
            perge;
        }
        l.persona.x = b->x + 5.0f;
        l.persona.y = LACUS_LIBRA;
        l.persona.z = b->z;
        per (n = ZEPHYRUM; n < LX && b->sedes == AVIS_IN_AQUA; n++)
        {
            aves_gradi(&a, &m, &l, TEMPUS);
        }
        si (b->sedes != AVIS_SUB_AQUA)
        {
            /* in angusto avolat */
            CREDO_VERUM(b->sedes == AVIS_VOLAT);
            perge;
        }
        mersae++;
        per (n = ZEPHYRUM; n < MINUTUM && b->sedes == AVIS_SUB_AQUA;
            n++)
        {
            aves_gradi(&a, &m, &l, TEMPUS);
        }
        CREDO_VERUM(b->sedes == AVIS_IN_AQUA);
        d = (f32)sqrt((f64)((b->x - l.persona.x) * (b->x - l.persona.x)
            + (b->z - l.persona.z) * (b->z - l.persona.z)));
        CREDO_VERUM(d > 10.0f);
    }
    CREDO_VERUM(mersae > ZEPHYRUM);
    CREDO_GRADUS("hieme et sine lacu nullae");
    CREDO_AEQUALIS_I32(aves_petitae(&m, AVIS_GAVIA, III, 22.0f),
        ZEPHYRUM);
    l            = _locus();
    aves_incipere(&a, SEMEN);
    (vacuum)_gavias_currere(&a, &m, &l, MINUTUM);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_GAVIA), ZEPHYRUM);
}

/* ut in ambulatore: super lacum superficies aquae */
interior f32
_superficies (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    f32 solum = _fundus(contextus, x, z);

    redde solum < LACUS_LIBRA ? LACUS_LIBRA : solum;
}

nomen structura {
    b32 bene;            /* quaeque sede sua */
    b32 continuae;
    i32 actus[AVIUM_GENERA][AVIUM_ACTUS];
    i32 volantes[AVIUM_GENERA];
    i32 voces[VOCUM_AVIUM];
    i32 desilit;         /* alcedo aquam tangit */
    i32 simul;           /* plurimae anates simul volantes */
} Aquaticae;

interior Aquaticae
_aquaticas_currere (
                  Aves* a,
    constans AvesMores* m,
    constans AvesLocus* l,
                   i32  gradus)
{
    Aquaticae t;
         Aves prior;
      AvisVox vox;
          i32 n;
          i32 k;

    memset(&t, ZEPHYRUM, magnitudo(t));
    t.bene       = VERUM;
    t.continuae  = VERUM;
    per (n = ZEPHYRUM; n < gradus; n++)
    {
        i32 volant = ZEPHYRUM;

        prior = *a;
        aves_gradi(a, m, l, TEMPUS);
        per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
        {
            constans Avis* b      = &a->aves[k];
            constans Avis* p      = &prior.aves[k];
                      f32  libra  = 0.0f;
                      f32  altum;

            si (!b->vivit || b->genus <= AVIS_GAVIA)
            {
                perge;
            }
            altum = _lacus(NIHIL, b->x, b->z, &libra);
            t.actus[b->genus][b->actus]++;
            t.volantes[b->genus] += b->sedes == AVIS_VOLAT;
            si (aves_natat(b->genus))
            {
                volant += b->sedes == AVIS_VOLAT;
                t.bene = t.bene && (b->sedes == AVIS_VOLAT
                    || (b->sedes == AVIS_IN_AQUA && altum > 0.0f));
            }
            si (b->genus == AVIS_ARDEA)
            {
                t.bene = t.bene && (b->sedes == AVIS_VOLAT
                    || (b->sedes == AVIS_IN_HUMO && altum > 0.0f
                        && altum < 0.6f
                        && fabs((f64)(b->y - _fundus(NIHIL, b->x,
                            b->z))) < 0.05));
            }
            si (b->genus == AVIS_ALCEDO)
            {
                t.bene = t.bene && (b->sedes == AVIS_VOLAT
                    || b->sedes == AVIS_IN_RAMO);
                t.desilit += p->vivit && p->morsus && !b->morsus;
            }
            si (p->vivit && b->aetas > p->aetas)
            {
                t.continuae = t.continuae
                    && fabs((f64)(b->x - p->x)) < 0.5
                    && fabs((f64)(b->y - p->y)) < 0.5
                    && fabs((f64)(b->z - p->z)) < 0.5;
            }
        }
        t.simul = volant > t.simul ? volant : t.simul;
        dum (aves_vocem_haurire(a, &vox))
        {
            t.voces[vox.genus]++;
        }
    }
    redde t;
}

/* anates, ardea, alcedo */
interior vacuum
_sectio_aquaticae (
    CredoContextus* c)
{
         Aves a;
    AvesMores m = aves_mores_ordinarii();
    AvesLocus l = _locus();
    Aquaticae t;
          i32 k;

    (vacuum)c;
    l.terra.altitudo  = _superficies;
    l.terra.lacus     = _lacus;
    l.persona.y       = LACUS_LIBRA + 2.8f;
    per (k = ZEPHYRUM; k < RAMORUM; k++)
    {
        rami[k].y = LACUS_LIBRA + 3.0f + 0.3f * (f32)(k % VI);
    }
    CREDO_GRADUS("interdiu adsunt, quaeque sede sua");
    aves_incipere(&a, SEMEN);
    t = _aquaticas_currere(&a, &m, &l, X * MINUTUM);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_ANAS)
        + aves_numerus(&a, AVIS_ANAS_FEMINA), m.anates);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_ARDEA), m.ardeae);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_ALCEDO), m.alcedines);
    CREDO_VERUM(t.bene);
    CREDO_VERUM(t.continuae);
    CREDO_GRADUS("anates gregem servant");
    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        constans Avis* b = &a.aves[k];

        si (b->vivit && aves_natat(b->genus) && b->genus != AVIS_GAVIA)
        {
            CREDO_VERUM(fabs((f64)(b->x
                - a.greges[AVIS_ANAS].sedes.x)) < 16.0);
            CREDO_VERUM(fabs((f64)(b->z
                - a.greges[AVIS_ANAS].sedes.z)) < 16.0);
        }
    }
    CREDO_GRADUS("anates caudas erigunt et tetrinniunt");
    CREDO_VERUM(t.actus[AVIS_ANAS][AVIS_PETIT] > MINUTUM);
    CREDO_VERUM(t.actus[AVIS_ANAS_FEMINA][AVIS_PETIT] > MINUTUM);
    CREDO_VERUM(t.voces[VOX_ANATIS_TETRINNITUS] > II);
    CREDO_VERUM(t.voces[VOX_ANATIS_MURMUR] > II);
    CREDO_GRADUS("ardea plerumque immota stat, insidiatur, ferit");
    CREDO_VERUM(t.actus[AVIS_ARDEA][AVIS_QUIESCIT]
        > t.actus[AVIS_ARDEA][AVIS_CURRIT] * III);
    CREDO_VERUM(t.actus[AVIS_ARDEA][AVIS_TRAHIT] > ZEPHYRUM);
    CREDO_VERUM(t.actus[AVIS_ARDEA][AVIS_PETIT] > ZEPHYRUM);
    CREDO_GRADUS("alcedo crepitat et in aquam desilit");
    CREDO_VERUM(t.voces[VOX_ALCEDINIS_CREPITUS] > II);
    CREDO_VERUM(t.desilit > II);
    CREDO_GRADUS("persona prope anatem: omnes simul surgunt");
    per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
    {
        constans Avis* b = &a.aves[k];

        si (   b->vivit && b->genus == AVIS_ANAS
            && b->sedes == AVIS_IN_AQUA)
        {
            l.persona.x = b->x + 2.0f;
            l.persona.y = LACUS_LIBRA;
            l.persona.z = b->z;
            frange;
        }
    }
    t = _aquaticas_currere(&a, &m, &l, II * LX);
    CREDO_VERUM(t.simul >= III);
    CREDO_GRADUS("nocte, hieme, sine lacu nullae");
    CREDO_AEQUALIS_I32(aves_petitae(&m, AVIS_ANAS, I, 23.0f), ZEPHYRUM);
    CREDO_AEQUALIS_I32(aves_petitae(&m, AVIS_ARDEA, III, 12.0f),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(aves_petitae(&m, AVIS_ALCEDO, III, 12.0f),
        ZEPHYRUM);
    l = _locus();
    aves_incipere(&a, SEMEN);
    (vacuum)_aquaticas_currere(&a, &m, &l, MINUTUM);
    CREDO_AEQUALIS_I32(aves_numerus(&a, AVIS_ANAS)
        + aves_numerus(&a, AVIS_ARDEA) + aves_numerus(&a, AVIS_ALCEDO),
        ZEPHYRUM);
}

/* fasciae: gramen altum et solum nudum alternant */
interior f32
_gramen (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    (vacuum)z;
    redde ((s32)floor((f64)(x / 6.0f)) & I) ? 1.0f : 0.1f;
}

/* litus declive: harena nuda fascia angusta ad aquam est */
interior f32
_clivus_litoris (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    (vacuum)z;
    redde x < LITUS_AB ? 0.0f : (x - LITUS_AB) * 0.1f;
}

interior f32
_gramen_litoris (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    (vacuum)z;
    redde x > LITUS_AB + 2.0f ? 1.0f : 0.0f;
}

/* aves humi loca nuda praeferunt */
interior vacuum
_sectio_gramen (
    CredoContextus* c)
{
         Aves a;
    AvesMores m      = aves_mores_ordinarii();
    AvesLocus l      = _locus();
          i32 nudi   = ZEPHYRUM;
          i32 tecti  = ZEPHYRUM;
          i32 k;
          i32 n;

    (vacuum)c;
    l.terra.gramen  = _gramen;
    l.tempus_anni   = ZEPHYRUM;
    aves_incipere(&a, SEMEN);
    CREDO_GRADUS("duo minuta: plerique in solo nudo");
    per (n = ZEPHYRUM; n < II * MINUTUM; n++)
    {
        (vacuum)_currere(&a, &m, &l, I);
        per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
        {
            constans Avis* b = &a.aves[k];

            si (b->vivit && b->sedes == AVIS_IN_HUMO)
            {
                si (_gramen(NIHIL, b->x, b->z) < 0.5f)
                {
                    nudi++;
                }
                alioquin
                {
                    tecti++;
                }
            }
        }
    }
    imprimere("    in solo nudo %u, in gramine alto %u\n",
        (insignatus integer)nudi, (insignatus integer)tecti);
    CREDO_VERUM(nudi + tecti > MINUTUM);
    CREDO_VERUM(nudi > III * tecti);

    CREDO_GRADUS("lari ad aquam descendunt");
    l.terra.gramen    = _gramen_litoris;
    l.terra.altitudo  = _clivus_litoris;
    l.terra.litus     = _litus;
    l.tempus_anni     = I;
    nudi              = ZEPHYRUM;
    tecti             = ZEPHYRUM;
    aves_incipere(&a, SEMEN);
    per (n = ZEPHYRUM; n < II * MINUTUM; n++)
    {
        (vacuum)_currere(&a, &m, &l, I);
        per (k = ZEPHYRUM; k < AVIUM_MAXIMAE; k++)
        {
            constans Avis* b = &a.aves[k];

            si (   b->vivit && b->genus == AVIS_LARUS
                && b->sedes == AVIS_IN_HUMO)
            {
                nudi   += b->x <= LITUS_AB + 2.0f;
                tecti  += b->x > LITUS_AB + 2.0f;
            }
        }
    }
    imprimere("    lari: in harena nuda %u, in gramine %u\n",
        (insignatus integer)nudi, (insignatus integer)tecti);
    CREDO_VERUM(nudi > II * tecti);
    CREDO_VERUM(nudi > MINUTUM);
}

interior vacuum
_sectio_voces (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("voces",
        (memoriae_index)MXXIV * MXXIV);
    AviumVoces  v;
           f32* e;
           i32  genus;
           i32  n;
           i32  k;
           f32  summum;
           f32  saltus;

    (vacuum)c;
    e = (f32*)piscina_allocare(piscina,
        (memoriae_index)240000 * magnitudo(f32));
    CREDO_NECESSE(e != NIHIL);
    CREDO_NECESSE(aves_voces_aperire(&v, piscina));
    CREDO_GRADUS("quaeque vox sonat, intra fines, sine crepitu");
    per (genus = ZEPHYRUM; genus < (i32)VOCUM_AVIUM; genus++)
    {
        n = aves_vocis_longitudo(&v, (AvisVoxGenus)genus, I);
        CREDO_VERUM(n > 4800 && n < 240000);
        CREDO_AEQUALIS_I32(aves_vocem_reddere(&v,
            (AvisVoxGenus)genus, I, e, 240000), n);
        summum = 0.0f;
        per (k = ZEPHYRUM; k < n; k++)
        {
            summum = e[k] > summum ? e[k]
                : -e[k] > summum ? -e[k] : summum;
        }
        saltus = (f32)fabs((f64)e[n - I]);
        CREDO_VERUM(summum > 0.25f && summum < 0.999f);
        CREDO_VERUM(fabs((f64)e[ZEPHYRUM]) < 0.01 && saltus < 0.01f);
    }
    piscina_destruere(piscina);
}

/* SonusAmbiensVia: nulla plagula adest, voces ergo generantur */
interior b32
_via_nulla (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    (vacuum)contextus;
    (vacuum)fons;
    (vacuum)via;
    (vacuum)mensura;
    redde FALSUM;
}

/* modulus ambulatoris in terra vera: voces parantur, exitus clausus
 * manet, quaeque avis pingitur */
interior vacuum
_sectio_ambulator (
    CredoContextus* c)
{
                Piscina* piscina = piscina_generare_dynamicum("ambul",
                    (memoriae_index)MXXIV * MXXIV);
          TerrenumRegio regio = ambulator_regio(VII,
              TERRENUM_PLAGA_PINETUM);
     AmbulatorAvesMores  m = ambulator_aves_mores_ordinarii();
    AmbulatorAvesTempus  tempus;
      SonusAmbiensForma  forma;
           SonusAmbiens* ambiens;
          AmbulatorAves* a;
          StatuaLocatae* index;
                    i32  n;
                    i32  k;
                    b32  adsunt = FALSUM;

    (vacuum)c;
    CREDO_NECESSE(piscina != NIHIL);
    a = (AmbulatorAves*)piscina_allocare_ordinatum(piscina,
        magnitudo(*a), VIII);
    ambiens = (SonusAmbiens*)piscina_allocare_ordinatum(piscina,
        magnitudo(*ambiens), VIII);
    index = statua_locatae_creare(piscina, AMBULATOR_AVES_LOCATAE);
    CREDO_NECESSE(a && ambiens && index);
    CREDO_NECESSE(ambulator_aves_incipere(a, piscina, SEMEN));
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.titulus  = "aves";
    forma.volumen  = 1.0f;
    forma.via      = _via_nulla;
    (vacuum)sonus_ambiens_initiare(ambiens, &forma, piscina);
    CREDO_GRADUS("quaeque vox et varietas exempla habet");
    ambulator_aves_sonare(a, ambiens);
    per (k = ZEPHYRUM; k < (i32)VOCUM_AVIUM * AVIUM_VARIETATES; k++)
    {
        constans SonusBrevis* s = &a->voces[k / AVIUM_VARIETATES]
            [k % AVIUM_VARIETATES];

        CREDO_VERUM(s->exempla != NIHIL && s->longitudo > ZEPHYRUM);
    }
    CREDO_GRADUS("turdi circa personam vivunt et pinguntur");
    memset(&tempus, ZEPHYRUM, magnitudo(tempus));
    tempus.hora         = 10.0f;
    tempus.tempus_anni  = I;
    per (k = ZEPHYRUM; k < X * LX; k++)
    {
        adsunt = ambulator_aves_gradui(a, &m, &tempus, &regio, 128.0f,
            terrenum_altitudo(&regio, 128.0f, 128.0f), 128.0f, TEMPUS);
    }
    CREDO_VERUM(adsunt);
    ambulator_aves_locare(a, &m, stereometria_vector(128.0f, 60.0f,
        136.0f), index);
    (vacuum)statua_locatae_omnes(index, &n);
    CREDO_VERUM(n >= aves_numerus(&a->aves, AVIS_TURDUS));
    CREDO_VERUM(n <= AMBULATOR_AVES_LOCATAE);
    CREDO_GRADUS("translata persona: aves novae statim adsunt");
    CREDO_VERUM(ambulator_aves_gradui(a, &m, &tempus, &regio, 700.0f,
        terrenum_altitudo(&regio, 700.0f, 128.0f), 128.0f, TEMPUS)
        || aves_numerus(&a->aves, AVIS_TURDUS) == ZEPHYRUM);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "metus", _sectio_metus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempora", _sectio_tempora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "loca", _sectio_loca, NIHIL, NIHIL, NIHIL, NIHIL },
    { "determinatae", _sectio_determinatae, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rami", _sectio_rami, NIHIL, NIHIL, NIHIL, NIHIL },
    { "litus et trunci", _sectio_litus_et_trunci, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "lacus", _sectio_lacus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aquaticae", _sectio_aquaticae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gramen", _sectio_gramen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "voces", _sectio_voces, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ambulator", _sectio_ambulator, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("aves", SECTIONES);
}
