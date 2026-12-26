/* probatio_constitutio_acta.c - acta tabulae communis: circuitus,
 * revocatio, progressus separatus, suspensa, versiones veteres,
 * checkpoint, historia loci */
#include "latina.h"
#include "piscina.h"
#include "volumen.h"
#include "constitutio.h"
#include "constitutio_acta.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

nomen structura {
        Constitutio* tabula;
            Volumen* manus;
            Volumen* progressus;
    ConstitutioActa* acta;
} Scaena;

hic_manens constans ConstitutioDeclaratio VALORES[] = {
    { "aura.vis", CONSTITUTIO_FRACTUS, "0.35", "0", "1", NIHIL, NIHIL,
      NIHIL, NIHIL, I, FALSUM },
    { "aura.titulus", CONSTITUTIO_TEXTUS, "Mane", NIHIL, NIHIL, NIHIL,
      NIHIL, NIHIL, NIHIL, I, FALSUM },
    { "aura.dies", CONSTITUTIO_NUMERUS, "0", NIHIL, NIHIL, NIHIL,
      NIHIL, NIHIL, NIHIL, I, VERUM }
};

hic_manens constans ConstitutioDeclaratio CAMPI[] = {
    { "altitudo", CONSTITUTIO_NUMERUS, "8", "1", "40", NIHIL, NIHIL,
      NIHIL, NIHIL, I, FALSUM }
};

hic_manens constans ConstitutioGenusRecordi TURRIS = {
    "aura.turris", NIHIL, NIHIL, CAMPI, I, FALSUM
};

interior chorda
_c (
    constans character* s)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)s;
    c.mensura  = (i32)strlen(s);
    redde c;
}

interior Constitutio*
_tabula (
    Piscina* piscina)
{
    Constitutio* t;

    t = constitutio_creare(piscina);
    CREDO_VERUM(constitutio_modulum_instituere(t, "aura", I, NIHIL));
    CREDO_VERUM(constitutio_valores_declarare(t, "aura", VALORES, III,
        NIHIL));
    CREDO_VERUM(constitutio_genus_declarare(t, "aura", &TURRIS,
        NIHIL));
    redde t;
}

interior ConstitutioActa*
_aperire (
                             Piscina* piscina,
                         Constitutio* t,
                                 i32  stratum,
                             Volumen* volumen,
    constans ConstitutioActaOptiones* optiones)
{
    redde constitutio_acta_aperire(t, stratum, volumen, optiones,
        piscina, NIHIL);
}

interior vacuum
_parare (
    CredoContextus* c)
{
    Scaena* s;

    s              = (Scaena*)piscina_allocare(c->piscina,
        magnitudo(Scaena));
    s->tabula      = _tabula(c->piscina);
    s->manus       = volumen_temporarium(c->piscina, "acta-manus");
    s->progressus  = volumen_temporarium(c->piscina, "acta-ludus");
    s->acta        = _aperire(c->piscina, s->tabula, CONSTITUTIO_MANUS,
        s->manus, NIHIL);
    c->datum       = s;
}

interior vacuum
_purgare (
    CredoContextus* c)
{
    Scaena* s;

    s = (Scaena*)c->datum;
    constitutio_acta_claudere(s->acta);
    constitutio_destruere(s->tabula);
    volumen_claudere(s->manus);
    volumen_claudere(s->progressus);
}

interior b32
_edere_ut (
           Constitutio* t,
                   i32  stratum,
    constans character* additamentum,
    constans character* titulus,
                chorda  valor)
{
    ConstitutioAuctor a;

    a.auctor        = _c("Fran & \"amici\" <100%>");
    a.additamentum  = _c(additamentum);
    a.tempus        = 1798293600000L;
    redde constitutio_ponere(t, stratum, &a, titulus,
        constitutio_valor_crudus(valor), NIHIL);
}

interior b32
_edere (
           Constitutio* t,
    constans character* titulus,
    constans character* valor)
{
    redde _edere_ut(t, CONSTITUTIO_MANUS, "", titulus, _c(valor));
}

