/* probatio_castella_terra.c - castellum in terra positum: forma humi in
 * regione (terrenum.h TerrenumForma), statuae picturae et gressus
 * (castella_terra.h), opera posita in tesseris (terrenum_tesserae.h).
 *
 * Regio vera (semen VII) adhibetur; castella anulus (semen III) et
 * specula (semen V), ut in ambulatore visa. */

#include "latina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "castella.h"
#include "castella_terra.h"
#include "muri_statua.h"
#include "gramen.h"
#include "mundus_solum.h"
#include "muri.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "stereometria.h"
#include "terrenum.h"
#include "terrenum_moles.h"
#include "terrenum_tesserae.h"
#include <math.h>
#include <string.h>

#define SITUS_X  40.0f
#define SITUS_Z  (-60.0f)

/* forma probationis: planum altum V */
interior f32
_tabula (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 5.0f;
}

/* distantia ad circulum radii II circa centrum formae */
interior f32
_circulus (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    redde (f32)sqrt((f64)(x * x + z * z)) - 2.0f;
}

interior CastellaTerra*
_ponere (
          Piscina* piscina,
    TerrenumRegio* regio,
              s32  genus,
              i32  semen,
              s32  aetas,
              s32  rudera)
{
    CastellaTerraPraecepta p = castella_terra_praecepta_ordinaria();

    p.praecepta.genus  = genus;
    p.praecepta.semen  = semen;
    p.aetas            = aetas;
    p.rudera           = rudera;
    redde castella_terra_ponere(piscina, &p, regio, SITUS_X, SITUS_Z);
}

/* VERUM si (x, z) in triangulo statuae iacet (in plano); *summum est
 * y maxima verticum triangulorum quae punctum tegunt */
interior b32
_tegitur (
    constans Statua* s,
                f32  x,
                f32  z,
                f32* summum)
{
    b32 ullum = FALSUM;
    i32 j;

    *summum = -1.0e9f;
    per (j = ZEPHYRUM; j + II < s->indicum; j += III)
    {
        constans f32* a = &s->positiones[
            (memoriae_index)s->indices[j] * III];
        constans f32* b = &s->positiones[
            (memoriae_index)s->indices[j + I] * III];
        constans f32* c = &s->positiones[
            (memoriae_index)s->indices[j + II] * III];
                 f32 d0 = (b[ZEPHYRUM] - a[ZEPHYRUM]) * (z - a[II])
                     - (b[II] - a[II]) * (x - a[ZEPHYRUM]);
                 f32 d1 = (c[ZEPHYRUM] - b[ZEPHYRUM]) * (z - b[II])
                     - (c[II] - b[II]) * (x - b[ZEPHYRUM]);
                 f32 d2 = (a[ZEPHYRUM] - c[ZEPHYRUM]) * (z - c[II])
                     - (a[II] - c[II]) * (x - c[ZEPHYRUM]);

        si (   (d0 > 0.0f && d1 > 0.0f && d2 > 0.0f)
            || (d0 < 0.0f && d1 < 0.0f && d2 < 0.0f))
        {
            f32 y = a[I] > b[I] ? a[I] : b[I];

            y        = c[I] > y ? c[I] : y;
            *summum  = y > *summum ? y : *summum;
            ullum    = VERUM;
        }
    }
    redde ullum;
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
    TerrenumRegio r     = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio nuda  = r;
              f32 h;
              s32 k;
              s32 mali = ZEPHYRUM;
              f32 prior;

    (vacuum)c;
    CREDO_GRADUS("sine forma: altitudo nuda ipsa, pondus 0");
    CREDO_VERUM(terrenum_altitudo(&r, 12.5f, -7.25f)
        == terrenum_altitudo_nuda(&r, 12.5f, -7.25f));
    CREDO_VERUM(terrenum_formae_pondus(&r, 0.0f, 0.0f) == 0.0f);
    CREDO_VERUM(terrenum_formae_spatium(&r, 0.0f, 0.0f) > 1.0e8f);

    r.formae[ZEPHYRUM].altitudo  = _tabula;
    r.formae[ZEPHYRUM].x         = SITUS_X;
    r.formae[ZEPHYRUM].z         = SITUS_Z;
    r.formae[ZEPHYRUM].radius    = 20.0f;
    r.formae[ZEPHYRUM].margo     = 10.0f;
    r.formae[ZEPHYRUM].basis     = 100.0f;

    CREDO_GRADUS("intra radium: basis + forma; pondus I");
    CREDO_F32_PROXIMUS(terrenum_altitudo(&r, SITUS_X, SITUS_Z),
        105.0f, 0.001f);
    CREDO_F32_PROXIMUS(terrenum_altitudo(&r, SITUS_X + 19.0f, SITUS_Z),
        105.0f, 0.001f);
    CREDO_VERUM(terrenum_formae_pondus(&r, SITUS_X, SITUS_Z + 19.5f)
        == 1.0f);

    CREDO_GRADUS("extra radium et marginem: nuda, pondus 0");
    CREDO_VERUM(terrenum_altitudo(&r, SITUS_X + 30.5f, SITUS_Z)
        == terrenum_altitudo_nuda(&nuda, SITUS_X + 30.5f, SITUS_Z));
    CREDO_VERUM(terrenum_formae_pondus(&r, SITUS_X + 30.5f, SITUS_Z)
        == 0.0f);
    CREDO_VERUM(terrenum_altitudo_nuda(&r, SITUS_X, SITUS_Z)
        == terrenum_altitudo_nuda(&nuda, SITUS_X, SITUS_Z));

    CREDO_GRADUS("in margine: inter utramque, pondus descendens");
    prior = 1.0f;
    per (k = I; k < X; k++)
    {
        f32 x          = SITUS_X + 20.0f + (f32)k;
        f32 p          = terrenum_formae_pondus(&r, x, SITUS_Z);
        f32 n          = terrenum_altitudo_nuda(&nuda, x, SITUS_Z);
        f32 expectata  = n + (105.0f - n) * p;

        h = terrenum_altitudo(&r, x, SITUS_Z);
        si (   !(p > 0.0f && p < 1.0f) || !(p < prior)
            || fabs((f64)(h - expectata)) > 0.01)
        {
            mali++;
        }
        prior = p;
    }
    CREDO_AEQUALIS_S32(mali, ZEPHYRUM);
    CREDO_VERUM(terrenum_formae_pondus(&r, SITUS_X + 25.0f, SITUS_Z)
        > 0.4f);
    CREDO_VERUM(terrenum_formae_pondus(&r, SITUS_X + 25.0f, SITUS_Z)
        < 0.6f);

    CREDO_GRADUS("spatium: vocatio in spatio formae, extra nihil");
    r.formae[ZEPHYRUM].spatium = _circulus;
    CREDO_F32_PROXIMUS(terrenum_formae_spatium(&r, SITUS_X + 5.0f,
        SITUS_Z), 3.0f, 0.001f);
    CREDO_VERUM(terrenum_formae_spatium(&r, SITUS_X, SITUS_Z) < 0.0f);
    CREDO_VERUM(terrenum_formae_spatium(&r, SITUS_X + 31.0f, SITUS_Z)
        > 1.0e8f);
}

