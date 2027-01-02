/* <aedilis corpus="lib/ambulator_constitutio.c"/> */
/* ambulator_constitutio.h - tabula communis ambulatoris: moduli eius
 * instituti, additamenta ex plagulis, editiones hominis
 *
 * ORDO: creatio modulos instituit, plagulas additamentorum legit et
 * HOC CURSU SOLUM activat (acta id nesciunt), acta editionum aperit,
 * valores solutos in mores modulorum scribit. Postea
 * ambulator_constitutionem_applicare INTER PASSUS semel per quadrum:
 * solum tunc mores mutantur.
 *
 * MODULUM ADDERE: campus morum in structura, vocatio una in
 * ambulator_constitutionem_creare; signum 'mutata' si modulus mores
 * novos accipere debet (qui monstratorem tenet, ut aura, non debet).
 *
 * Portus tabulam per constitutio_rogatio.h legit */

#ifndef AMBULATOR_CONSTITUTIO_H
#define AMBULATOR_CONSTITUTIO_H

#include "latina.h"
#include "piscina.h"
#include "xar.h"
#include "volumen.h"
#include "acies_visus.h"
#include "ambulator_castra.h"
#include "ambulator_campana.h"
#include "ambulator_aves.h"
#include "ambulator_stelae.h"
#include "ambulator_corvi.h"
#include "ambulator_dies.h"
#include "ambulator_gigas.h"
#include "ambulator_praeda.h"
#include "scidulae_praeda.h"
#include "ambulator_visor.h"
#include "experientia.h"
#include "aura.h"
#include "cadentia.h"
#include "circuli_undae.h"
#include "grex.h"
#include "harena_elementa.h"
#include "harena_iactus.h"
#include "harena_merces.h"
#include "harena_mores.h"
#include "hypogeum.h"
#include "mundus_lusor.h"
#include "pictura_constitutio.h"
#include "pugna_mores.h"
#include "tormentum_lusor.h"
#include "aliger_lusor.h"
#include "unda_lusor.h"
#include "constitutio.h"
#include "constitutio_acta.h"

nomen structura {
     constans character* constans* viae;    /* additamentorum */
                    i32  viarum;
     constans character* via_editionum;     /* volumen actorum; NIHIL:
                                             * nullae editiones */
} AmbulatorConstitutioOptiones;

/* mores campi vivi sunt: tabula in eos scribit. Structura ergo loco
 * suo maneat (non copianda) */
nomen structura {
         Constitutio* tabula;
     ConstitutioActa* acta;
             Volumen* volumen;
             Piscina* piscina;
           AuraMores  aura;
           GrexMores  oves;
       CadentiaMores  cadentia;      /* quoque quadro lecti: signum
                                      * mutationis non opus est */
    /* vocans quoque quadro in personam ductam transcribit */
          MundusLusorMores lusor;
       TormentumLusorMores tormentum;
            UndaLusorMores unda;          /* quoque gradu lecti */
         CirculiUndaeMores circuli;       /* quoque gradu lecti */
          AligerLusorMores aliger;        /* quoque gradu lecti */
                PugnaMores pugna;         /* quoque gradu lecti */
                GigasMores gigantis;      /* quoque gradu lecti */
    AmbulatorGigantesMores gigantes;  /* ubi et quam crebro */
      AmbulatorPraedaMores praeda;        /* quoque gradu lecti */
       ScidulaePraedaMores scidulae;      /* item, etiam in antris */
               CastraMores castra;        /* mercatores vagi */
               StelaeMores stelae;        /* lapides scripti */
       AmbulatorCorviMores corvi;         /* supra ora antrorum */
     AmbulatorCampanaMores campana;       /* oppidi */
        AmbulatorAvesMores aves;          /* turdi et garruli */
        AmbulatorDiesMores dies;          /* quam cito currant */
       AmbulatorVisorMores visor;         /* telum sub caelo */
           AciesVisusMores acies;         /* quoque quadro lecti */
              PicturaMores pictura;        /* pictura simplex */
          ExperientiaMores artes;         /* item, etiam in antris */
    /* hypogea: 'pugna', 'gigantis' et 'artes' supra eadem sunt */
               HarenaMores visus;
             HypogeumMores incolarum;
                GigasMores truces;
         HarenaMercesMores mercium;       /* foris quoque: comites */
         HarenaIactusMores iactuum;
       HarenaElementaMores elementorum;
                       b32 aura_mutata;   /* applicatione ultima */
                       b32 oves_mutatae;
} AmbulatorConstitutio;

/* @vitia: Xar de chorda (piscina vocantis), causae legibiles.
 * Redde: FALSUM si modulus aut additamentum recusatur. Acta quae
 * aperiri nequeunt cursum non impediunt: VERUM, acta NIHIL, causa in
 * vitiis. */
b32
ambulator_constitutionem_creare (
                          AmbulatorConstitutio*  a,
         constans AmbulatorConstitutioOptiones*  optiones,
                                       Piscina*  piscina,
                                           Xar** vitia);

vacuum
ambulator_constitutionem_destruere (
    AmbulatorConstitutio* a);

/* valores mutatos in mores scribere. Redde: quot scripti sint */
i32
ambulator_constitutionem_applicare (
    AmbulatorConstitutio* a);

#endif /* AMBULATOR_CONSTITUTIO_H */
