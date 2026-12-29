/* ambulator_castra.c - vide ambulator_castra.h */

#include "ambulator_castra.h"
#include "constitutio_mores.h"
#include "genitor_tentorium.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

#define PI              3.14159265f
#define VIDENTUR        170.0f    /* tentorium inter opera */
#define MOVENTUR        90.0f     /* mercator, focus, cista */
#define TENTORII_Z      (-1.2f)   /* a medio castrorum, retro */
#define IMUM            (-1.0f)   /* corpora in clivum descendunt */

/* res circa medium castrorum; frons +z */
nomen enumeratio {
    RES_MERCATOR = ZEPHYRUM,
    RES_FOCUS,
    RES_CISTA,
    RERUM
} CastraRes;

nomen structura {
    f32 x;
    f32 z;
    f32 latus;      /* capsae quae gressum sistit */
    f32 altum;
} ResLocus;

hic_manens constans ResLocus RES[RERUM] = {
    { 0.25f, 1.5f, 0.8f, 1.7f },
    { 2.2f, 1.7f, 0.9f, 0.4f },
    { -1.9f, 1.0f, 0.8f, 0.8f }
};

hic_manens constans ConstitutioMos MORES[] = {
    { "castra.pars", CONSTITUTIO_FRACTUS,
      offsetof(CastraMores, pars),
      "0", "1", "0.05",
      "How many places by a castle, cave or lake get a merchant" },
    { "castra.prata", CONSTITUTIO_FRACTUS,
      offsetof(CastraMores, prata),
      "0", "1", "0.05",
      "How many of the other places have a merchant in a meadow" }
};

b32
ambulator_castra_constitutio_instituere (
         Constitutio* tabula,
         CastraMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "castra", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

/* tentorium k: figura per ordinem, cetera ex semine. Mensurae ita
 * finitae ut area castrorum et loca rerum omnibus conveniant */
interior b32
_tentorium_struere (
        AmbulatorTentorium* t,
                   Piscina* piscina,
                       i32  k)
{
    constans Genitor* g      = genitor_tentorium();
                 s32  forma  = (s32)(k % GENITOR_TENTORIUM_FORMAE);
                 f32  maius = 0.2f * (f32)(k
                     / GENITOR_TENTORIUM_FORMAE);
                 f32  lata   = 2.9f + maius;
                 f32  longa  = 2.7f + maius * 0.5f;
                 f32  alta   = 2.9f + maius;
      GenitorPetitio  petitio;
      StatuaStructor* s;
                 s32  m;
                 i32  j;

    si (!genitor_tentorium_variare(k * XVII + V, forma, &petitio))
    {
        redde FALSUM;
    }
    (vacuum)genitor_valorem_ponere(g, &petitio,
        genitor_parametrum_invenire(g, "latitudo"), lata);
    (vacuum)genitor_valorem_ponere(g, &petitio,
        genitor_parametrum_invenire(g, "profunditas"), longa);
    (vacuum)genitor_valorem_ponere(g, &petitio,
        genitor_parametrum_invenire(g, "altitudo"), alta);
    si (!forma_locanda_facere(piscina, genitor_gignere(g, &petitio,
        piscina), &t->forma))
    {
        redde FALSUM;
    }
    t->sphaerae = statua_sphaerae_partium(t->forma.statua, piscina);

    /* corpora: tentorium infra latum, supra angustius; origo eadem */
    s = statua_structor_creare(piscina);
    si (!s || !t->sphaerae)
    {
        redde FALSUM;
    }
    m = statua_structor_materia(s, 128.0f, 128.0f, 128.0f, FALSUM);
    statua_structor_capsa(s, m, stereometria_vector(0.0f, IMUM, 0.0f),
        stereometria_vector(lata * 0.86f, alta * 0.55f - IMUM,
            longa * 0.86f));
    statua_structor_capsa(s, m, stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_vector(lata * 0.4f, alta * 0.85f, longa * 0.4f));
    per (j = ZEPHYRUM; j < RERUM; j++)
    {
        statua_structor_capsa(s, m, stereometria_vector(RES[j].x, IMUM,
            RES[j].z - TENTORII_Z), stereometria_vector(RES[j].latus,
                RES[j].altum - IMUM, RES[j].latus));
    }
    t->solidum   = statua_structor_finire(s);
    t->structum  = t->solidum != NIHIL;
    redde t->structum;
}

b32
ambulator_castra_incipere (
    AmbulatorCastra* a,
            Piscina* piscina,
                i64  semen,
             Statua* mercator)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    castra_indicem_incipere(&a->index, semen);
    a->piscina = piscina;
    si (!mercator_picturam_struere(&a->mercator, piscina))
    {
        redde FALSUM;
    }
    (vacuum)mercator_picturam_vestire(&a->mercator, piscina, mercator);
    a->valet = VERUM;
    redde VERUM;
}

interior f32
_angulus (
    constans Castra* c)
{
    redde (f32)atan2((f64)c->frons_x, (f64)c->frons_z);
}

/* locus castrorum (x, z), frons +z, in mundum */
interior vacuum
_in_mundum (
    constans Castra* c,
                f32  x,
                f32  z,
                f32* m_x,
                f32* m_z)
{
    *m_x = c->x + x * c->frons_z + z * c->frons_x;
    *m_z = c->z - x * c->frons_x + z * c->frons_z;
}

interior b32
_propinqua (
    constans Castra* c,
                f32  x,
                f32  z,
                f32  distantia)
{
    f32 d_x = c->x - x;
    f32 d_z = c->z - z;

    redde d_x * d_x + d_z * d_z < distantia * distantia;
}

