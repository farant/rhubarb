/* probatio_constitutio_lectio.c - plagulae STML: canon, vitia cum
 * linea, additamentum vitiatum tabulam non tangit, omnia elementa */
#include "latina.h"
#include "piscina.h"
#include "constitutio.h"
#include "constitutio_lectio.h"
#include "credo.h"
#include <string.h>

#define MODULUS \
    "<modulus titulus=\"aura\" versio=\"2\">" \
    "<declaratio titulus=\"aura.vis\" genus=\"numerus\"" \
    " praestitutum=\"3\" minimum=\"0\" maximum=\"9\"/>" \
    "<genus titulus=\"aura.turris\"><declaratio titulus=\"altitudo\"" \
    " genus=\"numerus\" praestitutum=\"8\"/></genus></modulus>"

interior chorda
_c (
    constans character* s)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)s;
    c.mensura  = (i32)strlen(s);
    redde c;
}

interior chorda
_nuntius (
    Xar* vitia,
    i32  i)
{
    redde i < xar_numerus(vitia) ? *(chorda*)xar_obtinere(vitia, i)
        : _c("");
}

/* unam plagulam in tabula cum modulo; vitium primum */
interior chorda
_onerare (
        CredoContextus* c,
           Constitutio* t,
    constans character* textus)
{
    ConstitutioPlagula  p;
                   Xar* vitia;

    p.via     = "x.stml";
    p.textus  = _c(textus);
    (vacuum)constitutio_plagulas_instituere(t, &p, I, c->piscina,
        &vitia, NIHIL);
    redde _nuntius(vitia, ZEPHYRUM);
}

interior vacuum
_sectio_omnia (
    CredoContextus* c)
{
         ConstitutioGrex* g;
             Constitutio* t;
       ConstitutioAuctor  a;
                     i32  gen;
                     i32  altitudo;

    t = constitutio_creare(c->piscina);
    CREDO_CHORDA_VACUA(_onerare(c, t, MODULUS));
    gen = constitutio_stratum_generatoris(t, "aura", NIHIL);
    CREDO_VERUM(constitutio_strato_recordum_addere(t, gen,
        "aura.turris", _c("aura:r:1"), NIHIL) != ZEPHYRUM);
    CREDO_VERUM(constitutio_strato_recordum_addere(t, gen,
        "aura.turris", _c("aura:r:2"), NIHIL) != ZEPHYRUM);
    CREDO_CHORDA_VACUA(_onerare(c, t,
        "<additamentum titulus=\"nix\"><postulatum titulus=\"aura\""
        " versio=\"2\"/><pone titulus=\"aura.vis\" valor=\"7\"/>"
        "<recordum genus=\"aura.turris\" id=\"nix.a\"/>"
        "<muta genus=\"aura.turris\" id=\"aura:r:1\"><pone"
        " titulus=\"altitudo\" valor=\"11\"/></muta>"
        "<remove genus=\"aura.turris\" id=\"aura:r:2\"/>"
        "</additamentum>"));
    a.auctor        = _c("Fran");
    a.additamentum  = _c("");
    a.tempus        = I;
    g = constitutio_gregem_incipere(t, CONSTITUTIO_MANUS, &a,
        c->piscina);
    constitutio_grex_activare(g, "nix");
    CREDO_VERUM(constitutio_gregem_committere(g, NIHIL));
    altitudo = constitutio_campus(t, constitutio_genus(t,
        "aura.turris", NIHIL), "altitudo", CONSTITUTIO_NUMERUS, NIHIL);
    CREDO_AEQUALIS_S32(constitutio_numerus(t, constitutio_ansa(t,
        "aura.vis", CONSTITUTIO_NUMERUS, NIHIL)), VII);
    CREDO_AEQUALIS_S32(constitutio_numerus(t, constitutio_campi_ansa(t,
        constitutio_recordum(t, _c("aura:r:1")), altitudo)), XI);
    CREDO_FALSUM(constitutio_recordum_vivit(t, constitutio_recordum(t,
        _c("aura:r:2"))));
    CREDO_VERUM(constitutio_recordum_vivit(t, constitutio_recordum(t,
        _c("nix.a"))));
    constitutio_destruere(t);
}

