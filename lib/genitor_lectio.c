/* genitor_lectio.c - vide genitor_lectio.h */
#include "genitor_lectio.h"
#include "xar.h"

hic_manens constans character* constans LICITA_PARAMETRI[] = {
    "titulus", "valor", "dispersio", NIHIL
};

b32
genitor_lectio_parametra (
             character* causa,
    constans StmlNodus* nodus,
      constans Genitor* g,
        GenitorPetitio* petitio,
                   f32* dispersiones,
                   b32* fixa,
                   b32  dispersio_licet)
{
    i32 liberi = nodus->liberi ? xar_numerus(nodus->liberi) : ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < liberi; k++)
    {
                             StmlNodus** locus;
                    constans StmlNodus*  liber;
            constans GenitorParametrum*  par;
                             character   titulus[LXIV];
                                   s32   q;
                                   f32   valor;
                                   f32   dispersio;

        locus = (StmlNodus**)xar_obtinere(nodus->liberi, k);
        liber = locus ? *locus : NIHIL;
        si (!liber || liber->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (!stml_stricte_elementum_est(liber, "par"))
        {
            redde stml_stricte_recusare(causa, liber,
                "is not allowed here (only <par>)", NIHIL);
        }
        si (!stml_stricte_attributa_licita(causa, liber,
            LICITA_PARAMETRI))
        {
            redde FALSUM;
        }
        si (!stml_stricte_textus(liber, "titulus", titulus, LXIV))
        {
            redde stml_stricte_recusare(causa, liber,
                "needs the attribute", "titulus");
        }
        q = genitor_parametrum_invenire(g, titulus);
        si (q < ZEPHYRUM)
        {
            redde stml_stricte_recusare(causa, liber,
                "names an unknown parameter", titulus);
        }
        par = genitor_parametrum(g, (i32)q);
        si (   !stml_stricte_numerus(causa, liber, "valor",
                petitio->valores[q], par->minimum, par->maximum,
                &valor)
            || !stml_stricte_numerus(causa, liber, "dispersio", 0.0f,
                0.0f, (par->maximum - par->minimum) * 0.5f,
                &dispersio))
        {
            redde FALSUM;
        }
        si (dispersio > 0.0f && !dispersio_licet)
        {
            redde stml_stricte_recusare(causa, liber,
                "has a spread, which only a <sparsio> can use", NIHIL);
        }
        petitio->valores[q]  = valor;
        dispersiones[q]      = dispersio;
        si (fixa)
        {
            fixa[q] = VERUM;
        }
    }
    redde VERUM;
}
