/* bibliothecae_domus.c - scriptum paris (officina M6 2b.1): scriptum
 * quod BIBLIOTHECAS DOMUS vocat (piscina, chorda), nullam
 * functionem systematis praeter printf. Effusio nativa et
 * interpretata OCTETIM eadem esse debet in omni hospite. */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"

#include <stdio.h>

integer
principale (vacuum)
{
    Piscina* piscina;
     chorda  salve;
     chorda  mundus;
     chorda  iuncta;
     chorda  pars;
     chorda  magna;
        s32  index;
        i32  k;

    piscina = piscina_generare_dynamicum("bibliothecae_domus",
        (memoriae_index)IV * MXXIV);
    si (piscina == NIHIL)
    {
        printf("piscina deest\n");
        redde I;
    }
    salve   = chorda_ex_literis("salve, ", piscina);
    mundus  = chorda_ex_literis("bibliotheca domus", piscina);
    iuncta  = chorda_concatenare(salve, mundus, piscina);
    printf("iuncta: %.*s (%u)\n", (int)iuncta.mensura,
        (constans character*)iuncta.datum, (unsigned)iuncta.mensura);
    index = chorda_invenire_index(iuncta, mundus);
    printf("index: %d\n", (int)index);
    pars = chorda_sectio(iuncta, VII, XVIII);
    printf("pars: %.*s\n", (int)pars.mensura,
        (constans character*)pars.datum);
    magna = chorda_maiuscula(pars, piscina);
    printf("magna: %.*s\n", (int)magna.mensura,
        (constans character*)magna.datum);
    printf("incipit: %d  terminatur: %d\n",
        (int)chorda_incipit(iuncta, salve),
        (int)chorda_terminatur(iuncta, mundus));
    /* piscina crescit: allocationes ultra alveum primum */
    per (k = ZEPHYRUM; k < LXIV; k++)
    {
        iuncta = chorda_concatenare(iuncta, salve, piscina);
    }
    printf("longa: %u  alvei plures: %d\n", (unsigned)iuncta.mensura,
        (int)(piscina_numerus_alveorum(piscina) > I));
    piscina_destruere(piscina);
    redde ZEPHYRUM;
}
