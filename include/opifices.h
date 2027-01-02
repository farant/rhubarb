#ifndef OPIFICES_H
#define OPIFICES_H

/*
 * opifices.h - ORDO OPERUM: opus operario traditur, operarius memoria
 * quam nemo alius tangit computat, exitus perfectus redditur.
 * (project-specs/opifices-spec.md)
 *
 * REGULA DOMUS (Franus, 2026-12-22): fila SOLUM per hanc
 * bibliothecam. Vocans seram numquam capit nec videt.
 *
 * REGULAE (quae tutum faciunt):
 *
 *   R1  opus est functio et COPIA ingressus. Indices in ingressu
 *       solum ad data quae per vitam operis NON mutantur: vocans hoc
 *       promittit, bibliotheca inspicere non potest.
 *   R2  cuique operi piscina PROPRIA; exitus in ea allocatur.
 *   R3  dominium SEMEL transit, in messe: vocans exitum et piscinam
 *       accipit (servet aut destruat).
 *   R4  vocans solum INTERROGAT. Nulla functio vocantis in filo
 *       operarii umquam currit praeter opus ipsum.
 *   R5  filum unum DOMINUS ordinis est (quod creavit): mittere,
 *       status, metere, abicere, exspectare, numeri, destruere ab
 *       alio filo vocata RECUSANTUR (0, IGNOTUM, FALSUM, nihil).
 *   R6  opus solum bibliothecas INDICIS infra vocet.
 *   R7  operarii 0: opus in filo vocantis currit, in opifices_mittere.
 *       Exitus idem, fila nulla.
 *   R8  opus functio PURA ingressus sui sit: exitus idem quodcumque
 *       filum currit. Probationes cuiusque usoris hoc asserunt (0
 *       operarii contra N: octeti idem).
 *
 * INDEX bibliothecarum quas opus vocare licet (lectae, non coniectae:
 * sine statu communi scriptibili, sine tabulis tarde paratis, sine
 * piscina communi):
 *
 *   piscina          2026-12-22: nullus status communis; malloc per
 *                    alveum; imprimit solum cum deficit
 *   malloc / free    CRT: tuta in tribus platformis
 *   terrenum_moles, solidum, granitum, granitum_iuncturae,
 *   polyhedrum, fixus, terrenum (lectio regionis), stereometria
 *                    2026-12-22: nulla variabilis communis
 *                    scriptibilis (tabulae constantes solum), nullum
 *                    malloc, nulla impressio, nullus canalis; memoria
 *                    omnis ex piscina data. TerrenumRegio COPIATUR
 *                    tota; indices tituli in ea litteras constantes
 *                    monstrant.
 *
 *   castella, muri, muri_statua, castella_terra (struere),
 *   castella_situs (statuas_struere)
 *   castella_herbae (per castella_situs_statuas_struere)
 *                    2026-12-24: lectae; nulla variabilis communis
 *                    scriptibilis, memoria ex piscina data, nulla
 *                    impressio. Texturae communes LEGUNTUR solum.
 *   terrenum_statua, gramen, statua (finire, positura,
 *   sphaerae_partium), statua_structor, sors (status in acervo
 *   vocantis)
 *                    2026-12-23: lectae; nulla variabilis communis
 *                    scriptibilis, nullum malloc praeter piscinam
 *                    datam, nulla impressio. Imagines et statuae in
 *                    ingressu LEGUNTUR solum.
 *   statua_copia, statua_textus, terrenum_petra, terrenum_umor, terrenum_hedera
 *                    2026-12-30: lectae; nulla variabilis communis
 *                    scriptibilis, memoria ex piscina data, nulla
 *                    impressio.
 *
 *   orbis (aquae planae), orbis_insula (tofus_in), orbis_terrenum (lectio),
 *   terrenum_altitudo_nuda cum orbe
 *                    2026-12-31: lectae; nulla variabilis communis
 *                    scriptibilis. Orbis, regio, libra LEGUNTUR solum
 *                    et per operis vitam manent.
 *
 *   orbis_insula (ordines terrae), orbis_moles, fixus
 *                    2026-12-30: lectae; numeri integri soli, nulla
 *                    variabilis communis scriptibilis, nullum malloc.
 *                    Forma et campus in ingressu COPIANTUR.
 *
 *   genitor, genitor_pinnae_schisti, genitor_iugum_schisti,
 *   schistus (moles, petra, ruina, superficies), textura_genita,
 *   superficies, mathematica
 *                    2026-12-30: lectae; nulla variabilis communis
 *                    scriptibilis, nullum malloc praeter piscinam
 *                    datam, nulla impressio. Petitio copiatur.
 *
 *   charta_stilus, charta_signa, charta_insulae et quae legit:
 *   orbis_terrenum, orbis_flumen, orbis_insulae_loca (lectio),
 *   ambulator_sedes (lectio), castella_loca, castra, antrum
 *                    2026-12-31: lectae; nulla variabilis communis
 *                    scriptibilis, memoria ex piscina data, nulla
 *                    impressio. CastellaLoca cuique operi SUA.
 *
 *   genitor_saxum, granitum_superficies
 *                    2027-01-01: lectae; tabulae constantes solum,
 *                    memoria ex piscina data, nulla impressio.
 *
 *   lux_cellae, lux_memoria (per conclave_lumen)
 *                    2026-12-30: lectae; tabulae constantes solum,
 *                    memoria ex piscina data, nulla impressio. Statuae
 *                    et imagines earum LEGUNTUR solum.
 *
 *   antrum, castra, stelae (quaestiones cellae), castella_situs
 *   (struere), per quaestio_operis et castella_loca
 *                    2026-12-31: lectae; nulla variabilis communis
 *                    scriptibilis, nullum malloc praeter piscinam
 *                    datam, nulla impressio. Status et regio
 *                    COPIANTUR; castella quae regio monstrat vocans
 *                    tenet.
 *
 *   memoriale (_scripturae_opus)
 *                    2027-01-01: EXCEPTIO ad 'filum' infra. Scriptores
 *                    filum_scriptor iam aperti solum impelluntur
 *                    (lectiones in aperiendo solo notantur), et dominus
 *                    eos non tangit dum opus vivit.
 *
 *   imago (caricare_ex_memoria), flatura (inflare), imago_deminutio,
 *   typarium, scidularium_materia, scidularium_imago (aptare solum,
 *   non componere: litterae domini sunt)
 *                    2027-01-02: lectae; tabulae crc32 tarde parantur,
 *                    ergo dominus ante opus primum
 *                    scidularium_opera_initiare vocat; cetera memoria
 *                    ex piscina data, nulla impressio.
 *
 * NON licet sine opere: internamentum (tabula communis), filum et
 * lectiones (canalis), pictrix et quidquid machinam graphicam
 * tangit, assertiones credo (in filo domini, post messem),
 * memoria_exsecutabilis et interpres, quidquid processum gignit dum
 * operarii vivunt (POSIX).
 *
 * GRADUS: operarii infra filum domini currunt (stamen_summittere), ne
 * ludum morentur cum nuclei omnes occupati sunt; dum dominus in
 * opifices_exspectare aut opifices_destruere eos exspectat, gradu
 * ordinario. Exitus idem (R8), solum tempus aliud.
 *
 * Ordo: primum missum primum currit. Nullae prioritates: usor cui
 * ordo curae est pauca opera simul mittit et quid deinde mittat ipse
 * eligit.
 */

