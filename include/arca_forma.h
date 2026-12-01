/* arca_forma.h - OBIECTUM SIGILLATUM arcae (arca-spec II.3; arca-
 * plan-1 T3): forma una pro segmentis, imaginibus, massis et anulo.
 *
 * Integri omnes ordine magno (big-endian).
 *
 *   caput (LXXVI octeti)
 *     0  IV    "ARCA"
 *     4  I     forma = 1
 *     5  I     genus: 1 segmentum, 2 imago, 3 massa, 4 anulus
 *     6  II    0
 *     8  IV    numerus magistrae (genus 4: 0)
 *    12  IV    mensura frusti plani = 1048576
 *    genera 1-3:
 *    16  XII   vector involucri (fortuitus)
 *    28  XXXII clavis obiecti involuta
 *    60  XVI   signum involucri
 *    genus 4 (arca_phrasis.h): sal et parametri Argon2id
 *   corpus
 *     frusta: quodque = planum sigillatum + signum (XVI)
 *
 * CLAVIS OBIECTI: XXXII octeti fortuiti, UNI obiecto, numquam iterum.
 * INVOLUCRUM: aead sub clave involucri magistrae, vectore fortuito,
 *   aad = caput[0..15] + titulus obiecti in situla - obiectum sub
 *   titulo alio non aperitur.
 * FRUSTA: omne praeter ultimum EXACTE ARCA_FRUSTUM octetos planos
 *   tenet; ultimum 0..ARCA_FRUSTUM. Vector frusti i = VII zephyri +
 *   i (IV octeti) + I octetus (1 = ultimum, 0 = aliud); aad = caput
 *   totum. Frustum absens, iteratum, transpositum aut truncatum non
 *   aperitur. Obiectum vacuum = frustum ultimum unum vacuum.
 *
 * RIVUS: ArcaRivus ante usum primum NULLUS esse debet (memset 0 aut
 * arca_rivum_delere) - incipere rivum VIVUM recusat. Rivus post
 * frustum ultimum aut post errorem MORTUUS est et clavis deleta.
 * Apertor post frusta arca_aperire_finire vocat: sine ea obiectum
 * truncatum a toto non distinguitur.
 *
 * Fortuita in nucleo ARGUMENTUM sunt (ARCA_FORTUITA_MENSURA octeti:
 * clavis obiecti XXXII + vector involucri XII) ut forma octetim
 * pinnari possit; variantes "_fortuito" ea ex moneta sumunt.
 * NUCLEUS (arca_sigillare_incipere, arca_sigillare_totum_cum) PRO
 * PROBATIONIBUS ET PLAGULIS AUREIS EST: fortuita iterata clavem
 * obiecti eandem duobus obiectis dant (recensio I3) - codex
 * productionis variantes "_fortuito" et arca_sigillare_totum vocat,
 * et in omni conatu iterato fortuita NOVA sumit. */
#ifndef ARCA_FORMA_H
#define ARCA_FORMA_H

/* <aedilis corpus="lib/arca_forma.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "arca_anulus.h"

#define ARCA_CAPUT_MENSURA     LXXVI
#define ARCA_FRUSTUM           (MXXIV * MXXIV)
#define ARCA_SIGNUM            XVI
#define ARCA_FORTUITA_MENSURA  XLIV
#define ARCA_TITULUS_MAXIMUS   MXXIV

nomen enumeratio {
    ARCA_SEGMENTUM = I,
    ARCA_IMAGO,
    ARCA_MASSA,
    ARCA_ANULUS
} ArcaGenus;

nomen structura {
     i8 clavis[ARCA_CLAVIS];
     i8 caput[ARCA_CAPUT_MENSURA];
    i32 index;       /* frustum proximum */
    b32 vivus;
    b32 finitus;     /* frustum ultimum transiit */
    b32 aperiens;    /* rivus apertionis (non sigillationis) */
} ArcaRivus;

/* sigillationem incipere (genera 1-3): magistra SUMMA anuli; caput
 * (ARCA_CAPUT_MENSURA octeti) scribitur. FALSUM si rivus vivus,
 * genus malum, titulus vacuus aut > ARCA_TITULUS_MAXIMUS, anulus
 * malus. */
