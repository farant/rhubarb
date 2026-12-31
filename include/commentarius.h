/* commentarius.h - COMMENTARIUS QUADRORUM: quid in quoque quadro
 * quamdiu factum sit, semper notatum; circa quadrum tardum momenta in
 * plagulam eunt
 *
 * Quaestio cui respondet: "ludus modo haesit - CUR?" Media et maxima
 * hoc non dicunt. Hic quaeque pars quadri initium et finem suum notat
 * (SPATIUM nominatum, nidificatum), quodque filum in LINEA sua. Anuli
 * fixi sunt: ultimae fere viginti secundae semper in memoria manent.
 * Cum quadrum solito longius est, quod circa id accidit in plagulam
 * textus scribitur, et causa quaeritur. bin/commentarius plagulam
 * legit: index causarum, tabula temporum (HTML), comparatio duorum.
 *
 * USUS (ludus):
 *   c = commentarius_creare(&optiones, piscina);
 *   l = commentarius_linea_domini(c);
 *   in ansa:
 *     commentarius_quadrum(c);
 *     commentarius_incipere(l, "terra: cura");
 *     ...
 *     commentarius_finire(l);
 *   opifices_commentarium_ponere(o, c);      opera operariorum
 *   pictrix_commentarium_ponere(p, c);       transitus et missa
 *   commentarius_claudere(c);
 *
 * REGULAE:
 *
 *   R1  c NIHIL aut linea NIHIL: nihil fit. Ludus sine commentario
 *       eadem vocat, et sumptus comparatio una est.
 *   R2  titulus litterae CONSTANTES (vivunt quamdiu commentarius):
 *       monstrator solus notatur. Non constantes per
 *       commentarius_titulus figuntur.
 *   R3  in lineam filum UNUM scribit. Notare nec allocat nec seram
 *       claudit nec exspectat: duae lectiones horologii et scriptura
 *       in anulum per spatium (sumptus: lib/commentarius.worklog.md).
 *   R4  cetera omnia (creare, quadrum, servare, effundere, claudere)
 *       filum DOMINI solum vocat: quod creavit.
 *   R5  exitus ludi numquam a commentario pendet: nihil hic legitur
 *       quod gradum mutet.
 *   R6  in plagula nihil privati est: tituli e codice, tempora,
 *       numeri. Nec viae nec nomina hominis nec textus scripti.
 *
 * QUADRUM TARDUM: intervallum inter duo initia quadrorum longius
 * COMMENTARII_TARDUM_PARS typici (medium fere novissimorum) et saltem
 * V ms supra id. Causa: titulus cuius tempus PROPRIUM (sine filiis)
 * solitum suum maxime superat; si exspectatio schirmi est, quaeritur
 * num charta graphica, multa missa aut programmata aliena eam
 * fecerint. Quod nullum spatium tegit "non notatum" dicitur, numquam
 * alii imputatur.
 *
 * DISCUS: cursus quisque plagulam unam habet, summum
 * COMMENTARII_PLAGULA_MAXIMA; in directorio novissimae
 * COMMENTARII_PLAGULAE manent. Scriptura per quadra dividitur, ne ipsa
 * quadrum tardum faciat.
 */
/* <aedilis corpus="lib/commentarius.c"/> */
#ifndef COMMENTARIUS_H
#define COMMENTARIUS_H

#include "latina.h"
#include "onus_machinae.h"
#include "piscina.h"

#define COMMENTARII_TITULI_MAXIMI   CCLVI
#define COMMENTARII_LINEAE_MAXIMAE  XXIV
#define COMMENTARII_TRANSITUS       XVI     /* chartae, per quadrum */
#define COMMENTARII_PLAGULA_MAXIMA  (XXXII * MXXIV * MXXIV)
#define COMMENTARII_PLAGULAE        XL
#define COMMENTARII_TARDUM_PARS     1.5
#define COMMENTARII_VIA             DXII

nomen structura Commentarius     Commentarius;
nomen structura CommentariiLinea CommentariiLinea;

nomen structura {
    constans character* ludus;        /* "ambulator": in titulo
                                       * plagulae */
    constans character* directorium;  /* creatur si deest; NIHIL: in
                                       * memoria solum */
    constans character* nota;         /* quid cursus sit ("" aut
                                       * NIHIL): in caput plagulae,
                                       * R6 */
} CommentariiOptiones;

/* NIHIL si memoria deficit. Plagula aperiri non potest: commentarius
 * in memoria solum (commentarius_via tum NIHIL) */
Commentarius*
commentarius_creare (
    constans CommentariiOptiones* optiones,
                         Piscina* piscina);

/* quae pendent scribere, summam addere, plagulam claudere. Post hoc
 * c mortuus est: opifices et pictrix prius claudantur */
vacuum
commentarius_claudere (
    Commentarius* c);

/* plagula cursus, aut NIHIL */
constans character*
commentarius_via (
    constans Commentarius* c);


/* ==================================================
 * Notare (via calida)
 * ================================================== */

/* linea fili domini */
CommentariiLinea*
commentarius_linea_domini (
    Commentarius* c);

/* lineam novam fili alterius parare (dominus vocat ANTEQUAM filum
 * illud scribit). NIHIL si plenae sunt */
