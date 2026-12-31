/* probatio_muri_statua.c - murus ruinosus ut reticulum: rudera
 * (muri_rudera), facies et acervi (muri_statua), genitor "turris".
 *
 * Numeri integri (cellulae, facies, acervi, saxa) exiguntur; loci
 * verticum intra fines et bis idem. */

#include "latina.h"
#include "credo.h"
#include "muri_materia.h"
#include "muri_statua.h"
#include "genitor.h"
#include "genitor_turris.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "muri.h"
#include "piscina.h"
#include "statua.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

#define RADIUS   7.0
#define ORDINES  XXI

interior f64
_planum (
    vacuum* datum,
       f64  x,
       f64  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 0.0;
}

/* colores lapidis parati; valent usque ad vocationem proximam */
interior constans MuriColores*
_lapis (
    s32 lapis)
{
    hic_manens MuriColores colores;

    redde muri_statua_colores(lapis, &colores) ? &colores : NIHIL;
}

/* turris rotunda sola, ut genitor eam facit, ad aetatem data */
interior Murus*
_turris (
    Piscina* piscina,
        i32  semen,
        s32  aetas)
{
    MuriConsilium  consilium;
    MuriPraecepta  praecepta = muri_praecepta_ordinaria();
            Murus* m;
              s32  t;

    memset(&consilium, ZEPHYRUM, magnitudo(consilium));
    consilium.clausus = VERUM;
    consilium.rotundum = VERUM;
    consilium.turris.radius = RADIUS;
    praecepta.ordines = ORDINES;
    praecepta.turris = RADIUS;
    praecepta.crassitudo = RADIUS * 0.5;
    praecepta.fasciae = VERUM;
    praecepta.lateres = VERUM;
    praecepta.semen = semen;
    m = muri_struere(piscina, &consilium, &praecepta, _planum, NIHIL);
    si (!m || !muri_incipere(m))
    {
        redde NIHIL;
    }
    per (t = I; t <= aetas; t++)
    {
        si (!muri_aetatem_agere(m))
        {
            redde NIHIL;
        }
    }
    redde m;
}

/* saeptum quadratum murorum RECTORUM (sine turribus), aetate data */
interior Murus*
_quadratum_rectum (
    Piscina* piscina,
        i32  semen,
        s32  aetas)
{
    MuriConsilium  consilium;
    MuriPraecepta  praecepta = muri_praecepta_ordinaria();
            Murus* m;
              s32  t;

    memset(&consilium, ZEPHYRUM, magnitudo(consilium));
    consilium.clausus = VERUM;
    consilium.vertices_numerus = IV;
    consilium.vertices[ZEPHYRUM].x = -12.0;
    consilium.vertices[ZEPHYRUM].z = -12.0;
    consilium.vertices[I].x = 12.0;
    consilium.vertices[I].z = -12.0;
    consilium.vertices[II].x = 12.0;
    consilium.vertices[II].z = 12.0;
    consilium.vertices[III].x = -12.0;
    consilium.vertices[III].z = 12.0;
    praecepta.ordines = XII;
    praecepta.semen = semen;
    m = muri_struere(piscina, &consilium, &praecepta, _planum, NIHIL);
    si (!m || !muri_incipere(m))
    {
        redde NIHIL;
    }
    per (t = I; t <= aetas; t++)
    {
        si (!muri_aetatem_agere(m))
        {
            redde NIHIL;
        }
    }
    redde m;
}

/* saeptum quadratum CUM TURRIBUS in angulis, sine aetate */
interior Murus*
_quadratum_turritum (
    Piscina* piscina)
{
    MuriConsilium  consilium;
    MuriPraecepta  praecepta = muri_praecepta_ordinaria();
            Murus* m;
              s32  k;

    memset(&consilium, ZEPHYRUM, magnitudo(consilium));
    consilium.clausus               = VERUM;
    consilium.vertices_numerus      = IV;
    consilium.vertices[ZEPHYRUM].x  = -24.0;
    consilium.vertices[ZEPHYRUM].z  = -24.0;
    consilium.vertices[I].x         = 24.0;
    consilium.vertices[I].z         = -24.0;
    consilium.vertices[II].x        = 24.0;
    consilium.vertices[II].z        = 24.0;
    consilium.vertices[III].x       = -24.0;
    consilium.vertices[III].z       = 24.0;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        consilium.vertices[k].radius = 5.0;
    }
    praecepta.ordines = XII;
    praecepta.semen = VI;
    m = muri_struere(piscina, &consilium, &praecepta, _planum, NIHIL);
    si (!m || !muri_incipere(m))
    {
        redde NIHIL;
    }
    redde m;
}

/* quot vertices statuae prope (x, z) stent */
interior i32
_vertices_prope (
    constans Statua* s,
                f64  x,
                f64  z)
{
    i32 numerus = ZEPHYRUM;
    i32 i;

    per (i = ZEPHYRUM; i < s->verticum; i++)
    {
        constans f32* p = &s->positiones[(memoriae_index)i * III];

        si (   fabs((f64)p[ZEPHYRUM] - x) < 2e-3
            && fabs((f64)p[II] - z) < 2e-3)
        {
            numerus++;
        }
    }
    redde numerus;
}

/* murum in statuam vertere; summa scribitur */
interior Statua*
_statua (
                Piscina* piscina,
         constans Murus* m,
                    s32  rudera,
        MuriStatuaSumma* summa)
{
            StatuaStructor* s = statua_structor_creare(piscina);
        MuriStatuaMateriae  materiae;

    memset(summa, ZEPHYRUM, magnitudo(*summa));
    si (   !s
        || !muri_statua_materias_parare(s,
            _lapis(MURI_LAPIS_GRANITUM), VERUM, NIHIL, &materiae)
        || !muri_statua_murum_addere(piscina, s, &materiae, m,
            rudera, RADIUS, _planum, NIHIL, summa))
    {
        redde NIHIL;
    }
    redde statua_structor_finire(s);
}

/* murum in SUPERFICIEM AMBULANDAM vertere; summa scribitur */
interior Statua*
_statua_gressus (
                Piscina* piscina,
         constans Murus* m,
                    s32  rudera,
        MuriStatuaSumma* summa)
{
            StatuaStructor* s = statua_structor_creare(piscina);
        MuriStatuaMateriae  materiae;

    memset(summa, ZEPHYRUM, magnitudo(*summa));
    si (   !s || !muri_statua_materias_gressus(s, &materiae)
        || !muri_statua_murum_addere(piscina, s, &materiae, m,
            rudera, RADIUS, _planum, NIHIL, summa))
    {
        redde NIHIL;
    }
    redde statua_structor_finire(s);
}

/* triangula ardua: vertices plus quam dimidio ordine distant (summum
 * fractum cellulae ad dimidium ordinis descendit; latus cellulae
 * ordinem totum tenet) */
interior i32
_inclinata (
    constans Statua* s)
{
    i32 numerus = ZEPHYRUM;
    i32 j;

    per (j = ZEPHYRUM; j + II < s->indicum; j += III)
    {
        f32 a = s->positiones[(memoriae_index)s->indices[j] * III + I];
        f32 b = s->positiones[
            (memoriae_index)s->indices[j + I] * III + I];
        f32 d = s->positiones[
            (memoriae_index)s->indices[j + II] * III + I];

        si (fabs((f64)(a - b)) > 0.55 || fabs((f64)(a - d)) > 0.55)
        {
            numerus++;
        }
    }
    redde numerus;
}