b32
arca_sigillare_incipere (
              ArcaRivus* rivus,
    constans ArcaAnulus* anulus,
              ArcaGenus  genus,
                 chorda  titulus,
            constans i8* fortuita,
                     i8* caput);

/* idem, fortuita ex moneta_octeti_fortuiti; FALSUM et si fons
 * deficit */
b32
arca_sigillare_incipere_fortuito (
              ArcaRivus* rivus,
    constans ArcaAnulus* anulus,
              ArcaGenus  genus,
                 chorda  titulus,
                     i8* caput);

/* frustum in loco sigillare: data n octetos planos tenet et locum
 * pro n + ARCA_SIGNUM. n == ARCA_FRUSTUM nisi ultimum (tunc 0..
 * ARCA_FRUSTUM). Reddit n + ARCA_SIGNUM; 0 = usus malus (rivus
 * mortuus fit). */
i32
arca_sigillare_frustum (
    ArcaRivus* rivus,
           i8* data,
          i32  n,
          b32  ultimum);

/* apertionem incipere (genera 1-3): caput probatur, clavis obiecti
 * ex involucro. FALSUM si rivus vivus, caput malum, magistra in
 * anulo absens, titulus alius, involucrum mutatum. */
b32
arca_aperire_incipere (
              ArcaRivus* rivus,
    constans ArcaAnulus* anulus,
                 chorda  titulus,
            constans i8* caput,
              ArcaGenus* genus);

/* frustum sigillatum (n octeti cum signo) in loco aperire. Reddit
 * mensuram plani (n - ARCA_SIGNUM); -I = recusatum (data nulla,
 * rivus mortuus). */
s32
arca_aperire_frustum (
    ArcaRivus* rivus,
           i8* data,
          i32  n,
          b32  ultimum);

/* apertio finita? VERUM solum si frustum ULTIMUM apertum est; rivus
 * deletur. OBIECTUM TOTUM EST SOLUM SI HAEC VERUM REDDIT (recensio
 * I1): bibliotheca finem obiecti nescit - 'ultimum' a vocatore
 * accipit, et vocator id ex MENSURA OBIECTI in octetis sumere debet,
 * numquam ex lectione brevi. Obiectum post frustum plenum sectum
 * frusta sua omnia bene aperit; sola haec functio sectionem dicit. */
b32
arca_aperire_finire (
    ArcaRivus* rivus);

/* caput sine clavibus inspicere (genera 1-4): FALSUM si signum
 * "ARCA", forma, genus, octeti reservati aut mensura frusti mala */
b32
arca_caput_inspicere (
    constans i8* caput,
      ArcaGenus* genus,
            i32* magistra);

/* rivus super clavem et caput data (genus 4: clavis ex phrasi).
 * FALSUM si rivus vivus aut caput malum. */
b32
arca_rivum_clave_parare (
      ArcaRivus* rivus,
    constans i8* clavis,
    constans i8* caput);

/* rivum delere (clavis et status nulli) */
vacuum
arca_rivum_delere (
    ArcaRivus* rivus);

/* obiectum totum in memoria (segmenta, probationes): caput + frusta.
 * Vacua si recusatum. */
chorda
arca_sigillare_totum (
    constans ArcaAnulus* anulus,
              ArcaGenus  genus,
                 chorda  titulus,
                 chorda  planum,
                Piscina* piscina);

/* idem cum fortuitis datis (nucleus; probationes) */
chorda
arca_sigillare_totum_cum (
    constans ArcaAnulus* anulus,
              ArcaGenus  genus,
                 chorda  titulus,
                 chorda  planum,
            constans i8* fortuita,
                Piscina* piscina);

/* obiectum totum aperire; FALSUM = recusatum, planum vacuum */
b32
arca_aperire_totum (
    constans ArcaAnulus* anulus,
                 chorda  titulus,
                 chorda  obiectum,
                Piscina* piscina,
                 chorda* planum,
              ArcaGenus* genus);

#endif /* ARCA_FORMA_H */
