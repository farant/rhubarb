/* probatio_cadentia_constitutio.c - mores rerum cadentium in tabula
 * communi: praestituti, nomen quodque campum suum movet, fines */
#include "latina.h"
#include "piscina.h"
#include "cadentia.h"
#include "cadentia_constitutio.h"
#include "constitutio.h"
#include "credo.h"

#include <string.h>

interior b32
_ponere (
      CredoContextus* c,
         Constitutio* tabula,
  constans character* titulus,
    ConstitutioValor  valor,
    ConstitutioCausa* causa)
{
    ConstitutioAuctor a;

    a.auctor        = chorda_ex_literis("probatio", c->piscina);
    a.additamentum  = chorda_ex_literis("", c->piscina);
    a.tempus        = I;
    redde constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a, titulus,
        valor, causa);
}

/* tabula tota, ordine alphabetico (lineatim: C90 textum supra 509 non
 * spondet) */
hic_manens constans character* constans PRAESTITUTI[] = {
    "cadentia.folia.arca = 30",
    "cadentia.folia.casus = 1.1",
    "cadentia.folia.copia = 420",
    "cadentia.folia.excussio = 6",
    "cadentia.folia.fluctus = 1.3",
    "cadentia.folia.gyrus = 260",
    "cadentia.folia.mensura = 0.5",
    "cadentia.folia.ventus = 1.2",
    "cadentia.folia.vita = 17",
    "cadentia.nix.arca = 26",
    "cadentia.nix.casus = 1.5",
    "cadentia.nix.fluctus = 0.5",
    "cadentia.nix.mensura = 0.085",
    "cadentia.nix.numerus = 1800",
    "cadentia.nix.ventus = 1.5",
    "cadentia.pluvia.arca = 14",
    "cadentia.pluvia.casus = 17",
    "cadentia.pluvia.latitudo = 0.03",
    "cadentia.pluvia.longitudo = 0.9",
    "cadentia.pluvia.numerus = 2400",
    "cadentia.pluvia.ventus = 14"
};

interior vacuum
_tabulam_credere (
    CredoContextus* c,
       Constitutio* tabula)
{
    chorda textus = constitutio_tabulam_scribere(tabula, c->piscina);
       i32 i;
       i32 locus = ZEPHYRUM;

    per (i = ZEPHYRUM; i < XXI; i++)
    {
        i32 mensura = (i32)strlen(PRAESTITUTI[i]);

        CREDO_NECESSE(locus + mensura < textus.mensura);
        CREDO_VERUM(memcmp(textus.datum + locus, PRAESTITUTI[i],
            (size_t)mensura) == ZEPHYRUM);
        CREDO_VERUM(textus.datum[locus + mensura] == '\n');
        locus += mensura + I;
    }
    CREDO_AEQUALIS_I32(textus.mensura, locus);
}

interior vacuum
_sectio_nexus (
    CredoContextus* c)
{
    ConstitutioCausa  causa;
       CadentiaMores  mores = cadentia_mores_ordinarii();
       CadentiaMores  prius = mores;
         Constitutio* tabula;

    CREDO_GRADUS("nullum foramen: memcmp valet");
    CREDO_AEQUALIS_I32((i32)magnitudo(mores), XXI * IV);

    CREDO_GRADUS("praestituti sunt ordinarii ipsi");
    tabula = constitutio_creare(c->piscina);
    CREDO_NECESSE(cadentia_constitutio_instituere(tabula, &mores,
        &causa));
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, VERUM),
        XXI);
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);
    _tabulam_credere(c, tabula);

    CREDO_GRADUS("nomen quodque campum suum movet, nullum alium");
    CREDO_VERUM(_ponere(c, tabula, "cadentia.folia.arca",
        constitutio_valor_fractus(41.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.folia.casus",
        constitutio_valor_fractus(2.5f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.folia.copia",
        constitutio_valor_fractus(900.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.folia.excussio",
        constitutio_valor_fractus(9.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.folia.fluctus",
        constitutio_valor_fractus(2.5f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.folia.gyrus",
        constitutio_valor_fractus(500.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.folia.mensura",
        constitutio_valor_fractus(0.75f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.folia.ventus",
        constitutio_valor_fractus(3.5f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.folia.vita",
        constitutio_valor_fractus(30.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.nix.arca",
        constitutio_valor_fractus(31.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.nix.casus",
        constitutio_valor_fractus(3.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.nix.fluctus",
        constitutio_valor_fractus(1.5f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.nix.mensura",
        constitutio_valor_fractus(0.25f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.nix.numerus",
        constitutio_valor_numerus(900), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.nix.ventus",
        constitutio_valor_fractus(4.5f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.pluvia.arca",
        constitutio_valor_fractus(21.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.pluvia.casus",
        constitutio_valor_fractus(34.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.pluvia.latitudo",
        constitutio_valor_fractus(0.125f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.pluvia.longitudo",
        constitutio_valor_fractus(1.75f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.pluvia.numerus",
        constitutio_valor_numerus(1200), &causa));
    CREDO_VERUM(_ponere(c, tabula, "cadentia.pluvia.ventus",
        constitutio_valor_fractus(28.0f), &causa));
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, FALSUM),
        XXI);
    prius.foliorum_arca      = 41.0f;
    prius.foliorum_casus     = 2.5f;
    prius.foliorum_copia     = 900.0f;
    prius.foliorum_excussio  = 9.0f;
    prius.foliorum_fluctus   = 2.5f;
    prius.foliorum_gyrus     = 500.0f;
    prius.foliorum_mensura   = 0.75f;
    prius.foliorum_ventus    = 3.5f;
    prius.foliorum_vita      = 30.0f;
    prius.nivis_arca         = 31.0f;
    prius.nivis_casus        = 3.0f;
    prius.nivis_fluctus      = 1.5f;
    prius.nivis_mensura      = 0.25f;
    prius.nivis_numerus      = 900;
    prius.nivis_ventus       = 4.5f;
    prius.pluviae_arca       = 21.0f;
    prius.pluviae_casus      = 34.0f;
    prius.pluviae_latitudo   = 0.125f;
    prius.pluviae_longitudo  = 1.75f;
    prius.pluviae_numerus    = 1200;
    prius.pluviae_ventus     = 28.0f;
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);

    CREDO_GRADUS("extra fines recusatur, mores intacti");
    CREDO_FALSUM(_ponere(c, tabula, "cadentia.nix.numerus",
        constitutio_valor_numerus(2501), &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "cadentia.nix.numerus: valor 2501 extra fines [0, 2500]");
    CREDO_FALSUM(_ponere(c, tabula, "cadentia.nix.casus",
        constitutio_valor_fractus(0.0f), &causa));
    CREDO_FALSUM(_ponere(c, tabula, "cadentia.pluvia.casus",
        constitutio_valor_fractus(0.0f), &causa));
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, FALSUM),
        ZEPHYRUM);
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "nexus", _sectio_nexus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("cadentia_constitutio", SECTIONES);
}
