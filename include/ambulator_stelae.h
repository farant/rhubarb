/* ambulator_stelae.h - LAPIDES SCRIPTI IN LUDO AMBULATORIS: stant,
 * tanguntur, ducuntur
 *
 * stelae.h dicit ubi; stelae_notae.h quae littera; lapis_scaena.h
 * lapidem unum ludit. Saxum cum corpore suo operibus tesserarum
 * traditur (ut castra), facies quoque quadro in indicem scaenae venit:
 * intacta sub musco, perfecta cum littera sua. Imagines litterarum per
 * partes parantur, cum primum lapis talis prope est.
 *
 * LUDUS: mundus stat (ambulator_stelae_tenet), oculus ad faciem it,
 * persona cum comitibus suis extra imaginem seponitur. Una bulla semper
 * exit.
 *
 * USUS (quoque quadro):
 *   si (ambulator_stelae_curare(&a, &regio, &castra.index, x, z))
 *       opera denuo danda;
 *   exitus = ambulator_stelae_agere(&a, &notae, &eruditio, x, z, ms);
 *   ambulator_stelas_locare(&a, index);
 *   ambulator_stelae_oculum_ponere(&a, &oculus, latitudo, altitudo);
 *   ... scaena ...
 *   ambulator_stelas_pingere(&a, &oculus, x, y, latitudo, altitudo);
 */
#ifndef AMBULATOR_STELAE_H
#define AMBULATOR_STELAE_H

/* <aedilis corpus="lib/ambulator_stelae.c"/> */

#include "latina.h"
#include "castra.h"
#include "constitutio.h"
#include "eruditio.h"
#include "eventus.h"
#include "forma_locanda.h"
#include "imagines_schirmi.h"
#include "imago.h"
#include "kana.h"
#include "lapis_pampinus.h"
#include "lapis_scaena.h"
#include "ligamina.h"
#include "moderamen.h"
#include "pictrix.h"
#include "opifices.h"
#include "piscina.h"
#include "quaestio_operis.h"
#include "sonus_ambiens.h"
#include "statua.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"
#include "stelae.h"
#include "stelae_notae.h"
#include "terrenum.h"
#include "tituli_schirmi.h"

#define AMBULATOR_STELAE_SAXA      VI
#define AMBULATOR_STELAE_MAXIMAE   (STELARUM_VICINA * STELAE_CELLAE)

nomen enumeratio {
    AMBULATOR_STELAE_NIHIL = ZEPHYRUM,
    AMBULATOR_STELAE_SERVANDA,       /* notae aut eruditio mutatae */
    AMBULATOR_STELAE_GLANS           /* item, et glans debetur */
} AmbulatorStelaeExitus;

nomen enumeratio {
    AMBULATOR_STELAE_QUIES = ZEPHYRUM,
    AMBULATOR_STELAE_LUDITUR,
    AMBULATOR_STELAE_RECEDIT         /* oculus redit */
} AmbulatorStelaeModus;

nomen structura {
             b32 parata;
    FormaLocanda forma;
           Imago imago;
    FormaLocanda lucens;             /* littera sola, e longinquo */
           Imago signum;
} AmbulatorStelaeFacies;

nomen structura {
          Stela stela;
     StelaeNota nota;                /* valet si notata */
            b32 notata;
} AmbulatorStela;

nomen structura {
                    b32  valet;
                    b32  pingitur;     /* pictrix adest */
                Piscina* piscina;
                Piscina* quadri;
            StelaeIndex  index;
    /* aut NIHIL: per gradus in ipso vocatu */
               Opifices* opifices;
         QuaestioOperis  opus;
                    s32  terrenum;
                    s32  orbis;
           FormaLocanda  saxa[AMBULATOR_STELAE_SAXA];
          StatuaSphaera* sphaerae[AMBULATOR_STELAE_SAXA];
                 Statua* solidum;
  AmbulatorStelaeFacies  muscus;
  AmbulatorStelaeFacies  facies[KANA_SIGNA];
                    i32  fabricanda;   /* signum, aut KANA_SIGNA */
    /* quae nunc prope sunt; picturae et gressus paralleli */
         AmbulatorStela  prope_stantes[AMBULATOR_STELAE_MAXIMAE];
           StatuaLocata  picturae[AMBULATOR_STELAE_MAXIMAE];
        constans Statua* gressus[AMBULATOR_STELAE_MAXIMAE];
                    i32  numerus;
 constans TerrenumRegio* regio;
    /* persona */
                    f32 persona_x;
                    f32 persona_z;
                    i32 ad_lapidem;   /* index, aut MAXIMAE: nullus */
                    f32 mundi;
    /* ludus */
   AmbulatorStelaeModus modus;
         AmbulatorStela ludenda;
                    b32 exercet;      /* iam perfecta erat */
                    b32 ducit;        /* tractus evolaverunt */
                    b32 perfecta;     /* hoc ludo */
          StelaeFructus fructus;
              character summa[XLVIII];      /* "New character..." */
                    f32 prope;        /* 0 mundus .. 1 facies */
                    f32 prope_celeritas;
                    f32 retro;
                    f32 retro_celeritas;
                    b32 automaton;
                    f32 automati_mora;
             LapisManus manus;
               Ligamina ligamina;
                    b32 baculo;
                    b32 per_digitum;      /* bullae in vitro: claves
                                           * non nominantur */
    /* pictura ultima, ad quam mus refertur */
           StatuaOculus  oculus;
                    b32  oculus_notus;
                    i32  x;
                    i32  y;
                    i32  latitudo;
                    i32  altitudo;
          StatuaPictrix* sp;
                Pictrix* pictrix;
        ImaginesSchirmi  imagines;
          TituliSchirmi  tituli;
            LapisScaena  lapis;
          LapisPampinus  pampinus;     /* vites circa quasdam litteras */
         TitulusSchirmi  vox;
         TitulusSchirmi  verbum;
         TitulusSchirmi  anglice;
         TitulusSchirmi  monitum;
         TitulusSchirmi  claves;
              character  textus_vocis[KANA_SONUS_MAXIMUS];
                    i32  signum_vocis;
              character  textus_moniti[LXXX];
              character  textus_verbi[XXXII];
              character  textus_anglice[XXXII];
} AmbulatorStelae;

