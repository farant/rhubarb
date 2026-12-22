/*
 * mundus_pictura.h - pictura mundi: humus semel picta, quadrum
 *
 * HUMUS (project-specs/mundus-spec.md IV.5): locus solus, visu
 * parallelo fixo pictus (statua_scaenam_pingere) et dithering
 * Atkinson in palettam redactus, per REGIONES quadratas in craticula
 * pixelorum MUNDI (non lateris). Regio fit cum visus eam primum
 * attingit et deinde servatur: indices palettae et profunditas.
 * Quadrum humum suam ex regionibus copiat.
 *
 * Cur: pictura cruda pixelis integris lapsa eadem est, sed Atkinson
 * denuo currens quintam partem pixelorum mutat (spec III.3) - humus
 * per quadrum redacta toto visu micaret. Semel redacta et lapsa
 * quiescit.
 *
 * QUADRUM (spec IV.6): humus copiata; deinde corpus quodque in visu
 * positum, SOLUM in capsam suam parvam pictum, pixelis post
 * profunditatem quadri iacentibus demptis, exemplariis sub ea larva
 * redactum (statuae_picturam_dithering) et superpositum. Profunditas
 * quadri etiam corpora accipit: propius vincit, ordo corporum nihil
 * mutat. Corpus 'sequens' in medio quadri stat.
 */

#ifndef MUNDUS_PICTURA_H
#define MUNDUS_PICTURA_H

/* <aedilis corpus="lib/mundus_pictura.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "mundus.h"

/* visus mundi fixus */
#define MUNDUS_GYRUS               45.0f
#define MUNDUS_INCLINATIO          35.0f
#define MUNDUS_PIXELA_PER_UNITATEM 40.0f
/* latus regionis humi (pixela) */
#define MUNDUS_REGIO               CCLVI
/* index et profunditas pixeli extra locum intra regionem factam (in
 * copia: fundus vocantis et haec profunditas) */
#define MUNDUS_PROFUNDITAS_VACUA   1.0e30f

nomen structura MundusHumus MundusHumus;

/* dithering humi: Atkinson (ordinarium) aut exemplaria. Humus semel
 * per regionem redigitur, ergo sumptus exemplariorum (circa XLIII ms
 * per regionem contra II-V) semel solvitur. */
nomen enumeratio {
    MUNDUS_HUMUS_ATKINSON = ZEPHYRUM,
    MUNDUS_HUMUS_EXEMPLARIA,
    MUNDUS_HUMI_MODORUM
} MundusHumiModus;

/* visus mundi cum origine data (pixela mundi), illuminatus */
StatuaScaenaVisus
mundus_visus (
    s32 origo_x,
    s32 origo_y);

/*
 * mundus_humus_creare - humum loci parare (nulla regio adhuc fit)
 *
 * @locus:   statua finita; vivere debet dum humus vivit
 * @activi:  colores palettae activi (XVI); copiantur
 * @piscina: regiones in ea servantur; vivere debet dum humus vivit
 *
 * Redde: NIHIL si argumenta NIHIL aut piscina deficit
 */
MundusHumus*
mundus_humus_creare (
    constans Statua* locus,
       constans b32* activi,
            Piscina* piscina);

/* ut mundus_humus_creare (quod Atkinson est), modo dato. Modus
 * ignotus: NIHIL. Modus mutatur humo nova creata: regiones veteris
 * in piscina eius manent, ergo vocans humo piscinam propriam dat et
 * eam ante vacat. */
MundusHumus*
mundus_humus_creare_modi (
    constans Statua* locus,
       constans b32* activi,
    MundusHumiModus  modus,
            Piscina* piscina);

/*
 * mundus_humus_copiare - rectangulum pixelorum mundi copiare
 *
 * @origo_x, @origo_y: pixelum mundi anguli summi sinistri
 * @fundus:      index scriptus ubi locus non tegit
 * @indices:     latitudo * altitudo, indices palettae
 * @profunditas: latitudo * altitudo aut NIHIL; ubi locus non tegit
 *               MUNDUS_PROFUNDITAS_VACUA
 *
 * Regiones quas rectangulum tangit et quae nondum factae sunt nunc
 * fiunt (semel). Regio tota extra fines loci numquam fit.
 *
 * Redde: FALSUM si h aut indices NIHIL aut piscina deficit
 */
