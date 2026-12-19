/*
 * moderamen_fons_xinput.h - pars pura fontis Windows (XInput)
 *
 * XInput interrogatur, non nuntiat: quoque quadro fons de quoque
 * loco (0 .. III) quaerit et cum eo quod proxime vidit confert.
 * Quod sine capitibus systematis probari potest hic est - numeri
 * XInput in lectionem nostram, et quid in loco mutatum sit;
 * lib/moderamen_fons_windows.c testa tenuis circa XInputGetState
 * est. In omni suggestu aedificatur et probatur.
 *
 * LECTIO: bullae XInput (wButtons) in positiones nostras; axes
 * iidem (sursum et dextrorsum positiva in utroque), -32768 in
 * -32767 coactum; bullae trahentium ex valore ad
 * MODERAMEN_LIMEN_TRAHENTIS, ut in macOS. Bit 0x0400 (bulla
 * media, quam XInput vocatione nota non dat) in DOMUS vertitur
 * si umquam adest.
 *
 * IDENTITAS: familia xbox, titulus "XInput", signum stabile
 * nullum - XInput nec nomen nec numerum dat. Manubrium capti est
 * numerus loci.
 */

#ifndef MODERAMEN_FONS_XINPUT_H
#define MODERAMEN_FONS_XINPUT_H

/* <aedilis corpus="lib/moderamen_fons_xinput.c"/> */

#include "latina.h"
#include "moderamen.h"
#include "moderamen_introitus.h"

#define MODERAMEN_XINPUT_LOCI  IV

/* numeri crudi unius loci, ut XInput eos dat */
nomen structura {
    i32 bullae;            /* wButtons */
     i8 trahens_sinister;  /* 0 .. 255 */
     i8 trahens_dexter;
    s16 sinister_x;        /* -32768 .. 32767, sursum positivum */
    s16 sinister_y;
    s16 dexter_x;
    s16 dexter_y;
} ModeramenXinputStatus;

/* quid de quoque loco proxime nuntiatum est; memset 0 = initium */
nomen structura {
                b32 conexum[MODERAMEN_XINPUT_LOCI];
    ModeramenLectio lectio[MODERAMEN_XINPUT_LOCI];
} ModeramenXinputMemoria;

/*
 * moderamen_xinput_lectio - numeros XInput in lectionem vertere
 *
 * Redde: lectio; tota nulla si status NIHIL
 */
ModeramenLectio
moderamen_xinput_lectio (
    constans ModeramenXinputStatus* status);

/*
 * moderamen_xinput_differre - quid in loco ab interrogatione
 * priore mutatum sit
 *
 * @memoria:   status prior omnium locorum; hic renovatur
 * @locus:     0 .. MODERAMEN_XINPUT_LOCI - I
 * @conexum:   XInput locum occupatum dicit
 * @status:    numeri loci (legitur solum si conexum)
 * @tempus_ms: tempus interrogationis, in captum scribitur
 * @captum:    exitus, si VERUM redditur
 *
 * Nunc primum conexum: CONEXA cum lectione et identitate. Non iam
 * conexum: SEIUNCTA. Lectio alia quam prior: MUTATA. Eadem:
 * nihil.
 *
 * Redde: VERUM si captum ducendum est; FALSUM si nihil mutatum,
 * aut memoria aut captum NIHIL, locus extra, aut conexum cum
 * statu NIHIL (memoria tunc intacta)
 */
b32
moderamen_xinput_differre (
            ModeramenXinputMemoria* memoria,
                               i32  locus,
                               b32  conexum,
    constans ModeramenXinputStatus* status,
                               s64  tempus_ms,
                   ModeramenCaptum* captum);

#endif /* MODERAMEN_FONS_XINPUT_H */
