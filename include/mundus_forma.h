/*
 * mundus_forma.h - quomodo statua corpus mundi gerat
 *
 * FORMA: qui cyclus statuae cui statui corporis serviat (ex titulis:
 * "walk", "run", "idle" ...) et qua scala statua corpori aptetur.
 * LOCARE: corpus nunc quale est ut statua locata, quam pictor quivis
 * accipit. Nec pictorem nec palettam novit.
 *
 * USUS:
 *   forma = mundus_forma(statua, piscina);
 *   quoque quadro:
 *     si (mundus_corpus_locare(&corpus, &forma, &locata, quadri))
 *         statua_locatae_addere(index, &locata);
 *   'quadri': piscina quam quadrum quodque vacat.
 */

#ifndef MUNDUS_FORMA_H
#define MUNDUS_FORMA_H

/* <aedilis corpus="lib/mundus_forma.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "mundus.h"

/* corpus latius quam hoc (unitates) minuitur etiam si altitudo II non
 * attingitur (aranea lata et humilis) */
#define MUNDUS_CORPORIS_LATITUDO_MAXIMA 3.0f
/* fines altitudinis statuae quae unitates mundi tenet: brevior aut
 * altior ad finem scalatur (plagula male mensa nec evanescit nec
 * quadrum implet) */
#define MUNDUS_CORPORIS_ALTITUDO_MINIMA 0.25f
#define MUNDUS_CORPORIS_ALTITUDO_MAXIMA 4.0f

/* statua sine cyclo currendi: cyclus ambulandi tanto celerior */
#define MUNDUS_FORMA_CURSUS_SINE_CYCLO   1.8f
/* cyclus saltus in tot secundas premitur (tempus ascensus) */
#define MUNDUS_FORMA_SALTUS_TEMPUS       0.3f

/* quomodo statua in mundo adhibetur */
nomen structura {
    constans Statua* statua;
                s32  cyclus_ambulandi;  /* -1 = nullus (quies) */
                s32  cyclus_quietis;    /* -1 = positura quietis */
                s32  cyclus_currendi;   /* -1 = ambulandi celerior */
                s32  cyclus_saltus;     /* surgit; -1 = casus */
                s32  cyclus_casus;      /* cadit; -1 = saltus finis */
                s32  cyclus_descensus;  /* solum tangit; -1 = quies */
                s32  cyclus_volutionis; /* saltus aeris; -1 = saltus */
                s32  cyclus_natandi;    /* natat; -1 = ambulandi */
                s32  cyclus_fluitandi;  /* in aqua quiescit; -1 =
                                         * quietis */
                s32 cyclus_ictus;      /* ictus; -1 = volutionis */
                /* SCANSIO (mundus.h). Sine cyclo pendendi persona
                 * non scandit; ceteri absentes: pendendi */
                s32 cyclus_pendendi;   /* "hang" */
                s32 cyclus_prehensionis; /* "grab"; semel */
                s32 cyclus_scandendi;  /* "climb" sine "ledge";
                                        * deorsum retro currit */
                s32 cyclus_rependi_sinistra; /* "shuffle_left" */
                s32 cyclus_rependi_dextra;   /* "shuffle_right" */
                s32 cyclus_prosilitionis; /* "lunge"; semel */
                s32 cyclus_emersionis; /* "ledge"; semel */
                f32 scala;             /* ad altitudinem II (aut
                                         * latitudinem maximam); I si
                                         * statua unitates mundi tenet
                                         * (intra fines altitudinis) */
                f32 altitudo;          /* altitudo corporis in mundo
                                         * (quies, scalata) */
                f32 imum;              /* y infimum positurae quietis
                                         * (pedes), in spatio statuae */
                f32 medium_x;          /* medium capsae quietis */
                f32 medium_z;
} MundusForma;

/*
 * mundus_forma - formam ex statua derivare
 *
 * cyclus_ambulandi: primus cuius titulus "walk" continet; aliter
 * primus; aliter -1. cyclus_quietis: primus cuius titulus "idle"
 * continet; aliter -1. cyclus_currendi: primus cuius titulus "run"
 * continet; aliter -1. cyclus_saltus "takeoff", cyclus_casus
 * "fall", cyclus_descensus "land", cyclus_volutionis "somersault"
 * aut "roll", cyclus_natandi "breaststroke" aut "swim",
 * cyclus_fluitandi "tread", cyclus_ictus "dash": primus cuius titulus
 * verbum continet; aliter -1.
 * scala: capsa positurae quietis ad altitudinem
 * MUNDUS_CORPORIS_ALTITUDO, nisi latitudo tunc MAXIMAM excedat.
 * Statua quae unitates mundi tenet (Statua.unitates_mundi: plastica)
 * magnitudinem suam servat - scala I - nisi altitudo extra
 * MUNDUS_CORPORIS_ALTITUDO_MINIMA .. _MAXIMA cadat (tunc ad finem)
 * aut latitudo MAXIMAM excedat. altitudo: altitudo scalata; capsa
 * picturae corporis circa dimidium eius ponitur.
 * Statua NIHIL aut sine verticibus: scala I, cycli -1.
 *
 * @piscina: memoria temporaria (matrices quietis); NIHIL: capsa per
 *           sphaeram ambientem aestimatur
 */
MundusForma
mundus_forma (
    constans Statua* statua,
            Piscina* piscina);

/*
 * mundus_corpus_locare - corpus ut statuam locatam parare: positura
 * (cyclus ambulandi aut quietis, transitus mixtus ut in
 * mundus_quadrum_pingere) et locatio in mundo (pedes in loco
 * corporis, scala formae, facies). Pictor quivis eam accipit.
 *
 * @locata:  scribitur; sphaerae NIHIL
 * @piscina: matrices positurae in ea; vivant dum locata pingitur
 *
 * Redde: FALSUM si argumenta NIHIL, forma sine statua aut memoria
 * deficit
 */
b32
mundus_corpus_locare (
    constans MundusCorpus* c,
     constans MundusForma* forma,
             StatuaLocata* locata,
                  Piscina* piscina);

/* cyclus statuae quem corpus nunc agit; -1: nullus aut NIHIL */
s32
mundus_corporis_cyclus (
    constans MundusCorpus* c,
     constans MundusForma* forma);

#endif /* MUNDUS_FORMA_H */