b32
mundus_humus_copiare (
    MundusHumus* h,
            s32  origo_x,
            s32  origo_y,
            i32  latitudo,
            i32  altitudo,
             i8  fundus,
             i8* indices,
            f32* profunditas);

/* regiones iam factae (probationibus et mensurae) */
i32
mundus_humus_regiones (
    constans MundusHumus* h);


/* ==================================================
 * Corpora et quadrum
 * ================================================== */

/* corpus latius quam hoc (unitates) minuitur etiam si altitudo II non
 * attingitur (aranea lata et humilis) */
#define MUNDUS_CORPORIS_LATITUDO_MAXIMA 3.0f
/* fines altitudinis statuae quae unitates mundi tenet: brevior aut
 * altior ad finem scalatur (plagula male mensa nec evanescit nec
 * quadrum implet) */
#define MUNDUS_CORPORIS_ALTITUDO_MINIMA 0.25f
#define MUNDUS_CORPORIS_ALTITUDO_MAXIMA 4.0f
/* capsa corporis maxima (pixela per latus); maior praeciditur */
#define MUNDUS_CAPSA_MAXIMA             DXII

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

/*
 * mundus_pixelum_puncti - pixelum mundi (integrum, deorsum
 * rotundatum) puncti mundi, visu fixo. Pixelum in quadro = hoc minus
 * origo quadri (mundus_quadri_origo).
 */
vacuum
mundus_pixelum_puncti (
    StereometriaVector  punctum,
                   s32* x,
                   s32* y);

/*
 * mundus_quadri_origo - origo quadri (pixela mundi) ut medium corporis
 * 'sequens' in medio quadri stet
 *
 * Redde: FALSUM si argumenta NIHIL aut sequens extra fines
 */
b32
mundus_quadri_origo (
    constans Mundus* mundus,
                i32  sequens,
                i32  latitudo,
                i32  altitudo,
                s32* origo_x,
                s32* origo_y);

/*
 * mundus_quadrum_pingere - quadrum: humus + corpora
 *
 * @formae:   corpus c formam formae[c->forma] habet; forma extra
 *            fines aut sine statua: corpus non pingitur
 * @sequens:  index corporis in medio
 * @fundus:   index palettae extra locum
 * @indices:  latitudo * altitudo, a vocante praebiti
 * @piscina:  memoria temporaria quadri
 *
 * Dum transitus_restat corporis positivum est, positura cycli
 * relicti (ad tempus_prius) in novam miscetur (statua_positura_mixta;
 * pondus 1 - restat / MUNDUS_TRANSITUS).
 * Positura corporis ex statu (MundusCorpus.status): cyclus_currendi
 * dum currit (si deest, cyclus_ambulandi tempore
 * MUNDUS_FORMA_CURSUS_SINE_CYCLO multiplicato); cyclus_ambulandi ad
 * tempus_motus dum ambulat;
 * aliter cyclus_quietis ad tempus_quietis (aut positura quietis si
 * cyclus nullus). Status saltus (SALIT, CADIT, DESCENDIT, VOLVIT) ad
 * tempus_status: cyclus casus volvitur; saltus, descensus et volutio
 * SEMEL currunt, in tempus status sui pressi (MUNDUS_FORMA_SALTUS_
 * TEMPUS, MUNDUS_DESCENSUS, MUNDUS_VOLUTIO), et in fine manent.
 *
 * Redde: FALSUM si argumenta NIHIL, sequens extra fines aut memoria
 * deficit; latitudo aut altitudo 0: VERUM, nihil scribitur
 */
b32
mundus_quadrum_pingere (
             MundusHumus* humus,
         constans Mundus* mundus,
    constans MundusForma* formae,
                     i32  formarum,
                     i32  sequens,
            constans b32* activi,
                      i8  fundus,
                     i32  latitudo,
                     i32  altitudo,
                      i8* indices,
                 Piscina* piscina);

#endif /* MUNDUS_PICTURA_H */
