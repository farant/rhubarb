/* probatio_experientia.c - gradus personae: tabula, lucrum, gradus
 * plures simul, finis, victi in pugna numerati, servata vetera */

#include "latina.h"
#include "credo.h"
#include "constitutio.h"
#include "experientia.h"
#include <string.h>

#define DT  0.016f

interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
    ExperientiaMores  m      = experientia_mores_ordinarii();
         Constitutio* tabula = constitutio_creare(c->piscina);
    ConstitutioCausa  causa;
                 s32  g;

    CREDO_GRADUS("mores in tabulam veniunt");
    CREDO_NECESSE(tabula != NIHIL);
    CREDO_VERUM(experientia_mores_instituere(tabula, &m, &causa));
    CREDO_AEQUALIS_S32(m.initium, (s32)ARTES_PUNCTA);

    CREDO_GRADUS("gradus quisque plus priore poscit");
    CREDO_AEQUALIS_S32(experientia_poscit(&m, I), m.primus);
    per (g = I; g < (s32)C; g++)
    {
        CREDO_VERUM(experientia_poscit(&m, g + I)
            > experientia_poscit(&m, g));
    }

    CREDO_GRADUS("dominus plus quam quilibet dat, sed gradu alto"
        " partem parvam");
    CREDO_VERUM(m.fontes[EXPERIENTIA_GIGAS]
        >= X * m.fontes[EXPERIENTIA_LIMAX]);
    CREDO_VERUM(m.fontes[EXPERIENTIA_TRUX]
        >= X * m.fontes[EXPERIENTIA_SPORA]);
    CREDO_VERUM(m.fontes[EXPERIENTIA_GIGAS] * V
        <= experientia_poscit(&m, XX));
}

interior vacuum
_sectio_gradus (
    CredoContextus* c)
{
    ExperientiaMores m = experientia_mores_ordinarii();
    ExperientiaVisus v;
               Artes a;
           character textus[EXPERIENTIAE_TEXTUS];

    (vacuum)c;
    memset(&v, ZEPHYRUM, magnitudo(v));
    artes_incipere(&a);
    m.primus                      = XX;
    m.crescit                     = X;
    m.fontes[EXPERIENTIA_LIMAX]   = V;

    CREDO_GRADUS("sub limine nihil praeter lineam");
    CREDO_AEQUALIS_S32(experientia_gradus(&a), I);
    CREDO_FALSUM(experientia_dare(&v, &a, &m, EXPERIENTIA_LIMAX, III));
    CREDO_AEQUALIS_S32(a.experientia, XV);
    CREDO_AEQUALIS_S32(v.additum, XV);
    CREDO_VERUM(v.restat > 0.0f && v.nuntius <= 0.0f);
    CREDO_VERUM(experientia_pars(&a, &m) == 0.75f);

    CREDO_GRADUS("limes ipse gradum et punctum unum dat");
    CREDO_VERUM(experientia_dare(&v, &a, &m, EXPERIENTIA_LIMAX, I));
    CREDO_AEQUALIS_S32(experientia_gradus(&a), II);
    CREDO_AEQUALIS_S32(a.experientia, ZEPHYRUM);
    CREDO_AEQUALIS_S32(artes_puncta(&a), (s32)ARTES_PUNCTA + I);
    experientia_textus(&v, &a, textus);
    CREDO_LITERAE_AEQUALES(textus, "Level 2: 1 new skill point!");

    CREDO_GRADUS("lucrum magnum gradus duos simul: 30 + 40 + 7");
    CREDO_VERUM(experientia_addere(&v, &a, &m, LXXVII));
    CREDO_AEQUALIS_S32(experientia_gradus(&a), IV);
    CREDO_AEQUALIS_S32(a.experientia, VII);
    experientia_textus(&v, &a, textus);
    CREDO_LITERAE_AEQUALES(textus, "Level 4: 3 new skill points!");
    CREDO_FALSUM(experientia_addere(&v, &a, &m, ZEPHYRUM));

    CREDO_GRADUS("arboribus totis nihil additur, linea tacet");
    a.merita       = (s32)ARTES_PUNCTA_SUMMA - (s32)ARTES_PUNCTA - I;
    a.experientia  = ZEPHYRUM;
    CREDO_VERUM(experientia_addere(&v, &a, &m, 1000000));
    CREDO_AEQUALIS_S32(artes_puncta(&a), (s32)ARTES_PUNCTA_SUMMA);
    CREDO_AEQUALIS_S32(a.experientia, ZEPHYRUM);
    memset(&v, ZEPHYRUM, magnitudo(v));
    CREDO_FALSUM(experientia_addere(&v, &a, &m, M));
    CREDO_VERUM(v.restat <= 0.0f);
}

