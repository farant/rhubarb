/* probatio_grex_constitutio.c - mores ovium: copia viva mores novos
 * accipit; nexus ad tabulam communem; valor recusatus */
#include "latina.h"
#include "piscina.h"
#include "grex.h"
#include "grex_constitutio.h"
#include "constitutio.h"
#include "credo.h"

#include <string.h>

#define RADIUS  200.0f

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

/* animalia eadem, bito pro bito */
interior b32
_pares (
    constans Grex* a,
    constans Grex* b)
{
    constans GrexAnimal* p;
    constans GrexAnimal* q;
                    i32  n;
                    i32  m;

    p = grex_animalia(a, &n);
    q = grex_animalia(b, &m);
    redde n == m && n > ZEPHYRUM
        && memcmp(p, q, (memoriae_index)n * magnitudo(*p)) == ZEPHYRUM;
}

interior vacuum
_sectio_viva (
    CredoContextus* c)
{
    GrexMores  m = grex_mores_ovium();
         Grex* g;
         Grex* recens;
          i32  greges;
          i32  n;

    CREDO_GRADUS("mores iidem: nihil fit");
    g       = grex_creare(c->piscina, VII, NIHIL);
    recens  = grex_creare(c->piscina, VII, NIHIL);
    greges  = grex_curare(g, 0.0f, 0.0f, RADIUS, NIHIL, NIHIL);
    (vacuum)grex_curare(recens, 0.0f, 0.0f, RADIUS, NIHIL, NIHIL);
    CREDO_VERUM(greges > II);
    grex_mores_ponere(g, &m);
    CREDO_AEQUALIS_I32(grex_greges(g), greges);
    CREDO_VERUM(_pares(g, recens));
    grex_mores_ponere(g, NIHIL);
    CREDO_AEQUALIS_I32(grex_greges(g), greges);
    grex_mores_ponere(NIHIL, &m);

    CREDO_GRADUS("mores vitae: greges vivi manent");
    m.metus              = 20.0f;
    m.celeritas_gressus  = 3.0f;
    m.celeritas_cursus   = 9.0f;
    m.radius_gregis      = 12.0f;
    m.radius_corporis    = 0.5f;
    grex_mores_ponere(g, &m);
    CREDO_AEQUALIS_I32(grex_greges(g), greges);
    CREDO_VERUM(_pares(g, recens));

    CREDO_GRADUS("mores sedium: dimissi, deinde ut copia nova");
    m = grex_mores_ovium();
    grex_mores_ponere(g, &m);
    m.minima = XI;
    m.maxima = XII;
    grex_mores_ponere(g, &m);
    CREDO_AEQUALIS_I32(grex_greges(g), ZEPHYRUM);
    (vacuum)grex_animalia(g, &n);
    CREDO_AEQUALIS_I32(n, ZEPHYRUM);
    recens = grex_creare(c->piscina, VII, &m);
    CREDO_AEQUALIS_I32(grex_curare(g, 0.0f, 0.0f, RADIUS, NIHIL,
        NIHIL), greges);
    (vacuum)grex_curare(recens, 0.0f, 0.0f, RADIUS, NIHIL, NIHIL);
    CREDO_VERUM(_pares(g, recens));

    CREDO_GRADUS("frequentia et spatium quoque greges renovant");
    m.frequentia = 0.0f;
    grex_mores_ponere(g, &m);
    CREDO_AEQUALIS_I32(grex_curare(g, 0.0f, 0.0f, RADIUS, NIHIL,
        NIHIL), ZEPHYRUM);
    m.frequentia = 1.0f;
    grex_mores_ponere(g, &m);
    CREDO_VERUM(grex_curare(g, 0.0f, 0.0f, RADIUS, NIHIL, NIHIL)
        > ZEPHYRUM);
    m.spatium_sedis = 60.0f;
    grex_mores_ponere(g, &m);
    CREDO_AEQUALIS_I32(grex_greges(g), ZEPHYRUM);

    CREDO_GRADUS("minima sola, maxima sola");
    m = grex_mores_ovium();
    grex_mores_ponere(g, &m);
    (vacuum)grex_curare(g, 0.0f, 0.0f, RADIUS, NIHIL, NIHIL);
    m.maxima = VI;
    grex_mores_ponere(g, &m);
    CREDO_AEQUALIS_I32(grex_greges(g), ZEPHYRUM);
    (vacuum)grex_curare(g, 0.0f, 0.0f, RADIUS, NIHIL, NIHIL);
    CREDO_VERUM(grex_greges(g) > ZEPHYRUM);
    m.minima = V;
    grex_mores_ponere(g, &m);
    CREDO_AEQUALIS_I32(grex_greges(g), ZEPHYRUM);

    CREDO_GRADUS("extra fines coguntur: idem ac fines ipsi");
    m         = grex_mores_ovium();
    m.maxima  = XII;
    m.minima  = XII;
    grex_mores_ponere(g, &m);
    greges    = grex_curare(g, 0.0f, 0.0f, RADIUS, NIHIL, NIHIL);
    m.maxima  = C;
    m.minima  = C;
    grex_mores_ponere(g, &m);
    CREDO_AEQUALIS_I32(grex_greges(g), greges);
}

