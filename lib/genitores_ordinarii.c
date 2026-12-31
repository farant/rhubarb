/* genitores_ordinarii.c - vide genitores_ordinarii.h */
#include "genitores_ordinarii.h"
#include "genitor_acer.h"
#include "genitor_acus_graniti.h"
#include "genitor_conifera.h"
#include "genitor_betula.h"
#include "genitor_cautes.h"
#include "genitor_conus_tofi.h"
#include "genitor_culmus.h"
#include "genitor_cupressus.h"
#include "genitor_filix.h"
#include "genitor_frutex.h"
#include "genitor_granitum.h"
#include "genitor_cataracta_schisti.h"
#include "genitor_circus_graniti.h"
#include "genitor_hedera.h"
#include "genitor_iugum_schisti.h"
#include "genitor_lapis.h"
#include "genitor_latifolia.h"
#include "genitor_pinnae_schisti.h"
#include "genitor_rupes_schisti.h"
#include "genitor_rupes_tofi.h"
#include "genitor_saxum.h"
#include "genitor_schistus.h"
#include "genitor_scopulus.h"
#include "genitor_strues_graniti.h"
#include "genitor_tentorium.h"
#include "genitor_tholus_graniti.h"

nomen constans Genitor* (*GenitorNominator)(vacuum);

/* ordo hic ordo indicis est (visus ambulatoris eum monstrat) */
hic_manens constans GenitorNominator ORDINARII[] = {
    genitor_betula,
    genitor_lapis,
    genitor_granitum,
    genitor_saxum,
    genitor_scopulus,
    genitor_cautes,
    genitor_acer,
    genitor_picea,
    genitor_pinus,
    genitor_betula_lutea,
    genitor_betula_in_saxo,
    genitor_abies,
    genitor_ammophila,
    genitor_typha,
    genitor_vaccinium,
    genitor_tentorium,
    genitor_schistus,
    genitor_rupes_schisti,
    genitor_pinnae_schisti,
    genitor_iugum_schisti,
    genitor_cataracta_schisti,
    genitor_athyrium,
    genitor_polystichum,
    genitor_fagus,
    genitor_fraxinus,
    genitor_tilia,
    genitor_corylus,
    genitor_castanea,
    genitor_ilex,
    genitor_pinea,
    genitor_cupressus,
    genitor_genista,
    genitor_phyllitis,
    genitor_hedera,
    genitor_rupes_tofi,
    genitor_conus_tofi,
    genitor_tholus_graniti,
    genitor_strues_graniti,
    genitor_acus_graniti,
    genitor_circus_graniti
};

b32
genitores_ordinarios_addere (
    Genitores* index)
{
    b32 omnes = VERUM;
    i32 k;

    per (k = ZEPHYRUM; k < (i32)(magnitudo(ORDINARII)
        / magnitudo(ORDINARII[ZEPHYRUM])); k++)
    {
        omnes = genitores_addere(index, ORDINARII[k]()) && omnes;
    }
    redde omnes;
}
