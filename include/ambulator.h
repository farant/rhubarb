/*
 * ambulator.h - mundus ($world) ut programma proprium: latus mundi
 * schirmum totum tenet, moderamen aut claves personam ducunt
 * (project-specs/fenestra-windows-spec.md V.5; issues/00634 res VII)
 *
 * Latus idem quod in vico (mundus_latus.h), in radice repositorii
 * proprii. Hic nexus solus: moderamen -> intentum et claves lateris.
 * Sine fenestra et sine horologio (porta horologium dat);
 * tools/ambulator.c fenestram, fontem et ansam addit.
 *
 * IN MUNDO: baculus sinister aut crux (aut W A S D) ambulat; A (aut E)
 * per ostium propinquum intrat; umeri (aut [ ]) personam mutant; Y
 * (aut g) humum; X (aut v) visum inter fixum et oculum liberum
 * commutat, quem baculus dexter (aut sagittae) vertit. IN SCAENA: baculus aut crux rem eligit (sursum et
 * sinistrorsum priorem, deorsum et dextrorsum proximam), A (aut Enter)
 * tangit. Scaenam quae ostendi non potest A relinquit.
 * Menu moderaminis et Esc: 'exeundum'.
 *
 * Signum ad ostium manum ultimam sequitur: "[A]" aut "[E]".
 *
 * VOLUMEN solum legitur: persona electa et humus in repositorio
 * memoriae manent, cum programmate pereunt. Manifestum
 * apps/mundus/organum.stml ex directorio currenti legitur.
 */

#ifndef AMBULATOR_H
#define AMBULATOR_H

/* <aedilis corpus="lib/ambulator.c"/> */

#include "latina.h"
#include "piscina.h"
#include "internamentum.h"
#include "insula.h"
#include "volumen.h"
#include "eventus.h"
#include "dispensator.h"
#include "moderamen.h"
#include "moderamen_lusor.h"
#include "mundus_latus.h"

/* Campi legendi solum */
nomen structura {
     InsulaRepositorium* repo;
    MundusLatusMontatio  latus;
            Dispensator* d;
                    b32  exeundum;       /* Menu aut Esc */
                    b32  per_moderamen;  /* manus ultima */
    /* interna */
         ModeramenLusor lusor;
                    s32 eligendum;      /* baculi gradus tentus:
                                          * -1, 0, 1 */
                    b32 mutatum;        /* eventus moderaminis post
                                          * pulsum ultimum */
} Ambulator;

/*
 * ambulator_aedificare - latus et dispensatorem parare
 *
 * @volumen: apertum; vocans id claudit POST ambulator_dimittere
 *
 * Redde: FALSUM si manifestum deest aut memoria deficit
 */
b32
ambulator_aedificare (
                    Ambulator* a,
                      Piscina* piscina,
          InternamentumChorda* intern,
                      Volumen* volumen,
    constans MundusLatusPorta* porta,
                          i32  latitudo,
                          i32  altitudo);

vacuum
ambulator_dimittere (
    Ambulator* a);

/* Notitia QUAEQUE anuli, cruda */
vacuum
ambulator_notitiam_accipere (
                    Ambulator* a,
    constans ModeramenNotitia* notitia);

/* Eventus fenestrae ANTE dispensatorem. Redde: VERUM si hic consumptus
 * est; FALSUM: vocans eum dispensatori tradit */
b32
ambulator_eventum_accipere (
           Ambulator* a,
    constans Eventus* eventus);

/* Pulsus proximus quadrum denuo pingit (vocans aliquid super
 * picturam mutavit: tabella) */
vacuum
ambulator_pingendum_ponere (
    Ambulator* a);

/* Pulsus quadri (LudusPulsator; ctx = Ambulator): intentum lateri dat
 * et mundum promovet. VERUM = pingendum */
b32
ambulator_pulsare (
    vacuum* ctx);

#endif /* AMBULATOR_H */