/* limes tabulae auctus gradum partum non adimit; minutus semel dat */
interior vacuum
_sectio_tabula_mutata (
    CredoContextus* c)
{
    ExperientiaMores m = experientia_mores_ordinarii();
    ExperientiaVisus v;
               Artes a;

    (vacuum)c;
    memset(&v, ZEPHYRUM, magnitudo(v));
    artes_incipere(&a);
    a.merita       = XVII;               /* servatum vetus */
    a.experientia  = IX;
    CREDO_AEQUALIS_S32(experientia_gradus(&a), XVIII);
    m.primus = 10000;
    CREDO_FALSUM(experientia_addere(&v, &a, &m, I));
    CREDO_AEQUALIS_S32(experientia_gradus(&a), XVIII);
    m.primus   = X;
    m.crescit  = ZEPHYRUM;
    CREDO_VERUM(experientia_addere(&v, &a, &m, I));
    CREDO_AEQUALIS_S32(experientia_gradus(&a), XIX);
    CREDO_AEQUALIS_S32(a.experientia, I);
}

interior vacuum
_sectio_victi (
    CredoContextus* c)
{
     hic_manens Pugna pugna;
     ExperientiaMores m = experientia_mores_ordinarii();
     ExperientiaVisus v;
                Artes a;
                  i32 victi[EXPERIENTIAE_FONTES];
                  i32 servanda = ZEPHYRUM;
                  i32 k;

    (vacuum)c;
    memset(&pugna, ZEPHYRUM, magnitudo(pugna));
    memset(&v, ZEPHYRUM, magnitudo(v));
    memset(victi, ZEPHYRUM, magnitudo(victi));
    artes_incipere(&a);
    CREDO_GRADUS("mortes solae numerantur, suo quaeque genere");
    pugna.creaturae[III].genus  = PUGNA_SPORA;
    pugna.eventuum              = IV;
    pugna.eventus[0].genus      = PUGNA_EVENTUS_MORITUR;
    pugna.eventus[0].index      = III;
    pugna.eventus[I].genus      = PUGNA_EVENTUS_PERCUTIT;
    pugna.eventus[I].index      = II;
    pugna.eventus[II].genus     = PUGNA_EVENTUS_MORITUR;
    pugna.eventus[II].index     = II;
    pugna.eventus[III].genus    = PUGNA_EVENTUS_PARTITUR;
    experientia_victos_numerare(&pugna, victi);
    CREDO_AEQUALIS_I32(victi[EXPERIENTIA_LIMAX], I);
    CREDO_AEQUALIS_I32(victi[EXPERIENTIA_SPORA], I);
    CREDO_AEQUALIS_I32(victi[EXPERIENTIA_GIGAS], ZEPHYRUM);

    CREDO_GRADUS("semel dantur; servandum est cum linea evanescit");
    CREDO_FALSUM(experientia_curare(&v, &a, &m, victi, DT));
    CREDO_AEQUALIS_S32(a.experientia, m.fontes[EXPERIENTIA_LIMAX]
        + m.fontes[EXPERIENTIA_SPORA]);
    per (k = ZEPHYRUM; k < M; k++)
    {
        servanda += experientia_curare(&v, &a, &m, victi, DT) ? I
            : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(servanda, I);
    CREDO_AEQUALIS_S32(a.experientia, m.fontes[EXPERIENTIA_LIMAX]
        + m.fontes[EXPERIENTIA_SPORA]);
    CREDO_VERUM(v.plenitudo - 1.0f - experientia_pars(&a, &m) < 0.001f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gradus", _sectio_gradus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabula_mutata", _sectio_tabula_mutata, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "victi", _sectio_victi, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("experientia", SECTIONES);
}
