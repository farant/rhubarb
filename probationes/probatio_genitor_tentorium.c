/* probatio_genitor_tentorium.c - tentoria genita: determinata, intra
 * mensuras petitas, os ad +z apertum, parametra singula quid mutent,
 * varietas. Digestum idem in omni machina. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "genitor_tentorium.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include <string.h>

nomen structura {
    f32 imum[III];
    f32 summum[III];
} Fines;

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_genitor_tentorium",
        (memoriae_index)IV * MXXIV * MXXIV);
}

interior Fines
_fines (
    constans Statua* s)
{
    Fines f;
      i32 k;
      i32 c;

    per (c = ZEPHYRUM; c < III; c++)
    {
        f.imum[c]    = 1000.0f;
        f.summum[c]  = -1000.0f;
    }
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        per (c = ZEPHYRUM; c < III; c++)
        {
            f32 x = s->positiones[k * III + c];

            f.imum[c]    = x < f.imum[c] ? x : f.imum[c];
            f.summum[c]  = x > f.summum[c] ? x : f.summum[c];
        }
    }
    redde f;
}

interior b32
_aequales (
    constans Statua* a,
    constans Statua* b)
{
    redde a && b && a->verticum == b->verticum
        && a->materiarum == b->materiarum
        && memcmp(a->positiones, b->positiones,
            (memoriae_index)a->verticum * III * magnitudo(f32))
            == ZEPHYRUM;
}

interior Statua*
_gignere (
    constans GenitorPetitio* p,
                    Piscina* piscina)
{
    Statua* s = genitor_gignere(genitor_tentorium(), p, piscina);

    CREDO_NECESSE (s != NIHIL);
    redde s;
}

interior vacuum
_ponere (
        GenitorPetitio* p,
    constans character* titulus,
                   f32  valor)
{
    s32 k = genitor_parametrum_invenire(genitor_tentorium(), titulus);

    CREDO_NECESSE (k >= ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(genitor_tentorium(), p, k,
        valor));
}

/* tentorium figurae datae sine funibus, vexillo, lucerna */
interior vacuum
_nudum (
    GenitorPetitio* p,
               s32  forma)
{
    CREDO_VERUM (genitor_tentorium_variare(VII, forma, p));
    _ponere(p, "funes", 0.0f);
    _ponere(p, "vexillum", 0.0f);
    _ponere(p, "lucerna", 0.0f);
    _ponere(p, "panniculi", 0.0f);
}

interior vacuum
_sectio_figurae (
    CredoContextus* c)
{
           Piscina* piscina = _piscina();
    GenitorPetitio  p;
            Statua* a;
             Fines  f;
               s32  forma;

    (vacuum)c;
    per (forma = ZEPHYRUM; forma < (s32)GENITOR_TENTORIUM_FORMAE;
        forma++)
    {
        CREDO_GRADUS("figura: determinata et intra mensuras");
        _nudum(&p, forma);
        _ponere(&p, "latitudo", 3.0f);
        _ponere(&p, "profunditas", 3.0f);
        _ponere(&p, "altitudo", 3.0f);
        a = _gignere(&p, piscina);
        CREDO_VERUM (_aequales(a, _gignere(&p, piscina)));
        CREDO_VERUM (a->unitates_mundi);
        CREDO_MINOR_I32 (a->indicum / III, 6000);
        f = _fines(a);
        /* in humo stat; procursus et anguli modici */
        CREDO_VERUM (f.imum[I] > -0.1f && f.imum[I] < 0.02f);
        CREDO_VERUM (f.summum[I] > 2.7f && f.summum[I] < 3.8f);
        CREDO_VERUM (f.summum[ZEPHYRUM] > 1.4f
            && f.summum[ZEPHYRUM] < 2.0f);
        CREDO_VERUM (f.imum[ZEPHYRUM] < -1.4f
            && f.imum[ZEPHYRUM] > -2.0f);
        CREDO_VERUM (f.imum[II] < -1.4f && f.imum[II] > -2.1f);
        CREDO_VERUM (f.summum[II] > 1.4f && f.summum[II] < 2.4f);
    }
    piscina_destruere(piscina);
}

/* radius ex oculo per ostium: quot triangula inter z I et procul
 * punctum (x, y) tegant (os apertum: nullum). alae clausae in x 0
 * marginem communem habent: x ergo iuxta, non in ipsa commissura */
