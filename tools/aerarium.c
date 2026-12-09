/* aerarium.c - bin/aerarium: secreta domus sub phrasi sigillata
 * (project-specs/aerarium-plan.md T5; villa-spec IX, segmentum I).
 * Hic solum principale: verba, rogationes et exitus in
 * lib/aerarium_instrumentum.c stant (usus in
 * include/aerarium_instrumentum.h).
 *
 * Aedificatio: ./tools/aerarium_struere.sh -> bin/aerarium. */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/aerarium.c"/> */
#include "latina.h"
#include "aerarium_instrumentum.h"
#include "provenientia.h"

externus constans ProvenientiaRelatio provenientia_aerarium;

s32
principale (
      integer   argc,
    character** argv)
{
    si (provenientia_respondere((s32)argc, argv,
        &provenientia_aerarium))
    {
        redde ZEPHYRUM;
    }
    redde (s32)aerarium_instrumentum_currere(argc, argv);
}
