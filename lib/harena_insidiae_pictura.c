/* harena_insidiae_pictura.c - vide harena_insidiae_pictura.h */

#include "harena_insidiae_pictura.h"
#include "harena_lateris_formae.h"
#include "partes_hypogei.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "tabula_pixelorum.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI              3.14159265f
#define TEGULA          12.0f
#define TEGULAE_X       III
#define TEGULAE_Z       II
#define MURI_LATUS      6.0f
#define MURI_X          VI
#define MURI_Z          IV
#define VARIAE          III
#define SAXI_CRASSUM    0.42f
#define NASCENDI_GRADUS X
#define FLAMMARUM       XVI
#define FLAMMAE_GRADUS  XVIII
#define FLAMMAE_FORMAE  V
#define UNDAE_ORAE      II
#define UNDAE_PARTES    LXXII
#define NUMERI_GRADUS   CL        /* catena finita adhuc nuntiatur */
#define FLAVUS          RGB(CCLV, CCXX, CXX)
#define ALBUS           RGB(CCL, CCL, CCXL)
#define CAERULEUS       RGB(CXXX, CCX, CCLV)
#define PALLIDUS        RGB(CXL, CL, CLXX)
#define UMBRA           RGB(X, XIV, XX)

nomen enumeratio {
    SAXUM_QUIETUM = ZEPHYRUM,
    SAXUM_NEXUM,                  /* in catena longissima */
    SAXUM_CAPUT,                  /* hinc incipe */
    SAXUM_TACTUM,
    SAXUM_PETITUM,                /* id quod in manu est hoc aget */
    SAXI_VARIA
} SaxiForma;

nomen enumeratio {
    FILUM_ARDENS = ZEPHYRUM,
    FILUM_NEXUM,
    FILUM_PETITUM,
    FILUM_PLACIDUM,               /* stat, sed ad nihil pertinet */
    FILI_VARIA
} FiliForma;

nomen structura {
    f32 x;
    f32 z;
    i32 gradus;                   /* residui; 0: vacat */
} Flamma;

/* in tabula scripturae */
nomen structura {
    s32 laeva;
    s32 summa;
    s32 dextra;
    s32 ima;
} Fines;

structura HarenaInsidiarumPictura {
                    Piscina* piscina;
    constans HarenaInsidiae* h;
                HarenaForma  solum[VARIAE];
                HarenaForma  muri[VARIAE];
                HarenaForma  columna;
                HarenaForma  lucerna;
                HarenaForma  saxa[SAXI_VARIA];
                HarenaForma  dolia[SAXI_VARIA];
                HarenaForma  palus;
                HarenaForma  filum[FILI_VARIA];
                HarenaForma  linea[FILI_VARIA];     /* per solum */
                HarenaForma  cistae[SAXI_VARIA];
                HarenaForma  futura[II][INSIDIARUM_GENERA]; /* negata,
                                                             * apta */
                HarenaForma orbis;         /* radius I */
                HarenaForma limes;         /* quo saxum cadat */
                HarenaForma scintilla;
                HarenaForma flammae[FLAMMAE_FORMAE];
                HarenaForma unda;
                HarenaForma umbra;         /* sub lusore invisus */
                        i32 aetas[INSIDIAE_MAXIMAE];
                     Flamma ardentes[FLAMMARUM];
                        i32 proxima;
                        i32 passus;
                        f32 unda_prior;
                        i32 nuntius;       /* gradus residui */
                        i32 pulsus;        /* numerus modo crevit */
                        i32 nexus_visus;
                        b32 invisus;
                        f32 lusor_x;
                        f32 lusor_z;
                        f32 lusor_prior_x;
                        f32 lusor_prior_z;
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}


/* ==================================================
 * Formae
 * ================================================== */

interior b32
_partem (
    HarenaInsidiarumPictura* p,
                PartisForma  f,
                HarenaForma* forma)
{
    Statua* statua = partes_hypogei_struere(p->piscina,
        PARTES_CELLA, &f);

    si (!statua)
    {
        redde FALSUM;
    }
    forma->statua    = statua;
    forma->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        p->piscina, statua->nodorum * magnitudo(StereometriaMatrix),
        VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

interior b32
_aulam_struere (
    HarenaInsidiarumPictura* p)
{
    PartisForma f;
            i32 k;

    per (k = ZEPHYRUM; k < VARIAE; k++)
    {
        f            = partes_hypogei_forma(PARS_SOLUM);
        f.longitudo  = (i32)(TEGULA * 4.0f);
        f.latitudo   = (i32)(TEGULA * 4.0f);
        f.varietas   = k;
        si (!_partem(p, f, &p->solum[k]))
        {
            redde FALSUM;
        }
        f            = partes_hypogei_forma(PARS_MURUS);
        f.longitudo  = (i32)(MURI_LATUS * 4.0f);
        f.varietas   = k;
        si (!_partem(p, f, &p->muri[k]))
        {
            redde FALSUM;
        }
    }
    redde _partem(p, partes_hypogei_forma(PARS_COLUMNA), &p->columna)
        && harena_formam_lucernae(p->piscina, &p->lucerna, VERUM);
}

interior vacuum
_anulum (
    StatuaStructor* s,
               s32  materia,
               f32  intus,
               f32  extra,
               f32  y)
{
    i32 k;

    per (k = ZEPHYRUM; k < XLVIII; k++)
    {
        f32 a   = 2.0f * PI * (f32)k / 48.0f;
        f32 b   = 2.0f * PI * ((f32)k + 1.0f) / 48.0f;
        f32 ca  = (f32)cos((f64)a);
        f32 sa  = (f32)sin((f64)a);
        f32 cb  = (f32)cos((f64)b);
        f32 sb  = (f32)sin((f64)b);

        statua_structor_triangulum(s, materia, _v(ca * intus, y, sa
            * intus), _v(ca * extra, y, sa * extra), _v(cb * extra, y,
            sb * extra), _v(0.0f, y - 5.0f, 0.0f), NIHIL);
        statua_structor_triangulum(s, materia, _v(ca * intus, y, sa
            * intus), _v(cb * extra, y, sb * extra), _v(cb * intus, y,
            sb * intus), _v(0.0f, y - 5.0f, 0.0f), NIHIL);
    }
}

/* color lucis cuiusque formae */
hic_manens constans f32 LUCES[SAXI_VARIA][III] = {
    { 84.0f, 92.0f, 108.0f }, { 96.0f, 226.0f, 255.0f },
    { 255.0f, 206.0f, 88.0f }, { 255.0f, 132.0f, 60.0f },
    { 176.0f, 255.0f, 84.0f }
};

/* saxum: frons et tergum ad z, latum secundum x, in fronte utraque
 * signum quod lucet */
interior b32
_saxum_struere (
    HarenaInsidiarumPictura* p,
                        i32  forma)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lapis;
               s32  margo;
               s32  lux;
               i32  k;
               f32  w = INSIDIAE_SAXUM_LATUM;
               f32  h = INSIDIAE_SAXUM_ALTUM;

    si (!s)
    {
        redde FALSUM;
    }
    lapis = statua_structor_materia(s, 150.0f, 152.0f, 164.0f, FALSUM);
    margo = statua_structor_materia(s, 108.0f, 110.0f, 126.0f, FALSUM);
    lux   = statua_structor_materia(s, LUCES[forma][ZEPHYRUM],
        LUCES[forma][I], LUCES[forma][II], FALSUM);
    statua_structor_capsa(s, margo, _v(0.0f, 0.0f, 0.0f), _v(w, 0.22f,
        SAXI_CRASSUM));
    statua_structor_capsa(s, lapis, _v(0.0f, 0.22f, 0.0f), _v(w * 0.9f,
        h - 0.4f, SAXI_CRASSUM * 0.82f));
    statua_structor_capsa(s, margo, _v(0.0f, h - 0.18f, 0.0f), _v(w,
        0.18f, SAXI_CRASSUM));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 z = (k ? 0.43f : -0.43f) * SAXI_CRASSUM;

        statua_structor_capsa(s, lux, _v(0.0f, 0.5f, z), _v(0.16f, 1.0f,
            0.05f));
        statua_structor_capsa(s, lux, _v(0.0f, 1.12f, z), _v(0.56f,
            0.16f, 0.05f));
    }
    /* desuper quoque videtur */
    statua_structor_capsa(s, lux, _v(0.0f, h - 0.02f, 0.0f), _v(w
        * 0.6f, 0.04f, 0.14f));
    redde harena_formam_finire(p->piscina, s, &p->saxa[forma],
        forma == SAXUM_QUIETUM ? -I : lux);
}

