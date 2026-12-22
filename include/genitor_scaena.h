/*
 * genitor_scaena.h - scaena probationis: locus parvus et finitus ubi
 * res genitae (genitor.h) stant et persona inter eas ambulat
 *
 * DESCRIPTIO dicit quid ubi stet: humus (latus, tumuli, semen),
 * tempus anni scaenae TOTIUS, et REGULAE - quaeque genitorem cum
 * petitione sua, numerum rerum et aream ubi sparguntur nominat.
 * Regula cum numero I et radio 0 rem unam in puncto dato ponit.
 *
 * genitor_scaena_struere ex descriptione dat:
 *   - statuam humi (facies planae, color ex tempore anni);
 *   - res locatas: FORMAE regulae (semina petitionis, petitionis + I
 *     ...) semel gignuntur et inter res partiuntur, quaeque res
 *     locum, gyrum et magnitudinem suam habet;
 *   - tabulam gressus (mundus_solum.h): altitudo faciei pictae per
 *     cellam, solidum circa pedem rei.
 *
 * RES GRESSIBILIS (genitor cuius 'gressibilis' VERUM est: saxum,
 * scopulus): discus obstaculi NON ponitur; superficies SUMMA rei
 * ipsa in tabulam inscribitur. Cella cuius centrum sub re iacet
 * altitudinem rei ibi accipit et gressibilis fit: in summo et in
 * crepidinibus stari, ambulari et inde saliri potest, et paries
 * (gradus altitudinis) regula gradus obstat. Cella in clivo arduo
 * (ab uno latere petra plus quam 0.45 altior, ab adverso cella
 * plus quam 0.45 humilior) solida est. Cava sub re non sunt:
 * tabula altitudinem unam per cellam tenet. Cellae sic inscriptae
 * SCANDIBILES sunt (MundusSolum.scandibilia: mundus.h, SCANSIO).
 *
 * PURA et determinata: descriptio eadem scaenam eandem dat. Machinam
 * graphicam, fenestram et plagulas nescit. Omnia in piscina data
 * vivunt: vocans scaenam novam in piscina nova struit et veterem
 * totam solvit.
 *
 * NONDUM: descriptio ex plagula legenda; res manu positae plures;
 * aqua; genitores qui res multas reddunt (domus, oppidum).
 */

#ifndef GENITOR_SCAENA_H
#define GENITOR_SCAENA_H

/* <aedilis corpus="lib/genitor_scaena.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "mundus_solum.h"
#include "genitor.h"

#define GENITOR_SCAENA_REGULAE_MAXIMAE  VIII
#define GENITOR_SCAENA_FORMAE_MAXIMAE   XVI
#define GENITOR_SCAENA_RES_MAXIMAE      CCLVI
/* latus cellae tabulae gressus et latus faciei humi */
#define GENITOR_SCAENA_CELLA            0.25f
#define GENITOR_SCAENA_FACIES           2.0f
#define GENITOR_SCAENA_LATUS_MINIMUM    16.0f
#define GENITOR_SCAENA_LATUS_MAXIMUM    128.0f

nomen structura {
    constans Genitor* genitor;
      GenitorPetitio  petitio;     /* semen: forma prima; tempus anni
                                    * neglegitur (scaenae valet) */
                 i32 numerus;     /* res ponendae */
                 i32 formae;      /* formae diversae (I ..
                                    * GENITOR_SCAENA_FORMAE_MAXIMAE) */
                 f32 centrum_x;   /* area sparsionis: discus */
                 f32 centrum_z;
                 f32 radius;      /* 0: res in centro ipso */
                 f32 spatium;     /* distantia minima inter res
                                    * regulae */
                 f32 obstaculum;  /* radius solidi circa pedem; 0:
                                    * res non obstat */
                 i32 semen;       /* sparsionis */
    /* dispersio cuiusque parametri: forma quaeque valorem suum
     * fortuito intra valor +- dispersio sumit (intra fines
     * parametri), ex semine regulae et indice formae. 0: omnes
     * formae valores petitionis ipsos habent */
                 f32 dispersiones[GENITOR_PARAMETRA_MAXIMA];
} GenitorScaenaRegula;

