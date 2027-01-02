#ifndef FASTI_H
#define FASTI_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "chorda_aedificator.h"


/* ==================================================
 * FASTI - Bibliotheca Calendarii et Temporis
 *
 * Fasti erat calendarium Romanum antiquum.
 * Haec bibliotheca tractat:
 * - Dies (annus, mensis, dies)
 * - Horae (hora, minutum, secundum)
 * - Intervalla inter dies
 * - Computationes calendariales
 * - Computus Paschalis
 * ================================================== */


/* ==================================================
 * Constantae - Dies Hebdomadis
 *
 * Dominica = 0, more Romano et liturgico.
 * Hebdomada incipit die Domini.
 * ================================================== */

#define FASTI_DOMINICA      ZEPHYRUM
#define FASTI_FERIA_II      I
#define FASTI_FERIA_III     II
#define FASTI_FERIA_IV      III
#define FASTI_FERIA_V       IV
#define FASTI_FERIA_VI      V
#define FASTI_SABBATUM      VI


/* ==================================================
 * Constantae - Menses
 *
 * Menses sunt 1-indicati (Ianuarius = 1).
 * ================================================== */

#define FASTI_IANUARIUS     I
#define FASTI_FEBRUARIUS    II
#define FASTI_MARTIUS       III
#define FASTI_APRILIS       IV
#define FASTI_MAIUS         V
#define FASTI_IUNIUS        VI
#define FASTI_IULIUS        VII
#define FASTI_AUGUSTUS      VIII
#define FASTI_SEPTEMBER     IX
#define FASTI_OCTOBER       X
#define FASTI_NOVEMBER      XI
#define FASTI_DECEMBER      XII


/* ==================================================
 * Constantae - Linguae
 * ================================================== */

#define FASTI_LINGUA_LATINA     ZEPHYRUM
#define FASTI_LINGUA_ANGLICA    I


/* ==================================================
 * Constantae - Formae
 * ================================================== */

#define FASTI_FORMA_ISO             I       /* 2024-03-15 */
#define FASTI_FORMA_EUROPAEA        II      /* 15/03/2024 */
#define FASTI_FORMA_AMERICANA       III     /* 03/15/2024 */
#define FASTI_FORMA_LATINA_LONGA    IV      /* XV Martii MMXXIV */
#define FASTI_FORMA_LATINA_BREVIS   V       /* 15 Mar 2024 */
#define FASTI_FORMA_LITURGICA       VI      /* Feria VI, 15 Martii 2024 */
#define FASTI_FORMA_ANGLICA_LONGA   VII     /* Thursday, December 25th 2025 */


/* ==================================================
 * Typi Fundamentales
 * ================================================== */

/* Dies - Data calendarii Gregoriani
 *
 * annus: Annus (negativus = ante Christum)
 * mensis: Mensis (1-12)
 * dies: Dies mensis (1-31)
 */
nomen structura {
    s32 annus;
    s32 mensis;
    s32 dies;
} Dies;

/* Hora - Tempus intra diem
 *
 * hora: Hora (0-23)
 * minutum: Minutum (0-59)
 * secundum: Secundum (0-59)
 */
nomen structura {
    s32 hora;
    s32 minutum;
    s32 secundum;
} Hora;

/* DiesHora - Dies et hora coniuncta */
nomen structura {
    Dies dies;
    Hora hora;
} DiesHora;


/* ==================================================
 * Typi Temporis (genera signata, 01KYNXXVX9)
 *
 * UNITAS CANONICA (decretum 01KYPYH3KA, 2026-07-29): MILLISECUNDA
 * ab epocha - nomina nuda Momentum/Mora ei pertinent (scala ULID/
 * telemetriae/entium). Scala secundorum Unix suffixum Sec fert;
 * scala dierum Iulianorum genus proprium fert. Trans scalas =
 * error generis (vitium x1000 classicum capitur).
 *
 * Puncta (affinia): Momentum/MomentumSec/DiesIulianus - punctum +
 * punctum sensu caret; punctum - punctum = mora scalae suae.
 * Morae (lineares): Mora/MoraSec/MoraDierum - subiecto SIGNATO
 * necessario (differentiae temporis signum ferunt). MoraAngusta =
 * eadem stirps ac Mora, repraesentatio angustior (s32) - genus
 * per STIRPEM, non per typedef. Insignatum neutrum: s64 nudum in
 * positiones signatas sine strepitu fluit (adoptio gradualis);
 * conversio explicita erasionem benedicit.
 * ================================================== */