interior b32
_dolium_struere (
    HarenaInsidiarumPictura* p,
                        i32  forma)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lignum;
               s32  ferrum;
               s32  lux;
               f32  r = 0.52f;

    si (!s)
    {
        redde FALSUM;
    }
    lignum = statua_structor_materia(s, forma == SAXUM_TACTUM ? 255.0f
        : 196.0f, forma == SAXUM_TACTUM ? 120.0f : 62.0f, 48.0f,
        FALSUM);
    ferrum = statua_structor_materia(s, 62.0f, 60.0f, 72.0f, FALSUM);
    lux    = statua_structor_materia(s, LUCES[forma][ZEPHYRUM],
        LUCES[forma][I], LUCES[forma][II], FALSUM);
    statua_structor_tubus(s, lignum, _v(0.0f, 0.0f, 0.0f), r * 0.86f,
        _v(0.0f, 0.5f, 0.0f), r, XII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, lignum, _v(0.0f, 0.5f, 0.0f), r,
        _v(0.0f, 1.0f, 0.0f), r * 0.86f, XII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, ferrum, _v(0.0f, 0.16f, 0.0f), r * 0.98f,
        _v(0.0f, 0.28f, 0.0f), r * 1.01f, XII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, ferrum, _v(0.0f, 0.72f, 0.0f), r * 1.01f,
        _v(0.0f, 0.84f, 0.0f), r * 0.98f, XII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, lux, _v(0.0f, 1.0f, 0.0f), r * 0.5f,
        _v(0.0f, 1.05f, 0.0f), r * 0.5f, XII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, ferrum, _v(0.0f, 1.05f, 0.0f), 0.05f,
        _v(0.08f, 1.32f, 0.0f), 0.04f, V, 0.0f, 1.0f, VERUM);
    statua_structor_gleba(s, lux, _v(0.09f, 1.36f, 0.0f), _v(0.1f, 0.1f,
        0.1f), 0.0f, I);
    redde harena_formam_finire(p->piscina, s, &p->dolia[forma],
        forma == SAXUM_QUIETUM ? -I : lux);
}

/* cista rubra cum manubrio: percussa lineam accendit */
interior b32
_cistam_struere (
    HarenaInsidiarumPictura* p,
                        i32  forma)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  rubra;
               s32  ferrum;
               s32  lux;

    si (!s)
    {
        redde FALSUM;
    }
    rubra   = statua_structor_materia(s, 214.0f, 54.0f, 46.0f, FALSUM);
    ferrum  = statua_structor_materia(s, 62.0f, 60.0f, 72.0f, FALSUM);
    lux    = statua_structor_materia(s, LUCES[forma][ZEPHYRUM],
        LUCES[forma][I], LUCES[forma][II], FALSUM);
    statua_structor_capsa(s, rubra, _v(0.0f, 0.0f, 0.0f), _v(0.84f,
        0.56f, 0.62f));
    statua_structor_capsa(s, ferrum, _v(0.0f, 0.56f, 0.0f), _v(0.9f,
        0.08f, 0.68f));
    statua_structor_capsa(s, ferrum, _v(0.0f, 0.64f, 0.0f), _v(0.1f,
        0.42f, 0.1f));
    statua_structor_capsa(s, lux, _v(0.0f, 1.02f, 0.0f), _v(0.74f,
        0.14f, 0.16f));
    redde harena_formam_finire(p->piscina, s, &p->cistae[forma],
        forma == SAXUM_QUIETUM ? -I : lux);
}