/* res terrae in quadrato circa situm: omnes, et quot intra radium */
interior s32
_res_numerare (
    constans TerrenumRegio* r,
                       f32  radius,
                       s32* intra)
{
    s32 omnes = ZEPHYRUM;
    s32 cx;
    s32 c_z;
    s32 x0 = (s32)floor((f64)((SITUS_X - 40.0f) / TERRENUM_CELLA));
    s32 z0 = (s32)floor((f64)((SITUS_Z - 40.0f) / TERRENUM_CELLA));

    *intra = ZEPHYRUM;
    per (c_z = z0; c_z < z0 + XXXII; c_z++)
    {
        per (cx = x0; cx < x0 + XXXII; cx++)
        {
            TerrenumRes res;

            si (terrenum_res_cellae(r, cx, c_z, &res))
            {
                f32 d_x = res.x - SITUS_X;
                f32 d_z = res.z - SITUS_Z;

                omnes++;
                si (d_x * d_x + d_z * d_z < radius * radius)
                {
                    (*intra)++;
                }
            }
        }
    }
    redde omnes;
}

interior vacuum
_sectio_res (
    CredoContextus* c)
{
    TerrenumRegio r = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
              s32 intra;
              s32 omnes;
              s32 intra_nuda;

    (vacuum)c;
    /* forma plana in altitudine nuda centri: res nudae manent */
    r.formae[ZEPHYRUM].altitudo  = _tabula;
    r.formae[ZEPHYRUM].x         = SITUS_X;
    r.formae[ZEPHYRUM].z         = SITUS_Z;
    r.formae[ZEPHYRUM].radius    = 30.0f;
    r.formae[ZEPHYRUM].margo     = 10.0f;
    r.formae[ZEPHYRUM].basis     = terrenum_altitudo_nuda(&r, SITUS_X,
        SITUS_Z)
        - 5.0f;

    CREDO_GRADUS("sine spatio et area: res in forma nascuntur");
    omnes = _res_numerare(&r, 12.0f, &intra_nuda);
    CREDO_VERUM(omnes > XX);
    CREDO_VERUM(intra_nuda > II);

    CREDO_GRADUS("spatium_rerum: nihil propius operi");
    r.formae[ZEPHYRUM].spatium        = _circulus;
    r.formae[ZEPHYRUM].spatium_rerum  = 10.0f;
    (vacuum)_res_numerare(&r, 12.0f, &intra);
    CREDO_AEQUALIS_S32(intra, ZEPHYRUM);
    (vacuum)_res_numerare(&r, 25.0f, &intra);
    CREDO_VERUM(intra > ZEPHYRUM);

    CREDO_GRADUS("area_rerum: nihil intra aream");
    r.formae[ZEPHYRUM].spatium     = NIHIL;
    r.formae[ZEPHYRUM].area_rerum  = 12.0f;
    (vacuum)_res_numerare(&r, 12.0f, &intra);
    CREDO_AEQUALIS_S32(intra, ZEPHYRUM);
    r.formae[ZEPHYRUM].area_rerum  = 0.0f;
    (vacuum)_res_numerare(&r, 12.0f, &intra);
    CREDO_AEQUALIS_S32(intra, intra_nuda);

    CREDO_GRADUS("spatium_graminis: gramen in opere non crescit");
    r.formae[ZEPHYRUM].spatium           = _circulus;
    r.formae[ZEPHYRUM].spatium_rerum     = 0.0f;
    r.formae[ZEPHYRUM].spatium_graminis  = 0.5f;
    CREDO_VERUM(gramen_copia(&r, SITUS_X + 1.0f, SITUS_Z, 0.0f, 0.0f)
        == 0.0f);
    r.formae[ZEPHYRUM].spatium_graminis  = -5.0f;
    CREDO_VERUM(gramen_copia(&r, SITUS_X + 1.0f, SITUS_Z,
        terrenum_altitudo(&r, SITUS_X + 1.0f, SITUS_Z), 0.0f) > 0.0f);
}

