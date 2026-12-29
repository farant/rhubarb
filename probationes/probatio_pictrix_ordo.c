/* probatio_pictrix_ordo.c - ordo transituum quadri (pictrix_ordo.h):
 * metae nominatae, ordo, transitus exstinctus, meta monstrata, nihil
 * ex quadro priore, magnitudo mutata, tempora.
 *
 * Machina MOLLIS petitur. Ubi pictrix corpus non habet, pactum
 * corporis vacui solum probatur. */
#include "latina.h"
#include "piscina.h"
#include "fenestra.h"
#include "pictrix.h"
#include "pictrix_probatio_umbratores.h"
#include "pictrix_ordo.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define FENESTRA_LATA   320u
#define FENESTRA_ALTA   200u
#define COLOR_FUNDI     RGBA(10u, 20u, 30u, 255u)
#define CAPACITAS       (3840u * 2160u)
#define NIGER           RGBA(0u, 0u, 0u, 255u)
#define VACUUS          RGBA(0u, 0u, 0u, 0u)

nomen structura {
            Fenestra* fenestra;
             Pictrix* pictrix;
         PictrixOrdo* ordo;
                 i32* quadrum;      /* relectum */
                 i32  latitudo;
                 i32  altitudo;
    PictrixApparatus  planus;
    PictrixApparatus  additus;
    PictrixApparatus  profundus;
                 i32  x;            /* rectangulum picturae */
                 i32  y;
                 i32  lata;
                 i32  alta;
} Scaena;

/* quod transitus probationis pingit */
nomen structura {
              Scaena* scaena;
    PictrixApparatus* apparatus;
                 f32  color[IV];
                 b32  legit;        /* lectam primam multiplicat */
                 f32  z;
                 i32  vocationes;
                 b32  vacat;
      PictrixTextura  lecta_altera;
                 i32  latitudo;     /* quae transitus vidit */
                 i32  altitudo;
                 i32  metae_latitudo;
                 i32  metae_altitudo;
      PictrixTextura  lecta;
} Opus;

/* umbrator probationis ex lingua umbratorum generatus
 * (probationes/fixa/pictrix/ordinis.umbrator): idem in Direct3D et
 * in Metal */
nomen UmbratorOrdinisPropria Propria;

interior vacuum
_opus_pingere (
    constans PictrixTransitus* t)
{
             Opus* o = (Opus*)t->contextus;
          Propria  propria;
    PictrixPictio  pictio;

    o->vocationes++;
    o->latitudo        = t->latitudo;
    o->altitudo        = t->altitudo;
    o->metae_latitudo  = t->metae_latitudo;
    o->metae_altitudo  = t->metae_altitudo;
    o->lecta           = t->lectae[ZEPHYRUM];
    o->lecta_altera    = t->lectae[I];
    memset(&propria, ZEPHYRUM, magnitudo(propria));
    memcpy(propria.color, o->color, magnitudo(propria.color));
    propria.modus[0] = o->legit ? 1.0f : 0.0f;
    propria.modus[1] = o->z;
    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus        = *o->apparatus;
    pictio.numerus          = III;
    pictio.texturae[0]      = t->lectae[ZEPHYRUM];
    pictio.propria          = &propria;
    pictio.propria_mensura  = (i32)magnitudo(propria);
    (vacuum)pictrix_pingere(t->pictrix, &pictio, I);
}

interior Opus
_opus (
              Scaena* s,
    PictrixApparatus* apparatus,
                 f32  ruber,
                 f32  viridis,
                 f32  caerulus,
                 f32  alpha,
                 b32  legit)
{
    Opus o;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.scaena     = s;
    o.apparatus  = apparatus;
    o.color[0]   = ruber;
    o.color[1]   = viridis;
    o.color[2]   = caerulus;
    o.color[3]   = alpha;
    o.legit      = legit;
    redde o;
}

interior PictrixTransitusDescriptio
_descriptio (
    constans character* titulus,
    constans character* legit,
    constans character* color,
    constans character* profunditas,
                   b32  purgat,
                  Opus* opus)
{
    PictrixTransitusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus               = titulus;
    d.legit[ZEPHYRUM]       = legit;
    d.color                 = color;
    d.profunditas           = profunditas;
    d.colorem_purgat        = purgat;
    d.profunditatem_purgat  = purgat;
    d.purgatio[3]           = 1.0f;
    d.functio               = _opus_pingere;
    d.contextus             = opus;
    redde d;
}

interior PictrixApparatus
_apparatum (
                Scaena* s,
    constans character* titulus,
                   i32  mixtio,
                   i32  profunditas)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus      = titulus;
    d.fons_hlsl    = UMBRATOR_ORDINIS_HLSL;
    d.fons_metal   = UMBRATOR_ORDINIS_METAL;
    d.mixtio       = mixtio;
    d.profunditas  = profunditas;
    d.facies       = PICTRIX_FACIES_AMBAE;
    redde pictrix_apparatum_creare(s->pictrix, &d);
}