/* vicina castra diversa: per cellas ordine, non sorte sola */
interior i32
_tentorium_cellae (
    constans CastraCella* c,
                     i64  semen)
{
    s32 n = (c->cella_x * (s32)VII + c->cella_z * (s32)III
        + (s32)(semen % AMBULATOR_CASTRA_TENTORIA))
        % (s32)AMBULATOR_CASTRA_TENTORIA;

    redde (i32)(n < ZEPHYRUM ? n + (s32)AMBULATOR_CASTRA_TENTORIA : n);
}

/* castra visa in statuas locatas; VERUM si copia alia est */
interior b32
_colligere (
    AmbulatorCastra* a,
                f32  x,
                f32  z)
{
    i32 prior   = a->numerus;
    b32 mutata  = FALSUM;
    i32 k;

    a->numerus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < CASTRA_VICINA; k++)
    {
        constans CastraCella* cella  = &a->index.cellae[k];
             constans Castra* c      = &cella->castra;
                StatuaLocata* l      = &a->picturae[a->numerus];
          AmbulatorTentorium* t;
          StereometriaMatrix  locatio;
                         f32  m_x;
                         f32  m_z;
                         i32  numerus;

        si (!cella->adsunt || !_propinqua(c, x, z, VIDENTUR))
        {
            perge;
        }
        numerus  = _tentorium_cellae(cella, a->index.semen);
        t        = &a->tentoria[numerus];
        si (!t->structum && !_tentorium_struere(t, a->piscina, numerus))
        {
            perge;
        }
        _in_mundum(c, 0.0f, TENTORII_Z, &m_x, &m_z);
        /* paulum infra: ora panni humum ubique tangat */
        locatio = forma_locanda_locatio(&t->forma, m_x, c->y - 0.12f,
            m_z, _angulus(c));
        si (   a->numerus >= prior || l->statua != t->forma.statua
            || memcmp(&l->locatio, &locatio, magnitudo(locatio))
                != ZEPHYRUM)
        {
            mutata = VERUM;
        }
        l->statua               = t->forma.statua;
        l->matrices             = t->forma.matrices;
        l->sphaerae             = t->sphaerae;
        l->locatio              = locatio;
        a->gressus[a->numerus]  = t->solidum;
        a->numerus++;
    }
    redde mutata || a->numerus != prior;
}

vacuum
ambulator_castra_omnia (
           AmbulatorCastra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    si (!a->valet)
    {
        redde;
    }
    a->regio = regio;
    dum (!castra_index_quietus(&a->index))
    {
        (vacuum)castra_indicem_curare(&a->index, regio, x, z);
    }
    (vacuum)_colligere(a, x, z);
}

b32
ambulator_castra_curare (
           AmbulatorCastra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    si (!a->valet)
    {
        redde FALSUM;
    }
    a->regio = regio;
    (vacuum)castra_indicem_curare(&a->index, regio, x, z);
    redde _colligere(a, x, z);
}

b32
ambulator_castra_gradui (
    AmbulatorCastra* a,
                f32  x,
                f32  z,
                f32  secundae)
{
    constans Castra* c = a->valet ? castra_proxima(&a->index, x, z)
        : NIHIL;
                f32 m_x;
                f32 m_z;
                f32 petitum;

    a->mundi      += secundae;
    a->persona_x  = x;
    a->persona_z  = z;
    si (!c || !_propinqua(c, x, z, MOVENTUR))
    {
        a->proxima = ZEPHYRUM;
        redde FALSUM;
    }
    si (a->proxima != c->semen)
    {
        a->proxima = c->semen;
        mercator_actum_renovare(&a->mercator, ZEPHYRUM, a->mundi);
    }
    _in_mundum(c, RES[RES_MERCATOR].x, RES[RES_MERCATOR].z, &m_x, &m_z);
    petitum = (f32)atan2((f64)(x - m_x), (f64)(z - m_z)) - _angulus(c);
    petitum = petitum > PI ? petitum - 2.0f * PI
        : petitum < -PI ? petitum + 2.0f * PI : petitum;
    mercator_actum_gradui(&a->mercator, (f32)sqrt((f64)((x - m_x)
        * (x - m_x) + (z - m_z) * (z - m_z))), petitum, ZEPHYRUM,
        a->mundi);
    redde VERUM;
}

vacuum
ambulator_castra_locare (
    constans AmbulatorCastra* a,
               StatuaLocatae* index)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; a->valet && k < CASTRA_VICINA; k++)
    {
        constans Castra* c = &a->index.cellae[k].castra;

        si (   !a->index.cellae[k].adsunt
            || !_propinqua(c, a->persona_x, a->persona_z, MOVENTUR))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < RERUM; j++)
        {
            f32 x;
            f32 y;
            f32 z;

            _in_mundum(c, RES[j].x, RES[j].z, &x, &z);
            y = terrenum_altitudo(a->regio, x, z);
            commutatio (j)
            {
                casus RES_MERCATOR:
                    mercator_locare(&a->mercator, index, x, y, z,
                        _angulus(c), a->mundi);
                    frange;
                casus RES_FOCUS:
                    mercator_focum_locare(&a->mercator, index, x, y, z,
                        _angulus(c), a->mundi);
                    frange;
                ordinarius:
                    forma_locanda_addere(index, &a->mercator.cista, x,
                        y - 0.04f, z, _angulus(c) + 0.35f);
                    frange;
            }
        }
    }
}