interior vacuum
_sectio_ponere (
    CredoContextus* c)
{
     TerrenumRegio r = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
     TerrenumRegio nuda = r;
     TerrenumRegio iterum = r;
    CastellaTerra* t;
    CastellaTerra* u;
    CastellaTerraPraecepta p = castella_terra_praecepta_ordinaria();
              s32  k;
              s32  mali = ZEPHYRUM;

    CREDO_GRADUS("argumenta prava: NIHIL, regio non mutata");
    CREDO_VERUM(castella_terra_ponere(NIHIL, &p, &r, 0.0f, 0.0f)
        == NIHIL);
    CREDO_VERUM(castella_terra_ponere(c->piscina, NIHIL, &r, 0.0f, 0.0f)
        == NIHIL);
    CREDO_VERUM(castella_terra_ponere(c->piscina, &p, NIHIL, 0.0f, 0.0f)
        == NIHIL);
    p.aetas = MURI_AETATES + I;
    CREDO_VERUM(castella_terra_ponere(c->piscina, &p, &r, 0.0f, 0.0f)
        == NIHIL);
    p.aetas = -I;
    CREDO_VERUM(castella_terra_ponere(c->piscina, &p, &r, 0.0f, 0.0f)
        == NIHIL);
    p.aetas                     = X;
    p.colores.facies[ZEPHYRUM]  = -0.1;
    CREDO_VERUM(castella_terra_ponere(c->piscina, &p, &r, 0.0f, 0.0f)
        == NIHIL);
    p.colores.facies[ZEPHYRUM]  = 0.6;
    p.rudera                    = CI;
    CREDO_VERUM(castella_terra_ponere(c->piscina, &p, &r, 0.0f, 0.0f)
        == NIHIL);
    CREDO_VERUM(r.formae[ZEPHYRUM].altitudo == NIHIL);
    CREDO_VERUM(castella_terra_spatium(NIHIL, 0.0f, 0.0f) > 1.0e8f);

    CREDO_GRADUS("specula: opus unum, statuae ambae, forma posita");
    t = _ponere(c->piscina, &r, CASTELLA_SPECULA, V, X, LV);
    CREDO_NECESSE_NON_NIHIL(t);
    CREDO_AEQUALIS_S32(t->numerus, t->castellum->opera_numerus);
    CREDO_VERUM(t->numerus >= I);
    per (k = ZEPHYRUM; k < t->numerus; k++)
    {
        si (   !t->picturae[k] || !t->gressus[k]
            || t->picturae[k]->indicum < 300
            || t->gressus[k]->indicum < 30
            || t->gressus[k]->indicum >= t->picturae[k]->indicum)
        {
            mali++;
        }
    }
    CREDO_AEQUALIS_S32(mali, ZEPHYRUM);
    CREDO_VERUM(r.formae[ZEPHYRUM].altitudo != NIHIL
        && r.formae[ZEPHYRUM].spatium != NIHIL);
    CREDO_VERUM(r.formae[ZEPHYRUM].datum == t->castellum);
    CREDO_VERUM(r.formae[ZEPHYRUM].x == SITUS_X
        && r.formae[ZEPHYRUM].z == SITUS_Z);
    CREDO_VERUM(r.formae[ZEPHYRUM].basis == t->basis);
    CREDO_VERUM(t->extremum > 3.0f && t->extremum < 20.0f);
    CREDO_F32_PROXIMUS(r.formae[ZEPHYRUM].radius,
        t->extremum + CASTELLA_TERRA_ULTRA, 0.001f);
    CREDO_F32_PROXIMUS(r.formae[ZEPHYRUM].area_rerum, t->extremum,
        0.001f);
    CREDO_VERUM(r.formae[ZEPHYRUM].spatium_rerum
        == CASTELLA_TERRA_SPATIUM_RERUM);

    CREDO_GRADUS("basis: altitudo nuda centri, non infra aquam");
    {
        f32 h = terrenum_altitudo_nuda(&nuda, SITUS_X, SITUS_Z);

        CREDO_VERUM(t->basis >= nuda.aqua + CASTELLA_TERRA_SUPRA_AQUAM);
        CREDO_VERUM(t->basis == h
            || t->basis == nuda.aqua + CASTELLA_TERRA_SUPRA_AQUAM);
    }

    CREDO_GRADUS("situs in aqua: basis supra aquam tollitur");
    {
         TerrenumRegio palus = ambulator_regio(VII,
             TERRENUM_PLAGA_PALUS);
         TerrenumRegio palus_nuda = palus;
        CastellaTerraPraecepta q = castella_terra_praecepta_ordinaria();
        CastellaTerra* in_aqua;
                  f32  a_x      = 0.0f;
                  f32  a_z      = 0.0f;
                  b32  inventa  = FALSUM;
                  s32  i;
                  s32  j;

        per (j = -XX; j <= XX && !inventa; j++)
        {
            per (i = -XX; i <= XX && !inventa; i++)
            {
                a_x = (f32)i * 8.0f;
                a_z = (f32)j * 8.0f;
                inventa = terrenum_altitudo_nuda(&palus, a_x, a_z)
                    < palus.aqua - 0.5f;
            }
        }
        CREDO_NECESSE(inventa);
        q.praecepta.genus = CASTELLA_SPECULA;
        q.praecepta.semen = V;
        in_aqua = castella_terra_ponere(c->piscina, &q, &palus, a_x,
            a_z);
        CREDO_NECESSE_NON_NIHIL(in_aqua);
        CREDO_VERUM(in_aqua->basis
            == palus_nuda.aqua + CASTELLA_TERRA_SUPRA_AQUAM);
    }

    CREDO_GRADUS("altitudo in situ: basis + collis castelli");
    {
        CastellaSolum solum = t->castellum->solum;
                  f32 h = terrenum_altitudo(&r, SITUS_X + 3.0f,
                      SITUS_Z - 2.0f);

        CREDO_F32_PROXIMUS(h, t->basis + (f32)castella_altitudo(&solum,
            3.0, -2.0), 0.001f);
    }

    CREDO_GRADUS("spatium: negativum in muro, magnum procul");
    {
        constans Murus* m = t->castellum->opera[ZEPHYRUM].murus;
        constans MuriLocus* l = &m->locus[ZEPHYRUM][m->loci / II];
        f64 dimidium = m->via->segmenta[l->segmentum].crassitudo * 0.5;
        f32 x = (f32)(l->x + l->n_x * dimidium);
        f32 z = (f32)(l->z + l->n_z * dimidium);

        CREDO_VERUM(castella_terra_spatium(t->castellum, x, z) < 0.0f);
        CREDO_VERUM(terrenum_formae_spatium(&r, SITUS_X + x,
            SITUS_Z + z) < 0.0f);
        CREDO_VERUM(castella_terra_spatium(t->castellum, x + 30.0f, z)
            > 15.0f);
        CREDO_VERUM(gramen_copia(&r, SITUS_X + x, SITUS_Z + z,
            terrenum_altitudo(&r, SITUS_X + x, SITUS_Z + z), 0.0f)
            == 0.0f);
    }

    CREDO_GRADUS("locatio: translatio ad centrum et basim");
    {
        StereometriaVector o = stereometria_punctum_transformare(
            t->locatio, stereometria_vector(1.0f, 2.0f, 3.0f), NIHIL);

        CREDO_F32_PROXIMUS(o.x, SITUS_X + 1.0f, 0.001f);
        CREDO_F32_PROXIMUS(o.y, t->basis + 2.0f, 0.001f);
        CREDO_F32_PROXIMUS(o.z, SITUS_Z + 3.0f, 0.001f);
    }

    CREDO_GRADUS("bis idem: statuae eaedem");
    u = _ponere(c->piscina, &iterum, CASTELLA_SPECULA, V, X, LV);
    CREDO_NECESSE_NON_NIHIL(u);
    CREDO_AEQUALIS_I32(u->picturae[ZEPHYRUM]->indicum,
        t->picturae[ZEPHYRUM]->indicum);
    CREDO_AEQUALIS_I32(u->picturae[ZEPHYRUM]->verticum,
        t->picturae[ZEPHYRUM]->verticum);
    CREDO_VERUM(memcmp(u->picturae[ZEPHYRUM]->positiones,
        t->picturae[ZEPHYRUM]->positiones,
        (memoriae_index)t->picturae[ZEPHYRUM]->verticum * III
            * magnitudo(f32)) == ZEPHYRUM);
    CREDO_VERUM(u->basis == t->basis);

    CREDO_GRADUS("aetas: murus vetus minus triangulorum picturae");
    {
        TerrenumRegio  nova = nuda;
        CastellaTerra* n = _ponere(c->piscina, &nova, CASTELLA_SPECULA,
            V, ZEPHYRUM, ZEPHYRUM);
        TerrenumRegio  vetus = nuda;
        CastellaTerra* v = _ponere(c->piscina, &vetus, CASTELLA_SPECULA,
            V, XVI, ZEPHYRUM);

        CREDO_NECESSE_NON_NIHIL(n);
        CREDO_NECESSE_NON_NIHIL(v);
        CREDO_NECESSE_NON_NIHIL(n->picturae[ZEPHYRUM]);
        CREDO_VERUM(!v->picturae[ZEPHYRUM]
            || v->picturae[ZEPHYRUM]->indicum
                < n->picturae[ZEPHYRUM]->indicum);
    }

}