interior i32
_ansa (
           Constitutio* t,
    constans character* titulus)
{
    redde constitutio_ansa(t, titulus, CONSTITUTIO_NULLUM, NIHIL);
}

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
    hic_manens constans character* constans TEXTUS[] = {
        "", " ", "%_", "%", "%41", "\n\tx\n", "a\"b<c>&amp;'d",
        "c\xC3\xA6lum", "  spatia  duo  "
    };
             Scaena* s;
        Constitutio* u;
    ConstitutioActa* a;
                Xar* l;
             chorda  ante;
                i32  i;

    s = (Scaena*)c->datum;
    CREDO_NECESSE_NON_NIHIL(s->acta);
    CREDO_GRADUS("textus omnis per acta redit, octeti iidem");
    per (i = ZEPHYRUM; i < (i32)(magnitudo(TEXTUS)
        / magnitudo(TEXTUS[0])); i++)
    {
        CREDO_VERUM(_edere(s->tabula, "aura.titulus", TEXTUS[i]));
        CREDO_CHORDA_AEQUALIS(constitutio_textus(s->tabula,
            _ansa(s->tabula, "aura.titulus")), _c(TEXTUS[i]));
        ante  = constitutio_tabulam_scribere(s->tabula, c->piscina);
        u     = _tabula(c->piscina);
        a     = _aperire(c->piscina, u, CONSTITUTIO_MANUS, s->manus,
            NIHIL);
        CREDO_NECESSE_NON_NIHIL(a);
        CREDO_CHORDA_AEQUALIS(constitutio_tabulam_scribere(u,
            c->piscina), ante);
        constitutio_acta_claudere(a);
        constitutio_destruere(u);
    }

    CREDO_GRADUS("actum fert auctorem, tempus, valorem priorem");
    l = constitutio_acta_enumerare(s->acta, c->piscina);
    CREDO_AEQUALIS_I32(xar_numerus(l), i);
    CREDO_CHORDA_AEQUALIS_LITERIS(((ConstitutioActumNotum*)
        xar_obtinere(l, V))->textus,
        "<actum versio=\"1\" tempus=\"1798293600000\" auctor=\"Fran "
        "%26 %22amici%22 %3C100%25%3E\"><pone titulus=\"aura.titulus\""
        " valor=\"%0A%09x%0A\" prius=\"%2541\" infra=\"Mane\"/>"
        "</actum>");
    CREDO_CHORDA_AEQUALIS_LITERIS(((ConstitutioActumNotum*)
        xar_obtinere(l, V))->auctor, "Fran & \"amici\" <100%>");

    CREDO_GRADUS("recusatum in acta non venit");
    CREDO_FALSUM(_edere(s->tabula, "aura.vis", "7"));
    CREDO_AEQUALIS_I32(constitutio_acta_numerus(s->acta), i);
}