/* simulacra eius quod in manu est: apta pallent, negata rubent */
interior b32
_futura_struere (
    HarenaInsidiarumPictura* p)
{
    constans HarenaForma* origines[INSIDIARUM_GENERA];
                     i32  j;
                     i32  k;

    origines[INSIDIA_SAXUM]   = &p->saxa[SAXUM_QUIETUM];
    origines[INSIDIA_DOLIUM]  = &p->dolia[SAXUM_QUIETUM];
    origines[INSIDIA_FUNIS]   = &p->palus;
    origines[INSIDIA_LINEA]   = &p->cistae[SAXUM_QUIETUM];
    per (j = ZEPHYRUM; j < II; j++)
    {
        per (k = ZEPHYRUM; k < INSIDIARUM_GENERA; k++)
        {
            p->futura[j][k]         = *origines[k];
            p->futura[j][k].statua  = harena_statuam_tingere(p->piscina,
                origines[k]->statua, j ? 0.6f : 1.0f, j ? 1.0f : 0.15f,
                j ? 0.55f : 0.12f, 0.72f, FALSUM);
            si (!p->futura[j][k].statua)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* fines spatii: orbis et limes saxi, in solo */
interior b32
_fines_struere (
    HarenaInsidiarumPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lux;
               f32  l = INSIDIAE_SAXUM_ALTUM + 0.35f;
               f32  w = 0.85f;

    si (!s)
    {
        redde FALSUM;
    }
    lux = statua_structor_materia(s, LUCES[SAXUM_PETITUM][ZEPHYRUM],
        LUCES[SAXUM_PETITUM][I], LUCES[SAXUM_PETITUM][II], FALSUM);
    _anulum(s, lux, 0.95f, 1.0f, 0.06f);
    si (!harena_formam_finire(p->piscina, s, &p->orbis, lux))
    {
        redde FALSUM;
    }
    s = statua_structor_creare(p->piscina);
    si (!s)
    {
        redde FALSUM;
    }
    lux = statua_structor_materia(s, LUCES[SAXUM_PETITUM][ZEPHYRUM],
        LUCES[SAXUM_PETITUM][I], LUCES[SAXUM_PETITUM][II], FALSUM);
    statua_structor_capsa(s, lux, _v(-w, 0.03f, 0.0f), _v(0.08f, 0.04f,
        l * 2.0f));
    statua_structor_capsa(s, lux, _v(w, 0.03f, 0.0f), _v(0.08f, 0.04f,
        l * 2.0f));
    statua_structor_capsa(s, lux, _v(0.0f, 0.03f, l), _v(w * 2.0f
        + 0.08f, 0.04f, 0.08f));
    statua_structor_capsa(s, lux, _v(0.0f, 0.03f, -l), _v(w * 2.0f
        + 0.08f, 0.04f, 0.08f));
    redde harena_formam_finire(p->piscina, s, &p->limes, lux);
}

interior b32
_res_struere (
    HarenaInsidiarumPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lignum;
               s32  lux;
               i32  k;

    si (!s)
    {
        redde FALSUM;
    }
    lignum = statua_structor_materia(s, 132.0f, 96.0f, 62.0f, FALSUM);
    statua_structor_tubus(s, lignum, _v(0.0f, 0.0f, 0.0f), 0.11f,
        _v(0.0f, 0.62f, 0.0f), 0.08f, VI, 0.0f, 1.0f, VERUM);
    si (!harena_formam_finire(p->piscina, s, &p->palus, -I))
    {
        redde FALSUM;
    }
    /* longitudinis I secundum z; ad funem aut lineam extenduntur */
    per (k = ZEPHYRUM; k < FILI_VARIA * II; k++)
    {
        hic_manens constans i32 COLORES[FILI_VARIA] = { SAXUM_TACTUM,
            SAXUM_NEXUM, SAXUM_PETITUM, SAXUM_QUIETUM };
        hic_manens constans f32 PALLOR[III] = { 206.0f, 202.0f,
            186.0f };
        constans f32* color = k % FILI_VARIA == FILUM_PLACIDUM ? PALLOR
            : LUCES[COLORES[k % FILI_VARIA]];
                 b32 humi  = k >= FILI_VARIA;

        s    = statua_structor_creare(p->piscina);
        lux  = statua_structor_materia(s, color[ZEPHYRUM], color[I],
            color[II], FALSUM);
        statua_structor_capsa(s, lux, _v(0.0f, humi ? 0.03f : 0.4f,
            0.5f), _v(humi ? 0.1f : 0.06f, 0.06f, 1.0f));
        si (!harena_formam_finire(p->piscina, s, humi
            ? &p->linea[k % FILI_VARIA] : &p->filum[k], lux))
        {
            redde FALSUM;
        }
    }
    s    = statua_structor_creare(p->piscina);
    lux  = statua_structor_materia(s, 255.0f, 244.0f, 190.0f, FALSUM);
    statua_structor_gleba(s, lux, _v(0.0f, 0.43f, 0.0f), _v(0.24f,
        0.24f, 0.24f), 0.1f, II);
    si (!harena_formam_finire(p->piscina, s, &p->scintilla, lux))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < FLAMMAE_FORMAE; k++)
    {
        f32 t = ((f32)k + 1.0f) / (f32)FLAMMAE_FORMAE;

        s    = statua_structor_creare(p->piscina);
        lux  = statua_structor_materia(s, 255.0f, 226.0f - 90.0f * t,
            150.0f - 110.0f * t, FALSUM);
        _anulum(s, lux, INSIDIAE_DOLII_RADIUS * t * 0.84f,
            INSIDIAE_DOLII_RADIUS * t, 0.09f);
        si (k < III)
        {
            statua_structor_gleba(s, lux, _v(0.0f, 0.5f, 0.0f), _v(0.7f
                + 0.6f * (f32)k, 0.6f + 0.45f * (f32)k, 0.7f + 0.6f
                * (f32)k), 0.16f, k + V);
        }
        si (!harena_formam_finire(p->piscina, s, &p->flammae[k], lux))
        {
            redde FALSUM;
        }
    }
    s    = statua_structor_creare(p->piscina);
    lux  = statua_structor_materia(s, 255.0f, 226.0f, 140.0f, FALSUM);
    /* pars muri lucentis: longitudo, altitudo, crassitudo I */
    statua_structor_capsa(s, lux, _v(0.0f, 0.0f, 0.0f), _v(1.0f, 1.0f,
        1.0f));
    si (!harena_formam_finire(p->piscina, s, &p->unda, lux))
    {
        redde FALSUM;
    }
    s    = statua_structor_creare(p->piscina);
    lux  = statua_structor_materia(s, 120.0f, 200.0f, 255.0f, FALSUM);
    _anulum(s, lux, 0.52f, 0.62f, 0.05f);
    redde harena_formam_finire(p->piscina, s, &p->umbra, lux);
}

HarenaInsidiarumPictura*
harena_insidiarum_pictura_creare (
                    Piscina* piscina,
    constans HarenaInsidiae* h)
{
    HarenaInsidiarumPictura* p = (HarenaInsidiarumPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);
                        i32 k;

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina  = piscina;
    p->h        = h;
    per (k = ZEPHYRUM; k < SAXI_VARIA; k++)
    {
        si (   !_saxum_struere(p, k) || !_dolium_struere(p, k)
            || !_cistam_struere(p, k))
        {
            redde NIHIL;
        }
    }
    redde _aulam_struere(p) && _res_struere(p) && _futura_struere(p)
        && _fines_struere(p) ? p : NIHIL;
}


/* ==================================================
 * Locatio
 * ================================================== */

interior vacuum
_locare (
           StatuaLocatae* index,
    constans HarenaForma* forma,
      StereometriaMatrix  locatio)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = locatio;
    (vacuum)statua_locatae_addere(index, &l);
}

/* loco, gyro et scala */
interior StereometriaMatrix
_trs (
    f32 x,
    f32 y,
    f32 z,
    f32 gyrus,
    f32 s_x,
    f32 s_y,
    f32 s_z)
{
    redde stereometria_multiplicare(stereometria_multiplicare(
        stereometria_translatio(_v(x, y, z)),
        stereometria_rotatio_y(gyrus)),
        stereometria_ex_trs(_v(0.0f, 0.0f, 0.0f),
        stereometria_quaternio_identitas(), _v(s_x, s_y, s_z)));
}

/* res modo posita e solo salit et paulo ultra crescit */
interior f32
_statura (
    i32 aetas)
{
    f32 t = (f32)aetas / (f32)NASCENDI_GRADUS;

    redde t >= 1.0f ? 1.0f : (f32)sin((f64)(t * PI * 0.62f)) * 1.08f;
}

interior vacuum
_aulam_locare (
    HarenaInsidiarumPictura* p,
              StatuaLocatae* index)
{
    f32 ad_x;
    f32 ad_z;
    i32 j;
    i32 k;

    harena_directio_mundi(0.0f, 1.0f, &ad_x, &ad_z);
    per (j = ZEPHYRUM; j < TEGULAE_Z; j++)
    {
        per (k = ZEPHYRUM; k < TEGULAE_X; k++)
        {
            harena_formam_locare(index, &p->solum[(j + k) % VARIAE],
                ((f32)k - 1.0f) * TEGULA, 0.0f, ((f32)j - 0.5f)
                * TEGULA, 0.0f);
        }
    }
    /* muri solum remotiores: propiores conclave tegerent */
    per (k = ZEPHYRUM; k < MURI_X; k++)
    {
        f32 x = ((f32)k - 2.5f) * MURI_LATUS;

        harena_formam_locare(index, &p->muri[k % VARIAE], x, 0.0f,
            ad_z > 0.0f ? HARENA_INSIDIARUM_PROFUNDITAS * 0.5f + 0.5f
            : -HARENA_INSIDIARUM_PROFUNDITAS * 0.5f - 0.5f,
            ad_z > 0.0f ? PI : 0.0f);
    }
    per (k = ZEPHYRUM; k < MURI_Z; k++)
    {
        f32 z = ((f32)k - 1.5f) * MURI_LATUS;

        harena_formam_locare(index, &p->muri[(k + I) % VARIAE],
            ad_x > 0.0f ? HARENA_INSIDIARUM_LATITUDO * 0.5f + 0.5f
            : -HARENA_INSIDIARUM_LATITUDO * 0.5f - 0.5f, 0.0f, z,
            ad_x > 0.0f ? -PI * 0.5f : PI * 0.5f);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = (k % II ? 0.5f : -0.5f) * HARENA_INSIDIARUM_LATITUDO;
        f32 z = (k / II ? 0.5f : -0.5f) * HARENA_INSIDIARUM_PROFUNDITAS;

        harena_formam_locare(index, &p->lucerna, x * 0.965f, 0.0f, z
            * 0.95f, 0.0f);
        si (x * ad_x + z * ad_z > 0.0f)
        {
            harena_formam_locare(index, &p->columna, x * 0.33f, 0.0f,
                (ad_z > 0.0f ? 0.5f : -0.5f)
                * HARENA_INSIDIARUM_PROFUNDITAS, 0.0f);
        }
    }
}

interior vacuum
_saxum_locare (
    HarenaInsidiarumPictura* p,
              StatuaLocatae* index,
           constans Insidia* s,
                  SaxiForma  forma,
                        f32  statura,
                        f32  pars)
{
    f32 angulus = s->angulus_prior + (s->angulus - s->angulus_prior)
        * pars;
    f32 signum = s->casus_x * s->axis_x + s->casus_z * s->axis_z < 0.0f
        ? -1.0f : 1.0f;
                   f32 ora              = signum * SAXI_CRASSUM * 0.5f;
    StereometriaMatrix m = _trs(s->x, 0.0f, s->z, (f32)atan2(
        (f64)s->axis_x, (f64)s->axis_z), statura, statura, statura);

    si (angulus > 0.0f)
    {
        /* circa oram imam quo cadit */
        m = stereometria_multiplicare(m, stereometria_translatio(
            _v(0.0f, 0.0f, ora)));
        m = stereometria_multiplicare(m, stereometria_rotatio_x(signum
            * angulus));
        m = stereometria_multiplicare(m, stereometria_translatio(
            _v(0.0f, 0.0f, -ora)));
    }
    _locare(index, &p->saxa[forma], m);
}

interior vacuum
_filum_locare (
              StatuaLocatae* index,
       constans HarenaForma* forma,
                        f32  x,
                        f32  z,
                        f32  ad_x,
                        f32  ad_z)
{
    f32 l = (f32)sqrt((f64)((ad_x - x) * (ad_x - x) + (ad_z - z)
        * (ad_z - z)));

    si (l > 0.05f)
    {
        _locare(index, forma, _trs(x, 0.0f, z, (f32)atan2(
            (f64)(ad_x - x), (f64)(ad_z - z)), 1.0f, 1.0f, l));
    }
}

/* funis ardens ab ictu ad palos: scintillae duae currunt, filum retro
 * iam deest */
interior vacuum
_funem_locare (
    HarenaInsidiarumPictura* p,
              StatuaLocatae* index,
           constans Insidia* s,
                        i32  forma,
                        f32  statura)
{
    f32 filum_x = s->ad_x - s->x;
    f32 filum_z = s->ad_z - s->z;
    f32 l      = (f32)sqrt((f64)(filum_x * filum_x
        + filum_z * filum_z));
    f32 cursus  = l > 0.01f ? s->cursus / l : 1.0f;
    f32 a       = s->rupta - cursus;
    f32 b       = s->rupta + cursus;

    _locare(index, &p->palus, _trs(s->x, 0.0f, s->z, 0.0f, statura,
        statura, statura));
    _locare(index, &p->palus, _trs(s->ad_x, 0.0f, s->ad_z, 0.0f,
        statura, statura, statura));
    si (s->status == INSIDIA_STAT)
    {
        _filum_locare(index, &p->filum[forma], s->x, s->z,
            s->ad_x, s->ad_z);
        redde;
    }
    si (s->status != INSIDIA_AGIT)
    {
        redde;
    }
    si (a > 0.0f)
    {
        _filum_locare(index, p->filum, s->x, s->z,
            s->x + filum_x * a,
            s->z + filum_z * a);
        harena_formam_locare(index, &p->scintilla, s->x + filum_x * a,
            0.0f,
            s->z + filum_z * a, 0.0f);
    }
    si (b < 1.0f)
    {
        _filum_locare(index, p->filum, s->x + filum_x * b,
            s->z + filum_z * b,
            s->ad_x, s->ad_z);
        harena_formam_locare(index, &p->scintilla, s->x + filum_x * b,
            0.0f,
            s->z + filum_z * b, 0.0f);
    }
}

interior i32
_filum (
    SaxiForma forma)
{
    redde forma == SAXUM_PETITUM ? FILUM_PETITUM : forma == SAXUM_CAPUT
        || forma == SAXUM_NEXUM ? FILUM_NEXUM : forma == SAXUM_TACTUM
        ? FILUM_ARDENS : FILUM_PLACIDUM;
}

/* cista et linea ad metam; flamma currente retro iam deest */
interior vacuum
_lineam_locare (
    HarenaInsidiarumPictura* p,
              StatuaLocatae* index,
           constans Insidia* s,
                  SaxiForma  forma,
                        f32  statura)
{
    f32 x      = s->ad_x - s->x;
    f32 z      = s->ad_z - s->z;
    f32 l      = (f32)sqrt((f64)(x * x + z * z));
    f32 pars   = l > 0.01f ? s->cursus / l : 1.0f;
    f32 gyrus  = (f32)atan2((f64)x, (f64)z);

    _locare(index, &p->cistae[forma], _trs(s->x, 0.0f, s->z, gyrus,
        statura, statura * (s->status == INSIDIA_STAT ? 1.0f : 0.8f),
        statura));
    si (s->status == INSIDIA_IACET || pars >= 1.0f)
    {
        redde;
    }
    _filum_locare(index, &p->linea[_filum(forma)], s->x + x * pars, s->z
        + z * pars, s->ad_x, s->ad_z);
    si (s->status == INSIDIA_AGIT)
    {
        harena_formam_locare(index, &p->scintilla, s->x + x * pars,
            0.0f, s->z + z * pars, 0.0f);
    }
}

interior vacuum
_orbem_locare (
    HarenaInsidiarumPictura* p,
              StatuaLocatae* index,
                        f32  x,
                        f32  z,
                        f32  radius)
{
    _locare(index, &p->orbis, _trs(x, 0.0f, z, 0.0f, radius, 1.0f,
        radius));
}

/* quod in manu est ibi ubi poneretur, et quo usque ageret */
interior vacuum
_propositum_locare (
    HarenaInsidiarumPictura* p,
              StatuaLocatae* index)
{
    constans HarenaInsidiaePropositum* q = &p->h->propositum;
                     constans Insidia* s = &q->res;
                 constans HarenaForma* forma =
                     &p->futura[q->licet ? I : ZEPHYRUM][s->genus];
                                  f32 gyrus = (f32)atan2(
                                      (f64)s->axis_x, (f64)s->axis_z);

    si (!q->adest || !q->cistae_locus)
    {
        redde;
    }
    si (s->genus == INSIDIA_LINEA)
    {
        gyrus = (f32)atan2((f64)(s->ad_x - s->x), (f64)(s->ad_z
            - s->z));
        _filum_locare(index, &p->linea[q->licet ? FILUM_PETITUM
            : FILUM_ARDENS], s->x, s->z, s->ad_x, s->ad_z);
    }
    _locare(index, forma, _trs(s->x, 0.0f, s->z, gyrus, 1.0f, 1.0f,
        1.0f));
    si (s->genus == INSIDIA_FUNIS)
    {
        _locare(index, forma, _trs(s->ad_x, 0.0f, s->ad_z, gyrus, 1.0f,
            1.0f, 1.0f));
        _filum_locare(index, &p->filum[q->licet ? FILUM_PETITUM
            : FILUM_ARDENS], s->x, s->z, s->ad_x, s->ad_z);
    }
    si (!q->licet)
    {
        redde;
    }
    si (s->genus == INSIDIA_SAXUM)
    {
        _locare(index, &p->limes, _trs(s->x, 0.0f, s->z, gyrus, 1.0f,
            1.0f, 1.0f));
    }
    alioquin si (s->genus == INSIDIA_DOLIUM)
    {
        _orbem_locare(p, index, s->x, s->z, INSIDIAE_DOLII_RADIUS);
    }
    alioquin si (s->genus == INSIDIA_FUNIS)
    {
        _orbem_locare(p, index, s->x, s->z, INSIDIAE_PALI_RADIUS);
        _orbem_locare(p, index, s->ad_x, s->ad_z, INSIDIAE_PALI_RADIUS);
    }
}

/* murus lucis in orbem currens, intra conclave solum */
interior vacuum
_undam_locare (
    HarenaInsidiarumPictura* p,
              StatuaLocatae* index,
                        f32  radius,
                        f32  altitudo)
{
    f32 longitudo = 2.0f * PI * radius / (f32)UNDAE_PARTES * 1.06f;
    i32 k;

    per (k = ZEPHYRUM; k < UNDAE_PARTES; k++)
    {
        f32 a = 2.0f * PI * (f32)k / (f32)UNDAE_PARTES;
        f32 x = p->h->focus_x + radius * (f32)sin((f64)a);
        f32 z = p->h->focus_z + radius * (f32)cos((f64)a);

        si (   fabs((f64)x) < (f64)(HARENA_INSIDIARUM_LATITUDO * 0.5f)
            && fabs((f64)z) < (f64)(HARENA_INSIDIARUM_PROFUNDITAS
                * 0.5f))
        {
            _locare(index, &p->unda, _trs(x, 0.0f, z, a, longitudo,
                altitudo, 0.3f));
        }
    }
}

interior vacuum
_omnia_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    HarenaInsidiarumPictura* p = (HarenaInsidiarumPictura*)datum;
    constans HarenaInsidiae* h = p->h;
                        f32  pars = mundi / PUGNA_DT - (f32)p->passus
                            + 1.0f;
                        f32 lusor_x;
                        f32 lusor_z;
                        i32 k;

    pars = pars < 0.0f ? 0.0f : pars > 1.0f ? 1.0f : pars;
    lusor_x = p->lusor_prior_x + (p->lusor_x
        - p->lusor_prior_x) * pars;
    lusor_z = p->lusor_prior_z + (p->lusor_z
        - p->lusor_prior_z) * pars;
    _aulam_locare(p, index);
    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        constans Insidia* s        = &h->machina.singulae[k];
               SaxiForma  forma    = SAXUM_QUIETUM;
                     f32  statura  = _statura(p->aetas[k]);

        si (s->status == INSIDIA_ABEST)
        {
            perge;
        }
        si (s->status != INSIDIA_STAT)
        {
            forma = SAXUM_TACTUM;
        }
        alioquin si (   h->phasis == HARENA_INSIDIAE_STRUIT
                     && h->praevisa > I && h->nectitur[k])
        {
            forma = k == h->caput ? SAXUM_CAPUT : SAXUM_NEXUM;
        }
        si (   s->status == INSIDIA_STAT && h->propositum.adest
            && h->propositum.tactae[k])
        {
            forma = SAXUM_PETITUM;
        }
        si (   s->status == INSIDIA_STAT && h->propositum.adest
            && h->propositum.vicinae[k])
        {
            _orbem_locare(p, index, s->x, s->z, 0.85f);
        }
        si (s->genus == INSIDIA_SAXUM)
        {
            _saxum_locare(p, index, s, forma, statura, pars);
        }
        alioquin si (s->genus == INSIDIA_FUNIS)
        {
            _funem_locare(p, index, s, _filum(forma), statura);
        }
        alioquin si (s->genus == INSIDIA_LINEA)
        {
            _lineam_locare(p, index, s, forma, statura);
        }
        alioquin si (s->status != INSIDIA_IACET)
        {
            f32 tumor = s->status == INSIDIA_AGIT ? 1.0f + 0.03f
                * ((f32)s->gradus + pars) : 1.0f;

            _locare(index, &p->dolia[forma], _trs(s->x, 0.0f, s->z,
                0.0f, statura * tumor, statura * tumor, statura
                * tumor));
        }
    }
    _propositum_locare(p, index);
    per (k = ZEPHYRUM; k < FLAMMARUM; k++)
    {
        constans Flamma* f = &p->ardentes[k];

        si (f->gradus)
        {
            harena_formam_locare(index, &p->flammae[(FLAMMAE_GRADUS
                - f->gradus) * FLAMMAE_FORMAE / FLAMMAE_GRADUS], f->x,
                0.0f, f->z, 0.0f);
        }
    }
    si (h->phasis == HARENA_INSIDIAE_UNDA)
    {
        f32 r = p->unda_prior + (h->unda - p->unda_prior) * pars;

        per (k = ZEPHYRUM; k < UNDAE_ORAE; k++)
        {
            f32 q = r - (f32)k * 1.1f;

            si (q > 0.2f)
            {
                _undam_locare(p, index, q, k ? 0.25f : 0.8f);
            }
        }
    }
    si (h->invisus)
    {
        harena_formam_locare(index, &p->umbra, lusor_x, 0.0f, lusor_z,
            0.0f);
    }
}


