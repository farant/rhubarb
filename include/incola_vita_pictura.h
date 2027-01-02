/* incola_vita_pictura.h - incolas vici in scaenam ponere: statua cuique
 * sua, positura ex vita (incola_vita.h)
 *
 * SUMPTUS: positura longinquorum rarius computatur; ultra finem visus
 * nihil additur.
 *
 * USUS:
 *   p = incola_vitae_picturam_creare(piscina, vita);
 *   quoque quadro, post incola_vitam_agere:
 *     incola_vitam_locare(p, index, oculi_x, oculi_z);
 */
#ifndef INCOLA_VITA_PICTURA_H
#define INCOLA_VITA_PICTURA_H

/* <aedilis corpus="lib/incola_vita_pictura.c"/> */

#include "latina.h"
#include "incola_faber.h"
#include "incola_instrumenta.h"
#include "incola_vita.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "stereometria.h"

#define INCOLA_VITAE_VISUS     95.0f    /* ultra: non pingitur */
#define INCOLA_VITAE_PROPE     28.0f    /* ultra: positura quarto quoque
                                         * quadro */
#define INCOLA_VITAE_AD_OCULUM  1.1f    /* propior oculo non pingitur:
                                        * oculus intra corpus esset */

/* quantum statua ex vita petit, semel transcriptum: operarius vitam
 * currentem non legit */
nomen structura {
    IncolaePraescriptum praescriptum;
                    b32 opera;
                    b32 faber;
} IncolaVitaeFigura;

nomen structura {
     constans IncolaVita* vita;
                  Statua* statuae[INCOLA_VITA_MAXIMI];
      StereometriaMatrix* matrices;    /* INCOLAE_ARTICULI cuique;
                                       * fabro, ultimo, HEROIS_ARTICULI */
       IncolaInstrumenta* instrumenta;
                     b32* paratae;     /* positura iam semel facta */
                     i32  quadrum;
                     i32  locatae;     /* quadro ultimo */
       IncolaVitaeFigura* figurae;     /* ex quibus statuae struuntur */
                     b32  structae;
             IncolaFaber  faber;       /* statua NIHIL: nullus */
} IncolaVitaPictura;

/* Statuae omnes hic struuntur. Redde: NIHIL si argumentum NIHIL aut
 * memoria deficit */
IncolaVitaPictura*
incola_vitae_picturam_creare (
                Piscina* piscina,
    constans IncolaVita* vita);

/* idem sine statuis: nemo pingitur donec incola_vitae_statuas_dare
 * vocatur. Qui longe abest memoriam statuarum non solvit */
IncolaVitaPictura*
incola_vitae_picturam_differre (
                Piscina* piscina,
    constans IncolaVita* vita);

/* statuae omnes, vita->incolarum: PURA, in opifices currit. NIHIL:
 * memoria deficit */
Statua**
incola_vitae_statuas_struere (
    constans IncolaVitaPictura* p,
                       Piscina* piscina);

vacuum
incola_vitae_statuas_dare (
    IncolaVitaPictura*  p,
               Statua** statuae);

/* matrices in pictura vivunt: donec pictum est, ne iterum voces */
vacuum
incola_vitam_locare (
    IncolaVitaPictura* p,
        StatuaLocatae* index,
                  f32  oculi_x,
                  f32  oculi_z);

#endif /* INCOLA_VITA_PICTURA_H */
