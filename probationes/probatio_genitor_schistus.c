/* probatio_genitor_schistus.c - schistus: campus laminarum, et
 * scopulus cuius forma ex inclinatione nascitur. Digestum idem in
 * omni machina (mathematica.h, fixus.h). */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "genitor_schistus.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "schistus.h"
#include "schistus_superficies.h"
#include "stereometria.h"
#include <string.h>

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_genitor_schistus",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior vacuum
_ponere (
        GenitorPetitio* p,
    constans character* titulus,
                   f32  valor)
{
    s32 k = genitor_parametrum_invenire(genitor_schistus(), titulus);

    CREDO_NECESSE (k >= ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(genitor_schistus(), p, k,
        valor));
}

interior Statua*
_gignere (
    constans GenitorPetitio* p,
                    Piscina* piscina)
{
    Statua* s = genitor_gignere(genitor_schistus(), p, piscina);

    CREDO_NECESSE (s != NIHIL);
    redde s;
}

interior b32
_aequales (
    constans Statua* a,
    constans Statua* b)
{
    redde a->verticum == b->verticum && a->indicum == b->indicum
        && memcmp(a->positiones, b->positiones,
            (memoriae_index)a->verticum * III * magnitudo(f32))
            == ZEPHYRUM;
}

interior f32
_summum (
    constans Statua* s)
{
    f32 summum = -1000.0f;
    i32 k;

    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        si (s->positiones[k * III + I] > summum)
        {
            summum = s->positiones[k * III + I];
        }
    }
    redde summum;
}

/* pars areae supra humum cuius normalis a directione data minus
 * quam circiter VIII gradus abest */
interior f32
_pars_versa (
          constans Statua* s,
       StereometriaVector  directio)
{
    f32 tota   = 0.0f;
    f32 versa  = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < s->indicum; k += III)
    {
        StereometriaVector p[III];
        StereometriaVector n;
                       f32 area;
                       i32 a;

        per (a = ZEPHYRUM; a < III; a++)
        {
            constans f32* v = s->positiones + s->indices[k + a] * III;

            p[a] = stereometria_vector(v[ZEPHYRUM], v[I], v[II]);
        }
        si (p[ZEPHYRUM].y < 0.0f || p[I].y < 0.0f || p[II].y < 0.0f)
        {
            perge;
        }
        n = stereometria_crux(stereometria_subtrahere(p[I],
            p[ZEPHYRUM]), stereometria_subtrahere(p[II],
            p[ZEPHYRUM]));
        area = stereometria_longitudo(n);
        tota += area;
        si (   area > 0.0f && stereometria_productum(n, directio)
            > 0.99f * area)
        {
            versa += area;
        }
    }
    redde tota > 0.0f ? versa / tota : 0.0f;
}

/* in margine fracto t cum normali laminarum crescit, quaecumque
 * inclinatio est: striae laminas sequuntur. Materiae: III laminae,
 * deinde III fracturae */
