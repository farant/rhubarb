/* probatio_constitutio_exemplum.c - TABULA COMMUNIS AB INITIO AD FINEM
 *
 * Lege ut documentum: declarare, additamentum onerare, activare,
 * edere, explicare, revocare. Affirmationes narrant quid fiat.
 * Plagulae: probationes/fixa/constitutio/ */
#include "latina.h"
#include "piscina.h"
#include "filum.h"
#include "volumen.h"
#include "constitutio.h"
#include "constitutio_acta.h"
#include "constitutio_lectio.h"
#include "credo.h"

#define VIA_AURAE     "probationes/fixa/constitutio/aura.stml"
#define VIA_BOREAE    "probationes/fixa/constitutio/boreas.stml"

interior ConstitutioAuctor
_auctor (
    Piscina* piscina,
        s64  tempus)
{
    ConstitutioAuctor a;

    a.auctor                = chorda_ex_literis("Fran", piscina);
    a.additamentum.datum    = NIHIL;
    a.additamentum.mensura  = ZEPHYRUM;
    a.tempus                = tempus;
    redde a;
}

interior vacuum
_sectio_exemplum (
    CredoContextus* c)
{
    ConstitutioPlagula  plagulae[II];
     ConstitutioAuctor  auctor;
      ConstitutioCausa  causa;
       ConstitutioActa* acta;
       ConstitutioGrex* grex;
           Constitutio* tabula;
               Volumen* volumen;
                   Xar* vitia;
                   i32  vis;

    CREDO_GRADUS("I. plagulas onerare: modulus et additamentum");
    tabula                  = constitutio_creare(c->piscina);
    plagulae[ZEPHYRUM].via  = VIA_BOREAE;   /* ordo nihil refert */
    plagulae[ZEPHYRUM].textus  = filum_legere_totum(VIA_BOREAE,
        c->piscina);
    plagulae[I].via            = VIA_AURAE;
    plagulae[I].textus         = filum_legere_totum(VIA_AURAE,
        c->piscina);
    CREDO_NECESSE(constitutio_plagulas_instituere(tabula, plagulae, II,
        c->piscina, &vitia, NIHIL));

    CREDO_GRADUS("II. nomen semel in ansam vertere, deinde legere");
    vis = constitutio_ansa(tabula, "aura.vis", CONSTITUTIO_FRACTUS,
        &causa);
    CREDO_NECESSE(vis != ZEPHYRUM);
    CREDO_F32_PROXIMUS(constitutio_fractus(tabula, vis), 0.35f, 0.0f);

    CREDO_GRADUS("III. acta aperire: ab hoc editiones manent");
    volumen  = volumen_temporarium(c->piscina, "exemplum");
    acta     = constitutio_acta_aperire(tabula, CONSTITUTIO_MANUS,
        volumen, NIHIL, c->piscina, &causa);
    CREDO_NECESSE_NON_NIHIL(acta);

    CREDO_GRADUS("IV. additamentum activare");
    auctor  = _auctor(c->piscina, 1798293600000L);
    grex    = constitutio_gregem_incipere(tabula, CONSTITUTIO_MANUS,
        &auctor, c->piscina);
    constitutio_grex_activare(grex, "boreas");
    CREDO_VERUM(constitutio_gregem_committere(grex, &causa));
    CREDO_F32_PROXIMUS(constitutio_fractus(tabula, vis), 0.9f, 0.0f);

    CREDO_GRADUS("V. manu edere: supra additamentum stat");
    CREDO_VERUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &auctor,
        "aura.vis", constitutio_valor_fractus(0.6f), &causa));
    CREDO_FALSUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &auctor,
        "aura.vis", constitutio_valor_fractus(3.0f), &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "aura.vis: valor 3 extra fines [0, 1]");

    CREDO_GRADUS("VI. explicare: quis quid dicat, quis vincat");
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_explicationem_scribere(
        tabula, vis, c->piscina),
        "aura.vis\n"
        "  fundamentum aura = 0.35\n"
        "  additamentum boreas = 0.9\n"
        "* manus = 0.6\n");

    CREDO_GRADUS("VII. revocare: primum editio, deinde activatio");
    CREDO_VERUM(constitutio_acta_revocare(acta));
    CREDO_F32_PROXIMUS(constitutio_fractus(tabula, vis), 0.9f, 0.0f);
    CREDO_VERUM(constitutio_acta_revocare(acta));
    CREDO_F32_PROXIMUS(constitutio_fractus(tabula, vis), 0.35f, 0.0f);
    CREDO_VERUM(constitutio_acta_reficere(acta));
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_tabulam_scribere(tabula,
        c->piscina),
        "aura.lucerna/boreas.vigil = verum\n"
        "aura.lucerna/boreas.vigil/altitudo = 4\n"
        "aura.lucerna/boreas.vigil/ardet = falsum\n"
        "aura.nubes = densae\n"
        "aura.vis = 0.9\n"
        "boreas.frigus = 0.5\n");

    constitutio_acta_claudere(acta);
    volumen_claudere(volumen);
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "exemplum", _sectio_exemplum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("constitutio_exemplum", SECTIONES);
}