interior vacuum
_sectio_revocare (
    CredoContextus* c)
{
                Scaena* s;
           Constitutio* t;
       ConstitutioGrex* g;
     ConstitutioAuctor  a;
    ConstitutioMutatio  m;
                   Xar* l;
                   i32  vis;

    s    = (Scaena*)c->datum;
    t    = s->tabula;
    vis  = _ansa(t, "aura.vis");
    CREDO_NECESSE_NON_NIHIL(s->acta);

    CREDO_GRADUS("grex unus = gradus unus");
    a.auctor        = _c("Fran");
    a.additamentum  = _c("");
    a.tempus        = I;
    g = constitutio_gregem_incipere(t, CONSTITUTIO_MANUS, &a,
        c->piscina);
    constitutio_grex_ponere(g, "aura.vis",
        constitutio_valor_fractus(0.5f));
    constitutio_grex_recordum_addere(g, "aura.turris", _c("t1"));
    constitutio_grex_campum_ponere(g, _c("t1"), "altitudo",
        constitutio_valor_numerus(XX));
    CREDO_VERUM(constitutio_gregem_committere(g, NIHIL));
    CREDO_VERUM(_edere(t, "aura.vis", "0.75"));
    dum (constitutio_mutatio_proxima(t, &m))
    {
        ;
    }
    CREDO_VERUM(constitutio_acta_revocare(s->acta));
    CREDO_F32_PROXIMUS(constitutio_fractus(t, vis), 0.5f, 0.0f);
    CREDO_VERUM(constitutio_mutatio_proxima(t, &m));
    CREDO_AEQUALIS_I32(m.ansa, vis);
    CREDO_FALSUM(constitutio_mutatio_proxima(t, &m));
    CREDO_VERUM(constitutio_acta_revocare(s->acta));
    CREDO_F32_PROXIMUS(constitutio_fractus(t, vis), 0.35f, 0.0f);
    CREDO_FALSUM(constitutio_recordum_vivit(t, constitutio_recordum(t,
        _c("t1"))));
    CREDO_FALSUM(constitutio_acta_revocare(s->acta));
    CREDO_VERUM(constitutio_acta_reficere(s->acta));
    CREDO_VERUM(constitutio_recordum_vivit(t, constitutio_recordum(t,
        _c("t1"))));
    CREDO_VERUM(constitutio_acta_refici_possunt(s->acta));

    CREDO_GRADUS("historia loci: vivum, relictum, revocatum");
    CREDO_VERUM(_edere(t, "aura.vis", "0.25"));
    CREDO_FALSUM(constitutio_acta_refici_possunt(s->acta));
    CREDO_VERUM(_edere(t, "aura.titulus", "alia"));
    CREDO_VERUM(_edere(t, "aura.vis", "0.125"));
    CREDO_VERUM(constitutio_acta_revocare(s->acta));
    l = constitutio_acta_loci(s->acta, vis, c->piscina);
    CREDO_NECESSE(xar_numerus(l) == IV);
#define NOTA(i) ((ConstitutioMutatioNota*)xar_obtinere(l, i))
    CREDO_CHORDA_AEQUALIS_LITERIS(NOTA(0)->valor, "0.5");
    CREDO_CHORDA_AEQUALIS_LITERIS(NOTA(0)->prius, "0.35");
    CREDO_AEQUALIS_I32((i32)NOTA(0)->actum.status,
        (i32)CONSTITUTIO_ACTUM_VIVUM);
    CREDO_AEQUALIS_I32((i32)NOTA(1)->actum.status,
        (i32)CONSTITUTIO_ACTUM_RELICTUM);
    CREDO_AEQUALIS_I32((i32)NOTA(2)->actum.status,
        (i32)CONSTITUTIO_ACTUM_VIVUM);
    CREDO_AEQUALIS_I32((i32)NOTA(3)->actum.status,
        (i32)CONSTITUTIO_ACTUM_REVOCATUM);
    CREDO_VERUM(constitutio_acta_probare(s->acta, NIHIL));
}

interior vacuum
_sectio_progressus (
    CredoContextus* c)
{
             Scaena* s;
        Constitutio* t;
    ConstitutioActa* ludus;
            Volumen* alius;
                i32  dies;

    s     = (Scaena*)c->datum;
    t     = s->tabula;
    dies  = _ansa(t, "aura.dies");
    ludus  = _aperire(c->piscina, t, CONSTITUTIO_PROGRESSUS,
        s->progressus, NIHIL);
    CREDO_NECESSE_NON_NIHIL(ludus);
    CREDO_GRADUS("editione revocata progressus manet");
    CREDO_VERUM(_edere(t, "aura.vis", "0.5"));
    CREDO_VERUM(_edere_ut(t, CONSTITUTIO_PROGRESSUS, "", "aura.dies",
        _c("12")));
    CREDO_VERUM(constitutio_acta_revocare(s->acta));
    CREDO_AEQUALIS_S32(constitutio_numerus(t, dies), XII);
    CREDO_AEQUALIS_I32(constitutio_acta_numerus(ludus), I);

    CREDO_GRADUS("acta secunda eiusdem strati recusantur");
    CREDO_NIHIL(_aperire(c->piscina, t, CONSTITUTIO_PROGRESSUS,
        s->progressus, NIHIL));

    CREDO_GRADUS("ludus servatus alius");
    constitutio_acta_claudere(ludus);
    CREDO_AEQUALIS_S32(constitutio_numerus(t, dies), ZEPHYRUM);
    alius  = volumen_temporarium(c->piscina, "acta-alius");
    ludus   = _aperire(c->piscina, t, CONSTITUTIO_PROGRESSUS, alius,
        NIHIL);
    CREDO_NECESSE_NON_NIHIL(ludus);
    CREDO_VERUM(_edere_ut(t, CONSTITUTIO_PROGRESSUS, "", "aura.dies",
        _c("3")));
    constitutio_acta_claudere(ludus);
    volumen_claudere(alius);
    ludus = _aperire(c->piscina, t, CONSTITUTIO_PROGRESSUS,
        s->progressus, NIHIL);
    CREDO_AEQUALIS_S32(constitutio_numerus(t, dies), XII);
    constitutio_acta_claudere(ludus);
}

