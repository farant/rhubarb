/* probatio_castella_statua.c - murus ruinosus ut reticulum: rudera
 * (muri_rudera), facies et acervi (castella_statua), genitor "turris".
 *
 * Numeri integri (cellulae, facies, acervi, saxa) exiguntur; loci
 * verticum intra fines et bis idem. */

#include "latina.h"
#include "credo.h"
#include "castella_statua.h"
#include "genitor.h"
#include "genitor_turris.h"
#include "genitores.h"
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

/* murum in statuam vertere; summa scribitur */
interior Statua*
_statua (
                Piscina* piscina,
         constans Murus* m,
                    s32  rudera,
    CastellaStatuaSumma* summa)
{
            StatuaStructor* s = statua_structor_creare(piscina);
    CastellaStatuaMateriae  materiae;

    memset(summa, ZEPHYRUM, magnitudo(*summa));
    si (   !s
        || !castella_statua_materias_parare(s,
            CASTELLA_LAPIS_GRANITUM, VERUM, &materiae)
        || !castella_statua_murum_addere(piscina, s, &materiae, m,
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
    CastellaStatuaSumma* summa)
{
            StatuaStructor* s = statua_structor_creare(piscina);
    CastellaStatuaMateriae  materiae;

    memset(summa, ZEPHYRUM, magnitudo(*summa));
    si (   !s || !castella_statua_materias_gressus(s, &materiae)
        || !castella_statua_murum_addere(piscina, s, &materiae, m,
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
       CastellaStatuaSumma  summa_picturae;
       CastellaStatuaSumma  summa;
    CastellaStatuaMateriae  materiae;

    CREDO_NECESSE_NON_NIHIL(novus);
    CREDO_NECESSE_NON_NIHIL(vetus);

    CREDO_GRADUS("argumenta prava");
    CREDO_FALSUM(castella_statua_materias_gressus(NIHIL, &materiae));
    CREDO_FALSUM(castella_statua_materias_gressus(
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
    CastellaStatuaMateriae  m;
    CastellaStatuaMateriae  sine;
                       s32  genus;
                       s32  u;

    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_FALSUM(castella_statua_materias_parare(NIHIL,
        CASTELLA_LAPIS_GRANITUM, VERUM, &m));
    CREDO_FALSUM(castella_statua_materias_parare(s,
        CASTELLA_LAPIS_GRANITUM, VERUM, NIHIL));
    CREDO_FALSUM(castella_statua_materias_parare(s, -I, VERUM, &m));
    CREDO_FALSUM(castella_statua_materias_parare(s, CASTELLA_LAPIDES,
        VERUM, &m));
    CREDO_VERUM(castella_statua_materias_parare(s,
        CASTELLA_LAPIS_GRANITUM, VERUM, &m));
    CREDO_VERUM(m.lateres);
    /* omnes materiae diversae: V genera per IV umbras, III ruderum,
     * III saxorum, later */
    per (genus = ZEPHYRUM; genus < CASTELLA_STATUA_GENERA; genus++)
    {
        per (u = ZEPHYRUM; u < CASTELLA_STATUA_UMBRAE; u++)
        {
            CREDO_AEQUALIS_S32(m.genera[genus][u],
                genus * CASTELLA_STATUA_UMBRAE + u);
        }
    }
    CREDO_AEQUALIS_S32(m.rudera[ZEPHYRUM], XX);
    CREDO_AEQUALIS_S32(m.saxa[II], XXV);
    CREDO_AEQUALIS_S32(m.later, XXVI);
    CREDO_VERUM(castella_statua_materias_parare(s,
        CASTELLA_LAPIS_CALCARIUS, FALSUM, &sine));
    CREDO_FALSUM(sine.lateres);
    CREDO_AEQUALIS_S32(sine.genera[ZEPHYRUM][ZEPHYRUM], XXVII);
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
    CastellaStatuaSumma  summa_nova;
    CastellaStatuaSumma  summa_vetus;
    CastellaStatuaSumma  summa_iterum;
    CastellaStatuaSumma  summa_nuda;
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
    CastellaStatuaMateriae  materiae;
       CastellaStatuaSumma  summa;
                       s32  i;

    CREDO_NECESSE_NON_NIHIL(m);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_NECESSE(castella_statua_materias_parare(s,
        CASTELLA_LAPIS_ARENARIUS, FALSUM, &materiae));
    memset(&summa, ZEPHYRUM, magnitudo(summa));
    CREDO_FALSUM(castella_statua_murum_addere(NIHIL, s, &materiae, m,
        LV, RADIUS, _planum, NIHIL, &summa));
    CREDO_FALSUM(castella_statua_murum_addere(c->piscina, NIHIL,
        &materiae, m, LV, RADIUS, _planum, NIHIL, &summa));
    CREDO_FALSUM(castella_statua_murum_addere(c->piscina, s, NIHIL, m,
        LV, RADIUS, _planum, NIHIL, &summa));
    CREDO_FALSUM(castella_statua_murum_addere(c->piscina, s, &materiae,
        NIHIL, LV, RADIUS, _planum, NIHIL, &summa));
    CREDO_FALSUM(castella_statua_murum_addere(c->piscina, s, &materiae,
        m, LV, RADIUS, NIHIL, NIHIL, &summa));
    CREDO_AEQUALIS_I32(summa.facies, ZEPHYRUM);
    /* summa NIHIL licet */
    CREDO_VERUM(castella_statua_murum_addere(c->piscina, s, &materiae,
        m, LV, RADIUS, _planum, NIHIL, NIHIL));

    CREDO_GRADUS("murus totus ablatus: nec facies nec rudera");
    {
        StatuaStructor* vacuus = statua_structor_creare(c->piscina);

        CREDO_NECESSE_NON_NIHIL(vacuus);
        CREDO_NECESSE(castella_statua_materias_parare(vacuus,
            CASTELLA_LAPIS_GRANITUM, VERUM, &materiae));
        per (i = ZEPHYRUM; i < m->loci * m->ordines * MURI_STRATA;
            i++)
        {
            si (m->status[i] != MURI_NULLA)
            {
                m->status[i] = MURI_ABLATA;
            }
        }
        CREDO_VERUM(castella_statua_murum_addere(c->piscina, vacuus,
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

    CREDO_VERUM(genitores_invenire("turris") == g);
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

hic_manens constans CredoSectio SECTIONES[] = {
    { "rudera", _sectio_rudera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "materiae", _sectio_materiae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "reticulum", _sectio_reticulum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gressus", _sectio_gressus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "genitor", _sectio_genitor, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("castella_statua", SECTIONES);
}
