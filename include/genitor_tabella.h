/*
 * genitor_tabella.h - tabella parametrorum genitoris (genitor.h):
 * index quem lusor moderamine aut clavibus percurrit et mutat
 *
 * ORDINES: parametra genitoris ordine declarationis, deinde SEMEN,
 * deinde TEMPUS ANNI. Ordo unus electus est. Mutatio valorem per
 * passum parametri movet (intra fines); semen I addit aut demit;
 * tempus per quattuor tempora circumit.
 *
 * DISPERSIO: cuique parametro numerus alter, quantum res sparsae a
 * valore discedere possint (genitor_scaena.h: dispersiones). Semen et
 * tempus dispersionem non habent.
 *
 * COETUS (genitor familiae, genitor.h): tabella coetum UNUM monstrat
 * - parametra eius, deinde semen et tempus - et lineam tituli
 * "< 2/5 colour >". Post coetus parametrorum coetus ultimus valores
 * DERIVATOS monstrat (legi possunt, mutari non possunt). Ordo
 * electus semper inter visos est. Genitor sine familia: coetus
 * nullus, ordines omnes visi, ut antea.
 *
 * 'versio' crescit quotiens PETITIO mutatur (non cum ordo electus
 * solus movetur): vocans rem tunc denuo gignit. Tabella ipsa nihil
 * gignit et nihil de mundo scit; genitor_tabella_pingere eam per
 * mandata in aream datam pingit.
 */

#ifndef GENITOR_TABELLA_H
#define GENITOR_TABELLA_H

/* <aedilis corpus="lib/genitor_tabella.c"/> */

#include "latina.h"
#include "genitor.h"
#include "mandatum.h"

#define GENITOR_TABELLA_LINEA_MAXIMA  LXIV
/* characteres lineae pictae; latitudo tabellae inde */
#define GENITOR_TABELLA_COLUMNAE      XL

nomen structura {
    constans Genitor* genitor;
      GenitorPetitio  petitio;
                 f32  dispersiones[GENITOR_PARAMETRA_MAXIMA];
                 b32  fixa[GENITOR_PARAMETRA_MAXIMA]; /* mundus valorem
                                        * tenet: non mutatur, et
                                        * linea id dicit */
                 b32  aperta;
                 s32  electus;   /* ordo: 0 .. ordines - I */
                 s32  coetus;    /* coetus monstratus */
                 i32  versio;    /* petitio mutata */
} GenitorTabella;

/* clausa, ordo primus electus, versio 0. @petitio NIHIL: valores
 * initiales. Genitor NIHIL: tabella vacua (nihil agit) */
vacuum
genitor_tabella_initiare (
             GenitorTabella* t,
           constans Genitor* g,
    constans GenitorPetitio* petitio);

/* parametra + II (semen, tempus); 0 si genitor deest */
i32
genitor_tabella_ordines (
    constans GenitorTabella* t);

/* coetus tabellae: coetus genitoris et unus derivatorum (si qua
 * sunt); 0 si genitor sine familia */
i32
genitor_tabella_coetus (
    constans GenitorTabella* t);

/*
 * genitor_tabella_coetum_movere - coetum monstratum movere
 * (circumit); ordo electus fit primus coetus novi
 *
 * Redde: FALSUM si coetus nulli aut tabella clausa (vocans tunc
 * bullas ad aliud adhibere potest). Petitio non mutatur
 */
b32
genitor_tabella_coetum_movere (
    GenitorTabella* t,
               s32  gradus);

/*
 * genitor_tabella_visi - ordines coetus monstrati, ordine picturae
 *
 * @ordines: non minus quam GENITOR_PARAMETRA_MAXIMA + II, aut NIHIL
 *
 * Redde: numerus
 */
i32
genitor_tabella_visi (
    constans GenitorTabella* t,
                        s32* ordines);

/* linea tituli coetus ("< 2/5 colour >"); FALSUM si coetus nulli */
b32
genitor_tabella_lineam_coetus (
    constans GenitorTabella* t,
                  character* linea);

/* linea derivati dati (descriptio et valor aut nomen); FALSUM si
 * index extra fines */
b32
genitor_tabella_lineam_derivati (
    constans GenitorTabella* t,
                        i32  index,
                  character* linea);

/* aperire aut claudere. Redde: status novus */
b32
genitor_tabella_commutare (
    GenitorTabella* t);

/* ordinem electum movere (circumit). Clausa: nihil */
vacuum
genitor_tabella_movere (
    GenitorTabella* t,
               s32  gradus);