interior vacuum
_sectio_gressus (
    CredoContextus* c)
{
     TerrenumRegio  r = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
     CastellaTerra* t = _ponere(c->piscina, &r, CASTELLA_ANULUS, III,
         ZEPHYRUM, ZEPHYRUM);
     constans Murus* m;
    constans Statua* g;
                s32  k;
                s32  porta    = -I;
                f64  optimum  = 1.0e18;
                f32  summum;
                s32  tecti    = ZEPHYRUM;
                s32  alti     = ZEPHYRUM;
                s32  probati  = ZEPHYRUM;

    CREDO_NECESSE_NON_NIHIL(t);
    CREDO_NECESSE(t->castellum->porta);
    m = t->castellum->opera[ZEPHYRUM].murus;
    g = t->gressus[ZEPHYRUM];
    CREDO_NECESSE_NON_NIHIL(g);

    CREDO_GRADUS("murus novus: summa muri teguntur, alte supra humum");
    per (k = ZEPHYRUM; k < m->loci; k += III)
    {
        constans MuriLocus* l = &m->locus[ZEPHYRUM][k];
        f64 dimidium = m->via->segmenta[l->segmentum].crassitudo * 0.5;
        /* paulum a medio: ne punctum in ipsa iunctura quadratorum
         * iaceat */
        f32 x = (f32)(l->x + l->n_x * (dimidium + 0.07)
            - l->n_z * 0.13);
        f32 z = (f32)(l->z + l->n_z * (dimidium + 0.07)
            + l->n_x * 0.13);
        f64 d = (l->x - t->castellum->porta_x)
            * (l->x - t->castellum->porta_x)
            + (l->z - t->castellum->porta_z)
            * (l->z - t->castellum->porta_z);

        /* turris cava est: medium viae in vacuo eius iacet */
        si (l->prope_portam || l->turris || d < 64.0)
        {
            perge;
        }
        probati++;
        si (_tegitur(g, x, z, &summum))
        {
            tecti++;
            alti += summum > (f32)l->y + 3.0f ? I : ZEPHYRUM;
        }
    }
    CREDO_VERUM(probati > X);
    CREDO_AEQUALIS_S32(tecti, probati);
    CREDO_AEQUALIS_S32(alti, tecti);

    CREDO_GRADUS("porta: humus patet, nihil super eam ambulatur");
    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        constans MuriLocus* l = &m->locus[ZEPHYRUM][k];
                       f64  d = (l->x - t->castellum->porta_x)
                           * (l->x - t->castellum->porta_x)
                           + (l->z - t->castellum->porta_z)
                           * (l->z - t->castellum->porta_z);

        si (d < optimum)
        {
            optimum  = d;
            porta    = k;
        }
    }
    CREDO_NECESSE(porta >= ZEPHYRUM);
    CREDO_VERUM(optimum < 4.0);
    {
        constans MuriLocus* l = &m->locus[ZEPHYRUM][porta];
        f64 dimidium = m->via->segmenta[l->segmentum].crassitudo * 0.5;
        f32 x = (f32)(l->x + l->n_x * dimidium);
        f32 z = (f32)(l->z + l->n_z * dimidium);

        CREDO_FALSUM(_tegitur(g, x, z, &summum));
        /* pictura limen superum supra portam habet */
        CREDO_VERUM(_tegitur(t->picturae[ZEPHYRUM], x, z, &summum));
    }

    CREDO_GRADUS("superficies gressus: nulla saxa soluta, minor");
    CREDO_VERUM(g->indicum * II < t->picturae[ZEPHYRUM]->indicum);
    CREDO_AEQUALIS_I32(g->materiarum, I);
}

