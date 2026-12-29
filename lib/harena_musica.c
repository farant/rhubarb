/* harena_musica.c - vide harena_musica.h */

#include "harena_musica.h"
#include "gigantes.h"
#include "harena_hypogeum.h"

/* ordine thematum: harena_hypogeum_pallium % THEMATA */
hic_manens constans character* constans SOLORUM[] = {
    "cella", "cisterna", "caverna"
};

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
    redde !harena_descensus_extra_hypogeum(d)
        && d->hypogeum.gigas_victus ? HARENA_MUSICAE_TRANSITUS_VICTIS
        : HARENA_MUSICAE_TRANSITUS;
}
