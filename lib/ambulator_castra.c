/* ambulator_castra.c - vide ambulator_castra.h */

#include "ambulator_castra.h"
#include "chorda.h"
#include "constitutio_mores.h"
#include "figura.h"
#include "genitor_tentorium.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "thema.h"
#include <math.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>

#define PI              3.14159265f
#define VIDENTUR        170.0f    /* tentorium inter opera */
#define MOVENTUR        90.0f     /* mercator, focus, cista */
#define TENTORII_Z      (-1.2f)   /* a medio castrorum, retro */
#define IMUM            (-1.0f)   /* corpora in clivum descendunt */
#define EMPTURUS        12.0f     /* nummi in schirmo */
#define CAPUT_Y         1.95f     /* mercatoris, super pilleum */
#define SIGNI_LITTERA   VI
#define SIGNI_LINEA     XII

/* res circa medium castrorum; frons +z */
nomen enumeratio {
    RES_MERCATOR = ZEPHYRUM,
    RES_FOCUS,
    RES_CISTA,
    RES_MERX,                         /* PECULIUM_MERCES deinceps */
    RERUM = RES_MERX + PECULIUM_MERCES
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
    { -1.9f, 1.0f, 0.8f, 0.8f },
    { -1.6f, 2.8f, 0.8f, 0.7f },
    { 0.0f, 3.2f, 0.8f, 0.7f },
    { 1.6f, 2.9f, 0.8f, 0.7f }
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
    si (   !mercator_picturam_struere(&a->mercator, piscina)
        || !merces_picturam_struere(&a->merces, piscina))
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

/* gradus unus, si castella cellae quaesitae iam nota sunt */
interior vacuum
_indicem_curare (
           AmbulatorCastra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    constans CastraCella* c = &a->index.cellae[a->index.quaesita];
                Opifices* opifices;

    si (a->index.quaeritur)
    {
        regio = castella_loca_cellae(a->sedes, regio, CASTRA_CELLA,
            c->cella_x, c->cella_z);
    }
    si (!regio)
    {
        redde;
    }
    opifices = castella_loca_opifices(a->sedes);
    si (   a->index.quaeritur
        && (opifices || quaestio_operis_currit(&a->opus)))
    {
        CastraResponsum r;

        memset(&r, ZEPHYRUM, magnitudo(r));
        memcpy(&r.quaesitio, &a->index.quaesitio,
            magnitudo(r.quaesitio));
        si (quaestio_operis_gradui(&a->opus, opifices, a->sedes,
            castra_responsum_quaerere, &r, magnitudo(r), regio))
        {
            (vacuum)castra_responsum_ponere(&a->index, &r);
        }
        redde;
    }
    (vacuum)castra_indicem_curare(&a->index, regio, x, z);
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
        _indicem_curare(a, regio, x, z);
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
    _indicem_curare(a, regio, x, z);
    redde _colligere(a, x, z);
}

/* tabernae locus in memoria: iam visae, aut vetustissimae */
interior AmbulatorTaberna*
_tabernae_locus (
    AmbulatorCastra* a,
                i64  semen,
                b32* nova)
{
    AmbulatorTaberna* t;
                 i32  k;

    *nova = FALSUM;
    per (k = ZEPHYRUM; k < AMBULATOR_CASTRA_TABERNAE; k++)
    {
        si (a->tabernae[k].semen == semen)
        {
            redde &a->tabernae[k];
        }
    }
    *nova  = VERUM;
    t      = &a->tabernae[a->tabernarum % AMBULATOR_CASTRA_TABERNAE];
    a->tabernarum++;
    redde t;
}

interior vacuum
_tabernam_aperire (
           AmbulatorCastra* a,
           constans Castra* c,
         constans Peculium* peculium,
    constans PeculiumMores* mores)
{
    AmbulatorTaberna* t;
                 b32  nova;
                 i32  k;

    t = _tabernae_locus(a, c->semen, &nova);
    si (nova)
    {
        t->semen = c->semen;
        peculium_tabernam_struere(peculium, mores, c->semen, I,
            &t->taberna);
    }
    mercatura_aperire(&a->mercatura, &t->taberna);
    per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
    {
        _in_mundum(c, RES[RES_MERX + k].x, RES[RES_MERX + k].z,
            &a->loca[k][ZEPHYRUM], &a->loca[k][I]);
    }
}

b32
ambulator_castra_ad_mercem (
    constans AmbulatorCastra* a)
{
    redde a->valet && a->proxima != ZEPHYRUM
        && a->mercatura.ad_mercem != MERCATURA_NULLA;
}

b32
ambulator_castra_emere (
           AmbulatorCastra* a,
                  Peculium* peculium,
    constans PeculiumMores* mores,
                       s32* vita,
                       s32  plena,
                       b32* emptum)
{
    b32 nova;

    *emptum = FALSUM;
    si (!ambulator_castra_ad_mercem(a))
    {
        redde FALSUM;
    }
    *emptum = mercatura_emere(&a->mercatura, peculium, mores, vita,
        plena);
    si (*emptum)
    {
        _tabernae_locus(a, a->proxima, &nova)->taberna =
            a->mercatura.taberna;
    }
    redde VERUM;
}

b32
ambulator_castra_gradui (
           AmbulatorCastra* a,
         constans Peculium* peculium,
    constans PeculiumMores* mores,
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
        _tabernam_aperire(a, c, peculium, mores);
        mercator_actum_renovare(&a->mercator,
            mercatura_venditae(&a->mercatura), a->mundi);
    }
    (vacuum)mercatura_gradui(&a->mercatura, a->loca, x, z, secundae);
    _in_mundum(c, RES[RES_MERCATOR].x, RES[RES_MERCATOR].z, &m_x, &m_z);
    petitum = (f32)atan2((f64)(x - m_x), (f64)(z - m_z)) - _angulus(c);
    petitum = petitum > PI ? petitum - 2.0f * PI
        : petitum < -PI ? petitum + 2.0f * PI : petitum;
    mercator_actum_gradui(&a->mercator, (f32)sqrt((f64)((x - m_x)
        * (x - m_x) + (z - m_z) * (z - m_z))), petitum,
        mercatura_venditae(&a->mercatura), a->mundi);
    redde VERUM;
}

