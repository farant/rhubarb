/* harena_musica.c - vide harena_musica.h */

#include "harena_musica.h"
#include "gigantes.h"
#include "harena_circus.h"
#include "harena_hypogeum.h"
#include "harena_vorago.h"

/* ordine thematum: harena_hypogeum_pallium % THEMATA */
hic_manens constans character* constans SOLORUM[] = {
    "cella", "cisterna", "caverna"
};

/* certamen: a signo initii usque ad metam lusorum */
interior b32
_certatur (
    constans HarenaDescensus* d)
{
    redde d->circus->passus >= HARENA_CIRCI_PRAELUDIUM
        && d->circus->finis == ZEPHYRUM;
}

/* foramen adhuc edit */
interior b32
_voratur (
    constans HarenaDescensus* d)
{
    redde d->vorago->phasis < HARENA_VORAGO_FINIS;
}

interior constans character*
_custodis (
    b32 truces)
{
    redde truces ? "truces" : "gigas";
}

interior b32
_custos_vigilat (
    constans HarenaHypogeum* h)
{
    redde h->gigantes.numerus > ZEPHYRUM && !h->gigas_victus
        && !gigantes_dormiunt(&h->gigantes);
}

constans character*
harena_musica_carmen (
    constans HarenaDescensus* d)
{
    constans HarenaHypogeum* h = &d->hypogeum;

    si (d->in_carro)
    {
        redde "fodina";
    }
    si (d->in_bello)
    {
        redde "bellum";
    }
    si (d->in_turba)
    {
        redde d->turba->phasis == HARENA_TURBA_DURAT ? "bellum"
            : d->turba->phasis == HARENA_TURBA_GIGAS ? _custodis(FALSUM)
            : NIHIL;
    }
    si (d->in_furto)
    {
        redde d->furtum->phasis != FURTUM_PATET ? "vorago" : NIHIL;
    }
    si (d->in_saltu)
    {
        redde "saltus";
    }
    si (d->in_voragine)
    {
        redde _voratur(d) ? "vorago" : NIHIL;
    }
    si (d->in_circo)
    {
        redde _certatur(d) ? "circus" : NIHIL;
    }
    si (harena_descensus_extra_hypogeum(d))
    {
        redde NIHIL;
    }
    si (_custos_vigilat(h))
    {
        redde _custodis(h->truces
            && harena_hypogeum_trucum(h->solum.profunditas) > ZEPHYRUM);
    }
    redde SOLORUM[harena_hypogeum_pallium(h)
        % HARENA_HYPOGEUM_THEMATA];
}

constans character*
harena_musica_aulae (
    constans Gigantes* gigantes,
                  b32  truces)
{
    redde gigantes_victi(gigantes) ? NIHIL : _custodis(truces);
}

s64
harena_musica_transitus (
    constans HarenaDescensus* d)
{
    b32 peractum;

    peractum = d->in_voragine ? !_voratur(d)
        : d->in_circo ? d->circus->finis != ZEPHYRUM
        : d->in_turba ? d->turba->phasis == HARENA_TURBA_SCALA
        : d->in_furto ? d->furtum->phasis == FURTUM_PATET
        : !harena_descensus_extra_hypogeum(d)
            && d->hypogeum.gigas_victus;
    redde peractum ? HARENA_MUSICAE_TRANSITUS_VICTIS
        : HARENA_MUSICAE_TRANSITUS;
}
