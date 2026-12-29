/* probatio_constitutio_cursus.c - additamentum HOC CURSU SOLUM activum:
 * locus eius inter strata, acta, revocatio, recusationes */
#include "latina.h"
#include "piscina.h"
#include "volumen.h"
#include "constitutio.h"
#include "constitutio_acta.h"
#include "constitutio_lectio.h"
#include "credo.h"

#include <string.h>

#define MODULUS "<modulus titulus=\"aura\" versio=\"1\">" \
    "<declaratio titulus=\"aura.vis\" genus=\"fractus\"" \
    " praestitutum=\"0.25\" minimum=\"0\" maximum=\"1\"/></modulus>"
#define BOREAS "<additamentum titulus=\"boreas\" versio=\"1\">" \
    "<postulatum titulus=\"aura\" versio=\"1\"/>" \
    "<pone titulus=\"aura.vis\" valor=\"0.5\"/></additamentum>"
#define ZEPHYRUS_PLAGULA "<additamentum titulus=\"zephyrus\"" \
    " versio=\"1\"><pone titulus=\"aura.vis\" valor=\"0.75\"/>" \
    "</additamentum>"
#define NIX_PLAGULA "<additamentum titulus=\"nix\" versio=\"1\">" \
    "<postulatum titulus=\"boreas\" versio=\"1\"/></additamentum>"

interior chorda
_c (
        CredoContextus* c,
    constans character* t)
{
    redde chorda_ex_literis(t, c->piscina);
}

interior Constitutio*
_tabula (
    CredoContextus* c)
{
     ConstitutioPlagula  p[IV];
            Constitutio* t = constitutio_creare(c->piscina);

    p[ZEPHYRUM].via     = "nix";
    p[ZEPHYRUM].textus  = _c(c, NIX_PLAGULA);
    p[I].via            = "boreas";
    p[I].textus         = _c(c, BOREAS);
    p[II].via           = "zephyrus";
    p[II].textus        = _c(c, ZEPHYRUS_PLAGULA);
    p[III].via          = "aura";
    p[III].textus       = _c(c, MODULUS);
    CREDO_VERUM(constitutio_plagulas_instituere(t, p, IV, c->piscina,
        NIHIL, NIHIL));
    redde t;
}

interior ConstitutioAuctor
_auctor (
    CredoContextus* c)
{
    ConstitutioAuctor a;

    a.auctor        = _c(c, "Fran");
    a.additamentum  = _c(c, "");
    a.tempus        = I;
    redde a;
}

/* electio per editionem */
interior b32
_eligere (
      CredoContextus* c,
         Constitutio* t,
  constans character* titulus,
                 b32  activum,
    ConstitutioCausa* causa)
{
    ConstitutioAuctor  a = _auctor(c);
      ConstitutioGrex* g = constitutio_gregem_incipere(t,
          CONSTITUTIO_MANUS, &a, c->piscina);

    si (activum)
    {
        constitutio_grex_activare(g, titulus);
    }
    alioquin
    {
        constitutio_grex_deactivare(g, titulus);
    }
    redde constitutio_gregem_committere(g, causa);
}

interior b32
_edere (
    CredoContextus* c,
       Constitutio* t,
               f32  valor)
{
    ConstitutioAuctor a = _auctor(c);

    redde constitutio_ponere(t, CONSTITUTIO_MANUS, &a, "aura.vis",
        constitutio_valor_fractus(valor), NIHIL);
}

interior f32
_vis (
    Constitutio* t)
{
    redde constitutio_fractus(t, constitutio_ansa(t, "aura.vis",
        CONSTITUTIO_FRACTUS, NIHIL));
}

interior ConstitutioStatusAdditamenti
_status (
        CredoContextus* c,
           Constitutio* t,
    constans character* titulus)
{
    ConstitutioStatusAdditamenti  s;
                             Xar* l = constitutio_ordo_additamentorum(
                                 t, c->piscina);
                             i32 i;

    memset(&s, ZEPHYRUM, magnitudo(s));
    per (i = ZEPHYRUM; i < xar_numerus(l); i++)
    {
        s = *(ConstitutioStatusAdditamenti*)xar_obtinere(l, i);
        si (chorda_aequalis_literis(s.titulus, titulus))
        {
            frange;
        }
    }
    redde s;
}

