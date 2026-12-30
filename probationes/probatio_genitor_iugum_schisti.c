/* probatio_genitor_iugum_schisti.c - pinnae: tenues, altae, secundum
 * directionem longae, in semine constantes */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "genitor_iugum_schisti.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "schistus.h"
#include "stereometria.h"
#include <string.h>

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_iugum_schisti",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior vacuum
_ponere (
        GenitorPetitio* p,
    constans character* titulus,
                   f32  valor)
{
    s32 k = genitor_parametrum_invenire(genitor_iugum_schisti(),
        titulus);

    CREDO_NECESSE (k >= ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(genitor_iugum_schisti(), p, k,
        valor));
}

/* iugum parvum, craticula crassa, sine ruina: clivus versus +x
 * descendit, crista secundum z currit */
interior vacuum
_parvum_petere (
    GenitorPetitio* p)
{
    genitor_petitio_ordinaria(genitor_iugum_schisti(), p);
    _ponere(p, "longitudo", 50.0f);
    _ponere(p, "altitudo", 18.0f);
    _ponere(p, "cella", 1.0f);
    _ponere(p, "inclinatio", 30.0f);
    _ponere(p, "directio", 0.0f);
    _ponere(p, "ruina", 0.0f);
}

interior Statua*
_gignere (
    constans GenitorPetitio* p,
                    Piscina* piscina)
{
    Statua* s = genitor_gignere(genitor_iugum_schisti(), p, piscina);

    CREDO_NECESSE (s != NIHIL);
    redde s;
}

/* area facierum quae ad latus signi dati (x) spectant; *laminae: pars
 * eius cuius normalis normalis laminae est */
interior f32
_area_lateris (
      constans Statua* s,
                  f32  signum,
   StereometriaVector  normalis,
                  f32* laminae)
{
    f32 tota   = 0.0f;
    f32 versa  = 0.0f;
    i32 k;
    i32 a;

    per (k = ZEPHYRUM; k + II < s->indicum; k += III)
    {
        StereometriaVector p[III];
        StereometriaVector n;
                       f32 area;

        per (a = ZEPHYRUM; a < III; a++)
        {
            constans f32* v = s->positiones + s->indices[k + a] * III;

            p[a] = stereometria_vector(v[ZEPHYRUM], v[I], v[II]);
        }
        n = stereometria_crux(stereometria_subtrahere(p[I],
            p[ZEPHYRUM]), stereometria_subtrahere(p[II],
            p[ZEPHYRUM]));
        area = stereometria_longitudo(n);
        si (n.x * signum > 0.2f * area)
        {
            tota += area;
            versa += stereometria_productum(n, normalis)
                > 0.97f * area ? area : 0.0f;
        }
    }
    *laminae = tota > 0.0f ? versa / tota : 0.0f;
    redde tota;
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
    Genitores index;

    (vacuum)c;
    genitores_initiare(&index);
    CREDO_VERUM (genitores_ordinarios_addere(&index));
    CREDO_VERUM (genitores_invenire(&index, "iugum_schisti")
        == genitor_iugum_schisti());
}

interior vacuum
_sectio_latera (
    CredoContextus* c)
{
    /* inclinatio 30, descensus versus +x */
    StereometriaVector normalis = stereometria_vector(0.5f, 0.8660254f,
        0.0f);
        GenitorPetitio  p;
                Statua* s;
                Statua* t;
                   f32  clivus;
                   f32  frons;
                   f32  laminae_clivi;
                   f32  laminae_frontis;
               Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _parvum_petere(&p);
    s = _gignere(&p, piscina);
    t = _gignere(&p, piscina);
    CREDO_VERUM (s->verticum == t->verticum
        && memcmp(s->positiones, t->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32))
            == ZEPHYRUM);
    clivus  = _area_lateris(s, 1.0f, normalis, &laminae_clivi);
    frons   = _area_lateris(s, -1.0f, normalis, &laminae_frontis);
    CREDO_VERUM (clivus > 0.0f && frons > 0.0f);
    /* clivus lamina est; frons laminas numquam ostendit */
    CREDO_VERUM (laminae_clivi > 0.6f);
    CREDO_VERUM (laminae_frontis < 0.05f);
    piscina_destruere(piscina);
}

/* inclinatio extra fines ad proximum redit */
interior vacuum
_sectio_fines (
    CredoContextus* c)
{
    GenitorPetitio  p;
            Statua* s;
            Statua* t;
           Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _parvum_petere(&p);
    _ponere(&p, "inclinatio", 85.0f);
    s = _gignere(&p, piscina);
    _ponere(&p, "inclinatio", 50.0f);
    t = _gignere(&p, piscina);
    CREDO_VERUM (s->verticum == t->verticum
        && memcmp(s->positiones, t->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32))
            == ZEPHYRUM);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { "latera", _sectio_latera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_iugum_schisti", SECTIONES);
}
