/* probatio_ambulator_viae.c - viae insulae verae formas petrae
 * circumeunt: nulla via per pinnam, iugum, cataractam, tholum, acus,
 * struem aut circum it */

#include "latina.h"
#include "ambulator_graniti.h"
#include "ambulator_schisti.h"
#include "ambulator_sedes.h"
#include "ambulator_viae.h"
#include "credo.h"
#include "orbis.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "terrenum.h"
#include <stdio.h>
#include <string.h>

#define LATUS_INSULAE  DXII
#define CADUNT         89.0f
#define INCLINATIO     28.0f
#define PARTES         XVI      /* loci inter duo puncta viae */
#define SPATIUM        5.0f     /* via lata 2.5, viator quiescens 2.5 */

interior constans character*
_genus (
    i32 genus)
{
    hic_manens constans character* constans TITULI[] = {
        "cataracta", "pinnae", "iugum", "acus", "dimidius", "tholus",
        "strues", "circus"
    };

    redde genus < (i32)(magnitudo(TITULI) / magnitudo(TITULI[ZEPHYRUM]))
        ? TITULI[genus] : "?";
}

/* spatium proximum formae et forma ipsa */
interior f32
_proxima (
         constans AmbulatorSchisti*  s,
                               f32   x,
                               f32   z,
    constans AmbulatorSchistiLocus** locus)
{
    f32 optimum = 1.0e9f;
    i32 k;

    per (k = ZEPHYRUM; k < s->locorum; k++)
    {
        AmbulatorSchisti unus = *s;
                     f32 d;

        unus.loca     = s->loca + k;
        unus.locorum  = I;
        d             = ambulator_schisti_spatium(&unus, x, z);
        si (d < optimum)
        {
            optimum  = d;
            *locus   = &s->loca[k];
        }
    }
    redde optimum;
}

interior vacuum
_insulam_probare (
    s32 semen)
{
                 Piscina* piscina = piscina_generare_dynamicum(
                     "probatio_ambulator_viae", (memoriae_index)M * M);
             OrbisMundus mundus  = orbis_mundus((i32)semen);
           TerrenumRegio regio   = terrenum_regio((i32)semen,
               TERRENUM_PLAGA_PINETUM);
     AmbulatorSedesMores mores   = ambulator_sedes_mores_ordinarii(
         semen, (s32)LATUS_INSULAE);
      constans character* vitium;
           OrbisTerrenum* orbis;
          AmbulatorSedes* sedes;
        AmbulatorSchisti  schisti;
        AmbulatorGraniti  graniti;
           AmbulatorViae* viae;
                     f32  minimum  = 1.0e9f;
                     i32  malae    = ZEPHYRUM;
                     s32  r;
                     s32  p;
                     s32  e;

    CREDO_NECESSE (piscina != NIHIL);
    mundus.formula.insulae_latus = LATUS_INSULAE;
    orbis = orbis_terrenum_insulam_parare(piscina, &mundus,
        LATUS_INSULAE + LXIV, &regio, &vitium);
    CREDO_NECESSE (orbis != NIHIL && orbis->loca != NIHIL);
    /* ordo idem qui in ambulatore */
    CREDO_NECESSE (ambulator_schisti_incipere(&schisti, piscina,
        orbis->loca, orbis->locorum, orbis->cataractae, &regio, CADUNT,
        INCLINATIO, 100.0f, ZEPHYRUM, NIHIL, NIHIL));
    ambulator_schisti_regioni_dare(&schisti, &regio);
    CREDO_NECESSE (ambulator_graniti_incipere(&graniti, piscina,
        orbis->loca, orbis->locorum, &regio, 100.0f, ZEPHYRUM, NIHIL,
        NIHIL));
    ambulator_graniti_regioni_dare(&graniti, &schisti, &regio);
    sedes = (AmbulatorSedes*)piscina_allocare(piscina,
        magnitudo(*sedes));
    viae = (AmbulatorViae*)piscina_allocare(piscina, magnitudo(*viae));
    CREDO_NECESSE (sedes != NIHIL && viae != NIHIL);
    (vacuum)ambulator_sedes_parare(sedes, piscina, orbis, &mores,
        &regio);
    CREDO_NECESSE (ambulator_vias_parare(viae, piscina, orbis, &regio,
        LATUS_INSULAE, VERUM, NIHIL));
    CREDO_NECESSE (viae->viae != NIHIL);
    per (r = ZEPHYRUM; r < viae->viae->viarum; r++)
    {
        constans OrbisVia* via = &viae->viae->viae[r];

        per (p = via->primum; p + I < via->primum + via->numerus; p++)
        {
            constans OrbisViaePunctum* a = &viae->viae->puncta[p];
            constans OrbisViaePunctum* b = a + I;

            per (e = ZEPHYRUM; e < PARTES; e++)
            {
                constans AmbulatorSchistiLocus* q = NIHIL;
                f32 t = (f32)e / (f32)PARTES;
                f32 x = ((f32)a->x * (1.0f - t) + (f32)b->x * t)
                    / (f32)ORBIS_VIARUM_UNITAS;
                f32 z = ((f32)a->z * (1.0f - t) + (f32)b->z * t)
                    / (f32)ORBIS_VIARUM_UNITAS;
                f32 d = regio.nudum(regio.nudi_datum, x, z);

                minimum = d < minimum ? d : minimum;
                si (d < SPATIUM && malae++ < XX)
                {
                    constans AmbulatorSchistiLocus* w = NIHIL;
                    f32 c = _proxima(&schisti, x, z, &q);
                    f32 g = _proxima(&graniti.formae, x, z, &w);

                    si (g < c)
                    {
                        c = g;
                        q = w;
                    }
                    g = _proxima(&graniti.strues, x, z, &w);
                    q = g < c ? w : q;
                    imprimere("  via %d (%.0f %.0f): %.1f a forma %s\n",
                        (integer)r, (f64)x, (f64)z, (f64)d,
                        q ? _genus(q->genus) : "?");
                }
            }
        }
    }
    imprimere("  insula %d: viae %d, puncta %d, minimum %.1f,"
        " propiora %u\n", (integer)semen, (integer)viae->viae->viarum,
        (integer)viae->viae->punctorum, (f64)minimum,
        (insignatus integer)malae);
    CREDO_VERUM (viae->viae->viarum > X);
    CREDO_AEQUALIS_I32 (malae, ZEPHYRUM);
    ambulator_schisti_finire(&schisti);
    ambulator_schisti_finire(&graniti.formae);
    ambulator_schisti_finire(&graniti.strues);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_insulae (
    CredoContextus* c)
{
    s32 semen;

    (vacuum)c;
    per (semen = I; semen <= III; semen++)
    {
        _insulam_probare(semen);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "insulae", _sectio_insulae, NIHIL, NIHIL, "gravis", NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_viae", SECTIONES);
}
