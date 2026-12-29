/* probatio_sonus_perpetuus.c - tabula iterans sine exitu soni: strata
 * mixta, sine iunctura; sine alimento tacet */
#include "latina.h"
#include "credo.h"
#include "sonitus.h"
#include "sonus_perpetuus.h"
#include <math.h>
#include <string.h>

interior b32
_nusquam (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    (vacuum)contextus;
    (vacuum)fons;
    (vacuum)mensura;
    via[ZEPHYRUM] = '\0';
    redde FALSUM;
}

interior vacuum
_sonum_initiare (
    CredoContextus* c,
      SonusAmbiens* s)
{
    SonusAmbiensForma forma;

    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.titulus  = "probatio";
    forma.volumen  = 1.0f;
    forma.via      = _nusquam;
    CREDO_NECESSE(sonus_ambiens_initiare(s, &forma, c->piscina));
}

interior vacuum
_sectio_parare (
    CredoContextus* c)
{
        SonusAmbiens s;
      SonusPerpetuus p;
      SonusPerpetuus q;
    SonitusParametra strata[II];
                 f32 maximus  = 0.0f;
                 f32 apex     = 0.0f;
                 i32 k;

    _sonum_initiare(c, &s);
    strata[ZEPHYRUM]  = *sonitus_praeparatum("ventus");
    strata[I]         = *sonitus_praeparatum("rivus");

    CREDO_GRADUS("strata duo in tabulam unam, semper eadem");
    CREDO_NECESSE(sonus_perpetuus_parare(&p, &s, "rotae", strata, II,
        III));
    CREDO_NECESSE(sonus_perpetuus_parare(&q, &s, NIHIL, strata, II,
        III));
    CREDO_VERUM(p.longitudo > IV * SONUS_FREQUENTIA);
    CREDO_NECESSE(p.longitudo == q.longitudo);
    CREDO_VERUM(memcmp(p.exempla, q.exempla,
        (memoriae_index)p.longitudo * magnitudo(f32)) == ZEPHYRUM);

    CREDO_GRADUS("iunctura circuli saltum maiorem ceteris non facit");
    per (k = I; k < p.longitudo; k++)
    {
        f32 saltus = (f32)fabs((f64)(p.exempla[k] - p.exempla[k - I]));

        maximus  = saltus > maximus ? saltus : maximus;
        apex     = p.exempla[k] > apex ? p.exempla[k] : apex;
    }
    CREDO_VERUM(apex > 0.05f && apex <= 1.0f);
    CREDO_VERUM((f32)fabs((f64)(p.exempla[ZEPHYRUM]
        - p.exempla[p.longitudo - I])) <= maximus);

    CREDO_GRADUS("nec plagula nec strata: tacet, nihil frangitur");
    CREDO_FALSUM(sonus_perpetuus_parare(&q, &s, "rotae", NIHIL,
        ZEPHYRUM, III));
    CREDO_NIHIL(q.exempla);
    sonus_perpetuus_ponere(&q, 1.0f, 0.0f);
    sonus_perpetuus_curare(&q, XVI);
    CREDO_FALSUM(sonus_perpetuus_parare(&q, NIHIL, NIHIL, strata, II,
        III));
}

interior vacuum
_sectio_alimentum (
    CredoContextus* c)
{
        SonusAmbiens s;
      SonusPerpetuus p;
    SonitusParametra stratum;

    _sonum_initiare(c, &s);
    stratum = *sonitus_praeparatum("ventus");
    CREDO_NECESSE(sonus_perpetuus_parare(&p, &s, NIHIL, &stratum, I,
        III));

    CREDO_GRADUS("lucrum et positio coercentur");
    sonus_perpetuus_ponere(&p, 3.0f, -4.0f);
    CREDO_VERUM(p.lucrum == 1.0f && p.positio == -1.0f);
    sonus_perpetuus_ponere(&p, -3.0f, 0.0f);
    CREDO_VERUM(p.lucrum == 0.0f);

    CREDO_GRADUS("gradibus alitur, sine eis cadit");
    sonus_perpetuus_ponere(&p, 0.5f, 0.0f);
    sonus_perpetuus_curare(&p, XVI);
    CREDO_VERUM(p.lucrum == 0.5f);
    sonus_perpetuus_curare(&p, SONUS_PERPETUUS_ALIMENTUM);
    CREDO_VERUM(p.lucrum == 0.0f);

    CREDO_GRADUS("exitus clausus: vox nulla capta est");
    CREDO_VERUM(mixtura_ansa_nulla(p.ansa));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "parare", _sectio_parare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "alimentum", _sectio_alimentum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sonus_perpetuus", SECTIONES);
}