interior vacuum
_sectio_nexus (
    CredoContextus* c)
{
    ConstitutioCausa  causa;
           GrexMores  mores = grex_mores_ovium();
           GrexMores  prius = mores;
         Constitutio* tabula;

    CREDO_GRADUS("praestituti sunt ordinarii ipsi");
    tabula = constitutio_creare(c->piscina);
    CREDO_NECESSE(grex_constitutio_instituere(tabula, &mores, &causa));
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, VERUM), IX);
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_tabulam_scribere(tabula,
        c->piscina),
        "grex.oves.corpus = 0.35\n"
        "grex.oves.cursus = 5.5\n"
        "grex.oves.frequentia = 0.45\n"
        "grex.oves.gressus = 1.1\n"
        "grex.oves.maxima = 9\n"
        "grex.oves.metus = 5\n"
        "grex.oves.minima = 4\n"
        "grex.oves.radius = 7\n"
        "grex.oves.spatium = 80\n");

    CREDO_GRADUS("nomen quodque campum suum movet, nullum alium");
    CREDO_VERUM(_ponere(c, tabula, "grex.oves.corpus",
        constitutio_valor_fractus(0.5f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "grex.oves.gressus",
        constitutio_valor_fractus(1.5f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "grex.oves.cursus",
        constitutio_valor_fractus(8.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "grex.oves.radius",
        constitutio_valor_fractus(11.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "grex.oves.metus",
        constitutio_valor_fractus(9.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "grex.oves.spatium",
        constitutio_valor_fractus(50.0f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "grex.oves.frequentia",
        constitutio_valor_fractus(0.75f), &causa));
    CREDO_VERUM(_ponere(c, tabula, "grex.oves.minima",
        constitutio_valor_numerus(II), &causa));
    CREDO_VERUM(_ponere(c, tabula, "grex.oves.maxima",
        constitutio_valor_numerus(X), &causa));
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, FALSUM),
        IX);
    prius.radius_corporis    = 0.5f;
    prius.celeritas_gressus  = 1.5f;
    prius.celeritas_cursus   = 8.0f;
    prius.radius_gregis      = 11.0f;
    prius.metus              = 9.0f;
    prius.spatium_sedis      = 50.0f;
    prius.frequentia         = 0.75f;
    prius.minima             = II;
    prius.maxima             = X;
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);

    CREDO_GRADUS("extra fines recusatur, mores intacti");
    CREDO_FALSUM(_ponere(c, tabula, "grex.oves.maxima",
        constitutio_valor_numerus(XIII), &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "grex.oves.maxima: valor 13 extra fines [1, 12]");
    CREDO_FALSUM(_ponere(c, tabula, "grex.oves.metus",
        constitutio_valor_fractus(-1.0f), &causa));
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, FALSUM),
        ZEPHYRUM);
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "viva", _sectio_viva, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nexus", _sectio_nexus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("grex_constitutio", SECTIONES);
}