/* ==================================================
 * Gradus
 * ================================================== */

vacuum
harena_insidiarum_picturam_incipere (
    HarenaInsidiarumPictura* p,
              HarenaPictura* pictura)
{
    memset(p->aetas, ZEPHYRUM, magnitudo(p->aetas));
    memset(p->ardentes, ZEPHYRUM, magnitudo(p->ardentes));
    p->nuntius      = ZEPHYRUM;
    p->pulsus       = ZEPHYRUM;
    p->nexus_visus  = ZEPHYRUM;
    p->invisus      = FALSUM;
    p->passus       = ZEPHYRUM;
    harena_picturam_locum_ponere(pictura, _omnia_locare, p);
    harena_picturam_spectrum_ponere(pictura, ZEPHYRUM, FALSUM);
    harena_picturae_focum_ponere(pictura, 0.0f, 0.0f, 0.0f);
}

interior vacuum
_eventus_pingere (
    HarenaInsidiarumPictura* p,
              HarenaPictura* pictura)
{
    constans HarenaInsidiae* h = p->h;
                        i32  k;

    per (k = ZEPHYRUM; k < h->machina.eventuum; k++)
    {
        constans InsidiaeEventus* e = &h->machina.eventus[k];
                constans Insidia* s = &h->machina.singulae[e->index];

        si (e->genus == INSIDIAE_EVENTUS_AGIT)
        {
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_SCINTILLAE,
                s->x, 1.4f, s->z, IV, 4.0f, 0.16f, 0.3f);
        }
        alioquin si (e->genus == INSIDIAE_EVENTUS_CECIDIT)
        {
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_PULVERIS,
                s->x + s->casus_x * 1.4f, 0.15f, s->z + s->casus_z
                * 1.4f, V, 3.2f, 0.5f, 0.55f);
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_LAPIDIS,
                s->x + s->casus_x * 1.7f, 0.2f, s->z + s->casus_z
                * 1.7f, III, 3.5f, 0.14f, 0.5f);
            harena_picturam_quatere(pictura, 0.05f + 0.004f
                * (f32)(e->ordo > XX ? XX : e->ordo));
        }
        alioquin
        {
            Flamma* f = &p->ardentes[p->proxima];

            p->proxima  = (p->proxima + I) % FLAMMARUM;
            f->x        = s->x;
            f->z        = s->z;
            f->gradus   = FLAMMAE_GRADUS;
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_FLAMMAE,
                s->x, 0.6f, s->z, XII, 7.0f, 0.4f, 0.5f);
        }
    }
}

