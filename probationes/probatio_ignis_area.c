/* probatio_ignis_area.c - vide ignis_area.h
 *
 * Cursus scriptus: catena, cistae pulsae, stramineae laesae, dolium
 * iactum; murus interior vicina tegit; bita: digestum fixum.
 */
#include "latina.h"
#include "corpora.h"
#include "credo.h"
#include "ignis_area.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

#define BITORUM_DIGESTUM  0x25E0113Cu
#define GRADUS            1100u

hic_manens IgnisArea AREA;

/* cursum totum agere */
interior i32
_currere (
    Piscina* piscina)
{
    i32 k;

    CREDO_VERUM (ignis_aream_creare(&AREA, piscina));
    per (k = ZEPHYRUM; k < GRADUS; k++)
    {
        IgnisVoluntas v = ignis_areae_dux(&AREA);

        ignis_aream_gradi(&AREA, &v);
        si (AREA.gradus == 500u)
        {
            /* catena quinque; tria post murum integra; tria in imo */
            i32 j;

            per (j = ZEPHYRUM; j < V; j++)
            {
                CREDO_AEQUALIS_I32 ((i32)AREA.dolia[j].status,
                    (i32)IGNIS_ABEST);
            }
            per (j = V; j < VIII; j++)
            {
                CREDO_AEQUALIS_I32 ((i32)AREA.dolia[j].status,
                    (i32)IGNIS_STAT);
            }
        }
    }
    CREDO_VERUM (corpora_sani(AREA.mundus));
    redde ignis_areae_digestum(&AREA);
}

interior vacuum
_sectio_cursus (
    CredoContextus* contextus)
{
    Piscina* piscina = piscina_generare_dynamicum("ignis_area",
        1048576u);
        i32 digestum = _currere(piscina);
        i32 iacent = ZEPHYRUM;
        i32 k;

    (vacuum)contextus;
    per (k = ZEPHYRUM; k < IGNIS_AREAE_STRAMINEAE; k++)
    {
        iacent += AREA.personae[k].vita <= ZEPHYRUM ? I : ZEPHYRUM;
    }
    imprimere("\n    cursus: explosiones %u, iacent %u\n",
        AREA.explosionum, iacent);
    CREDO_VERUM (AREA.explosionum >= VIII);
    CREDO_VERUM (iacent >= II);
    CREDO_AEQUALIS_I32 (AREA.tenetur == -I, VERUM);
    /* iterum: idem */
    CREDO_AEQUALIS_I32 (_currere(piscina), digestum);
    CREDO_VERUM (ignis_aream_incipere(&AREA));
    CREDO_AEQUALIS_I32 (AREA.explosionum, ZEPHYRUM);
    si (digestum != BITORUM_DIGESTUM)
    {
        imprimere("\n    bita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32 (digestum, BITORUM_DIGESTUM);
    piscina_destruere(piscina);
}

/* lusor per murum non it, etiam pulsus */
interior vacuum
_sectio_muri (
    CredoContextus* contextus)
{
         Piscina* piscina = piscina_generare_dynamicum("ignis_area",
        1048576u);
    IgnisVoluntas v;
              i32 k;

    (vacuum)contextus;
    memset(&v, ZEPHYRUM, magnitudo(v));
    CREDO_VERUM (ignis_aream_creare(&AREA, piscina));
    AREA.personae[IGNIS_AREAE_METAE - I].vx = -300.0f;
    v.z = -1.0f;
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        ignis_aream_gradi(&AREA, &v);
    }
    CREDO_VERUM (AREA.personae[IGNIS_AREAE_METAE - I].x
        > -IGNIS_AREAE_LATITUDO + IGNIS_PERSONAE_RADIUS - 0.01f);
    CREDO_VERUM (AREA.personae[IGNIS_AREAE_METAE - I].z
        > -IGNIS_AREAE_PROFUNDITAS + IGNIS_PERSONAE_RADIUS - 0.01f);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "muri", _sectio_muri, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ignis_area", SECTIONES);
}