/* modulum "stelae" instituere et @mores ligare */
b32
ambulator_stelae_constitutio_instituere (
         Constitutio* tabula,
         StelaeMores* mores,
    ConstitutioCausa* causa);

/* @terrenum semen mundi, @orbis: stelae_orbis_clavis. FALSUM: lapides nulli */
b32
ambulator_stelas_incipere (
    AmbulatorStelae* a,
            Piscina* piscina,
                s32  terrenum,
                s32  orbis);

/* pictrix aperta est (NIHIL: ludus currit, nihil super scaenam
 * pingitur). @fons: litterae titulorum; @sonus NIHIL licet.
 * FALSUM: lapides stant sed ludi non possunt */
b32
ambulator_stelas_machinae_ligare (
        AmbulatorStelae* a,
                Pictrix* pictrix,
          StatuaPictrix* sp,
     constans character* fons,
           SonusAmbiens* sonus);

/* ante pictricem clausam */
vacuum
ambulator_stelas_solvere (
    AmbulatorStelae* a);

/* post pictrix_restituere et statua_pictrix_restituere: lapis qui
 * luditur pergit. FALSUM: machina negat, nihil super scaenam pingitur */
b32
ambulator_stelas_restituere (
    AmbulatorStelae* a);

/* cellae omnes circa (x, z) statim; @castra iam quieta */
vacuum
ambulator_stelae_omnes (
           AmbulatorStelae* a,
    constans TerrenumRegio* regio,
      constans CastraIndex* castra,
                       f32  x,
                       f32  z);

/* gradus unus quaestionis. VERUM: opera denuo danda */
b32
ambulator_stelae_curare (
           AmbulatorStelae* a,
    constans TerrenumRegio* regio,
      constans CastraIndex* castra,
                       f32  x,
                       f32  z);

/* quaestio regionem datam in filo alio legit: castella eius vivant */
b32
ambulator_stelae_quaerit (
    constans AmbulatorStelae* a);

/* notae servati (sub velo mutantur): quid quisque lapis ferat */
AmbulatorStelaeExitus
ambulator_stelae_agere (
    AmbulatorStelae* a,
        StelaeNotae* notae,
           Eruditio* eruditio,
                f32  x,
                f32  z,
                s64  ms);

/* ad lapidem stat? */
b32
ambulator_stelae_ad_lapidem (
    constans AmbulatorStelae* a);

/* bulla ictus nova. VERUM: ludus incipit; notae servandae */
b32
ambulator_stelam_aperire (
      AmbulatorStelae* a,
          StelaeNotae* notae,
    constans Eruditio* eruditio);

/* mundus stare debet, manus omnes huc veniunt */
b32
ambulator_stelae_tenet (
    constans AmbulatorStelae* a);

/* statim desinere (mundus relinquitur) */
vacuum
ambulator_stelas_dimittere (
    AmbulatorStelae* a);

vacuum
ambulator_stelae_eventum (
     AmbulatorStelae* a,
    constans Eventus* e);

vacuum
ambulator_stelae_notitia (
              AmbulatorStelae* a,
    constans ModeramenNotitia* notitia);

/* manus ficta: lapidem ante quem stat aperit et ducit */
vacuum
ambulator_stelae_automaton_ponere (
    AmbulatorStelae* a,
                b32  automaton);

/* facies in conspectu, lapis qui luditur, particulae */
vacuum
ambulator_stelas_locare (
    AmbulatorStelae* a,
      StatuaLocatae* index);

/* res quae cum persona eunt (corpus, telum, bestiolae): e via oculi */
vacuum
ambulator_stelae_seponere (
    constans AmbulatorStelae* a,
                StatuaLocata* locatae,
                         i32  numerus);

/* oculus mundi ad faciem it; nullo ludo: idem manet */
vacuum
ambulator_stelae_oculum_ponere (
    constans AmbulatorStelae* a,
                StatuaOculus* oculus,
                         i32  latitudo,
                         i32  altitudo);

vacuum
ambulator_stelae_lucem_ponere (
    constans AmbulatorStelae* a,
            StatuaPictrixLux* lux);

/* super scaenam pictam: lux sulcorum, voces, monita. (x, y, latitudo,
 * altitudo): pars fenestrae in qua scaena picta est. @bulla: qua
 * aperitur */
vacuum
ambulator_stelas_pingere (
          AmbulatorStelae* a,
    constans StatuaOculus* oculus,
        constans Eruditio* eruditio,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo,
       constans character* bulla);

#endif /* AMBULATOR_STELAE_H */