vacuum
harena_insidiarum_picturam_gradui (
    HarenaInsidiarumPictura* p,
              HarenaPictura* pictura,
             constans Pugna* pugna)
{
    constans HarenaInsidiae* h = p->h;
      constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
                        i32  k;

    p->lusor_prior_x  = p->passus ? p->lusor_x : a->x;
    p->lusor_prior_z  = p->passus ? p->lusor_z : a->z;
    p->lusor_x        = a->x;
    p->lusor_z        = a->z;
    p->passus         = pugna->passus;
    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        p->aetas[k] = h->machina.singulae[k].status == INSIDIA_ABEST
            || h->eventus.posita == k ? ZEPHYRUM
            : p->aetas[k] < NASCENDI_GRADUS ? p->aetas[k] + I
            : NASCENDI_GRADUS;
    }
    per (k = ZEPHYRUM; k < FLAMMARUM; k++)
    {
        p->ardentes[k].gradus -= p->ardentes[k].gradus ? I : ZEPHYRUM;
    }
    _eventus_pingere(p, pictura);
    p->pulsus -= p->pulsus ? I : ZEPHYRUM;
    si (h->nexus != p->nexus_visus)
    {
        p->nexus_visus  = h->nexus;
        p->pulsus       = VI;
    }
    si (h->phasis != HARENA_INSIDIAE_STRUIT)
    {
        p->nuntius = NUMERI_GRADUS;
    }
    alioquin si (p->nuntius)
    {
        p->nuntius--;
    }
    si (h->eventus.posita != INSIDIA_NULLA)
    {
        constans Insidia* s = &h->machina.singulae[h->eventus.posita];

        harena_picturam_spargere(pictura, HARENA_FRUSTUM_PULVERIS, s->x,
            0.1f, s->z, III, 2.0f, 0.35f, 0.35f);
    }
    si (h->eventus.evanuit || h->eventus.apparuit)
    {
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_NEBULAE, a->x,
            a->y + 0.7f, a->z, XII, 3.0f, 0.5f, 0.5f);
    }
    si (h->eventus.undavit)
    {
        harena_picturam_quatere(pictura, 0.35f);
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_FLAMMAE,
            h->focus_x, 0.6f, h->focus_z, XXXII, 13.0f, 0.6f, 0.8f);
    }
    si (h->invisus != p->invisus)
    {
        p->invisus = h->invisus;
        harena_picturam_spectrum_ponere(pictura, ZEPHYRUM, h->invisus);
    }
    harena_picturae_focum_ponere(pictura, h->focus_x * 0.6f, h->focus_z
        * 0.6f, h->prospectus * 0.85f);
    p->unda_prior = h->unda;
}

