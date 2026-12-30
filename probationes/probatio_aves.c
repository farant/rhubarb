/* probatio_aves.c - turdi in prato currunt, garruli in ramis sedent;
 * fugiunt, considunt, nocte tacent */

#include "latina.h"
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
        f32 u  = (f32)(k / VI) * 0.628f;
        f32 v  = (f32)(k % VI) * 1.047f;
        f32 r  = 18.0f + 5.0f * (f32)((k / VI) % IV);

        rami[k].x  = r * (f32)sin((f64)u) + 1.8f * (f32)sin((f64)v);
        rami[k].z  = r * (f32)cos((f64)u) + 1.8f * (f32)cos((f64)v);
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
    i32 actus[V];
    i32 sedes[III];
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
_sectio_mores (vacuum)
{
          Aves a;
     AvesMores m = aves_mores_ordinarii();
     AvesLocus l = _locus();
   Testimonium t;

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
_sectio_metus (vacuum)
{
          Aves a;
     AvesMores m = aves_mores_ordinarii();
     AvesLocus l = _locus();
           i32 k;
           i32 prope;
           f32 d;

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
    l.persona.x  = a.aves[k].x + 2.0f;
    l.persona.y  = a.aves[k].y;
    l.persona.z  = a.aves[k].z;
    l.celeritas  = 6.0f;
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
_sectio_tempora (vacuum)
{
          Aves a;
     AvesMores m = aves_mores_ordinarii();
     AvesLocus l = _locus();
   Testimonium mane;
   Testimonium meridie;
   Testimonium siccum;
   Testimonium madidum;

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
    siccum  = _currere(&a, &m, &l, X * MINUTUM);
    l.umor  = 1.0f;
    aves_incipere(&a, SEMEN);
    madidum = _currere(&a, &m, &l, X * MINUTUM);
    CREDO_VERUM(madidum.actus[AVIS_TRAHIT]
        > II * siccum.actus[AVIS_TRAHIT]);
}

interior vacuum
_sectio_loca (vacuum)
{
          Aves a;
     AvesMores m = aves_mores_ordinarii();
     AvesLocus l = _locus();
           i32 k;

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
_sectio_determinatae (vacuum)
{
    Aves a;
    Aves b;
    AvesMores m = aves_mores_ordinarii();
    AvesLocus l = _locus();

    aves_incipere(&a, SEMEN);
    aves_incipere(&b, SEMEN);
    (vacuum)_currere(&a, &m, &l, MINUTUM);
    (vacuum)_currere(&b, &m, &l, MINUTUM);
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);
}

interior vacuum
_sectio_forma (vacuum)
{
    Avis a;
     i32 k;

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
_sectio_rami (vacuum)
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
        arbores[k].statua    = s;
        arbores[k].matrices  = matrices;
        arbores[k].locatio   = stereometria_identitas();
        arbores[k].locatio.e[XII] = k == I ? 500.0f : 10.0f;
    }
    aves_ramos_initiare(r);
    aves_ramos_colligere(r, arbores, II, 0.0f, 0.0f, 60.0f);
    CREDO_AEQUALIS_I32(r->numerus, f.numerus);
    CREDO_VERUM(fabs((f64)(r->rami[ZEPHYRUM].x - f.loca[ZEPHYRUM].x
        - 10.0f)) < 0.001);
    CREDO_FALSUM(r->deest);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_voces (vacuum)
{
    Piscina* piscina = piscina_generare_dynamicum("voces",
        (memoriae_index)MXXIV * MXXIV);
        f32* e;
        i32  genus;
        i32  n;
        i32  k;
        f32  summum;
        f32  saltus;

    e = (f32*)piscina_allocare(piscina,
        (memoriae_index)144000 * magnitudo(f32));
    CREDO_NECESSE(e != NIHIL);
    CREDO_GRADUS("quaeque vox sonat, intra fines, sine crepitu");
    per (genus = ZEPHYRUM; genus < (i32)VOCUM_AVIUM; genus++)
    {
        n = aves_vocis_longitudo((AvisVoxGenus)genus, I);
        CREDO_VERUM(n > 4800 && n < 144000);
        CREDO_AEQUALIS_I32(aves_vocem_reddere((AvisVoxGenus)genus, I, e,
            144000), n);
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

hic_manens constans CredoSectio SECTIONES[] = {
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "metus", _sectio_metus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempora", _sectio_tempora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "loca", _sectio_loca, NIHIL, NIHIL, NIHIL, NIHIL },
    { "determinatae", _sectio_determinatae, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rami", _sectio_rami, NIHIL, NIHIL, NIHIL, NIHIL },
    { "voces", _sectio_voces, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("aves", SECTIONES);
}