/*
 * genitor_tabella_mutare - valorem ordinis electi gradibus datis
 * mutare
 *
 * Redde: VERUM si petitio mutata est (versio crevit); in fine suo
 * parametrum non mutatur. Clausa: FALSUM
 */
b32
genitor_tabella_mutare (
    GenitorTabella* t,
               s32  gradus);

/*
 * genitor_tabella_dispersionem_mutare - dispersionem ordinis electi
 * gradibus mutare: passus parametri, inter 0 et dimidium spatii
 * (maximum - minimum)
 *
 * Redde: ut genitor_tabella_mutare; ordo seminis aut temporis: FALSUM
 */
b32
genitor_tabella_dispersionem_mutare (
    GenitorTabella* t,
               s32  gradus);

/* ordinem electum ad valorem initialem (semen 0, aestas) et
 * dispersionem nullam. Redde: ut genitor_tabella_mutare */
b32
genitor_tabella_restituere (
    GenitorTabella* t);

/*
 * genitor_tabella_statum_ponere - valores, semen et dispersiones
 * datas sumere (configuratio electa): valores intra fines coguntur,
 * dispersiones ad dimidium spatii; TEMPUS ANNI tabellae manet
 *
 * @dispersiones NIHIL: nullae. Redde: VERUM (versio crescit); FALSUM
 * si genitor deest aut petitio NIHIL. Aperta aut clausa manet
 */
b32
genitor_tabella_statum_ponere (
             GenitorTabella* t,
    constans GenitorPetitio* petitio,
               constans f32* dispersiones);

/* semen novum (ex priore derivatum, determinatum). Redde: ut
 * genitor_tabella_mutare */
b32
genitor_tabella_semen_novare (
    GenitorTabella* t);

/* tempus anni gradibus movere (circumit), quisquis ordo electus est.
 * Redde: ut genitor_tabella_mutare */
b32
genitor_tabella_tempus_movere (
    GenitorTabella* t,
               s32  gradus);

/*
 * genitor_tabella_lineam - textus ordinis: descriptio ad sinistram,
 * deinde valor (parametrum enumeratum: nomen optionis, quod sine
 * dispersione et columnas eius tenet), deinde dispersio ("+-0.50";
 * nulla: spatia),
 * GENITOR_TABELLA_COLUMNAE characteres
 *
 * @linea: non minus quam GENITOR_TABELLA_LINEA_MAXIMA
 *
 * Redde: FALSUM (linea vacua) si ordo extra fines aut argumenta NIHIL
 */
b32
genitor_tabella_lineam (
    constans GenitorTabella* t,
                        s32  ordo,
                  character* linea);

/* scala tabellae pro pictura altitudinis datae: quam maxima integra
 * (I .. IV) ut tabella tota cum margine dato intret */
i32
genitor_tabella_scala (
    constans GenitorTabella* t,
                        s32  altitudo_picturae,
                        s32  margo);

/* mensura tabellae pictae in pixelis, scala data (minus I: I) */
vacuum
genitor_tabella_mensura (
    constans GenitorTabella* t,
                        i32  scala,
                        s32* latitudo,
                        s32* altitudo);

/* tabellam apertam in angulo (x, y) scala data pingere (coetus
 * mandatorum scalatus); clausa: nihil */
vacuum
genitor_tabella_pingere (
    constans GenitorTabella* t,
                    Mandata* md,
                        s32  x,
                        s32  y,
                        i32  scala);

/*
 * genitor_tabella_scribere - status ut textus: lineae 'genitor T',
 * 'semen N', 'tempus T', 'par TITULUS VALOR DISPERSIO' cuique
 * parametro, 'derivatum TITULUS VALOR' cuique derivato familiae,
 * et linea 'mandatum ...' quae bin/genitor rem eandem
 * pingere iubet
 *
 * Redde: characteres scripti (sine NUL); 0 si capacitas non sufficit
 * aut argumenta NIHIL
 */
i32
genitor_tabella_scribere (
    constans GenitorTabella* t,
                  character* textus,
                        i32  capacitas);

/*
 * genitor_tabella_legere - statum ex textu genitor_tabella_scribere
 * resumere: lineae 'semen', 'tempus', 'par' leguntur (valores intra
 * fines coguntur; parametra ignota et lineae aliae neglegenda);
 * linea 'genitor' alius tituli: nihil legitur
 *
 * Redde: VERUM si status lectus (versio crescit); tabella aperta aut
 * clausa manet
 */
b32
genitor_tabella_legere (
        GenitorTabella* t,
    constans character* textus);

#endif /* GENITOR_TABELLA_H */