/* conus arduus: clivus III */
interior f32
_conus (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    redde 70.0f - 3.0f * (f32)sqrt((f64)(x * x + z * z));
}

/* opus fictum: turris radii VI in centro */
interior f32
_turris_spatium (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    redde (f32)sqrt((f64)(x * x + z * z)) - 6.0f;
}

interior vacuum
_sectio_rupes (
    CredoContextus* c)
{
             TerrenumRegio r = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
    TerrenumMolesReticulum reticulum;
                       i32 tota;
                       i32 prope;

    /* tessera tota intra radium formae iacet */
    r.formae[ZEPHYRUM].altitudo  = _conus;
    r.formae[ZEPHYRUM].x         = SITUS_X;
    r.formae[ZEPHYRUM].z         = SITUS_Z;
    r.formae[ZEPHYRUM].radius    = 24.0f;
    r.formae[ZEPHYRUM].margo     = 10.0f;
    r.formae[ZEPHYRUM].basis     = 0.0f;

    CREDO_GRADUS("forma ardua sine opere: rupes tota vestitur");
    CREDO_VERUM(terrenum_clivus(&r, SITUS_X + 8.0f, SITUS_Z)
        >= TERRENUM_RUPIS_CLIVUS);
    memset(&reticulum, ZEPHYRUM, magnitudo(reticulum));
    CREDO_VERUM(terrenum_molem_struere(&r, SITUS_X - 16.0f,
        SITUS_Z - 16.0f, 32.0f, NIHIL, c->piscina, &reticulum));
    tota = reticulum.triangula;
    CREDO_MAIOR_I32(tota, M);

    CREDO_GRADUS("opus in centro: rupes non propius spatio vestitur");
    r.formae[ZEPHYRUM].spatium        = _turris_spatium;
    r.formae[ZEPHYRUM].spatium_rupis  = 5.0f;
    memset(&reticulum, ZEPHYRUM, magnitudo(reticulum));
    CREDO_VERUM(terrenum_molem_struere(&r, SITUS_X - 16.0f,
        SITUS_Z - 16.0f, 32.0f, NIHIL, c->piscina, &reticulum));
    prope = reticulum.triangula;
    CREDO_MAIOR_I32(prope, ZEPHYRUM);
    CREDO_MINOR_I32(prope, tota);

    CREDO_GRADUS("spatium 0: ut sine opere; spatium ingens: nulla rupes");
    r.formae[ZEPHYRUM].spatium_rupis = 0.0f;
    memset(&reticulum, ZEPHYRUM, magnitudo(reticulum));
    CREDO_VERUM(terrenum_molem_struere(&r, SITUS_X - 16.0f,
        SITUS_Z - 16.0f, 32.0f, NIHIL, c->piscina, &reticulum));
    /* intra turrim (spatium negativum) rupes abest */
    CREDO_MINOR_I32(reticulum.triangula, tota + I);
    CREDO_MAIOR_I32(reticulum.triangula, prope);
    r.formae[ZEPHYRUM].spatium_rupis = 1000.0f;
    memset(&reticulum, ZEPHYRUM, magnitudo(reticulum));
    CREDO_VERUM(terrenum_molem_struere(&r, SITUS_X - 16.0f,
        SITUS_Z - 16.0f, 32.0f, NIHIL, c->piscina, &reticulum));
    CREDO_AEQUALIS_I32(reticulum.triangula, ZEPHYRUM);

    CREDO_GRADUS("forma castelli spatium rupis gerit");
    {
        CastellaTerra* t = _ponere(c->piscina, &r, CASTELLA_SPECULA,
            V, IV, LV);

        CREDO_NECESSE_NON_NIHIL(t);
        CREDO_VERUM(r.formae[ZEPHYRUM].spatium_rupis
            == CASTELLA_TERRA_SPATIUM_RUPIS);
    }

    CREDO_GRADUS("color: in forma altitudinem terrae nudae sequitur");
    {
        TerrenumRegio nuda = ambulator_regio(VII,
            TERRENUM_PLAGA_PINETUM);
        TerrenumRegio alta = nuda;
                  f32 a[III];
                  f32 b[III];
                  f32 h = terrenum_altitudo_nuda(&nuda, SITUS_X,
                      SITUS_Z);

        alta.formae[ZEPHYRUM].altitudo  = _conus;
        alta.formae[ZEPHYRUM].x         = SITUS_X;
        alta.formae[ZEPHYRUM].z         = SITUS_Z;
        alta.formae[ZEPHYRUM].radius    = 24.0f;
        alta.formae[ZEPHYRUM].margo     = 10.0f;
        /* idem clivus, altitudo formae longe alia: color idem */
        terrenum_color_altitudinis(&nuda, SITUS_X, SITUS_Z, h, 0.1f,
            a);
        terrenum_color_altitudinis(&alta, SITUS_X, SITUS_Z,
            h + 60.0f, 0.1f, b);
        CREDO_VERUM(memcmp(a, b, magnitudo(a)) == ZEPHYRUM);
        /* extra formam altitudo data valet */
        terrenum_color_altitudinis(&alta, SITUS_X + 500.0f, SITUS_Z,
            terrenum_altitudo_nuda(&nuda, SITUS_X + 500.0f, SITUS_Z)
                + 60.0f, 0.1f, b);
        terrenum_color_altitudinis(&nuda, SITUS_X + 500.0f, SITUS_Z,
            terrenum_altitudo_nuda(&nuda, SITUS_X + 500.0f, SITUS_Z),
            0.1f, a);
        CREDO_VERUM(memcmp(a, b, magnitudo(a)) != ZEPHYRUM);
    }
}