interior vacuum
_sectio_locus (
    CredoContextus* c)
{
    ConstitutioStatusAdditamenti  s;
                ConstitutioCausa  causa;
                        Sigillum  ante;
                        Sigillum  post;
                     Constitutio* t = _tabula(c);
                     Constitutio* u = _tabula(c);
                             i32  ansa;

    CREDO_GRADUS("locus idem ac per editionem: explicatio eadem");
    ansa  = constitutio_ansa(t, "aura.vis", CONSTITUTIO_FRACTUS,
        NIHIL);
    ante  = constitutio_sigillum_strati(t, CONSTITUTIO_MANUS);
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t,
        "zephyrus", VERUM, &causa));
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t, "boreas",
        VERUM, &causa));
    CREDO_VERUM(_eligere(c, u, "boreas", VERUM, &causa));
    CREDO_VERUM(_eligere(c, u, "zephyrus", VERUM, &causa));
    CREDO_F32_PROXIMUS(_vis(t), 0.75f, 0.0f);
    CREDO_CHORDA_AEQUALIS(constitutio_explicationem_scribere(t, ansa,
        c->piscina), constitutio_explicationem_scribere(u, ansa,
        c->piscina));

    CREDO_GRADUS("status utrumque modum distinguit");
    s = _status(c, t, "boreas");
    CREDO_VERUM(s.activum && s.hoc_cursu && !s.volitum);
    s = _status(c, u, "boreas");
    CREDO_VERUM(s.activum && !s.hoc_cursu && s.volitum);

    CREDO_GRADUS("stratum MANUS id nescit");
    post = constitutio_sigillum_strati(t, CONSTITUTIO_MANUS);
    CREDO_VERUM(memcmp(&ante, &post, magnitudo(ante)) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_stratum_enumerare(t,
        CONSTITUTIO_MANUS, c->piscina)), ZEPHYRUM);

    CREDO_GRADUS("iterum iubere licet; dimissum abit");
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t,
        "zephyrus", VERUM, &causa));
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t,
        "zephyrus", FALSUM, &causa));
    CREDO_F32_PROXIMUS(_vis(t), 0.5f, 0.0f);
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t, "boreas",
        FALSUM, &causa));
    CREDO_F32_PROXIMUS(_vis(t), 0.25f, 0.0f);

    CREDO_GRADUS("remotum et iterum institutum: electio manet");
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t,
        "zephyrus", VERUM, &causa));
    CREDO_VERUM(constitutio_additamentum_removere(t, "zephyrus",
        &causa));
    CREDO_F32_PROXIMUS(_vis(t), 0.25f, 0.0f);
    s = _status(c, t, "zephyrus");
    CREDO_VERUM(!s.adest && s.hoc_cursu && !s.activum);
    {
        ConstitutioPlagula p;

        p.via     = "zephyrus";
        p.textus  = _c(c, ZEPHYRUS_PLAGULA);
        CREDO_VERUM(constitutio_plagulas_instituere(t, &p, I,
            c->piscina,
            NIHIL, NIHIL));
    }
    CREDO_F32_PROXIMUS(_vis(t), 0.75f, 0.0f);
    CREDO_VERUM(constitutio_probare(t, &causa));
    constitutio_destruere(t);
    constitutio_destruere(u);
}

interior vacuum
_sectio_recusationes (
    CredoContextus* c)
{
    ConstitutioCausa  causa;
         Constitutio* t = _tabula(c);

    CREDO_GRADUS("absens, modulus, postulatum inactivum, vitiatum");
    CREDO_FALSUM(constitutio_additamentum_hoc_cursu_ponere(t, "nemo",
        VERUM, &causa));
    CREDO_FALSUM(constitutio_additamentum_hoc_cursu_ponere(t, "aura",
        VERUM, &causa));
    CREDO_FALSUM(constitutio_additamentum_hoc_cursu_ponere(t, "nix",
        VERUM, &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "nix postulat boreas quod activum non est");
    CREDO_FALSUM(_status(c, t, "nix").hoc_cursu);

    CREDO_GRADUS("editio quae manet in electione cursus niti nequit");
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t, "boreas",
        VERUM, &causa));
    CREDO_FALSUM(_eligere(c, t, "nix", VERUM, &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "nix postulat boreas quod hoc cursu solum activum est");
    CREDO_FALSUM(_eligere(c, t, "boreas", FALSUM, &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "additamentum hoc cursu solum activum est: boreas");

    CREDO_GRADUS("dimissio: dependens activum obstat");
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t, "nix",
        VERUM, &causa));
    CREDO_FALSUM(constitutio_additamentum_hoc_cursu_ponere(t,
        "boreas", FALSUM, &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "nix postulat boreas: illud prius");
    CREDO_VERUM(_status(c, t, "boreas").activum);

    CREDO_GRADUS("alterutrum sufficit: nihil obstat");
    CREDO_VERUM(_eligere(c, t, "boreas", VERUM, &causa));
    CREDO_VERUM(_eligere(c, t, "boreas", FALSUM, &causa));
    CREDO_VERUM(_eligere(c, t, "boreas", VERUM, &causa));
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t,
        "boreas", FALSUM, &causa));
    CREDO_VERUM(_status(c, t, "nix").activum);

    CREDO_GRADUS("vitiatum");
    (vacuum)constitutio_recusare(&causa, "malum", _c(c, ""),
        _c(c, ""), _c(c, ""));
    constitutio_additamentum_vitiare(t, "zephyrus", &causa);
    CREDO_FALSUM(constitutio_additamentum_hoc_cursu_ponere(t,
        "zephyrus", VERUM, &causa));
    constitutio_destruere(t);
}

