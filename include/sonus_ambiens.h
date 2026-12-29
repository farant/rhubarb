/* sonus_ambiens.h - SONUS AMBIENS: strata loci (sonus_loci) et
 * clamores in mundo positi per exitum soni (auditus) sonantur
 *
 * sonus_loci dicit QUANTUM quodque stratum sonet; bibliotheca haec
 * plagulas legit, circulos et voces parat, mixturae iubet.
 *
 *   CONTINUUM   plagula iterans, cauda in caput mixta; plagula si
 *               abest, sonitus praeparatus eiusdem tituli
 *   VOX         plagula in voces secta, fortuita quaeque sonatur
 *   CLAMOR      vox animalis in loco certo (lucrum et positio ex
 *               distantia): vocans quando et ubi dicit
 *
 * NESCIT: ubi plagulae iaceant (SonusAmbiensVia a vocante), quis
 * clamet (tituli fontium in forma), qualis locus sit
 * (SonusAmbiensLocus a vocante; de terra generata: sonus_terrae.h).
 *
 * UNUS exitus per processum (auditus.h). Memoria e piscina data:
 * tabulae sonorum vivant dum exitus apertus est.
 *
 * USUS:
 *   sonus_ambiens_initiare(&s, &forma, piscina);
 *   sonus_ambiens_aperire(&s);
 *   quoque quadro:
 *     si (sonus_ambiens_curare(&s, tempus_anni, hora, ms, legere, x))
 *         sonus_ambiens_clamare(&s, 0, dx, dz, ante_x, ante_z);
 *   sonus_ambiens_claudere(&s);
 */
/* <aedilis corpus="lib/sonus_ambiens.c"/> */
#ifndef SONUS_AMBIENS_H
#define SONUS_AMBIENS_H

#include "latina.h"
#include "mixtura.h"
#include "piscina.h"
#include "sonus_loci.h"

/* sedes mixturae: primae soni ambientis et brevium, ceterae ALIENAE -
 * musicae (sonus_musicus.h), quae rectorem suum habet */
#define SONUS_AMBIENS_VOCES            XXXII
#define SONUS_AMBIENS_ALIENAE          XXXII
#define SONUS_AMBIENS_NUNTII           CXXVIII  /* alieni nondum lecti */

#define SONUS_AMBIENS_SEGMENTA_MAXIMA  VIII  /* voces strati unius */
#define SONUS_AMBIENS_CLAMORES_MAXIMI  IV    /* fontes clamorum */
#define SONUS_AMBIENS_CLAMORIS_VOCES   XXIV  /* voces clamoris unius */

/* via plagulae fontis in 'via'; FALSUM: abest */
nomen b32 (*SonusAmbiensVia) (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura);

/* factores loci auditoris in 'locus' ponere (quater in secunda
 * vocatur) */
nomen vacuum (*SonusAmbiensLocus) (
          vacuum* contextus,
  SonusLociLocus* locus);

nomen structura {
    /* ante nuntios impressos ("ludus: sonus: ...") */
             constans character* titulus;
    /* NIHIL: tabula ordinaria */
       constans SonusLociStratum* strata;
                             i32  numerus;
                             i64  semen;
                             f32  volumen;       /* 1 plenum */
                             i32  tempus_anni;
                 SonusAmbiensVia  via;
                          vacuum* contextus;     /* ad 'via' */
    constans character* constans* clamores;      /* fontes; vivant
                                                  * cum SonusAmbiens */
                             i32 clamorum;
} SonusAmbiensForma;

nomen structura {
          constans f32* tabula;
    SonusLociSegmentum  segmenta[SONUS_AMBIENS_CLAMORIS_VOCES];
                   i32  numerus;    /* voces in plagula */
                   i32  sonati;
                   i32  procul;     /* nimis longe aut sine voce */
} SonusAmbiensClamor;