vacuum
harena_insidias_sonare (
    constans HarenaInsidiae* h,
                HarenaSonus* sonus)
{
    i32 k;

    per (k = ZEPHYRUM; k < h->machina.eventuum; k++)
    {
        constans InsidiaeEventus* e = &h->machina.eventus[k];

        si (e->genus == INSIDIAE_EVENTUS_AGIT)
        {
            harena_sonum_scalae(sonus, e->ordo - I);
            si (   h->machina.singulae[e->index].genus == INSIDIA_FUNIS
                || h->machina.singulae[e->index].genus == INSIDIA_LINEA)
            {
                harena_sonum_rei(sonus, HARENA_SONUS_FULMEN);
            }
        }
        alioquin si (e->genus == INSIDIAE_EVENTUS_CECIDIT)
        {
            harena_sonum_rei(sonus, HARENA_SONUS_VALVA);
        }
    }
    si (h->eventus.posita != INSIDIA_NULLA)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_FIGITUR);
    }
    si (h->eventus.evanuit)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_VAPOR);
    }
    si (h->eventus.apparuit)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_SOLVITUR);
    }
    si (h->eventus.mutatum)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_RESILIT);
    }
    si (h->eventus.negatum)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_NEGAT);
    }
    si (h->eventus.tenuit)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_RIGET);
    }
    si (h->eventus.undavit)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_FLAGRAT);
    }
    si (h->eventus.redierunt)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_GERMINAT);
    }
}


/* ==================================================
 * Scriptura
 * ================================================== */

interior vacuum
_scribere (
       HarenaScriptura* s,
                   i32  x,
                   i32  y,
                   i32  color,
                   i32  scala,
    constans character* textus)
{
    chorda c = chorda_ex_literis(textus, s->piscina);

    tabula_pixelorum_pingere_chordam_scalatam(s->tabula, x + scala, y
        + scala, c, UMBRA, scala);
    tabula_pixelorum_pingere_chordam_scalatam(s->tabula, x, y, c, color,
        scala);
}

