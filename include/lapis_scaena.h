/* lapis_scaena.h - LAPIS UNUS QUI LUDITUR, IN SCAENA: facies, lux,
 * particulae, soni, sonus litterae surgens
 *
 * Regulae in lapis_ludus.h sunt; hic quod lusor videt et audit. Quis
 * lapis, ubi stet, quis oculus: vocans. Lapis in ORIGINE scaenae stat
 * (locus eius in mundo vocantis), +z spectans; oculus semper MUNDI
 * est.
 *
 * USUS:
 *   lapis_scaenam_creare(&s, piscina, quadri, semen);
 *   lapis_scaenam_ligare(&s, &imagines, &tituli);
 *   lapis_scaenae_sonos_parare(&s, &sonus);      (sine eo tacet)
 *   lapis_scaenam_incipere(&s, runa, FALSUM, locus);
 *   quoque quadro: lapis_scaenae_indicator aut s.ludus per
 *       lapis_ludi_baculus; lapis_scaenam_gradi(&s, secundae);
 *       lapis_scaenam_locare(&s, index);
 *       post scaenam: lapis_scaenam_illustrare, _sonum_pingere
 */

#ifndef LAPIS_SCAENA_H
#define LAPIS_SCAENA_H

/* <aedilis corpus="lib/lapis_scaena.c"/> */

#include "latina.h"
#include "forma_locanda.h"
#include "imagines_schirmi.h"
#include "kana.h"
#include "lapis_facies.h"
#include "lapis_ludus.h"
#include "lapis_statua.h"
#include "particulae.h"
#include "piscina.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"
#include "stereometria.h"
#include "tituli_schirmi.h"

#define LAPIDIS_PARTICULARUM_GENERA  IV
#define LAPIDIS_SONI_VARII           III
#define LAPIDIS_NOTAE_SCALAE         X
#define LAPIDIS_SONI_MORATI          XVI

nomen enumeratio {
    LAPIDIS_SONUS_TERGIT = ZEPHYRUM,
    LAPIDIS_SONUS_NUDUS,
    LAPIDIS_SONUS_COEPIT,
    LAPIDIS_SONUS_INCIDIT,
    LAPIDIS_SONUS_LONGE,
    LAPIDIS_SONUS_ERRAVIT,
    LAPIDIS_SONUS_COLLIGIT,
    LAPIDIS_SONI
} LapidisSonus;

nomen structura {
    SonusBrevis sonus;
            f32 lucrum;
            f32 mora;                  /* secundae; negativa: liber */
} LapidisSonusMoratus;

nomen structura {
             Piscina* quadri;
     ImaginesSchirmi* imagines;
       TituliSchirmi* tituli;
        SonusAmbiens* sonus;           /* NIHIL: tacet */
         LapisFacies* facies;
         LapisStatua  lapis;
          LapisLudus  ludus;
  StereometriaVector  origo;
          Particulae* particulae;
        FormaLocanda  particulae_formae[LAPIDIS_PARTICULARUM_GENERA];
         SonusBrevis  soni[LAPIDIS_SONI][LAPIDIS_SONI_VARII];
         SonusBrevis  scala[LAPIDIS_NOTAE_SCALAE];
 LapidisSonusMoratus  morati[LAPIDIS_SONI_MORATI];
      PictrixTextura  halo;
      PictrixTextura  lux;             /* sulcorum firmorum */
      TitulusSchirmi  sonus_magnus;
           character  vox[KANA_SONUS_MAXIMUS];   /* "ka" */
                 f32  mundi;
                 f32  fulgor;          /* tractus modo perfecti */
                 f32  tergendi_mora;
                 f32  incidendi_mora;
                 i32  sors;
} LapisScaena;

/* littera UTF-8 (III octeti) et vox eius. FALSUM: kana non est */
b32
lapis_runam_scribere (
          i32 runa,
    character littera[IV],
    character vox[KANA_SONUS_MAXIMUS]);

b32
lapis_scaenam_creare (
    LapisScaena* s,
        Piscina* piscina,
        Piscina* quadri,
            i32  semen);

b32
lapis_scaenam_ligare (
        LapisScaena* s,
    ImaginesSchirmi* imagines,
      TituliSchirmi* tituli);

/* ante pictricem clausam */
vacuum
lapis_scaenam_solvere (
    LapisScaena* s);

/* post pictrix_restituere et imagines_schirmi_restituere: ludus idem
 * pergit */
b32
lapis_scaenam_restituere (
    LapisScaena* s);

/* soni in exitu iam initiato */
vacuum
lapis_scaenae_sonos_parare (
     LapisScaena* s,
    SonusAmbiens* sonus);

/* lapis novus sub musco, aut @exercitium: littera iam didicta */
b32
lapis_scaenam_incipere (
           LapisScaena* s,
                   i32  runa,
                   b32  exercitium,
    StereometriaVector  origo);

/* lapis olim didictus ut stat, tractibus firmis: spectatur solum. Post
 * eum lapis_scaenam_incipere */
b32
lapis_scaenam_ostendere (
           LapisScaena* s,
                   i32  runa,
    StereometriaVector  origo);

/* scintillae ex tractibus omnibus */
vacuum
lapis_scaenam_celebrare (
    LapisScaena* s,
            i32  numerus);     /* per tractum */

/* ludum, particulas, sonos promovere */
vacuum
lapis_scaenam_gradi (
    LapisScaena* s,
            f32  secundae);

/* pixela mutata ad machinam (ante statua_locatae_parare); quot
 * tegulae */
i32
lapis_scaenam_ferre (
      LapisScaena* s,
    StatuaPictrix* sp,
              i32  maxima);

vacuum
lapis_scaenae_particulas_locare (
     constans LapisScaena* s,
            StatuaLocatae* index);

/* pixelum fenestrae in lapidem; extra faciem: nihil tergitur */
vacuum
lapis_scaenae_indicator (
              LapisScaena* s,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
                      f32  px,
                      f32  py,
                      b32  pressus,
                      b32  solutus);

/* lux sulcorum, scintilla, initium pulsans, mucro */
vacuum
lapis_scaenam_illustrare (
              LapisScaena* s,
    constans StatuaOculus* oculus);

/* vox litterae discitae super lapidem surgit */
vacuum
lapis_scaenae_vocem_pingere (
              LapisScaena* s,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo);

/* @latus: -1 sinistrorsum .. 1 */
vacuum
lapis_scaenae_sonare (
     LapisScaena* s,
    LapidisSonus  sonus,
             f32  lucrum,
             f32  latus);

/* campana scalae pentatonicae, post @moram secundarum */
vacuum
lapis_scaenae_notam_morari (
    LapisScaena* s,
            i32  gradus,
            f32  lucrum,
            f32  mora);

/* oculus ante faciem lapidis in @origine, facies PARTEM altitudinis
 * implet */
f32
lapis_scaenae_distantia (
    f32 campus,
    f32 ratio,
    f32 pars);

#endif /* LAPIS_SCAENA_H */
