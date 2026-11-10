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
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define PRAEFIXUM "probatio_communio_applicatio"

hic_manens Piscina* piscina;

interior vacuum
_parare (
    CredoContextus* c)
{
    piscina = c->piscina;
    /* T1: eventus pulsus nondum leguntur (T2) */
    (vacuum)veredarius_pulsus_corpus;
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

/* applicatio ficta: volumen suum, mutationes numeratae */
nomen structura {
    Volumen* v;
        i32  mutationes;
} Ficta;

interior vacuum
_mutata (
    vacuum* ctx)
{
    ((Ficta*)ctx)->mutationes++;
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
    formae->thema     = "org.example.ficta";
    formae->clavis    = "ficta.res";
    formae->unus      = "{persona} added an item";
    formae->plures    = "{persona} added {numerus} items";
    formae->mora_s    = CCC;
    formae->mutata    = _mutata;
    formae->replicae  = _replicae;
    formae->ctx       = f;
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

interior vacuum
_sectio_inscriptio (
    CredoContextus* c)
{
                 Orbis  o;
               Volumen* va;
                 Ficta  fa;
    CommunioApplicatio* ca;
                   s32  g;
    constans character* via = "/tmp/" PRAEFIXUM "_inscr";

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

hic_manens constans CredoSectio SECTIONES[] = {
    { "advenit, auctor, index servatus", _sectio_advenit, _parare,
        _purgare, NIHIL, NIHIL },
    { "sine tessera, sine veredario", _sectio_sine_tessera, _parare,
        _purgare, NIHIL, NIHIL },
    { "resumptio", _sectio_resumptio, _parare, _purgare, NIHIL, NIHIL },
    { "somnus", _sectio_somnus, _parare, _purgare, NIHIL, NIHIL },
    { "revocatus", _sectio_revocatus, _parare, _purgare, NIHIL, NIHIL },
    { "inscriptio", _sectio_inscriptio, _parare, _purgare, NIHIL,
        NIHIL },
    { "apparatus novus in itinere", _sectio_apparatus_novus, _parare,
        _purgare, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("communio_applicatio", SECTIONES);
}
