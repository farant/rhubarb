/* probatio_sonus_brevis.c - sonus brevis sine exitu soni: paratur,
 * plagulam anteponit, clausus tacet */
#include "latina.h"
#include "credo.h"
#include "sonitus.h"
#include "sonus_brevis.h"
#include <string.h>

interior b32
_nusquam (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    i32* vocata = (i32*)contextus;

    (vacuum)fons;
    (vacuum)mensura;
    (*vocata)++;
    via[ZEPHYRUM] = '\0';
    redde FALSUM;
}

interior vacuum
_sectio_parare (
    CredoContextus* c)
{
                 SonusAmbiens  s;
            SonusAmbiensForma  forma;
                  SonusBrevis  a;
                  SonusBrevis  b;
                          i32  vocata  = ZEPHYRUM;
                          f32  apex    = 0.0f;
                          i32  k;
    constans SonitusParametra* p = sonitus_praeparatum("punctum");

    CREDO_NECESSE(p != NIHIL);
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.titulus    = "probatio";
    forma.volumen    = 1.0f;
    forma.via        = _nusquam;
    forma.contextus  = &vocata;
    CREDO_NECESSE(sonus_ambiens_initiare(&s, &forma, c->piscina));

    CREDO_GRADUS("sine plagula: sonitus generatus, semper idem");
    CREDO_VERUM(sonus_brevis_parare(&s, "nummus", p, III, &a));
    CREDO_AEQUALIS_I32(vocata, I);
    CREDO_VERUM(sonus_brevis_parare(&s, NIHIL, p, III, &b));
    CREDO_AEQUALIS_I32(vocata, I);
    CREDO_AEQUALIS_I32(a.longitudo, sonitus_longitudo(p, III));
    CREDO_NECESSE(a.longitudo == b.longitudo);
    CREDO_VERUM(memcmp(a.exempla, b.exempla,
        (memoriae_index)a.longitudo * magnitudo(f32)) == ZEPHYRUM);
    per (k = ZEPHYRUM; k < a.longitudo; k++)
    {
        apex = a.exempla[k] > apex ? a.exempla[k] : apex;
    }
    CREDO_VERUM(apex > 0.05f && apex <= 1.0f);

    CREDO_GRADUS("exitus clausus: nihil sonat, nihil frangitur");
    CREDO_FALSUM(sonus_brevis_sonare(&s, &a, 1.0f, 0.0f));
    CREDO_AEQUALIS_I32(s.sonatae, ZEPHYRUM);

    CREDO_GRADUS("nec plagula nec sonitus: vacuus");
    CREDO_FALSUM(sonus_brevis_parare(&s, "nummus", NIHIL, III, &a));
    CREDO_NIHIL(a.exempla);
    memset(&s, ZEPHYRUM, magnitudo(s));
    CREDO_FALSUM(sonus_brevis_parare(&s, NIHIL, p, III, &a));
}

interior vacuum
_sectio_concursus (
    CredoContextus* c)
{
    SonusConcursus turba;
               s64 licet[II];
               s64 t        = (s64)SONUS_FREQUENTIA;
               s64 secunda  = (s64)SONUS_FREQUENTIA;
               f32 prior;
               f32 lucrum;
               i32 k;

    (vacuum)c;
    memset(&turba, ZEPHYRUM, magnitudo(turba));
    memset(licet, ZEPHYRUM, magnitudo(licet));

    CREDO_GRADUS("ictus solus plene sonat, statim iteratus tacet");
    CREDO_AEQUALIS_F32(sonus_concursus_lucrum(&turba, &licet[ZEPHYRUM],
        t, 1.0f), 1.0f);
    CREDO_AEQUALIS_F32(sonus_concursus_lucrum(&turba, &licet[ZEPHYRUM],
        t + secunda / C, 1.0f), 0.0f);

    CREDO_GRADUS("alius sonus eodem tempore sonat, sed lenior");
    prior = sonus_concursus_lucrum(&turba, &licet[I], t, 1.0f);
    CREDO_VERUM(prior > 0.3f && prior < 0.9f);

    CREDO_GRADUS("turba continua: lenis, numquam muta");
    per (k = I; k <= XL; k++)
    {
        lucrum = sonus_concursus_lucrum(&turba, &licet[k % II],
            t + (s64)k * secunda / VIII, 1.0f);
        CREDO_VERUM(lucrum > 0.2f && lucrum < 0.9f);
    }

    CREDO_GRADUS("post silentium iterum plene");
    t += XV * secunda;
    CREDO_VERUM(sonus_concursus_lucrum(&turba, &licet[ZEPHYRUM], t,
        1.0f) > 0.99f);

    CREDO_GRADUS("horologium denuo incipit: non tacet");
    CREDO_AEQUALIS_F32(sonus_concursus_lucrum(&turba, &licet[ZEPHYRUM],
        ZEPHYRUM, 1.0f), 1.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "parare", _sectio_parare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "concursus", _sectio_concursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sonus_brevis", SECTIONES);
}
