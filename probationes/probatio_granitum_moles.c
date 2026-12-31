/* probatio_granitum_moles.c - formae magnae graniti: tholus, strues,
 * acus, circus. Eadem res ex eodem semine, fines parametrorum, forma
 * cuiusque propria, plagulae mundorum. */

#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "granitum_moles.h"
#include "piscina.h"
#include "genitor_acus_graniti.h"
#include "genitor_circus_graniti.h"
#include "genitor_scaena_plagula.h"
#include "genitor_strues_graniti.h"
#include "genitor_tholus_graniti.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include <math.h>
#include <string.h>

#define FORMAE IV

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_granitum_moles",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior constans Genitor*
_forma (
    i32 k)
{
    commutatio (k)
    {
        casus ZEPHYRUM:  redde genitor_tholus_graniti();
        casus I:         redde genitor_strues_graniti();
        casus II:        redde genitor_acus_graniti();
        ordinarius:      frange;
    }
    redde genitor_circus_graniti();
}

interior vacuum
_ponere (
    constans Genitor* g,
      GenitorPetitio* p,
  constans character* titulus,
                 f32  valor)
{
    s32 k = genitor_parametrum_invenire(g, titulus);

    CREDO_NECESSE (k >= ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(g, p, k, valor));
}

/* craticula crassa, cana: probatio celeris */
interior vacuum
_petere (
    constans Genitor* g,
      GenitorPetitio* p,
                 i32  semen)
{
    genitor_petitio_ordinaria(g, p);
    p->semen = semen;
    _ponere(g, p, "cella", 0.0f);
    _ponere(g, p, "vestis", 0.0f);
}

interior Statua*
_gignere (
           constans Genitor* g,
    constans GenitorPetitio* p,
                    Piscina* piscina)
{
    Statua* s = genitor_gignere(g, p, piscina);

    CREDO_NECESSE (s != NIHIL);
    CREDO_VERUM (s->verticum > ZEPHYRUM && s->indicum > ZEPHYRUM);
    redde s;
}

interior f32
_cacumen (
    constans Statua* s)
{
    f32 y = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        f32 v = s->positiones[k * III + I];

        y = v > y ? v : y;
    }
    redde y;
}

interior b32
_finitae (
    constans Statua* s)
{
    b32 bene = VERUM;
    i32 k;

    per (k = ZEPHYRUM; k < s->verticum * III; k++)
    {
        /* NaN comparationem omnem fallit */
        bene = bene && s->positiones[k] > -2000.0f
            && s->positiones[k] < 2000.0f;
    }
    redde bene;
}

interior vacuum
_sectio_eadem (
    CredoContextus* c)
{
    i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < FORMAE; k++)
    {
           constans Genitor* g = _forma(k);
             GenitorPetitio  p;
            constans Statua* a;
            constans Statua* b;
            constans Statua* d;
                    Piscina* piscina = _piscina();

        CREDO_NECESSE (piscina != NIHIL);
        _petere(g, &p, III);
        a = _gignere(g, &p, piscina);
        b = _gignere(g, &p, piscina);
        CREDO_AEQUALIS_I32 (a->verticum, b->verticum);
        CREDO_VERUM (a->verticum == b->verticum
            && memcmp(a->positiones, b->positiones,
                (memoriae_index)a->verticum * III * magnitudo(f32))
                == ZEPHYRUM);
        /* semen aliud, res alia */
        p.semen  = V;
        d        = _gignere(g, &p, piscina);
        CREDO_VERUM (a->verticum != d->verticum
            || memcmp(a->positiones, d->positiones,
                (memoriae_index)a->verticum * III * magnitudo(f32))
                != ZEPHYRUM);
        /* vestis formam non mutat, materias addit */
        p.semen = III;
        _ponere(g, &p, "vestis", 1.0f);
        d = _gignere(g, &p, piscina);
        CREDO_AEQUALIS_I32 (d->indicum, a->indicum);
        CREDO_VERUM (d->texturarum > a->texturarum);
        piscina_destruere(piscina);
    }
}

/* altitudo petita fere altitudo nata est */
interior vacuum
_sectio_altitudo (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= III; semen++)
    {
        i32 k;

        per (k = ZEPHYRUM; k < III; k++)
        {
          constans Genitor* g = _forma(k);
            GenitorPetitio  p;
                       f32  y;
                   Piscina* piscina = _piscina();

            CREDO_NECESSE (piscina != NIHIL);
            _petere(g, &p, semen);
            _ponere(g, &p, "altitudo", 80.0f);
            /* LXXX pedes = XL unitates */
            y = _cacumen(_gignere(g, &p, piscina));
            CREDO_VERUM (y > 26.0f && y < 52.0f);
            piscina_destruere(piscina);
        }
    }
}

