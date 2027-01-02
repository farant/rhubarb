/* harena_tactus_descensus.c - vide harena_tactus_descensus.h */

#include "harena_tactus_descensus.h"
#include "harena_bellum.h"
#include "harena_turba.h"
#include "harena_vorago.h"

HarenaTactusModus
harena_tactus_furti (
    constans HarenaFurtum* f,
           constans Pugna* p)
{
    si (f->tenet >= 0)
    {
        redde HARENA_TACTUS_ONUS;
    }
    /* cantans stat: bulla "Sing" sub digito manet */
    redde !f->cantat && harena_furti_machina_proxima(f, p) >= 0
        ? HARENA_TACTUS_MACHINA : HARENA_TACTUS_FURTUM;
}

HarenaTactusModus
harena_tactus_descensus (
    constans HarenaDescensus* d,
              constans Pugna* p)
{
    si (p->exitus == PUGNA_PERDITA)
    {
        redde HARENA_TACTUS_CASUS;
    }
    si (harena_descensus_scaena_agitur(d))
    {
        redde HARENA_TACTUS_SERMO;
    }
    si (d->in_circo)
    {
        redde HARENA_TACTUS_CIRCUS;
    }
    si (d->in_saltu)
    {
        redde HARENA_TACTUS_SALTUS;
    }
    si (d->in_carro)
    {
        redde HARENA_TACTUS_VIA;
    }
    si (d->in_voragine && d->vorago->phasis != HARENA_VORAGO_SCALAE)
    {
        redde HARENA_TACTUS_FORAMEN;
    }
    si (d->in_furto)
    {
        redde harena_tactus_furti(d->furtum, p);
    }
    si (d->in_turba && d->turba->eligit)
    {
        /* tabula nova ictus veteres abicit: pollices adhuc feriebant */
        redde harena_turba_tangenda(d->turba) ? HARENA_TACTUS_ELECTIO
            : HARENA_TACTUS_FORAMEN;
    }
    redde d->ad_exitum && !harena_descensus_extra_hypogeum(d)
        ? HARENA_TACTUS_EXITUS : HARENA_TACTUS_LUDUS;
}