interior b32
_boream_instituere (
    Constitutio* t)
{
    ConstitutioAdditamentum a;

    memset(&a, ZEPHYRUM, magnitudo(a));
    a.titulus = "boreas";
    redde constitutio_additamentum_instituere(t, &a, NIHIL)
        && constitutio_strato_valorem_ponere(t,
            constitutio_stratum_additamenti(t, "boreas", NIHIL),
            "aura.vis", constitutio_valor_fractus(0.9f), NIHIL);
}

interior vacuum
_sectio_suspensa (
    CredoContextus* c)
{
    ConstitutioActaOptiones  optiones;
       ConstitutioSuspensum* p;
                     Scaena* s;
            ConstitutioActa* a;
            ConstitutioGrex* g;
          ConstitutioAuctor  auctor;
                Constitutio* t;
                     chorda  ignotum;
                     chorda  codex;
                        Xar* l;
                        i32  i;
                        i32  vicis;
         constans character* genera[II];

    s = (Scaena*)c->datum;
    t = s->tabula;
    CREDO_NECESSE_NON_NIHIL(s->acta);
    CREDO_VERUM(_boream_instituere(t));
    auctor.auctor        = _c("Fran");
    auctor.additamentum  = _c("");
    auctor.tempus        = I;
    g = constitutio_gregem_incipere(t, CONSTITUTIO_MANUS, &auctor,
        c->piscina);
    constitutio_grex_activare(g, "boreas");
    CREDO_VERUM(constitutio_gregem_committere(g, NIHIL));
    CREDO_VERUM(_edere_ut(t, CONSTITUTIO_MANUS, "boreas",
        "aura.titulus", _c("Hiems")));

    CREDO_GRADUS("actum ex machina futura in eodem volumine");
    constitutio_acta_claudere(s->acta);
    ignotum = _c("<actum versio=\"1\" tempus=\"5\" auctor=\"X\">"
        "<volve titulus=\"aura.vis\"/></actum>");
    CREDO_VERUM(volumen_actum_appendere(s->manus,
        "constitutio-manus/editio", ignotum) > ZEPHYRUM);
    CREDO_VERUM(volumen_actum_appendere(s->manus,
        "constitutio-manus/editio",
        _c("<actum versio=\"9\" tempus=\"6\" auctor=\"X\"/>"))
        > ZEPHYRUM);
    CREDO_VERUM(volumen_actum_appendere(s->manus,
        "constitutio-manus/editio",
        _c("<actum versio=\"1\" tempus=\"7\" auctor=\"X\"><pone "
        "titulus=\"aura.obsoleta\" valor=\"1\"/><pone titulus=\""
        "aura.dies\" valor=\"4\"/></actum>")) > ZEPHYRUM);

    CREDO_GRADUS("sine additamento: IV suspensa, cetera valent");
    constitutio_destruere(t);
    t          = _tabula(c->piscina);
    s->tabula  = t;
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.intervallum = II;
    s->acta = _aperire(c->piscina, t, CONSTITUTIO_MANUS, s->manus,
        &optiones);
    CREDO_NECESSE_NON_NIHIL(s->acta);
    l = constitutio_acta_suspensa(s->acta, c->piscina);
    CREDO_NECESSE(xar_numerus(l) == IV);
    p = (ConstitutioSuspensum*)xar_obtinere(l, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(p->causa,
        "additamentum non adest: boreas");
    p = (ConstitutioSuspensum*)xar_obtinere(l, I);
    CREDO_CHORDA_AEQUALIS_LITERIS(p->causa, "operatio ignota");
    CREDO_CHORDA_AEQUALIS(p->actum, ignotum);
    CREDO_AEQUALIS_I32(p->ordinale, III);
    p = (ConstitutioSuspensum*)xar_obtinere(l, III);
    CREDO_CHORDA_AEQUALIS_LITERIS(p->causa,
        "valor non declaratus: 'aura.obsoleta'");
    CREDO_AEQUALIS_I32(p->operatio, I);
    CREDO_AEQUALIS_S32(constitutio_numerus(t, _ansa(t, "aura.dies")),
        IV);

    CREDO_GRADUS("suspensa per checkpoint et aperturas manent");
    per (i = ZEPHYRUM; i < V; i++)
    {
        CREDO_VERUM(_edere(t, "aura.vis", i & I ? "0.5" : "0.25"));
    }
    CREDO_VERUM(constitutio_acta_revocare(s->acta));
    CREDO_VERUM(constitutio_acta_reficere(s->acta));
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_acta_suspensa(s->acta,
        c->piscina)), IV);
    CREDO_VERUM(constitutio_acta_probare(s->acta, NIHIL));
    per (vicis = ZEPHYRUM; vicis < II; vicis++)
    {
        constitutio_acta_claudere(s->acta);
        s->acta = _aperire(c->piscina, t, CONSTITUTIO_MANUS, s->manus,
            &optiones);
        CREDO_NECESSE_NON_NIHIL(s->acta);
        CREDO_AEQUALIS_I32(xar_numerus(constitutio_acta_suspensa(
            s->acta, c->piscina)), IV);
    }
    CREDO_GRADUS("in volumine octeti acti ignoti iidem");
    genera[ZEPHYRUM]  = "constitutio-manus/editio";
    genera[I]         = NIHIL;
    l = volumen_acta_generum_legere(s->manus, ZEPHYRUM, genera,
        c->piscina);
    CREDO_CHORDA_AEQUALIS(((VolumenActum*)xar_obtinere(l,
        II))->datum, ignotum);

    CREDO_GRADUS("additamento reverso actum eius valet");
    CREDO_VERUM(_boream_instituere(t));
    CREDO_VERUM(constitutio_acta_renovare(s->acta));
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_acta_suspensa(s->acta,
        c->piscina)), III);
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_textus(t, _ansa(t,
        "aura.titulus")), "Hiems");
    codex = constitutio_explicationem_scribere(t, _ansa(t, "aura.vis"),
        c->piscina);
    CREDO_CHORDA_CONTINET(codex, _c("additamentum boreas = 0.9\n"));

    a = s->acta;
    CREDO_VERUM(constitutio_acta_probare(a, NIHIL));
}

