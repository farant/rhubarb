/* probatio_orbis.c - strata lata mundi: elevatio, terra et mare,
 * altitudo lata, tegula. */

#include "latina.h"
#include "credo.h"
#include "orbis.h"
#include "piscina.h"

#define AREA  M       /* cellae per latus areae scrutatae */
#define SALTUS XX
#include <stdio.h>
#include <string.h>
#define AUREUS_SUMMA_PLAGAE  61261434u
#define AUREUS_SUMMA_UMORIS  3924400687u
#define AUREUS_SUMMA_CALORIS 2930946403u
#define AUREUS_LACUUM       XVII
#define AUREUS_AREA         40935
#define AUREUS_SUMMA_AREAE  9727820u
#define AUREUS_SUMMA_AQUAE  3428761671u
#define AUREUS_SUMMA_FLUXUS 63266076u

nomen structura {
    s32 summa;      /* altitudo summa, unitates */
    s32 minima;
    s32 maris;      /* cellae in mari */
    s32 montium;    /* cellae supra C unitates */
    s32 omnes;
    s32 gradus;     /* differentia maxima inter cellas vicinas */
} Summarium;

interior Summarium
_scrutari (
    constans OrbisMundus* o)
{
    Summarium s;
          s32 j;
          s32 k;

    s.summa    = -100000;
    s.minima   = 100000;
    s.maris    = ZEPHYRUM;
    s.montium  = ZEPHYRUM;
    s.omnes    = ZEPHYRUM;
    s.gradus   = ZEPHYRUM;
    per (j = -AREA; j < AREA; j += SALTUS)
    {
        per (k = -AREA; k < AREA; k += SALTUS)
        {
            s32 h = orbis_altitudo(o, k, j) / FIXUS_UNUM;
            s32 d = orbis_altitudo(o, k + I, j) / FIXUS_UNUM - h;

            d          = d < ZEPHYRUM ? -d : d;
            s.gradus   = d > s.gradus ? d : s.gradus;
            s.summa    = h > s.summa ? h : s.summa;
            s.minima   = h < s.minima ? h : s.minima;
            s.maris    += h < ZEPHYRUM ? I : ZEPHYRUM;
            s.montium  += h > C ? I : ZEPHYRUM;
            s.omnes++;
        }
    }
    redde s;
}

interior vacuum
_sectio_puncta (
    CredoContextus* c)
{
    OrbisMundus a          = orbis_mundus(VII);
    OrbisMundus b          = orbis_mundus(VII);
    OrbisMundus alter      = orbis_mundus(VIII);
            s32 differunt  = ZEPHYRUM;
            s32 extra      = ZEPHYRUM;
            s32 j;
            s32 k;

    (vacuum)c;
    CREDO_GRADUS("semen idem eosdem numeros dat; aliud alios");
    per (j = -LX; j < LX; j += VII)
    {
        per (k = -LX; k < LX; k += VII)
        {
            s32 e = orbis_elevatio(&a, k * V, j * V);
            s32 t = orbis_terra(&a, k * V, j * V);

            CREDO_AEQUALIS_S32(e, orbis_elevatio(&b, k * V, j * V));
            CREDO_AEQUALIS_S32(orbis_altitudo(&a, k * V, j * V),
                orbis_altitudo(&b, k * V, j * V));
            differunt += orbis_altitudo(&a, k * V, j * V)
                != orbis_altitudo(&alter, k * V, j * V)
                ? I : ZEPHYRUM;
            extra += e < ZEPHYRUM || e > FIXUS_UNUM || t < ZEPHYRUM
                || t > FIXUS_UNUM ? I : ZEPHYRUM;
        }
    }
    CREDO_MAIOR_AUT_AEQUALIS_S32(differunt, CC);
    CREDO_GRADUS("elevatio et terra intra 0 .. FIXUS_UNUM manent");
    CREDO_AEQUALIS_S32(extra, ZEPHYRUM);

    CREDO_GRADUS("numeri AUREI (semen VII): eadem cella idem in omni"
        " machina; formula mutata hic apparet");
    CREDO_AEQUALIS_S32(orbis_terra(&a, ZEPHYRUM, ZEPHYRUM), 35507);
    CREDO_AEQUALIS_S32(orbis_elevatio(&a, ZEPHYRUM, ZEPHYRUM), 5255);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, ZEPHYRUM, ZEPHYRUM),
        3076841);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, -MMM, MMM), -2621440);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, -CLX, -X), 3259417);
    CREDO_AEQUALIS_S32(orbis_elevatio(&a, XL, -CCCXXX), 96);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, XL, -CCCXXX), 1727868);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, CM, -CM), -2621440);
    CREDO_AEQUALIS_S32(orbis_elevatio(&a, -LXXVII, V), 22117);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, -LXXVII, V), 8769768);
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
    OrbisMundus o       = orbis_mundus(VII);
      Summarium s       = _scrutari(&o);
    OrbisMundus planus  = orbis_mundus(VII);
    OrbisMundus altus   = orbis_mundus(VII);
      Summarium p;
      Summarium q;

    (vacuum)c;
    CREDO_GRADUS("montes veri: longe supra terram hodiernam");
    CREDO_MAIOR_AUT_AEQUALIS_S32(s.summa, CCC);
    CREDO_MINOR_AUT_AEQUALIS_S32(s.summa,
        o.formula.montis_altitudo + o.formula.plani_altitudo
        + II * o.formula.collium_altitudo);
    CREDO_GRADUS("sed pars minor mundi montana est, et mare adest");
    CREDO_MAIOR_AUT_AEQUALIS_S32(s.montium, s.omnes / L);
    CREDO_MINOR_AUT_AEQUALIS_S32(s.montium, s.omnes / II);
    CREDO_MAIOR_AUT_AEQUALIS_S32(s.maris, s.omnes / XX);
    CREDO_MINOR_AUT_AEQUALIS_S32(s.maris, s.omnes * III / IV);
    CREDO_MAIOR_AUT_AEQUALIS_S32(s.minima, -o.formula.maris_profundum);
    CREDO_GRADUS("altitudo lata lenis: nullus saltus inter vicinas");
    CREDO_MINOR_AUT_AEQUALIS_S32(s.gradus, XXIV);

    CREDO_GRADUS("formula regit: sine montibus planum, limen altum"
        " montes tollit");
    planus.formula.montis_altitudo  = ZEPHYRUM;
    p                               = _scrutari(&planus);
    CREDO_MINOR_AUT_AEQUALIS_S32(p.summa,
        o.formula.plani_altitudo + II * o.formula.collium_altitudo
        + o.formula.terrae_clivus + II * o.formula.asperitas);
    altus.formula.montium_limen  = FIXUS_UNUM;
    q                            = _scrutari(&altus);
    CREDO_AEQUALIS_S32(q.montium, ZEPHYRUM);
    CREDO_AEQUALIS_S32(q.maris, s.maris);
}