/* FALSUM = pictrix hic corpus non habet */
interior b32
_scaenam (
    CredoContextus* c,
            Scaena* s)
{
    FenestraConfiguratio configuratio;
         PictrixOptiones optiones;

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.titulus   = "probatio_pictrix_ordo";
    configuratio.x         = C;
    configuratio.y         = C;
    configuratio.latitudo  = FENESTRA_LATA;
    configuratio.altitudo  = FENESTRA_ALTA;
    configuratio.vexilla   = FENESTRA_RETRO;
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.mollis     = VERUM;
    optiones.vigil      = VERUM;
    optiones.sine_mora  = VERUM;
    s->fenestra         = fenestra_creare(c->piscina, &configuratio);
    si (!s->fenestra)
    {
        redde FALSUM;
    }
    s->pictrix = pictrix_creare(c->piscina, s->fenestra, &optiones);
    si (!s->pictrix)
    {
        fenestra_destruere(s->fenestra);
        s->fenestra = NIHIL;
        redde FALSUM;
    }
    s->quadrum = (i32*)piscina_allocare_ordinatum(c->piscina,
        (memoriae_index)CAPACITAS * magnitudo(i32), VIII);
    s->planus = _apparatum(s, "planus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_NULLA);
    s->additus = _apparatum(s, "additus", PICTRIX_MIXTIO_ADDITA,
        PICTRIX_PROFUNDITAS_NULLA);
    s->profundus = _apparatum(s, "profundus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT);
    s->ordo = pictrix_ordo_creare(c->piscina, s->pictrix, ZEPHYRUM);
    redde s->quadrum && s->ordo && s->planus.ansa != ZEPHYRUM
        && s->additus.ansa != ZEPHYRUM
        && s->profundus.ansa != ZEPHYRUM;
}

interior vacuum
_sine_corpore (
    CredoContextus* c)
{
    CREDO_GRADUS("pictrix hic corpus non habet");
#if defined(_WIN32) || defined(__APPLE__)
    (vacuum)c;
    CREDO_CULPA("pictrix_ordo in Windows et macOS creari debet");
#else
    CREDO_NIHIL(pictrix_ordo_creare(c->piscina, NIHIL, ZEPHYRUM));
#endif
}

interior vacuum
_scaenam_claudere (
    Scaena* s)
{
    character textus[CCLVI];

    pictrix_ordo_destruere(s->ordo);
    pictrix_apparatum_solvere(s->pictrix, s->planus);
    pictrix_apparatum_solvere(s->pictrix, s->additus);
    pictrix_apparatum_solvere(s->pictrix, s->profundus);
    si (pictrix_monitum_legere(s->pictrix, ZEPHYRUM, textus,
        (i32)magnitudo(textus)) > ZEPHYRUM)
    {
        imprimere("monitum vigilis: %s\n", textus);
    }
    si (pictrix_errores(s->pictrix) > ZEPHYRUM)
    {
        imprimere("error usus: %s\n",
            pictrix_error_ultimus(s->pictrix));
    }
    CREDO_AEQUALIS_I32(pictrix_errores(s->pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_monita(s->pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s->pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_destruere(s->pictrix), ZEPHYRUM);
    fenestra_destruere(s->fenestra);
}

/* quadrum unum: purgare, ordinem in rectangulo medio currere,
 * relegere, praesentare */
interior b32
_quadrum (
    Scaena* s)
{
    i32 lata;
    i32 alta;
    b32 bene;

    si (!pictrix_quadrum_incipere(s->pictrix, COLOR_FUNDI))
    {
        redde FALSUM;
    }
    pictrix_magnitudo(s->pictrix, &lata, &alta);
    s->x     = lata / IV;
    s->y     = alta / IV;
    s->lata  = lata / II;
    s->alta  = alta / II;
    bene = pictrix_ordo_currere(s->ordo, s->x, s->y, s->lata, s->alta,
        NIHIL);
    bene = pictrix_quadrum_legere(s->pictrix, s->quadrum, CAPACITAS,
        &s->latitudo, &s->altitudo) && bene;
    redde pictrix_praesentare(s->pictrix) && bene;
}

/* pixelum in medio rectanguli picturae, et unum extra id */
interior i32
_intus (
    constans Scaena* s)
{
    redde s->quadrum[(s->y + s->alta / II) * s->latitudo + s->x
        + s->lata / II];
}

interior i32
_extra (
    constans Scaena* s)
{
    redde s->quadrum[(s->y / II) * s->latitudo + s->x / II];
}

/* quot pixela rectanguli a colore differunt (octetus I licet) */
interior i32
_alieni_intus (
    constans Scaena* s,
                i32  color)
{
    i32 numerus = ZEPHYRUM;
    i32 x;
    i32 y;
    i32 k;
    i32 p;
    s32 d;

    per (y = s->y; y < s->y + s->alta; y++)
    {
        per (x = s->x; x < s->x + s->lata; x++)
        {
            p = s->quadrum[y * s->latitudo + x];
            per (k = ZEPHYRUM; k < XXXII; k += VIII)
            {
                d = (s32)((p >> k) & 0xFFu)
                    - (s32)((color >> k) & 0xFFu);
                si (d > I || d < -I)
                {
                    numerus++;
                    frange;
                }
            }
        }
    }
    redde numerus;
}

/* quot pixela EXTRA rectangulum a fundo differunt */
interior i32
_alieni_extra (
    constans Scaena* s)
{
    i32 numerus = ZEPHYRUM;
    i32 x;
    i32 y;

    per (y = ZEPHYRUM; y < s->altitudo; y++)
    {
        per (x = ZEPHYRUM; x < s->latitudo; x++)
        {
            si (   (x < s->x || x >= s->x + s->lata || y < s->y
                    || y >= s->y + s->alta)
                && s->quadrum[y * s->latitudo + x] != COLOR_FUNDI)
            {
                numerus++;
            }
        }
    }
    redde numerus;
}

interior vacuum
_sectio_vacua (
    CredoContextus* c)
{
    PictrixTransitusDescriptio d;
                PictrixTextura t;

    CREDO_GRADUS("sine ordine omnia quiete negant");
    memset(&d, ZEPHYRUM, magnitudo(d));
    CREDO_NIHIL(pictrix_ordo_creare(c->piscina, NIHIL, ZEPHYRUM));
    pictrix_ordo_destruere(NIHIL);
    CREDO_FALSUM(pictrix_ordo_metam_declarare(NIHIL, "a",
        PICTRIX_META_RGBA8));
    CREDO_FALSUM(pictrix_ordo_transitum_addere(NIHIL, &d));
    CREDO_FALSUM(pictrix_ordo_currere(NIHIL, ZEPHYRUM, ZEPHYRUM, X, X,
        NIHIL));
    CREDO_FALSUM(pictrix_ordo_transitum_ponere(NIHIL, "a", VERUM));
    CREDO_FALSUM(pictrix_ordo_transitus_activus(NIHIL, "a"));
    CREDO_FALSUM(pictrix_ordo_monstrare(NIHIL, NIHIL));
    CREDO_NIHIL(pictrix_ordo_monstrata(NIHIL));
    CREDO_AEQUALIS_I32(pictrix_ordo_transitus(NIHIL), ZEPHYRUM);
    CREDO_NIHIL(pictrix_ordo_transitus_titulus(NIHIL, ZEPHYRUM));
    CREDO_VERUM(pictrix_ordo_transitus_ms(NIHIL, ZEPHYRUM) < 0.0);
    CREDO_AEQUALIS_I32(pictrix_ordo_metae(NIHIL), ZEPHYRUM);
    CREDO_NIHIL(pictrix_ordo_metae_titulus(NIHIL, ZEPHYRUM));
    t = pictrix_ordo_meta(NIHIL, "a");
    CREDO_AEQUALIS_I32(t.ansa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_ordo_cursus(NIHIL), ZEPHYRUM);
}

interior vacuum
_sectio_ordo (
    CredoContextus* c)
{
                        Scaena s;
                          Opus pingit;
                          Opus transfert;
    PictrixTransitusDescriptio d;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    pingit     = _opus(&s, &s.planus, 1.0f, 0.0f, 0.0f, 1.0f, FALSUM);
    transfert  = _opus(&s, &s.planus, 1.0f, 1.0f, 1.0f, 1.0f, VERUM);
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "a",
        PICTRIX_META_RGBA8));
    d = _descriptio("pingit", NIHIL, "a", NIHIL, VERUM, &pingit);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("transfert", "a", PICTRIX_ORDO_FENESTRA, NIHIL,
        FALSUM, &transfert);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));

    CREDO_GRADUS("nomina et numeri");
    CREDO_AEQUALIS_I32(pictrix_ordo_transitus(s.ordo), II);
    CREDO_AEQUALIS_I32(pictrix_ordo_metae(s.ordo), I);
    CREDO_VERUM(strcmp(pictrix_ordo_transitus_titulus(s.ordo, I),
        "transfert") == ZEPHYRUM);
    CREDO_NIHIL(pictrix_ordo_transitus_titulus(s.ordo, II));
    CREDO_VERUM(strcmp(pictrix_ordo_metae_titulus(s.ordo, ZEPHYRUM),
        "a") == ZEPHYRUM);
    CREDO_NIHIL(pictrix_ordo_metae_titulus(s.ordo, I));
    CREDO_VERUM(pictrix_ordo_transitus_activus(s.ordo, "pingit"));
    CREDO_FALSUM(pictrix_ordo_transitus_activus(s.ordo, "ignotus"));
    CREDO_AEQUALIS_I32(pictrix_ordo_meta(s.ordo, "a").ansa, ZEPHYRUM);

    CREDO_GRADUS("meta scribitur, legitur, in rectangulum fenestrae");
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(pingit.vocationes, I);
    CREDO_AEQUALIS_I32(transfert.vocationes, I);
    CREDO_AEQUALIS_I32(pictrix_ordo_cursus(s.ordo), II);
    CREDO_AEQUALIS_I32(pingit.latitudo, s.lata);
    CREDO_AEQUALIS_I32(pingit.altitudo, s.alta);
    CREDO_AEQUALIS_I32(pingit.lecta.ansa, ZEPHYRUM);
    CREDO_VERUM(transfert.lecta.ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(transfert.lecta.ansa,
        pictrix_ordo_meta(s.ordo, "a").ansa);
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(255u, 0u, 0u, 255u)),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(_alieni_extra(&s), ZEPHYRUM);

    CREDO_GRADUS("transitus exstinctus: meta VACUA, non vetus");
    CREDO_VERUM(pictrix_ordo_transitum_ponere(s.ordo, "pingit",
        FALSUM));
    CREDO_FALSUM(pictrix_ordo_transitus_activus(s.ordo, "pingit"));
    CREDO_FALSUM(pictrix_ordo_transitum_ponere(s.ordo, "ignotus",
        FALSUM));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(pingit.vocationes, I);
    CREDO_AEQUALIS_I32(transfert.vocationes, II);
    CREDO_AEQUALIS_I32(_alieni_intus(&s, VACUUS), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_alieni_extra(&s), ZEPHYRUM);

    CREDO_GRADUS("transitus fenestrae exstinctus: fenestra intacta");
    CREDO_VERUM(pictrix_ordo_transitum_ponere(s.ordo, "pingit",
        VERUM));
    CREDO_VERUM(pictrix_ordo_transitum_ponere(s.ordo, "transfert",
        FALSUM));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(pingit.vocationes, II);
    CREDO_AEQUALIS_I32(transfert.vocationes, II);
    CREDO_AEQUALIS_I32(_intus(&s), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_extra(&s), COLOR_FUNDI);
    _scaenam_claudere(&s);
}

