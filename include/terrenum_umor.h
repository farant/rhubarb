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
 *            surgens secat, in limo madido cuius ora in solum abit.
 *            In clivo ubi aqua non stat solum MADIDUM sub filo est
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
#define TERRENUM_UMOR_MADIDUM           XII   /* ora limi, solum udum */
#define TERRENUM_UMOR_GENERA            XIII

/* LACUNA obscura ut gramini nota sit: radii per angulum aequalem,
 * idem ordo ac latera eius (angulus -k * 2 pi / LATERA) */
#define TERRENUM_LACUNAE_LATERA         XII
#define TERRENUM_LACUNAE_MAXIMAE        VIII

nomen structura {
    f32 x;
    f32 z;
    f32 aqua[TERRENUM_LACUNAE_LATERA];
    f32 limus[TERRENUM_LACUNAE_LATERA];
} TerrenumLacuna;

nomen structura {
    StereometriaVector* anguli;   /* tres per triangulum, in mundo;
                                   * normalis (b - a) x (c - a) extra */
                    i8* genera;   /* TERRENUM_UMOR_* */
                   i32  triangula;
                   i32  lacunae;  /* quot lacunae ad pedem */
    /* obscurae solae (petrae.fontes_obscuri) */
        TerrenumLacuna loca[TERRENUM_LACUNAE_MAXIMAE];
                   i32 locorum;
                   f32 madidum[III];   /* color MADIDI, sRGB 0 .. 255 */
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

/*
 * terrenum_lacunae_gramen - quota pars caespitum loco (x, z) maneat:
 * 0 in aqua, in limo pauci (plures versus oram), extra 1
 */
f32
terrenum_lacunae_gramen (
    constans TerrenumLacuna* lacuna,
                        f32  x,
                        f32  z);

/* quam longe a medio limus pateat */
f32
terrenum_lacunae_radius (
    constans TerrenumLacuna* lacuna);

#endif /* TERRENUM_UMOR_H */