interior vacuum
_sectio_mare (
    CredoContextus* c)
{
    OrbisMundus o     = orbis_mundus(VII);
            s32 mala  = ZEPHYRUM;
            s32 j;
            s32 k;

    (vacuum)c;
    CREDO_GRADUS("mare infra 0 et sine elevatione; terra numquam"
        " infra 0");
    per (j = -AREA; j < AREA; j += SALTUS)
    {
        per (k = -AREA; k < AREA; k += SALTUS)
        {
            s32 terra  = orbis_terra(&o, k, j);
            s32 h      = orbis_altitudo(&o, k, j);

            si (terra < o.formula.maris_limen)
            {
                mala += h > ZEPHYRUM ? I : ZEPHYRUM;
                mala += orbis_elevatio(&o, k, j) != ZEPHYRUM
                    ? I : ZEPHYRUM;
            }
            alioquin
            {
                mala += h < ZEPHYRUM ? I : ZEPHYRUM;
            }
        }
    }
    CREDO_AEQUALIS_S32(mala, ZEPHYRUM);
}

interior vacuum
_sectio_tegula (
    CredoContextus* c)
{
     OrbisMundus  o     = orbis_mundus(III);
     OrbisTegula* t     = orbis_tegulam_creare(c->piscina, &o, -II, I);
             s32  mala  = ZEPHYRUM;
             s32  j;
             s32  k;

    CREDO_GRADUS("tegula eosdem numeros ac functiones puncti habet,"
        " in cellis negativis quoque");
    CREDO_NECESSE(t != NIHIL);
    CREDO_AEQUALIS_S32(t->x, -II);
    CREDO_AEQUALIS_S32(t->z, I);
    per (j = ZEPHYRUM; j < ORBIS_TEGULA_LATUS; j += III)
    {
        per (k = ZEPHYRUM; k < ORBIS_TEGULA_LATUS; k += III)
        {
            s32 cx   = -II * ORBIS_TEGULA_LATUS + k;
            s32 c_z  = ORBIS_TEGULA_LATUS + j;

            mala += t->altitudo[j * ORBIS_TEGULA_LATUS + k]
                != orbis_altitudo(&o, cx, c_z) ? I : ZEPHYRUM;
            mala += t->elevatio[j * ORBIS_TEGULA_LATUS + k]
                != orbis_elevatio(&o, cx, c_z) ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32(mala, ZEPHYRUM);
    CREDO_GRADUS("argumenta NIHIL: tegula nulla");
    CREDO_NIHIL(orbis_tegulam_creare(NIHIL, &o, ZEPHYRUM, ZEPHYRUM));
    CREDO_NIHIL(orbis_tegulam_creare(c->piscina, NIHIL, ZEPHYRUM,
        ZEPHYRUM));
}

/* numeri aquae fenestrae, ad leges et ad numeros aureos */
nomen structura {
    s32 sursum;        /* cellae quae in libram altiorem fluunt */
    s32 sub_solo;      /* cellae ubi aqua infra solum */
    s32 extra;         /* fluxus e fenestra aut invalidus */
    s32 maris_mala;    /* mare sine libra 0 aut cum fluxu */
    s32 profundissima; /* aqua stans maxima (punctum fixum) */
    s32 exitus_area;   /* summa areae exituum */
    s32 areae_mala;    /* area != I + areae influentium */
    s32 area_maxima;
    s32 lacus_mali;    /* numerus lacus extra I .. lacuum */
    s32 lacus_inaequi; /* cellae lacus cum libra alia ac lacus sui */
    s32 lacus_parvi;   /* lacus paucioribus cellis quam formula */
    i32 summa_areae;   /* summae involutae: numeri aurei */
    i32 summa_aquae;
    i32 summa_fluxus;
} NumeriAquae;

interior NumeriAquae
_aquam_numerare (
            Piscina* piscina,
    constans OrbisMundus* o,
    constans OrbisAqua*   a)
{
    NumeriAquae  r;
            s32  cellae = a->latus * a->latus;
            s32* influens = (s32*)piscina_allocare_ordinatum(piscina,
                (memoriae_index)cellae * magnitudo(s32), VIII);
            s32* librae = (s32*)piscina_allocare_ordinatum(piscina,
                (memoriae_index)(a->lacuum + I) * magnitudo(s32), VIII);
            s32* magnitudines = (s32*)piscina_allocare_ordinatum(
                piscina, (memoriae_index)(a->lacuum + I)
                * magnitudo(s32), VIII);
            s32 k;

    memset(&r, ZEPHYRUM, magnitudo(r));
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        influens[k] = ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k <= a->lacuum; k++)
    {
        librae[k]        = -I;
        magnitudines[k]  = ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        s32 g_x;
        s32 g_z;

        r.summa_areae   += (i32)a->area[k];
        r.summa_aquae   += (i32)a->aqua[k];
        r.summa_fluxus  += (i32)a->fluxus[k] * (i32)(k % CCLI + I);
        r.area_maxima   = a->area[k] > r.area_maxima ? a->area[k]
            : r.area_maxima;
        si (a->lacus[k] == ORBIS_MARE)
        {
            r.maris_mala += a->aqua[k] != ZEPHYRUM
                || a->fluxus[k] != ORBIS_FLUXUS_NULLUS
                || a->altitudo[k] >= ZEPHYRUM ? I : ZEPHYRUM;
        }
        alioquin
        {
            s32 p = a->aqua[k] - a->altitudo[k];

            r.sub_solo += p < ZEPHYRUM ? I : ZEPHYRUM;
            r.profundissima = p > r.profundissima ? p : r.profundissima;
        }
        si (a->lacus[k] > a->lacuum || a->lacus[k] < ORBIS_MARE)
        {
            r.lacus_mali++;
        }
        alioquin si (a->lacus[k] > ZEPHYRUM)
        {
            si (librae[a->lacus[k]] < ZEPHYRUM)
            {
                librae[a->lacus[k]] = a->aqua[k];
            }
            r.lacus_inaequi += librae[a->lacus[k]] != a->aqua[k]
                ? I : ZEPHYRUM;
            magnitudines[a->lacus[k]]++;
        }
        si (!orbis_fluxus_vicinus((s32)a->fluxus[k], &g_x, &g_z))
        {
            r.extra       += a->fluxus[k] != ORBIS_FLUXUS_NULLUS
                ? I : ZEPHYRUM;
            r.exitus_area += a->area[k];
            perge;
        }
        g_x += k % a->latus;
        g_z += k / a->latus;
        si (   g_x < ZEPHYRUM || g_z < ZEPHYRUM || g_x >= a->latus
            || g_z >= a->latus)
        {
            r.extra++;
            perge;
        }
        r.sursum += a->aqua[g_z * a->latus + g_x] > a->aqua[k]
            ? I : ZEPHYRUM;
        influens[g_z * a->latus + g_x] += a->area[k];
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        r.areae_mala += a->area[k] != influens[k] + I ? I : ZEPHYRUM;
    }
    per (k = I; k <= a->lacuum; k++)
    {
        r.lacus_parvi += magnitudines[k] < o->formula.lacus_cellae
            ? I : ZEPHYRUM;
    }
    redde r;
}

interior vacuum
_sectio_aqua (
    CredoContextus* c)
{
    OrbisMundus  o = orbis_mundus(VII);
    OrbisMundus  p = orbis_mundus(VII);
      OrbisAqua* a = orbis_aquam_computare(c->piscina, &o, -DLX, -DLX,
                     CCCXX);
      OrbisAqua* b = orbis_aquam_computare(c->piscina, &o, -DLX, -DLX,
                     CCCXX);
      OrbisAqua* d;
    NumeriAquae  r;
    NumeriAquae  s;
            s32  cellae = CCCXX * CCCXX;
            s32  g_x;
            s32  g_z;
            s32  k;
            s32  alia = ZEPHYRUM;

    CREDO_GRADUS("aqua bis computata eadem est");
    CREDO_NECESSE(a != NIHIL);
    CREDO_NECESSE(b != NIHIL);
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        alia += a->aqua[k] != b->aqua[k] || a->area[k] != b->area[k]
            || a->fluxus[k] != b->fluxus[k]
            || a->lacus[k] != b->lacus[k]
            || a->altitudo[k] != b->altitudo[k] ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32(alia, ZEPHYRUM);
    CREDO_AEQUALIS_S32(a->lacuum, b->lacuum);
    CREDO_AEQUALIS_S32(a->x0, -DLX);
    CREDO_AEQUALIS_S32(a->latus, CCCXX);

    r = _aquam_numerare(c->piscina, &o, a);
    CREDO_GRADUS("aqua numquam sursum fluit nec infra solum iacet;"
        " fluxus in fenestra manet");
    CREDO_AEQUALIS_S32(r.sursum, ZEPHYRUM);
    CREDO_AEQUALIS_S32(r.sub_solo, ZEPHYRUM);
    CREDO_AEQUALIS_S32(r.extra, ZEPHYRUM);
    CREDO_GRADUS("mare: libra 0, exitus, sub 0");
    CREDO_AEQUALIS_S32(r.maris_mala, ZEPHYRUM);
    CREDO_GRADUS("omnis cella ad exitum pervenit: areae exituum"
        " fenestram totam numerant");
    CREDO_AEQUALIS_S32(r.exitus_area, cellae);
    CREDO_AEQUALIS_S32(r.areae_mala, ZEPHYRUM);
    CREDO_GRADUS("flumina adsunt; aqua stans numquam profundior quam"
        " formula sinit");
    CREDO_MAIOR_AUT_AEQUALIS_S32(r.area_maxima,
        o.formula.fluminis_limen);
    CREDO_MINOR_AUT_AEQUALIS_S32(r.profundissima,
        o.formula.lacus_summum * FIXUS_UNUM);
    CREDO_GRADUS("lacus: numeri recti, libra una cuique, nullus"
        " parvus");
    CREDO_MAIOR_AUT_AEQUALIS_S32(a->lacuum, I);
    CREDO_AEQUALIS_S32(r.lacus_mali, ZEPHYRUM);
    CREDO_AEQUALIS_S32(r.lacus_inaequi, ZEPHYRUM);
    CREDO_AEQUALIS_S32(r.lacus_parvi, ZEPHYRUM);

    CREDO_GRADUS("numeri aurei: machinae omnes eandem aquam habent");
    CREDO_AEQUALIS_S32(a->lacuum, AUREUS_LACUUM);
    CREDO_AEQUALIS_S32(r.area_maxima, AUREUS_AREA);
    CREDO_AEQUALIS_I32(r.summa_areae, AUREUS_SUMMA_AREAE);
    CREDO_AEQUALIS_I32(r.summa_aquae, AUREUS_SUMMA_AQUAE);
    CREDO_AEQUALIS_I32(r.summa_fluxus, AUREUS_SUMMA_FLUXUS);

    CREDO_GRADUS("formula regit: lacus profundiores permissi aquam"
        " profundiorem dant; limen lacus altum lacus tollit");
    p.formula.lacus_summum = XL;
    d = orbis_aquam_computare(c->piscina, &p, -DLX, -DLX, CCCXX);
    CREDO_NECESSE(d != NIHIL);
    s = _aquam_numerare(c->piscina, &p, d);
    CREDO_MAIOR_S32(s.profundissima, r.profundissima);
    CREDO_AEQUALIS_S32(s.sursum, ZEPHYRUM);
    p.formula.lacus_profundum = M;
    d = orbis_aquam_computare(c->piscina, &p, -DLX, -DLX, CCCXX);
    CREDO_NECESSE(d != NIHIL);
    CREDO_AEQUALIS_S32(d->lacuum, ZEPHYRUM);

    CREDO_GRADUS("gressus fluxus: octo vicini diversi; exitus nullus");
    alia = ZEPHYRUM;
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        s32 h_x;
        s32 h_z;

        CREDO_VERUM(orbis_fluxus_vicinus(k, &g_x, &g_z));
        alia += g_x < -I || g_x > I || g_z < -I || g_z > I
            || (g_x == ZEPHYRUM && g_z == ZEPHYRUM) ? I : ZEPHYRUM;
        /* contrarius: (k + IV) % VIII */
        CREDO_VERUM(orbis_fluxus_vicinus((k + IV) % VIII, &h_x, &h_z));
        alia += h_x != -g_x || h_z != -g_z ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32(alia, ZEPHYRUM);
    CREDO_FALSUM(orbis_fluxus_vicinus(ORBIS_FLUXUS_NULLUS, &g_x, &g_z));
    CREDO_FALSUM(orbis_fluxus_vicinus(-I, &g_x, &g_z));
    CREDO_FALSUM(orbis_fluxus_vicinus(ZEPHYRUM, NIHIL, &g_z));

    CREDO_GRADUS("argumenta mala: aqua nulla");
    CREDO_NIHIL(orbis_aquam_computare(NIHIL, &o, ZEPHYRUM, ZEPHYRUM,
        XVI));
    CREDO_NIHIL(orbis_aquam_computare(c->piscina, NIHIL, ZEPHYRUM,
        ZEPHYRUM, XVI));
    CREDO_NIHIL(orbis_aquam_computare(c->piscina, &o, ZEPHYRUM,
        ZEPHYRUM, II));
}

/* corpus aquae: lacus numeratus, mare, aut stagnum parvum */
interior b32
_corpus_aquae (
    constans OrbisAqua* a,
                   s32  k)
{
    redde a->lacus[k] != ZEPHYRUM
        || a->aqua[k] - a->altitudo[k] > ORBIS_STAGNI_ALTITUDO;
}

/* aqua proxima intra 'spatium' cellas (Chebyshev): distantia et
 * libra altissima in ea distantia; -I si nulla */
interior s32
_aqua_proxima (
    constans OrbisAqua* a,
                   s32  q,
                   s32  spatium,
                   s32* libra)
{
    s32 c_x     = q % a->latus;
    s32 c_z     = q / a->latus;
    s32 optima  = -I;
    s32 j;
    s32 k;

    per (j = -spatium; j <= spatium; j++)
    {
        per (k = -spatium; k <= spatium; k++)
        {
            s32 v_x  = c_x + k;
            s32 v_z  = c_z + j;
            s32 d_z  = j < ZEPHYRUM ? -j : j;
            s32 d_x  = k < ZEPHYRUM ? -k : k;
            s32 d    = d_z > d_x ? d_z : d_x;
            s32 v;

            si (   v_x < ZEPHYRUM || v_z < ZEPHYRUM || v_x >= a->latus
                || v_z >= a->latus)
            {
                perge;
            }
            v = v_z * a->latus + v_x;
            si (!_corpus_aquae(a, v))
            {
                perge;
            }
            si (optima < ZEPHYRUM || d < optima)
            {
                optima = d;
                *libra = a->aqua[v];
            }
            alioquin si (d == optima && a->aqua[v] > *libra)
            {
                *libra = a->aqua[v];
            }
        }
    }
    redde optima;
}

/* estne cellae k vicina (VIII) cum aqua plana 'libra'? */
interior b32
_vicina_cum_aqua (
    constans OrbisLibra* l,
                    s32  k,
                    s32  libra)
{
    s32 c_x = k % l->latus;
    s32 c_z = k / l->latus;
    s32 j;
    s32 q;

    per (j = -I; j <= I; j++)
    {
        per (q = -I; q <= I; q++)
        {
            s32 v_x = c_x + q;
            s32 v_z = c_z + j;

            si (   v_x < ZEPHYRUM || v_z < ZEPHYRUM || v_x >= l->latus
                || v_z >= l->latus || (j == ZEPHYRUM && q == ZEPHYRUM))
            {
                perge;
            }
            si (l->aqua[v_z * l->latus + v_x] == libra)
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

/* solum in finibus cellae siccae k aquam librae  tenet: ad
 * nullam vicinam aqua inferiore solum medium plus quam
 * ORBIS_AQUAE_INFRA sub ea iacet */
interior b32
_terra_tenet (
    constans OrbisAqua* a,
                   s32  k,
                   s32  fons)
{
    s32 x;
    s32 z;

    per (z = k / a->latus - I; z <= k / a->latus + I; z++)
    {
        per (x = k % a->latus - I; x <= k % a->latus + I; x++)
        {
            s32 q = z * a->latus + x;

            si (   x >= ZEPHYRUM && z >= ZEPHYRUM && x < a->latus
                && z < a->latus && q != k && a->aqua[q] < fons
                && (a->altitudo[k] + a->altitudo[q]) / II
                    < fons - ORBIS_AQUAE_INFRA)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

interior vacuum
_sectio_libra (
    CredoContextus* c)
{
    OrbisMundus  o = orbis_mundus(VII);
      OrbisAqua* a = orbis_aquam_computare(c->piscina, &o, -DLX, -DLX,
                     CCCXX);
     OrbisSolum* s;
     OrbisLibra* l;
     OrbisLibra* sine;
            s32  cellae         = CCCXX * CCCXX;
            s32  mala_lenis     = ZEPHYRUM;
            s32  mala_fundi     = ZEPHYRUM;
            s32  mala_corporis  = ZEPHYRUM;
            s32  mala_orae      = ZEPHYRUM;
            s32  mala_paludis   = ZEPHYRUM;
            s32  mala_stagni    = ZEPHYRUM;
            s32  mala_sine      = ZEPHYRUM;
            s32  mala_puncti    = ZEPHYRUM;
            s32  corpora        = ZEPHYRUM;
            s32  stagna         = ZEPHYRUM;
            s32  orae           = ZEPHYRUM;
            s32  siccae_orae    = ZEPHYRUM;
            s32  paludes_udae   = ZEPHYRUM;
            s32  cadentes       = ZEPHYRUM;
            s32  k;

    CREDO_NECESSE(a != NIHIL);
    s = orbis_solum_computare(c->piscina, &o, a);
    CREDO_NECESSE(s != NIHIL);
    l     = orbis_libram_computare(c->piscina, a, s);
    sine  = orbis_libram_computare(c->piscina, a, NIHIL);
    CREDO_NECESSE(l != NIHIL);
    CREDO_NECESSE(sine != NIHIL);
    CREDO_AEQUALIS_S32(l->x0, a->x0);
    CREDO_AEQUALIS_S32(l->latus, a->latus);

    CREDO_GRADUS("libra lenis: in aqua et iuxta eam libra aquae; inde"
        " cadit; longe solum minus siccum. Aqua plana: corpus libram"
        " suam habet; ora eius eandem si solum prope libram; palus"
        " contigua eandem; alibi NULLA");
    per (k = ZEPHYRUM; k < cellae; k += III)
    {
        s32 fons   = ZEPHYRUM;
        s32 d      = _aqua_proxima(a, k, ORBIS_LIBRAE_SPATIUM, &fons);
        s32 sicca  = a->altitudo[k] - ORBIS_LIBRAE_SICCUM;
        b32 palus  = s->plaga[k] == (i8)ORBIS_PLAGA_PALUS;
        s32 lenis;
        s32 plana;

        mala_fundi  += l->libra[k] < sicca ? I : ZEPHYRUM;
        mala_sine   += sine->libra[k] != l->libra[k] ? I : ZEPHYRUM;
        si (_corpus_aquae(a, k))
        {
            b32 parvum = a->lacus[k] == ZEPHYRUM;

            corpora++;
            stagna         += parvum ? I : ZEPHYRUM;
            mala_lenis     += l->libra[k] != a->aqua[k] ? I : ZEPHYRUM;
            mala_corporis  += l->aqua[k] != a->aqua[k] ? I : ZEPHYRUM;
            mala_stagni   += (l->stagnum[k] != ZEPHYRUM) != parvum
                ? I : ZEPHYRUM;
            mala_sine     += sine->aqua[k] != l->aqua[k]
                ? I : ZEPHYRUM;
            perge;
        }
        si (d < ZEPHYRUM)
        {
            lenis = sicca;
        }
        alioquin si (d <= I)
        {
            lenis = fons;
        }
        alioquin
        {
            lenis = fons - (d - I) * ORBIS_LIBRAE_CASUS;
            lenis = lenis > sicca ? lenis : sicca;
            cadentes++;
        }
        mala_lenis += l->libra[k] != lenis ? I : ZEPHYRUM;

        plana = ORBIS_AQUA_NULLA;
        si (   d              >= I && d <= ORBIS_AQUAE_ORA
            && a->altitudo[k] >= fons - ORBIS_AQUAE_INFRA
            && _terra_tenet(a, k, fons))
        {
            plana = fons;
            orae++;
        }
        alioquin si (d >= I && d <= ORBIS_AQUAE_ORA)
        {
            siccae_orae++;
        }
        mala_sine += sine->aqua[k] != plana ? I : ZEPHYRUM;
        si (plana != ORBIS_AQUA_NULLA)
        {
            mala_orae    += l->aqua[k] != plana ? I : ZEPHYRUM;
            mala_stagni  += l->stagnum[k] != ZEPHYRUM ? I : ZEPHYRUM;
        }
        alioquin si (l->aqua[k] != ORBIS_AQUA_NULLA)
        {
            /* sola palus contigua aquam extra oram habet */
            paludes_udae++;
            mala_paludis += !palus ? I : ZEPHYRUM;
            mala_paludis += !_terra_tenet(a, k, l->aqua[k])
                ? I : ZEPHYRUM;
            mala_paludis += a->altitudo[k] < l->aqua[k]
                - ORBIS_AQUAE_INFRA ? I : ZEPHYRUM;
            mala_paludis += a->altitudo[k] > l->aqua[k]
                + ORBIS_PALUDIS_SUPRA ? I : ZEPHYRUM;
            mala_paludis += !_vicina_cum_aqua(l, k, l->aqua[k])
                ? I : ZEPHYRUM;
            mala_stagni += l->stagnum[k] == ZEPHYRUM ? I : ZEPHYRUM;
        }
        alioquin
        {
            mala_stagni += l->stagnum[k] != ZEPHYRUM ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32(mala_lenis, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_fundi, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_corporis, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_orae, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_paludis, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_stagni, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_sine, ZEPHYRUM);
    CREDO_MAIOR_S32(corpora, C);
    CREDO_MAIOR_S32(stagna, ZEPHYRUM);
    CREDO_MAIOR_S32(orae, C);
    CREDO_MAIOR_S32(siccae_orae, ZEPHYRUM);
    CREDO_MAIOR_S32(paludes_udae, ZEPHYRUM);
    CREDO_MAIOR_S32(cadentes, C);

    CREDO_GRADUS("in puncto: libra lenis inter centra miscetur; aqua"
        " plana cellae suae est, numquam mixta");
    per (k = ZEPHYRUM; k < cellae - I; k += XLI)
    {
        s32 c_x  = k % CCCXX;
        s32 c_z  = k / CCCXX;
        f32 x    = ((f32)(l->x0 + c_x) + 0.5f) * (f32)ORBIS_CELLA;
        f32 z    = ((f32)(l->z0 + c_z) + 0.5f) * (f32)ORBIS_CELLA;
        f32 hic  = (f32)l->libra[k] / (f32)FIXUS_UNUM;
        f32 uda  = (f32)l->aqua[k] / (f32)FIXUS_UNUM;
        f32 d    = orbis_librae_in(l, x, z) - hic;

        mala_puncti += d > 0.01f || d < -0.01f ? I : ZEPHYRUM;
        mala_puncti += orbis_aquae_planae_in(l, x, z) != uda
            ? I : ZEPHYRUM;
        mala_puncti += orbis_aquae_planae_in(l, x + 7.5f, z - 7.5f)
            != uda ? I : ZEPHYRUM;
        si (c_x + I < CCCXX)
        {
            f32 media = (hic + (f32)l->libra[k + I] / (f32)FIXUS_UNUM)
                * 0.5f;

            d = orbis_librae_in(l, x + 0.5f * (f32)ORBIS_CELLA, z)
                - media;
            mala_puncti += d > 0.01f || d < -0.01f ? I : ZEPHYRUM;
            mala_puncti += orbis_aquae_planae_in(l, x + 8.5f, z)
                != (f32)l->aqua[k + I] / (f32)FIXUS_UNUM
                ? I : ZEPHYRUM;
        }
        si (c_x == ZEPHYRUM)
        {
            d            = orbis_librae_in(l, x - 40.0f, z) - hic;
            mala_puncti  += d > 0.01f || d < -0.01f ? I : ZEPHYRUM;
            mala_puncti += orbis_aquae_planae_in(l, x - 40.0f, z)
                != uda ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32(mala_puncti, ZEPHYRUM);
    CREDO_GRADUS("argumenta NIHIL");
    CREDO_NIHIL(orbis_libram_computare(NIHIL, a, s));
    CREDO_NIHIL(orbis_libram_computare(c->piscina, NIHIL, s));
    CREDO_VERUM(orbis_librae_in(NIHIL, 3.0f, 4.0f) == 0.0f);
    CREDO_VERUM(orbis_aquae_planae_in(NIHIL, 3.0f, 4.0f) == 0.0f);
}

/* AQUA PENDENS: cella cum aqua plana supra vicinam siccam */
nomen structura {
    s32 udae;            /* cellae terrae cum aqua */
    s32 corporum;        /* pendentes in corpore */
    s32 orae;            /* pendentes in ora aut palude */
    s32 rectae;          /* pendentes per latus commune (non angulum) */
    s32 fines;           /* solum in fine communi sub aqua */
    s32 maxima;          /* unitates */
} NumeriPendentes;

interior NumeriPendentes
_pendentes_numerare (
     constans OrbisAqua* a,
    constans OrbisLibra* l,
                    s32  limen)
{
    NumeriPendentes n;
                s32 k;

    n.udae      = ZEPHYRUM;
    n.corporum  = ZEPHYRUM;
    n.orae      = ZEPHYRUM;
    n.rectae    = ZEPHYRUM;
    n.fines     = ZEPHYRUM;
    n.maxima    = ZEPHYRUM;
    per (k = ZEPHYRUM; k < l->latus * l->latus; k++)
    {
        s32 c_x     = k % l->latus;
        s32 c_z     = k / l->latus;
        s32 peior   = ZEPHYRUM;
        s32 rectus  = ZEPHYRUM;
        s32 finis   = ZEPHYRUM;
        s32 v;

        si (   l->aqua[k]  == ORBIS_AQUA_NULLA
            || a->lacus[k] == ORBIS_MARE)
        {
            perge;
        }
        n.udae++;
        per (v = ZEPHYRUM; v < IX; v++)
        {
            s32 v_x  = c_x + v % III - I;
            s32 v_z  = c_z + v / III - I;
            s32 q    = v_z * l->latus + v_x;
            s32 casura;

            si (   v_x < ZEPHYRUM || v_z < ZEPHYRUM || v_x >= l->latus
                || v_z >= l->latus || l->aqua[q] != ORBIS_AQUA_NULLA)
            {
                perge;
            }
            casura  = l->aqua[k] - a->altitudo[q];
            peior   = casura > peior ? casura : peior;
            casura  = l->aqua[k] - (a->altitudo[k] + a->altitudo[q])
                / II;
            finis   = casura > finis ? casura : finis;
            casura  = l->aqua[k] - a->altitudo[q];
            si (v % II == I && casura > rectus)
            {
                rectus = casura;
            }
        }
        si (peior > limen)
        {
            si (_corpus_aquae(a, k))
            {
                n.corporum++;
            }
            alioquin
            {
                n.orae++;
            }
        }
        n.fines   += finis > limen ? I : ZEPHYRUM;
        n.rectae  += rectus > limen ? I : ZEPHYRUM;
        n.maxima = peior / FIXUS_UNUM > n.maxima ? peior / FIXUS_UNUM
            : n.maxima;
    }
    redde n;
}

interior vacuum
_sectio_pendens (
    CredoContextus* c)
{
        OrbisMundus  o = orbis_mundus(VII);
          OrbisAqua* a;
         OrbisSolum* s;
         OrbisLibra* l;
    NumeriPendentes  n;
                s32  k;

    o.formula.insulae_latus = CCLVI;
    a = orbis_aquam_computare(c->piscina, &o, -CXXVIII, -CXXVIII,
        CCLVI);
    s = orbis_solum_computare(c->piscina, &o, a);
    l = orbis_libram_computare(c->piscina, a, s);
    CREDO_NECESSE(a != NIHIL && s != NIHIL && l != NIHIL);
    per (k = ZEPHYRUM; k < III; k++)
    {
        hic_manens constans s32 LIMINA[III] = { 4, 1, 0 };

        n = _pendentes_numerare(a, l, LIMINA[k] * FIXUS_UNUM
            + FIXUS_UNUM / II);
        imprimere("    supra %d.5: udae %d, corporum %d, orae %d,"
            " per latus %d, in fine %d, maxima %d\n",
            (integer)LIMINA[k],
            (integer)n.udae, (integer)n.corporum, (integer)n.orae,
            (integer)n.rectae, (integer)n.fines,
            (integer)n.maxima);
        /* ante regulam: 966 in corporibus, 708 in oris */
        CREDO_AEQUALIS_S32(n.corporum, ZEPHYRUM);
        si (k < II)
        {
            CREDO_AEQUALIS_S32(n.fines, ZEPHYRUM);
        }
        CREDO_MINOR_S32(n.maxima, IV);
    }
    CREDO_MAIOR_S32(n.udae, M);
}

interior vacuum
_sectio_insula (
    CredoContextus* c)
{
    OrbisMundus  o      = orbis_mundus(VII);
    OrbisMundus  parva  = orbis_mundus(VII);
      OrbisAqua* a;
            s32  latus       = CCCXX;
            s32  terrae      = ZEPHYRUM;
            s32  orae_terra  = ZEPHYRUM;
            s32  ardua       = ZEPHYRUM;
            s32  paria       = ZEPHYRUM;
            s32  mala        = ZEPHYRUM;
            s32  j;
            s32  k;

    CREDO_GRADUS("insula: extra latus suum mare est, intus terra");
    CREDO_AEQUALIS_S32(orbis_terra(&o, o.formula.insulae_latus,
        ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_S32(orbis_terra(&o, ZEPHYRUM,
        -o.formula.insulae_latus), ZEPHYRUM);
    CREDO_MAIOR_S32(orbis_terra(&o, ZEPHYRUM, ZEPHYRUM),
        o.formula.maris_limen);
    parva.formula.insulae_latus = CCLVI;
    a = orbis_aquam_computare(c->piscina, &parva, -CLX, -CLX, latus);
    CREDO_NECESSE(a != NIHIL);
    per (j = ZEPHYRUM; j < latus; j++)
    {
        per (k = ZEPHYRUM; k < latus; k++)
        {
            s32 q = j * latus + k;
            b32 ora = j == ZEPHYRUM || k == ZEPHYRUM || j == latus - I
                || k == latus - I;

            terrae     += a->lacus[q] != ORBIS_MARE ? I : ZEPHYRUM;
            orae_terra += ora && a->lacus[q] != ORBIS_MARE
                ? I : ZEPHYRUM;
            si (   k + I < latus && a->lacus[q] != ORBIS_MARE
                && a->lacus[q + I] != ORBIS_MARE)
            {
                s32 d = a->altitudo[q] - a->altitudo[q + I];

                d = d < ZEPHYRUM ? -d : d;
                paria++;
                ardua += d > parva.formula.vallis_clivus * FIXUS_UNUM
                    * III / II ? I : ZEPHYRUM;
            }
        }
    }
    CREDO_GRADUS("omnis exitus insulae mare est: nulla terra in ora"
        " fenestrae");
    CREDO_AEQUALIS_S32(orae_terra, ZEPHYRUM);
    CREDO_MAIOR_S32(terrae, M);
    CREDO_GRADUS("valles: latera ardua rarissima");
    CREDO_MAIOR_S32(paria, M);
    CREDO_MINOR_AUT_AEQUALIS_S32(ardua, paria / XXV);

    CREDO_GRADUS("specimen lene: in centris cellarum solum ipsum; inter"
        " ea inter vicina; extra fenestram cella proxima");
    per (j = V; j < latus - V; j += XVII)
    {
        per (k = V; k < latus - V; k += XIII)
        {
            f32 x = ((f32)(a->x0 + k) + 0.5f) * (f32)ORBIS_CELLA;
            f32 z = ((f32)(a->z0 + j) + 0.5f) * (f32)ORBIS_CELLA;
            f32 h = (f32)a->altitudo[j * latus + k] / (f32)FIXUS_UNUM;
            f32 s = orbis_aquae_solum_in(a, x, z);
            f32 m = orbis_aquae_solum_in(a, x + 8.0f, z);
            f32 dexter = (f32)a->altitudo[j * latus + k + I]
                / (f32)FIXUS_UNUM;
            f32 infra = (h < dexter ? h : dexter) - 6.0f;
            f32 supra = (h > dexter ? h : dexter) + 6.0f;

            mala += s < h - 0.01f || s > h + 0.01f ? I : ZEPHYRUM;
            mala += m < infra || m > supra ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32(mala, ZEPHYRUM);
    CREDO_VERUM(orbis_aquae_solum_in(a, -1.0e6f, -1.0e6f)
        == orbis_aquae_solum_in(a, -2.0e6f, -2.0e6f));
    CREDO_VERUM(orbis_aquae_solum_in(NIHIL, 0.0f, 0.0f) == 0.0f);
}

/* numeri soli fenestrae */
nomen structura {
    s32 numeri[ORBIS_PLAGAE_NUMERUS];
    s32 extra;          /* campus extra fines suos aut plaga ignota */
    s32 aquae_mala;     /* mare / lacus non congruunt cum aqua */
    s32 frigoris_mala;  /* nix calida; arbores supra limitem */
    s32 litoris_mala;   /* litus longe a mari aut altum */
    s32 paludis_mala;   /* palus sicca */
    s32 distantiae_mala;/* distantia a mari non crescit gradatim */
    i32 summa_plagae;
    i32 summa_umoris;
    i32 summa_caloris;
} NumeriSoli;

interior NumeriSoli
_solum_numerare (
    constans OrbisMundus* o,
    constans OrbisAqua*   a,
    constans OrbisSolum*  s)
{
    constans OrbisFormula* f = &o->formula;
               NumeriSoli  r;
                      s32  cellae = s->latus * s->latus;
                      s32  k;

    memset(&r, ZEPHYRUM, magnitudo(r));
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        s32 p = (s32)s->plaga[k];
        b32 arborea = p == ORBIS_PLAGA_SILVA || p == ORBIS_PLAGA_PRATUM
            || p == ORBIS_PLAGA_PALUS || p == ORBIS_PLAGA_LITUS
            || p == ORBIS_PLAGA_SILVA_ALTA;

        si (   p >= ORBIS_PLAGAE_NUMERUS || s->calor[k] < ZEPHYRUM
            || s->calor[k] > FIXUS_UNUM || s->umor[k] < ZEPHYRUM
            || s->umor[k] > FIXUS_UNUM || s->expositio[k] < -FIXUS_UNUM
            || s->expositio[k] > FIXUS_UNUM || s->clivus[k] < ZEPHYRUM)
        {
            r.extra++;
            perge;
        }
        r.numeri[p]++;
        r.summa_plagae   += (i32)p * (i32)(k % CCLI + I);
        r.summa_umoris   += (i32)s->umor[k];
        r.summa_caloris  += (i32)s->calor[k];
        r.aquae_mala += (p == ORBIS_PLAGA_MARE)
            != (a->lacus[k] == ORBIS_MARE)
            || (p == ORBIS_PLAGA_LACUS) != (a->lacus[k] > ZEPHYRUM)
            || ((s32)s->litus[k] == ZEPHYRUM)
            != (a->lacus[k] == ORBIS_MARE) ? I : ZEPHYRUM;
        r.frigoris_mala += (p == ORBIS_PLAGA_NIX
            && s->calor[k] >= f->nivis_limen)
            || (arborea && s->calor[k] < f->arborum_limen)
            ? I : ZEPHYRUM;
        r.litoris_mala += p == ORBIS_PLAGA_LITUS
            && ((s32)s->litus[k] > f->litoris_latitudo
            || a->altitudo[k] > f->litoris_altitudo * FIXUS_UNUM)
            ? I : ZEPHYRUM;
        r.paludis_mala += p == ORBIS_PLAGA_PALUS
            && s->umor[k] < f->paludis_umor ? I : ZEPHYRUM;
        si (   k % s->latus + I < s->latus
            && (s32)s->litus[k]     != ORBIS_LONGE
            && (s32)s->litus[k + I] != ORBIS_LONGE)
        {
            s32 d = (s32)s->litus[k] - (s32)s->litus[k + I];

            r.distantiae_mala += d < -I || d > I ? I : ZEPHYRUM;
        }
    }
    redde r;
}

interior vacuum
_sectio_solum (
    CredoContextus* c)
{
    OrbisMundus  o = orbis_mundus(VII);
    OrbisMundus  p = orbis_mundus(VII);
      OrbisAqua* a = orbis_aquam_computare(c->piscina, &o, -DLX, -DLX,
                     CCCXX);
     OrbisSolum* s;
     OrbisSolum* t;
     NumeriSoli  r;
     NumeriSoli  q;
            s32  cellae  = CCCXX * CCCXX;
            s32  alia    = ZEPHYRUM;
            s32  k;

    CREDO_NECESSE(a != NIHIL);
    s = orbis_solum_computare(c->piscina, &o, a);
    t = orbis_solum_computare(c->piscina, &o, a);
    CREDO_GRADUS("solum bis computatum idem est");
    CREDO_NECESSE(s != NIHIL);
    CREDO_NECESSE(t != NIHIL);
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        alia += s->plaga[k] != t->plaga[k] || s->umor[k] != t->umor[k]
            || s->calor[k] != t->calor[k]
            || s->expositio[k] != t->expositio[k] ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32(alia, ZEPHYRUM);
    CREDO_AEQUALIS_S32(s->x0, a->x0);
    CREDO_AEQUALIS_S32(s->latus, a->latus);

    r = _solum_numerare(&o, a, s);
    CREDO_GRADUS("campi intra fines; mare et lacus cum aqua congruunt");
    CREDO_AEQUALIS_S32(r.extra, ZEPHYRUM);
    CREDO_AEQUALIS_S32(r.aquae_mala, ZEPHYRUM);
    CREDO_GRADUS("plagae leges suas servant: nix frigida, nullae"
        " arbores supra limitem, litus iuxta mare et humile, palus"
        " uda");
    CREDO_AEQUALIS_S32(r.frigoris_mala, ZEPHYRUM);
    CREDO_AEQUALIS_S32(r.litoris_mala, ZEPHYRUM);
    CREDO_AEQUALIS_S32(r.paludis_mala, ZEPHYRUM);
    CREDO_AEQUALIS_S32(r.distantiae_mala, ZEPHYRUM);
    CREDO_GRADUS("mundus varius: mare, silva, alpina et nix adsunt");
    CREDO_MAIOR_S32(r.numeri[ORBIS_PLAGA_MARE], ZEPHYRUM);
    CREDO_MAIOR_S32(r.numeri[ORBIS_PLAGA_SILVA], cellae / X);
    CREDO_MAIOR_S32(r.numeri[ORBIS_PLAGA_ALPINA], ZEPHYRUM);
    CREDO_MAIOR_S32(r.numeri[ORBIS_PLAGA_NIX], ZEPHYRUM);
    CREDO_MAIOR_S32(r.numeri[ORBIS_PLAGA_PRATUM], ZEPHYRUM);
    CREDO_MAIOR_S32(r.numeri[ORBIS_PLAGA_PALUS], ZEPHYRUM);

    CREDO_GRADUS("numeri aurei: machinae omnes idem solum habent");
    CREDO_AEQUALIS_I32(r.summa_plagae, AUREUS_SUMMA_PLAGAE);
    CREDO_AEQUALIS_I32(r.summa_umoris, AUREUS_SUMMA_UMORIS);
    CREDO_AEQUALIS_I32(r.summa_caloris, AUREUS_SUMMA_CALORIS);

    CREDO_GRADUS("formula regit: mundus calidus sine nive et alpina;"
        " altitudo frigidior plus nivis; limina prati et paludis");
    p.formula.caloris_medium = FIXUS_UNUM;
    p.formula.altitudinis_unitates = 100000;
    p.formula.latitudinis_cellae = 100000000;
    t = orbis_solum_computare(c->piscina, &p, a);
    CREDO_NECESSE(t != NIHIL);
    q = _solum_numerare(&p, a, t);
    CREDO_AEQUALIS_S32(q.numeri[ORBIS_PLAGA_NIX], ZEPHYRUM);
    CREDO_AEQUALIS_S32(q.numeri[ORBIS_PLAGA_ALPINA], ZEPHYRUM);
    p = orbis_mundus(VII);
    p.formula.altitudinis_unitates = CCC;
    t = orbis_solum_computare(c->piscina, &p, a);
    CREDO_NECESSE(t != NIHIL);
    q = _solum_numerare(&p, a, t);
    CREDO_MAIOR_S32(q.numeri[ORBIS_PLAGA_NIX],
        r.numeri[ORBIS_PLAGA_NIX]);
    p                       = orbis_mundus(VII);
    p.formula.prati_limen   = FIXUS_UNUM + I;
    p.formula.paludis_umor  = FIXUS_UNUM + I;
    t                       = orbis_solum_computare(c->piscina, &p, a);
    CREDO_NECESSE(t != NIHIL);
    q = _solum_numerare(&p, a, t);
    CREDO_AEQUALIS_S32(q.numeri[ORBIS_PLAGA_PRATUM], ZEPHYRUM);
    CREDO_AEQUALIS_S32(q.numeri[ORBIS_PLAGA_PALUS], ZEPHYRUM);
    CREDO_MAIOR_S32(q.numeri[ORBIS_PLAGA_SILVA],
        r.numeri[ORBIS_PLAGA_SILVA]);
    p = orbis_mundus(VII);
    p.formula.litoris_altitudo = I;
    t = orbis_solum_computare(c->piscina, &p, a);
    CREDO_NECESSE(t != NIHIL);
    q = _solum_numerare(&p, a, t);
    CREDO_MAIOR_S32(r.numeri[ORBIS_PLAGA_LITUS], ZEPHYRUM);
    CREDO_MINOR_S32(q.numeri[ORBIS_PLAGA_LITUS],
        r.numeri[ORBIS_PLAGA_LITUS]);
    p.formula.litoris_latitudo = ZEPHYRUM;
    t = orbis_solum_computare(c->piscina, &p, a);
    CREDO_NECESSE(t != NIHIL);
    q = _solum_numerare(&p, a, t);
    CREDO_AEQUALIS_S32(q.numeri[ORBIS_PLAGA_LITUS], ZEPHYRUM);

    CREDO_GRADUS("tituli plagarum");
    per (k = ZEPHYRUM; k < ORBIS_PLAGAE_NUMERUS; k++)
    {
        CREDO_VERUM(orbis_plagae_titulus(k) != NIHIL);
    }
    CREDO_AEQUALIS_S32(strcmp(orbis_plagae_titulus(ORBIS_PLAGA_SILVA),
        "silva"), ZEPHYRUM);
    CREDO_AEQUALIS_S32(strcmp(orbis_plagae_titulus(ORBIS_PLAGA_NIX),
        "nix"), ZEPHYRUM);
    CREDO_NIHIL(orbis_plagae_titulus(-I));
    CREDO_NIHIL(orbis_plagae_titulus(ORBIS_PLAGAE_NUMERUS));
    CREDO_GRADUS("pondera plagarum in puncto: in centro cellae plaga"
        " eius tota; inter duas cellas dimidia; summa I; extra"
        " fenestram cella proxima");
    {
        f32 w[ORBIS_PLAGAE_NUMERUS];
        s32 mala_centri  = ZEPHYRUM;
        s32 mala_summae  = ZEPHYRUM;
        s32 mala_medii   = ZEPHYRUM;
        s32 media        = ZEPHYRUM;
        s32 j;

        per (k = ZEPHYRUM; k < cellae - I; k += XXXVII)
        {
            s32 c_x    = k % CCCXX;
            s32 c_z    = k / CCCXX;
            f32 x      = ((f32)(s->x0 + c_x) + 0.5f) * (f32)ORBIS_CELLA;
            f32 z      = ((f32)(s->z0 + c_z) + 0.5f) * (f32)ORBIS_CELLA;
            f32 summa  = 0.0f;

            orbis_soli_pondera_in(s, x, z, w);
            mala_centri += w[s->plaga[k]] < 0.999f ? I : ZEPHYRUM;
            si (c_x + I < CCCXX && s->plaga[k] != s->plaga[k + I])
            {
                orbis_soli_pondera_in(s, x + 0.5f * (f32)ORBIS_CELLA,
                    z, w);
                media++;
                mala_medii += w[s->plaga[k]] < 0.499f
                    || w[s->plaga[k]] > 0.501f
                    || w[s->plaga[k + I]] < 0.499f
                    || w[s->plaga[k + I]] > 0.501f ? I : ZEPHYRUM;
            }
            orbis_soli_pondera_in(s, x + 3.7f, z - 5.1f, w);
            per (j = ZEPHYRUM; j < ORBIS_PLAGAE_NUMERUS; j++)
            {
                summa += w[j];
            }
            mala_summae += summa < 0.999f || summa > 1.001f
                ? I : ZEPHYRUM;
        }
        CREDO_AEQUALIS_S32(mala_centri, ZEPHYRUM);
        CREDO_AEQUALIS_S32(mala_medii, ZEPHYRUM);
        CREDO_AEQUALIS_S32(mala_summae, ZEPHYRUM);
        CREDO_MAIOR_S32(media, V);
        /* paulo extra oram occidentalem: cella orae ipsa valet, non
         * vicina eius */
        {
            s32 orae       = ZEPHYRUM;
            s32 mala_orae  = ZEPHYRUM;

            per (k = ZEPHYRUM; k < CCCXX; k++)
            {
                s32 q = k * CCCXX;

                si (s->plaga[q] == s->plaga[q + I])
                {
                    perge;
                }
                orae++;
                orbis_soli_pondera_in(s,
                    ((f32)(s->x0 - II) + 0.5f) * (f32)ORBIS_CELLA,
                    ((f32)(s->z0 + k) + 0.5f) * (f32)ORBIS_CELLA, w);
                mala_orae += w[s->plaga[q]] < 0.999f ? I : ZEPHYRUM;
            }
            CREDO_MAIOR_S32(orae, ZEPHYRUM);
            CREDO_AEQUALIS_S32(mala_orae, ZEPHYRUM);
        }
        orbis_soli_pondera_in(s, -1.0e6f, -1.0e6f, w);
        CREDO_VERUM(w[s->plaga[ZEPHYRUM]] > 0.999f);
        orbis_soli_pondera_in(NIHIL, 0.0f, 0.0f, w);
        per (j = ZEPHYRUM; j < ORBIS_PLAGAE_NUMERUS; j++)
        {
            CREDO_VERUM(w[j] == 0.0f);
        }
    }
    CREDO_GRADUS("argumenta NIHIL: solum nullum");
    CREDO_NIHIL(orbis_solum_computare(NIHIL, &o, a));
    CREDO_NIHIL(orbis_solum_computare(c->piscina, NIHIL, a));
    CREDO_NIHIL(orbis_solum_computare(c->piscina, &o, NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "puncta", _sectio_puncta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mare", _sectio_mare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tegula", _sectio_tegula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aqua", _sectio_aqua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "solum", _sectio_solum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pendens", _sectio_pendens, NIHIL, NIHIL, NIHIL, NIHIL },
    { "insula", _sectio_insula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "libra", _sectio_libra, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("orbis", SECTIONES);
}