vacuum
ambulator_castra_sermo (
    constans AmbulatorCastra* a,
           constans Peculium* peculium,
      constans PeculiumMores* mores,
                 SermoStatus* status)
{
    constans Castra* c = a->valet && a->proxima != ZEPHYRUM
        ? castra_proxima(&a->index, a->persona_x, a->persona_z)
        : NIHIL;
                f32 d_x;
                f32 d_z;

    memset(status, ZEPHYRUM, magnitudo(*status));
    si (!c || c->semen != a->proxima)
    {
        redde;
    }
    _in_mundum(c, RES[RES_MERCATOR].x, RES[RES_MERCATOR].z,
        &status->caput.x, &status->caput.z);
    d_x = a->persona_x - status->caput.x;
    d_z = a->persona_z - status->caput.z;
    status->caput.y    = terrenum_altitudo(a->regio, status->caput.x,
        status->caput.z) + CAPUT_Y;
    status->locus      = c->semen;
    status->distantia  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    status->nummi      = peculium->nummi;
    status->venditae   = mercatura_venditae(&a->mercatura);
    si (a->mercatura.ad_mercem != MERCATURA_NULLA)
    {
        status->ad_mercem  = VERUM;
        status->merx       = a->mercatura.taberna.merx[
            a->mercatura.ad_mercem];
        status->pretium    = mores->pretium[status->merx];
    }
}

/* mensa et, si castra proxima sunt, merx eius nondum vendita */
interior vacuum
_mensam_locare (
    constans AmbulatorCastra* a,
             constans Castra* c,
                         i32  k,
               StatuaLocatae* index,
                         f32  x,
                         f32  y,
                         f32  z)
{
                      f32  basis  = _angulus(c);
         constans Taberna* t      = &a->mercatura.taberna;
              PeculiumRes  res;
    constans FormaLocanda* forma;
                      b32  stat = FALSUM;

    forma_locanda_addere(index, &a->merces.mensa, x, y, z, basis);
    si (c->semen != a->proxima || t->vendita[k])
    {
        redde;
    }
    res    = t->merx[k];
    forma  = merces_pictura_forma(&a->merces, res);
    si (!forma && a->bestiae)
    {
        forma  = &a->bestiae[res - PECULIUM_ASSECLA];
        stat   = a->vivunt && a->vivunt[res - PECULIUM_ASSECLA];
    }
    si (forma)
    {
        /* quae pendent, humilius quam super tapete */
        mercem_locare(index, forma, stat, a->mercatura.ad_mercem
            == (s32)k, k, x, y + (stat ? MERCIUM_MENSA_ALTUM : 0.0f), z,
            basis, a->mundi);
    }
}

