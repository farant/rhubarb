/* probatio_ambulator_vicani.c - vicani in oppidis veris: in viis manent,
 * muros non intrant; vide ambulator_vicani.h */

#include "latina.h"
#include "ambulator_vicani.h"
#include "credo.h"
#include "incola_motus.h"
#include "oppidum_munia_statua.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define OPPIDA      X
#define INCOLARUM   20
#define QUADRA      18000     /* minuta decem */
#define DT          (1.0f / 30.0f)

interior vacuum
_sectio_oppida (
    CredoContextus* c)
{
    i32 semen;

    per (semen = I; semen <= OPPIDA; semen++)
    {
            OppidumPraecepta  praecepta = oppidum_praecepta_ordinaria();
        constans OppidumRete* oppidi;
                OppidumLocus* locus;
                OppidumMunia* munia;
                         i32  plenae  = ZEPHYRUM;
                         i32  cocta   = ZEPHYRUM;
                         s32  opera   = 0;
                         s32  prior[INCOLARUM];
                     Oppidum* o;
                    VitaRete  rete;
                  IncolaVita* v;
                     Piscina* piscina;
                         i32  in_muro  = ZEPHYRUM;
                         i32  exempla  = ZEPHYRUM;
                         i32  eunt     = ZEPHYRUM;
                         f32  viae[INCOLARUM];
                         s32  q;
                         s32  k;

        (vacuum)c;
        CREDO_GRADUS("oppidum ex semine");
        piscina = piscina_generare_dynamicum("oppidum", M * M);
        CREDO_NECESSE(piscina != NIHIL);
        praecepta.semen = semen;
        locus = (OppidumLocus*)piscina_allocare_ordinatum(piscina,
            magnitudo(OppidumLocus), VIII);
        CREDO_NECESSE(locus != NIHIL);
        memset(locus, ZEPHYRUM, magnitudo(*locus));
        locus->clivus.semen  = semen;
        o = oppidum_struere(piscina, &praecepta, oppidum_clivi_altitudo,
            &locus->clivus);
        CREDO_NECESSE(o != NIHIL);
        locus->oppidum  = o;
        munia = oppidum_munia_struere(piscina, o,
            oppidum_rete_nudum_struere(piscina, o),
            oppidum_munia_formae());
        CREDO_NECESSE(munia != NIHIL);
        oppidum_munia_occupare(o, munia);
        oppidi = oppidum_rete_struere(piscina, o);
        CREDO_NECESSE(oppidi != NIHIL);
        CREDO_NECESSE(ambulator_vicorum_rete(piscina, locus, oppidi,
            munia, &rete));
        v = incola_vitam_creare(piscina, &rete, semen, INCOLARUM);
        CREDO_NECESSE(v != NIHIL);
        memset(viae, ZEPHYRUM, magnitudo(viae));
        memset(prior, ZEPHYRUM, magnitudo(prior));
        per (k = 0; k < rete.stationum; k++)
        {
            opera += rete.stationes[k].opus ? 1 : 0;
        }
        per (q = 0; q < QUADRA; q++)
        {
            f32 x[INCOLARUM];

            per (k = 0; k < INCOLARUM; k++)
            {
                x[k] = v->incolae[k].x;
            }
            incola_vitam_agere(v, DT, NIHIL);
            per (k = 0; k < INCOLARUM; k++)
            {
                constans VitaIncola* a = &v->incolae[k];

                viae[k]   += (f32)fabs((f64)(a->x - x[k]));
                plenae    += a->res != prior[k]
                    && (a->res == (s32)INCOLAE_INSTRUMENTUM_SITULA_PLENA
                    || a->res
                        == (s32)INCOLAE_INSTRUMENTUM_CORBIS_PLENA);
                prior[k]  = a->res;
                cocta     += a->munus == VITA_MUNUS_PISTOR && a->status
                    == VITA_OPERATUR;
                si (q % 30 == 0)
                {
                    s32 t_x = (s32)((a->x - OPPIDUM_LOCUS_X)
                        * (f32)OPPIDUM_UNITAS);
                    s32 t_z = (s32)((a->z - OPPIDUM_LOCUS_Z)
                        * (f32)OPPIDUM_UNITAS);

                    exempla++;
                    in_muro += oppidum_obstaculum(o, t_x, t_z)
                        < OPPIDUM_UNITAS / V ? (i32)I : (i32)ZEPHYRUM;
                }
            }
        }
        per (k = 0; k < INCOLARUM; k++)
        {
            eunt += viae[k] > 4.0f ? (i32)I : (i32)ZEPHYRUM;
        }
        imprimere("  semen %u: puncta %ld, stationes %ld, in muro %u ex "
            "%u, eunt %u, raedarius %ld\n", (insignatus integer)semen,
            (longus)rete.punctorum, (longus)rete.stationum,
            (insignatus integer)in_muro, (insignatus integer)exempla,
            (insignatus integer)eunt, (longus)v->incolae[0].munus);
        imprimere("    stationes operum %ld, plenae %u, pistor %u\n",
            (longus)opera, (insignatus integer)plenae,
            (insignatus integer)cocta);
        CREDO_VERUM(opera >= IV);
        CREDO_VERUM(plenae > ZEPHYRUM);
        CREDO_VERUM(cocta > ZEPHYRUM);
        CREDO_VERUM(in_muro * C < exempla);
        CREDO_VERUM(eunt >= X);
        CREDO_AEQUALIS_S32(v->incolae[0].munus, VITA_MUNUS_RAEDARIUS);
        piscina_destruere(piscina);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "oppida", _sectio_oppida, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_vicani", SECTIONES);
}
