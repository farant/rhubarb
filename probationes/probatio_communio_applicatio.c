/* probatio_communio_applicatio.c - latus applicationis communionis
 * (communio-applicatio-plan T1): CommunioApplicatio super clientem
 * communionis cum applicatione FICTA (acta "x/actum" cum {"id":..}) -
 * acta advecta mutationem nuntiant, index apparatuum servatur
 * (attributiones "Amanda · iPhone"), sine tessera nulla petitio,
 * apparatus revocatus semel 401 accipit et desinit (tessera deleta),
 * inscriptio, apparatus novus dum index in itinere. Servus in
 * processu (communio_orbis.h). */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "volumen.h"
#include "thema.h"
#include "reactor.h"
#include "hospitium.h"
#include "communio_servus.h"
#include "communio_cliens.h"
#include "communio.h"
#include "communio_applicatio.h"
#include "communio_orbis.h"
#include "filum.h"
#include "json.h"
#include "pulsus_forma.h"
#include "testa_cursus.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define PRAEFIXUM "probatio_communio_applicatio"

hic_manens Piscina* piscina;
/* testa ficta: vocationes pulsum_petere, tactus captus (tangere) */
hic_manens i32               pulsus_petitiones;
hic_manens TestaPulsusTactus tactus_captus;
hic_manens vacuum*           tactus_ctx;
/* excitatio quam bibliotheca testae dedit */
hic_manens TestaPulsusExcitatio excitatio_capta;
hic_manens vacuum*              excitatio_ctx;

interior vacuum
_parare (
    CredoContextus* c)
{
    piscina            = c->piscina;
    pulsus_petitiones  = ZEPHYRUM;
    tactus_captus      = NIHIL;
    tactus_ctx         = NIHIL;
    excitatio_capta    = NIHIL;
    excitatio_ctx      = NIHIL;
    thema_initiare();
}

interior vacuum
_purgare (
    CredoContextus* c)
{
    (vacuum)c;
    piscina = NIHIL;
}

interior chorda
lit (
    constans character* s)
{
    redde chorda_ex_literis(s, piscina);
}

#define TACTUS_NOTATI XXXII

/* applicatio ficta: volumen suum, mutationes numeratae, vocationes
 * unci tactus notatae; claudenda = bibliotheca quam uncus claudit
 * (Review Focus 2) */
nomen structura {
                Volumen* v;
                    i32  mutationes;
                    i32  tactus;
    CommunioTactusModus  modi[TACTUS_NOTATI];
                    b32  sine_rebus[TACTUS_NOTATI];
                    i32  res_numerus[TACTUS_NOTATI];
                    b32  responsa[TACTUS_NOTATI];
     CommunioApplicatio* claudenda;
    /* mutata claudit cum acta huius replicae adsunt */
                 chorda claudere_post_replicam;
    /* tactus claudit in modo dato */
                    b32 claudere_in_tactu;
    CommunioTactusModus claudere_modus;
                    b32 clausit;
    /* recensio finalis: mutata incipere vocat cum acta huius replicae
     * creverunt (applicatio "fac ut communio currat") */
     CommunioApplicatio* incipienda;
                 chorda  incipere_post_replicam;
                    i32  acta_visa;
                    i32  incepit;
} Ficta;

interior i32
acta_replicae (
    Volumen* v,
     chorda  replica);

interior vacuum
_mutata (
    vacuum* ctx)
{
    Ficta* f = (Ficta*)ctx;

    f->mutationes++;
    si (   f->claudenda && !f->clausit
        && f->claudere_post_replicam.mensura > ZEPHYRUM
        && acta_replicae(f->v, f->claudere_post_replicam) > ZEPHYRUM)
    {
        f->clausit = VERUM;
        communio_applicationem_claudere(f->claudenda);
    }
    si (   f->incipienda
        && acta_replicae(f->v, f->incipere_post_replicam)
           > f->acta_visa)
    {
        f->acta_visa = acta_replicae(f->v, f->incipere_post_replicam);
        f->incepit++;
        communio_applicatio_incipere(f->incipienda);
    }
}

/* "id" acti x/actum; vacua si aliud */
interior chorda
actum_id (
    constans VolumenActum* a,
                  Piscina* p)
{
    JsonResultus r;
          chorda vacua;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    si (!chorda_aequalis_literis(a->genus, "x/actum"))
    {
        redde vacua;
    }
    r = json_legere(a->datum, p);
    redde r.successus ? json_capere_chorda(r.radix, "id", vacua)
                      : vacua;
}

/* uncus res_actorum: id cuiusque acti x/actum */
interior Xar*
_res_actorum (
                   vacuum* ctx,
    constans VolumenActum* acta,
                      i32  numerus,
                  Piscina* p)
{
       Xar* l;
    chorda  id;
       i32  i;

    (vacuum)ctx;
    l = xar_creare(p, (i32)magnitudo(chorda));
    per (i = ZEPHYRUM; l && i < numerus; i++)
    {
        id = actum_id(&acta[i], p);
        si (id.mensura > ZEPHYRUM)
        {
            *(chorda*)xar_addere(l) = id;
        }
    }
    redde l;
}