interior vacuum
_sectio_gressus (
    CredoContextus* c)
{
                     Murus* novus = _turris(c->piscina, VI, ZEPHYRUM);
                     Murus* vetus = _turris(c->piscina, VI, X);
                    Statua* pictura;
                    Statua* gressus;
           MuriStatuaSumma  summa_picturae;
           MuriStatuaSumma  summa;
        MuriStatuaMateriae  materiae;

    CREDO_NECESSE_NON_NIHIL(novus);
    CREDO_NECESSE_NON_NIHIL(vetus);

    CREDO_GRADUS("argumenta prava");
    CREDO_FALSUM(muri_statua_materias_gressus(NIHIL, &materiae));
    CREDO_FALSUM(muri_statua_materias_gressus(
        statua_structor_creare(c->piscina), NIHIL));

    CREDO_GRADUS("murus novus sine ruderibus: summa sola, nulla latera");
    gressus = _statua_gressus(c->piscina, novus, ZEPHYRUM, &summa);
    pictura = _statua(c->piscina, novus, ZEPHYRUM, &summa_picturae);
    CREDO_NECESSE_NON_NIHIL(gressus);
    CREDO_NECESSE_NON_NIHIL(pictura);
    CREDO_AEQUALIS_I32(gressus->materiarum, I);
    CREDO_AEQUALIS_I32(_inclinata(gressus), ZEPHYRUM);
    CREDO_VERUM(gressus->indicum > XXX);
    CREDO_VERUM(gressus->indicum * IV < pictura->indicum);
    CREDO_AEQUALIS_I32(summa.acervi, ZEPHYRUM);
    CREDO_AEQUALIS_I32(summa.saxa, ZEPHYRUM);
    CREDO_VERUM(summa.facies > ZEPHYRUM
        && summa.facies < summa_picturae.facies);

    CREDO_GRADUS("murus vetus cum ruderibus: acervi, saxa soluta nulla");
    gressus = _statua_gressus(c->piscina, vetus, LV, &summa);
    pictura = _statua(c->piscina, vetus, LV, &summa_picturae);
    CREDO_NECESSE_NON_NIHIL(gressus);
    CREDO_NECESSE_NON_NIHIL(pictura);
    CREDO_VERUM(summa_picturae.saxa > ZEPHYRUM);
    CREDO_AEQUALIS_I32(summa.saxa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(summa.acervi, summa_picturae.acervi);
    CREDO_VERUM(summa.acervi > ZEPHYRUM);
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

/* fines verticum: y imum et summum, radius maximus ab axe */
interior vacuum
_fines (
    constans Statua* s,
                f32* imum,
                f32* summum,
                f32* radius)
{
    i32 k;

    *imum    = 1000.0f;
    *summum  = -1000.0f;
    *radius  = 0.0f;
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        f32 x = s->positiones[k * III];
        f32 y = s->positiones[k * III + I];
        f32 z = s->positiones[k * III + II];
        f32 r = (f32)sqrt((f64)(x * x + z * z));

        si (y < *imum)
        {
            *imum = y;
        }
        si (y > *summum)
        {
            *summum = y;
        }
        si (r > *radius)
        {
            *radius = r;
        }
    }
}


/* ==================================================
 * rudera
 * ================================================== */

interior vacuum
_sectio_rudera (
    CredoContextus* c)
{
    Murus* novus = _turris(c->piscina, VI, ZEPHYRUM);
    Murus* vetus = _turris(c->piscina, VI, XII);
      f64* foris;
      f64* intus;
      f64* pauca_foris;
      f64* pauca_intus;
      f64  summa_multa  = 0.0;
      f64  summa_pauca  = 0.0;
      f64  maximum      = 0.0;
      s32  k;
      s32  i;
      s32  lapsae       = ZEPHYRUM;

    CREDO_NECESSE_NON_NIHIL(novus);
    CREDO_NECESSE_NON_NIHIL(vetus);
    foris  = (f64*)piscina_allocare(c->piscina,
        (memoriae_index)vetus->loci * magnitudo(f64));
    intus  = (f64*)piscina_allocare(c->piscina,
        (memoriae_index)vetus->loci * magnitudo(f64));
    pauca_foris  = (f64*)piscina_allocare(c->piscina,
        (memoriae_index)vetus->loci * magnitudo(f64));
    pauca_intus  = (f64*)piscina_allocare(c->piscina,
        (memoriae_index)vetus->loci * magnitudo(f64));
    CREDO_NECESSE(foris && intus && pauca_foris && pauca_intus);

    CREDO_GRADUS("murus novus: nulla rudera");
    {
        CREDO_AEQUALIS_S32(novus->loci, vetus->loci);
        CREDO_VERUM(muri_rudera(novus, LV, foris, intus));
        per (k = ZEPHYRUM; k < novus->loci; k++)
        {
            CREDO_VERUM(foris[k] == 0.0 && intus[k] == 0.0);
        }
    }

    CREDO_GRADUS("murus vetus: rudera iacent, non altiora VIII");
    {
        per (i = ZEPHYRUM; i < vetus->loci * vetus->ordines
            * MURI_STRATA; i++)
        {
            si (vetus->status[i] == MURI_LAPSA)
            {
                lapsae++;
            }
        }
        CREDO_VERUM(lapsae > C);
        CREDO_VERUM(muri_rudera(vetus, LV, foris, intus));
        per (k = ZEPHYRUM; k < vetus->loci; k++)
        {
            CREDO_VERUM(foris[k] >= 0.0 && foris[k] <= 8.0);
            CREDO_VERUM(intus[k] >= 0.0 && intus[k] <= 8.0);
            summa_multa += foris[k] + intus[k];
            si (foris[k] > maximum)
            {
                maximum = foris[k];
            }
            si (intus[k] > maximum)
            {
                maximum = intus[k];
            }
        }
        /* acervus verus: plus quam ordo unus alicubi */
        CREDO_VERUM(maximum > 1.0);
    }

    CREDO_GRADUS("copia: nulla nihil dat, minor minus");
    {
        CREDO_VERUM(muri_rudera(vetus, ZEPHYRUM, pauca_foris,
            pauca_intus));
        per (k = ZEPHYRUM; k < vetus->loci; k++)
        {
            CREDO_VERUM(pauca_foris[k] == 0.0
                && pauca_intus[k] == 0.0);
        }
        CREDO_VERUM(muri_rudera(vetus, XX, pauca_foris, pauca_intus));
        per (k = ZEPHYRUM; k < vetus->loci; k++)
        {
            CREDO_VERUM(pauca_foris[k] <= foris[k] + 1e-12);
            CREDO_VERUM(pauca_intus[k] <= intus[k] + 1e-12);
            summa_pauca += pauca_foris[k] + pauca_intus[k];
        }
        CREDO_VERUM(summa_pauca > 0.0);
        CREDO_VERUM(summa_pauca < summa_multa * 0.8);
    }

    CREDO_GRADUS("bis idem; argumenta mala recusantur");
    {
        CREDO_VERUM(muri_rudera(vetus, LV, pauca_foris, pauca_intus));
        CREDO_VERUM(memcmp(foris, pauca_foris,
            (memoriae_index)vetus->loci * magnitudo(f64))
            == ZEPHYRUM);
        CREDO_VERUM(memcmp(intus, pauca_intus,
            (memoriae_index)vetus->loci * magnitudo(f64))
            == ZEPHYRUM);
        CREDO_FALSUM(muri_rudera(NIHIL, LV, foris, intus));
        CREDO_FALSUM(muri_rudera(vetus, LV, NIHIL, intus));
        CREDO_FALSUM(muri_rudera(vetus, LV, foris, NIHIL));
    }
}


/* ==================================================
 * reticulum
 * ================================================== */

interior vacuum
_sectio_materiae (
    CredoContextus* c)
{
            StatuaStructor* s = statua_structor_creare(c->piscina);
        MuriStatuaMateriae  m;
        MuriStatuaMateriae  sine;
                       s32  genus;
                       s32  u;

    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_FALSUM(muri_statua_materias_parare(NIHIL,
        _lapis(MURI_LAPIS_GRANITUM), VERUM, NIHIL, &m));
    CREDO_FALSUM(muri_statua_materias_parare(s,
        _lapis(MURI_LAPIS_GRANITUM), VERUM, NIHIL, NIHIL));
    CREDO_FALSUM(muri_statua_materias_parare(s, NIHIL, VERUM,
        NIHIL, &m));
    CREDO_VERUM(muri_statua_materias_parare(s,
        _lapis(MURI_LAPIS_GRANITUM), VERUM, NIHIL, &m));
    CREDO_VERUM(m.lateres);
    /* omnes materiae diversae: V genera per IV umbras, III ruderum,
     * III saxorum, later */
    per (genus = ZEPHYRUM; genus < MURI_STATUA_GENERA; genus++)
    {
        per (u = ZEPHYRUM; u < MURI_STATUA_UMBRAE; u++)
        {
            CREDO_AEQUALIS_S32(m.genera[genus][u],
                genus * MURI_STATUA_UMBRAE + u);
        }
    }
    CREDO_AEQUALIS_S32(m.rudera[ZEPHYRUM], XX);
    CREDO_AEQUALIS_S32(m.saxa[II], XXV);
    CREDO_AEQUALIS_S32(m.later, XXVI);
    CREDO_VERUM(muri_statua_materias_parare(s,
        _lapis(MURI_LAPIS_CALCARIUS), FALSUM, NIHIL, &sine));
    CREDO_FALSUM(sine.lateres);
    /* muscus (II per genus), lichen (I per genus), cacumen: XVI */
    CREDO_AEQUALIS_S32(m.muscus[ZEPHYRUM][ZEPHYRUM], XXVII);
    CREDO_AEQUALIS_S32(m.muscus[ZEPHYRUM][I], XXVIII);
    CREDO_AEQUALIS_S32(m.lichen[ZEPHYRUM], XXIX);
    CREDO_AEQUALIS_S32(m.lichen[IV], XLI);
    CREDO_AEQUALIS_S32(m.cacumen, XLII);
    CREDO_AEQUALIS_S32(sine.genera[ZEPHYRUM][ZEPHYRUM], XLIII);
}

interior vacuum
_sectio_reticulum (
    CredoContextus* c)
{
                  Murus* novus = _turris(c->piscina, VI, ZEPHYRUM);
                  Murus* vetus = _turris(c->piscina, VI, X);
                 Statua* nova;
                 Statua* vetusta;
                 Statua* iterum;
                 Statua* nuda;
        MuriStatuaSumma  summa_nova;
        MuriStatuaSumma  summa_vetus;
        MuriStatuaSumma  summa_iterum;
        MuriStatuaSumma  summa_nuda;
              MuriSumma  stantes_novae;
              MuriSumma  stantes_veteres;
                    f32  imum;
                    f32  summum;
                    f32  radius;
                    f32  summum_vetus;

    CREDO_NECESSE_NON_NIHIL(novus);
    CREDO_NECESSE_NON_NIHIL(vetus);
    nova     = _statua(c->piscina, novus, LV, &summa_nova);
    vetusta  = _statua(c->piscina, vetus, LV, &summa_vetus);
    iterum   = _statua(c->piscina, vetus, LV, &summa_iterum);
    nuda     = _statua(c->piscina, vetus, ZEPHYRUM, &summa_nuda);
    CREDO_NECESSE(nova && vetusta && iterum && nuda);
    muri_numerare(novus, &stantes_novae);
    muri_numerare(vetus, &stantes_veteres);

    CREDO_GRADUS("turris nova: facies, nulla rudera");
    {
        CREDO_AEQUALIS_I32(summa_nova.acervi, ZEPHYRUM);
        CREDO_AEQUALIS_I32(summa_nova.saxa, ZEPHYRUM);
        CREDO_VERUM(summa_nova.cellulae > ZEPHYRUM);
        /* nucleus intactus faciem non dat: pauciores quam stantes */
        CREDO_VERUM(summa_nova.cellulae < stantes_novae.stantes);
        /* facies utraque et summum: plus quam bis loci per ordines
         * supra humum, minus quam sexies (loci in arcu bis secantur) */
        CREDO_VERUM(summa_nova.facies > (i32)(II * novus->loci
            * ORDINES));
        CREDO_VERUM(summa_nova.facies < (i32)(VI * novus->loci
            * novus->ordines));
        /* quadratum quodque duo triangula */
        CREDO_AEQUALIS_I32(nova->indicum, summa_nova.facies * VI);
        _fines(nova, &imum, &summum, &radius);
        /* ordo imus sub humo incipit; summum pinnae */
        CREDO_VERUM(imum <= 0.0f && imum >= -1.01f);
        CREDO_VERUM(summum >= (f32)ORDINES
            && summum <= (f32)novus->ordines);
        CREDO_VERUM(radius > (f32)RADIUS - 0.2f
            && radius < (f32)RADIUS + 0.6f);
    }

    CREDO_GRADUS("turris vetus: cellulae lapsae, rudera et saxa");
    {
        CREDO_VERUM(stantes_veteres.stantes < stantes_novae.stantes);
        CREDO_VERUM(summa_vetus.acervi > ZEPHYRUM);
        CREDO_VERUM(summa_vetus.saxa > ZEPHYRUM);
        /* ruina nucleum aperit: plures cellulae faciem dant quam
         * stantium pars eadem in nova */
        CREDO_VERUM(summa_vetus.cellulae * stantes_novae.stantes
            > summa_nova.cellulae * stantes_veteres.stantes);
        /* quadrata muri et ruderum bina triangula, saxum XII */
        CREDO_AEQUALIS_I32(vetusta->indicum, (summa_vetus.facies
            + summa_vetus.acervi) * VI + summa_vetus.saxa * XXXVI);
        _fines(vetusta, &imum, &summum_vetus, &radius);
        CREDO_VERUM(summum_vetus <= summum);
        CREDO_VERUM(imum >= -1.01f);
        /* rudera extra murum iacent, sed non longe */
        CREDO_VERUM(radius > (f32)RADIUS + 1.0f
            && radius < (f32)RADIUS * 4.0f);
    }

    CREDO_GRADUS("bis idem");
    {
        CREDO_VERUM(_aequales(vetusta, iterum));
        CREDO_AEQUALIS_I32(summa_iterum.facies, summa_vetus.facies);
        CREDO_AEQUALIS_I32(summa_iterum.saxa, summa_vetus.saxa);
    }

    CREDO_GRADUS("rudera nulla: murus idem, acervi absunt");
    {
        CREDO_AEQUALIS_I32(summa_nuda.acervi, ZEPHYRUM);
        CREDO_AEQUALIS_I32(summa_nuda.saxa, ZEPHYRUM);
        CREDO_AEQUALIS_I32(summa_nuda.cellulae, summa_vetus.cellulae);
        CREDO_AEQUALIS_I32(nuda->indicum, summa_nuda.facies * VI);
        _fines(nuda, &imum, &summum, &radius);
        CREDO_VERUM(radius < (f32)RADIUS + 0.6f);
    }
}

interior vacuum
_sectio_fines (
    CredoContextus* c)
{
                     Murus* m = _turris(c->piscina, III, XVI);
            StatuaStructor* s = statua_structor_creare(c->piscina);
        MuriStatuaMateriae  materiae;
           MuriStatuaSumma  summa;
                       s32  i;

    CREDO_NECESSE_NON_NIHIL(m);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_NECESSE(muri_statua_materias_parare(s,
        _lapis(MURI_LAPIS_ARENARIUS), FALSUM, NIHIL, &materiae));
    memset(&summa, ZEPHYRUM, magnitudo(summa));
    CREDO_FALSUM(muri_statua_murum_addere(NIHIL, s, &materiae, m,
        LV, RADIUS, _planum, NIHIL, &summa));
    CREDO_FALSUM(muri_statua_murum_addere(c->piscina, NIHIL,
        &materiae, m, LV, RADIUS, _planum, NIHIL, &summa));
    CREDO_FALSUM(muri_statua_murum_addere(c->piscina, s, NIHIL, m,
        LV, RADIUS, _planum, NIHIL, &summa));
    CREDO_FALSUM(muri_statua_murum_addere(c->piscina, s, &materiae,
        NIHIL, LV, RADIUS, _planum, NIHIL, &summa));
    CREDO_FALSUM(muri_statua_murum_addere(c->piscina, s, &materiae,
        m, LV, RADIUS, NIHIL, NIHIL, &summa));
    CREDO_AEQUALIS_I32(summa.facies, ZEPHYRUM);
    /* summa NIHIL licet */
    CREDO_VERUM(muri_statua_murum_addere(c->piscina, s, &materiae,
        m, LV, RADIUS, _planum, NIHIL, NIHIL));

    CREDO_GRADUS("murus totus ablatus: nec facies nec rudera");
    {
        StatuaStructor* vacuus = statua_structor_creare(c->piscina);

        CREDO_NECESSE_NON_NIHIL(vacuus);
        CREDO_NECESSE(muri_statua_materias_parare(vacuus,
            _lapis(MURI_LAPIS_GRANITUM), VERUM, NIHIL, &materiae));
        per (i = ZEPHYRUM; i < m->loci * m->ordines * MURI_STRATA;
            i++)
        {
            si (m->status[i] != MURI_NULLA)
            {
                m->status[i] = MURI_ABLATA;
            }
        }
        CREDO_VERUM(muri_statua_murum_addere(c->piscina, vacuus,
            &materiae, m, C, RADIUS, _planum, NIHIL, &summa));
        CREDO_AEQUALIS_I32(summa.cellulae, ZEPHYRUM);
        CREDO_AEQUALIS_I32(summa.facies, ZEPHYRUM);
        CREDO_AEQUALIS_I32(summa.acervi, ZEPHYRUM);
        CREDO_AEQUALIS_I32(summa.saxa, ZEPHYRUM);
        CREDO_NIHIL(statua_structor_finire(vacuus));
    }
}


/* ==================================================
 * genitor
 * ================================================== */

interior vacuum
_sectio_genitor (
    CredoContextus* c)
{
    constans Genitor* g = genitor_turris();
           Genitores  index;
      GenitorPetitio  p;
              Statua* ordinaria;
              Statua* iterum;
              Statua* alia;
              Statua* nova;
              Statua* lata;
              Statua* humilis;
                 f32  imum;
                 f32  summum;
                 f32  radius;
                 f32  summum_novae;
                 f32  radius_novae;
                 s32  aetas    = genitor_parametrum_invenire(g,
                     "aetas");
                 s32 latus    = genitor_parametrum_invenire(g,
                     "radius");
                 s32 ordines  = genitor_parametrum_invenire(g,
                     "ordines");
                 s32 rudera   = genitor_parametrum_invenire(g,
                     "rudera");

    /* ludus genitorem suum indici addit; ordinarii eum nesciunt */
    genitores_initiare(&index);
    CREDO_VERUM(genitores_ordinarios_addere(&index));
    CREDO_VERUM(genitores_invenire(&index, "turris") == NIHIL);
    CREDO_VERUM(genitores_addere(&index, g));
    CREDO_VERUM(genitores_invenire(&index, "turris") == g);
    CREDO_VERUM(g->gressibilis);
    CREDO_AEQUALIS_S32((s32)genitor_parametra_numerus(g), IX);
    CREDO_NECESSE(aetas >= ZEPHYRUM && latus >= ZEPHYRUM
        && ordines >= ZEPHYRUM && rudera >= ZEPHYRUM);
    genitor_petitio_ordinaria(g, &p);
    p.semen    = VI;
    ordinaria  = genitor_gignere(g, &p, c->piscina);
    iterum     = genitor_gignere(g, &p, c->piscina);
    p.semen    = VII;
    alia       = genitor_gignere(g, &p, c->piscina);
    CREDO_NECESSE(ordinaria && iterum && alia);
    CREDO_VERUM(_aequales(ordinaria, iterum));
    CREDO_FALSUM(_aequales(ordinaria, alia));
    CREDO_VERUM(ordinaria->unitates_mundi);

    CREDO_GRADUS("aetas 0: turris integra, sine ruderibus");
    {
        p.semen            = VI;
        p.valores[aetas]   = 0.0f;
        p.valores[rudera]  = 100.0f;
        nova               = genitor_gignere(g, &p, c->piscina);
        CREDO_NECESSE_NON_NIHIL(nova);
        _fines(nova, &imum, &summum_novae, &radius_novae);
        CREDO_VERUM(summum_novae >= 21.0f);
        CREDO_VERUM(radius_novae < 7.6f);
        _fines(ordinaria, &imum, &summum, &radius);
        CREDO_VERUM(summum <= summum_novae);
        CREDO_VERUM(radius > radius_novae + 1.0f);
    }

    CREDO_GRADUS("radius et ordines formam regunt");
    {
        p.valores[latus]  = 10.0f;
        lata              = genitor_gignere(g, &p, c->piscina);
        CREDO_NECESSE_NON_NIHIL(lata);
        _fines(lata, &imum, &summum, &radius);
        CREDO_VERUM(radius > 9.8f && radius < 10.6f);
        p.valores[latus]    = 7.0f;
        p.valores[ordines]  = 10.0f;
        humilis             = genitor_gignere(g, &p, c->piscina);
        CREDO_NECESSE_NON_NIHIL(humilis);
        _fines(humilis, &imum, &summum, &radius);
        CREDO_VERUM(summum >= 10.0f && summum < summum_novae - 8.0f);
    }

    CREDO_GRADUS("rudera 0: turris vetus sine acervis");
    {
        genitor_petitio_ordinaria(g, &p);
        p.semen            = VI;
        p.valores[rudera]  = 0.0f;
        humilis            = genitor_gignere(g, &p, c->piscina);
        CREDO_NECESSE_NON_NIHIL(humilis);
        _fines(humilis, &imum, &summum, &radius);
        CREDO_VERUM(radius < 7.6f);
        CREDO_VERUM(humilis->indicum < ordinaria->indicum);
    }
}

/* murum cum TEXTURIS in statuam vertere */
interior Statua*
_statua_picta (
                     Piscina* piscina,
              constans Murus* m,
        constans MuriMateria* texturae,
        constans MuriColores* colores,
          MuriStatuaMateriae* materiae,
             MuriStatuaSumma* summa)
{
    StatuaStructor* s = statua_structor_creare(piscina);

    memset(summa, ZEPHYRUM, magnitudo(*summa));
    si (   !s
        || !muri_statua_materias_parare(s, colores, VERUM, texturae,
            materiae)
        || !muri_statua_murum_addere(piscina, s, materiae, m, LV,
            RADIUS, _planum, NIHIL, summa))
    {
        redde NIHIL;
    }
    redde statua_structor_finire(s);
}

/* an imago statuae pixela unius ex novem imaginibus tegularum
 * monstret (non transcripta) */
interior b32
_communis (
        constans MuriMateria* t,
              constans Imago* imago)
{
    constans TexturaGenita* tegulae[III];
                       s32  i;

    tegulae[ZEPHYRUM]  = &t->strata;
    tegulae[I]         = &t->rudis;
    tegulae[II]        = &t->lapis;
    per (i = ZEPHYRUM; i < III; i++)
    {
        si (   imago->pixela == tegulae[i]->color.pixela
            || imago->pixela == tegulae[i]->normales.pixela
            || imago->pixela == tegulae[i]->physica.pixela)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_sectio_texturae (
    CredoContextus* c)
{
                   Piscina* p = piscina_generare_dynamicum("texturae",
                       XXXII * MCXXIV * MCXXIV);
                     Murus* vetus = _turris(c->piscina, VI, X);
                        i8* pixela;
                     Imago  petra;
               MuriMateria  sine_petra;
               MuriMateria  cum_petra;
                    Statua* plana;
                    Statua* picta;
                    Statua* altera;
                    Statua* rufa;
                    Statua* calcaria;
           MuriStatuaSumma  summa_plana;
           MuriStatuaSumma  summa_picta;
           MuriStatuaSumma  summa;
        MuriStatuaMateriae  m_plana;
        MuriStatuaMateriae  m_picta;
        MuriStatuaMateriae  m_rufa;
        MuriStatuaMateriae  m_calcaria;
        MuriStatuaMateriae  m;
                       i32  i;

    CREDO_NECESSE_NON_NIHIL(p);
    CREDO_NECESSE_NON_NIHIL(vetus);
    pixela = (i8*)piscina_allocare(p, XVI * XVI * IV);
    CREDO_NECESSE_NON_NIHIL(pixela);
    per (i = ZEPHYRUM; i < XVI * XVI; i++)
    {
        pixela[i * IV]        = (i8)CC;
        pixela[i * IV + I]    = (i8)C;
        pixela[i * IV + II]   = (i8)L;
        pixela[i * IV + III]  = (i8)CCLV;
    }
    petra.pixela    = pixela;
    petra.latitudo  = XVI;
    petra.altitudo  = XVI;
    CREDO_NECESSE(muri_materia_generare(p, NIHIL, 0.0f, I,
        &sine_petra));
    CREDO_NECESSE(muri_materia_generare(p, &petra, 2.0f, I,
        &cum_petra));
    plana     = _statua_picta(p, vetus, NIHIL,
        _lapis(MURI_LAPIS_GRANITUM), &m_plana, &summa_plana);
    picta     = _statua_picta(p, vetus, &sine_petra,
        _lapis(MURI_LAPIS_GRANITUM), &m_picta, &summa_picta);
    altera    = _statua_picta(p, vetus, &sine_petra,
        _lapis(MURI_LAPIS_GRANITUM), &m, &summa);
    rufa      = _statua_picta(p, vetus, &cum_petra,
        _lapis(MURI_LAPIS_GRANITUM), &m_rufa, &summa);
    calcaria  = _statua_picta(p, vetus, &cum_petra,
        _lapis(MURI_LAPIS_CALCARIUS), &m_calcaria, &summa);
    CREDO_NECESSE(plana && picta && altera && rufa && calcaria);

    CREDO_GRADUS("texturae reticulum non mutant");
    CREDO_AEQUALIS_I32(summa_picta.facies, summa_plana.facies);
    CREDO_AEQUALIS_I32(summa_picta.acervi, summa_plana.acervi);
    CREDO_AEQUALIS_I32(summa_picta.saxa, summa_plana.saxa);
    CREDO_AEQUALIS_I32(picta->indicum, plana->indicum);

    CREDO_GRADUS("sine texturis: nullae imagines, rudia eadem");
    CREDO_AEQUALIS_I32(plana->texturarum, ZEPHYRUM);
    CREDO_FALSUM(m_plana.texturae);
    CREDO_AEQUALIS_S32(m_plana.rudia[MURI_FACIES][II],
        m_plana.genera[MURI_FACIES][II]);

    CREDO_GRADUS("cum texturis: novem imagines, omnes COMMUNES");
    CREDO_VERUM(m_picta.texturae);
    CREDO_AEQUALIS_I32(picta->texturarum, IX);
    per (i = ZEPHYRUM; i < picta->texturarum; i++)
    {
        CREDO_VERUM(_communis(&sine_petra, &picta->texturae[i]));
        CREDO_VERUM(picta->texturae[i].pixela
            == altera->texturae[i].pixela);
    }

    CREDO_GRADUS("facies stratam fert, cetera rudem, saxa proiecta");
    {
        constans StatuaMateria* facies = &picta->materiae[
            m_picta.genera[MURI_FACIES][II]];
        constans StatuaMateria* rudis = &picta->materiae[
            m_picta.rudia[MURI_FACIES][II]];
        constans StatuaMateria* acervus = &picta->materiae[
            m_picta.rudera[I]];
        constans StatuaMateria* saxum = &picta->materiae[
            m_picta.saxa[I]];

        CREDO_VERUM(m_picta.rudia[MURI_FACIES][II]
            != m_picta.genera[MURI_FACIES][II]);
        CREDO_VERUM(picta->texturae[facies->textura].pixela
            == sine_petra.strata.color.pixela);
        CREDO_VERUM(picta->texturae[rudis->textura].pixela
            == sine_petra.rudis.color.pixela);
        CREDO_VERUM(picta->texturae[acervus->textura].pixela
            == sine_petra.rudis.color.pixela);
        CREDO_VERUM(picta->texturae[saxum->textura].pixela
            == sine_petra.lapis.color.pixela);
        CREDO_VERUM(facies->tabula_normalium > ZEPHYRUM);
        CREDO_VERUM(facies->tabula_physica > ZEPHYRUM);
        CREDO_VERUM(facies->proiecta == 0.0f);
        CREDO_VERUM(saxum->proiecta
            == MURI_MATERIA_LAPIDIS_TEGULA);
        CREDO_VERUM(facies->repetit_s && facies->repetit_t);
        /* pes muri obscurior: color materiae texturam multiplicat */
        CREDO_VERUM(picta->materiae[m_picta.genera[MURI_FACIES]
            [ZEPHYRUM]].color[I] < facies->color[I]);
    }

    CREDO_GRADUS("coordinatae texturae variant cum texturis solis");
    {
        f32 minimum_p  = 1e9f;
        f32 maximum_p  = -1e9f;
        b32 variat     = FALSUM;

        per (i = ZEPHYRUM; i < picta->verticum; i++)
        {
            f32 u = picta->coordinatae[(memoriae_index)i * II];

            minimum_p = u < minimum_p ? u : minimum_p;
            maximum_p = u > maximum_p ? u : maximum_p;
        }
        per (i = ZEPHYRUM; i < plana->verticum * II; i++)
        {
            si (plana->coordinatae[i] != 0.5f)
            {
                variat = VERUM;
            }
        }
        CREDO_FALSUM(variat);
        /* soli vertices saxorum solutorum (proiecta) coordinatas
         * medias habent: XXXVI per saxum */
        {
            i32 media = ZEPHYRUM;

            per (i = ZEPHYRUM; i < picta->verticum; i++)
            {
                si (   picta->coordinatae[(memoriae_index)i * II]
                        == 0.5f
                    && picta->coordinatae[(memoriae_index)i * II + I]
                        == 0.5f)
                {
                    media++;
                }
            }
            CREDO_AEQUALIS_I32(media, summa_picta.saxa * XXXVI);
        }
        /* via turris 2 pi r longa: u ad eam per VIII divisam (fasciae
         * latericiae 2.5 plus) */
        CREDO_VERUM(maximum_p - minimum_p
            > (f32)(2.0 * 3.14159 * RADIUS / 8.0) - 0.5f);
        CREDO_VERUM(maximum_p - minimum_p
            < (f32)(2.0 * 3.14159 * RADIUS / 8.0 * 2.5) + 0.5f);
    }

    CREDO_GRADUS("granitum colorem petrae loci sumit; calcarius non");
    {
        constans StatuaMateria* grisea = &picta->materiae[
            m_picta.genera[MURI_FACIES][II]];
        constans StatuaMateria* rubra = &rufa->materiae[
            m_rufa.genera[MURI_FACIES][II]];
        constans StatuaMateria* alba = &calcaria->materiae[
            m_calcaria.genera[MURI_FACIES][II]];

        CREDO_VERUM(grisea->color[II] >= grisea->color[ZEPHYRUM]);
        CREDO_VERUM(rubra->color[ZEPHYRUM] > rubra->color[I] * 2.0f);
        CREDO_VERUM(rubra->color[I] > rubra->color[II] * 2.0f);
        CREDO_VERUM(alba->color[ZEPHYRUM] < alba->color[I] * 1.3f);
    }
    piscina_destruere(p);
}

/* GRADUS SUMMI: loca in facie exteriore turris (radius RADIUS) ubi
 * duo vertices summi demissi (inter dimidium ordinem et ordinem)
 * altitudine differunt. Fines cellularum id licite faciunt (latus
 * inter eas pingitur); media cellularum in arcu non debent */
interior i32
_gradus_summi (
    constans Statua* s)
{
    i32 numerus = ZEPHYRUM;
    i32 i;
    i32 j;

    per (i = ZEPHYRUM; i < s->verticum; i++)
    {
        constans f32* a = &s->positiones[(memoriae_index)i * III];
                 f64  pars = (f64)a[I] - floor((f64)a[I]);
                 b32  primus = VERUM;
                 b32  differt = FALSUM;

        si (   pars < 0.501 || pars > 0.999
            || fabs(sqrt((f64)a[ZEPHYRUM] * a[ZEPHYRUM]
                + (f64)a[II] * a[II]) - RADIUS) > 0.01)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < s->verticum; j++)
        {
            constans f32* b = &s->positiones[(memoriae_index)j * III];

            si (   fabs((f64)(a[ZEPHYRUM] - b[ZEPHYRUM])) > 1e-4
                || fabs((f64)(a[II] - b[II])) > 1e-4
                || floor((f64)b[I]) != floor((f64)a[I])
                || (f64)b[I] - floor((f64)b[I]) < 0.501)
            {
                perge;
            }
            /* locus semel numeratur, quoto vertice primo
             * occurrit (ordo verticum per materias mutatur) */
            si (j < i)
            {
                primus = FALSUM;
            }
            si (fabs((f64)(a[I] - b[I])) > 1e-4)
            {
                differt = VERUM;
            }
        }
        si (differt && primus)
        {
            numerus++;
        }
    }
    redde numerus;
}

/* vertices summi demissi in facie exteriore turris */
interior i32
_demissi (
    constans Statua* s)
{
    i32 numerus = ZEPHYRUM;
    i32 i;

    per (i = ZEPHYRUM; i < s->verticum; i++)
    {
        constans f32* a     = &s->positiones[(memoriae_index)i * III];
                 f64  pars  = (f64)a[I] - floor((f64)a[I]);

        si (   pars > 0.501 && pars < 0.999
            && fabs(sqrt((f64)a[ZEPHYRUM] * a[ZEPHYRUM]
                + (f64)a[II] * a[II]) - RADIUS) < 0.01)
        {
            numerus++;
        }
    }
    redde numerus;
}

interior vacuum
_sectio_rimae (
    CredoContextus* c)
{
                  Murus* vetus = _turris(c->piscina, VI, X);
                 Statua* statua;
        MuriStatuaSumma  summa;

    CREDO_NECESSE_NON_NIHIL(vetus);
    statua = _statua(c->piscina, vetus, ZEPHYRUM, &summa);
    CREDO_NECESSE_NON_NIHIL(statua);
    CREDO_GRADUS("turris semen VI aetas X: numeri post rimas clausas");
    /* numeri ex statu in imaginibus viso (2026-12-24): latera inter
     * cellulas quarum summa demissa sunt pinguntur; summum cuius
     * dimidium tenetur in medio secatur; partes cellulae sectae
     * altitudinem loci sui sumunt (gradus in finibus cellularum
     * soli) */
    CREDO_AEQUALIS_I32(summa.facies, MMCC);
    /* XV loca (antea LXII: vertices iterati bis numerabantur) */
    CREDO_AEQUALIS_I32(_gradus_summi(statua), XV);
    CREDO_AEQUALIS_I32(_demissi(statua), CCCXXXII);

    CREDO_GRADUS("muri RECTI: summum semitentum in medio secatur");
    {
        /* numerus ex statu viso; in muro recto cellula non secatur
         * nisi dimidium summi fracti tenetur */
        Murus* rectus = _quadratum_rectum(c->piscina, VI, X);

        CREDO_NECESSE_NON_NIHIL(rectus);
        statua = _statua(c->piscina, rectus, ZEPHYRUM, &summa);
        CREDO_NECESSE_NON_NIHIL(statua);
        /* 2598 ante angulos iunctos: initia segmentorum in angulis
         * nunc quoque clauduntur */
        CREDO_AEQUALIS_I32(summa.facies, 2667);

        CREDO_GRADUS("anguli viae: strata in bisectrice congruunt");
        {
            /* quadratum dimidii XII: facies interior muri in angulo
             * ad (a, a) stare debet (a = XII minus crassitudo), non
             * ad (XII, a) nec (a, XII) ubi finis quadratus staret */
            f64 a = 12.0 - rectus->via->segmenta[ZEPHYRUM].crassitudo;
            i32 iuncti = ZEPHYRUM;
            i32 quadrati = ZEPHYRUM;
            i32 i;

            per (i = ZEPHYRUM; i < statua->verticum; i++)
            {
                constans f32* p
                    = &statua->positiones[(memoriae_index)i * III];
                         f64 x = fabs((f64)p[ZEPHYRUM]);
                         f64 z = fabs((f64)p[II]);

                si (fabs(x - a) < 1e-3 && fabs(z - a) < 1e-3)
                {
                    iuncti++;
                }
                si (   (fabs(x - 12.0) < 1e-3 && fabs(z - a) < 1e-3)
                    || (fabs(z - 12.0) < 1e-3 && fabs(x - a) < 1e-3))
                {
                    quadrati++;
                }
            }
            CREDO_VERUM(iuncti >= VIII);
            CREDO_AEQUALIS_I32(quadrati, ZEPHYRUM);
        }
    }

    CREDO_GRADUS("latus turris ad faciem exteriorem cursus secatur; "
        "cursus manet");
    {
        /* latus turris in linea viae cursus stat (facies exterior).
         * Stratum intimum lateris ibi finiri debet ubi linea eius
         * lineam viae cursus secat, non in fine quadrato (qui intra
         * aut extra cursum staret) */
                    Murus* turritus = _quadratum_turritum(c->piscina);
         constans MuriVia* via;
                      s32  j;
                      i32  iuncturae  = ZEPHYRUM;
                      i32  secti      = ZEPHYRUM;
                      i32  quadrati   = ZEPHYRUM;

        CREDO_NECESSE_NON_NIHIL(turritus);
        statua = _statua(c->piscina, turritus, ZEPHYRUM, &summa);
        CREDO_NECESSE_NON_NIHIL(statua);
        via = turritus->via;
        per (j = ZEPHYRUM; j < via->numerus; j++)
        {
            constans MuriSegmentum* g = &via->segmenta[j];
                               s32  latus;

            si (!g->turris || g->arcus)
            {
                perge;
            }
            per (latus = ZEPHYRUM; latus < II; latus++)
            {
                constans MuriSegmentum* v = &via->segmenta[(j
                    + (latus ? I : via->numerus - I)) % via->numerus];
                f64 p_x;
                f64 p_z;
                f64 n_x;
                f64 n_z;
                f64 c_x;
                f64 c_z;
                f64 m_x;
                f64 m_z;
                f64 t;

                si (v->turris || v->arcus)
                {
                    perge;
                }
                iuncturae++;
                muri_in_via(g, latus ? g->s1 - g->s0 : 0.0, &p_x, &p_z,
                    &n_x, &n_z);
                p_x += n_x * g->crassitudo;
                p_z += n_z * g->crassitudo;
                muri_in_via(v, 0.0, &c_x, &c_z, &m_x, &m_z);
                t = -((p_x - c_x) * m_x + (p_z - c_z) * m_z)
                    / (g->d_x * m_x + g->d_z * m_z);
                si (_vertices_prope(statua, p_x + g->d_x * t,
                        p_z + g->d_z * t) > ZEPHYRUM)
                {
                    secti++;
                }
                si (   fabs(t) > 0.05
                    && _vertices_prope(statua, p_x, p_z) > ZEPHYRUM)
                {
                    quadrati++;
                }
            }
        }
        CREDO_AEQUALIS_I32(iuncturae, VIII);
        CREDO_AEQUALIS_I32(secti, VIII);
        CREDO_AEQUALIS_I32(quadrati, ZEPHYRUM);
    }
}

/* altitudo media triangulorum materiarum [a, b]; -1 si nulla.
 * numerus triangulorum in *triangula */
interior f64
_altitudo_media (
    constans Statua* s,
                s32  a,
                s32  b,
                i32* triangula)
{
    f64 summa    = 0.0;
    i32 numerus  = ZEPHYRUM;
    i32 p;
    i32 i;

    per (p = ZEPHYRUM; p < s->partium; p++)
    {
        constans StatuaPars* pars = &s->partes[p];

        si (pars->materia < a || pars->materia > b)
        {
            perge;
        }
        per (i = ZEPHYRUM; i < pars->indicum; i++)
        {
            summa += (f64)s->positiones[(memoriae_index)
                s->indices[pars->index_primus + i] * III + I];
            numerus++;
        }
    }
    *triangula = numerus / III;
    redde numerus ? summa / (f64)numerus : -1.0;
}

interior vacuum
_sectio_muscus (
    CredoContextus* c)
{
                  Murus* novus   = _turris(c->piscina, VI, ZEPHYRUM);
                  Murus* medius  = _turris(c->piscina, VI, V);
                  Murus* vetus   = _turris(c->piscina, VI, X);
        MuriStatuaSumma  summa;
        MuriStatuaSumma  summa_media;
        MuriStatuaSumma  summa_gressus;
                 Statua* statua;
                    i32  musci;
                    i32  omnia;
                    i32  cacumina;
                    f64  alta_musci;
                    f64  alta_omnium;

    CREDO_NECESSE_NON_NIHIL(novus);
    CREDO_NECESSE_NON_NIHIL(medius);
    CREDO_NECESSE_NON_NIHIL(vetus);

    CREDO_GRADUS("murus novus: nec muscus nec lichen");
    statua = _statua(c->piscina, novus, ZEPHYRUM, &summa);
    CREDO_NECESSE_NON_NIHIL(statua);
    CREDO_AEQUALIS_I32(summa.muscosae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(summa.lichenosae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(summa.cacumina, ZEPHYRUM);
    (vacuum)_altitudo_media(statua, XXVII, XLII, &musci);
    CREDO_AEQUALIS_I32(musci, ZEPHYRUM);

    CREDO_GRADUS("aetas V: muscus aliquis, summa nondum muscosa");
    statua = _statua(c->piscina, medius, ZEPHYRUM, &summa_media);
    CREDO_NECESSE_NON_NIHIL(statua);
    CREDO_MAIOR_I32(summa_media.muscosae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(summa_media.cacumina, ZEPHYRUM);

    CREDO_GRADUS("aetas X: plus musci; lichen; summa fracta muscosa");
    statua = _statua(c->piscina, vetus, ZEPHYRUM, &summa);
    CREDO_NECESSE_NON_NIHIL(statua);
    /* pars cellularum muscosa cum aetate crescit */
    CREDO_VERUM((f64)summa.muscosae / (f64)summa.cellulae
        > 1.5 * (f64)summa_media.muscosae
            / (f64)summa_media.cellulae);
    CREDO_MAIOR_I32(summa.lichenosae, ZEPHYRUM);
    CREDO_MAIOR_I32(summa.cacumina, ZEPHYRUM);
    /* non totus murus: minus quam dimidium */
    CREDO_VERUM(summa.muscosae * II < summa.cellulae);
    CREDO_VERUM(summa.lichenosae < summa.muscosae);

    CREDO_GRADUS("muscus ad pedem: triangula muscosa humiliora");
    alta_musci   = _altitudo_media(statua, XXVII, XXVIII, &musci);
    alta_omnium  = _altitudo_media(statua, ZEPHYRUM, XLII, &omnia);
    CREDO_MAIOR_I32(musci, ZEPHYRUM);
    CREDO_VERUM(musci < omnia);
    CREDO_VERUM(alta_musci < alta_omnium - 1.0);
    /* summa muscosa: materia XLII, altiora quam medium */
    CREDO_VERUM(_altitudo_media(statua, XLII, XLII, &cacumina)
        > alta_omnium);
    CREDO_AEQUALIS_I32(cacumina >= (i32)summa.cacumina * II,
        VERUM);

    CREDO_GRADUS("materiae musci virides, lichenis pallidae");
    CREDO_VERUM(statua->materiae[XXVIII].color[I]
        > statua->materiae[XXVIII].color[ZEPHYRUM]);
    CREDO_VERUM(statua->materiae[XXVIII].color[I]
        > statua->materiae[XXVIII].color[II] * 1.5f);
    /* densus viridior quam levis */
    CREDO_VERUM(statua->materiae[XXVIII].color[II]
        < statua->materiae[XXVII].color[II]);
    CREDO_VERUM(statua->materiae[XXIX].color[ZEPHYRUM]
        > statua->materiae[XXIX].color[II]);

    CREDO_GRADUS("superficies ambulanda: nullus muscus");
    statua = _statua_gressus(c->piscina, vetus, ZEPHYRUM,
        &summa_gressus);
    CREDO_NECESSE_NON_NIHIL(statua);
    CREDO_AEQUALIS_I32(summa_gressus.muscosae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(summa_gressus.cacumina, ZEPHYRUM);
}

/* robur cellularum generis unius intra 0.6 .. 1.4 roboris dati (pinnae
 * infirmiores sunt); quot inventae */
interior i32
_robur_generis (
    CredoContextus* c,
    constans Murus* m,
               i32  genus,
               s32  robur)
{
    i32 numerus  = ZEPHYRUM;
    i32 cadunt   = ZEPHYRUM;
    i32 i;

    (vacuum)c;
    per (i = ZEPHYRUM; i < (i32)(m->loci * m->ordines * MURI_STRATA);
        i++)
    {
        si (   m->status[i]      != MURI_STANS
            || (i32)m->genera[i] != genus)
        {
            perge;
        }
        numerus++;
        cadunt += m->robur[i] * X > robur * XIV + X
            || m->robur[i] * C < robur * XXXV ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(cadunt, ZEPHYRUM);
    redde numerus;
}

/* lapis a vocante datus, nullus e_x paratis: frusta longa, trabes
 * debiles, color viridis, sine musco */
interior vacuum
_sectio_lapis_alienus (
    CredoContextus* c)
{
         MuriConsilium  consilium;
         MuriPraecepta  praecepta = muri_praecepta_ordinaria();
           MuriColores  colores;
           MuriColores  pravi;
        StatuaStructor* s = statua_structor_creare(c->piscina);
    MuriStatuaMateriae  materiae;
                 Murus* granitum;
                 Murus* alienus;
                Statua* statua;
          constans f32* facies;
          constans f32* muscus;

    memset(&consilium, ZEPHYRUM, magnitudo(consilium));
    consilium.clausus        = VERUM;
    consilium.rotundum       = VERUM;
    consilium.turris.radius  = RADIUS;
    praecepta.ordines        = ORDINES;
    praecepta.turris         = RADIUS;
    praecepta.crassitudo     = RADIUS * 0.5;
    praecepta.semen          = VI;
    granitum = muri_struere(c->piscina, &consilium, &praecepta,
        _planum, NIHIL);
    praecepta.lapis.cellula  = 3.3;
    praecepta.lapis.facies   = 1700;
    praecepta.lapis.nucleus  = 800;
    praecepta.lapis.angulus  = 1900;
    praecepta.lapis.fascia   = 5000;
    praecepta.lapis.limen    = 400;
    alienus = muri_struere(c->piscina, &consilium, &praecepta, _planum,
        NIHIL);
    CREDO_NECESSE(s && granitum && alienus);

    CREDO_GRADUS("frusta longiora, robur a vocante");
    CREDO_VERUM(alienus->loci * IV < granitum->loci * III);
    CREDO_VERUM(_robur_generis(c, granitum, MURI_FASCIA, 3300) > X);
    CREDO_VERUM(_robur_generis(c, granitum, MURI_LIMEN_SUPERUM, 3000)
        > ZEPHYRUM);
    CREDO_VERUM(_robur_generis(c, alienus, MURI_FASCIA, 5000) > X);
    CREDO_VERUM(_robur_generis(c, alienus, MURI_LIMEN_SUPERUM, 400)
        > ZEPHYRUM);

    CREDO_GRADUS("colores a vocante; mixtio nulla muscum tollit");
    CREDO_FALSUM(muri_statua_colores(-I, &colores));
    CREDO_FALSUM(muri_statua_colores(MURI_LAPIDES, &colores));
    CREDO_FALSUM(muri_statua_colores(ZEPHYRUM, NIHIL));
    CREDO_NECESSE(muri_statua_colores(MURI_LAPIS_GRANITUM, &colores));
    colores.facies[ZEPHYRUM]         = 0.2;
    colores.facies[I]                = 0.6;
    colores.facies[II]               = 0.3;
    colores.muscus_mixtio[ZEPHYRUM]  = 0.0;
    colores.muscus_mixtio[I]         = 0.0;
    pravi                            = colores;
    pravi.muscus[II]                 = 1.01;
    CREDO_VERUM(muri_statua_colores_valent(&colores));
    CREDO_FALSUM(muri_statua_colores_valent(&pravi));
    CREDO_FALSUM(muri_statua_colores_valent(NIHIL));
    CREDO_FALSUM(muri_statua_materias_parare(s, &pravi, VERUM, NIHIL,
        &materiae));
    CREDO_NECESSE(muri_statua_materias_parare(s, &colores, VERUM,
        NIHIL, &materiae));
    CREDO_NECESSE(muri_statua_murum_addere(c->piscina, s, &materiae,
        alienus, ZEPHYRUM, RADIUS, _planum, NIHIL, NIHIL));
    statua = statua_structor_finire(s);
    CREDO_NECESSE_NON_NIHIL(statua);
    facies = statua->materiae[materiae.genera[MURI_FACIES][II]].color;
    muscus = statua->materiae[materiae.muscus[MURI_FACIES][I]].color;
    CREDO_VERUM(facies[I] > facies[ZEPHYRUM] * 2.0f);
    CREDO_VERUM(facies[I] > facies[II] * 1.5f);
    CREDO_VERUM(muscus[I] > muscus[ZEPHYRUM] * 2.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "texturae", _sectio_texturae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rimae", _sectio_rimae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rudera", _sectio_rudera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "materiae", _sectio_materiae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "reticulum", _sectio_reticulum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gressus", _sectio_gressus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "genitor", _sectio_genitor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "muscus", _sectio_muscus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lapis_alienus", _sectio_lapis_alienus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("muri_statua", SECTIONES);
}