/* arbores areae: numerus intra radium a centro situs; minimum
 * spatium ab opere ficto (turris radii VI), res non arbores, arbores
 * serae (acer, picea), res prope viam */
nomen structura {
    s32 arbores;
    s32 aliae;
    s32 serae;
    s32 in_via;
    f32 spatium_minimum;
    f32 aetas_maxima;
    f32 scala_maxima;
} AreaeNumeri;

interior AreaeNumeri
_aream_numerare (
    constans TerrenumRegio* r,
                       f32  radius,
                       f32  via_x,
                       f32  via_z,
                       f32  via_radius)
{
    AreaeNumeri n;
            s32 cx;
            s32 c_z;
            s32 medius_x = (s32)(SITUS_X / TERRENUM_CELLA);
            s32 medius_z = (s32)(SITUS_Z / TERRENUM_CELLA);

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.spatium_minimum = 1.0e9f;
    per (c_z = medius_z - XX; c_z <= medius_z + XX; c_z++)
    {
        per (cx = medius_x - XX; cx <= medius_x + XX; cx++)
        {
            TerrenumRes res;
                    f32 d_x;
                    f32 d_z;
                    f32 d;

            si (!terrenum_res_cellae(r, cx, c_z, &res))
            {
                perge;
            }
            d_x  = res.x - SITUS_X;
            d_z  = res.z - SITUS_Z;
            d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
            si (d >= radius)
            {
                perge;
            }
            si (res.genus != TERRENUM_RES_ARBOR)
            {
                n.aliae++;
                perge;
            }
            n.arbores++;
            si (   res.arbor == AMBULATOR_ARBOR_ACER
                || res.arbor == AMBULATOR_ARBOR_PICEA)
            {
                n.serae++;
            }
            si (d - 6.0f < n.spatium_minimum)
            {
                n.spatium_minimum = d - 6.0f;
            }
            si (res.aetas > n.aetas_maxima)
            {
                n.aetas_maxima = res.aetas;
            }
            si (res.scala > n.scala_maxima)
            {
                n.scala_maxima = res.scala;
            }
            d_x -= via_x;
            d_z -= via_z;
            si (d_x * d_x + d_z * d_z < via_radius * via_radius)
            {
                n.in_via++;
            }
        }
    }
    redde n;
}

/* textura soli ficta, IV x IV */
interior Imago
_solum_fictum (
    Piscina* piscina)
{
    Imago im;

    memset(&im, ZEPHYRUM, magnitudo(im));
    im.latitudo  = IV;
    im.altitudo  = IV;
    im.pixela    = (i8*)piscina_allocare(piscina, IV * IV * IV);
    si (im.pixela)
    {
        memset(im.pixela, 0x80, IV * IV * IV);
    }
    redde im;
}