interior vacuum
_striae_laminas_sequuntur (
          constans Statua* s,
       StereometriaVector  normalis)
{
    f32 tegula = SCHISTUS_SUPERFICIES_TEGULA
        / (12.0f * SCHISTUS_PEDES_PER_UNITATEM);
    i32 laminae    = ZEPHYRUM;
    i32 fracturae  = ZEPHYRUM;
    i32 errores    = ZEPHYRUM;
    i32 p;
    i32 k;

    per (p = ZEPHYRUM; p < s->partium; p++)
    {
        constans StatuaPars* pars = &s->partes[p];

        si (pars->materia < III)
        {
            laminae += pars->indicum;
            perge;
        }
        fracturae += pars->indicum;
        per (k = ZEPHYRUM; k + I < pars->indicum; k++)
        {
            i32 a = s->indices[pars->index_primus + k];
            i32 b = s->indices[pars->index_primus + k + I];
            f32 trans;
            f32 t;

            si (k % III == II)
            {
                perge;
            }
            trans = stereometria_productum(normalis,
                stereometria_vector(
                    s->positiones[b * III] - s->positiones[a * III],
                    s->positiones[b * III + I]
                        - s->positiones[a * III + I],
                    s->positiones[b * III + II]
                        - s->positiones[a * III + II])) / tegula;
            t = s->coordinatae[b * II + I] - s->coordinatae[a * II + I];
            errores += t - trans > 0.001f || trans - t > 0.001f
                ? I : ZEPHYRUM;
        }
    }
    CREDO_MAIOR_I32 (laminae, ZEPHYRUM);
    CREDO_MAIOR_I32 (fracturae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (errores, ZEPHYRUM);
}

interior vacuum
_sectio_campus (
    CredoContextus* c)
{
         GenitorPetitio p;
         SchistusCampus campus;
     StereometriaVector n;
                    f32 tenuissimus   = 1000.0f;
                    f32 crassissimus  = 0.0f;
                    f32 derivata[GENITOR_DERIVATA_MAXIMA];
                    s32 k;

    (vacuum)c;
    genitor_petitio_ordinaria(genitor_schistus(), &p);
    CREDO_FALSUM (schistus_campum_parare(NIHIL, &campus));
    CREDO_FALSUM (schistus_campum_parare(p.valores, NIHIL));
    CREDO_F32_PROXIMUS (schistus_fasciculi_locus(NIHIL, III), 0.0f,
        0.0f);

    CREDO_GRADUS("axes: directio 0 ad -z; laminae ad dextram cadunt");
    _ponere(&p, "directio", 0.0f);
    _ponere(&p, "inclinatio", 30.0f);
    CREDO_VERUM (schistus_campum_parare(p.valores, &campus));
    CREDO_F32_PROXIMUS (campus.directio.z, -1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (campus.normalis.x, 0.5f, 0.0001f);
    CREDO_F32_PROXIMUS (campus.normalis.y, 0.866025f, 0.0001f);
    CREDO_F32_PROXIMUS (campus.ascensus.x, -0.866025f, 0.0001f);
    CREDO_F32_PROXIMUS (campus.ascensus.y, 0.5f, 0.0001f);
    n = stereometria_crux(campus.directio, campus.ascensus);
    CREDO_F32_PROXIMUS (stereometria_productum(n, campus.normalis),
        1.0f, 0.0001f);

    CREDO_GRADUS("fasciculi: ordo servatur, crassitudo ter variat");
    _ponere(&p, "variatio", 0.8f);
    CREDO_VERUM (schistus_campum_parare(p.valores, &campus));
    per (k = -L; k < L; k++)
    {
        f32 crassa = schistus_fasciculi_locus(&campus, k + I)
            - schistus_fasciculi_locus(&campus, k);
        f32 lata = schistus_iuncturae_locus(&campus, III, k + I)
            - schistus_iuncturae_locus(&campus, III, k);

        CREDO_VERUM (crassa > 0.0f);
        CREDO_VERUM (lata > 0.0f);
        tenuissimus   = crassa < tenuissimus ? crassa : tenuissimus;
        crassissimus  = crassa > crassissimus ? crassa : crassissimus;
    }
    CREDO_VERUM (crassissimus > 3.0f * tenuissimus);
    /* iuncturae in margine fasciculi desinunt: vicinus alias habet */
    CREDO_VERUM (schistus_iuncturae_locus(&campus, III, ZEPHYRUM)
        != schistus_iuncturae_locus(&campus, IV, ZEPHYRUM));

    CREDO_GRADUS("regimen derivatum (3.3)");
    CREDO_AEQUALIS_I32 (genitor_derivata(genitor_schistus(), &p,
        derivata), SCHISTUS_DERIVATA);
    CREDO_F32_PROXIMUS (derivata[SCHISTUS_DERIVATUM_REGIMEN], 1.0f,
        0.0f);
    _ponere(&p, "inclinatio", 10.0f);
    (vacuum)genitor_derivata(genitor_schistus(), &p, derivata);
    CREDO_F32_PROXIMUS (derivata[SCHISTUS_DERIVATUM_REGIMEN], 0.0f,
        0.0f);
    _ponere(&p, "inclinatio", 65.0f);
    (vacuum)genitor_derivata(genitor_schistus(), &p, derivata);
    CREDO_F32_PROXIMUS (derivata[SCHISTUS_DERIVATUM_REGIMEN], 2.0f,
        0.0f);
}

/* laminae superficiem regunt: normalis earum in statua apparet, et
 * normalis inclinationis ALIUS non apparet */
interior vacuum
_sectio_inclinatio (
    CredoContextus* c)
{
    hic_manens constans f32  GRADUS[III]  = { 10.0f, 35.0f, 65.0f };
                    Piscina* piscina      = _piscina();
             GenitorPetitio  p;
             SchistusCampus  campi[III];
                        i32  semen;
                        i32  k;
                        i32  m;

    (vacuum)c;
    genitor_petitio_ordinaria(genitor_schistus(), &p);
    _ponere(&p, "unda_alta", 0.0f);
    per (k = ZEPHYRUM; k < III; k++)
    {
        _ponere(&p, "inclinatio", GRADUS[k]);
        CREDO_VERUM (schistus_campum_parare(p.valores, &campi[k]));
    }
    per (semen = I; semen <= IV; semen++)
    {
        p.semen = semen;
        per (k = ZEPHYRUM; k < III; k++)
        {
            Statua* s;
               f32  summum;

            CREDO_GRADUS("forma: laminae solae eodem inclinantur");
            _ponere(&p, "inclinatio", GRADUS[k]);
            s = _gignere(&p, piscina);
            CREDO_VERUM (_aequales(s, _gignere(&p, piscina)));
            CREDO_AEQUALIS_I32 (s->materiarum, VI);
            _striae_laminas_sequuntur(s, campi[k].normalis);
            CREDO_VERUM (_pars_versa(s, campi[k].normalis) > 0.15f);
            per (m = ZEPHYRUM; m < III; m++)
            {
                si (m != k)
                {
                    CREDO_VERUM (_pars_versa(s, campi[m].normalis)
                        < 0.05f);
                }
            }
            /* crista prope altitudinem petitam: XIV pedes */
            summum = _summum(s);
            CREDO_VERUM (summum > 4.5f && summum < 7.6f);
            piscina_vacare(piscina);
        }
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_parametra (
    CredoContextus* c)
{
    hic_manens constans character* constans MUTANTIA[] = {
        "directio", "fasciculus", "variatio", "spatium", "unda_alta",
        "longitudo", "latitudo", "altitudo", "fractura", "folia",
        "commissurae", "iuncturae", "hiatus", "rotunditas", "cella"
    };
    constans Genitor* g        = genitor_schistus();
             Piscina* piscina  = _piscina();
             Piscina* labor    = _piscina();
           Genitores  index;
      GenitorPetitio  p;
      GenitorPetitio  q;
              Statua* a;
                 i32  k;

    (vacuum)c;
    genitores_initiare(&index);
    CREDO_VERUM (genitores_ordinarios_addere(&index));
    CREDO_VERUM (genitores_invenire(&index, "schistus") == g);
    CREDO_VERUM (g->familia == &SCHISTUS_FAMILIA);
    CREDO_VERUM (g->gressibilis);

    genitor_petitio_ordinaria(g, &p);
    p.semen  = I;
    a        = _gignere(&p, piscina);
    per (k = ZEPHYRUM; k < (i32)(magnitudo(MUTANTIA)
        / magnitudo(MUTANTIA[ZEPHYRUM])); k++)
    {
        s32 i = genitor_parametrum_invenire(g, MUTANTIA[k]);

        CREDO_GRADUS(MUTANTIA[k]);
        CREDO_NECESSE (i >= ZEPHYRUM);
        q = p;
        /* duo gradus ab ordinario: uterque sensus sufficit */
        CREDO_VERUM (genitor_valorem_gradi(g, &q, i, -II)
            || genitor_valorem_gradi(g, &q, i, II));
        si (   q.valores[i] >= p.valores[i]
            && q.valores[i] <= p.valores[i])
        {
            CREDO_VERUM (genitor_valorem_gradi(g, &q, i, IV));
        }
        CREDO_FALSUM (_aequales(a, _gignere(&q, labor)));
        piscina_vacare(labor);
    }

    CREDO_GRADUS("reliquiae clivum mutant, sed non laminas planas");
    q = p;
    _ponere(&q, "reliquiae", 1.0f);
    CREDO_FALSUM (_aequales(a, _gignere(&q, piscina)));

    CREDO_GRADUS("tonus colorem solum mutat; tempus anni nihil");
    q = p;
    _ponere(&q, "tonus", 0.0f);
    CREDO_VERUM (_aequales(a, _gignere(&q, piscina)));
    CREDO_VERUM (memcmp(a->texturae[ZEPHYRUM].pixela,
        _gignere(&q, piscina)->texturae[ZEPHYRUM].pixela,
        MXXIV) != ZEPHYRUM);
    q              = p;
    q.tempus_anni  = GENITOR_HIEMS;
    CREDO_VERUM (_aequales(a, _gignere(&q, piscina)));
    piscina_destruere(labor);
    piscina_destruere(piscina);
}

/* fines parametrorum: semper statua, numquam ruina */
interior vacuum
_sectio_fines (
    CredoContextus* c)
{
    constans Genitor* g        = genitor_schistus();
             Piscina* piscina  = _piscina();
      GenitorPetitio  p;
                 s32  k;
                 i32  finis;

    (vacuum)c;
    per (k = ZEPHYRUM; k < (s32)genitor_parametra_numerus(g); k++)
    {
        constans GenitorParametrum* par = genitor_parametrum(g,
            (i32)k);

        per (finis = ZEPHYRUM; finis < II; finis++)
        {
            Statua* s;

            CREDO_GRADUS(par->titulus);
            genitor_petitio_ordinaria(g, &p);
            p.semen = VII;
            CREDO_VERUM (genitor_valorem_ponere(g, &p, k, finis
                ? par->maximum : par->minimum));
            s = genitor_gignere(g, &p, piscina);
            CREDO_NON_NIHIL (s);
            piscina_vacare(piscina);
        }
    }
    CREDO_GRADUS("omnia maxima, inclinatione plana et recta");
    per (finis = ZEPHYRUM; finis < II; finis++)
    {
        genitor_petitio_ordinaria(g, &p);
        _ponere(&p, "inclinatio", finis ? 90.0f : 0.0f);
        _ponere(&p, "longitudo", 60.0f);
        _ponere(&p, "latitudo", 40.0f);
        _ponere(&p, "altitudo", 40.0f);
        _ponere(&p, "cella", 3.0f);
        CREDO_NON_NIHIL (genitor_gignere(g, &p, piscina));
        piscina_vacare(piscina);
    }
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "campus", _sectio_campus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "inclinatio", _sectio_inclinatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "parametra", _sectio_parametra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_schistus", SECTIONES);
}