/* dimidius tholus angustior toto */
interior vacuum
_sectio_abscissus (
    CredoContextus* c)
{
     constans Genitor* g = genitor_tholus_graniti();
       GenitorPetitio  p;
                  f32  latus[II];
                  i32  k;
                  i32  j;
              Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        constans Statua* s;

        _petere(g, &p, II);
        _ponere(g, &p, "ruina", 0.0f);
        _ponere(g, &p, "elongatio", 1.0f);
        _ponere(g, &p, "abscissa", (f32)k);
        s         = _gignere(g, &p, piscina);
        latus[k]  = 0.0f;
        /* area triangulorum ad planum xz proiecta */
        per (j = ZEPHYRUM; j + II < s->indicum; j += III)
        {
            constans f32* a = s->positiones + s->indices[j] * III;
            constans f32* b = s->positiones + s->indices[j + I] * III;
            constans f32* d = s->positiones + s->indices[j + II] * III;

            latus[k] += (f32)fabs((f64)((b[ZEPHYRUM] - a[ZEPHYRUM])
                * (d[II] - a[II]) - (d[ZEPHYRUM] - a[ZEPHYRUM])
                * (b[II] - a[II])));
        }
    }
    CREDO_VERUM (latus[I] < latus[ZEPHYRUM] * 0.85f);
    piscina_destruere(piscina);
}

/* lacus materiam suam habet; siccus non */
interior vacuum
_sectio_lacus (
    CredoContextus* c)
{
     constans Genitor* g = genitor_circus_graniti();
       GenitorPetitio  p;
      constans Statua* siccus;
      constans Statua* plenus;
              Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _petere(g, &p, I);
    plenus = _gignere(g, &p, piscina);
    _ponere(g, &p, "lacus", 0.0f);
    siccus = _gignere(g, &p, piscina);
    CREDO_AEQUALIS_I32 (plenus->materiarum, siccus->materiarum + I);
    piscina_destruere(piscina);
}

/* fines parametrorum: res semper nascitur, numeri finiti */
interior vacuum
_sectio_fines (
    CredoContextus* c)
{
    i32 forma;

    (vacuum)c;
    per (forma = ZEPHYRUM; forma < FORMAE; forma++)
    {
        constans Genitor* g        = _forma(forma);
                     i32  numerus  = genitor_parametra_numerus(g);
                     i32  finis;

        per (finis = ZEPHYRUM; finis < II; finis++)
        {
            GenitorPetitio  p;
                       i32  k;
                   Piscina* piscina = _piscina();

            CREDO_NECESSE (piscina != NIHIL);
            genitor_petitio_ordinaria(g, &p);
            per (k = ZEPHYRUM; k < numerus; k++)
            {
                constans GenitorParametrum* q = genitor_parametrum(g,
                    k);

                p.valores[k] = finis ? q->maximum : q->minimum;
            }
            _ponere(g, &p, "cella", 0.0f);
            CREDO_VERUM (_finitae(_gignere(g, &p, piscina)));
            piscina_destruere(piscina);
        }
    }
}

interior vacuum
_sectio_mundi (
    CredoContextus* c)
{
    hic_manens constans character* constans VIAE[V] = {
        "genitores/tholus_graniti/mundi/tholus_graniti.stml",
        "genitores/tholus_graniti/mundi/tholus_abscissus.stml",
        "genitores/strues_graniti/mundi/strues_graniti.stml",
        "genitores/acus_graniti/mundi/acus_graniti.stml",
        "genitores/circus_graniti/mundi/circus_graniti.stml"
    };
    hic_manens constans i32  RES[V] = { I, I, III, I, I };
       GenitorScaenaPlagula  plagula;
                  Genitores  index;
                        i32  k;
                    Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    genitores_initiare(&index);
    CREDO_VERUM (genitores_ordinarios_addere(&index));
    per (k = ZEPHYRUM; k < FORMAE; k++)
    {
        CREDO_VERUM (genitores_invenire(&index, _forma(k)->titulus)
            == _forma(k));
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        chorda textus = filum_legere_totum(VIAE[k], piscina);

        CREDO_NECESSE (textus.mensura > ZEPHYRUM);
        CREDO_VERUM (genitor_scaena_plagula_legere(&index, textus,
            piscina, NIHIL, NIHIL, &plagula));
        CREDO_AEQUALIS_I32 (plagula.descriptio.regularum, RES[k]);
    }
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "eadem", _sectio_eadem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "altitudo", _sectio_altitudo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "abscissus", _sectio_abscissus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lacus", _sectio_lacus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mundi", _sectio_mundi, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("granitum_moles", SECTIONES);
}