#include "latina.h"
#include "piscina.h"
#include "commentarius.h"

/* <aedilis corpus="lib/opifices.c"/> */

#define OPIFICES_OPERARII_MAXIMI  VIII
/* opera simul viva (exspectantia, currentia, parata non messa) */
#define OPIFICES_OPERA_MAXIMA     CCLVI

nomen structura Opifices Opifices;
nomen structura OpificisContextus OpificisContextus;

/*
 * opus: @ingressus copia data in opifices_mittere (NIHIL si
 * octeti 0); @piscina piscina operis propria; @contextus pro
 * opificis_abruptum.
 * Redde: exitus (in piscina), aut NIHIL si defecit
 */
nomen vacuum* (*OpificisOpus) (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus);

/* VERUM postquam opus abiectum est aut ordo destruitur: opus tum
 * desinere potest (NIHIL reddens; exitus eius numquam traditur).
 * Seram capit: non in ansa intima vocetur. */
b32
opificis_abruptum (
    constans OpificisContextus* contextus);

nomen i32 OpificisTessera;      /* 0 = nulla */

nomen enumeratio {
    OPIFICIS_IGNOTUM = 0,       /* tessera prava, messa aut abiecta */
    OPIFICIS_EXSPECTAT,
    OPIFICIS_LABORAT,
    OPIFICIS_PARATUM,
    OPIFICIS_DEFECIT            /* opus NIHIL reddidit */
} OpificisStatus;

/*
 * opifices_creare
 *
 * @operarii: 0 = sine filis (R7); negativum = quot nuclei minus
 *            unus, saltem I; numquam plus OPIFICES_OPERARII_MAXIMI.
 *            Si systema fila negat, pauciores (etiam 0).
 * @piscina:  ordo ipse; vivat quamdiu ordo
 *
 * Redde: NIHIL si piscina NIHIL aut memoria deficit
 */
Opifices*
opifices_creare (
        s32  operarii,
    Piscina* piscina);

/* VERUM (ab initio): operarii infra dominum. FALSUM: gradu ordinario,
 * dum dominus nihil aliud agit quam exitus eorum exspectat, sed per
 * quadra interrogat. Dominus solus. */