/* sub verbis: bullae et muri cum eis non miscentur */
interior vacuum
_tabellam_ponere (
    HarenaScriptura* s,
                i32  x,
                i32  y,
                i32  longitudo)
{
    s32 a;
    s32 b;

    per (b = (s32)y - III; b < (s32)y + XI; b++)
    {
        per (a = (s32)x - V; a < (s32)(x + longitudo) + V; a++)
        {
            si (   a >= ZEPHYRUM && b >= ZEPHYRUM
                && a < (s32)s->tabula->latitudo
                && b < (s32)s->tabula->altitudo)
            {
                tabula_pixelorum_ponere_pixelum(s->tabula, (i32)a,
                    (i32)b,
                    RGBA(X, XIV, XX, CC));
            }
        }
    }
}

interior vacuum
_medium (
       HarenaScriptura* s,
                   i32  y,
                   i32  color,
                   i32  scala,
    constans character* textus)
{
    i32 longitudo = (i32)strlen(textus) * VI * scala;

    si (scala == I)
    {
        _tabellam_ponere(s, (s->tabula->latitudo - longitudo) / II, y,
            longitudo);
    }
    _scribere(s, longitudo < s->tabula->latitudo ? (s->tabula->latitudo
        - longitudo) / II : ZEPHYRUM, y, color, scala, textus);
}

/* punctum mundi in tabula scripturae */
interior b32
_in_tabula (
     constans HarenaPictura* pictura,
       constans HarenaMores* visus,
           constans Pictrix* pictrix,
            HarenaScriptura* s,
                        f32  x,
                        f32  y,
                        f32  z,
                        s32* picta_x,
                        s32* picta_y)
{
    i32 latitudo;
    i32 altitudo;
    i32 locus_x;
    i32 locus_y;
    i32 lata;
    i32 alta;
    f32 a;
    f32 b;

    pictrix_magnitudo(pictrix, &latitudo, &altitudo);
    si (   !altitudo || !pictrix_tabulae_locus(pictrix, s->tabula,
        ZEPHYRUM, ZEPHYRUM, s->tabula->latitudo, s->tabula->altitudo,
        &locus_x, &locus_y, &lata, &alta) || !lata || !alta
        || !harena_picturae_proiectum(pictura, visus, x, y, z,
        (f32)latitudo / (f32)altitudo, &a, &b))
    {
        redde FALSUM;
    }
    a         = (a * (f32)latitudo - (f32)(s32)locus_x) / (f32)lata;
    b         = (b * (f32)altitudo - (f32)(s32)locus_y) / (f32)alta;
    *picta_x  = (s32)(a * (f32)s->tabula->latitudo);
    *picta_y  = (s32)(b * (f32)s->tabula->altitudo);
    redde VERUM;
}

