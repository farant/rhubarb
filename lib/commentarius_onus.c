/* commentarius_onus.c - vide commentarius_onus.h */

#include "commentarius_onus.h"
#include "fenestra_tempus.h"
#include "onus_machinae.h"

#define PETITIONES_PER_SECUNDAM  IV
#define PISCINA_OPERIS           CCLVI

interior vacuum*
_onus_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    OnusMachinae* onus;

    (vacuum)ingressus;
    (vacuum)contextus;
    onus = (OnusMachinae*)piscina_allocare_ordinatum(piscina,
        magnitudo(OnusMachinae), VIII);
    redde onus && onus_machinae_legere(onus) ? onus : NIHIL;
}

vacuum
commentarius_onus_curare (
    CommentariusOnus* onus,
        Commentarius* commentarius,
            Opifices* opifices)
{
     vacuum* exitus;
    Piscina* piscina;
        i64  nunc;

    si (!onus || !commentarius || !opifices)
    {
        redde;
    }
    si (!onus->nominatum)
    {
        opifices_opus_nominare(opifices, _onus_opus, "onus legere");
        onus->nominatum = VERUM;
    }
    si (onus->tessera)
    {
        si (!opifices_metere(opifices, onus->tessera, &exitus,
            &piscina))
        {
            redde;
        }
        onus->tessera = ZEPHYRUM;
        commentarius_onus_dare(commentarius,
            (constans OnusMachinae*)exitus);
        si (piscina)
        {
            piscina_destruere(piscina);
        }
    }
    nunc = fenestra_tempus_obtinere_pulsus();
    si (   onus->pulsus == ZEPHYRUM
        || (f64)(nunc - onus->pulsus) * PETITIONES_PER_SECUNDAM
           >= fenestra_tempus_obtinere_frequentiam())
    {
        onus->pulsus   = nunc;
        onus->tessera  = opifices_mittere(opifices, _onus_opus, NIHIL,
            ZEPHYRUM, PISCINA_OPERIS);
    }
}