interior vacuum
_sectio_area (
    CredoContextus* c)
{
    TerrenumRegio  r = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumForma* f = &r.formae[ZEPHYRUM];
      AreaeNumeri  n;
      AreaeNumeri  vetus;
      AreaeNumeri  iuvenis;

    f->altitudo  = _tabula;
    f->spatium   = _turris_spatium;
    f->x         = SITUS_X;
    f->z         = SITUS_Z;
    f->radius    = 40.0f;
    f->margo     = 10.0f;
    f->basis          = terrenum_altitudo_nuda(&r, SITUS_X, SITUS_Z)
        - 5.0f;
    f->spatium_rerum  = 10.0f;
    f->area_rerum     = 36.0f;
    f->spatium_areae  = 4.5f;

    CREDO_GRADUS("aetas 0: area vacua, ut ante");
    n = _aream_numerare(&r, 36.0f, 0.0f, 0.0f, 0.0f);
    CREDO_AEQUALIS_S32(n.arbores + n.aliae, ZEPHYRUM);

    CREDO_GRADUS("aetas XVI: arbores redeunt, solae, non iuxta opus");
    f->aetas_areae  = 16.0f;
    vetus           = _aream_numerare(&r, 36.0f, 0.0f, 0.0f, 0.0f);
    CREDO_MAIOR_S32(vetus.arbores, X);
    CREDO_AEQUALIS_S32(vetus.aliae, ZEPHYRUM);
    CREDO_VERUM(vetus.spatium_minimum >= 4.5f);
    CREDO_MAIOR_S32(vetus.serae, ZEPHYRUM);
    CREDO_VERUM(vetus.aetas_maxima <= 0.45f);

    CREDO_GRADUS("aetas VII: pauciores, minores, nullae serae");
    f->aetas_areae  = 7.0f;
    iuvenis         = _aream_numerare(&r, 36.0f, 0.0f, 0.0f, 0.0f);
    CREDO_MAIOR_S32(iuvenis.arbores, ZEPHYRUM);
    CREDO_MINOR_S32(iuvenis.arbores, vetus.arbores);
    CREDO_AEQUALIS_S32(iuvenis.serae, ZEPHYRUM);
    CREDO_VERUM(iuvenis.scala_maxima < 0.8f * vetus.scala_maxima);
    CREDO_VERUM(iuvenis.aetas_maxima < vetus.aetas_maxima);

    CREDO_GRADUS("spatium areae maius: pauciores, omnes ultra id");
    f->aetas_areae    = 16.0f;
    f->spatium_areae  = 15.0f;
    n                 = _aream_numerare(&r, 36.0f, 0.0f, 0.0f, 0.0f);
    CREDO_MAIOR_S32(n.arbores, ZEPHYRUM);
    CREDO_MINOR_S32(n.arbores, vetus.arbores);
    CREDO_VERUM(n.spatium_minimum >= 15.0f);
    f->spatium_areae  = 4.5f;

    CREDO_GRADUS("aetas III: nondum ulla");
    f->aetas_areae  = 3.0f;
    n               = _aream_numerare(&r, 36.0f, 0.0f, 0.0f, 0.0f);
    CREDO_AEQUALIS_S32(n.arbores, ZEPHYRUM);

    CREDO_GRADUS("via: nulla arbor intra radium viae");
    f->aetas_areae = 16.0f;
    CREDO_MAIOR_S32(_aream_numerare(&r, 36.0f, 20.0f, 0.0f,
        12.0f).in_via, ZEPHYRUM);
    f->via_x       = 20.0f;
    f->via_z       = 0.0f;
    f->via_radius  = 12.0f;
    n              = _aream_numerare(&r, 36.0f, 20.0f, 0.0f, 12.0f);
    CREDO_AEQUALIS_S32(n.in_via, ZEPHYRUM);
    CREDO_MINOR_S32(n.arbores, vetus.arbores);

    CREDO_GRADUS("extra aream spatium_rerum valet ut ante");
    f->area_rerum  = 0.0f;
    n              = _aream_numerare(&r, 15.9f, 0.0f, 0.0f, 0.0f);
    CREDO_AEQUALIS_S32(n.arbores + n.aliae, ZEPHYRUM);
    f->area_rerum = 36.0f;

    CREDO_GRADUS("fascia laeta: I ad pedem, 0 ad latitudinem et intra");
    CREDO_VERUM(terrenum_formae_luxuria(&r, SITUS_X + 6.05f, SITUS_Z)
        == 0.0f);
    f->luxuria = 3.0f;
    CREDO_VERUM(terrenum_formae_luxuria(&r, SITUS_X + 6.05f, SITUS_Z)
        > 0.95f);
    {
        f32 media = terrenum_formae_luxuria(&r, SITUS_X + 7.5f,
            SITUS_Z);

        CREDO_VERUM(media > 0.2f && media < 0.8f);
    }
    CREDO_VERUM(terrenum_formae_luxuria(&r, SITUS_X + 9.1f, SITUS_Z)
        == 0.0f);
    CREDO_VERUM(terrenum_formae_luxuria(&r, SITUS_X + 2.0f, SITUS_Z)
        == 0.0f);
    CREDO_VERUM(terrenum_formae_luxuria(&r, SITUS_X + 500.0f, SITUS_Z)
        == 0.0f);

    CREDO_GRADUS("fascia laeta: color viridior, gramen densius");
    {
                 f32 laeta[III];
                 f32 sicca[III];
               Imago solum = _solum_fictum(c->piscina);
         GramenMores mores = gramen_mores_ordinarii();
        GramenNumeri cum;
        GramenNumeri sine;

        CREDO_NECESSE(solum.pixela != NIHIL);
        terrenum_color_soli(&r, SITUS_X + 6.3f, SITUS_Z, laeta);
        (vacuum)gramen_tesseram_struere(&r, SITUS_X - 16.0f,
            SITUS_Z - 16.0f, 32.0f, 1.0f, &mores, &solum, c->piscina,
            &cum);
        f->luxuria = 0.0f;
        terrenum_color_soli(&r, SITUS_X + 6.3f, SITUS_Z, sicca);
        (vacuum)gramen_tesseram_struere(&r, SITUS_X - 16.0f,
            SITUS_Z - 16.0f, 32.0f, 1.0f, &mores, &solum, c->piscina,
            &sine);
        CREDO_VERUM(laeta[I] / (laeta[ZEPHYRUM] + laeta[I] + laeta[II])
            > sicca[I] / (sicca[ZEPHYRUM] + sicca[I] + sicca[II]));
        CREDO_MAIOR_S32((s32)cum.caespites, (s32)sine.caespites);
        /* fascia angusta: non plus quam tertia pars plus */
        CREDO_MINOR_S32((s32)cum.caespites,
            (s32)sine.caespites + (s32)sine.caespites / III + C);
    }

    CREDO_GRADUS("forma castelli: aream, viam portae, fasciam gerit");
    {
        TerrenumRegio q = ambulator_regio(VII,
            TERRENUM_PLAGA_PINETUM);
        CastellaTerra* t = _ponere(c->piscina, &q, CASTELLA_ANULUS,
            V, XII, LV);

        CREDO_NECESSE_NON_NIHIL(t);
        CREDO_VERUM(q.formae[ZEPHYRUM].aetas_areae == 12.0f);
        CREDO_VERUM(q.formae[ZEPHYRUM].spatium_areae
            == CASTELLA_TERRA_SPATIUM_AREAE);
        CREDO_VERUM(q.formae[ZEPHYRUM].luxuria
            == CASTELLA_TERRA_LUXURIA);
        CREDO_VERUM(t->castellum->porta);
        CREDO_VERUM(q.formae[ZEPHYRUM].via_radius
            == CASTELLA_TERRA_VIA_PORTAE);
        CREDO_VERUM(q.formae[ZEPHYRUM].via_x
            == (f32)t->castellum->porta_x);
    }
}

/* cellae tabulae gressus quae a tabula nuda differunt */
interior s32
_differentiae (
    constans MundusSolum* a,
    constans MundusSolum* nuda,
                     s32* inferiores,
                     s32* non_scandibiles,
                     f32* summum)
{
    memoriae_index n = (memoriae_index)a->latitudo
        * (memoriae_index)a->altitudo;
    memoriae_index k;
               s32 differunt = ZEPHYRUM;

    *inferiores       = ZEPHYRUM;
    *non_scandibiles  = ZEPHYRUM;
    *summum           = -1.0e9f;
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (a->altitudines[k] != nuda->altitudines[k])
        {
            differunt++;
            *inferiores += a->altitudines[k] < nuda->altitudines[k]
                ? I : ZEPHYRUM;
            *non_scandibiles += a->scandibilia[k] ? ZEPHYRUM : I;
            *summum = a->altitudines[k] > *summum
                ? a->altitudines[k] : *summum;
        }
    }
    redde differunt;
}

