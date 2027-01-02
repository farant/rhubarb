/* ambulator_antra.h - ORA ANTRORUM IN MUNDO: portae in rupibus ut opera
 * tesserarum picta et solida, et os quod personam intrantem accipit
 *
 * antra.h dicit ubi ora sint, antrum_statua.h qua forma; hic utrumque
 * in statuas locatas coniungitur, quas ambulator_castella cum operibus
 * suis tesseris tradit (ambulator_castella_aliena_ponere).
 *
 * USUS:
 *   ambulator_antra_incipere(&a, piscina, semen);
 *   ambulator_antra_omnia(&a, &regio, x, z);   ante tesseras primas
 *   quoque quadro: si (ambulator_antra_curare(&a, &regio, x, z))
 *       opera denuo danda;
 *   os = ambulator_antra_propinquum(&a, x, y, z);
 */
#ifndef AMBULATOR_ANTRA_H
#define AMBULATOR_ANTRA_H

/* <aedilis corpus="lib/ambulator_antra.c"/> */

#include "latina.h"
#include "antrum.h"
#include "castella_loca.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "quaestio_operis.h"
#include "terrenum.h"

#define AMBULATOR_ANTRA_FORMAE  III

nomen structura {
                    b32 valet;
                  Antra antra;
    /* castella ex semine: loca ab itinere non pendent (aut NIHIL:
     * regio data ipsa) */
           CastellaLoca* sedes;
    /* formae portae, semel structae */
       constans Statua* formae[AMBULATOR_ANTRA_FORMAE];
       constans Statua* solida[AMBULATOR_ANTRA_FORMAE];
    StereometriaMatrix* matrices[AMBULATOR_ANTRA_FORMAE];
         StatuaSphaera* sphaerae[AMBULATOR_ANTRA_FORMAE];
    /* ora quae nunc patent */
           StatuaLocata  picturae[ANTRA_VICINA];
        constans Statua* gressus[ANTRA_VICINA];
                    i32  numerus;
    /* cella quae nunc per quadra examinatur */
                    b32 quaeritur;
         AntrumQuaestio quaestio;
         QuaestioOperis opus;
} AmbulatorAntra;

/* FALSUM: memoria deest, ora nulla */
b32
ambulator_antra_incipere (
    AmbulatorAntra* a,
           Piscina* piscina,
               i64  semen);

/* cellas omnes circa (x, z) statim examinare */
vacuum
ambulator_antra_omnia (
            AmbulatorAntra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* cellam unam. VERUM: ora mutata sunt, opera denuo danda */
b32
ambulator_antra_curare (
            AmbulatorAntra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* viae orum quae nunc patent (terrenum_tesserae_aperturas_mutare).
 * Redde: numerus scriptarum */
i32
ambulator_antra_aperturae (
    constans AmbulatorAntra* a,
           TerrenumApertura* aperturae,
                        i32  capacitas);

/* os cuius limini persona adstat, aut NIHIL */
constans Antrum*
ambulator_antra_propinquum (
    constans AmbulatorAntra* a,
                        f32  x,
                        f32  y,
                        f32  z);

/* os per cuius portam persona iam transit (inter postes, ad tenebras),
 * aut NIHIL */
constans Antrum*
ambulator_antra_transitum (
    constans AmbulatorAntra* a,
                        f32  x,
                        f32  y,
                        f32  z);

#endif /* AMBULATOR_ANTRA_H */