nomen structura {
                    f32 latus;         /* humus quadrata circa
                                        * originem */
                    f32 tumuli;        /* altitudo tumulorum; 0 plana */
                    i32 semen;         /* humi */
                    f32 tempus_anni;   /* [0, 4): genitor.h */
                    f32 nix;           /* 0 .. 1: nix scaenae
                                        * (StatuaPictrixLux.nix) */
                    f32 vacuum_x;      /* locus liber (ubi persona
                                        * incipit): res sparsae eum */
                    f32 vacuum_z;      /* vitant */
                    f32 vacuum_radius;
    GenitorScaenaRegula regulae[GENITOR_SCAENA_REGULAE_MAXIMAE];
                    i32 regularum;
} GenitorScaenaDescriptio;

nomen structura GenitorScaena GenitorScaena;

/*
 * genitor_scaena_descriptio_ordinaria - scaena ordinaria genitoris:
 * res una (petitio data) prope originem, et lucus formarum VI circa
 * eam; persona ante rem incipit (vacuum_x, vacuum_z)
 *
 * @petitio: NIHIL = valores initiales genitoris
 */
vacuum
genitor_scaena_descriptio_ordinaria (
           constans Genitor* g,
    constans GenitorPetitio* petitio,
    GenitorScaenaDescriptio* descriptio);

/*
 * genitor_scaena_struere
 *
 * Descriptio cogitur (latus intra fines, numeri intra fines); regula
 * sine genitore aut cuius genitor NIHIL reddit praeteritur.
 *
 * Redde: NIHIL si argumenta NIHIL aut memoria deficit
 */
GenitorScaena*
genitor_scaena_struere (
    constans GenitorScaenaDescriptio* descriptio,
                             Piscina* piscina);

/* statua humi, finita */
Statua*
genitor_scaena_humus (
    GenitorScaena* s);

MundusSolum*
genitor_scaena_solum (
    GenitorScaena* s);

/* altitudo faciei pictae humi in (x, z); extra humum 0 */
f32
genitor_scaena_altitudo (
    constans GenitorScaena* s,
                       f32  x,
                       f32  z);

/* res positae (sine humo) */
i32
genitor_scaena_res (
    constans GenitorScaena* s);

/*
 * genitor_scaena_locatas - humus (prima) et res ut locatae pro
 * pictore
 *
 * Redde: numerus scriptarum (non plus capacitate)
 */
i32
genitor_scaena_locatas (
    constans GenitorScaena* s,
              StatuaLocata* locatae,
                       i32  capacitas);

/*
 * genitor_scaena_statuas - statuae DIVERSAE scaenae (humus et
 * formae), pro vocante qui eas ex machina solvere debet
 *
 * Redde: numerus scriptarum (non plus capacitate)
 */
i32
genitor_scaena_statuas (
    constans GenitorScaena*  s,
           constans Statua** statuae,
                       i32   capacitas);

/*
 * genitor_scaena_solum_transcribere - tabulam gressus scaenae in
 * tabulam VOCANTIS transcribere, quae locum suum in memoria tenet
 * dum scaenae struuntur et solvuntur (latus mundi indicem eius
 * tenet)
 *
 * @tabula: vacua (genera NIHIL): memoria ex piscina data sumitur;
 *          aliter mensurae eaedem esse debent
 *
 * Redde: FALSUM si argumenta NIHIL, mensurae differunt aut memoria
 * deficit (tabula non mutatur)
 */
b32
genitor_scaena_solum_transcribere (
    constans GenitorScaena* s,
               MundusSolum* tabula,
                   Piscina* piscina);

/* statua VACUA (nodus unus sine reti), finita: locus pro hospite qui
 * statuam loci postulat dum scaena humum fert. NIHIL si memoria
 * deficit */
Statua*
genitor_scaena_locus_vacuus (
    Piscina* piscina);

#endif /* GENITOR_SCAENA_H */
