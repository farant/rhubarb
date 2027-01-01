/* quaestio_operis.c - vide quaestio_operis.h */

#include "quaestio_operis.h"
#include <string.h>

#define PISCINA_QUAESTIONIS  4096

nomen structura {
    QuaestioFunctio functio;
     memoriae_index octeti;
                f64 status[QUAESTIONIS_OCTETI / VIII];
      TerrenumRegio regio;
} Ingressus;

interior vacuum*
_quaerere (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Ingressus* i = (constans Ingressus*)ingressus;
                vacuum* status;

    (vacuum)contextus;
    status = piscina_conari_allocare(piscina, i->octeti);
    si (!status)
    {
        redde NIHIL;
    }
    memcpy(status, i->status, i->octeti);
    i->functio(status, &i->regio);
    redde status;
}

/* opus finitum metere. VERUM: responsum huius status est */
interior b32
_metere (
    QuaestioOperis* q,
            vacuum* status,
    memoriae_index  octeti)
{
     vacuum* exitus   = NIHIL;
    Piscina* piscina  = NIHIL;
        b32  idem;

    si (!opifices_metere(q->opifices, q->tessera, &exitus, &piscina))
    {
        redde FALSUM;
    }
    castella_loca_dimittere(q->loca);
    q->tessera  = ZEPHYRUM;
    q->loca     = NIHIL;
    idem = exitus && octeti == q->octeti
        && memcmp(q->missus, status, octeti) == ZEPHYRUM;
    si (idem)
    {
        memcpy(status, exitus, octeti);
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    redde idem;
}

b32
quaestio_operis_gradui (
            QuaestioOperis* q,
                  Opifices* opifices,
              CastellaLoca* loca,
           QuaestioFunctio  functio,
                    vacuum* status,
            memoriae_index  octeti,
    constans TerrenumRegio* regio)
{
    Ingressus ingressus;

    si (q->tessera)
    {
        OpificisStatus s = opifices_status(q->opifices, q->tessera);

        si (s == OPIFICIS_EXSPECTAT || s == OPIFICIS_LABORAT)
        {
            redde FALSUM;
        }
        si (_metere(q, status, octeti))
        {
            redde VERUM;
        }
    }
    si (!opifices || octeti > QUAESTIONIS_OCTETI)
    {
        functio(status, regio);
        redde VERUM;
    }
    memset(&ingressus, ZEPHYRUM, magnitudo(ingressus));
    ingressus.functio  = functio;
    ingressus.octeti   = octeti;
    ingressus.regio    = *regio;
    memcpy(ingressus.status, status, octeti);
    q->tessera = opifices_mittere(opifices, _quaerere, &ingressus,
        magnitudo(ingressus), PISCINA_QUAESTIONIS);
    si (!q->tessera)
    {
        redde FALSUM;            /* ordo plenus: quadro proximo */
    }
    q->opifices  = opifices;
    q->loca      = loca;
    q->octeti    = octeti;
    memcpy(q->missus, status, octeti);
    castella_loca_tenere(loca);
    redde FALSUM;
}

b32
quaestio_operis_currit (
    constans QuaestioOperis* q)
{
    redde q->tessera != ZEPHYRUM;
}