/* "<replica>:<id>" inter acta aliena voluminis? */
interior b32
res_nota (
    Volumen* v,
     chorda  res)
{
       Xar* acta;
    chorda  propria;
    chorda  id;
    chorda  plena;
       i32  i;

    propria  = volumen_replica(v);
    acta     = volumen_acta_legere(v, ZEPHYRUM, piscina);
    per (i = ZEPHYRUM; acta && i < xar_numerus(acta); i++)
    {
        VolumenActum* a = (VolumenActum*)xar_obtinere(acta, i);

        si (chorda_aequalis(a->identitas.replica, propria))
        {
            perge;
        }
        id = actum_id(a, piscina);
        si (id.mensura == ZEPHYRUM)
        {
            perge;
        }
        plena = chorda_concatenare(chorda_concatenare(
            a->identitas.replica, chorda_ex_literis(":", piscina),
            piscina), id, piscina);
        si (chorda_aequalis(plena, res))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* uncus tactus: vocatio notatur; PRIMUS/ITERUM cum rebus: VERUM si
 * omnes notae; cetera VERUM */
interior b32
_tactus (
                 vacuum* ctx,
           constans Xar* res,
    CommunioTactusModus  modus)
{
    Ficta* f = (Ficta*)ctx;
      b32  responsum;
      i32  i;

    responsum = VERUM;
    si (   res
        && (   modus == COMMUNIO_TACTUS_PRIMUS
            || modus == COMMUNIO_TACTUS_ITERUM))
    {
        per (i = ZEPHYRUM; i < xar_numerus(res); i++)
        {
            si (!res_nota(f->v, *(chorda*)xar_obtinere(res, i)))
            {
                responsum = FALSUM;
            }
        }
    }
    si (f->tactus < TACTUS_NOTATI)
    {
        f->modi[f->tactus]         = modus;
        f->sine_rebus[f->tactus]   = res == NIHIL;
        f->res_numerus[f->tactus]  = res ? xar_numerus(res) : ZEPHYRUM;
        f->responsa[f->tactus]     = responsum;
    }
    f->tactus++;
    si (   f->claudenda && !f->clausit && f->claudere_in_tactu
        && modus == f->claudere_modus)
    {
        f->clausit = VERUM;
        communio_applicationem_claudere(f->claudenda);
    }
    redde responsum;
}

/* vocatio k-ta unci tactus: modus, res NIHIL?, responsum */
interior b32
tactus_fuit (
         constans Ficta* f,
                    i32  k,
    CommunioTactusModus  modus,
                    b32  sine_rebus,
                    b32  responsum)
{
    redde k < f->tactus && k < TACTUS_NOTATI && f->modi[k] == modus
        && f->sine_rebus[k] == sine_rebus
        && f->responsa[k] == responsum;
}

/* replicae alienae distinctae quarum acta volumen habet */
interior Xar*
_replicae (
     vacuum* ctx,
    Piscina* p)
{
       Ficta* f = (Ficta*)ctx;
         Xar* acta;
         Xar* l;
      chorda  propria;
      chorda  r;
         i32  i;
         i32  k;

    propria  = volumen_replica(f->v);
    acta     = volumen_acta_legere(f->v, ZEPHYRUM, p);
    l        = xar_creare(p, (i32)magnitudo(chorda));
    per (i = ZEPHYRUM; l && acta && i < xar_numerus(acta); i++)
    {
        r = ((VolumenActum*)xar_obtinere(acta, i))->identitas.replica;
        si (chorda_aequalis(r, propria))
        {
            perge;
        }
        per (k = ZEPHYRUM; k < xar_numerus(l); k++)
        {
            si (chorda_aequalis(*(chorda*)xar_obtinere(l, k), r))
            {
                frange;
            }
        }
        si (k == xar_numerus(l))
        {
            *(chorda*)xar_addere(l) = r;
        }
    }
    redde l;
}

interior vacuum
formas_fictas (
    CommunioApplicatioFormae* formae,
                       Ficta* f)
{
    memset(formae, ZEPHYRUM, magnitudo(*formae));
    formae->thema        = "org.example.ficta";
    formae->clavis       = "ficta.res";
    formae->unus         = "{persona} added an item";
    formae->plures       = "{persona} added {numerus} items";
    formae->mora_s       = CCC;
    formae->mutata       = _mutata;
    formae->res_actorum  = _res_actorum;
    formae->replicae     = _replicae;
    formae->tactus       = _tactus;
    formae->ctx          = f;
}

interior CommunioApplicatio*
applicationem (
                 Orbis* o,
            Veredarius* veredarius,
                 Ficta* f,
               Volumen* v,
    constans character* via)
{
    CommunioApplicatioFormae  formae;
          CommunioApplicatio* ca;

    memset(f, ZEPHYRUM, magnitudo(*f));
    f->v = v;
    formas_fictas(&formae, f);
    ca = communio_applicationem_aperire(piscina, o->reactor, veredarius,
        v, via, o->basis, &formae);
    si (ca)
    {
        communio_applicatio_moram_ponere(ca, ZEPHYRUM);
    }
    redde ca;
}

interior b32
actum (
               Volumen* v,
    constans character* id)
{
    character t[LXIV];

    sprintf(t, "{\"id\":\"%s\"}", id);
    redde volumen_actum_appendere(v, "x/actum", lit(t)) > ZEPHYRUM;
}

interior i32
acta_replicae (
    Volumen* v,
     chorda  replica)
{
    Xar* l;
    i32  i;
    i32  n;

    l = volumen_acta_legere(v, ZEPHYRUM, piscina);
    n = ZEPHYRUM;
    per (i = ZEPHYRUM; l && i < xar_numerus(l); i++)
    {
        si (chorda_aequalis(((VolumenActum*)xar_obtinere(l, i))
                ->identitas.replica, replica))
        {
            n++;
        }
    }
    redde n;
}

/* acta propria non derivata (quae communicantur) */
interior i32
acta_communicanda (
    Volumen* v)
{
    Xar* l;
    i32  i;
    i32  n;

    l = volumen_acta_propria_legere(v, ZEPHYRUM, piscina);
    n = ZEPHYRUM;
    per (i = ZEPHYRUM; l && i < xar_numerus(l); i++)
    {
        si (!communio_actum_derivatum((VolumenActum*)xar_obtinere(l, i),
                piscina))
        {
            n++;
        }
    }
    redde n;
}

/* agere donec A acta n replicae habet et auctor eius notus */
interior b32
donec_advenit (
                 Orbis* o,
               Volumen* va,
    CommunioApplicatio* ca,
                chorda  replica,
                   i32  n)
{
    i32 gyri;

    per (gyri = ZEPHYRUM; gyri < D; gyri++)
    {
        (vacuum)reactor_poll(o->reactor, X);
        si (   acta_replicae(va, replica) >= n
            && communio_applicatio_auctor(ca, replica, piscina).mensura
               > ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_sectio_advenit (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
               Volumen* vb;
                 Ficta  fa;
                 Ficta  fb;
    CommunioApplicatio* ca;
    CommunioApplicatio* cb;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_a");
    vb = volumen_temporarium(piscina, PRAEFIXUM "_b");
    CREDO_NECESSE(va && vb);
    ca = applicationem(&o, &o.notans.v, &fa, va, o.via_a);
    cb = applicationem(&o, &o.notans.v, &fb, vb, o.via_b);
    CREDO_NECESSE(ca && cb);
    CREDO_VERUM(communio_applicatio_inscripta(ca));
    communio_applicatio_incipere(ca);
    communio_applicatio_incipere(cb);
    CREDO_NECESSE(actum(vb, "a"));
    communio_applicatio_excitare(cb);
    CREDO_VERUM(donec_advenit(&o, va, ca, volumen_replica(vb), I));
    CREDO_VERUM(fa.mutationes > ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(communio_applicatio_auctor(ca,
        volumen_replica(vb), piscina), "Amanda \xC2\xB7 iPhone");
    CREDO_CHORDA_AEQUALIS_LITERIS(communio_applicatio_persona(ca,
        piscina), "Franciscus");
    CREDO_AEQUALIS_I32(communio_applicatio_auctor(ca, lit("ignota"),
        piscina).mensura, ZEPHYRUM);
    CREDO_VERUM(communio_applicatio_status(ca).recepta > ZEPHYRUM);

    CREDO_GRADUS("index servatus: servo absente post reaperturam");
    communio_applicationem_claudere(ca);
    hospitium_destruere(o.hospitium);
    o.hospitium  = NIHIL;
    ca           = applicationem(&o, &o.notans.v, &fa, va, o.via_a);
    CREDO_NECESSE_NON_NIHIL(ca);
    CREDO_CHORDA_AEQUALIS_LITERIS(communio_applicatio_auctor(ca,
        volumen_replica(vb), piscina), "Amanda \xC2\xB7 iPhone");
    communio_applicationem_claudere(ca);
    communio_applicationem_claudere(cb);
    volumen_claudere(va);
    volumen_claudere(vb);
    orbem_purgare(&o);
}

interior vacuum
_sectio_sine_tessera (
    CredoContextus* c)
{
                       Orbis  o;
                     Volumen* va;
                       Ficta  fa;
          CommunioApplicatio* ca;
    CommunioApplicatioFormae  formae;
                   character  longum[CXXX];

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_c");
    CREDO_NECESSE_NON_NIHIL(va);
    ca = applicationem(&o, &o.notans.v, &fa, va,
        "/tmp/" PRAEFIXUM "_nulla");
    CREDO_NECESSE_NON_NIHIL(ca);
    CREDO_FALSUM(communio_applicatio_inscripta(ca));
    communio_applicatio_incipere(ca);
    communio_applicatio_excitare(ca);
    agere(&o, CCC);
    CREDO_AEQUALIS_I32(o.notans.petitiones, ZEPHYRUM);
    CREDO_AEQUALIS_S32(communio_applicatio_inscriptionis_gradus(ca),
        -I);

    CREDO_GRADUS("sine veredario, sine formis: NIHIL");
    formas_fictas(&formae, &fa);
    CREDO_NIHIL(communio_applicationem_aperire(piscina, o.reactor,
        NIHIL, va, o.via_a, o.basis, &formae));
    CREDO_NIHIL(communio_applicationem_aperire(piscina, o.reactor,
        &o.notans.v, va, o.via_a, o.basis, NIHIL));

    CREDO_GRADUS("limites formarum: thema CXXIX, mora MMMDCI -> NIHIL");
    memset(longum, 'a', CXXIX);
    longum[CXXIX]  = '\0';
    formae.thema   = longum;
    CREDO_NIHIL(communio_applicationem_aperire(piscina, o.reactor,
        &o.notans.v, va, o.via_a, o.basis, &formae));
    longum[CXXVIII] = '\0';
    CREDO_NON_NIHIL(communio_applicationem_aperire(piscina, o.reactor,
        &o.notans.v, va, o.via_a, o.basis, &formae));
    formae.mora_s = MMMDC + I;
    CREDO_NIHIL(communio_applicationem_aperire(piscina, o.reactor,
        &o.notans.v, va, o.via_a, o.basis, &formae));
    communio_applicationem_claudere(ca);
    volumen_claudere(va);
    orbem_purgare(&o);
}

/* servus cadit medio, redit: excitare - acta nova semel */
interior vacuum
_sectio_resumptio (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
               Volumen* vb;
                 Ficta  fa;
                 Ficta  fb;
    CommunioApplicatio* ca;
    CommunioApplicatio* cb;
                   i32  k;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_d");
    vb = volumen_temporarium(piscina, PRAEFIXUM "_e");
    CREDO_NECESSE(va && vb);
    ca = applicationem(&o, &o.notans.v, &fa, va, o.via_a);
    cb = applicationem(&o, &o.notans.v, &fb, vb, o.via_b);
    CREDO_NECESSE(ca && cb);
    communio_applicatio_incipere(ca);
    communio_applicatio_incipere(cb);
    CREDO_NECESSE(actum(vb, "a"));
    communio_applicatio_excitare(cb);
    CREDO_NECESSE(donec_advenit(&o, va, ca, volumen_replica(vb), I));

    CREDO_GRADUS("servus cadit; B scribit");
    hospitium_destruere(o.hospitium);
    o.hospitium = NIHIL;
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_NECESSE(actum(vb, "b"));
    }
    communio_applicatio_excitare(cb);
    agere(&o, CCC);

    CREDO_GRADUS("servus redit: excitare, acta semel");
    CREDO_NECESSE(hospitium_aperire(&o));
    communio_applicatio_excitare(cb);
    communio_applicatio_excitare(ca);
    per (k = ZEPHYRUM; k < D && acta_replicae(va, volumen_replica(vb))
         < acta_communicanda(vb); k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
        si (k % L == ZEPHYRUM)
        {
            communio_applicatio_excitare(ca);
            communio_applicatio_excitare(cb);
        }
    }
    agere(&o, CC);
    CREDO_AEQUALIS_I32(acta_replicae(va, volumen_replica(vb)),
        acta_communicanda(vb));
    CREDO_VERUM(acta_communicanda(vb) >= IV);
    communio_applicationem_claudere(ca);
    communio_applicationem_claudere(cb);
    volumen_claudere(va);
    volumen_claudere(vb);
    orbem_purgare(&o);
}

/* post somnum tractio longa in itinere fortasse mortua est - excitare
 * eam abrumpit et statim novam petit */
interior vacuum
_sectio_somnus (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
                 Ficta  fa;
    CommunioApplicatio* ca;
                   i32  abruptae;
                   i32  petitiones;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_g");
    CREDO_NECESSE_NON_NIHIL(va);
    ca = applicationem(&o, &o.notans.v, &fa, va, o.via_a);
    CREDO_NECESSE_NON_NIHIL(ca);
    communio_applicatio_moram_ponere(ca, XXV);
    communio_applicatio_incipere(ca);
    agere(&o, CCC);
    CREDO_AEQUALIS_I32(communio_applicatio_status(ca).mora, XXV);
    abruptae    = o.notans.abrumptiones;
    petitiones  = o.notans.petitiones;
    communio_applicatio_excitare(ca);
    CREDO_VERUM(o.notans.abrumptiones > abruptae);
    CREDO_VERUM(o.notans.petitiones > petitiones);
    agere(&o, CC);
    CREDO_VERUM(communio_applicatio_inscripta(ca));
    communio_applicationem_claudere(ca);
    volumen_claudere(va);
    orbem_purgare(&o);
}

/* revocatus: 401 semel, desinit, tessera deleta; tessera nova ->
 * cliens novus */
interior vacuum
_sectio_revocatus (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
                 Ficta  fa;
    CommunioApplicatio* ca;
                   i32  k;
                   i32  petitiones;
             character  digestum[LXV];
             character  id[MONETA_ULID_MENSURA];

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_f");
    CREDO_NECESSE_NON_NIHIL(va);
    ca = applicationem(&o, &o.notans.v, &fa, va, o.via_a);
    CREDO_NECESSE_NON_NIHIL(ca);
    communio_applicatio_incipere(ca);
    agere(&o, CCC);
    CREDO_NECESSE(communio_apparatum_revocare(o.servus, lit(o.id_a)));
    fa.mutationes = ZEPHYRUM;
    communio_applicatio_excitare(ca);
    per (k = ZEPHYRUM; k < CC && communio_applicatio_inscripta(ca); k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_FALSUM(communio_applicatio_inscripta(ca));
    CREDO_VERUM(fa.mutationes > ZEPHYRUM);
    CREDO_FALSUM(filum_existit(o.via_a));
    petitiones = o.notans.petitiones;
    communio_applicatio_excitare(ca);
    communio_applicatio_incipere(ca);
    agere(&o, M);
    CREDO_AEQUALIS_I32(o.notans.petitiones, petitiones);

    CREDO_GRADUS("tessera nova in filo: incipere clientem novum creat");
    CREDO_NECESSE(   communio_tesseram_scribere(o.via_a, digestum)
                  && communio_apparatum_addere(o.servus, o.civis_a,
                         lit("familia"), lit("Mac"), lit(digestum),
                         id));
    communio_applicatio_incipere(ca);
    CREDO_VERUM(communio_applicatio_inscripta(ca));
    agere(&o, CCC);
    CREDO_VERUM(o.notans.petitiones > petitiones);
    CREDO_VERUM(communio_applicatio_inscripta(ca));
    CREDO_VERUM(filum_existit(o.via_a));
    CREDO_FALSUM(communio_applicatio_status(ca).recusata);
    CREDO_CHORDA_AEQUALIS_LITERIS(communio_applicatio_persona(ca,
        piscina), "Franciscus");
    communio_applicationem_claudere(ca);
    volumen_claudere(va);
    orbem_purgare(&o);
}

/* veredarius qui SOLUM indicem (GET /communio/apparatus) transmittit:
 * omnis petitio clientis in rete deficit */
interior b32
_index_solus_petere (
                        vacuum* sui,
    constans VeredariusPetitio* p,
                       Piscina* pi,
               VeredariusFinis  finis,
                        vacuum* ctx,
                           i32* signum)
{
    VeredariusNotans* n = (VeredariusNotans*)sui;

    si (   p->methodus != VEREDARIUS_GET
        || !strstr(p->url, "/communio/apparatus"))
    {
        n->deficiant++;
        redde FALSUM;
    }
    n->petitiones++;
    redde n->fundus->petere(n->fundus->sui, p, pi, finis, ctx, signum);
}

/* 401 ab INDICE (cliens ipse 401 numquam videt): status tamen
 * recusatam monstrat */
interior vacuum
_sectio_revocatus_per_indicem (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
                 Ficta  fa;
      VeredariusNotans  solus;
    CommunioApplicatio* ca;
                   i32  k;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_v");
    CREDO_NECESSE_NON_NIHIL(va);
    memset(&solus, ZEPHYRUM, magnitudo(solus));
    solus.v.petere     = _index_solus_petere;
    solus.v.abrumpere  = _notans_abrumpere;
    solus.v.sui        = &solus;
    solus.fundus       = &o.notans.v;
    ca                 = applicationem(&o, &solus.v, &fa, va, o.via_a);
    CREDO_NECESSE_NON_NIHIL(ca);
    CREDO_FALSUM(communio_applicatio_status(ca).recusata);
    CREDO_NECESSE(communio_apparatum_revocare(o.servus, lit(o.id_a)));
    communio_applicatio_incipere(ca);
    per (k = ZEPHYRUM; k < CC && communio_applicatio_inscripta(ca); k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_FALSUM(communio_applicatio_inscripta(ca));
    CREDO_FALSUM(filum_existit(o.via_a));
    /* index solus servum attigit; cliens deficiebat */
    CREDO_AEQUALIS_I32(solus.petitiones, I);
    CREDO_VERUM(solus.deficiant > ZEPHYRUM);
    CREDO_VERUM(communio_applicatio_status(ca).recusata);
    communio_applicationem_claudere(ca);
    CREDO_FALSUM(communio_applicatio_status(ca).recusata);
    volumen_claudere(va);
    orbem_purgare(&o);
}

/* via in area sectionis (credo_area): cursus duo simul (sessiones,
 * arbores duae) plagulas alterius non tangunt */
interior constans character*
_in_area (
         CredoContextus* c,
     constans character* titulus)
{
    redde chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(
        credo_area(c), c->piscina), chorda_ex_literis(titulus,
        c->piscina), c->piscina), c->piscina);
}

interior vacuum
_sectio_inscriptio (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
                 Ficta  fa;
    CommunioApplicatio* ca;
                   s32  g;
    constans character* via = _in_area(c, "/inscriptio");

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_h");
    CREDO_NECESSE_NON_NIHIL(va);
    (vacuum)filum_delere(via);
    ca = applicationem(&o, &o.notans.v, &fa, va, via);
    CREDO_NECESSE_NON_NIHIL(ca);
    CREDO_FALSUM(communio_applicatio_inscriptionem_resumere(ca));
    CREDO_FALSUM(communio_applicatio_codicem_dare(ca, lit("ABCDEFGH")));
    CREDO_VERUM(communio_applicatio_inscriptionem_incipere(ca,
        lit("fran@example.org"), "Mac"));
    g = communio_applicatio_inscriptionis_gradus(ca);
    CREDO_VERUM(   g == (s32)INSCRIPTIO_PETIT
                || g == (s32)INSCRIPTIO_EXSPECTAT);
    CREDO_CHORDA_AEQUALIS_LITERIS(communio_applicatio_epistula_missa(ca,
        piscina), "fran@example.org");
    CREDO_FALSUM(communio_applicatio_inscripta(ca));
    CREDO_VERUM(fa.mutationes > ZEPHYRUM);

    CREDO_GRADUS("abicere: gradus -1, epistula vacua");
    fa.mutationes = ZEPHYRUM;
    communio_applicatio_inscriptionem_abicere(ca);
    CREDO_AEQUALIS_S32(communio_applicatio_inscriptionis_gradus(ca),
        -I);
    CREDO_AEQUALIS_I32(communio_applicatio_epistula_missa(ca,
        piscina).mensura, ZEPHYRUM);
    CREDO_VERUM(fa.mutationes > ZEPHYRUM);
    CREDO_FALSUM(communio_applicatio_inscripta(ca));
    communio_applicationem_claudere(ca);
    (vacuum)filum_delere(via);
    volumen_claudere(va);
    orbem_purgare(&o);
}


/* ==================================================
 * Review Focus 5: apparatus novus dum index in itinere
 *
 * Veredarius tenens: GET /communio/apparatus numerat et responsum
 * tenere potest (finis dilatus donec solvere).
 * ================================================== */

nomen structura {
             Veredarius  v;
             Veredarius* fundus;
                    i32  indices;
                    i32  tractiones;   /* GET /communio/acta */
                    b32  tenere;
                    b32  tentum;
        VeredariusFinis  finis;
                 vacuum* ctx;
    VeredariusResponsum  responsum;
} VeredariusTenens;

interior vacuum
_tenens_finis (
                          vacuum* ctx,
    constans VeredariusResponsum* r)
{
    VeredariusTenens* t = (VeredariusTenens*)ctx;

    si (t->tenere)
    {
        t->responsum  = *r;
        t->tentum     = VERUM;
        redde;
    }
    t->finis(t->ctx, r);
}

interior b32
_tenens_petere (
                        vacuum* sui,
    constans VeredariusPetitio* p,
                       Piscina* pi,
               VeredariusFinis  finis,
                        vacuum* ctx,
                           i32* signum)
{
    VeredariusTenens* t = (VeredariusTenens*)sui;

    si (   p->methodus == VEREDARIUS_GET
        && strstr(p->url, "/communio/apparatus"))
    {
        t->indices++;
        t->finis  = finis;
        t->ctx    = ctx;
        redde t->fundus->petere(t->fundus->sui, p, pi, _tenens_finis, t,
            signum);
    }
    si (   p->methodus == VEREDARIUS_GET
        && strstr(p->url, "/communio/acta"))
    {
        t->tractiones++;
    }
    redde t->fundus->petere(t->fundus->sui, p, pi, finis, ctx, signum);
}

interior vacuum
_tenens_abrumpere (
    vacuum* sui,
       i32  signum)
{
    VeredariusTenens* t = (VeredariusTenens*)sui;

    t->fundus->abrumpere(t->fundus->sui, signum);
}

interior vacuum
tenens_solvere (
    VeredariusTenens* t)
{
    t->tenere = FALSUM;
    si (t->tentum)
    {
        t->tentum = FALSUM;
        t->finis(t->ctx, &t->responsum);
    }
}

interior vacuum
_sectio_apparatus_novus (
    CredoContextus* c)
{
                 Orbis  o;
      VeredariusTenens  t;
               Volumen* va;
               Volumen* vc;
                 Ficta  fa;
                 Ficta  fc;
    CommunioApplicatio* ca;
    CommunioApplicatio* cc;
             character  via_c[CXXVIII];
             character  id_c[MONETA_ULID_MENSURA];
                   i32  indices;
                   i32  k;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    memset(&t, ZEPHYRUM, magnitudo(t));
    t.v.petere     = _tenens_petere;
    t.v.abrumpere  = _tenens_abrumpere;
    t.v.sui        = &t;
    t.fundus       = &o.notans.v;
    va             = volumen_temporarium(piscina, PRAEFIXUM "_i");
    vc             = volumen_temporarium(piscina, PRAEFIXUM "_j");
    CREDO_NECESSE(va && vc);
    ca = applicationem(&o, &t.v, &fa, va, o.via_a);
    CREDO_NECESSE_NON_NIHIL(ca);
    communio_applicatio_incipere(ca);
    agere(&o, CCC);
    CREDO_AEQUALIS_I32(t.indices, I);
    CREDO_CHORDA_AEQUALIS_LITERIS(communio_applicatio_persona(ca,
        piscina), "Franciscus");

    CREDO_GRADUS("index in itinere (tentus) ANTE apparatum C");
    indices   = t.indices;
    t.tenere  = VERUM;
    communio_applicatio_excitare(ca);
    agere(&o, CC);
    CREDO_AEQUALIS_I32(t.indices, indices + I);
    CREDO_NECESSE(t.tentum);

    CREDO_GRADUS("C (iPad Amandae) additur et scribit: A acta eius"
        " accipit, nulla petitio indicis altera dum prima pendet");
    CREDO_NECESSE(apparatum_dare(&o, o.civis_b, "iPad", via_c, id_c));
    cc = applicationem(&o, &o.notans.v, &fc, vc, via_c);
    CREDO_NECESSE_NON_NIHIL(cc);
    communio_applicatio_incipere(cc);
    CREDO_NECESSE(actum(vc, "a"));
    communio_applicatio_excitare(cc);
    per (k = ZEPHYRUM; k < D && acta_replicae(va, volumen_replica(vc))
         == ZEPHYRUM; k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    agere(&o, C);
    CREDO_NECESSE(acta_replicae(va, volumen_replica(vc)) > ZEPHYRUM);
    CREDO_AEQUALIS_I32(t.indices, indices + I);
    CREDO_AEQUALIS_I32(communio_applicatio_auctor(ca,
        volumen_replica(vc), piscina).mensura, ZEPHYRUM);

    CREDO_GRADUS("responsum vetus solvitur: una petitio altera, auctor"
        " C notus");
    tenens_solvere(&t);
    per (k = ZEPHYRUM; k < D && communio_applicatio_auctor(ca,
             volumen_replica(vc), piscina).mensura == ZEPHYRUM; k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_CHORDA_AEQUALIS_LITERIS(communio_applicatio_auctor(ca,
        volumen_replica(vc), piscina), "Amanda \xC2\xB7 iPad");
    agere(&o, CCC);
    CREDO_AEQUALIS_I32(t.indices, indices + II);
    communio_applicationem_claudere(ca);
    communio_applicationem_claudere(cc);
    (vacuum)filum_delere(via_c);
    volumen_claudere(va);
    volumen_claudere(vc);
    orbem_purgare(&o);
}


/* ==================================================
 * T2: pulsus - inscriptio, eventus, statim, tactus
 * ================================================== */

#define TESSERA_FICTA \
    "a0b1c2d3e4f5a6b7c8d9e0f1a2b3c4d5e6f7a8b9c0d1e2f3a4b5c6d7e8f9a0b1"

/* testa ficta: pulsum_petere numerat et tesseram statim dat */
interior b32
_pulsum_petere_fictum (
               vacuum* sui,
    TestaPulsusSignum  signum,
    TestaPulsusTactus  tactus,
               vacuum* ctx)
{
    (vacuum)sui;
    tactus_captus  = tactus;
    tactus_ctx     = ctx;
    pulsus_petitiones++;
    signum(ctx, lit(TESSERA_FICTA), lit(""));
    redde VERUM;
}

/* testa ficta - excitationem capit */
interior vacuum
_excitationem_ponere_fictum (
                  vacuum* sui,
    TestaPulsusExcitatio  excitatio,
                  vacuum* ctx)
{
    (vacuum)sui;
    excitatio_capta  = excitatio;
    excitatio_ctx    = ctx;
}

interior vacuum
ambitum_fictum (
    TestaAmbitus* a)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->pulsum_petere        = _pulsum_petere_fictum;
    a->pulsus_ambitus       = "sandbox";
    a->excitationem_ponere  = _excitationem_ponere_fictum;
}

/* agere donec n eventus missi (aut M ms), deinde paulum ultra */
interior b32
donec_eventus (
    Orbis* o,
      i32  n)
{
    i32 gyri;

    per (gyri = ZEPHYRUM; !veredarius_pulsus_corpus(&o->pulsus, 'P',
             "/communio/pulsus/eventus", n - I) && gyri < C; gyri++)
    {
        agere(o, X);
    }
    agere(o, CC);
    redde veredarius_pulsus_corpus(&o->pulsus, 'P',
        "/communio/pulsus/eventus", n - I) != NIHIL;
}

/* eventus k-tus missus, lectus */
interior b32
eventum_legere (
            Orbis* o,
              i32  k,
    PulsusEventus* ev)
{
    constans character* corpus;
                chorda  causa;

    corpus = veredarius_pulsus_corpus(&o->pulsus, 'P',
        "/communio/pulsus/eventus", k);
    redde corpus && pulsus_eventum_legere(lit(corpus), piscina, ev,
        &causa);
}

/* thema inscriptionis pulsus k-tae; vacua si non tot */
interior chorda
inscriptionis_thema (
     Orbis* o,
       i32  k,
    chorda* tessera,
    chorda* ambitus)
{
    constans character* corpus;
                chorda  thema;
                chorda  causa;

    corpus = veredarius_pulsus_corpus(&o->pulsus, 'U',
        "/communio/pulsus/inscriptio", k);
    si (   !corpus || !pulsus_inscriptionem_legere(lit(corpus), piscina,
            tessera, ambitus, &thema, &causa))
    {
        redde lit("");
    }
    redde thema;
}

/* "<replica voluminis>:<id>" */
interior chorda
id_rei (
               Volumen* v,
    constans character* id)
{
    redde chorda_concatenare(chorda_concatenare(volumen_replica(v),
        lit(":"), piscina), lit(id), piscina);
}

interior vacuum
_sectio_pulsus_eventus (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
               Volumen* vb;
                 Ficta  fa;
                 Ficta  fb;
    CommunioApplicatio* ca;
    CommunioApplicatio* cb;
          TestaAmbitus  a;
         PulsusEventus  ev;
                chorda  tessera;
                chorda  ambitus;
             character  digestum[LXV];
             character  id[MONETA_ULID_MENSURA];
                   i32  k;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_k");
    CREDO_NECESSE_NON_NIHIL(va);
    ca = applicationem(&o, &o.notans.v, &fa, va, o.via_a);
    CREDO_NECESSE_NON_NIHIL(ca);
    communio_applicatio_pulsum_parare(ca, NIHIL);
    CREDO_AEQUALIS_I32(pulsus_petitiones, ZEPHYRUM);
    ambitum_fictum(&a);
    communio_applicatio_pulsum_parare(ca, &a);
    CREDO_AEQUALIS_I32(pulsus_petitiones, I);
    communio_applicatio_pulsum_parare(ca, &a);
    CREDO_AEQUALIS_I32(pulsus_petitiones, I);
    /* acta duo ante initium: fasciculus unus, missa una */
    CREDO_NECESSE(actum(va, "a") && actum(va, "b"));
    communio_applicatio_incipere(ca);
    CREDO_VERUM(donec_eventus(&o, I));

    CREDO_GRADUS("inscriptio: tessera, sandbox, thema formarum");
    CREDO_CHORDA_AEQUALIS_LITERIS(inscriptionis_thema(&o, ZEPHYRUM,
        &tessera, &ambitus), "org.example.ficta");
    CREDO_CHORDA_AEQUALIS_LITERIS(tessera, TESSERA_FICTA);
    CREDO_CHORDA_AEQUALIS_LITERIS(ambitus, "sandbox");

    CREDO_GRADUS("eventus unus: res duae <replica>:<id>, formae");
    CREDO_NIHIL(veredarius_pulsus_corpus(&o.pulsus, 'P',
        "/communio/pulsus/eventus", I));
    CREDO_NECESSE(eventum_legere(&o, ZEPHYRUM, &ev));
    CREDO_CHORDA_AEQUALIS_LITERIS(ev.clavis, "ficta.res");
    CREDO_CHORDA_AEQUALIS_LITERIS(ev.thema, "org.example.ficta");
    CREDO_AEQUALIS_I32(ev.mora_s, CCC);
    CREDO_FALSUM(ev.statim);
    CREDO_CHORDA_AEQUALIS_LITERIS(ev.unus, "{persona} added an item");
    CREDO_CHORDA_AEQUALIS_LITERIS(ev.plures,
        "{persona} added {numerus} items");
    CREDO_NECESSE(xar_numerus(ev.res) == II);
    CREDO_VERUM(chorda_aequalis(*(chorda*)xar_obtinere(ev.res,
        ZEPHYRUM), id_rei(va, "a")));
    CREDO_VERUM(chorda_aequalis(*(chorda*)xar_obtinere(ev.res, I),
        id_rei(va, "b")));

    CREDO_GRADUS("statim: cum re, deinde sine");
    CREDO_VERUM(communio_applicatio_pulsum_statim(ca, "a"));
    CREDO_VERUM(donec_eventus(&o, II));
    CREDO_NECESSE(eventum_legere(&o, I, &ev));
    CREDO_VERUM(ev.statim);
    CREDO_CHORDA_AEQUALIS_LITERIS(ev.clavis, "ficta.res");
    CREDO_NECESSE(xar_numerus(ev.res) == I);
    CREDO_VERUM(chorda_aequalis(*(chorda*)xar_obtinere(ev.res,
        ZEPHYRUM), id_rei(va, "a")));
    CREDO_VERUM(communio_applicatio_pulsum_statim(ca, NIHIL));
    CREDO_VERUM(donec_eventus(&o, III));
    CREDO_NECESSE(eventum_legere(&o, II, &ev));
    CREDO_VERUM(ev.statim);
    CREDO_AEQUALIS_I32(xar_numerus(ev.res), ZEPHYRUM);

    CREDO_GRADUS("revocatus, tessera nova: cliens novus iterum"
        " inscribit, testa non iterum rogatur");
    CREDO_NECESSE(communio_apparatum_revocare(o.servus, lit(o.id_a)));
    communio_applicatio_excitare(ca);
    per (k = ZEPHYRUM; k < CC && communio_applicatio_inscripta(ca); k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_NECESSE(!communio_applicatio_inscripta(ca));
    CREDO_FALSUM(communio_applicatio_pulsum_statim(ca, "a"));
    CREDO_NECESSE(   communio_tesseram_scribere(o.via_a, digestum)
                  && communio_apparatum_addere(o.servus, o.civis_a,
                         lit("familia"), lit("Mac"), lit(digestum),
                         id));
    communio_applicatio_incipere(ca);
    per (k = ZEPHYRUM; k < C && !veredarius_pulsus_corpus(&o.pulsus,
             'U', "/communio/pulsus/inscriptio", I); k++)
    {
        agere(&o, X);
    }
    CREDO_CHORDA_AEQUALIS_LITERIS(inscriptionis_thema(&o, I, &tessera,
        &ambitus), "org.example.ficta");
    CREDO_CHORDA_AEQUALIS_LITERIS(tessera, TESSERA_FICTA);
    CREDO_AEQUALIS_I32(pulsus_petitiones, I);

    CREDO_GRADUS("non inscriptus: pulsum_petere numquam, statim nihil");
    vb = volumen_temporarium(piscina, PRAEFIXUM "_l");
    CREDO_NECESSE_NON_NIHIL(vb);
    cb = applicationem(&o, &o.notans.v, &fb, vb,
        "/tmp/" PRAEFIXUM "_nulla");
    CREDO_NECESSE_NON_NIHIL(cb);
    pulsus_petitiones = ZEPHYRUM;
    communio_applicatio_pulsum_parare(cb, &a);
    communio_applicatio_incipere(cb);
    CREDO_AEQUALIS_I32(pulsus_petitiones, ZEPHYRUM);
    CREDO_FALSUM(communio_applicatio_pulsum_statim(cb, "a"));
    CREDO_FALSUM(communio_applicatio_pulsum_statim(NIHIL, "a"));
    communio_applicationem_claudere(ca);
    communio_applicationem_claudere(cb);
    volumen_claudere(va);
    volumen_claudere(vb);
    orbem_purgare(&o);
}

/* notificatio pressa - corpus ut APNs tradit */
interior vacuum
tangere (
    constans character* clavis,
    constans character* id,
                   b32  plures)
{
    character corpus[DXII];

    sprintf(corpus, "{\"aps\":{\"alert\":{\"title\":\"ficta\","
        "\"body\":\"Amanda added an item\"}},\"pulsus\":{"
        "\"clavis\":\"%s\",\"res\":[%s%s%s],\"a\":"
        "\"civis\"%s}}", clavis, id ? "\"" : "", id ? id : "",
        id ? "\"" : "", plures ? ",\"plures\":true" : "");
    tactus_captus(tactus_ctx, lit(corpus));
}

interior vacuum
_sectio_tactus (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
               Volumen* vb;
                 Ficta  fa;
                 Ficta  fb;
    CommunioApplicatio* ca;
    CommunioApplicatio* cb;
          TestaAmbitus  a;
             character  id[CXXVIII];
             character  ignota[CXXVIII];
                   i32  gyri;
                   i32  k;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_m");
    vb = volumen_temporarium(piscina, PRAEFIXUM "_n");
    CREDO_NECESSE(va && vb);
    ca = applicationem(&o, &o.notans.v, &fa, va, o.via_a);
    cb = applicationem(&o, &o.notans.v, &fb, vb, o.via_b);
    CREDO_NECESSE(ca && cb);
    ambitum_fictum(&a);
    communio_applicatio_pulsum_parare(ca, &a);
    CREDO_NECESSE(tactus_captus != NIHIL);
    communio_applicatio_incipere(ca);
    communio_applicatio_incipere(cb);
    agere(&o, CC);
    sprintf(id, "%s:p", chorda_ut_cstr(volumen_replica(vb), piscina));
    sprintf(ignota, "%s:nulla", chorda_ut_cstr(volumen_replica(vb),
        piscina));

    CREDO_GRADUS("res nondum advecta: PRIMUS negat, EXSPECTANS");
    tangere("ficta.res", id, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, II);
    CREDO_VERUM(tactus_fuit(&fa, ZEPHYRUM, COMMUNIO_TACTUS_PRIMUS,
        FALSUM, FALSUM));
    CREDO_VERUM(tactus_fuit(&fa, I, COMMUNIO_TACTUS_EXSPECTANS, VERUM,
        VERUM));
    CREDO_VERUM(fa.mutationes > ZEPHYRUM);

    CREDO_GRADUS("B scribit: post advenerunt ITERUM aperit, FINIS");
    CREDO_NECESSE(actum(vb, "p"));
    communio_applicatio_excitare(cb);
    per (gyri = ZEPHYRUM; gyri < D && !tactus_fuit(&fa, fa.tactus - I,
             COMMUNIO_TACTUS_FINIS, VERUM, VERUM); gyri++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_NECESSE(fa.tactus >= IV);
    CREDO_VERUM(tactus_fuit(&fa, fa.tactus - I, COMMUNIO_TACTUS_FINIS,
        VERUM, VERUM));
    CREDO_VERUM(tactus_fuit(&fa, fa.tactus - II, COMMUNIO_TACTUS_ITERUM,
        FALSUM, VERUM));
    CREDO_AEQUALIS_I32(fa.res_numerus[fa.tactus - II], I);
    per (k = II; k + II < fa.tactus; k++)
    {
        CREDO_VERUM(tactus_fuit(&fa, k, COMMUNIO_TACTUS_ITERUM, FALSUM,
            FALSUM));
    }
    k = fa.tactus;
    agere(&o, CCC);
    CREDO_AEQUALIS_I32(fa.tactus, k);

    CREDO_GRADUS("res nota: PRIMUS unus aperit");
    fa.tactus = ZEPHYRUM;
    tangere("ficta.res", id, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, I);
    CREDO_VERUM(tactus_fuit(&fa, ZEPHYRUM, COMMUNIO_TACTUS_PRIMUS,
        FALSUM, VERUM));

    CREDO_GRADUS("plures: (NIHIL, PRIMUS) solum");
    fa.tactus = ZEPHYRUM;
    tangere("ficta.res", id, VERUM);
    CREDO_AEQUALIS_I32(fa.tactus, I);
    CREDO_VERUM(tactus_fuit(&fa, ZEPHYRUM, COMMUNIO_TACTUS_PRIMUS,
        VERUM, VERUM));

    CREDO_GRADUS("sine rebus: (NIHIL, PRIMUS) solum");
    fa.tactus = ZEPHYRUM;
    tangere("ficta.res", NIHIL, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, I);
    CREDO_VERUM(tactus_fuit(&fa, ZEPHYRUM, COMMUNIO_TACTUS_PRIMUS,
        VERUM, VERUM));

    CREDO_GRADUS("clavis aliena, corpus malum: nulla vocatio");
    fa.tactus = ZEPHYRUM;
    tangere("alia.res", id, FALSUM);
    tactus_captus(tactus_ctx, lit("non json"));
    CREDO_AEQUALIS_I32(fa.tactus, ZEPHYRUM);

    CREDO_GRADUS("ignota: post moram ULTIMUS, nullum FINIS post");
    communio_applicatio_tactus_moram_ponere(ca, CC);
    fa.tactus = ZEPHYRUM;
    tangere("ficta.res", ignota, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, II);
    CREDO_VERUM(tactus_fuit(&fa, I, COMMUNIO_TACTUS_EXSPECTANS, VERUM,
        VERUM));
    agere(&o, CD);
    CREDO_AEQUALIS_I32(fa.tactus, III);
    CREDO_VERUM(tactus_fuit(&fa, II, COMMUNIO_TACTUS_ULTIMUS, FALSUM,
        VERUM));
    CREDO_AEQUALIS_I32(fa.res_numerus[II], I);
    agere(&o, CCC);
    CREDO_AEQUALIS_I32(fa.tactus, III);

    CREDO_GRADUS("tactus novus dum prior exspectat: FINIS, deinde"
        " PRIMUS; hora prioris cancellata");
    fa.tactus = ZEPHYRUM;
    tangere("ficta.res", ignota, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, II);
    tangere("ficta.res", id, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, IV);
    CREDO_VERUM(tactus_fuit(&fa, II, COMMUNIO_TACTUS_FINIS, VERUM,
        VERUM));
    CREDO_VERUM(tactus_fuit(&fa, III, COMMUNIO_TACTUS_PRIMUS, FALSUM,
        VERUM));
    agere(&o, CD);
    CREDO_AEQUALIS_I32(fa.tactus, IV);

    CREDO_GRADUS("claudere dum exspectat: FINIS, nihil post");
    fa.tactus = ZEPHYRUM;
    tangere("ficta.res", ignota, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, II);
    communio_applicationem_claudere(ca);
    CREDO_AEQUALIS_I32(fa.tactus, III);
    CREDO_VERUM(tactus_fuit(&fa, II, COMMUNIO_TACTUS_FINIS, VERUM,
        VERUM));
    tangere("ficta.res", id, FALSUM);
    agere(&o, CD);
    CREDO_AEQUALIS_I32(fa.tactus, III);
    communio_applicationem_claudere(cb);
    volumen_claudere(va);
    volumen_claudere(vb);
    orbem_purgare(&o);
}

/* Review Focus 4: formae ex alveo temporario, post aperire deleto */
interior vacuum
_sectio_formae_copiatae (
    CredoContextus* c)
{
                       Orbis  o;
                     Volumen* va;
                       Ficta  fa;
          CommunioApplicatio* ca;
    CommunioApplicatioFormae  formae;
                TestaAmbitus  a;
               PulsusEventus  ev;
                      chorda  tessera;
                      chorda  ambitus;
                   character  thema[XXXII];
                   character  clavis[XXXII];
                   character  unus[LXIV];
                   character  plures[LXIV];

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_o");
    CREDO_NECESSE_NON_NIHIL(va);
    memset(&fa, ZEPHYRUM, magnitudo(fa));
    fa.v = va;
    formas_fictas(&formae, &fa);
    strcpy(thema, "org.example.ficta");
    strcpy(clavis, "ficta.res");
    strcpy(unus, "{persona} added an item");
    strcpy(plures, "{persona} added {numerus} items");
    formae.thema   = thema;
    formae.clavis  = clavis;
    formae.unus    = unus;
    formae.plures  = plures;
    ca = communio_applicationem_aperire(piscina, o.reactor,
        &o.notans.v, va, o.via_a, o.basis, &formae);
    CREDO_NECESSE_NON_NIHIL(ca);
    memset(thema, 'x', strlen(thema));
    memset(clavis, 'x', strlen(clavis));
    memset(unus, 'x', strlen(unus));
    memset(plures, 'x', strlen(plures));
    memset(&formae, ZEPHYRUM, magnitudo(formae));
    communio_applicatio_moram_ponere(ca, ZEPHYRUM);
    ambitum_fictum(&a);
    communio_applicatio_pulsum_parare(ca, &a);
    CREDO_NECESSE(actum(va, "a"));
    communio_applicatio_incipere(ca);
    CREDO_NECESSE(donec_eventus(&o, I));
    CREDO_NECESSE(eventum_legere(&o, ZEPHYRUM, &ev));
    CREDO_CHORDA_AEQUALIS_LITERIS(ev.thema, "org.example.ficta");
    CREDO_CHORDA_AEQUALIS_LITERIS(ev.clavis, "ficta.res");
    CREDO_CHORDA_AEQUALIS_LITERIS(ev.unus, "{persona} added an item");
    CREDO_CHORDA_AEQUALIS_LITERIS(ev.plures,
        "{persona} added {numerus} items");
    CREDO_AEQUALIS_I32(ev.mora_s, CCC);
    CREDO_CHORDA_AEQUALIS_LITERIS(inscriptionis_thema(&o, ZEPHYRUM,
        &tessera, &ambitus), "org.example.ficta");
    CREDO_VERUM(fa.mutationes > ZEPHYRUM);
    communio_applicationem_claudere(ca);
    volumen_claudere(va);
    orbem_purgare(&o);
}

/* applicatio sine uncis praeter mutata, sine formis pulsus */
interior CommunioApplicatio*
applicationem_nudam (
                 Orbis* o,
                 Ficta* f,
               Volumen* v,
    constans character* via)
{
    CommunioApplicatioFormae  formae;
          CommunioApplicatio* ca;

    memset(f, ZEPHYRUM, magnitudo(*f));
    f->v = v;
    memset(&formae, ZEPHYRUM, magnitudo(formae));
    formae.mutata  = _mutata;
    formae.ctx     = f;
    ca = communio_applicationem_aperire(piscina, o->reactor,
        &o->notans.v, v, via, o->basis, &formae);
    si (ca)
    {
        communio_applicatio_moram_ponere(ca, ZEPHYRUM);
    }
    redde ca;
}

/* Review Focus 3: cliens communionis sine pulsu */
interior vacuum
_sectio_sine_uncis (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
               Volumen* vb;
                 Ficta  fa;
                 Ficta  fb;
    CommunioApplicatio* ca;
    CommunioApplicatio* cb;
          TestaAmbitus  a;
             character  id[CXXVIII];
                   i32  k;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_p");
    vb = volumen_temporarium(piscina, PRAEFIXUM "_q");
    CREDO_NECESSE(va && vb);
    ca = applicationem_nudam(&o, &fa, va, o.via_a);
    cb = applicationem_nudam(&o, &fb, vb, o.via_b);
    CREDO_NECESSE(ca && cb);
    ambitum_fictum(&a);
    communio_applicatio_pulsum_parare(ca, &a);
    CREDO_NECESSE(tactus_captus != NIHIL);
    communio_applicatio_incipere(ca);
    communio_applicatio_incipere(cb);
    CREDO_NECESSE(actum(vb, "a"));
    communio_applicatio_excitare(cb);
    per (k = ZEPHYRUM; k < D && acta_replicae(va, volumen_replica(vb))
         == ZEPHYRUM; k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_NECESSE(acta_replicae(va, volumen_replica(vb)) > ZEPHYRUM);
    CREDO_VERUM(fa.mutationes > ZEPHYRUM);
    /* C3: sine unco replicae index solum in initio et excitatione
     * petitur - replica B (post indicem primum ligata) post excitare
     * nota fit */
    communio_applicatio_excitare(ca);
    CREDO_VERUM(donec_advenit(&o, va, ca, volumen_replica(vb), I));
    CREDO_CHORDA_AEQUALIS_LITERIS(communio_applicatio_auctor(ca,
        volumen_replica(vb), piscina), "Amanda \xC2\xB7 iPhone");

    CREDO_GRADUS("acta propria accepta: nullus eventus");
    CREDO_NECESSE(actum(va, "z"));
    communio_applicatio_excitare(ca);
    per (k = ZEPHYRUM; k < D && acta_replicae(vb, volumen_replica(va))
         == ZEPHYRUM; k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_NECESSE(acta_replicae(vb, volumen_replica(va)) > ZEPHYRUM);
    agere(&o, CCC);
    CREDO_NIHIL(veredarius_pulsus_corpus(&o.pulsus, 'P',
        "/communio/pulsus/eventus", ZEPHYRUM));

    CREDO_GRADUS("tactus: neglectus, nulla ruina");
    sprintf(id, "%s:a", chorda_ut_cstr(volumen_replica(vb), piscina));
    k = fa.mutationes;
    tangere("ficta.res", id, FALSUM);
    tangere("", id, FALSUM);
    agere(&o, CC);
    CREDO_AEQUALIS_I32(fa.mutationes, k);
    CREDO_AEQUALIS_I32(fa.tactus, ZEPHYRUM);
    communio_applicationem_claudere(ca);
    communio_applicationem_claudere(cb);
    volumen_claudere(va);
    volumen_claudere(vb);
    orbem_purgare(&o);
}

/* Review Focus 2: uncus bibliothecam claudit */
interior vacuum
_sectio_claudere_in_unco (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
               Volumen* vb;
                 Ficta  fa;
                 Ficta  fb;
    CommunioApplicatio* ca;
    CommunioApplicatio* cb;
          TestaAmbitus  a;
             character  ignota[CXXVIII];
                   i32  mutationes;
                   i32  tactus;
                   i32  k;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_r");
    vb = volumen_temporarium(piscina, PRAEFIXUM "_s");
    CREDO_NECESSE(va && vb);
    ca = applicationem(&o, &o.notans.v, &fa, va, o.via_a);
    cb = applicationem(&o, &o.notans.v, &fb, vb, o.via_b);
    CREDO_NECESSE(ca && cb);
    ambitum_fictum(&a);
    communio_applicatio_pulsum_parare(ca, &a);
    CREDO_NECESSE(tactus_captus != NIHIL);
    communio_applicatio_incipere(ca);
    communio_applicatio_incipere(cb);
    agere(&o, CC);
    sprintf(ignota, "%s:nulla", chorda_ut_cstr(volumen_replica(vb),
        piscina));

    CREDO_GRADUS("mutata claudit intra advenerunt, tactu exspectante");
    communio_applicatio_tactus_moram_ponere(ca, CC);
    tangere("ficta.res", ignota, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, II);
    fa.claudenda               = ca;
    fa.claudere_post_replicam  = volumen_replica(vb);
    CREDO_NECESSE(actum(vb, "p"));
    communio_applicatio_excitare(cb);
    per (k = ZEPHYRUM; k < D && !fa.clausit; k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_NECESSE(fa.clausit);
    /* clausura ipsa exspectationem finivit (FINIS), nihil aliud */
    CREDO_AEQUALIS_I32(fa.tactus, III);
    CREDO_VERUM(tactus_fuit(&fa, II, COMMUNIO_TACTUS_FINIS, VERUM,
        VERUM));
    mutationes  = fa.mutationes;
    tactus      = fa.tactus;
    CREDO_NECESSE(actum(vb, "q"));
    communio_applicatio_excitare(cb);
    agere(&o, D);
    CREDO_AEQUALIS_I32(fa.mutationes, mutationes);
    CREDO_AEQUALIS_I32(fa.tactus, tactus);
    CREDO_FALSUM(communio_applicatio_inscripta(ca));
    communio_applicationem_claudere(ca);
    communio_applicatio_incipere(ca);
    communio_applicatio_excitare(ca);
    CREDO_FALSUM(communio_applicatio_pulsum_statim(ca, "a"));
    tangere("ficta.res", ignota, FALSUM);
    agere(&o, CC);
    CREDO_AEQUALIS_I32(fa.mutationes, mutationes);
    CREDO_AEQUALIS_I32(fa.tactus, tactus);

    CREDO_GRADUS("tactus claudit in EXSPECTANS: nulla hora, nulla"
        " mutatio post");
    ca = applicationem(&o, &o.notans.v, &fa, va, o.via_a);
    CREDO_NECESSE_NON_NIHIL(ca);
    communio_applicatio_pulsum_parare(ca, &a);
    communio_applicatio_incipere(ca);
    agere(&o, CC);
    communio_applicatio_tactus_moram_ponere(ca, CC);
    fa.claudenda          = ca;
    fa.claudere_in_tactu  = VERUM;
    fa.claudere_modus     = COMMUNIO_TACTUS_EXSPECTANS;
    fa.tactus             = ZEPHYRUM;
    mutationes            = fa.mutationes;
    tangere("ficta.res", ignota, FALSUM);
    CREDO_NECESSE(fa.clausit);
    /* clausura intra uncum exspectationem finit: FINIS (intra
     * EXSPECTANS), deinde nihil */
    CREDO_AEQUALIS_I32(fa.tactus, III);
    CREDO_VERUM(tactus_fuit(&fa, I, COMMUNIO_TACTUS_EXSPECTANS, VERUM,
        VERUM));
    CREDO_VERUM(tactus_fuit(&fa, II, COMMUNIO_TACTUS_FINIS, VERUM,
        VERUM));
    agere(&o, D);
    CREDO_AEQUALIS_I32(fa.tactus, III);
    CREDO_AEQUALIS_I32(fa.mutationes, mutationes);
    communio_applicationem_claudere(ca);
    communio_applicationem_claudere(cb);
    volumen_claudere(va);
    volumen_claudere(vb);
    orbem_purgare(&o);
}

/* minora post recensionem: uncus tactus claudit in modo quolibet -
 * post clausuram nulla vocatio; ULTIMUS verbum ultimum manet */
interior CommunioApplicatio*
claudendam_parare (
                  Orbis* o,
                  Ficta* f,
                Volumen* v,
           TestaAmbitus* a,
    CommunioTactusModus  modus)
{
    CommunioApplicatio* ca;

    ca = applicationem(o, &o->notans.v, f, v, o->via_a);
    si (!ca)
    {
        redde NIHIL;
    }
    communio_applicatio_pulsum_parare(ca, a);
    communio_applicatio_incipere(ca);
    agere(o, CC);
    communio_applicatio_tactus_moram_ponere(ca, CC);
    f->claudenda          = ca;
    f->claudere_in_tactu  = VERUM;
    f->claudere_modus     = modus;
    f->tactus             = ZEPHYRUM;
    redde ca;
}

interior vacuum
_sectio_claudere_in_modis (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
               Volumen* vb;
                 Ficta  fa;
                 Ficta  fb;
    CommunioApplicatio* ca;
    CommunioApplicatio* cb;
          TestaAmbitus  a;
             character  ignota[CXXVIII];
                   i32  mutationes;
                   i32  k;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_t");
    vb = volumen_temporarium(piscina, PRAEFIXUM "_u");
    CREDO_NECESSE(va && vb);
    cb = applicationem(&o, &o.notans.v, &fb, vb, o.via_b);
    CREDO_NECESSE_NON_NIHIL(cb);
    communio_applicatio_incipere(cb);
    ambitum_fictum(&a);
    sprintf(ignota, "%s:nulla", chorda_ut_cstr(volumen_replica(vb),
        piscina));

    CREDO_GRADUS("PRIMUS sine rebus claudit: una vocatio");
    ca = claudendam_parare(&o, &fa, va, &a, COMMUNIO_TACTUS_PRIMUS);
    CREDO_NECESSE_NON_NIHIL(ca);
    mutationes = fa.mutationes;
    tangere("ficta.res", NIHIL, FALSUM);
    CREDO_NECESSE(fa.clausit);
    agere(&o, CD);
    CREDO_AEQUALIS_I32(fa.tactus, I);
    CREDO_AEQUALIS_I32(fa.mutationes, mutationes);

    CREDO_GRADUS("PRIMUS cum re ignota claudit: nullum EXSPECTANS");
    ca = claudendam_parare(&o, &fa, va, &a, COMMUNIO_TACTUS_PRIMUS);
    CREDO_NECESSE_NON_NIHIL(ca);
    mutationes = fa.mutationes;
    tangere("ficta.res", ignota, FALSUM);
    CREDO_NECESSE(fa.clausit);
    agere(&o, CD);
    CREDO_AEQUALIS_I32(fa.tactus, I);
    CREDO_VERUM(tactus_fuit(&fa, ZEPHYRUM, COMMUNIO_TACTUS_PRIMUS,
        FALSUM, FALSUM));
    CREDO_AEQUALIS_I32(fa.mutationes, mutationes);

    CREDO_GRADUS("ITERUM claudit: FINIS intra, nihil post");
    ca = claudendam_parare(&o, &fa, va, &a, COMMUNIO_TACTUS_ITERUM);
    CREDO_NECESSE_NON_NIHIL(ca);
    /* res ANTE horam advenire debet: CC ms in machina onerata non
     * sufficiunt, et ULTIMUS pro ITERUM venit (ruptum 2026-12-31) */
    communio_applicatio_tactus_moram_ponere(ca, V * M);
    tangere("ficta.res", ignota, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, II);
    CREDO_NECESSE(actum(vb, "p"));
    communio_applicatio_excitare(cb);
    per (k = ZEPHYRUM; k < D && !fa.clausit; k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_NECESSE(fa.clausit);
    mutationes = fa.mutationes;
    CREDO_NECESSE(actum(vb, "q"));
    communio_applicatio_excitare(cb);
    agere(&o, D);
    CREDO_AEQUALIS_I32(fa.tactus, IV);
    CREDO_VERUM(tactus_fuit(&fa, II, COMMUNIO_TACTUS_ITERUM, FALSUM,
        FALSUM));
    CREDO_VERUM(tactus_fuit(&fa, III, COMMUNIO_TACTUS_FINIS, VERUM,
        VERUM));
    CREDO_AEQUALIS_I32(fa.mutationes, mutationes);

    CREDO_GRADUS("ULTIMUS claudit: verbum ultimum, nullum FINIS");
    ca = claudendam_parare(&o, &fa, va, &a, COMMUNIO_TACTUS_ULTIMUS);
    CREDO_NECESSE_NON_NIHIL(ca);
    tangere("ficta.res", ignota, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, II);
    per (k = ZEPHYRUM; k < C && !fa.clausit; k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_NECESSE(fa.clausit);
    mutationes = fa.mutationes;
    agere(&o, CD);
    CREDO_AEQUALIS_I32(fa.tactus, III);
    CREDO_VERUM(tactus_fuit(&fa, II, COMMUNIO_TACTUS_ULTIMUS, FALSUM,
        VERUM));
    CREDO_AEQUALIS_I32(fa.res_numerus[II], I);
    CREDO_AEQUALIS_I32(fa.mutationes, mutationes);

    CREDO_GRADUS("FINIS claudit (tactus novus): nullum PRIMUS post");
    ca = claudendam_parare(&o, &fa, va, &a, COMMUNIO_TACTUS_FINIS);
    CREDO_NECESSE_NON_NIHIL(ca);
    tangere("ficta.res", ignota, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, II);
    mutationes = fa.mutationes;
    tangere("ficta.res", NIHIL, FALSUM);
    CREDO_NECESSE(fa.clausit);
    agere(&o, CD);
    CREDO_AEQUALIS_I32(fa.tactus, III);
    CREDO_VERUM(tactus_fuit(&fa, II, COMMUNIO_TACTUS_FINIS, VERUM,
        VERUM));
    CREDO_AEQUALIS_I32(fa.mutationes, mutationes);

    CREDO_GRADUS("FINIS claudit (ITERUM aperuit): nulla mutatio post");
    ca = claudendam_parare(&o, &fa, va, &a, COMMUNIO_TACTUS_FINIS);
    CREDO_NECESSE_NON_NIHIL(ca);
    sprintf(ignota, "%s:z", chorda_ut_cstr(volumen_replica(vb),
        piscina));
    tangere("ficta.res", ignota, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, II);
    CREDO_NECESSE(actum(vb, "z"));
    communio_applicatio_excitare(cb);
    per (k = ZEPHYRUM; k < D && !fa.clausit; k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_NECESSE(fa.clausit);
    mutationes  = fa.mutationes;
    k           = fa.tactus;
    CREDO_VERUM(tactus_fuit(&fa, k - I, COMMUNIO_TACTUS_FINIS, VERUM,
        VERUM));
    CREDO_VERUM(tactus_fuit(&fa, k - II, COMMUNIO_TACTUS_ITERUM, FALSUM,
        VERUM));
    agere(&o, CD);
    CREDO_AEQUALIS_I32(fa.tactus, k);
    CREDO_AEQUALIS_I32(fa.mutationes, mutationes);
    communio_applicationem_claudere(cb);
    volumen_claudere(va);
    volumen_claudere(vb);
    orbem_purgare(&o);
}


/* ==================================================
 * T3: excitatio in tergo
 *
 * A (recipiens) reactorem PROPRIUM habet: dum "dormit" (iOS in tergo
 * suspensa) probatio eum non agit - tractio eius longa in itinere manet
 * et acta B non importat, etiam si servus ei respondit. Pulsus eam
 * excitat ut iOS: excitatio capta cum corpore vero vocatur.
 * ================================================== */

nomen structura {
                     i32 vocationes;
    TestaExcitatioExitus exitus;
} Finitio;

interior vacuum
_finire_fictum (
                  vacuum* sui,
    TestaExcitatioExitus  exitus)
{
    Finitio* f = (Finitio*)sui;

    f->vocationes++;
    f->exitus = exitus;
}

/* servus et B (o->reactor) et A (ra) */
interior vacuum
ambo_agere (
       Orbis* o,
     Reactor* ra,
         i32  ms)
{
    i32 gyri;

    per (gyri = ZEPHYRUM; gyri < ms / X; gyri++)
    {
        (vacuum)reactor_poll(o->reactor, V);
        (vacuum)reactor_poll(ra, V);
    }
}

interior b32
donec_finita (
       Orbis* o,
     Reactor* ra,
     Finitio* f,
         i32  ms)
{
    i32 gyri;

    per (gyri = ZEPHYRUM; f->vocationes == ZEPHYRUM && gyri < ms / X;
         gyri++)
    {
        (vacuum)reactor_poll(o->reactor, V);
        (vacuum)reactor_poll(ra, V);
    }
    ambo_agere(o, ra, C);
    redde f->vocationes > ZEPHYRUM;
}

/* B solum (A dormit): donec servus omnia acta B accepit */
interior b32
donec_missa (
                 Orbis* o,
    CommunioApplicatio* cb,
               Volumen* vb)
{
    i32 gyri;

    communio_applicatio_excitare(cb);
    per (gyri = ZEPHYRUM; gyri < D
         && communio_applicatio_status(cb).missa
             < acta_communicanda(vb);
         gyri++)
    {
        agere(o, X);
    }
    redde communio_applicatio_status(cb).missa >= acta_communicanda(vb);
}

/* pulsus ut APNs tradit: corpus verum pulsus_corpus_facere */
interior vacuum
pulsu_excitare (
               Volumen* vb,
    constans character* id,
               Finitio* f)
{
    Xar* res;

    memset(f, ZEPHYRUM, magnitudo(*f));
    res = xar_creare(piscina, (i32)magnitudo(chorda));
    *(chorda*)xar_addere(res) = id_rei(vb, id);
    excitatio_capta(excitatio_ctx, pulsus_corpus_facere(lit("ficta"),
        lit("Amanda added an item"), lit("ficta.res"), lit("civis"),
        res, piscina), _finire_fictum, f);
}

interior vacuum
_sectio_excitatio (
    CredoContextus* c)
{
                       Orbis  o;
                     Reactor* ra;
                  Veredarius* domesticus_a;
            VeredariusNotans  na;
                     Volumen* va;
                     Volumen* vb;
                       Ficta  fa;
                       Ficta  fb;
    CommunioApplicatioFormae  formae;
          CommunioApplicatio* ca;
          CommunioApplicatio* cb;
                TestaAmbitus  a;
                     Finitio  f;
                     Finitio  g;
                         b32  assecuta;
                         i32  vacuae;
                         i32  gyri;
                         i32  recepta;
                         i32  petitiones;
                         i32  k;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_xa");
    vb = volumen_temporarium(piscina, PRAEFIXUM "_xb");
    ra = reactor_creare(piscina);
    domesticus_a = ra ? veredarium_domesticum_creare(piscina, ra)
        : NIHIL;
    CREDO_NECESSE(va && vb && domesticus_a);
    memset(&na, ZEPHYRUM, magnitudo(na));
    na.v.petere     = _notans_petere;
    na.v.abrumpere  = _notans_abrumpere;
    na.v.sui        = &na;
    na.fundus       = domesticus_a;
    /* A sine mora posita (productio): mora ordinaria XXV */
    memset(&fa, ZEPHYRUM, magnitudo(fa));
    fa.v = va;
    formas_fictas(&formae, &fa);
    ca = communio_applicationem_aperire(piscina, ra, &na.v, va, o.via_a,
        o.basis, &formae);
    cb = applicationem(&o, &o.notans.v, &fb, vb, o.via_b);
    CREDO_NECESSE(ca && cb);
    ambitum_fictum(&a);
    communio_applicatio_pulsum_parare(ca, &a);
    CREDO_NECESSE(excitatio_capta != NIHIL && excitatio_ctx == ca);
    communio_applicatio_incipere(ca);
    communio_applicatio_incipere(cb);
    ambo_agere(&o, ra, CCC);
    CREDO_AEQUALIS_I32(communio_applicatio_status(ca).mora,
        COMMUNIO_MORA_ORDINARIA);

    CREDO_GRADUS("nova: res advecta ante tactum");
    /* A dormit: acta B post hoc punctum non importat donec pulsus */
    recepta = acta_replicae(va, volumen_replica(vb));
    CREDO_NECESSE(actum(vb, "p"));
    CREDO_NECESSE(donec_missa(&o, cb, vb));
    CREDO_AEQUALIS_I32(acta_replicae(va, volumen_replica(vb)), recepta);
    CREDO_VERUM(recepta < acta_communicanda(vb));
    pulsu_excitare(vb, "p", &f);
    CREDO_VERUM(donec_finita(&o, ra, &f, M * V));
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_NOVA);
    CREDO_AEQUALIS_I32(acta_replicae(va, volumen_replica(vb)),
        acta_communicanda(vb));
    CREDO_AEQUALIS_I32(communio_applicatio_status(ca).mora,
        COMMUNIO_MORA_ORDINARIA);

    CREDO_GRADUS("emendatio: acta plura eiusdem rei");
    ambo_agere(&o, ra, CC);
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_NECESSE(actum(vb, "p"));
    }
    CREDO_NECESSE(donec_missa(&o, cb, vb));
    CREDO_VERUM(acta_replicae(va, volumen_replica(vb))
        < acta_communicanda(vb));
    pulsu_excitare(vb, "p", &f);
    CREDO_VERUM(donec_finita(&o, ra, &f, M * V));
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_NOVA);
    CREDO_AEQUALIS_I32(acta_replicae(va, volumen_replica(vb)),
        acta_communicanda(vb));
    CREDO_AEQUALIS_I32(communio_applicatio_status(ca).mora,
        COMMUNIO_MORA_ORDINARIA);

    CREDO_GRADUS("nihil novi: tractio una, recepta eadem");
    ambo_agere(&o, ra, CC);
    recepta = communio_applicatio_status(ca).recepta;
    pulsu_excitare(vb, "p", &f);
    CREDO_VERUM(donec_finita(&o, ra, &f, M * V));
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_NIHIL);
    CREDO_AEQUALIS_I32(communio_applicatio_status(ca).recepta, recepta);
    CREDO_AEQUALIS_I32(communio_applicatio_status(ca).mora,
        COMMUNIO_MORA_ORDINARIA);

    CREDO_GRADUS("duae excitationes: fenestra communis, finis semel");
    CREDO_NECESSE(actum(vb, "q"));
    CREDO_NECESSE(donec_missa(&o, cb, vb));
    pulsu_excitare(vb, "q", &f);
    CREDO_NECESSE(actum(vb, "r"));
    CREDO_NECESSE(donec_missa(&o, cb, vb));
    CREDO_AEQUALIS_I32(f.vocationes, ZEPHYRUM);
    pulsu_excitare(vb, "r", &g);
    CREDO_VERUM(donec_finita(&o, ra, &f, M * V));
    CREDO_VERUM(donec_finita(&o, ra, &g, M * V));
    ambo_agere(&o, ra, CC);
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32(g.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_NOVA);
    CREDO_AEQUALIS_I32((i32)g.exitus, (i32)TESTA_EXCITATIO_NOVA);
    CREDO_AEQUALIS_I32(acta_replicae(va, volumen_replica(vb)),
        acta_communicanda(vb));

    CREDO_GRADUS("excitatio altera post tractionem vacuam: iterum"
        " notat (C5)");
    /* prima nihil novi habet: tractio vacua ANTE inspectionem (C ms)
     * finitur; deinde B scribit et excitatio altera venit - tractio
     * vacua illa fenestram non finiat ante quam acta alterius adsunt */
    ambo_agere(&o, ra, CC);
    assecuta = FALSUM;
    per (k = ZEPHYRUM; k < V && !assecuta; k++)
    {
        vacuae = communio_applicatio_status(ca).tractiones_vacuae;
        pulsu_excitare(vb, "p", &f);
        per (gyri = ZEPHYRUM; gyri < VIII
             && communio_applicatio_status(ca).tractiones_vacuae
                 == vacuae; gyri++)
        {
            (vacuum)reactor_poll(o.reactor, V);
            (vacuum)reactor_poll(ra, V);
        }
        assecuta = f.vocationes == ZEPHYRUM
            && communio_applicatio_status(ca).tractiones_vacuae
                > vacuae;
        si (!assecuta)
        {
            /* machina tarda: inspectio praevenit - iterum */
            CREDO_NECESSE(donec_finita(&o, ra, &f, M * V));
            ambo_agere(&o, ra, CC);
        }
    }
    CREDO_NECESSE(assecuta);
    CREDO_NECESSE(actum(vb, "t"));
    CREDO_NECESSE(donec_missa(&o, cb, vb));
    CREDO_VERUM(acta_replicae(va, volumen_replica(vb))
        < acta_communicanda(vb));
    /* A dormit ultra inspectionem (C ms): hora eius debita est cum
     * excitatio altera venit, et PRIMA currit (servus nondum respondit)
     * - tractio vacua prior fenestram non finiat */
    agere(&o, CL);
    pulsu_excitare(vb, "t", &g);
    (vacuum)reactor_poll(ra, V);
    CREDO_AEQUALIS_I32(f.vocationes, ZEPHYRUM);
    CREDO_AEQUALIS_I32(g.vocationes, ZEPHYRUM);
    CREDO_VERUM(donec_finita(&o, ra, &g, M * V));
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32(g.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_NOVA);
    CREDO_AEQUALIS_I32((i32)g.exitus, (i32)TESTA_EXCITATIO_NOVA);
    CREDO_AEQUALIS_I32(acta_replicae(va, volumen_replica(vb)),
        acta_communicanda(vb));

    CREDO_GRADUS("rete semel fractum in fenestra: nova tamen");
    CREDO_NECESSE(actum(vb, "s"));
    CREDO_NECESSE(donec_missa(&o, cb, vb));
    na.deficiant = I;
    pulsu_excitare(vb, "s", &f);
    CREDO_VERUM(donec_finita(&o, ra, &f, M * V));
    CREDO_AEQUALIS_I32(na.deficiant, ZEPHYRUM);
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_NOVA);
    CREDO_AEQUALIS_I32(acta_replicae(va, volumen_replica(vb)),
        acta_communicanda(vb));
    CREDO_AEQUALIS_I32(communio_applicatio_status(ca).mora,
        COMMUNIO_MORA_ORDINARIA);

    CREDO_GRADUS("terminus: servus absens - defectus, mora XXV");
    hospitium_destruere(o.hospitium);
    o.hospitium = NIHIL;
    communio_applicatio_excitationis_terminum_ponere(ca, CCC);
    pulsu_excitare(vb, "p", &f);
    CREDO_VERUM(donec_finita(&o, ra, &f, M * II));
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_DEFECTUS);
    CREDO_AEQUALIS_I32(communio_applicatio_status(ca).mora,
        COMMUNIO_MORA_ORDINARIA);
    CREDO_NECESSE(hospitium_aperire(&o));
    communio_applicatio_excitationis_terminum_ponere(ca, ZEPHYRUM);

    CREDO_GRADUS("mora posita: post fenestram eadem (0)");
    communio_applicatio_moram_ponere(ca, ZEPHYRUM);
    ambo_agere(&o, ra, CCC);
    pulsu_excitare(vb, "p", &f);
    CREDO_VERUM(donec_finita(&o, ra, &f, M * V));
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32(communio_applicatio_status(ca).mora, ZEPHYRUM);

    CREDO_GRADUS("corpus malum aut clavis aliena: nihil statim");
    memset(&f, ZEPHYRUM, magnitudo(f));
    excitatio_capta(excitatio_ctx, lit("non json"), _finire_fictum, &f);
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_NIHIL);
    memset(&f, ZEPHYRUM, magnitudo(f));
    excitatio_capta(excitatio_ctx, lit("{\"aps\":{},\"pulsus\":{"
        "\"clavis\":\"alia.clavis\",\"res\":[],\"a\":\"civis\"}}"),
        _finire_fictum, &f);
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_NIHIL);

    CREDO_GRADUS("sine cliente (revocatus): defectus statim, nulla"
        " petitio");
    CREDO_NECESSE(communio_apparatum_revocare(o.servus, lit(o.id_a)));
    communio_applicatio_excitare(ca);
    per (k = ZEPHYRUM; k < CC && communio_applicatio_inscripta(ca); k++)
    {
        ambo_agere(&o, ra, X);
    }
    CREDO_NECESSE(!communio_applicatio_inscripta(ca));
    petitiones = na.petitiones;
    pulsu_excitare(vb, "p", &f);
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_DEFECTUS);
    ambo_agere(&o, ra, CC);
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32(na.petitiones, petitiones);

    CREDO_GRADUS("clausa: defectus statim; fenestra aperta clausura"
        " finitur");
    communio_applicationem_claudere(ca);
    pulsu_excitare(vb, "p", &f);
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_DEFECTUS);
    communio_applicatio_pulsum_parare(cb, &a);
    CREDO_NECESSE(excitatio_ctx == cb);
    pulsu_excitare(va, "p", &f);
    CREDO_AEQUALIS_I32(f.vocationes, ZEPHYRUM);
    communio_applicationem_claudere(cb);
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_DEFECTUS);
    agere(&o, CC);
    CREDO_AEQUALIS_I32(f.vocationes, I);
    volumen_claudere(va);
    volumen_claudere(vb);
    reactor_destruere(ra);
    orbem_purgare(&o);
}

/* Review Focus 1: 401 dum fenestra aperta et tactus exspectat */
interior vacuum
_sectio_revocatus_in_fenestra (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
               Volumen* vb;
                 Ficta  fa;
                 Ficta  fb;
    CommunioApplicatio* ca;
    CommunioApplicatio* cb;
          TestaAmbitus  a;
               Finitio  f;
             character  ignota[CXXVIII];
                   i32  mutationes;
                   i32  tactus;
                   i32  k;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    va = volumen_temporarium(piscina, PRAEFIXUM "_ya");
    vb = volumen_temporarium(piscina, PRAEFIXUM "_yb");
    CREDO_NECESSE(va && vb);
    ca = applicationem(&o, &o.notans.v, &fa, va, o.via_a);
    cb = applicationem(&o, &o.notans.v, &fb, vb, o.via_b);
    CREDO_NECESSE(ca && cb);
    ambitum_fictum(&a);
    communio_applicatio_pulsum_parare(ca, &a);
    CREDO_NECESSE(tactus_captus != NIHIL && excitatio_ctx == ca);
    communio_applicatio_incipere(ca);
    communio_applicatio_incipere(cb);
    agere(&o, CCC);
    sprintf(ignota, "%s:nulla", chorda_ut_cstr(volumen_replica(vb),
        piscina));

    /* servus revocat; cliens nondum scit - tactus exspectat, fenestra
     * aperitur, deinde 401 */
    CREDO_NECESSE(communio_apparatum_revocare(o.servus, lit(o.id_a)));
    fa.tactus = ZEPHYRUM;
    tangere("ficta.res", ignota, FALSUM);
    CREDO_AEQUALIS_I32(fa.tactus, II);
    pulsu_excitare(vb, "nulla", &f);
    CREDO_AEQUALIS_I32(f.vocationes, ZEPHYRUM);
    mutationes = fa.mutationes;
    per (k = ZEPHYRUM; k < CC && communio_applicatio_inscripta(ca); k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    CREDO_NECESSE(!communio_applicatio_inscripta(ca));
    /* in ipsa recusatione: fenestra DEFECTUS, tactus FINIS, mutata */
    CREDO_AEQUALIS_I32(f.vocationes, I);
    CREDO_AEQUALIS_I32((i32)f.exitus, (i32)TESTA_EXCITATIO_DEFECTUS);
    CREDO_AEQUALIS_I32(fa.tactus, III);
    CREDO_VERUM(tactus_fuit(&fa, II, COMMUNIO_TACTUS_FINIS, VERUM,
        VERUM));
    CREDO_VERUM(fa.mutationes > mutationes);

    CREDO_GRADUS("post: nullus uncus per D ms");
    mutationes  = fa.mutationes;
    tactus      = fa.tactus;
    agere(&o, D);
    CREDO_AEQUALIS_I32(fa.mutationes, mutationes);
    CREDO_AEQUALIS_I32(fa.tactus, tactus);
    CREDO_AEQUALIS_I32(f.vocationes, I);
    communio_applicationem_claudere(ca);
    communio_applicationem_claudere(cb);
    volumen_claudere(va);
    volumen_claudere(vb);
    orbem_purgare(&o);
}

/* recensio finalis I: uncus mutata incipere (= excitare) vocat INTRA
 * adventum - tractio non bis incipit (cliens in _importare ipse
 * tractionem proximam petit) */
interior vacuum
_sectio_incipere_in_unco (
    CredoContextus* c)
{
                 Orbis  o;
      VeredariusTenens  t;
               Volumen* va;
               Volumen* vb;
                 Ficta  fa;
                 Ficta  fb;
    CommunioApplicatio* ca;
    CommunioApplicatio* cb;
                   i32  tractiones;
                   i32  vacuae;
                   i32  k;

    (vacuum)c;
    CREDO_NECESSE(orbem_parare(&o, piscina, PRAEFIXUM));
    memset(&t, ZEPHYRUM, magnitudo(t));
    t.v.petere     = _tenens_petere;
    t.v.abrumpere  = _tenens_abrumpere;
    t.v.sui        = &t;
    t.fundus       = &o.notans.v;
    va             = volumen_temporarium(piscina, PRAEFIXUM "_za");
    vb             = volumen_temporarium(piscina, PRAEFIXUM "_zb");
    CREDO_NECESSE(va && vb);
    ca = applicationem(&o, &t.v, &fa, va, o.via_a);
    cb = applicationem(&o, &o.notans.v, &fb, vb, o.via_b);
    CREDO_NECESSE(ca && cb);
    /* mora productionis: tractio longa in itinere manet */
    communio_applicatio_moram_ponere(ca, XXV);
    communio_applicatio_incipere(ca);
    communio_applicatio_incipere(cb);
    agere(&o, D);
    fa.incipienda = ca;
    fa.incipere_post_replicam = volumen_replica(vb);
    fa.acta_visa = acta_replicae(va, volumen_replica(vb));
    tractiones = t.tractiones;
    vacuae = communio_applicatio_status(ca).tractiones_vacuae;
    CREDO_NECESSE(actum(vb, "a"));
    communio_applicatio_excitare(cb);
    per (k = ZEPHYRUM; k < D && fa.incepit == ZEPHYRUM; k++)
    {
        (vacuum)reactor_poll(o.reactor, X);
    }
    agere(&o, D);
    CREDO_AEQUALIS_I32(fa.incepit, I);
    /* una tractio nova (proxima longa), nulla tractio vacua ficta */
    CREDO_AEQUALIS_I32(t.tractiones, tractiones + I);
    CREDO_AEQUALIS_I32(communio_applicatio_status(ca).tractiones_vacuae,
        vacuae);

    CREDO_GRADUS("extra uncum excitare adhuc renovat");
    tractiones = t.tractiones;
    communio_applicatio_excitare(ca);
    agere(&o, CC);
    CREDO_AEQUALIS_I32(t.tractiones, tractiones + I);
    communio_applicationem_claudere(ca);
    communio_applicationem_claudere(cb);
    volumen_claudere(va);
    volumen_claudere(vb);
    orbem_purgare(&o);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "advenit, auctor, index servatus", _sectio_advenit, _parare,
        _purgare, NIHIL, NIHIL },
    { "sine tessera, sine veredario", _sectio_sine_tessera, _parare,
        _purgare, NIHIL, NIHIL },
    { "resumptio", _sectio_resumptio, _parare, _purgare, NIHIL, NIHIL },
    { "somnus", _sectio_somnus, _parare, _purgare, NIHIL, NIHIL },
    { "revocatus", _sectio_revocatus, _parare, _purgare, NIHIL, NIHIL },
    { "revocatus per indicem", _sectio_revocatus_per_indicem, _parare,
        _purgare, NIHIL, NIHIL },
    { "inscriptio", _sectio_inscriptio, _parare, _purgare, NIHIL,
        NIHIL },
    { "apparatus novus in itinere", _sectio_apparatus_novus, _parare,
        _purgare, NIHIL, NIHIL },
    { "pulsus eventus", _sectio_pulsus_eventus, _parare, _purgare,
        NIHIL, NIHIL },
    { "tactus", _sectio_tactus, _parare, _purgare, NIHIL, NIHIL },
    { "formae copiatae", _sectio_formae_copiatae, _parare, _purgare,
        NIHIL, NIHIL },
    { "sine uncis", _sectio_sine_uncis, _parare, _purgare, NIHIL,
        NIHIL },
    { "claudere in unco", _sectio_claudere_in_unco, _parare, _purgare,
        NIHIL, NIHIL },
    { "claudere in modis tactus", _sectio_claudere_in_modis, _parare,
        _purgare, NIHIL, NIHIL },
    { "excitatio (tergum)", _sectio_excitatio, _parare, _purgare, NIHIL,
        NIHIL },
    { "revocatus in fenestra", _sectio_revocatus_in_fenestra, _parare,
        _purgare, NIHIL, NIHIL },
    { "incipere in unco", _sectio_incipere_in_unco, _parare, _purgare,
        NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("communio_applicatio", SECTIONES);
}
