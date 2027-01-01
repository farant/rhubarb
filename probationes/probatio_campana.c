/* probatio_campana.c - sonus campanae: altitudines et morae in
 * EXEMPLIS metiuntur, non in numeris datis; liber musica/campanae.stml
 * integer est */
#include "latina.h"
#include "campana.h"
#include "campana_liber.h"
#include "campanae_infixum.h"
#include "chorda.h"
#include "credo.h"
#include "internamentum.h"
#include <math.h>
#include <string.h>

#define EXEMPLA  (VIII * SONUS_FREQUENTIA)

/* vis sinus @f per fenestram Hann */
interior duplex
_vis (
    constans f32* x,
             i32  n,
          duplex  f)
{
    duplex a = 0.0;
    duplex b = 0.0;
    duplex w = 6.283185307179586 / (duplex)SONUS_FREQUENTIA * f;
       i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        duplex h = (0.5 - 0.5 * cos(6.283185307179586 * (duplex)k
            / (duplex)n)) * (duplex)x[k];

        a += h * cos(w * (duplex)k);
        b += h * sin(w * (duplex)k);
    }
    redde sqrt(a * a + b * b) * 4.0 / (duplex)n;
}

interior CampanaLiber*
_librum (
    CredoContextus* c)
{
    CampanaLibriVitium vitium;

    redde campana_librum_legere(campanae_infixum_textus(c->piscina),
        c->piscina, internamentum_creare(c->piscina), &vitium);
}

interior CampanaLiber*
_ex_textu (
         CredoContextus* c,
     constans character* textus,
     CampanaLibriVitium* vitium)
{
    redde campana_librum_legere(chorda_ex_literis(textus, c->piscina),
        c->piscina, internamentum_creare(c->piscina), vitium);
}

interior vacuum
_sectio_partes (
    CredoContextus* c)
{
                    CampanaLiber* liber = _librum(c);
    constans CampanaLibriCampana* l;
                    CampanaMores  mores;
                    CampanaIctus  ictus;
                         Campana  campana;
                             f32* x;
                             i32  k;
                             i32  n = SONUS_FREQUENTIA / II;

    CREDO_NECESSE(liber != NIHIL);
    l = campana_libri_invenire(liber, "oppidi");
    CREDO_NECESSE(l != NIHIL);
    mores               = l->campana.mores;
    mores.inaequalitas  = 0.0f;
    CREDO_NECESSE(campana_parare(&campana, &liber->formae[ZEPHYRUM],
        &mores));
    campana_ictum_parare(&ictus);
    x = (f32*)piscina_allocare(c->piscina, EXEMPLA * magnitudo(f32));
    CREDO_NECESSE(x != NIHIL);
    memset(x, ZEPHYRUM, EXEMPLA * magnitudo(f32));
    campana_ictum_addere(&campana, &ictus, x, EXEMPLA);

    CREDO_GRADUS("quinque partes graves in altitudine sua sonant");
    per (k = ZEPHYRUM; k < V; k++)
    {
        duplex f = (duplex)campana.modi[k * II].frequentia;
        duplex v = _vis(x, n, f);

        CREDO_VERUM(v > 4.0 * _vis(x, n, f * 0.98));
        CREDO_VERUM(v > 4.0 * _vis(x, n, f * 1.02));
    }
    CREDO_VERUM(fabs((duplex)campana.modi[ZEPHYRUM].frequentia
        - 220.0) < 0.01);

    CREDO_GRADUS("mora mensurata datae par est, intra vicesimam");
    per (k = ZEPHYRUM; k < V; k++)
    {
        duplex f  = (duplex)campana.modi[k * II].frequentia;
        duplex t  = 60.0 * 2.0 / (20.0 * log10(_vis(x, n, f)
            / _vis(x + II * SONUS_FREQUENTIA, n, f)));
        duplex m = 0.965 * (duplex)campana.modi[k * II].mora;

        CREDO_VERUM(t > m * 0.95 && t < m * 1.05);
    }

    CREDO_GRADUS("acuta prius tacent: centrum per tempus descendit");
    CREDO_VERUM(_vis(x, n, 1324.8) > 0.2 * _vis(x, n, 220.0));
    CREDO_VERUM(_vis(x + IV * SONUS_FREQUENTIA, n, 1324.8)
        < 0.02 * _vis(x + IV * SONUS_FREQUENTIA, n, 220.0));
}

