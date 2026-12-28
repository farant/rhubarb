/* probatio_hypogeum_constitutio.c - mores hypogei in tabula communi:
 * ordo quisque campum suum tangit, et tabula incolas vere mutat */
#include "latina.h"
#include "chorda.h"
#include "constitutio.h"
#include "constitutio_valor.h"
#include "credo.h"
#include "hypogeum.h"
#include "hypogeum_constitutio.h"
#include "piscina.h"

#include <string.h>

#define CAMPI  ((i32)(magnitudo(HypogeumMores) / magnitudo(s32)))

interior b32
_ponere (
        CredoContextus* c,
           Constitutio* tabula,
    constans character* titulus,
                   s32  valor,
      ConstitutioCausa* causa)
{
    ConstitutioAuctor a;

    a.auctor        = chorda_ex_literis("probatio", c->piscina);
    a.additamentum  = chorda_ex_literis("", c->piscina);
    a.tempus        = I;
    redde constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a, titulus,
        constitutio_valor_numerus(valor), causa);
}

interior vacuum
_sectio_ordines (
    CredoContextus* c)
{
    ConstitutioCausa  causa;
       HypogeumMores  mores = hypogeum_mores_ordinarii();
       HypogeumMores  prius = mores;
                 s32  vetus[magnitudo(HypogeumMores) / magnitudo(s32)];
                 s32  novus[magnitudo(HypogeumMores) / magnitudo(s32)];
                 i32  tacti[magnitudo(HypogeumMores) / magnitudo(s32)];
           character* linea;
           character* finis;
           character* textus;
         Constitutio* tabula;
                 i32  ordines  = ZEPHYRUM;
                 i32  pravi    = ZEPHYRUM;
                 i32  semel    = ZEPHYRUM;
                 i32  mutati;
                 i32  k;

    CREDO_GRADUS("instituere mores non mutat");
    tabula = constitutio_creare(c->piscina);
    CREDO_NECESSE(hypogeum_constitutio_instituere(tabula, &mores,
        &causa));
    (vacuum)constitutio_ligata_scribere(tabula, VERUM);
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);

    CREDO_GRADUS("ordo quisque campum unum et proprium movet");
    memset(tacti, ZEPHYRUM, magnitudo(tacti));
    textus = chorda_ut_cstr(constitutio_tabulam_scribere(tabula,
        c->piscina), c->piscina);
    per (linea = textus; *linea; linea = finis + I)
    {
        finis = strchr(linea, '\n');
        CREDO_NECESSE(finis != NIHIL);
        *finis                 = '\0';
        *strstr(linea, " = ")  = '\0';
        memcpy(vetus, &mores, magnitudo(vetus));
        /* III aut II: intra fines omnes, et alterum semper novum */
        si (!_ponere(c, tabula, linea, III, &causa))
        {
            pravi++;
        }
        (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
        si (memcmp(vetus, &mores, magnitudo(vetus)) == ZEPHYRUM)
        {
            (vacuum)_ponere(c, tabula, linea, II, &causa);
            (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
        }
        memcpy(novus, &mores, magnitudo(novus));
        mutati = ZEPHYRUM;
        per (k = ZEPHYRUM; k < CAMPI; k++)
        {
            si (vetus[k] != novus[k])
            {
                mutati++;
                tacti[k]++;
            }
        }
        pravi += mutati == I ? ZEPHYRUM : I;
        ordines++;
    }
    per (k = ZEPHYRUM; k < CAMPI; k++)
    {
        semel += tacti[k] == I ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(ordines, CAMPI);
    CREDO_AEQUALIS_I32(semel, CAMPI);
    CREDO_AEQUALIS_I32(pravi, ZEPHYRUM);
    constitutio_destruere(tabula);
}

interior vacuum
_sectio_effectus (
    CredoContextus* c)
{
    ConstitutioCausa  causa;
       HypogeumMores  mores = hypogeum_mores_ordinarii();
     HypogeumIncolae  ante;
     HypogeumIncolae  post;
            Hypogeum  solum;
         Constitutio* tabula;

    tabula = constitutio_creare(c->piscina);
    CREDO_NECESSE(hypogeum_constitutio_instituere(tabula, &mores,
        &causa));
    CREDO_NECESSE(hypogeum_struere(VII, III, -II, I, &solum, NIHIL));
    CREDO_NECESSE(hypogeum_incolas_distribuere(&solum, &mores, I,
        &ante, NIHIL));

    CREDO_GRADUS("limi II plus in cubiculo clavis");
    CREDO_VERUM(_ponere(c, tabula, "hypogeum.clavis.limi", III,
        &causa));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_NECESSE(hypogeum_incolas_distribuere(&solum, &mores, I,
        &post, NIHIL));
    CREDO_AEQUALIS_S32(post.numerus, ante.numerus + II);

    CREDO_GRADUS("valor extra fines recusatur, mores intacti");
    CREDO_FALSUM(_ponere(c, tabula, "hypogeum.clavis.limi", V,
        &causa));
    CREDO_FALSUM(_ponere(c, tabula, "hypogeum.locus.spatium",
        ZEPHYRUM, &causa));
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, FALSUM),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32(mores.clavis.limi, III);
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ordines", _sectio_ordines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "effectus", _sectio_effectus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("hypogeum_constitutio", SECTIONES);
}
