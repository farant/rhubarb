/* terrenum_umor.h - MUSCUS et AQUA in rupibus schisti
 *
 * Aqua inter laminas schisti deorsum currit et EXIT ubi laminae ex
 * colle pendent: facies quae eo spectat quo laminae cadunt humida
 * est, adversa sicca. Inde omnia sequuntur:
 *
 *   MUSCUS   in rimis inter fasciculos (lineae virides obliquae, ut
 *            petra ipsa) et supra tabulas eminentes; plurimus in
 *            facie humida et iuxta aquam exeuntem
 *   MADOR    vitta obscura nitens sub rima ex qua aqua stillat
 *   AQUA     fons: filum aquae in medio madore, et ad pedem rupis
 *            lacuna parva
 *   FILUM, AQUA_OBSCURA, LIMUS
 *            idem fons cum petrae.fontes_obscuri: filum petra ipsa
 *            est, obscura et polita (aqua tenuis colorem suum non
 *            habet); lacunae superficies LIBRATA est, quam solum
 *            surgens secat, in limo madido
 *
 * Functio pura loci mundi et seminis petrae: tesserae vicinae vittam
 * eandem in margine vident. Triangula reticuli rupis secantur et
 * paulum ante faciem ponuntur; rupes ipsa et gressus non mutantur.
 */
/* <aedilis corpus="lib/terrenum_umor.c"/> */

#ifndef TERRENUM_UMOR_H
#define TERRENUM_UMOR_H

#include "latina.h"
#include "piscina.h"
#include "stereometria.h"
#include "terrenum.h"
#include "terrenum_moles.h"
#include "terrenum_petra.h"

/* genera triangulorum */
#define TERRENUM_UMOR_MUSCUS            ZEPHYRUM
#define TERRENUM_UMOR_MUSCUS_OBSCURUS   I
#define TERRENUM_UMOR_MADOR_LAMINAE     II    /* super planum laminae */
#define TERRENUM_UMOR_MADOR_FRACTURAE   III   /* super marginem fractum */
#define TERRENUM_UMOR_AQUA              IV
/* folia parietum tofi (terrenum_hedera.h) */
#define TERRENUM_UMOR_HEDERA_CLARA      V
#define TERRENUM_UMOR_HEDERA            VI
#define TERRENUM_UMOR_HEDERA_OBSCURA    VII
#define TERRENUM_UMOR_FILUM_LAMINAE     VIII  /* aqua currens */
#define TERRENUM_UMOR_FILUM_FRACTURAE   IX
#define TERRENUM_UMOR_LIMUS             X     /* solum circa lacunam */
#define TERRENUM_UMOR_AQUA_OBSCURA      XI
#define TERRENUM_UMOR_GENERA            XII

nomen structura {
    StereometriaVector* anguli;   /* tres per triangulum, in mundo;
                                   * normalis (b - a) x (c - a) extra */
                    i8* genera;   /* TERRENUM_UMOR_* */
                   i32  triangula;
                   i32  lacunae;  /* quot lacunae ad pedem */
} TerrenumUmor;

/*
 * terrenum_umoris_faciei - quam humida facies sit, 0 sicca .. 1
 *
 * @normalis: extra, unitaria
 */
f32
terrenum_umoris_faciei (
    constans TerrenumPetrae* petrae,
         StereometriaVector  normalis);

/*
 * terrenum_umorem_struere - muscum et aquam rupis unius tesserae
 *
 * @moles: reticulum tesserae (terrenum_molem_struere cum petris)
 *
 * Rupes sine schisto: VERUM cum triangulis 0. Redde: FALSUM si
 * argumentum NIHIL aut memoria deficit (exitus tunc vacuus).
 */
b32
terrenum_umorem_struere (
             constans TerrenumRegio* regio,
            constans TerrenumPetrae* petrae,
    constans TerrenumMolesReticulum* moles,
                            Piscina* piscina,
                       TerrenumUmor* exitus);

#endif /* TERRENUM_UMOR_H */
