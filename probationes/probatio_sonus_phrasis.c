/* probatio_sonus_phrasis.c - phrases soni et liber earum */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "chorda.h"
#include "internamentum.h"
#include "sonus_phrasis.h"
#include "sonus_phrasis_liber.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define CAPACITAS  (II * SONUS_FREQUENTIA)

hic_manens f32 _exempla[CAPACITAS];
hic_manens f32 _altera[CAPACITAS];

/* frequentia per transitus sursum in fenestra (Hz) */
interior f64
_frequentia (
    constans f32* e,
             i32  ab,
             i32  ad)
{
    i32 n        = ZEPHYRUM;
    i32 primus   = ZEPHYRUM;
    i32 ultimus  = ZEPHYRUM;
    i32 k;

    per (k = ab + I; k < ad; k++)
    {
        si (e[k - I] < 0.0f && e[k] >= 0.0f)
        {
            primus   = n ? primus : k;
            ultimus  = k;
            n++;
        }
    }
    redde n > I ? (f64)(n - I) * (f64)SONUS_FREQUENTIA
        / (f64)(ultimus - primus) : 0.0;
}

interior f64
_energia (
    constans f32* e,
             i32  ab,
             i32  ad)
{
    f64 summa = 0.0;
    i32 k;

    per (k = ab; k < ad; k++)
    {
        summa += (f64)e[k] * (f64)e[k];
    }
    redde sqrt(summa / (f64)(ad - ab));
}

interior b32
_prope (
    f64 a,
    f64 b,
    f64 pars)
{
    redde fabs(a - b) <= pars * fabs(b);
}

interior vacuum
_sectio_curva (
    CredoContextus* c)
{
     SonusPhrasis  p;
    SonusSyllaba*  y;
              i32  n;

    (vacuum)c;
    CREDO_GRADUS("punctum unum: altitudo recta");
    sonus_phrasim_parare(&p);
    y = sonus_phrasi_syllabam_addere(&p, 0.0f, 0.5f);
    CREDO_NECESSE(y != NIHIL);
    y->numerus           = I;
    y->puncta[ZEPHYRUM]  = 1000.0f;
    n = sonus_phrasim_reddere(&p, _exempla, CAPACITAS);
    CREDO_AEQUALIS_I32(n, sonus_phrasis_longitudo(&p));
    CREDO_VERUM(_prope(_frequentia(_exempla, 4800, 19200), 1000.0,
        0.002));

    CREDO_GRADUS("puncta locata: curva per ea transit");
    y->numerus     = IV;
    y->locata      = VERUM;
    y->puncta[I]   = 2000.0f;
    y->puncta[II]  = 2000.0f;
    y->puncta[III] = 1000.0f;
    y->loca[I]     = 0.4f;
    y->loca[II]    = 0.6f;
    y->loca[III]   = 1.0f;
    (vacuum)sonus_phrasim_reddere(&p, _exempla, CAPACITAS);
    CREDO_VERUM(_prope(_frequentia(_exempla, 9700, 14300), 2000.0,
        0.005));
    CREDO_VERUM(_frequentia(_exempla, 200, 1200) < 1150.0);

    CREDO_GRADUS("capacitas numquam exceditur");
    _exempla[C] = 7.0f;
    CREDO_AEQUALIS_I32(sonus_phrasim_reddere(&p, _exempla, C), C);
    CREDO_VERUM(_exempla[C] == 7.0f);
}