/* campi legi possunt; soli per functiones mutantur */
nomen structura {
                        b32  apertus;
                    Piscina* piscina;
          SonusAmbiensForma  forma;
                    Mixtura* mixtura;
              MixturaRector* rector;
                  SonusLoci  loci;
             SonusLociLocus  locus;
                MixturaAnsa  ansae[SONUS_LOCI_STRATA_MAXIMA];
                        f32  missa[SONUS_LOCI_STRATA_MAXIMA];
               constans f32* vocum_tabulae[SONUS_LOCI_STRATA_MAXIMA];
         SonusLociSegmentum  segmenta[SONUS_LOCI_STRATA_MAXIMA]
                                 [SONUS_AMBIENS_SEGMENTA_MAXIMA];
                        i32 segmentorum[SONUS_LOCI_STRATA_MAXIMA];
         SonusAmbiensClamor clamores[SONUS_AMBIENS_CLAMORES_MAXIMI];
                        i32 sors;
                        i32 tempus_anni;
                        f32 tempus;       /* secundae ab initio */
                        f32 loci_mora;
                        f32 iussi_mora;
                        f32 aula_mora;
                        f32 aula_missa;
                        f32 census_mora;
    /* nuntii sedium alienarum, anulus */
             MixturaNuntius alieni[SONUS_AMBIENS_NUNTII];
                        i32 alienus_primus;
                        i32 alienorum;
    /* census */
                        i32 plagulae;     /* lectae */
                        i32 voces;        /* strata sonantia */
                        i32 sonatae;      /* voces singulae */
                        i32 vocatae;      /* voces omissae */
                        f32 apex;         /* apex summae maximus */
                        i32 tarda;        /* iussa tarda */
} SonusAmbiens;

/* statum parat, exitum NON aperit, nihil legit. FALSUM: argumenta
 * prava aut strata nimia (tum aperire quoque recusat) */
b32
sonus_ambiens_initiare (
                  SonusAmbiens* s,
    constans SonusAmbiensForma* forma,
                       Piscina* piscina);

/* exitum aperit, plagulas legit, strata continua lucro 0 incipit.
 * FALSUM (linea una impressa): sine exitu, ludus tacitus pergit */
b32
sonus_ambiens_aperire (
    SonusAmbiens* s);

/* quoque quadro: nuntii, locus, voces, aula, lucra. FALSUM si exitus
 * clausus aut ms 0: nihil actum (nec clamandum) */
b32
sonus_ambiens_curare (
         SonusAmbiens* s,
                  i32  tempus_anni,
                  f32  hora,
                  s64  ms,
    SonusAmbiensLocus  legere,
               vacuum* contextus);

/* clamor fontis 'genus' (index in forma.clamores), vox fortuita.
 * dx, d_z: fons minus auditor; ante: quo auditor spectat. FALSUM si
 * nimis longe, sine voce, aut sedes deest */
b32
sonus_ambiens_clamare (
    SonusAmbiens* s,
             i32  genus,
             f32  dx,
             f32  d_z,
             f32  ante_x,
             f32  ante_z);

/* nuntius sedis alienae (>= SONUS_AMBIENS_VOCES) proximus, a curare
 * servatus. FALSUM: nullus */
b32
sonus_ambiens_nuntium_alienum (
      SonusAmbiens* s,
    MixturaNuntius* nuntius);

/* tutum si non apertus */
vacuum
sonus_ambiens_claudere (
    SonusAmbiens* s);


/* ==================================================
 * PLAGULAE (ab aperire vocatae; statum initiatum volunt)
 * ================================================== */

/* tabulam @n exemplorum (plus quam IV s) in circulum vertit: secunda
 * ultima in primam mixta, vis aequata. Redde: longitudo nova, ZEPHYRUM
 * si nimis brevis */
i32
sonus_ambiens_circulum_iungere (
    f32* x,
    i32  n,
    f32* factor);

/* circulus sine iunctura audibili, vi aequata. NIHIL: nec plagula nec
 * sonitus, aut nimis brevis */
constans f32*
sonus_ambiens_circulum_legere (
          SonusAmbiens* s,
    constans character* fons,
                   i64  semen,
                   i32* longitudo);

/* voces plagulae, apice aequatae et oris lenitis, in tabula una;
 * segmenta in eam spectant. NIHIL: plagula abest aut tacet */
constans f32*
sonus_ambiens_voces_legere (
          SonusAmbiens* s,
    constans character* fons,
    SonusLociSegmentum* segmenta,
                   i32  maxima,
                   i32* numerus);

#endif /* SONUS_AMBIENS_H */