interior vacuum
_sectio_mores (
    CredoContextus* c)
{
    CampanaLiber* liber  = _librum(c);
    CampanaMores  m      = campanae_mores_ordinarii();
    CampanaMores  a;
         Campana  prima;
         Campana  altera;
    CampanaIctus  ictus;
             f32* x;
             f32* y;
             i32  k;
          duplex  summa  = 0.0;

    CREDO_NECESSE(liber != NIHIL);
    CREDO_NECESSE(campana_parare(&prima, liber->formae, &m));

    CREDO_GRADUS("summa modorum I: numquam ultra fines");
    per (k = ZEPHYRUM; k < prima.numerus; k++)
    {
        summa += (duplex)prima.modi[k].vis;
    }
    CREDO_VERUM(fabs(summa - 1.0) < 0.001);

    CREDO_GRADUS("magnitudo ex nota et nota ex magnitudine");
    a            = m;
    a.tonus      = 0.0f;
    a.diametrum  = prima.mores.diametrum;
    CREDO_NECESSE(campana_parare(&altera, liber->formae, &a));
    CREDO_VERUM(fabs((duplex)(altera.mores.tonus - 440.0f)) < 0.01);

    CREDO_GRADUS("crassior eadem nota: maior, gravior, diutius sonat");
    a             = m;
    a.crassitudo  = 1.4f;
    CREDO_NECESSE(campana_parare(&altera, liber->formae, &a));
    CREDO_VERUM(altera.pondus > prima.pondus * 2.0f);
    CREDO_VERUM(altera.modi[ZEPHYRUM].mora > prima.modi[ZEPHYRUM].mora);

    CREDO_GRADUS("malleus mollis acuta minus excitat");
    a          = m;
    a.duritia  = 0.1f;
    CREDO_NECESSE(campana_parare(&altera, liber->formae, &a));
    CREDO_VERUM(altera.modi[XX].vis < 0.4f * prima.modi[XX].vis);

    CREDO_GRADUS("fissa celeriter tacet");
    a          = m;
    a.fissura  = 0.8f;
    CREDO_NECESSE(campana_parare(&altera, liber->formae, &a));
    CREDO_VERUM(altera.modi[ZEPHYRUM].mora
        < 0.2f * prima.modi[ZEPHYRUM].mora);

    CREDO_GRADUS("nec nota nec magnitudo: recusatur");
    a.tonus = 0.0f;
    CREDO_FALSUM(campana_parare(&altera, liber->formae, &a));

    CREDO_GRADUS("procul acuta magis quam gravia pereunt");
    CREDO_VERUM(campana_aeris_pars(220.0f, 500.0f) > 0.9f);
    CREDO_VERUM(campana_aeris_pars(4000.0f, 500.0f) < 0.3f);
    CREDO_VERUM(campana_aeris_pars(4000.0f, 0.0f) == 1.0f);

    CREDO_GRADUS("fasciae duae simul ictum totum faciunt; idem semper");
    x = (f32*)piscina_allocare(c->piscina, EXEMPLA * magnitudo(f32));
    y = (f32*)piscina_allocare(c->piscina, EXEMPLA * magnitudo(f32));
    CREDO_NECESSE(x && y);
    memset(x, ZEPHYRUM, EXEMPLA * magnitudo(f32));
    memset(y, ZEPHYRUM, EXEMPLA * magnitudo(f32));
    campana_ictum_parare(&ictus);
    campana_ictum_addere(&prima, &ictus, x, EXEMPLA);
    ictus.frequentia_ad = 1300.0f;
    campana_ictum_addere(&prima, &ictus, y, EXEMPLA);
    ictus.frequentia_ad = 0.0f;
    ictus.frequentia_ab = 1300.0f;
    campana_ictum_addere(&prima, &ictus, y, EXEMPLA);
    summa = 0.0;
    per (k = ZEPHYRUM; k < EXEMPLA; k++)
    {
        summa = fabs((duplex)(x[k] - y[k])) > summa
            ? fabs((duplex)(x[k] - y[k])) : summa;
    }
    CREDO_VERUM(summa < 1.0e-5);

    CREDO_GRADUS("ictus extra exempla nihil tangit");
    ictus.initium = 100.0f;
    memset(y, ZEPHYRUM, EXEMPLA * magnitudo(f32));
    campana_ictum_addere(&prima, &ictus, y, EXEMPLA);
    CREDO_VERUM(y[EXEMPLA - I] == 0.0f);

    CREDO_GRADUS("finis lenitus ad silentium venit");
    campanae_finem_lenire(x, EXEMPLA, 1.0f);
    CREDO_VERUM(fabs((duplex)x[EXEMPLA - I]) < 1.0e-9);
}

interior vacuum
_sectio_liber (
    CredoContextus* c)
{
    CampanaLibriVitium vitium;

    CREDO_GRADUS("liber infixus campanas oppidi habet");
    {
        CampanaLiber* liber = _librum(c);

        CREDO_NECESSE(liber != NIHIL);
        CREDO_NON_NIHIL(campana_libri_invenire(liber, "oppidi"));
        CREDO_NON_NIHIL(campana_libri_invenire(liber, "oppidi_minor"));
        CREDO_NIHIL(campana_libri_invenire(liber, "nulla"));
    }

    CREDO_GRADUS("vitia cum linea nominantur");
    CREDO_NIHIL(_ex_textu(c, "<campanae>\n<tuba titulus=\"a\"/>"
        "\n</campanae>", &vitium));
    CREDO_AEQUALIS_I32(vitium.linea, II);
    CREDO_NIHIL(_ex_textu(c, "<campanae>\n<campana titulus=\"a\""
        " forma=\"abest\" tonus=\"440\"/>\n</campanae>", &vitium));
    CREDO_NON_NIHIL(strstr(vitium.causa, "no such forma"));
    CREDO_NIHIL(_ex_textu(c, "<campanae><forma titulus=\"f\""
        " tonus=\"400\" diametrum=\"1\"><pars ratio=\"1\" vis=\"1\""
        " mora=\"2\" color=\"3\"/></forma></campanae>", &vitium));
    CREDO_NON_NIHIL(strstr(vitium.causa, "attribute not known"));
    CREDO_NIHIL(_ex_textu(c, "<campanae><forma titulus=\"f\""
        " tonus=\"400\" diametrum=\"1\"><pars ratio=\"1\" vis=\"1\""
        " mora=\"2\"/></forma><campana titulus=\"a\" forma=\"f\""
        " tonus=\"-3\"/></campanae>", &vitium));
    CREDO_NON_NIHIL(strstr(vitium.causa, "out of range"));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "partes", _sectio_partes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "liber", _sectio_liber, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("campana", SECTIONES);
}
