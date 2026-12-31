/* umbrator_typi.h - typi linguae umbratorum et tabula functionum
 * insitarum (project-specs/umbrator-spec.md par. III, U7)
 *
 * TYPUS numerus parvus est (i32). Ordo enumerationis LEX: I32..I4 et
 * F32..F4 continui sunt, ergo partes = typus - basis + I.
 *
 *   NULLUS      erratum iam relatum: omnis regula eum tacite accipit,
 *               ne erratum unum cascadam faciat
 *   LITTERA     numerus integer scriptus: i32 FIT ubi integer
 *               requiritur, f32 ubi fluitans (conversio una linguae
 *               implicita)
 *   SEDES + k   nomen sedis trunci (quadrum, transitus, materia,
 *               propria): valor non est, ante '.' solum licet
 *   SERIES_x    series elementorum x in trunco: valor non est, ante
 *               '[index]' solum licet; index i32
 *   STRUCTURA+k structura k-esima unitatis
 *
 * INSITAE: ordo unus per functionem - nomen, formae parametrorum,
 * classis T, forma fructus, an pixeli solius sit, et scriptura in HLSL
 * et in Metal ('%1' = argumentum primum). Scripturae a gradu IV et VI
 * (emissores) leguntur; hic NONDUM probatae sunt.
 */

#ifndef UMBRATOR_TYPI_H
#define UMBRATOR_TYPI_H

#include "latina.h"
#include "chorda.h"

nomen enumeratio {
    UMBRATOR_TYPUS_NULLUS = 0,
    UMBRATOR_TYPUS_VACUUM,
    UMBRATOR_TYPUS_B32,
    UMBRATOR_TYPUS_I32,
    UMBRATOR_TYPUS_I2,
    UMBRATOR_TYPUS_I3,
    UMBRATOR_TYPUS_I4,
    UMBRATOR_TYPUS_F32,
    UMBRATOR_TYPUS_F2,
    UMBRATOR_TYPUS_F3,
    UMBRATOR_TYPUS_F4,
    UMBRATOR_TYPUS_M4,
    UMBRATOR_TYPUS_TEXTURA2,
    UMBRATOR_TYPUS_CAPTOR,
    UMBRATOR_TYPUS_LITTERA,
    UMBRATOR_TYPUS_SEDES,              /* + index sedis (0..3) */
    UMBRATOR_TYPUS_SERIES_F4 = XX,     /* series trunci: ante '[' solum */
    UMBRATOR_TYPUS_SERIES_M4,
    UMBRATOR_TYPUS_STRUCTURA = XXXII   /* + index structurae */
} UmbratorTypus;

#define UMBRATOR_SEDES_NUMERUS IV   /* quadrum transitus materia
                                     * propria (regula IV picturae) */
#define UMBRATOR_RES_MAXIMAE   VIII   /* = PICTRIX_TEXTURAE_MAXIMAE */

#define UMBRATOR_SERIES_MAXIMA 256u   /* elementa seriei trunci */

/* formae parametri et fructus functionis insitae */
nomen enumeratio {
    UMBRATOR_FORMA_NULLA = 0,
    UMBRATOR_FORMA_TEXTURA2,
    UMBRATOR_FORMA_CAPTOR,
    UMBRATOR_FORMA_F32,
    UMBRATOR_FORMA_F2,
    UMBRATOR_FORMA_F3,
    UMBRATOR_FORMA_F4,
    UMBRATOR_FORMA_I2,
    UMBRATOR_FORMA_T,              /* typus generalis functionis */
    UMBRATOR_FORMA_T_VEL_SCALARE   /* T aut scalare eiusdem basis */
} UmbratorForma;

/* quid T esse possit */
nomen enumeratio {
    UMBRATOR_CLASSIS_NULLA = 0,
    UMBRATOR_CLASSIS_FLUITANS,     /* f32 f2 f3 f4 */
    UMBRATOR_CLASSIS_VECTOR,       /* f2 f3 f4 */
    UMBRATOR_CLASSIS_NUMERICA      /* i32..i4, f32..f4 */
} UmbratorClassis;

#define UMBRATOR_INSITA_PARAMETRA IV

nomen structura {
    constans character* titulus;
                    i8  formae[UMBRATOR_INSITA_PARAMETRA];
                   i32  parametra;
                   i32  classis;
                   i32  fructus;         /* UmbratorForma */
                   b32  pixelum_solum;
    constans character* hlsl;
    constans character* metal;
} UmbratorInsita;

externus constans UmbratorInsita UMBRATOR_INSITAE[];
externus constans i32            UMBRATOR_INSITAE_NUMERUS;

/* NIHIL = nomen functionis insitae non est */
constans UmbratorInsita*
umbrator_insita_quaerere (
    chorda titulus);

/* typus fundamentalis ex nomine ("f4", "vacuum", "textura2"); NULLUS
 * = nomen typi fundamentalis non est */
i32
umbrator_typus_ex_nomine (
    chorda titulus);

/* nomen typi fundamentalis; "?" pro NULLO, "integer" pro LITTERA,
 * "sedes" et "structura" pro reliquis */
constans character*
umbrator_typus_titulus (
    i32 typus);

/* I32 aut F32 pro typis numericis, NULLUS pro ceteris */
i32
umbrator_typus_basis (
    i32 typus);

/* I..IV pro typis numericis, ZEPHYRUM pro ceteris */
i32
umbrator_typus_partes (
    i32 typus);

/* typus numericus datae basis (I32 aut F32) et partium (I..IV) */
i32
umbrator_typus_componere (
    i32 basis,
    i32 partes);

/* nomen quod declarari non licet quia HLSL aut Metal (C++) id sibi
 * reservat: verba et functiones earum linguarum, nomen a '_'
 * incipiens aut '__' continens, praefixum 'umbrator_' (emissorum) */
b32
umbrator_nomen_reservatum (
    chorda titulus);

/* nomen sedis ("quadrum" = 0 ...); -I = sedes non est */
s32
umbrator_sedes_ex_nomine (
    chorda titulus);

constans character*
umbrator_sedes_titulus (
    i32 sedes);

#endif /* UMBRATOR_TYPI_H */