interior vacuum
_sectio_voces_duae (
    CredoContextus* c)
{
    SonusPhrasis  p;
    SonusPhrasis  sola;
    SonusSyllaba* y;
             i32  n;
             i32  k;
             i32  diversa = ZEPHYRUM;

    (vacuum)c;
    sonus_phrasim_parare(&p);
    y = sonus_phrasi_syllabam_addere(&p, 0.0f, 0.3f);
    y->numerus           = I;
    y->puncta[ZEPHYRUM]  = 2000.0f;
    y->vis               = 0.4f;
    y = sonus_phrasi_syllabam_addere(&p, 0.0f, 0.3f);
    y->numerus           = I;
    y->puncta[ZEPHYRUM]  = 2700.0f;
    y->vis               = 0.4f;
    n = sonus_phrasim_reddere(&p, _exempla, CAPACITAS);
    sola          = p;
    sola.numerus  = I;
    (vacuum)sonus_phrasim_reddere(&sola, _altera, CAPACITAS);
    sola.syllabae[ZEPHYRUM] = p.syllabae[I];
    CREDO_GRADUS("summa duarum = utraque addita");
    per (k = ZEPHYRUM; k < n; k++)
    {
        _exempla[k] = _exempla[k] - _altera[k];
    }
    (vacuum)sonus_phrasim_reddere(&sola, _altera, CAPACITAS);
    per (k = ZEPHYRUM; k < n; k++)
    {
        diversa += fabs((f64)(_exempla[k] - _altera[k])) > 1.0e-5
            ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(diversa, ZEPHYRUM);
}

interior vacuum
_sectio_spiritus (
    CredoContextus* c)
{
    SonusPhrasis  p;
    SonusSyllaba* y;
             i32  n;
             f64  angustus;
             f64  latus;

    (vacuum)c;
    sonus_phrasim_parare(&p);
    y = sonus_phrasi_syllabam_addere(&p, 0.0f, 0.6f);
    y->spiritus             = 1.0f;
    y->spiritus_frequentia  = 3000.0f;
    y->spiritus_acumen      = 12.0f;
    n = sonus_phrasim_reddere(&p, _exempla, CAPACITAS);
    CREDO_GRADUS("strepitus circa frequentiam suam stat");
    CREDO_VERUM(_prope(_frequentia(_exempla, 2400, 20000), 3000.0,
        0.12));
    angustus = _energia(_exempla, 2400, 18000);
    y->spiritus_acumen = 1.0f;
    (vacuum)sonus_phrasim_reddere(&p, _altera, CAPACITAS);
    latus = _energia(_altera, 2400, 18000);
    CREDO_GRADUS("angustus et latus aeque fere sonant");
    CREDO_VERUM(angustus > 0.08 && angustus / latus > 0.6
        && angustus / latus < 1.6);
    CREDO_GRADUS("idem semen, idem strepitus; aliud, alius");
    y->spiritus_acumen = 12.0f;
    (vacuum)sonus_phrasim_reddere(&p, _altera, CAPACITAS);
    CREDO_VERUM(memcmp(_exempla, _altera,
        (memoriae_index)n * magnitudo(f32)) == ZEPHYRUM);
    y->semen = 99;
    (vacuum)sonus_phrasim_reddere(&p, _altera, CAPACITAS);
    CREDO_VERUM(memcmp(_exempla, _altera,
        (memoriae_index)n * magnitudo(f32)) != ZEPHYRUM);

    CREDO_GRADUS("raucitas crescens: finis debilior fit");
    sonus_phrasim_parare(&p);
    y = sonus_phrasi_syllabam_addere(&p, 0.0f, 0.5f);
    y->numerus           = I;
    y->puncta[ZEPHYRUM]  = 1500.0f;
    y->impetus           = 0.0;
    y->cadens            = 0.0;
    y->raucitas_mutatio  = 1.0f;
    (vacuum)sonus_phrasim_reddere(&p, _exempla, CAPACITAS);
    CREDO_VERUM(_energia(_exempla, ZEPHYRUM, 4800)
        > 1.3 * _energia(_exempla, 19200, 24000));
}

interior vacuum
_sectio_ictus (
    CredoContextus* c)
{
    SonusPhrasis  p;
    SonusSyllaba* y;
             i32  k;

    (vacuum)c;
    sonus_phrasim_parare(&p);
    y = sonus_phrasi_ictum_addere(&p, 0.1f, 0.8f);
    CREDO_NECESSE(y != NIHIL);
    CREDO_VERUM(sonus_ictui_modum_addere(y, 800.0f, 1.0f, 0.2f));
    CREDO_GRADUS("ante ictum silentium; modus suo loco sonat et"
        " evanescit");
    (vacuum)sonus_phrasim_reddere(&p, _exempla, CAPACITAS);
    CREDO_VERUM(_energia(_exempla, ZEPHYRUM, 4790) == 0.0);
    CREDO_VERUM(_prope(_frequentia(_exempla, 4800, 9600), 800.0, 0.01));
    CREDO_VERUM(_energia(_exempla, 4800, 6000)
        > 20.0 * _energia(_exempla, 11000, 14000));
    CREDO_GRADUS("modi sex, non plures");
    per (k = I; k < SONUS_PHRASIS_MODI; k++)
    {
        CREDO_VERUM(sonus_ictui_modum_addere(y, 900.0f, 0.1f, 0.1f));
    }
    CREDO_FALSUM(sonus_ictui_modum_addere(y, 900.0f, 0.1f, 0.1f));
    CREDO_GRADUS("phrasis plena syllabam recusat et id dicit");
    dum (sonus_phrasi_syllabam_addere(&p, 0.0f, 0.1f))
    {
        perge;
    }
    CREDO_AEQUALIS_I32(p.numerus, SONUS_PHRASIS_SYLLABAE);
    CREDO_VERUM(p.deest);
}

interior SonusPhrasisLiber*
_legere (
    constans character* textus,
               Piscina* piscina,
    SonusPhrasisVitium* vitium)
{
    redde sonus_phrasis_librum_legere(chorda_ex_literis(textus,
        piscina), piscina, internamentum_creare(piscina), vitium);
}

interior vacuum
_sectio_liber (
    CredoContextus* c)
{
              Piscina* piscina = piscina_generare_dynamicum("phrasis",
                  (memoriae_index)MXXIV * CCLVI);
    SonusPhrasisLiber* liber;
    SonusPhrasisVitium vitium;
         SonusPhrasis  p;
         SonusPhrasis  q;
                  i32  index;

    (vacuum)c;
    liber = _legere(
        "<voces><!-- nota -->\n"
        "<vox titulus=\"a\" semen=\"3\" amplitudo=\"0.5\">\n"
        " <iteratio numerus=\"4\" mora_ratio=\"0.5\" vis_ratio=\"0.5\""
        " altitudo_ratio=\"2\">\n"
        "  <syllaba mora=\"0.1\" altitudo=\"100 200\" vis=\"0.8\"/>\n"
        "  <syllaba simul=\"verum\" mora=\"0.2\" altitudo=\"300\"/>\n"
        "  <silentium mora=\"0.4\"/>\n"
        " </iteratio>\n"
        " <syllaba vice=\"1/2\" mora=\"0.1\" altitudo=\"50\"/>\n"
        "</vox>\n"
        "<vox titulus=\"b\">\n"
        " <iteratio numerus=\"3\">\n"
        "  <numerus titulus=\"f\" est=\"500..600\"/>\n"
        "  <syllaba nisi=\"1/3\" mora=\"0.1\" altitudo=\"f f*2\"/>\n"
        "  <ictus ordo=\"1/3\" modi=\"700:1:0.3 900:0.5:0.1\"/>\n"
        "  <silentium passus=\"0.25\"/>\n"
        " </iteratio>\n"
        "</vox></voces>", piscina, &vitium);
    si (!liber)
    {
        imprimere("vitium: %u: %s\n", (insignatus integer)vitium.linea,
            vitium.causa);
    }
    CREDO_NECESSE(liber != NIHIL);
    CREDO_AEQUALIS_I32(sonus_phrasis_libri_numerus(liber), II);
    CREDO_VERUM(strcmp(sonus_phrasis_libri_titulus(liber, I), "b")
        == ZEPHYRUM);
    CREDO_VERUM(sonus_phrasis_libri_titulus(liber, II) == NIHIL);
    CREDO_VERUM(sonus_phrasis_libri_amplitudo(liber, ZEPHYRUM) == 0.5f);
    CREDO_VERUM(sonus_phrasis_libri_amplitudo(liber, I) == 1.0f);
    CREDO_FALSUM(sonus_phrasis_libri_invenire(liber, "c", &index));

    CREDO_GRADUS("rationes per vices crescunt; vox altera simul");
    CREDO_VERUM(sonus_phrasis_libri_phrasis(liber, ZEPHYRUM, ZEPHYRUM,
        &p));
    CREDO_AEQUALIS_I32(p.numerus, VIII);
    CREDO_VERUM(p.syllabae[I].initium == p.syllabae[ZEPHYRUM].initium);
    CREDO_VERUM(_prope((f64)p.syllabae[II].initium, 0.61, 1.0e-4));
    CREDO_VERUM(_prope((f64)p.syllabae[IV].initium, 1.01, 1.0e-4));
    CREDO_VERUM(_prope((f64)p.syllabae[II].vis, 0.4, 1.0e-4));
    CREDO_VERUM(p.syllabae[IV].puncta[I] == 800.0f);

    CREDO_GRADUS("vice varietatem sequitur");
    CREDO_VERUM(sonus_phrasis_libri_phrasis(liber, ZEPHYRUM, I, &p));
    CREDO_AEQUALIS_I32(p.numerus, IX);

    CREDO_GRADUS("sors: eadem varietas eadem, alia alia");
    CREDO_VERUM(sonus_phrasis_libri_phrasis(liber, I, II, &p));
    CREDO_VERUM(sonus_phrasis_libri_phrasis(liber, I, II, &q));
    CREDO_VERUM(memcmp(&p, &q, magnitudo(p)) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(p.numerus, III);
    CREDO_VERUM(p.syllabae[I].genus == SONUS_SYLLABA_ICTUS);
    CREDO_AEQUALIS_I32(p.syllabae[I].modorum, II);
    CREDO_VERUM(p.syllabae[II].puncta[I]
        == p.syllabae[II].puncta[ZEPHYRUM] * 2.0f);
    CREDO_VERUM(p.syllabae[ZEPHYRUM].puncta[ZEPHYRUM] >= 500.0f
        && p.syllabae[ZEPHYRUM].puncta[ZEPHYRUM] < 600.0f);
    CREDO_VERUM(_prope((f64)(p.syllabae[II].initium
        - p.syllabae[I].initium), 0.25, 1.0e-3));
    CREDO_VERUM(sonus_phrasis_libri_phrasis(liber, I, III, &q));
    CREDO_VERUM(p.syllabae[ZEPHYRUM].puncta[ZEPHYRUM]
        != q.syllabae[ZEPHYRUM].puncta[ZEPHYRUM]);
    CREDO_FALSUM(sonus_phrasis_libri_phrasis(liber, II, ZEPHYRUM, &q));
    piscina_destruere(piscina);
}

nomen structura {
    constans character* corpus;
                   i32  linea;
    constans character* causa;
} Vitiosum;

interior vacuum
_sectio_vitia (
    CredoContextus* c)
{
    hic_manens constans Vitiosum VITIOSA[] = {
        { "\n<syllaba mora=\"0.1\" altitudo=\"g\"/>", II,
          "pitch not understood" },
        { "<syllaba altitudo=\"100\"/>", I, "mora is missing" },
        { "<syllaba mora=\"0.1\"/>", I, "altitudo is missing" },
        { "<syllaba mora=\"0.1x\" altitudo=\"9\"/>", I,
          "value not understood" },
        { "\n\n<syllaba mora=\"0.1\" altitudo=\"9\" viss=\"1\"/>", III,
          "unknown attribute" },
        { "<syllaba mora=\"0.1\" altitudo=\"9 8@0.5 7 6\"/>", I,
          "middle pitches need a place" },
        { "<syllaba mora=\"0.1\" altitudo=\"9 8@0.5 7@0.4 6\"/>", I,
          "bad place after @" },
        { "<syllaba mora=\"0.1\" altitudo=\"1 2 3 4 5 6 7 8 9\"/>", I,
          "too many pitches" },
        { "<syllaba mora=\"0.1\" altitudo=\"9\" ordo=\"2/2\"/>", I,
          "expected something like 0/2" },
        { "<syllaba mora=\"0.1\" altitudo=\"9\" simul=\"ita\"/>", I,
          "simul is verum or falsum" },
        { "<ictus modi=\"700:1\"/>", I,
          "expected pitch:strength:seconds" },
        { "<silentium/>", I, "needs mora or passus" },
        { "<iteratio numerus=\"65\"/>", I, "numerus is 0 to 64" },
        { "<numerus titulus=\"3\" est=\"4\"/>", I,
          "a number needs a name" },
        { "<cantus/>", I, "unknown element" },
        { "verba", I, "text between elements" }
    };
              Piscina* piscina = piscina_generare_dynamicum("vitia",
                  (memoriae_index)MXXIV * CCLVI);
    SonusPhrasisVitium vitium;
         SonusPhrasis  p;
    SonusPhrasisLiber* liber;
            character  textus[CDXC];
                  i32  k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < (i32)(magnitudo(VITIOSA)
        / magnitudo(VITIOSA[ZEPHYRUM])); k++)
    {
        CREDO_GRADUS(VITIOSA[k].causa);
        sprintf(textus, "<voces><vox titulus=\"a\">%s</vox></voces>",
            VITIOSA[k].corpus);
        CREDO_VERUM(_legere(textus, piscina, &vitium) == NIHIL);
        CREDO_VERUM(strstr(vitium.causa, VITIOSA[k].causa) != NIHIL);
        CREDO_AEQUALIS_I32(vitium.linea, VITIOSA[k].linea);
    }
    CREDO_GRADUS("liber fractus, radix aliena, titulus geminus");
    CREDO_VERUM(_legere("<voces><vox", piscina, &vitium) == NIHIL);
    CREDO_VERUM(vitium.causa[ZEPHYRUM] != '\0');
    CREDO_VERUM(_legere("<aves/>", piscina, &vitium) == NIHIL);
    CREDO_VERUM(_legere("<voces><vox titulus=\"a\"/>"
        "<vox titulus=\"a\"/>"
        "</voces>", piscina, NIHIL) == NIHIL);
    CREDO_VERUM(_legere("", piscina, &vitium) == NIHIL);

    CREDO_GRADUS("syllabae nimiae: FALSUM, non ruina");
    liber = _legere("<voces><vox titulus=\"a\">"
        "<iteratio numerus=\"64\">"
        "<iteratio numerus=\"64\"><syllaba mora=\"0.01\""
        " altitudo=\"900\"/></iteratio></iteratio></vox></voces>",
        piscina, &vitium);
    CREDO_NECESSE(liber != NIHIL);
    CREDO_FALSUM(sonus_phrasis_libri_phrasis(liber, ZEPHYRUM, ZEPHYRUM,
        &p));
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "curva", _sectio_curva, NIHIL, NIHIL, NIHIL, NIHIL },
    { "voces_duae", _sectio_voces_duae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "spiritus", _sectio_spiritus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ictus", _sectio_ictus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "liber", _sectio_liber, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitia", _sectio_vitia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("sonus_phrasis", SECTIONES);
}
