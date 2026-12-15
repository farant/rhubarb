/* r2_situla.c - bin/r2_situla: situlae R2 et serae earum ex
 * descriptione (project-specs/aerarium-plan.md T7). Hic solum
 * principale: verba et cursus in lib/r2_instrumentum.c et
 * lib/r2_gubernatio.c stant (usus in include/r2_instrumentum.h).
 *
 * Aedificatio: ./tools/r2_situla_struere.sh -> bin/r2_situla. */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/r2_situla.c"/> */
#include "latina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "http.h"
#include "piscina.h"
#include "provenientia.h"
#include "r2_instrumentum.h"
#include <stdio.h>

externus constans ProvenientiaRelatio provenientia_r2_situla;

s32
principale (
      integer   argc,
    character** argv)
{
              Piscina* p;
    ChordaAedificator* lineae;
    ChordaAedificator* monita;
               chorda  textus;
              integer  exitus;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_r2_situla))
    {
        redde ZEPHYRUM;
    }
    p       = piscina_generare_dynamicum("r2_situla", MXXIV * MXXIV);
    lineae  = chorda_aedificator_creare(p, MXXIV);
    monita  = chorda_aedificator_creare(p, MXXIV);
    /* descriptor ZEPHYRUM: introitus ordinarius */
    exitus  = r2_instrumentum_currere(argc, argv, ZEPHYRUM,
                  http_vectura_ordinaria(), lineae, monita, p);
    textus  = chorda_aedificator_finire(lineae);
    si (textus.mensura > ZEPHYRUM)
    {
        fwrite(textus.datum, I, textus.mensura, stdout);
    }
    textus = chorda_aedificator_finire(monita);
    si (textus.mensura > ZEPHYRUM)
    {
        fwrite(textus.datum, I, textus.mensura, stderr);
    }
    piscina_destruere(p);
    redde (s32)exitus;
}