interior vacuum
_sectio_tesserae (
    CredoContextus* c)
{
            TerrenumRegio r = ambulator_regio(VII,
                TERRENUM_PLAGA_PINETUM);
            CastellaTerra* castellum = _ponere(c->piscina, &r,
                CASTELLA_SPECULA, V, IV, LV);
         TerrenumTesserae* nuda;
         TerrenumTesserae* t;
     TerrenumTesseraeOpus  opera[TERRENUM_TESSERAE_OPERA_MAXIMA + II];
             StatuaLocata  locatae[TERRENUM_TESSERAE_OPERA_MAXIMA];
              MundusSolum* solum;
              MundusSolum* solum_nudum;
                      s32  k;
                      s32  differunt;
                      s32  inferiores;
                      s32  non_scandibiles;
                      f32  summum;
                      f32  vertex = -1.0e9f;
          constans Statua* g;

    CREDO_NECESSE_NON_NIHIL(castellum);
    g = castellum->gressus[ZEPHYRUM];
    CREDO_NECESSE_NON_NIHIL(g);
    per (k = ZEPHYRUM; k < (s32)g->verticum; k++)
    {
        f32 y = g->positiones[(memoriae_index)k * III + I];

        vertex = y > vertex ? y : vertex;
    }
    per (k = ZEPHYRUM; k < TERRENUM_TESSERAE_OPERA_MAXIMA + II; k++)
    {
        opera[k].pictura = castellum->picturae[ZEPHYRUM];
        opera[k].gressus = g;
        opera[k].locatio = castellum->locatio;
    }

    CREDO_GRADUS("argumenta prava; sine operibus nullae locatae");
    nuda = terrenum_tesserae_creare(&r, I, I, c->piscina);
    CREDO_NECESSE(nuda != NIHIL);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_ponere(NIHIL, opera, I),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_ponere(nuda, NIHIL, I),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_locatas(nuda, locatae,
        TERRENUM_TESSERAE_OPERA_MAXIMA), ZEPHYRUM);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_locatas(NIHIL, locatae,
        I), ZEPHYRUM);

    CREDO_GRADUS("opera: non plus maximo; utrumque NIHIL omittitur");
    t = terrenum_tesserae_creare(&r, I, I, c->piscina);
    CREDO_NECESSE(t != NIHIL);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_ponere(t, opera,
        TERRENUM_TESSERAE_OPERA_MAXIMA + II),
        TERRENUM_TESSERAE_OPERA_MAXIMA);
    opera[I].pictura   = NIHIL;
    opera[I].gressus   = NIHIL;
    opera[II].gressus  = NIHIL;
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_ponere(t, opera, III),
        II);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_locatas(t, locatae,
        TERRENUM_TESSERAE_OPERA_MAXIMA), II);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_locatas(t, locatae, I),
        I);
    CREDO_VERUM(locatae[ZEPHYRUM].statua == castellum->picturae[
        ZEPHYRUM]);
    CREDO_VERUM(locatae[ZEPHYRUM].matrices != NIHIL
        && locatae[ZEPHYRUM].sphaerae != NIHIL);
    CREDO_VERUM(memcmp(&locatae[ZEPHYRUM].locatio, &castellum->locatio,
        magnitudo(StereometriaMatrix)) == ZEPHYRUM);

    CREDO_GRADUS("opus unum: summa muri in tabula gressus");
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_ponere(t, opera, I), I);
    (vacuum)terrenum_tesserae_curare(t, SITUS_X, SITUS_Z, IX);
    (vacuum)terrenum_tesserae_curare(nuda, SITUS_X, SITUS_Z, IX);
    solum        = terrenum_tesserae_solum(t);
    solum_nudum  = terrenum_tesserae_solum(nuda);
    CREDO_NECESSE(solum != NIHIL && solum_nudum != NIHIL);
    CREDO_NECESSE(solum->scandibilia != NIHIL);
    CREDO_NECESSE(solum->latitudo == solum_nudum->latitudo
        && solum->altitudo == solum_nudum->altitudo);
    differunt = _differentiae(solum, solum_nudum, &inferiores,
        &non_scandibiles, &summum);
    CREDO_VERUM(differunt > C);
    CREDO_AEQUALIS_S32(inferiores, ZEPHYRUM);
    CREDO_AEQUALIS_S32(non_scandibiles, ZEPHYRUM);
    CREDO_VERUM(summum <= castellum->basis + vertex + 0.001f);
    CREDO_VERUM(summum > castellum->basis + vertex - 1.5f);

    CREDO_GRADUS("opera sublata: tesserae novae ut nudae");
    terrenum_tesserae_destruere(t);
    t = terrenum_tesserae_creare(&r, I, I, c->piscina);
    CREDO_NECESSE(t != NIHIL);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_ponere(t, opera, I), I);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_ponere(t, NIHIL,
        ZEPHYRUM), ZEPHYRUM);
    (vacuum)terrenum_tesserae_curare(t, SITUS_X, SITUS_Z, IX);
    solum = terrenum_tesserae_solum(t);
    CREDO_NECESSE(solum != NIHIL);
    CREDO_AEQUALIS_S32(_differentiae(solum, solum_nudum, &inferiores,
        &non_scandibiles, &summum), ZEPHYRUM);
    terrenum_tesserae_destruere(t);
    terrenum_tesserae_destruere(nuda);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "res", _sectio_res, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ponere", _sectio_ponere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gressus", _sectio_gressus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rupes", _sectio_rupes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "area", _sectio_area, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tesserae", _sectio_tesserae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("castella_terra", SECTIONES);
}