interior b32
_iuxta_cistam (
    constans HarenaInsidiarumPictura* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        constans Insidia* s = &p->h->machina.singulae[k];
                     f32  x = s->x - p->lusor_x;
                     f32  z = s->z - p->lusor_z;

        si (   s->status == INSIDIA_STAT && s->genus == INSIDIA_LINEA
            && x * x + z * z < 1.8f * 1.8f)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* quid ageret id quod in manu est, aut cur poni nequeat */
/* VERUM: nota scripta est, in @fines */
interior b32
_propositum_scribere (
    HarenaInsidiarumPictura* p,
     constans HarenaPictura* pictura,
       constans HarenaMores* visus,
           constans Pictrix* pictrix,
            HarenaScriptura* s,
                      Fines* fines)
{
    constans HarenaInsidiaePropositum* q = &p->h->propositum;
                            character  textus[XXXII];
                                  i32  color = CAERULEUS;
                                  f32  x;
                                  f32  z;
                                  f32  y;
                                  s32  picta_x;
                                  s32  picta_y;
                                  b32  cista = FALSUM;

    si (!p->h->tenditur && _iuxta_cistam(p))
    {
        strcpy(textus, "Strike to set off");
        cista = VERUM;
    }
    alioquin si (!q->adest)
    {
        redde FALSUM;
    }
    alioquin si (   q->res.genus == INSIDIA_LINEA
                 && q->meta      == INSIDIA_NULLA)
    {
        strcpy(textus, "Stand by a piece");
    }
    alioquin si (q->res.genus == INSIDIA_LINEA && !p->h->tenditur)
    {
        strcpy(textus, "Hold, walk away");
    }
    alioquin si (!q->licet)
    {
        strcpy(textus, q->res.genus == INSIDIA_LINEA ? "Farther"
            : "No room");
        color = RGB(CCLV, CXX, C);
    }
    alioquin si (q->quot)
    {
        sprintf(textus, q->summa ? "Sets off %u (longest)"
            : "Sets off %u", q->quot);
        color = RGB(CLXXX, CCLV, C);
    }
    alioquin si (q->summa)
    {
        strcpy(textus, "Longest");
    }
    alioquin
    {
        redde FALSUM;
    }
    x = q->cistae_locus && !cista ? (q->res.x + q->res.ad_x) * 0.5f
        : p->lusor_x;
    z = q->cistae_locus && !cista ? (q->res.z + q->res.ad_z) * 0.5f
        : p->lusor_z;
    y = q->res.genus == INSIDIA_SAXUM ? 2.7f : 2.2f;
    si (q->res.genus == INSIDIA_LINEA && q->cistae_locus && !cista)
    {
        x = q->res.x;
        z = q->res.z;
    }
    si (_in_tabula(pictura, visus, pictrix, s, x, y, z, &picta_x,
        &picta_y))
    {
        picta_x -= (s32)strlen(textus) * III;
        picta_y -= XII;                    /* caput lusoris pateat */
        si (   picta_x > ZEPHYRUM && picta_y > ZEPHYRUM && picta_y
            < (s32)s->tabula->altitudo - XX)
        {
            _tabellam_ponere(s, (i32)picta_x, (i32)picta_y, (i32)
                strlen(textus) * VI);
            _scribere(s, (i32)picta_x, (i32)picta_y, color, I, textus);
            fines->laeva   = picta_x - V;
            fines->dextra  = picta_x + (s32)strlen(textus) * VI + V;
            fines->summa   = picta_y - III;
            fines->ima     = picta_y + XI;
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_tangunt (
    constans Fines* a,
    constans Fines* b)
{
    redde a->laeva < b->dextra && b->laeva < a->dextra
        && a->summa < b->ima && b->summa < a->ima;
}

/* ubi harena_scriptura_vocem bullam plenam ponat */
interior Fines
_bullae_fines (
          constans HarenaVox* vox,
    constans HarenaScriptura* s,
                         s32  x,
                         s32  y)
{
      s32 longissima  = ZEPHYRUM;
      s32 longitudo   = ZEPHYRUM;
      s32 linearum    = I;
      s32 latitudo    = (s32)s->tabula->latitudo;
    Fines f;
      i32 k;

    per (k = ZEPHYRUM; vox->textus[k]; k++)
    {
        longitudo   = vox->textus[k] == '|' ? ZEPHYRUM : longitudo + I;
        linearum    += vox->textus[k] == '|' ? I : ZEPHYRUM;
        longissima  = longitudo > longissima ? longitudo : longissima;
    }
    longissima  = longissima * VI + XI;
    f.summa     = y - linearum * IX - XV;
    f.summa     = f.summa < XVII ? XVII : f.summa;
    f.ima       = f.summa + linearum * IX + XV;
    f.laeva     = x - longissima / II;
    f.laeva     = f.laeva > latitudo - longissima - II ? latitudo
        - longissima - II : f.laeva;
    f.laeva   = f.laeva < II ? II : f.laeva;
    f.dextra  = f.laeva + longissima;
    redde f;
}

/* @occupata: notae, quas bullae non tegunt; nec bulla bullam. Bulla
 * ascendit donec locus vacet; si nusquam, hoc quadro tacet */
interior vacuum
_voces_scribere (
    constans HarenaInsidiae* h,
     constans HarenaPictura* pictura,
       constans HarenaMores* visus,
           constans Pictrix* pictrix,
            HarenaScriptura* s,
                      Fines* occupata,
                        i32  numerus)
{
    i32 j;
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_INSIDIARUM_VOCES; k++)
    {
        constans HarenaVox* vox = &h->voces[k];
                     Fines  f;
                       s32  x;
                       s32  y;
                       b32  vacat = FALSUM;

        si (   !vox->adest || !_in_tabula(pictura, visus, pictrix, s,
            vox->x, vox->y, vox->z, &x, &y))
        {
            perge;
        }
        dum (!vacat)
        {
            f      = _bullae_fines(vox, s, x, y);
            vacat  = VERUM;
            per (j = ZEPHYRUM; j < numerus && vacat; j++)
            {
                vacat = !_tangunt(&f, &occupata[j]);
            }
            si (!vacat && f.summa <= XVII)
            {
                frange;
            }
            y -= vacat ? ZEPHYRUM : II;
        }
        si (vacat)
        {
            harena_scriptura_vocem(s, vox, x, y);
            occupata[numerus++] = f;
        }
    }
}

/* in manu clara, ceterae pallidae */
interior vacuum
_copiam_scribere (
    constans HarenaInsidiae* h,
            HarenaScriptura* s)
{
    hic_manens constans character* constans TITULI[INSIDIARUM_GENERA] =
        { "Stones", "Barrels", "Wires", "Detonators" };
    character textus[XXXII];
          i32 x = VI;
          i32 y = s->tabula->altitudo - XIV;
          i32 k;

    per (k = ZEPHYRUM; k < INSIDIARUM_GENERA; k++)
    {
        b32 manu = k == (i32)h->manu;

        sprintf(textus, manu ? "[%s %u]" : " %s %u ", TITULI[k],
            harena_insidiae_copia(h, (InsidiaGenus)k));
        _scribere(s, x, y, manu ? FLAVUS : PALLIDUS, I, textus);
        x += (i32)strlen(textus) * VI + II;
    }
}

interior vacuum
_latebram_scribere (
    constans HarenaInsidiae* h,
            HarenaScriptura* s)
{
    i32 plena  = (i32)(h->latebra * 60.0f);
    i32 x0     = s->tabula->latitudo - LXVIII;
    i32 y0     = s->tabula->altitudo - XXIV;
    i32 x;
    i32 y;

    _scribere(s, x0, y0 - XI, h->invisus ? CAERULEUS : PALLIDUS, I,
        h->invisus ? "Unseen" : "Visible");
    per (y = ZEPHYRUM; y < IV; y++)
    {
        per (x = ZEPHYRUM; x < LX; x++)
        {
            tabula_pixelorum_ponere_pixelum(s->tabula, x0 + x, y0 + y,
                x < plena ? (h->invisus ? CAERULEUS : PALLIDUS)
                : UMBRA);
        }
    }
}

vacuum
harena_insidias_scribere (
    HarenaInsidiarumPictura* p,
     constans HarenaPictura* pictura,
       constans HarenaMores* visus,
             constans Pugna* pugna,
           constans Pictrix* pictrix,
            HarenaScriptura* s)
{
    constans HarenaInsidiae* h = p->h;
                  character  textus[LXIV];
                      Fines  occupata[HARENA_INSIDIARUM_VOCES + IV];
                        i32  numerus = ZEPHYRUM;

    si (s->tacet)
    {
        redde;
    }
    si (!s->pausa && pugna->exitus == PUGNA_PUGNATUR)
    {
        /* numerus catenae summus in medio */
        si (   h->phasis != HARENA_INSIDIAE_STRUIT || p->nuntius
            || h->praevisa > I)
        {
            b32 currit  = h->phasis != HARENA_INSIDIAE_STRUIT;
            s32 medium  = (s32)s->tabula->latitudo / II;
            s32 semi    = currit ? XXX : p->nuntius ? XCV : LXXII;

            occupata[ZEPHYRUM].laeva   = medium - semi;
            occupata[ZEPHYRUM].dextra  = medium + semi;
            occupata[ZEPHYRUM].summa   = XIV;
            occupata[ZEPHYRUM].ima     = currit ? LII : XXXII;
            numerus                    = I;
        }
        /* copiae infra, latebra supra eas: ad imum usque et ultra, nam
         * bullae creaturarum infra tabulam in eam retrahuntur */
        occupata[numerus].laeva    = ZEPHYRUM;
        occupata[numerus].dextra   = (s32)s->tabula->latitudo;
        occupata[numerus].summa    = (s32)s->tabula->altitudo - XXVI;
        occupata[numerus++].ima    = M * M;
        occupata[numerus].laeva    = (s32)s->tabula->latitudo - CXL;
        occupata[numerus].dextra   = (s32)s->tabula->latitudo;
        occupata[numerus].summa    = (s32)s->tabula->altitudo - LXXIV;
        occupata[numerus++].ima    = M * M;
        numerus += _propositum_scribere(p, pictura, visus, pictrix, s,
            &occupata[numerus]) ? I : ZEPHYRUM;
    }
    _voces_scribere(h, pictura, visus, pictrix, s, occupata, numerus);
    sprintf(textus, "Round %u   %u left", h->circuitus,
        pugna_vivae(pugna));
    _scribere(s, s->tabula->latitudo - VI - (i32)strlen(textus) * VI,
        VI, ALBUS, I, textus);
    _copiam_scribere(h, s);
    _latebram_scribere(h, s);
    si (s->pausa || pugna->exitus != PUGNA_PUGNATUR)
    {
        redde;
    }
    si (h->phasis != HARENA_INSIDIAE_STRUIT && h->nexus)
    {
        sprintf(textus, "%u", h->nexus);
        _medium(s, XVIII, FLAVUS, p->pulsus ? IV : III, textus);
        si (h->occisae && h->phasis == HARENA_INSIDIAE_QUIESCIT)
        {
            sprintf(textus, "%u down!", h->occisae);
            _medium(s, LII, ALBUS, II, textus);
        }
    }
    alioquin si (p->nuntius)
    {
        sprintf(textus, "%u in a row, %u down   Best %u", h->nexus,
            h->occisae, h->optima);
        _medium(s, XX, ALBUS, I, textus);
    }
    alioquin si (h->praevisa > I)
    {
        sprintf(textus, "%u in a row%s", h->praevisa, h->praevisa
            < HARENA_INSIDIARUM_FINIS ? "" : "  +  finale");
        _medium(s, XX, h->praevisa < HARENA_INSIDIARUM_FINIS ? CAERULEUS
            : FLAVUS, I, textus);
    }
}