interior b32
_opus_vacat (
    constans vacuum* contextus)
{
    redde ((constans Opus*)contextus)->vacat;
}

/* transitus vacans: nec functio vocatur nec meta tangitur; meta quam
 * nemo alius scripsit lectori ansam ZEPHYRAM dat */
interior vacuum
_sectio_vacans (
    CredoContextus* c)
{
                        Scaena s;
                          Opus fundus;
                          Opus super;
                          Opus sola;
                          Opus transfert;
    PictrixTransitusDescriptio d;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    fundus     = _opus(&s, &s.planus, 1.0f, 0.0f, 0.0f, 1.0f, FALSUM);
    super      = _opus(&s, &s.planus, 0.0f, 1.0f, 0.0f, 1.0f, FALSUM);
    sola       = super;
    transfert  = _opus(&s, &s.planus, 1.0f, 1.0f, 1.0f, 1.0f, VERUM);
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "a",
        PICTRIX_META_RGBA8));
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "b",
        PICTRIX_META_RGBA8));
    d = _descriptio("fundus", NIHIL, "a", NIHIL, VERUM, &fundus);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d        = _descriptio("super", NIHIL, "a", NIHIL, FALSUM, &super);
    d.vacat  = _opus_vacat;
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d        = _descriptio("sola", NIHIL, "b", NIHIL, FALSUM, &sola);
    d.vacat  = _opus_vacat;
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("transfert", "a", PICTRIX_ORDO_FENESTRA, NIHIL,
        FALSUM, &transfert);
    d.legit[I] = "b";
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));

    CREDO_GRADUS("non vacant: ut ceteri currunt");
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(super.vocationes, I);
    CREDO_AEQUALIS_I32(pictrix_ordo_cursus(s.ordo), IV);
    CREDO_VERUM(transfert.lecta_altera.ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(0u, 255u, 0u, 255u)),
        ZEPHYRUM);

    CREDO_GRADUS("vacant: pictura prioris manet, meta sola non datur");
    super.vacat  = VERUM;
    sola.vacat   = VERUM;
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(super.vocationes, I);
    CREDO_AEQUALIS_I32(sola.vocationes, I);
    CREDO_AEQUALIS_I32(pictrix_ordo_cursus(s.ordo), VI);
    CREDO_VERUM(transfert.lecta.ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(transfert.lecta_altera.ansa, ZEPHYRUM);
    CREDO_VERUM(pictrix_ordo_transitus_ms(s.ordo, I) < 0.0);
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(255u, 0u, 0u, 255u)),
        ZEPHYRUM);

    CREDO_GRADUS("iterum currunt");
    super.vacat  = FALSUM;
    sola.vacat   = FALSUM;
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(super.vocationes, II);
    CREDO_VERUM(transfert.lecta_altera.ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(0u, 255u, 0u, 255u)),
        ZEPHYRUM);
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_nihil_vetus (
    CredoContextus* c)
{
                        Scaena s;
                          Opus addit;
                          Opus iterum;
                          Opus transfert;
    PictrixTransitusDescriptio d;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    addit      = _opus(&s, &s.additus, 0.25f, 0.0f, 0.0f, 1.0f, FALSUM);
    iterum     = addit;
    transfert  = _opus(&s, &s.planus, 1.0f, 1.0f, 1.0f, 1.0f, VERUM);
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "summa",
        PICTRIX_META_RGBA8));
    /* neuter purgat: ordo ipse ante primum purgat */
    d = _descriptio("addit", NIHIL, "summa", NIHIL, FALSUM, &addit);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("iterum", NIHIL, "summa", NIHIL, FALSUM, &iterum);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("transfert", "summa", PICTRIX_ORDO_FENESTRA, NIHIL,
        FALSUM, &transfert);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));

    CREDO_GRADUS("intra quadrum additur: 0.25 + 0.25");
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(128u, 0u, 0u, 255u)),
        ZEPHYRUM);

    CREDO_GRADUS("quadrum sequens a vacuo incipit, non a priore");
    CREDO_NECESSE(_quadrum(&s));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(128u, 0u, 0u, 255u)),
        ZEPHYRUM);

    CREDO_GRADUS("uno exstincto dimidium manet");
    CREDO_VERUM(pictrix_ordo_transitum_ponere(s.ordo, "addit",
        FALSUM));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(64u, 0u, 0u, 255u)),
        ZEPHYRUM);
    _scaenam_claudere(&s);
}