interior vacuum
_sectio_acta (
    CredoContextus* c)
{
    ConstitutioCausa  causa;
     ConstitutioActa* a;
         Constitutio* t = _tabula(c);
             Volumen* v = volumen_temporarium(c->piscina, "cursus");

    CREDO_NECESSE_NON_NIHIL(v);
    CREDO_GRADUS("electio cursus acta aperiri non vetat nec scribit");
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t, "boreas",
        VERUM, &causa));
    a = constitutio_acta_aperire(t, CONSTITUTIO_MANUS, v, NIHIL,
        c->piscina, &causa);
    CREDO_NECESSE_NON_NIHIL(a);
    CREDO_F32_PROXIMUS(_vis(t), 0.5f, 0.0f);
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t,
        "zephyrus", VERUM, &causa));
    CREDO_AEQUALIS_I32(constitutio_acta_numerus(a), ZEPHYRUM);
    CREDO_FALSUM(constitutio_acta_revocare(a));
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t,
        "zephyrus", FALSUM, &causa));

    CREDO_GRADUS("revocatio editionis electionem cursus non tangit");
    CREDO_VERUM(_edere(c, t, 1.0f));
    CREDO_VERUM(constitutio_acta_revocare(a));
    CREDO_F32_PROXIMUS(_vis(t), 0.5f, 0.0f);
    CREDO_VERUM(constitutio_acta_reficere(a));
    CREDO_F32_PROXIMUS(_vis(t), 1.0f, 0.0f);
    CREDO_VERUM(constitutio_acta_revocare(a));

    CREDO_GRADUS("in actis quoque: revocatum, manet dum cursus manet");
    CREDO_VERUM(_eligere(c, t, "boreas", VERUM, &causa));
    CREDO_AEQUALIS_I32(constitutio_acta_numerus(a), I);
    CREDO_F32_PROXIMUS(_vis(t), 0.5f, 0.0f);
    CREDO_VERUM(constitutio_acta_revocare(a));
    CREDO_VERUM(_status(c, t, "boreas").activum);
    CREDO_FALSUM(_status(c, t, "boreas").volitum);
    CREDO_VERUM(constitutio_acta_reficere(a));
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t,
        "boreas", FALSUM, &causa));
    CREDO_VERUM(_status(c, t, "boreas").activum);
    CREDO_VERUM(constitutio_acta_revocare(a));
    CREDO_FALSUM(_status(c, t, "boreas").activum);

    CREDO_GRADUS("tabula nova: editio manet, electio cursus perit");
    CREDO_VERUM(constitutio_additamentum_hoc_cursu_ponere(t,
        "zephyrus", VERUM, &causa));
    CREDO_VERUM(_edere(c, t, 0.125f));
    CREDO_VERUM(constitutio_acta_probare(a, &causa));
    constitutio_acta_claudere(a);
    CREDO_VERUM(_status(c, t, "zephyrus").activum);
    constitutio_destruere(t);
    t = _tabula(c);
    a = constitutio_acta_aperire(t, CONSTITUTIO_MANUS, v, NIHIL,
        c->piscina, &causa);
    CREDO_NECESSE_NON_NIHIL(a);
    CREDO_FALSUM(_status(c, t, "zephyrus").activum);
    CREDO_F32_PROXIMUS(_vis(t), 0.125f, 0.0f);
    CREDO_VERUM(constitutio_acta_revocare(a));
    CREDO_F32_PROXIMUS(_vis(t), 0.25f, 0.0f);
    constitutio_acta_claudere(a);
    constitutio_destruere(t);
    volumen_claudere(v);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "locus", _sectio_locus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusationes", _sectio_recusationes, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "acta", _sectio_acta, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("constitutio_cursus", SECTIONES);
}