/* versio acti 0: <edit nomen= valor=/> sine auctore */
interior b32
_ex_versione_nulla (
     chorda  vetus,
    Piscina* piscina,
     chorda* novus)
{
     character* p;
           i32  n;

    n = (i32)strlen("<actum versio=\"0\"");
    si (vetus.mensura < n)
    {
        redde FALSUM;
    }
    p = (character*)piscina_allocare(piscina, vetus.mensura + CXXVIII);
    novus->mensura = (i32)sprintf(p,
        "<actum versio=\"1\" auctor=\"ignotus\"%.*s",
        (integer)(vetus.mensura - n),
        (constans character*)vetus.datum + n);
    novus->datum = (i8*)p;
    redde VERUM;
}

/* "aura.vis" olim centesimae: "60" -> "0.60" */
interior b32
_ex_centesimis (
     chorda  vetus,
    Piscina* piscina,
     chorda* novus)
{
    f64 v;

    si (!chorda_ut_f64(vetus, &v))
    {
        redde FALSUM;
    }
    *novus = chorda_ex_f64(v / 100.0, IV, piscina);
    redde VERUM;
}

interior vacuum
_sectio_versiones (
    CredoContextus* c)
{
    ConstitutioActiRenovatio  renovatio;
     ConstitutioActaOptiones  optiones;
       ConstitutioDeclaratio  d;
                      Scaena* s;
                 Constitutio* t;
                         Xar* l;

    s = (Scaena*)c->datum;
    constitutio_acta_claudere(s->acta);
    constitutio_destruere(s->tabula);
    CREDO_VERUM(volumen_actum_appendere(s->manus,
        "constitutio-manus/editio",
        _c("<actum versio=\"0\" tempus=\"5\"><pone titulus=\""
        "ventus.fortitudo\" valor=\"60\" prius=\"35\"/></actum>"))
        > ZEPHYRUM);

    CREDO_GRADUS("actum vetus, nomen vetus, valor vetus simul");
    t = constitutio_creare(c->piscina);
    CREDO_VERUM(constitutio_modulum_instituere(t, "aura", II, NIHIL));
    d          = VALORES[ZEPHYRUM];
    d.veteres  = "ventus.fortitudo";
    d.versio   = II;
    CREDO_VERUM(constitutio_valores_declarare(t, "aura", &d, I,
        NIHIL));
    renovatio.versio       = ZEPHYRUM;
    renovatio.renovatio    = _ex_versione_nulla;
    optiones.intervallum   = ZEPHYRUM;
    optiones.renovationes  = &renovatio;
    optiones.renovationum  = I;
    s->tabula              = t;
    s->acta = _aperire(c->piscina, t, CONSTITUTIO_MANUS, s->manus,
        &optiones);
    CREDO_NECESSE_NON_NIHIL(s->acta);
    l = constitutio_acta_suspensa(s->acta, c->piscina);
    CREDO_NECESSE(xar_numerus(l) == I);
    CREDO_VERUM(constitutio_renovationem_ponere(t, "aura.vis", NIHIL,
        I, _ex_centesimis, NIHIL));
    CREDO_VERUM(constitutio_acta_renovare(s->acta));
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_acta_suspensa(s->acta,
        c->piscina)), ZEPHYRUM);
    CREDO_F32_PROXIMUS(constitutio_fractus(t, _ansa(t, "aura.vis")),
        0.6f, 0.0f);

    CREDO_GRADUS("acta nova versionem et nomen novum scribunt");
    CREDO_VERUM(_edere(t, "ventus.fortitudo", "0.7"));
    l = constitutio_acta_enumerare(s->acta, c->piscina);
    CREDO_CHORDA_CONTINET(((ConstitutioActumNotum*)xar_obtinere(l,
        I))->textus, _c("<pone titulus=\"aura.vis\" valor=\"0.7\" "
        "prius=\"0.6\" infra=\"0.35\" v=\"2\"/>"));
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_acta_loci(s->acta,
        _ansa(t, "aura.vis"), c->piscina)), II);
}