/* <contractus signatum="Momentum" differentia="Mora"/> */
nomen s64 Momentum;      /* millisecunda ab epocha (canonicum) */

/* <contractus signatum="Mora"/> */
nomen s64 Mora;          /* duratio millisecundorum */

/* <contractus signatum="MomentumSec" differentia="MoraSec"/> */
nomen s64 MomentumSec;   /* secunda Unix (POSIX-orientata) */

/* <contractus signatum="MoraSec"/> */
nomen s64 MoraSec;       /* duratio secundorum */

/* <contractus signatum="DiesIulianus" differentia="MoraDierum"/> */
nomen s64 DiesIulianus;  /* numerus diei Iuliani (punctum dierum) */

/* <contractus signatum="MoraDierum"/> */
nomen s64 MoraDierum;    /* duratio dierum */

/* <contractus signatum="Mora"/> */
nomen s32 MoraAngusta;   /* duratio ms angusta (stirps Morae) */

/* Intervallum - Distantia inter duas dies */
nomen structura {
    MoraDierum dies_totales;
} Intervallum;


/* ==================================================
 * Constructores
 * ================================================== */

/* Creare diem ex componentibus (non validat) */
Dies
fasti_dies (
    s32 annus,
    s32 mensis,
    s32 dies);

/* Creare horam ex componentibus (non validat) */
Hora
fasti_hora (
    s32 hora,
    s32 minutum,
    s32 secundum);

/* Obtinere diem hodiernam ex systemate */
Dies
fasti_dies_hodie (
    vacuum);

/* Obtinere diem et horam nunc ex systemate */
DiesHora
fasti_nunc (
    vacuum);


/* ==================================================
 * Validatio
 * ================================================== */

/* Verificare si dies valida */
b32
fasti_dies_valida (
    Dies dies);

/* Verificare si hora valida */
b32
fasti_hora_valida (
    Hora hora);


/* ==================================================
 * Quaestiones Calendarii
 * ================================================== */

/* Est annus bissextilis? (leap year) */
b32
fasti_est_bissextilis (
    s32 annus);

/* Numerus dierum in mense (28-31) */
s32
fasti_dies_in_mense (
    s32 mensis,
    s32 annus);

/* Dies hebdomadis (0=Dominica, 6=Sabbatum) */
s32
fasti_dies_hebdomadis (
    Dies dies);

/* Dies anni (1-366) */
s32
fasti_dies_anni (
    Dies dies);

/* Numerus hebdomadis ISO (1-53) */
s32
fasti_hebdomada_anni (
    Dies dies);

/* Prima dies mensis */
Dies
fasti_prima_mensis (
    s32 mensis,
    s32 annus);

/* Ultima dies mensis */
Dies
fasti_ultima_mensis (
    s32 mensis,
    s32 annus);

/* Dies hebdomadis primae diei mensis (pro layout calendarii) */
s32
fasti_primus_dies_hebdomadis_mensis (
    s32 mensis,
    s32 annus);


/* ==================================================
 * Arithmetica Dierum
 * ================================================== */

/* Addere dies (negativus = subtrahere) */
Dies
fasti_addere_dies (
    Dies dies,
     s32 numerus);

/* Addere menses (cohibet si dies invalidus) */
Dies
fasti_addere_menses (
    Dies dies,
     s32 numerus);

/* Addere annos (cohibet si dies invalidus) */
Dies
fasti_addere_annos (
    Dies dies,
     s32 numerus);

/* Differentia inter duas dies */
Intervallum
fasti_differentia (
    Dies prima,
    Dies secunda);


/* ==================================================
 * Comparatio
 * ================================================== */

/* Comparare: -1 si prima < secunda, 0 si =, +1 si > */
s32
fasti_comparare (
    Dies prima,
    Dies secunda);

/* Est prima ante secundam? */
b32
fasti_ante (
    Dies prima,
    Dies secunda);

/* Est prima post secundam? */
b32
fasti_post (
    Dies prima,
    Dies secunda);

/* Sunt dies aequales? */
b32
fasti_aequalis (
    Dies prima,
    Dies secunda);

/* Est dies inter duas dies (inclusive)? */
b32
fasti_inter (
    Dies dies,
    Dies ab,
    Dies ad);


/* ==================================================
 * Conversio Iuliana
 *
 * Numeri Iuliani sunt utiles pro computationibus.
 * ================================================== */

/* Convertere diem ad numerum Iulianum */
DiesIulianus
fasti_ad_iulianum (
    Dies dies);

/* Convertere numerum Iulianum ad diem */
Dies
fasti_ex_iuliano (
    DiesIulianus iulianus);