vacuum
opifices_summittere (
    Opifices* o,
         b32  summissi);

/* opera currentia finiuntur (abruptum vident), exspectantia
 * abiciuntur, fila iunguntur; piscinae operum non messorum
 * destruuntur. NIHIL: nihil fit */
vacuum
opifices_destruere (
    Opifices* o);

/*
 * opifices_mittere - opus mittere
 *
 * @ingressus, @octeti: tot octeti COPIANTUR (R1); 0 licet
 * @piscinae_magnitudo: alveus primus piscinae operis (0 recusatur)
 *
 * Redde: tessera, aut 0 si recusatum (argumenta prava, ordo plenus,
 * memoria deficit, vocans non dominus)
 */
OpificisTessera
opifices_mittere (
           Opifices* o,
       OpificisOpus  opus,
    constans vacuum* ingressus,
     memoriae_index  octeti,
     memoriae_index  piscinae_magnitudo);

OpificisStatus
opifices_status (
           Opifices* o,
    OpificisTessera  tessera);

/*
 * opifices_metere - opus PARATUM aut quod DEFECIT metere
 *
 * *exitus (NIHIL si defecit) et *piscina (NIHIL si nec piscina creari
 * potuit) vocanti traduntur (R3); tessera post hoc IGNOTA.
 *
 * Redde: FALSUM si nondum finitum, tessera prava aut exitus aut
 * piscina NIHIL (nihil mutatur)
 */
b32
opifices_metere (
           Opifices*  o,
    OpificisTessera   tessera,
             vacuum** exitus,
            Piscina** piscina);

/* abicere: exspectans numquam curret; currens abruptum videt et
 * exitus eius destruetur; finitum destruitur. Tessera statim IGNOTA */
vacuum
opifices_abicere (
           Opifices* o,
    OpificisTessera  tessera);

/*
 * opifices_exspectare - dormire donec tessera finita sit
 *
 * @ms: 0 aut minus = sine fine; aliter tempus summum CIRCITER
 *      (expergefactio spuria tempus denuo incipit)
 *
 * Pro instrumentis et probationibus, non pro quadris.
 * Redde: VERUM si PARATUM aut DEFECIT
 */
b32
opifices_exspectare (
           Opifices* o,
    OpificisTessera  tessera,
                s64  ms);

/*
 * COMMENTARIUS (commentarius.h): cum positus est, ordo ipse initium et
 * finem cuiusque operis in linea operarii sui notat. Opus nihil inde
 * videt, exitus nihil mutatur (R8). Commentarius ordinem superet.
 * @titulus lineas nominat ("terra 1", "terra 2").
 */
vacuum
opifices_commentarium_ponere (
              Opifices* o,
          Commentarius* c,
    constans character* titulus);

/* quo titulo opera huius functionis notentur (litterae constantes);
 * sine hoc "opus". Summum OPIFICES_TITULI_MAXIMI, ceterae "opus" */
#define OPIFICES_TITULI_MAXIMI  XXXII

vacuum
opifices_opus_nominare (
              Opifices* o,
          OpificisOpus  opus,
    constans character* titulus);

/*
 * MESSES in ordine quo factae sunt, ut memoriale (memoriale.h) notet in
 * quo gradu ludi exitus quisque acceptus sit: exitus ipse semper idem
 * est (R8), gradus variat. @ordinalis: quotum hoc opus inter opera
 * SUAE functionis missum sit, ab I; stabile etiam si opera alia ex
 * tempore muri mittuntur. Functiones sine titulo simul numerantur.
 *
 * Nemo haurit: priores OPIFICES_OPERA_MAXIMA manent, ceterae pereunt.
 * Dominus solus. Redde: FALSUM si nulla restat
 */
nomen structura {
    constans character* titulus;
                   i32  ordinalis;
} OpificisMessis;

b32
opifices_messem_haurire (
          Opifices* o,
    OpificisMessis* messis);

/* linea domini, ut bibliothecae quae ordinem tenent partes suas in
 * filo vocantis notent. NIHIL sine commentario */
CommentariiLinea*
opifices_linea_domini (
    constans Opifices* o);

/* linea fili quod opus nunc currit, ut opus partes SUAS notet. NIHIL
 * sine commentario aut contextu */
CommentariiLinea*
opificis_linea (
    constans OpificisContextus* contextus);

nomen structura {
    i32 operarii;
    i32 exspectantia;
    i32 laborantia;
    i32 parata;                 /* finita, nondum messa */
    i32 missa;                  /* ab initio */
    i32 abiecta;                /* ab initio */
    i32 relicta;                /* abiecta quae ADHUC CURRUNT: quidquid
                                 * ingressus eorum monstrat vivere
                                 * debet donec 0 */
} OpificesNumeri;

vacuum
opifices_numeri (
          Opifices* o,
    OpificesNumeri* numeri);

#endif /* OPIFICES_H */
