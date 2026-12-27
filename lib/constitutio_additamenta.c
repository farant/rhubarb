/* constitutio_additamenta.c - vide constitutio_additamenta.h */

#include "constitutio_additamenta.h"
#include "chorda.h"
#include "constitutio_lectio.h"
#include "filum.h"
#include <stdio.h>

vacuum
constitutio_vitium_addere (
                    Xar* vitia,
                Piscina* piscina,
     constans character* praefixum,
     constans character* causa)
{
    character textus[CONSTITUTIO_CAUSA_MENSURA * II];

    sprintf(textus, "%.200s: %.255s", praefixum, causa);
    *(chorda*)xar_addere(vitia) = chorda_ex_literis(textus, piscina);
}

/* additamenta lecta HOC CURSU activare. Postulatum post dependens
 * lectum esse potest: iteratur dum aliquid proficit */
interior b32
_additamenta_activare (
    Constitutio* tabula,
            Xar* instituta,
        Piscina* piscina,
            Xar* vitia)
{
    ConstitutioInstitutum* x;
         ConstitutioCausa  causa;
                      b32  profecit  = VERUM;
                      b32  bene      = FALSUM;
                      i32  i;

    dum (profecit && !bene)
    {
        profecit  = FALSUM;
        bene      = VERUM;
        per (i = ZEPHYRUM; i < xar_numerus(instituta); i++)
        {
            x = (ConstitutioInstitutum*)xar_obtinere(instituta, i);
            si (!x->est_additamentum)
            {
                perge;
            }
            si (constitutio_additamentum_hoc_cursu_ponere(tabula,
                    chorda_ut_cstr(x->titulus, piscina), VERUM,
                    &causa))
            {
                x->est_additamentum  = FALSUM;
                profecit             = VERUM;
                perge;
            }
            bene = FALSUM;
        }
    }
    per (i = ZEPHYRUM; !bene && i < xar_numerus(instituta); i++)
    {
        x = (ConstitutioInstitutum*)xar_obtinere(instituta, i);
        si (   x->est_additamentum
            && !constitutio_additamentum_hoc_cursu_ponere(tabula,
                chorda_ut_cstr(x->titulus, piscina), VERUM, &causa))
        {
            constitutio_vitium_addere(vitia, piscina, x->via,
                causa.textus);
        }
    }
    redde bene;
}

b32
constitutio_additamenta_onerare (
                         Constitutio* tabula,
       constans character* constans* viae,
                                 i32  viarum,
                             Piscina* piscina,
                                 Xar* vitia)
{
    ConstitutioPlagula* plagulae;
                   Xar* vitia_lectionis;
                   Xar* instituta;
                   b32  bene = VERUM;
                   i32  i;

    si (viarum == ZEPHYRUM)
    {
        redde VERUM;
    }
    plagulae = (ConstitutioPlagula*)piscina_allocare(piscina,
        (memoriae_index)viarum * magnitudo(*plagulae));
    per (i = ZEPHYRUM; i < viarum; i++)
    {
        plagulae[i].via     = viae[i];
        plagulae[i].textus  = filum_legere_totum(viae[i],
            piscina);
        si (plagulae[i].textus.mensura == ZEPHYRUM)
        {
            constitutio_vitium_addere(vitia, piscina, viae[i],
                "plagula legi non potest aut vacua est");
            bene = FALSUM;
        }
    }
    si (!bene)
    {
        redde FALSUM;
    }
    bene = constitutio_plagulas_instituere(tabula, plagulae,
        viarum, piscina, &vitia_lectionis, &instituta);
    per (i = ZEPHYRUM; i < xar_numerus(vitia_lectionis); i++)
    {
        *(chorda*)xar_addere(vitia) =
            *(chorda*)xar_obtinere(vitia_lectionis, i);
    }
    redde bene
        && _additamenta_activare(tabula, instituta, piscina, vitia);
}