CommentariiLinea*
commentarius_lineam_addere (
          Commentarius* c,
    constans character* titulus);

vacuum
commentarius_incipere (
      CommentariiLinea* linea,
    constans character* titulus);

/* spatium quo filum solum EXSPECTAT (schirmum, moram): in causis
 * aliter tractatur */
vacuum
commentarius_exspectare (
      CommentariiLinea* linea,
    constans character* titulus);

/* spatium ultimum apertum claudit */
vacuum
commentarius_finire (
    CommentariiLinea* linea);

/* numerus in tempore (locus personae, quot struantur) */
vacuum
commentarius_numerus (
      CommentariiLinea* linea,
    constans character* titulus,
                   s32  valor);

/* tot octeti in chartam graphicam missi */
vacuum
commentarius_missum (
    CommentariiLinea* linea,
                 i32  octeti);


/* ==================================================
 * Dominus
 * ================================================== */

/* titulum non constantem figere (idem textus: idem monstrator).
 * NIHIL si tabula plena */
constans character*
commentarius_titulus (
          Commentarius* c,
    constans character* textus);

/* QUADRUM INCIPIT (prius finitur): semel in ansa, ubi quadrum re vera
 * agitur */
vacuum
commentarius_quadrum (
    Commentarius* c);

/* numerus quadri currentis, a I; ZEPHYRUM ante primum */
i32
commentarius_quadri_numerus (
    constans Commentarius* c);

/* onus machinae ab alio lectum (commentarius_onus.h): commentarius ipse
 * systema non interrogat. Primum basis est, sequentia comparantur */
vacuum
commentarius_onus_dare (
             Commentarius* c,
    constans OnusMachinae* onus);

/* transitus unus in charta graphica. Initium et finis in horologio
 * CHARTAE (nanosecundae, initium arbitrarium); submissio in horologio
 * processoris (fenestra_tempus_obtinere_pulsus) cum mandatum datum
 * est: ex his lector chartam in tempus processoris ponit */
nomen structura {
    constans character* titulus;
                   i64  submissio;
                   i64  initium;
                   i64  finis;
} CommentariiTransitus;

/* responsa chartae pro quadro @quadrum, aliquot quadra post. Transitus
 * se tegere possunt (Metal): tempus chartae UNIO est, numquam summa */
vacuum
commentarius_chartam_addere (
                     Commentarius* c,
                              i32  quadrum,
    constans CommentariiTransitus* transitus,
                              i32  numerus);

/* homo aliquid sensit: momenta proxima servare, ut circa quadrum
 * tardum. @causa verbum unum aut pauca */
vacuum
commentarius_servare (
          Commentarius* c,
    constans character* causa);

/* PERICULUM (charta graphica amissa): omnia quae in memoria sunt
 * STATIM in plagulam, sine charta graphica, sine exspectatione, spatia
 * adhuc aperta inclusa. Post hoc ludus pergere aut claudere potest.
 *
 * Redde: VERUM si in plagula sunt */
b32
commentarius_effundere (
          Commentarius* c,
    constans character* causa);


/* ==================================================
 * Summa
 * ================================================== */

nomen structura {
    i32 quadra;
    i32 tarda;             /* solito longiora */
    i32 supra_xxv;         /* longiora XXV ms; prima X quadra (initium
                            * ludi) nec hic nec infra numerantur */
    i32 supra_l;           /* longiora L ms */
    f64 typicum;           /* ms */
    f64 medianum;          /* ms; granum dimidia ms */
    f64 nonagesimum_nonum;
    f64 longissimum;
    i32 amissa;            /* eventa quae anulus ante scripturam
                            * obruit */
} CommentariiSumma;

vacuum
commentarius_summa (
    constans Commentarius* c,
         CommentariiSumma* summa);

/* causa n-ta, a gravissima (summa excessus) */
nomen structura {
    constans character* titulus;
                   i32  tarda;       /* quot quadra tarda */
                   f64  excessus;    /* ms supra solitum, summa */
                   f64  longissimum; /* ms: quadrum pessimum eius */
} CommentariiCausa;

/* Redde: FALSUM si pauciores sunt */
b32
commentarius_causa (
    constans Commentarius* c,
                      i32  index,
         CommentariiCausa* causa);

/* quadra novissima, vetustius primum (ad graphum in schirmo) */
#define COMMENTARII_NOVISSIMA  CCLVI

nomen structura {
    f32 ms;
    b32 tardum;
} CommentariiQuadrum;

/* Redde: numerum (ad @capacitas et COMMENTARII_NOVISSIMA) */
i32
commentarius_quadra_novissima (
    constans Commentarius* c,
       CommentariiQuadrum* quadra,
                      i32  capacitas);

/* quadrum tardum cuius causa novissime iudicata est */
nomen structura {
    constans character* titulus;
                   f64  ms;
                   f64  secundae;    /* quot secundis ante quadrum
                                      * currens */
} CommentariiTardum;

/* Redde: FALSUM si nullum adhuc */
b32
commentarius_ultimum_tardum (
    constans Commentarius* c,
        CommentariiTardum* tardum);

#endif /* COMMENTARIUS_H */