/* profunditas quoque: transitus qui eam non purgat a vacua incipit */
interior vacuum
_sectio_profunditas_vetus (
    CredoContextus* c)
{
                        Scaena s;
                          Opus pingit;
                          Opus transfert;
    PictrixTransitusDescriptio d;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    pingit     = _opus(&s, &s.profundus, 1.0f, 0.0f, 0.0f, 1.0f,
        FALSUM);
    pingit.z   = 0.5f;
    transfert  = _opus(&s, &s.planus, 1.0f, 1.0f, 1.0f, 1.0f, VERUM);
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "a",
        PICTRIX_META_RGBA8));
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "profunditas",
        PICTRIX_META_PROFUNDITAS));
    d = _descriptio("pingit", NIHIL, "a", "profunditas", FALSUM,
        &pingit);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("transfert", "a", PICTRIX_ORDO_FENESTRA, NIHIL,
        FALSUM, &transfert);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));

    CREDO_GRADUS("quadrum primum prope pingit");
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(255u, 0u, 0u, 255u)),
        ZEPHYRUM);

    CREDO_GRADUS("quadrum sequens longius pingit: prior non tegit");
    pingit.z                = 0.25f;
    pingit.color[ZEPHYRUM]  = 0.0f;
    pingit.color[I]         = 1.0f;
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(0u, 255u, 0u, 255u)),
        ZEPHYRUM);
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_monstrare (
    CredoContextus* c)
{
                        Scaena s;
                          Opus viridis;
                          Opus lux;
                          Opus finalis;
    PictrixTransitusDescriptio d;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    viridis  = _opus(&s, &s.planus, 0.0f, 1.0f, 0.0f, 1.0f, FALSUM);
    /* lux linearis 0.5 supra I multiplicata non est: 0.5 -> 188 */
    lux      = _opus(&s, &s.profundus, 0.5f, 0.5f, 0.5f, 1.0f, FALSUM);
    lux.z    = 0.25f;
    finalis  = _opus(&s, &s.planus, 1.0f, 0.0f, 0.0f, 1.0f, FALSUM);
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "octeti",
        PICTRIX_META_RGBA8));
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "lux",
        PICTRIX_META_RGBA16F));
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "profunditas",
        PICTRIX_META_PROFUNDITAS));
    d = _descriptio("viridis", NIHIL, "octeti", NIHIL, VERUM,
        &viridis);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("lux", NIHIL, "lux", "profunditas", VERUM, &lux);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("finalis", NIHIL, PICTRIX_ORDO_FENESTRA, NIHIL,
        FALSUM, &finalis);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));

    CREDO_GRADUS("pictura finalis");
    CREDO_NIHIL(pictrix_ordo_monstrata(s.ordo));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(255u, 0u, 0u, 255u)),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(finalis.vocationes, I);

    CREDO_GRADUS("meta RGBA8 monstrata; transitus fenestrae quiescit");
    CREDO_VERUM(pictrix_ordo_monstrare(s.ordo, "octeti"));
    CREDO_VERUM(strcmp(pictrix_ordo_monstrata(s.ordo), "octeti")
        == ZEPHYRUM);
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(0u, 255u, 0u, 255u)),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(_alieni_extra(&s), ZEPHYRUM);
    CREDO_AEQUALIS_I32(finalis.vocationes, I);
    CREDO_AEQUALIS_I32(viridis.vocationes, II);

    CREDO_GRADUS("canales coloris non permutantur");
    viridis.color[0] = 1.0f;
    viridis.color[1] = 0.25f;
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(255u, 64u, 0u, 255u)),
        ZEPHYRUM);
    viridis.color[0] = 0.0f;
    viridis.color[1] = 1.0f;

    CREDO_GRADUS("lux linearis in colores schirmi versa");
    CREDO_VERUM(pictrix_ordo_monstrare(s.ordo, "lux"));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s,
        RGBA(188u, 188u, 188u, 255u)), ZEPHYRUM);

    /* sub limine 0.0031308 pars recta valet: 0.003 * 12.92 * 255
     * = 9.9 (constans prava, ut 10, 7.6 daret) */
    CREDO_GRADUS("lux obscura: pars recta conversionis, 0.003 -> 10");
    lux.color[0] = 0.003f;
    lux.color[1] = 0.003f;
    lux.color[2] = 0.003f;
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(10u, 10u, 10u, 255u)),
        ZEPHYRUM);
    lux.color[0] = 0.5f;
    lux.color[1] = 0.5f;
    lux.color[2] = 0.5f;

    CREDO_GRADUS("profunditas ut cinereum: 0.25 ^ 0.35 = 0.616");
    CREDO_VERUM(pictrix_ordo_monstrare(s.ordo, "profunditas"));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s,
        RGBA(157u, 157u, 157u, 255u)), ZEPHYRUM);

    CREDO_GRADUS("meta cuius scriptor exstinctus est nigra monstratur");
    CREDO_VERUM(pictrix_ordo_transitum_ponere(s.ordo, "lux", FALSUM));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, NIGER), ZEPHYRUM);
    CREDO_VERUM(pictrix_ordo_monstrare(s.ordo, "lux"));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, NIGER), ZEPHYRUM);

    CREDO_GRADUS("meta ignota nihil mutat; NIHIL ad finalem redit");
    CREDO_FALSUM(pictrix_ordo_monstrare(s.ordo, "ignota"));
    CREDO_VERUM(strcmp(pictrix_ordo_monstrata(s.ordo), "lux")
        == ZEPHYRUM);
    CREDO_VERUM(pictrix_ordo_monstrare(s.ordo, NIHIL));
    CREDO_NIHIL(pictrix_ordo_monstrata(s.ordo));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(255u, 0u, 0u, 255u)),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(finalis.vocationes, II);
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_declarationes (
    CredoContextus* c)
{
                        Scaena s;
                          Opus opus;
    PictrixTransitusDescriptio d;
                     character titulus[VIII];
                           i32 k;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    opus = _opus(&s, &s.planus, 1.0f, 1.0f, 1.0f, 1.0f, FALSUM);

    CREDO_GRADUS("metae pravae negantur");
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "color",
        PICTRIX_META_RGBA16F));
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "profunditas",
        PICTRIX_META_PROFUNDITAS));
    CREDO_FALSUM(pictrix_ordo_metam_declarare(s.ordo, "color",
        PICTRIX_META_RGBA8));
    CREDO_FALSUM(pictrix_ordo_metam_declarare(s.ordo, "",
        PICTRIX_META_RGBA8));
    CREDO_FALSUM(pictrix_ordo_metam_declarare(s.ordo, NIHIL,
        PICTRIX_META_RGBA8));
    CREDO_FALSUM(pictrix_ordo_metam_declarare(s.ordo,
        PICTRIX_ORDO_FENESTRA, PICTRIX_META_RGBA8));
    CREDO_FALSUM(pictrix_ordo_metam_declarare(s.ordo,
        "titulus_qui_triginta_duas_literas_excedit",
        PICTRIX_META_RGBA8));
    CREDO_FALSUM(pictrix_ordo_metam_declarare(s.ordo, "forma", XCIX));
    CREDO_AEQUALIS_I32(pictrix_ordo_metae(s.ordo), II);

    CREDO_GRADUS("transitus pravi negantur");
    d = _descriptio("ignotam", NIHIL, "ignota", NIHIL, VERUM, &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("ignotam_legit", "ignota", "color", NIHIL, VERUM,
        &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("se_legit", "color", "color", NIHIL, VERUM, &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("profundum_legit", "profunditas", "color",
        "profunditas", VERUM, &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("color_ut_profunditas", NIHIL, NIHIL, "color",
        VERUM, &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("profunditas_ut_color", NIHIL, "profunditas",
        NIHIL, VERUM, &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("nihil_scribit", "color", NIHIL, NIHIL, VERUM,
        &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("fenestra_profunda", NIHIL, NIHIL,
        PICTRIX_ORDO_FENESTRA, VERUM, &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("fenestra_cum_profunditate", NIHIL,
        PICTRIX_ORDO_FENESTRA, "profunditas", VERUM, &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("fenestram_legit", PICTRIX_ORDO_FENESTRA, "color",
        NIHIL, VERUM, &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("sine_functione", NIHIL, "color", NIHIL, VERUM,
        &opus);
    d.functio = NIHIL;
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio(NIHIL, NIHIL, "color", NIHIL, VERUM, &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, NIHIL));
    CREDO_AEQUALIS_I32(pictrix_ordo_transitus(s.ordo), ZEPHYRUM);

    CREDO_GRADUS("titulus bis et tabula plena negantur");
    d = _descriptio("profunditas_sola", NIHIL, NIHIL, "profunditas",
        VERUM, &opus);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    per (k = I; k < PICTRIX_ORDO_TRANSITUS_MAXIMI; k++)
    {
        sprintf(titulus, "t%u", (insignatus)k);
        d = _descriptio(titulus, NIHIL, "color", NIHIL, VERUM, &opus);
        CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    }
    d = _descriptio("nimius", NIHIL, "color", NIHIL, VERUM, &opus);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    CREDO_AEQUALIS_I32(pictrix_ordo_transitus(s.ordo),
        PICTRIX_ORDO_TRANSITUS_MAXIMI);
    per (k = II; k < PICTRIX_ORDO_METAE_MAXIMAE; k++)
    {
        sprintf(titulus, "m%u", (insignatus)k);
        CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, titulus,
            PICTRIX_META_RGBA8));
    }
    CREDO_FALSUM(pictrix_ordo_metam_declarare(s.ordo, "nimia",
        PICTRIX_META_RGBA8));

    CREDO_GRADUS("loci horologii non sufficiunt: ordo non creatur");
    CREDO_NIHIL(pictrix_ordo_creare(c->piscina, s.pictrix,
        PICTRIX_HOROLOGIA - PICTRIX_ORDO_TRANSITUS_MAXIMI));
    CREDO_NIHIL(pictrix_ordo_creare(NIHIL, s.pictrix, ZEPHYRUM));
    /* ordo plenus currit sine errore */
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(opus.vocationes,
        PICTRIX_ORDO_TRANSITUS_MAXIMI);
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_magnitudo (
    CredoContextus* c)
{
                        Scaena s;
                          Opus pingit;
                          Opus transfert;
    PictrixTransitusDescriptio d;
                PictrixTextura prima;
                           i32 vivae;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    pingit     = _opus(&s, &s.planus, 0.0f, 0.0f, 1.0f, 1.0f, FALSUM);
    transfert  = _opus(&s, &s.planus, 1.0f, 1.0f, 1.0f, 1.0f, VERUM);
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "a",
        PICTRIX_META_RGBA8));
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "profunditas",
        PICTRIX_META_PROFUNDITAS));
    d = _descriptio("pingit", NIHIL, "a", "profunditas", VERUM,
        &pingit);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("transfert", "a", PICTRIX_ORDO_FENESTRA, NIHIL,
        FALSUM, &transfert);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));

    CREDO_GRADUS("metae cum magnitudine picturae creantur");
    CREDO_NECESSE(_quadrum(&s));
    prima = pictrix_ordo_meta(s.ordo, "a");
    vivae = pictrix_res_vivae(s.pictrix);
    CREDO_VERUM(prima.ansa != ZEPHYRUM);
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(pictrix_ordo_meta(s.ordo, "a").ansa,
        prima.ansa);

    CREDO_GRADUS("magnitudo alia: metae novae, numerus rerum idem");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_ordo_currere(s.ordo, ZEPHYRUM, ZEPHYRUM,
        XXIV, XVI, NIHIL));
    CREDO_AEQUALIS_I32(pingit.latitudo, XXIV);
    CREDO_AEQUALIS_I32(pingit.altitudo, XVI);
    CREDO_VERUM(pictrix_ordo_meta(s.ordo, "a").ansa != prima.ansa);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), vivae);
    CREDO_NECESSE(pictrix_quadrum_legere(s.pictrix, s.quadrum,
        CAPACITAS, &s.latitudo, &s.altitudo));
    CREDO_AEQUALIS_I32(s.quadrum[ZEPHYRUM], RGBA(0u, 0u, 255u, 255u));
    CREDO_AEQUALIS_I32(s.quadrum[XV * s.latitudo + XXIII],
        RGBA(0u, 0u, 255u, 255u));
    CREDO_AEQUALIS_I32(s.quadrum[XV * s.latitudo + XXIV],
        COLOR_FUNDI);
    CREDO_AEQUALIS_I32(s.quadrum[XVI * s.latitudo + XXIII],
        COLOR_FUNDI);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("rectangulum vacuum negatur, nihil currit");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_FALSUM(pictrix_ordo_currere(s.ordo, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM, XVI, NIHIL));
    CREDO_FALSUM(pictrix_ordo_currere(s.ordo, ZEPHYRUM, ZEPHYRUM,
        XVI, ZEPHYRUM, NIHIL));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pingit.vocationes, III);

    CREDO_GRADUS("meta post cursum declarata: omnes iterum creantur");
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "nova",
        PICTRIX_META_RGBA16F));
    CREDO_AEQUALIS_I32(pictrix_ordo_meta(s.ordo, "a").ansa, ZEPHYRUM);
    CREDO_NECESSE(_quadrum(&s));
    CREDO_VERUM(pictrix_ordo_meta(s.ordo, "nova").ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), vivae + I);
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(0u, 0u, 255u, 255u)),
        ZEPHYRUM);
    _scaenam_claudere(&s);
}

