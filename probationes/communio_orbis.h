/* communio_orbis.h - orbis probationis communionis: servus in processu
 * (Franciscus "Mac", Amanda "iPhone" in spatio "familia"), veredarius
 * domesticus sub veredario pulsus et veredario notante. Usus:
 * probatio_pictor_communio, probatio_communio_applicatio.
 * Omnia ex piscina orbis (orbem_parare) allocantur. */
#ifndef COMMUNIO_ORBIS_H
#define COMMUNIO_ORBIS_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "volumen.h"
#include "cives.h"
#include "moneta.h"
#include "reactor.h"
#include "hospitium.h"
#include "communio_servus.h"
#include "communio_cliens.h"
#include "veredarius.h"
#include "veredarius_domesticus.h"
#include "veredarius_pulsus.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

/* veredarius notans: petitiones numerat, ceterum domesticus */
nomen structura {
    Veredarius  v;
    Veredarius* fundus;
           i32  petitiones;
           i32  abrumptiones;
    /* tergum (recensio): GET /communio/acta proxima n deficiunt */
           i32 deficiant;
} VeredariusNotans;

interior b32
_notans_petere (
                        vacuum* sui,
    constans VeredariusPetitio* p,
                       Piscina* pi,
               VeredariusFinis  finis,
                        vacuum* ctx,
                           i32* signum)
{
    VeredariusNotans* n = (VeredariusNotans*)sui;

    n->petitiones++;
    si (   n->deficiant > ZEPHYRUM && p->methodus == VEREDARIUS_GET
        && strstr(p->url, "/communio/acta"))
    {
        n->deficiant--;
        redde FALSUM;
    }
    redde n->fundus->petere(n->fundus->sui, p, pi, finis, ctx, signum);
}

interior vacuum
_notans_abrumpere (
    vacuum* sui,
       i32  signum)
{
    VeredariusNotans* n = (VeredariusNotans*)sui;

    n->abrumptiones++;
    n->fundus->abrumpere(n->fundus->sui, signum);
}

/* servus in processu: Franciscus "Mac", Amanda "iPhone" */
nomen structura {
             Piscina* piscina;
             Volumen* vs;
               Cives* cives;
      CommunioServus* servus;
             Reactor* reactor;
          Veredarius* domesticus;
    VeredariusNotans  notans;
    VeredariusPulsus  pulsus;     /* pulsus-plan T9 */
           Hospitium* hospitium;
                 i32  portus;
           character  basis[LXIV];
           character  via_a[CXXVIII];
           character  via_b[CXXVIII];
           character  id_a[MONETA_ULID_MENSURA];
    /* praefixum filorum temporariorum; cives (apparatus additi) */
           character praefixum[LXIV];
              chorda civis_a;
              chorda civis_b;
} Orbis;

interior chorda
orbis_lit (
          constans Orbis* o,
      constans character* s)
{
    redde chorda_ex_literis(s, o->piscina);
}

interior b32
hospitium_aperire (
    Orbis* o)
{
    HospitiumConfiguratio cfg;

    memset(&cfg, ZEPHYRUM, magnitudo(cfg));
    cfg.reactor   = o->reactor;
    cfg.portus    = o->portus;
    o->hospitium  = hospitium_creare(o->piscina, &cfg);
    si (   !o->hospitium || !communio_servum_montare(o->servus,
            o->hospitium))
    {
        redde FALSUM;
    }
    o->portus = (i32)hospitium_portus(o->hospitium);
    sprintf(o->basis, "http://127.0.0.1:%d", (integer)o->portus);
    redde VERUM;
}

/* tesseram in filo cudere, digestum apud servum inscribere */
interior b32
apparatum_dare (
                 Orbis* o,
                chorda  civis,
    constans character* titulus,
             character* via,
             character* id)
{
    character moneta[MONETA_ULID_MENSURA];
    character digestum[LXV];

    moneta_ulid(moneta);
    sprintf(via, "/tmp/%s_%s", o->praefixum, moneta);
    redde communio_membrum_addere(o->servus, orbis_lit(o, "familia"),
        civis)
        && communio_tesseram_scribere(via, digestum)
        && communio_apparatum_addere(o->servus, civis, orbis_lit(o,
        "familia"),
               orbis_lit(o, titulus), orbis_lit(o, digestum), id);
}

interior b32
orbem_parare (
                 Orbis* o,
               Piscina* piscina,
    constans character* praefixum)
{
       chorda primus;
       chorda amanda;
    character id_b[MONETA_ULID_MENSURA];
    character titulus_s[LXXX];

    memset(o, ZEPHYRUM, magnitudo(*o));
    si (   !piscina || !praefixum
        || strlen(praefixum) >= magnitudo(o->praefixum))
    {
        redde FALSUM;
    }
    o->piscina = piscina;
    strcpy(o->praefixum, praefixum);
    sprintf(titulus_s, "%s_s", praefixum);
    o->vs     = volumen_temporarium(piscina, titulus_s);
    o->cives  = o->vs ? cives_aperire(o->vs, NIHIL, piscina) : NIHIL;
    si (!o->cives || !volumen_transactionem_incipere(o->vs))
    {
        redde FALSUM;
    }
    (vacuum)cives_creare(o->cives, orbis_lit(o, "franciscus"),
        orbis_lit(o, "Franciscus"),
        &primus, piscina);
    (vacuum)cives_creare(o->cives, orbis_lit(o, "amanda"), orbis_lit(o,
        "Amanda"),
        &amanda,
        piscina);
    (vacuum)volumen_transactionem_committere(o->vs);
    o->civis_a = primus;
    o->civis_b = amanda;
    o->servus = communio_servum_creare(piscina, o->vs, o->cives,
        NIHIL);
    o->reactor = reactor_creare(piscina);
    o->domesticus = o->reactor ? veredarium_domesticum_creare(piscina,
        o->reactor) : NIHIL;
    veredarium_pulsus_parare(&o->pulsus, o->domesticus, o->reactor);
    o->notans.v.petere     = _notans_petere;
    o->notans.v.abrumpere  = _notans_abrumpere;
    o->notans.v.sui        = &o->notans;
    o->notans.fundus       = &o->pulsus.v;
    redde o->servus && o->domesticus && hospitium_aperire(o)
        && apparatum_dare(o, primus, "Mac", o->via_a, o->id_a)
        && apparatum_dare(o, amanda, "iPhone", o->via_b, id_b);
}

interior vacuum
orbem_purgare (
    Orbis* o)
{
    (vacuum)filum_delere(o->via_a);
    (vacuum)filum_delere(o->via_b);
    communio_servum_destruere(o->servus);
    si (o->hospitium)
    {
        hospitium_destruere(o->hospitium);
    }
    reactor_destruere(o->reactor);
    volumen_claudere(o->vs);
}

interior vacuum
agere (
    Orbis* o,
      i32  ms)
{
    i32 gyri;

    per (gyri = ZEPHYRUM; gyri < ms / X; gyri++)
    {
        (vacuum)reactor_poll(o->reactor, X);
    }
}

#endif /* COMMUNIO_ORBIS_H */