i32
ambulator_castra_foci (
    constans AmbulatorCastra* a,
                         f32  loci[][III],
                         i32  maximum)
{
    i32 n = ZEPHYRUM;
    i32 k;

    si (!a || !a->valet || !a->regio || !loci)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < CASTRA_VICINA && n < maximum; k++)
    {
        constans Castra* c = &a->index.cellae[k].castra;

        si (   !a->index.cellae[k].adsunt
            || !_propinqua(c, a->persona_x, a->persona_z, MOVENTUR))
        {
            perge;
        }
        _in_mundum(c, RES[RES_FOCUS].x, RES[RES_FOCUS].z,
            &loci[n][ZEPHYRUM], &loci[n][II]);
        loci[n][I] = terrenum_altitudo(a->regio, loci[n][ZEPHYRUM],
            loci[n][II]);
        n++;
    }
    redde n;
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
                casus RES_CISTA:
                    forma_locanda_addere(index, &a->mercator.cista, x,
                        y - 0.04f, z, _angulus(c) + 0.35f);
                    frange;
                ordinarius:
                    _mensam_locare(a, c, j - RES_MERX, index, x, y, z);
                    frange;
            }
        }
    }
}

interior vacuum
_lineam_pingere (
               Mandata* md,
                   s32  x,
                   s32  y,
    constans character* textus,
          ColorMandati  color)
{
    Fines f;

    f.x         = x;
    f.y         = y;
    f.latitudo  = (s32)strlen(textus) * SIGNI_LITTERA + VIII;
    f.altitudo  = SIGNI_LINEA + II;
    mandata_rectangulum(md, f, figura_color_thematis(COLOR_BACKGROUND),
        VERUM);
    mandata_textus(md, x + IV, y + III, chorda_ex_literis(textus,
        md->piscina), ZEPHYRUM, color);
}

vacuum
ambulator_nummos_pingere (
    constans Peculium* peculium,
              Mandata* md,
                  s32  x,
                  s32  y,
                  s32  latitudo)
{
    character linea[XXXII];

    sprintf(linea, "%d %s", peculium->nummi,
        peculium_nummi_titulus(peculium->nummi));
    _lineam_pingere(md, x + latitudo - (s32)strlen(linea)
        * SIGNI_LITTERA - XVIII, y + XL, linea,
        figura_color_thematis(COLOR_TEXT));
}

b32
ambulator_castra_pingere (
    constans AmbulatorCastra* a,
           constans Peculium* peculium,
      constans PeculiumMores* mores,
                     Mandata* md,
                         s32  x,
                         s32  y,
                         s32  latitudo,
                         s32  altitudo,
          constans character* bulla)
{
      hic_manens constans i32 COLORES[] = {
        COLOR_TEXT, COLOR_TEXT, COLOR_TEXT, COLOR_TEXT
    };
     constans Castra* c = a->valet ? castra_proxima(&a->index,
         a->persona_x, a->persona_z) : NIHIL;
     MercaturaTextus t;
           character linea[MERCATURAE_LITTERAE + XXXII];
                 i32 lineae;
                 i32 k;

    si (   !c || a->proxima != c->semen
        || !_propinqua(c, a->persona_x, a->persona_z, EMPTURUS))
    {
        redde FALSUM;
    }
    ambulator_nummos_pingere(peculium, md, x, bulla ? y
        : y + AMBULATOR_NUMMI_SUB_BULLIS, latitudo);
    lineae = mercatura_textus(&a->mercatura, peculium, mores, &t);
    per (k = ZEPHYRUM; k < lineae; k++)
    {
        si (k == I && bulla)
        {
            sprintf(linea, "%s. %s Buy", t.lineae[k], bulla);
        }
        alioquin
        {
            strcpy(linea, t.lineae[k]);
        }
        _lineam_pingere(md, x + (latitudo - (s32)strlen(linea)
            * SIGNI_LITTERA) / II, y + altitudo - altitudo / IV
            + (s32)k * (SIGNI_LINEA + II), linea,
            figura_color_thematis(COLORES[t.colores[k]]));
    }
    redde VERUM;
}