interior vacuum
_sectio_declinatio (
    CredoContextus* c)
{
    ConstitutioDeclaratio  d[III];
    ConstitutioDeclinatio* q;
                   Scaena* s;
              Constitutio* t;
                      Xar* l;

    s = (Scaena*)c->datum;
    CREDO_GRADUS("praestitutum inter cursus mutatum sub editione");
    CREDO_VERUM(_edere(s->tabula, "aura.vis", "0.5"));
    CREDO_VERUM(_edere(s->tabula, "aura.vis", "0.6"));
    constitutio_acta_claudere(s->acta);
    constitutio_destruere(s->tabula);
    memcpy(d, VALORES, magnitudo(d));
    d[ZEPHYRUM].praestitutum  = "0.2";
    t                         = constitutio_creare(c->piscina);
    s->tabula                 = t;
    CREDO_VERUM(constitutio_modulum_instituere(t, "aura", I, NIHIL));
    CREDO_VERUM(constitutio_valores_declarare(t, "aura", d, III,
        NIHIL));
    s->acta = _aperire(c->piscina, t, CONSTITUTIO_MANUS, s->manus,
        NIHIL);
    CREDO_NECESSE_NON_NIHIL(s->acta);
    l = constitutio_declinationes(t, CONSTITUTIO_MANUS, c->piscina);
    CREDO_NECESSE(xar_numerus(l) == I);
    q = (ConstitutioDeclinatio*)xar_obtinere(l, ZEPHYRUM);
    CREDO_F32_PROXIMUS(q->tunc.fractus, 0.35f, 0.0f);
    CREDO_F32_PROXIMUS(q->nunc.fractus, 0.2f, 0.0f);
    CREDO_F32_PROXIMUS(q->editus.fractus, 0.6f, 0.0f);
}

#define SECTIO(titulus, functio) \
    { titulus, functio, _parare, _purgare, NIHIL, NIHIL }

hic_manens constans CredoSectio SECTIONES[] = {
    SECTIO("circuitus", _sectio_circuitus),
    SECTIO("revocatio", _sectio_revocare),
    SECTIO("progressus", _sectio_progressus),
    SECTIO("suspensa", _sectio_suspensa),
    SECTIO("versiones", _sectio_versiones),
    SECTIO("declinatio", _sectio_declinatio),
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("constitutio_acta", SECTIONES);
}
