/* ambulator_nexus_terrenum.h - TERRA ET INSULA: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -terrenum N    SOLUM SINE FINE ex semine N (terrenum_tesserae.h):
 *                locus voluminis non legitur; tesserae circa personam
 *                struuntur (una per quadrum) et procul dimittuntur.
 *                Pictor machinae solus solum videt (-machina -liber).
 * -radius N      tesserae pictae in quamque partem (I .. V; V)
 * -plaga P       pinetum (ordinarium) aut palus
 * -longinqua N   TERRA LONGINQUA (cum -terrenum, pictor lucis): anulus
 *                tesserarum latarum (CXXVIII unitates, solum solum)
 *                usque ad N tesseras latas circa focum; sub tesseris
 *                propinquis vivis non pingitur. 0 nulla; VIII
 *                ordinarium (circa M unitates)
 * -transitus N   ORA inter terram propinquam et longinquam, N
 *                unitatum (ordinarius XXXII; 0: margo durus, ut
 *                ante gradum III): res propinquae per oram tremore
 *                pixelorum in longinquas transeunt, et ora super
 *                tesseras advenientes lente transit
 * -calor N       0 .. C: arbores circa mare medium; cum -orbis finis
 *                per insulam it, 50 per medium, meridies calida
 * -insula N      sola insulam communem veterem (0) aut novam (I) eligit
 *                (ambulator_mundi.h; homini sine optione NOVA datur);
 *                cum -terrenum et -orbis N, N >= 256: insula ex ordine
 *                saxorum (orbis_insula.h), schistus et tofus ubi ea
 *                ponit; mundo nominato sine ea 0
 * -fontes-clari  fontes schisti insulae novae ut ante 2027: lacunae
 *                clarae in solo, non aqua obscura librata
 *                (terrenum_petra.h: fontes_obscuri)
 */
#ifndef AMBULATOR_NEXUS_TERRENUM_H
#define AMBULATOR_NEXUS_TERRENUM_H

/* <aedilis corpus="lib/ambulator_nexus_terrenum.c"/> */

#include "latina.h"
#include "optiones_ludi.h"
#include "statua.h"
#include "terrenum.h"

structura Cursus;
structura Optiones;

nomen structura {
    s64 semen;  /* -I: nullum */
    s64 orbis;  /* latus insulae in cellis latis */
    s64 insula;  /* I: orbis ex ordine saxorum */
    s64 radius;
    constans character* plaga_dicta;
    s64 initium_x;
    s64 initium_z;
    b32 vestita;  /* rupes vestitae */
    s64 schistus;  /* centesimae terrae; 0 nullus */
    s64 tofus;  /* idem */
    s64 calor;  /* centesimae: 0 frigida, C calida */
    constans character* locus_tofi_dictus;
    b32 locus_graniti;
    b32 fontes_clari;  /* fontes schisti insulae novae ut olim */
    b32 rupes_durae;   /* solum insulae novae in rupem ut olim */
    s64 gramen;  /* radius in tesseris */
    s64 gramen_densitas;
    s64 longinqua;  /* radius terrae longinquae */
    s64 transitus;  /* ora foraminis in unitatibus; 0: margo durus */
    /* fila molibus rupium: -I quot nuclei minus unus; 0 nulla (moles in
     * quadro ipso) */
    s64 operarii;
    i32 plaga;       /* TERRENUM_PLAGA_* */
    i32 locus_tofi;  /* TERRENUM_TOFI_*; LOCORUM: nullus */
} OptionesTerreni;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_terrenum_optiones (
    OptionesTerreni* o);

/* verba quae tabula iudicare non potest. FALSUM: causa nominata */
b32
ambulator_nexus_terrenum_perficere (
    OptionesTerreni* o,
      OptionesCausa* causa);

/* portae antrorum et tentoria ad opera tesserarum */
vacuum
ambulator_nexus_terrenum_aliena_tradere (
    structura Cursus* cursus);

/* tessera dimittitur: res eius in machina solvuntur dum statua
 * adhuc vivit */
vacuum
ambulator_nexus_terrenum_tessera_dimissa (
             vacuum* ctx,
    constans Statua* statua);

/* solum procul pro tormento: generator ubivis respondet */
b32
ambulator_nexus_terrenum_solum_procul (
     vacuum* ctx,
        f32  x,
        f32  z,
        f32* y);

/* gramen temporis anni: hieme STIPULAE (rarae, breves, paucarum
 * laminarum) e nive exstant; aliter ut optiones dicunt */
vacuum
ambulator_nexus_terrenum_gramen_ponere (
    structura Cursus* cursus);

/* formas temporis anni praesentis tesseris et terrae longinquae dare */
vacuum
ambulator_nexus_terrenum_arbores_ponere (
    structura Cursus* cursus);

/* formas omnes temporis gignere; temporis praesentis nuntiantur */
vacuum
ambulator_nexus_terrenum_arbores_parare (
    structura Cursus* cursus,
                  i32 tempus);

/* insulam orbis computare et regioni fundamentum dare. Piscina
 * insulae cum processu vivit (regio in operarios transcribitur et
 * datum legit dum ludus currit). */
b32
ambulator_nexus_terrenum_orbem_parare (
               structura Cursus* cursus,
    constans structura Optiones* optiones,
                  TerrenumRegio* regio);

/* CLAMAT si operarii adsunt sed loca in filo ludi quaeruntur: nihil
 * aliud id prodit, nam responsa eadem sunt (accidit 2026-12-31) */
vacuum
ambulator_nexus_terrenum_quaestiones_probare (
    structura Cursus* cursus);

/* personam in solo sine fine ad locum ponere: tesserae circa locum
 * struuntur et solum gressus datur. Reditus ex mundo probationis et
 * iussum portus hinc. FALSUM: persona nusquam ibi stare potest
 * (latus tunc sine loco manet: vocans alio ponat) */
b32
ambulator_nexus_terrenum_ad_locum_ponere (
    structura Cursus* cursus,
                  f32 x,
                  f32 z);

/* tesserae circa metam per quadra struuntur (opera operariorum):
 * persona ponitur cum adsunt (_saltum_curare). Rogatio 'status' et
 * valor "saltus" 0 dant cum factum est */
vacuum
ambulator_nexus_terrenum_saltum_incipere (
    structura Cursus* cursus,
                  f32 x,
                  f32 z);

/* quoque quadro: tesserae circa personam; una summum struitur.
 * VERUM si qua structa (quadrum denuo pingendum) */
b32
ambulator_nexus_terrenum_curare (
    structura Cursus* cursus);

/* index scaenae terrae infinitae: solum tesserae ferunt */
vacuum
ambulator_nexus_terrenum_locare (
    structura Cursus* cursus);

#endif /* AMBULATOR_NEXUS_TERRENUM_H */