interior i32
_tegentia (
    constans Statua* s,
                f32  x,
                f32  y)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < s->indicum; k += III)
    {
         constans f32* a = s->positiones + s->indices[k] * III;
         constans f32* b = s->positiones + s->indices[k + I] * III;
         constans f32* d = s->positiones + s->indices[k + II] * III;
                  f32  e = (b[ZEPHYRUM] - a[ZEPHYRUM]) * (y - a[I])
                      - (b[I] - a[I]) * (x - a[ZEPHYRUM]);
                  f32 g = (d[ZEPHYRUM] - b[ZEPHYRUM]) * (y - b[I])
                      - (d[I] - b[I]) * (x - b[ZEPHYRUM]);
                  f32 h = (a[ZEPHYRUM] - d[ZEPHYRUM]) * (y - d[I])
                      - (a[I] - d[I]) * (x - d[ZEPHYRUM]);

        si (   a[II] > 0.8f && b[II] > 0.8f && d[II] > 0.8f
            && (   (e > 0.0f && g > 0.0f && h > 0.0f)
                || (e < 0.0f && g < 0.0f && h < 0.0f)))
        {
            numerus++;
        }
    }
    redde numerus;
}

interior vacuum
_sectio_ostium (
    CredoContextus* c)
{
           Piscina* piscina = _piscina();
    GenitorPetitio  p;
            Statua* s;
               s32  forma;

    (vacuum)c;
    per (forma = ZEPHYRUM; forma < (s32)GENITOR_TENTORIUM_FORMAE;
        forma++)
    {
        si (forma == (s32)GENITOR_TENTORIUM_TABERNA)
        {
            perge;
        }
        CREDO_GRADUS("os apertum: nihil in medio; clausum: pannus");
        _nudum(&p, forma);
        _ponere(&p, "latitudo", 3.0f);
        _ponere(&p, "profunditas", 3.0f);
        _ponere(&p, "altitudo", 3.0f);
        _ponere(&p, "attritus", 0.0f);
        _ponere(&p, "apertura", 1.0f);
        s = _gignere(&p, piscina);
        CREDO_AEQUALIS_I32 (_tegentia(s, -0.02f, 0.83f), ZEPHYRUM);
        CREDO_AEQUALIS_I32 (_tegentia(s, 0.02f, 0.83f), ZEPHYRUM);
        _ponere(&p, "apertura", 0.0f);
        s = _gignere(&p, piscina);
        CREDO_MAIOR_I32 (_tegentia(s, -0.02f, 0.83f), ZEPHYRUM);
        CREDO_MAIOR_I32 (_tegentia(s, 0.02f, 0.83f), ZEPHYRUM);
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_parametra (
    CredoContextus* c)
{
    hic_manens constans character* constans ADDENTIA[] = {
        "funes", "vexillum", "lucerna", "panniculi"
    };
           Piscina* piscina = _piscina();
    GenitorPetitio  p;
    GenitorPetitio  q;
            Statua* a;
            Statua* b;
               i32  k;
               i32  m;
               i32  lucentes;

    (vacuum)c;
    _nudum(&p, (s32)GENITOR_TENTORIUM_PAPILIO);
    a = _gignere(&p, piscina);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        CREDO_GRADUS("ornamenta triangula addunt");
        q = p;
        _ponere(&q, ADDENTIA[k], 1.0f);
        b = _gignere(&q, piscina);
        CREDO_MAIOR_I32 (b->indicum, a->indicum);
        lucentes = ZEPHYRUM;
        per (m = ZEPHYRUM; m < b->materiarum; m++)
        {
            lucentes += b->materiae[m].emissiva ? I : ZEPHYRUM;
        }
        CREDO_AEQUALIS_I32 (lucentes, k == II ? I : ZEPHYRUM);
    }
    CREDO_GRADUS("limbus nullus: pauciora triangula");
    q = p;
    _ponere(&q, "limbus", 0.0f);
    CREDO_MINOR_I32 (_gignere(&q, piscina)->indicum, a->indicum);

    CREDO_GRADUS("pannus colorem solum mutat");
    q = p;
    _ponere(&q, "pannus", 2.0f);
    _ponere(&p, "pannus", 4.0f);
    a = _gignere(&p, piscina);
    b = _gignere(&q, piscina);
    CREDO_VERUM (_aequales(a, b));
    CREDO_VERUM (memcmp(a->materiae[ZEPHYRUM].color,
        b->materiae[ZEPHYRUM].color, magnitudo(
        a->materiae[ZEPHYRUM].color)) != ZEPHYRUM);

    CREDO_GRADUS("flexus et semen figuram mutant; tempus anni nihil");
    q = p;
    _ponere(&q, "flexus", 1.0f);
    CREDO_FALSUM (_aequales(a, _gignere(&q, piscina)));
    q = p;
    _ponere(&q, "attritus", 0.5f);
    b        = _gignere(&q, piscina);
    q.semen  = XXXIII;
    CREDO_FALSUM (_aequales(b, _gignere(&q, piscina)));
    q              = p;
    q.tempus_anni  = GENITOR_HIEMS;
    CREDO_VERUM (_aequales(a, _gignere(&q, piscina)));
    piscina_destruere(piscina);
}

/* parametra in fines extremos: statua tamen finita et sana */
interior vacuum
_sectio_extrema (
    CredoContextus* c)
{
           constans Genitor* g        = genitor_tentorium();
                    Piscina* piscina  = _piscina();
             GenitorPetitio  p;
                        s32  forma;
                        i32  k;
                        i32  finis;

    (vacuum)c;
    per (forma = ZEPHYRUM; forma < (s32)GENITOR_TENTORIUM_FORMAE;
        forma++)
    {
        CREDO_GRADUS("fines singuli: statua sana");
        per (k = I; k < genitor_parametra_numerus(g); k++)
        {
            per (finis = ZEPHYRUM; finis < II; finis++)
            {
                constans GenitorParametrum* par = genitor_parametrum(g,
                    k);
                          PiscinaNotatio notatio;
                                   Fines f;
                                     i32 j;

                notatio = piscina_notare(piscina);
                CREDO_VERUM (genitor_tentorium_variare(k, forma, &p));
                CREDO_VERUM (genitor_valorem_ponere(g, &p, (s32)k,
                    finis ? par->maximum : par->minimum));
                f = _fines(_gignere(&p, piscina));
                per (j = ZEPHYRUM; j < III; j++)
                {
                    /* non numerus comparationem fallit */
                    CREDO_VERUM (f.imum[j] > -12.0f
                        && f.summum[j] < 12.0f
                        && f.imum[j] < f.summum[j]);
                }
                piscina_reficere(piscina, notatio);
            }
        }
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_varietas (
    CredoContextus* c)
{
    GenitorPetitio p;
    GenitorPetitio q;
               i32 visae[GENITOR_TENTORIUM_FORMAE];
               i32 k;
               i32 j;

    (vacuum)c;
    CREDO_GRADUS("semen idem idem dat; valores intra fines");
    memset(visae, ZEPHYRUM, magnitudo(visae));
    per (k = ZEPHYRUM; k < CC; k++)
    {
        CREDO_VERUM (genitor_tentorium_variare(k, -I, &p));
        CREDO_VERUM (genitor_tentorium_variare(k, -I, &q));
        CREDO_VERUM (memcmp(&p, &q, magnitudo(p)) == ZEPHYRUM);
        per (j = ZEPHYRUM; j < genitor_parametra_numerus(
            genitor_tentorium()); j++)
        {
            constans GenitorParametrum* par = genitor_parametrum(
                genitor_tentorium(), j);

            CREDO_VERUM (p.valores[j] >= par->minimum
                && p.valores[j] <= par->maximum);
        }
        visae[(i32)p.valores[ZEPHYRUM]]++;
    }
    per (k = ZEPHYRUM; k < (i32)GENITOR_TENTORIUM_FORMAE; k++)
    {
        CREDO_MAIOR_I32 (visae[k], XX);
    }

    CREDO_GRADUS("forma data servatur; prava recusantur");
    CREDO_VERUM (genitor_tentorium_variare(V, III, &p));
    CREDO_VERUM (p.valores[ZEPHYRUM] > 2.9f
        && p.valores[ZEPHYRUM] < 3.1f);
    CREDO_FALSUM (genitor_tentorium_variare(V,
        (s32)GENITOR_TENTORIUM_FORMAE, &p));
    CREDO_FALSUM (genitor_tentorium_variare(V, -II, &p));
    CREDO_FALSUM (genitor_tentorium_variare(V, -I, NIHIL));
}

/* FNV-1a super positiones et colores: numerus idem in Windows et
 * macOS, ne mundus alius in alia machina sit */
interior i32
_digestum (
      constans vacuum* data,
       memoriae_index  octeti,
                  i32  d)
{
       constans i8* p = (constans i8*)data;
    memoriae_index  k;

    per (k = ZEPHYRUM; k < octeti; k++)
    {
        d = (d ^ (i32)p[k]) * 16777619u;
    }
    redde d;
}

interior vacuum
_sectio_machinae (
    CredoContextus* c)
{
           Piscina* piscina = _piscina();
    GenitorPetitio  p;
            Statua* s;
               i32  d       = 2166136261u;
               i32  k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < XX; k++)
    {
        CREDO_VERUM (genitor_tentorium_variare(k, (s32)(k
            % (i32)GENITOR_TENTORIUM_FORMAE), &p));
        s = _gignere(&p, piscina);
        d = _digestum(s->positiones, (memoriae_index)s->verticum * III
            * magnitudo(f32), d);
        d = _digestum(s->normales, (memoriae_index)s->verticum * III
            * magnitudo(f32), d);
    }
    CREDO_AEQUALIS_I32 (d, 3657349180u);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
    Genitores index;

    (vacuum)c;
    genitores_initiare(&index);
    CREDO_VERUM (genitores_ordinarios_addere(&index));
    CREDO_VERUM (genitores_invenire(&index, "tentorium")
        == genitor_tentorium());
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "figurae", _sectio_figurae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ostium", _sectio_ostium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "parametra", _sectio_parametra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "extrema", _sectio_extrema, NIHIL, NIHIL, NIHIL, NIHIL },
    { "varietas", _sectio_varietas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "machinae", _sectio_machinae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_tentorium", SECTIONES);
}