/* ==================================================
 * Conversio Unix
 * ================================================== */

/* Convertere DiesHora ad Unix timestamp (UTC) */
MomentumSec
fasti_ad_unix (
    DiesHora dh);

/* Convertere Unix timestamp ad DiesHora (UTC) */
DiesHora
fasti_ex_unix (
    MomentumSec timestamp);

/* Idem, hora loci in quo machina est */
DiesHora
fasti_ex_unix_localis (
    MomentumSec timestamp);


/* ==================================================
 * Formatatio (requiret Piscina)
 * ================================================== */

/* Suffixum ordinale Anglicum (1->st, 2->nd, 3->rd, 4->th, etc.)
 *
 * numerus: numerus convertendus
 *
 * Redde: suffixum ("st", "nd", "rd", vel "th")
 */
constans character*
fasti_suffixum_ordinale (
    s32 numerus);

/* Nomen mensis */
chorda
fasti_nomen_mensis (
        s32  mensis,
        b32  abbreviatum,
        s32  lingua,
    Piscina* piscina);

/* Nomen diei hebdomadis */
chorda
fasti_nomen_diei_hebdomadis (
        s32  dies_hebdomadis,
        b32  abbreviatum,
        s32  lingua,
    Piscina* piscina);

/* Formare diem */
chorda
fasti_formare_diem (
       Dies  dies,
        s32  forma,
    Piscina* piscina);

/* Formare horam */
chorda
fasti_formare_horam (
       Hora  hora,
        b32  cum_secundis,
        b32  xxiv_horae,
    Piscina* piscina);

/* Scribere diem ad aedificatorem */
vacuum
fasti_scribere_diem (
    ChordaAedificator* aedificator,
                 Dies  dies,
                  s32  forma);

/* Scribere horam ad aedificatorem */
vacuum
fasti_scribere_horam (
    ChordaAedificator* aedificator,
                 Hora  hora,
                  b32  cum_secundis,
                  b32  xxiv_horae);


/* ==================================================
 * Parsing
 * ================================================== */

/* Parsare diem ISO (YYYY-MM-DD) */
b32
fasti_parsare_iso (
    chorda  s,
      Dies* fructus);

/* Parsare diem (tentat varios formatos) */
b32
fasti_parsare_diem (
    chorda  s,
      Dies* fructus);

/* Formare instans ISO-8601 UTC: "YYYY-MM-DDTHH:MM:SSZ" (XX octeti)
 *
 * Iuxta fasti_ad_unix / fasti_ex_unix: idem par, alia scriptura.
 * Redde: chorda vacua si dies aut hora invalida, aut annus extra
 *        0..9999 (forma quattuor cifrarum eum non capit)
 */
chorda
fasti_ad_iso (
    DiesHora  dh,
     Piscina* piscina);

/* Parsare instans ISO-8601: 'Z' aut offsetum '±HH:MM' (ad UTC versum)
 *
 * Fractiones secundorum RECUSANTUR (v1): nihil eas poscit, et forma
 * tacite truncata peius est quam recusatio nominata.
 * Redde: VERUM si parsatum ET validum
 */
b32
fasti_ex_iso (
      chorda  s,
    DiesHora* fructus);


/* ==================================================
 * Computus Paschalis
 *
 * Computus est algorithmus pro determinando
 * diem Paschatis. Basis calendarii liturgici.
 * ================================================== */

/* Computare diem Paschatis (Dominica Resurrectionis) */
Dies
fasti_computus (
    s32 annus);


/* ==================================================
 * Festivitates Mobiles (Moveable Feasts)
 *
 * Based on Computus Paschalis. All dates computed
 * as offsets from Easter Sunday.
 * ================================================== */

/* Feria VI in Passione Domini (Good Friday) = Pascha - 2 */
Dies
fasti_feria_vi (
    s32 annus);

/* Feria IV Cinerum (Ash Wednesday) = Pascha - 46 */
Dies
fasti_feria_iv_cinerum (
    s32 annus);

/* Dominica in Palmis (Palm Sunday) = Pascha - 7 */
Dies
fasti_dominica_palmarum (
    s32 annus);

/* Pentecoste (Pentecost) = Pascha + 49 */
Dies
fasti_pentecoste (
    s32 annus);

/* Nomen festivitatis pro die (English, for display)
 *
 * dies: dies quaerendus
 *
 * Redde: nomen festivitatis vel NIHIL si non est festivitas
 */
constans character*
fasti_nomen_festivitatis (
    Dies dies);


#endif /* FASTI_H */