interior vacuum
_sectio_vitia (
    CredoContextus* c)
{
    ConstitutioStatusAdditamenti* s;
                     Constitutio* t;
                          chorda  ante;
                             Xar* l;

    t = constitutio_creare(c->piscina);
    CREDO_CHORDA_VACUA(_onerare(c, t, MODULUS));
    ante = constitutio_tabulam_scribere(t, c->piscina);

    CREDO_GRADUS("forma mala: nihil instituitur, linea nominatur");
    CREDO_CHORDA_NON_VACUA(_onerare(c, t, "<additamentum titulus="));
    CREDO_CHORDA_AEQUALIS_LITERIS(_onerare(c, t,
        "<pone titulus=\"aura.vis\" valor=\"1\"/>"),
        "x.stml:1: radix nec modulus nec additamentum est");
    CREDO_CHORDA_INCIPIT(_onerare(c, t,
        "<additamentum titulus=\"a\">\n<ponne titulus=\"aura.vis\""
        " valor=\"1\"/></additamentum>"), _c("x.stml:"));
    CREDO_CHORDA_NON_VACUA(_onerare(c, t,
        "<additamentum titulus=\"a\"><pone valor=\"1\"/>"
        "</additamentum>"));
    CREDO_CHORDA_NON_VACUA(_onerare(c, t,
        "<modulus titulus=\"m\"><pone titulus=\"aura.vis\""
        " valor=\"1\"/></modulus>"));
    CREDO_CHORDA_CONTINET(_onerare(c, t, MODULUS),
        _c("possessor iam adest: aura"));
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_ordo_additamentorum(t,
        c->piscina)), ZEPHYRUM);

    CREDO_GRADUS("dictum malum: institutum sed vitiatum");
    CREDO_CHORDA_AEQUALIS_LITERIS(_onerare(c, t,
        "<additamentum titulus=\"malum\">\n"
        "<pone titulus=\"aura.vis\" valor=\"5\"/>\n"
        "<pone titulus=\"aura.vis\" valor=\"50\"/>\n"
        "</additamentum>"),
        "x.stml:3: aura.vis: valor 50 extra fines [0, 9]");
    l = constitutio_ordo_additamentorum(t, c->piscina);
    CREDO_NECESSE(xar_numerus(l) == I);
    s = (ConstitutioStatusAdditamenti*)xar_obtinere(l, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(s->causa, _c("extra fines [0, 9]"));
    CREDO_CHORDA_NON_VACUA(_onerare(c, t,
        "<additamentum titulus=\"furtum\"><declaratio"
        " titulus=\"aura.nova\" genus=\"numerus\" praestitutum=\"1\"/>"
        "</additamentum>"));
    CREDO_CHORDA_AEQUALIS(constitutio_tabulam_scribere(t, c->piscina),
        ante);
    CREDO_VERUM(constitutio_probare(t, NIHIL));
    constitutio_destruere(t);
}

#define MODULUS_AURAE "<modulus titulus=\"aura\" versio=\"1\">" \
    "<declaratio titulus=\"aura.vis\" genus=\"fractus\"" \
    " praestitutum=\"0.25\" minimum=\"0\" maximum=\"1\"/></modulus>"
#define BOREAS "<additamentum titulus=\"boreas\" versio=\"1\">" \
    "<postulatum titulus=\"aura\" versio=\"1\"/>" \
    "<pone titulus=\"aura.vis\" valor=\"0.5\"/></additamentum>"

interior vacuum
_sectio_relatio (
    CredoContextus* c)
{
       ConstitutioPlagula  p[V];
    ConstitutioInstitutum* x;
              Constitutio* t = constitutio_creare(c->piscina);
                      Xar* vitia;
                      Xar* l;

    CREDO_GRADUS("ordo plagularum; malae absunt, vitiata notantur");
    p[ZEPHYRUM].via     = "a.stml";
    p[ZEPHYRUM].textus  = _c(BOREAS);
    p[I].via            = "b.stml";
    p[I].textus         = _c("<nihil");
    p[II].via           = "c.stml";
    p[II].textus        = _c(MODULUS_AURAE);
    p[III].via          = "d.stml";
    p[III].textus       = _c("<additamentum titulus=\"malum\""
        " versio=\"1\"><pone titulus=\"aura.vis\" valor=\"7\"/>"
        "</additamentum>");
    p[IV].via     = "e.stml";
    p[IV].textus  = _c(BOREAS);
    CREDO_FALSUM(constitutio_plagulas_instituere(t, p, V, c->piscina,
        &vitia, &l));
    CREDO_AEQUALIS_I32(xar_numerus(vitia), III);
    CREDO_NECESSE(xar_numerus(l) == III);
    x = (ConstitutioInstitutum*)xar_obtinere(l, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(x->titulus, "boreas");
    CREDO_LITERAE_AEQUALES(x->via, "a.stml");
    CREDO_VERUM(x->est_additamentum && x->sanum);
    x = (ConstitutioInstitutum*)xar_obtinere(l, I);
    CREDO_CHORDA_AEQUALIS_LITERIS(x->titulus, "aura");
    CREDO_VERUM(!x->est_additamentum && x->sanum);
    x = (ConstitutioInstitutum*)xar_obtinere(l, II);
    CREDO_CHORDA_AEQUALIS_LITERIS(x->titulus, "malum");
    CREDO_VERUM(x->est_additamentum && !x->sanum);

    CREDO_GRADUS("nullae plagulae: relatio vacua");
    CREDO_VERUM(constitutio_plagulas_instituere(t, p, ZEPHYRUM,
        c->piscina, NIHIL, &l));
    CREDO_AEQUALIS_I32(xar_numerus(l), ZEPHYRUM);
    constitutio_destruere(t);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "omnia", _sectio_omnia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitia", _sectio_vitia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "relatio", _sectio_relatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("constitutio_lectio", SECTIONES);
}