/* meta mensurae fixae (tabula umbrarum): picturam non sequitur */
interior vacuum
_sectio_fixa (
    CredoContextus* c)
{
                        Scaena s;
                          Opus pingit;
                          Opus transfert;
    PictrixTransitusDescriptio d;
                PictrixTextura prima;
                PictrixTextura mensor;
                PictrixTextura nulla;
                           i32 vivae;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    nulla.ansa  = ZEPHYRUM;
    pingit      = _opus(&s, &s.planus, 0.0f, 1.0f, 0.0f, 1.0f, FALSUM);
    transfert   = _opus(&s, &s.planus, 1.0f, 1.0f, 1.0f, 1.0f, VERUM);

    CREDO_GRADUS("declarationes pravae negantur");
    CREDO_FALSUM(pictrix_ordo_metam_fixam_declarare(s.ordo, "nulla",
        PICTRIX_META_RGBA8, ZEPHYRUM, XXXII));
    CREDO_FALSUM(pictrix_ordo_metam_fixam_declarare(s.ordo, "nulla",
        PICTRIX_META_RGBA8, LXIV, ZEPHYRUM));
    CREDO_FALSUM(pictrix_ordo_metam_fixam_declarare(NIHIL, "nulla",
        PICTRIX_META_RGBA8, LXIV, XXXII));
    CREDO_AEQUALIS_I32(pictrix_ordo_metae(s.ordo), ZEPHYRUM);
    CREDO_VERUM(pictrix_ordo_metam_fixam_declarare(s.ordo, "tabula",
        PICTRIX_META_RGBA8, LXIV, XXXII));
    CREDO_FALSUM(pictrix_ordo_metam_fixam_declarare(s.ordo, "tabula",
        PICTRIX_META_RGBA8, LXIV, XXXII));
    CREDO_VERUM(pictrix_ordo_metam_fixam_declarare(s.ordo, "alta",
        PICTRIX_META_PROFUNDITAS, LXIV, XXXII));
    CREDO_VERUM(pictrix_ordo_metam_fixam_declarare(s.ordo, "angusta",
        PICTRIX_META_PROFUNDITAS, XXXII, XXXII));
    CREDO_VERUM(pictrix_ordo_metam_fixam_declarare(s.ordo, "brevis",
        PICTRIX_META_PROFUNDITAS, LXIV, XVI));
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "picturae",
        PICTRIX_META_PROFUNDITAS));

    CREDO_GRADUS("color et profunditas mensurae diversae negantur");
    d = _descriptio("malus", NIHIL, "tabula", "angusta", VERUM,
        &pingit);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("malus", NIHIL, "tabula", "brevis", VERUM,
        &pingit);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("malus", NIHIL, "tabula", "picturae", VERUM,
        &pingit);
    CREDO_FALSUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    CREDO_AEQUALIS_I32(pictrix_ordo_transitus(s.ordo), ZEPHYRUM);
    d = _descriptio("pingit", NIHIL, "tabula", "alta", VERUM,
        &pingit);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("transfert", "tabula", PICTRIX_ORDO_FENESTRA,
        NIHIL, FALSUM, &transfert);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));

    CREDO_GRADUS("transitus mensuram METAE videt, non picturae");
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(pingit.metae_latitudo, LXIV);
    CREDO_AEQUALIS_I32(pingit.metae_altitudo, XXXII);
    CREDO_AEQUALIS_I32(pingit.latitudo, s.lata);
    CREDO_AEQUALIS_I32(pingit.altitudo, s.alta);
    CREDO_AEQUALIS_I32(transfert.metae_latitudo, s.lata);
    CREDO_AEQUALIS_I32(transfert.metae_altitudo, s.alta);
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(0u, 255u, 0u, 255u)),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(_alieni_extra(&s), ZEPHYRUM);

    CREDO_GRADUS("monstrata in rectangulum picturae extenditur");
    CREDO_VERUM(pictrix_ordo_monstrare(s.ordo, "tabula"));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_AEQUALIS_I32(_alieni_intus(&s, RGBA(0u, 255u, 0u, 255u)),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(_alieni_extra(&s), ZEPHYRUM);
    CREDO_VERUM(pictrix_ordo_monstrare(s.ordo, NIHIL));

    /* pictrix metam coloris cum profunditate alterius mensurae
     * negat: sic mensura VERA metae probatur */
    CREDO_GRADUS("meta re vera mensurae declaratae creata est");
    mensor = pictrix_metam_creare(s.pictrix, "mensor", LXIV, XXXII,
        PICTRIX_META_PROFUNDITAS);
    CREDO_NECESSE(mensor.ansa != ZEPHYRUM);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix,
        pictrix_ordo_meta(s.ordo, "tabula"), mensor, NIHIL, FALSUM));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, nulla, nulla, NIHIL,
        FALSUM));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), ZEPHYRUM);

    CREDO_GRADUS("pictura alia: mensura fixa manet");
    prima = pictrix_ordo_meta(s.ordo, "tabula");
    vivae = pictrix_res_vivae(s.pictrix);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_ordo_currere(s.ordo, ZEPHYRUM, ZEPHYRUM,
        XXIV, XVI, NIHIL));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pingit.metae_latitudo, LXIV);
    CREDO_AEQUALIS_I32(pingit.metae_altitudo, XXXII);
    CREDO_AEQUALIS_I32(pingit.latitudo, XXIV);
    CREDO_AEQUALIS_I32(transfert.metae_latitudo, XXIV);
    CREDO_AEQUALIS_I32(transfert.metae_altitudo, XVI);
    CREDO_VERUM(prima.ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), vivae);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix,
        pictrix_ordo_meta(s.ordo, "tabula"), mensor, NIHIL, FALSUM));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, nulla, nulla, NIHIL,
        FALSUM));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), ZEPHYRUM);
    pictrix_texturam_solvere(s.pictrix, mensor);
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_tempora (
    CredoContextus* c)
{
                        Scaena s;
                          Opus pingit;
                          Opus transfert;
    PictrixTransitusDescriptio d;
                           i32 k;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    pingit     = _opus(&s, &s.planus, 0.0f, 0.0f, 1.0f, 1.0f, FALSUM);
    transfert  = _opus(&s, &s.planus, 1.0f, 1.0f, 1.0f, 1.0f, VERUM);
    CREDO_VERUM(pictrix_ordo_metam_declarare(s.ordo, "a",
        PICTRIX_META_RGBA8));
    d = _descriptio("pingit", NIHIL, "a", NIHIL, VERUM, &pingit);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));
    d = _descriptio("transfert", "a", PICTRIX_ORDO_FENESTRA, NIHIL,
        FALSUM, &transfert);
    CREDO_VERUM(pictrix_ordo_transitum_addere(s.ordo, &d));

    CREDO_GRADUS("ante cursum tempus nullum");
    CREDO_VERUM(pictrix_ordo_transitus_ms(s.ordo, ZEPHYRUM) < 0.0);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        CREDO_NECESSE(_quadrum(&s));
    }
    CREDO_GRADUS("post aliquot quadra uterque transitus tempus habet");
    CREDO_VERUM(pictrix_ordo_transitus_ms(s.ordo, ZEPHYRUM) >= 0.0);
    CREDO_VERUM(pictrix_ordo_transitus_ms(s.ordo, I) >= 0.0);
    CREDO_VERUM(pictrix_ordo_transitus_ms(s.ordo, II) < 0.0);

    CREDO_GRADUS("transitus exstinctus tempus non habet");
    CREDO_VERUM(pictrix_ordo_transitum_ponere(s.ordo, "pingit",
        FALSUM));
    CREDO_NECESSE(_quadrum(&s));
    CREDO_VERUM(pictrix_ordo_transitus_ms(s.ordo, ZEPHYRUM) < 0.0);
    CREDO_VERUM(pictrix_ordo_transitus_ms(s.ordo, I) >= 0.0);
    _scaenam_claudere(&s);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vacua", _sectio_vacua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ordo", _sectio_ordo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vacans", _sectio_vacans, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nihil_vetus", _sectio_nihil_vetus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "profunditas_vetus", _sectio_profunditas_vetus, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "monstrare", _sectio_monstrare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "declarationes", _sectio_declarationes, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "magnitudo", _sectio_magnitudo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fixa", _sectio_fixa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempora", _sectio_tempora, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("pictrix_ordo", SECTIONES);
}
