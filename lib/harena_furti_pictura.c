/* harena_furti_pictura.c - vide harena_furti_pictura.h */

#include "harena_furti_pictura.h"
#include "asseclae_pictura.h"
#include "filum.h"
#include "harena_lateris_formae.h"
#include "incola.h"
#include "incola_motus.h"
#include "partes_hypogei.h"
#include "statua_glb.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "tabula_pixelorum.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI              3.14159265f
#define COLLECTIO       "assets__harena"
#define TEGULA          10.0f
#define MURI_LATUS      5.0f
#define MURI_X          VI
#define MURI_Z          IV
#define VARIAE          III
#define MURUS_ALTUS     0.75f
#define MENSA_ALTA      1.12f
#define CORVI           VI
#define SALTUS_GRADUS   XX        /* res reddita in locum suum salit */
#define ONUS_ALTUM      1.25f
#define FLAVUS          RGB(CCLV, CCXX, CXX)
#define ALBUS           RGB(CCL, CCL, CCXL)
#define RUBER           RGB(CCLV, CXX, C)
#define VIRIDIS         RGB(CLXX, CCXXXV, CXXX)
#define PALLIDUS        RGB(CXL, CL, CLXX)
#define UMBRA           RGB(X, XIV, XX)

/* in tabula scripturae */
nomen structura {
    s32 laeva;
    s32 summa;
    s32 dextra;
    s32 ima;
} Fines;

structura HarenaFurtiPictura {
                 Piscina* piscina;
   constans HarenaFurtum* f;
             HarenaForma  solum[VARIAE];
             HarenaForma  muri[VARIAE];
             HarenaForma  lucerna;
             HarenaForma  dolium;
             HarenaForma  amphorae;
             HarenaForma  arca;
             HarenaForma  murus;          /* humilis, cella una */
             HarenaForma  mensa;          /* cellae II x II */
             HarenaForma  terra;          /* horti, cella una */
             HarenaForma  folia;
             HarenaForma  tapetum;
             HarenaForma  charta;
             HarenaForma  ostium;
             HarenaForma  armarium;
             HarenaForma  orbis;          /* sub re petenda */
             HarenaForma  res[FURTI_RERUM_GENERA];
             HarenaForma  machinae[FURTI_MACHINARUM_GENERA];
             HarenaForma  rotae[FURTI_MACHINARUM_GENERA];   /* moventur */
             VirgaeManus  cantus;
         AsseclaePictura  asseclae;
                  Statua* corvi[CORVI];
      StereometriaMatrix* corvi_matrices[CORVI];
                     i32  corvus;         /* quis hodie */
                     i32  passus;
          constans Pugna* pugna;          /* post incipere */
                     f32  ante_x;
                     f32  ante_z;
                     f32  prius[II];      /* rapulum, gradu priore */
                     f32  nunc[II];
                     f32  rerum_prius[FURTI_RES][II];
                     f32  rerum_nunc[FURTI_RES][II];
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior b32
_partem (
         HarenaFurtiPictura* p,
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


/* ==================================================
 * Formae: aula
 * ================================================== */

interior b32
_partem_simplicem (
    HarenaFurtiPictura* p,
           PartisGenus  genus,
                   i32  longitudo,
                   i32  latitudo,
                   i32  varietas,
           HarenaForma* forma)
{
    PartisForma f = partes_hypogei_forma(genus);

    f.longitudo  = longitudo ? longitudo : f.longitudo;
    f.latitudo   = latitudo ? latitudo : f.latitudo;
    f.varietas   = varietas;
    redde _partem(p, f, forma);
}

interior b32
_aulam_struere (
    HarenaFurtiPictura* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < VARIAE; k++)
    {
        si (   !_partem_simplicem(p, PARS_SOLUM, (i32)(TEGULA * 4.0f),
            (i32)(TEGULA * 4.0f), k, &p->solum[k])
            || !_partem_simplicem(p, PARS_MURUS, (i32)(MURI_LATUS
                * 4.0f), ZEPHYRUM, k, &p->muri[k]))
        {
            redde FALSUM;
        }
    }
    redde _partem_simplicem(p, PARS_DOLIUM, ZEPHYRUM, ZEPHYRUM, I,
            &p->dolium)
        && _partem_simplicem(p, PARS_AMPHORAE, ZEPHYRUM, ZEPHYRUM, II,
            &p->amphorae)
        && _partem_simplicem(p, PARS_ARCA, ZEPHYRUM, ZEPHYRUM, I,
            &p->arca)
        && harena_formam_lucernae(p->piscina, &p->lucerna, VERUM);
}

interior b32
_supellectilem_struere (
    HarenaFurtiPictura* p)
{
             StatuaStructor* s = statua_structor_creare(p->piscina);
                        s32  a;
                        s32  b;
                        s32  c;
                        i32  j;
                        i32  k;
    hic_manens constans f32  LIBRI[V][III] = {
        { 178.0f, 58.0f, 52.0f }, { 62.0f, 110.0f, 156.0f },
        { 214.0f, 168.0f, 74.0f }, { 84.0f, 134.0f, 84.0f },
        { 134.0f, 84.0f, 140.0f }
    };

    /* murus humilis */
    a = statua_structor_materia(s, 112.0f, 116.0f, 132.0f, FALSUM);
    b = statua_structor_materia(s, 150.0f, 152.0f, 164.0f, FALSUM);
    statua_structor_capsa(s, a, _v(0.0f, 0.0f, 0.0f), _v(1.0f,
        MURUS_ALTUS - 0.14f, 1.0f));
    statua_structor_capsa(s, b, _v(0.0f, MURUS_ALTUS - 0.14f, 0.0f),
        _v(1.0f, 0.14f, 1.0f));
    si (!harena_formam_finire(p->piscina, s, &p->murus, -I))
    {
        redde FALSUM;
    }
    /* mensa alta: rapulum subit */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 146.0f, 104.0f, 66.0f, FALSUM);
    b = statua_structor_materia(s, 190.0f, 70.0f, 66.0f, FALSUM);
    c = statua_structor_materia(s, 226.0f, 222.0f, 206.0f, FALSUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        statua_structor_capsa(s, a, _v(k % II ? 0.82f : -0.82f, 0.0f,
            k / II ? 0.82f : -0.82f), _v(0.16f, MENSA_ALTA, 0.16f));
    }
    statua_structor_capsa(s, a, _v(0.0f, MENSA_ALTA, 0.0f), _v(1.96f,
        0.1f, 1.96f));
    statua_structor_capsa(s, b, _v(0.0f, MENSA_ALTA + 0.1f, 0.0f),
        _v(0.9f, 0.02f, 1.98f));
    statua_structor_tubus(s, c, _v(0.1f, MENSA_ALTA + 0.12f, 0.3f),
        0.26f, _v(0.1f, MENSA_ALTA + 0.17f, 0.3f), 0.32f, X, 0.0f, 1.0f,
        VERUM);
    si (!harena_formam_finire(p->piscina, s, &p->mensa, -I))
    {
        redde FALSUM;
    }
    /* hortus */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 96.0f, 66.0f, 46.0f, FALSUM);
    b = statua_structor_materia(s, 122.0f, 86.0f, 58.0f, FALSUM);
    statua_structor_capsa(s, a, _v(0.0f, 0.0f, 0.0f), _v(1.0f, 0.07f,
        1.0f));
    statua_structor_capsa(s, b, _v(0.0f, 0.07f, -0.25f), _v(1.0f, 0.06f,
        0.26f));
    statua_structor_capsa(s, b, _v(0.0f, 0.07f, 0.25f), _v(1.0f, 0.06f,
        0.26f));
    si (!harena_formam_finire(p->piscina, s, &p->terra, -I))
    {
        redde FALSUM;
    }
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 104.0f, 168.0f, 76.0f, VERUM);
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 g = (f32)k * 2.0f * PI / 5.0f;

        statua_structor_tubus(s, a, _v(0.0f, 0.05f, 0.0f), 0.05f,
            _v(0.26f * (f32)cos((f64)g), 0.42f, 0.26f
            * (f32)sin((f64)g)), 0.0f, III, 0.0f, 1.0f, FALSUM);
    }
    si (!harena_formam_finire(p->piscina, s, &p->folia, -I))
    {
        redde FALSUM;
    }
    /* tapetum et chartae */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 150.0f, 44.0f, 58.0f, FALSUM);
    b = statua_structor_materia(s, 226.0f, 178.0f, 92.0f, FALSUM);
    statua_structor_capsa(s, b, _v(0.0f, 0.0f, 0.0f), _v(6.3f, 0.03f,
        2.3f));
    statua_structor_capsa(s, a, _v(0.0f, 0.03f, 0.0f), _v(6.0f, 0.015f,
        2.0f));
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        statua_structor_capsa(s, b, _v(k % II ? 3.25f : -3.25f, 0.0f,
            -1.05f + 0.3f * (f32)(k / II)), _v(0.24f, 0.02f, 0.08f));
    }
    si (!harena_formam_finire(p->piscina, s, &p->tapetum, -I))
    {
        redde FALSUM;
    }
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 206.0f, 178.0f, 134.0f, FALSUM);
    statua_structor_capsa(s, a, _v(0.0f, 0.045f, 0.0f), _v(1.5f, 0.02f,
        1.5f));
    si (!harena_formam_finire(p->piscina, s, &p->charta, -I))
    {
        redde FALSUM;
    }
    /* transitus: tenebrae intra postes lucentes, fronte in z = 0 */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 10.0f, 12.0f, 22.0f, FALSUM);
    b = statua_structor_materia(s, 255.0f, 214.0f, 120.0f, FALSUM);
    statua_structor_capsa(s, a, _v(0.0f, 0.0f, 0.02f), _v(1.5f, 1.4f,
        0.04f));
    statua_structor_capsa(s, b, _v(-0.8f, 0.0f, 0.03f), _v(0.1f, 1.45f,
        0.08f));
    statua_structor_capsa(s, b, _v(0.8f, 0.0f, 0.03f), _v(0.1f, 1.45f,
        0.08f));
    statua_structor_capsa(s, b, _v(0.0f, 1.4f, 0.03f), _v(1.7f, 0.08f,
        0.08f));
    statua_structor_capsa(s, b, _v(0.0f, 0.0f, 0.5f), _v(1.2f, 0.03f,
        0.12f));
    si (!harena_formam_finire(p->piscina, s, &p->ostium, b))
    {
        redde FALSUM;
    }
    /* armarium librorum, frons +z */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 112.0f, 74.0f, 48.0f, FALSUM);
    b = statua_structor_materia(s, 60.0f, 40.0f, 30.0f, FALSUM);
    statua_structor_capsa(s, b, _v(0.0f, 0.0f, -0.32f), _v(1.96f, 2.0f,
        0.08f));
    statua_structor_capsa(s, a, _v(-0.94f, 0.0f, 0.0f), _v(0.1f, 2.0f,
        0.72f));
    statua_structor_capsa(s, a, _v(0.94f, 0.0f, 0.0f), _v(0.1f, 2.0f,
        0.72f));
    statua_structor_capsa(s, a, _v(0.0f, 1.96f, 0.0f), _v(2.06f, 0.1f,
        0.8f));
    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 y = 0.06f + 0.64f * (f32)j;
        f32 x = -0.82f;

        statua_structor_capsa(s, a, _v(0.0f, y - 0.06f, 0.0f), _v(1.8f,
            0.07f, 0.7f));
        per (k = ZEPHYRUM; x < 0.76f; k++)
        {
            i32 color = (k * III + j * II + k / IV) % V;
            f32 latus = 0.11f + 0.03f * (f32)((k + j) % III);

            si ((k + j * IV) % IX != VII)     /* unus deest */
            {
                c = statua_structor_materia(s, LIBRI[color][ZEPHYRUM],
                    LIBRI[color][I], LIBRI[color][II], FALSUM);
                statua_structor_capsa(s, c, _v(x + latus * 0.5f, y,
                    0.05f), _v(latus * 0.9f, 0.36f + 0.05f
                    * (f32)((k * II + j) % III), 0.5f));
            }
            x += latus;
        }
    }
    si (!harena_formam_finire(p->piscina, s, &p->armarium, -I))
    {
        redde FALSUM;
    }
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 255.0f, 220.0f, 120.0f, FALSUM);
    _anulum(s, a, 0.62f, 0.7f, 0.05f);
    redde harena_formam_finire(p->piscina, s, &p->orbis, a);
}


/* ==================================================
 * Formae: res. Imum in y 0, frons +z; altitudo circa 0.7
 * ================================================== */

interior b32
_rem_struere (
    HarenaFurtiPictura* p,
            FurtiGenus  genus)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  a;
               s32  b;
               s32  c;
               s32  lux = -I;
               i32  k;

    commutatio (genus)
    {
        casus FURTI_COCLEARE:
            a = statua_structor_materia(s, 176.0f, 124.0f, 74.0f,
                FALSUM);
            b = statua_structor_materia(s, 200.0f, 206.0f, 216.0f,
                FALSUM);
            c = statua_structor_materia(s, 92.0f, 98.0f, 112.0f,
                FALSUM);
            statua_structor_tubus(s, b, _v(0.0f, 0.0f, 0.0f), 0.14f,
                _v(0.0f, 0.2f, 0.0f), 0.3f, X, 0.0f, 1.0f, VERUM);
            statua_structor_tubus(s, c, _v(0.0f, 0.2f, 0.0f), 0.25f,
                _v(0.0f, 0.205f, 0.0f), 0.24f, X, 0.0f, 1.0f, VERUM);
            statua_structor_tubus(s, a, _v(0.24f, 0.16f, 0.0f), 0.05f,
                _v(0.42f, 0.95f, 0.0f), 0.06f, VI, 0.0f, 1.0f, VERUM);
            frange;
        casus FURTI_LUCERNA:
            a = statua_structor_materia(s, 70.0f, 72.0f, 88.0f, FALSUM);
            lux = statua_structor_materia(s, 255.0f, 212.0f, 110.0f,
                FALSUM);
            statua_structor_tubus(s, a, _v(0.0f, 0.0f, 0.0f), 0.28f,
                _v(0.0f, 0.1f, 0.0f), 0.26f, VI, 0.0f, 1.0f, VERUM);
            statua_structor_tubus(s, lux, _v(0.0f, 0.1f, 0.0f), 0.2f,
                _v(0.0f, 0.5f, 0.0f), 0.2f, VI, 0.0f, 1.0f, VERUM);
            statua_structor_tubus(s, a, _v(0.0f, 0.5f, 0.0f), 0.3f,
                _v(0.0f, 0.72f, 0.0f), 0.06f, VI, 0.0f, 1.0f, VERUM);
            per (k = ZEPHYRUM; k < IV; k++)
            {
                statua_structor_capsa(s, a, _v(k % II ? 0.17f : -0.17f,
                    0.1f, k / II ? 0.17f : -0.17f), _v(0.05f, 0.4f,
                    0.05f));
            }
            statua_structor_capsa(s, a, _v(0.0f, 0.86f, 0.0f),
                _v(0.3f, 0.05f, 0.05f));
            statua_structor_capsa(s, a, _v(-0.13f, 0.66f, 0.0f),
                _v(0.05f, 0.24f, 0.05f));
            statua_structor_capsa(s, a, _v(0.13f, 0.66f, 0.0f),
                _v(0.05f, 0.24f, 0.05f));
            frange;
        casus FURTI_CASEUS:
            a = statua_structor_materia(s, 246.0f, 204.0f, 84.0f,
                FALSUM);
            b = statua_structor_materia(s, 206.0f, 152.0f, 48.0f,
                FALSUM);
            c = statua_structor_materia(s, 198.0f, 60.0f, 46.0f,
                FALSUM);
            /* cuneus: prisma triangulum, planities +z versus */
            {
                StereometriaVector medium = _v(0.0f, 0.25f, 0.0f);
                StereometriaVector v[VI];

                v[ZEPHYRUM]  = _v(-0.5f, 0.0f, 0.22f);
                v[I]         = _v(0.5f, 0.0f, 0.22f);
                v[II]        = _v(0.0f, 0.0f, -0.5f);
                per (k = ZEPHYRUM; k < III; k++)
                {
                    v[III + k] = _v(v[k].x, 0.5f, v[k].z);
                }
                statua_structor_triangulum(s, a, v[III], v[IV], v[V],
                    medium, NIHIL);
                per (k = ZEPHYRUM; k < III; k++)
                {
                    i32 l = (k + I) % III;

                    statua_structor_triangulum(s, k ? c : a, v[k],
                        v[l], v[III + l], medium, NIHIL);
                    statua_structor_triangulum(s, k ? c : a, v[k],
                        v[III + l], v[III + k], medium, NIHIL);
                }
                per (k = ZEPHYRUM; k < IV; k++)
                {
                    hic_manens constans f32 CAVA[IV][III] = {
                        { -0.28f, 0.3f, 0.07f }, { 0.05f, 0.16f,
                            0.09f },
                        { 0.3f, 0.34f, 0.06f }, { 0.02f, 0.4f, 0.04f }
                    };

                    statua_structor_tubus(s, b, _v(CAVA[k][ZEPHYRUM],
                        CAVA[k][I], 0.2f), CAVA[k][II],
                        _v(CAVA[k][ZEPHYRUM], CAVA[k][I], 0.235f),
                        CAVA[k][II], VIII, 0.0f, 1.0f, VERUM);
                }
            }
            frange;
        casus FURTI_PILLEUS:
            a = statua_structor_materia(s, 96.0f, 132.0f, 206.0f,
                FALSUM);
            b = statua_structor_materia(s, 240.0f, 236.0f, 222.0f,
                FALSUM);
            statua_structor_tubus(s, b, _v(0.0f, 0.0f, 0.0f), 0.36f,
                _v(0.0f, 0.16f, 0.0f), 0.36f, X, 0.0f, 1.0f, VERUM);
            statua_structor_tubus(s, a, _v(0.0f, 0.14f, 0.0f), 0.33f,
                _v(0.06f, 0.5f, 0.0f), 0.2f, X, 0.0f, 1.0f, VERUM);
            statua_structor_tubus(s, a, _v(0.06f, 0.48f, 0.0f), 0.2f,
                _v(0.4f, 0.62f, 0.0f), 0.05f, VIII, 0.0f, 1.0f, VERUM);
            statua_structor_gleba(s, b, _v(0.46f, 0.56f, 0.0f),
                _v(0.12f, 0.12f, 0.12f), 0.1f, I);
            frange;
        casus FURTI_TIBIALE:
            a = statua_structor_materia(s, 214.0f, 74.0f, 70.0f,
                FALSUM);
            b = statua_structor_materia(s, 242.0f, 236.0f, 216.0f,
                FALSUM);
            per (k = ZEPHYRUM; k < V; k++)
            {
                f32 y = 0.2f + 0.12f * (f32)k;

                statua_structor_tubus(s, k % II ? b : a, _v(-0.1f, y,
                    0.0f), 0.16f, _v(-0.1f, y + 0.12f, 0.0f), 0.17f,
                    VIII, 0.0f, 1.0f, VERUM);
            }
            statua_structor_tubus(s, a, _v(-0.14f, 0.16f, 0.0f), 0.17f,
                _v(0.24f, 0.13f, 0.0f), 0.15f, VIII, 0.0f, 1.0f,
                VERUM);
            statua_structor_gleba(s, b, _v(0.26f, 0.13f, 0.0f),
                _v(0.16f, 0.14f, 0.15f), 0.0f, II);
            statua_structor_gleba(s, b, _v(-0.15f, 0.15f, 0.0f),
                _v(0.17f, 0.16f, 0.17f), 0.0f, III);
            frange;
        ordinarius:
            a = statua_structor_materia(s, 92.0f, 164.0f, 150.0f,
                FALSUM);
            b = statua_structor_materia(s, 238.0f, 226.0f, 196.0f,
                FALSUM);
            statua_structor_tubus(s, a, _v(0.0f, 0.0f, 0.0f), 0.2f,
                _v(0.0f, 0.22f, 0.0f), 0.33f, X, 0.0f, 1.0f, VERUM);
            statua_structor_tubus(s, a, _v(0.0f, 0.22f, 0.0f), 0.33f,
                _v(0.0f, 0.48f, 0.0f), 0.18f, X, 0.0f, 1.0f, VERUM);
            statua_structor_tubus(s, b, _v(0.0f, 0.48f, 0.0f), 0.2f,
                _v(0.0f, 0.54f, 0.0f), 0.1f, X, 0.0f, 1.0f, VERUM);
            statua_structor_gleba(s, b, _v(0.0f, 0.6f, 0.0f), _v(0.07f,
                0.07f, 0.07f), 0.0f, I);
            statua_structor_tubus(s, a, _v(0.26f, 0.18f, 0.0f), 0.08f,
                _v(0.52f, 0.46f, 0.0f), 0.05f, VI, 0.0f, 1.0f, VERUM);
            statua_structor_capsa(s, b, _v(-0.42f, 0.14f, 0.0f),
                _v(0.06f, 0.28f, 0.08f));
            statua_structor_capsa(s, b, _v(-0.35f, 0.38f, 0.0f),
                _v(0.18f, 0.06f, 0.08f));
            statua_structor_capsa(s, b, _v(-0.35f, 0.12f, 0.0f),
                _v(0.18f, 0.06f, 0.08f));
            frange;
    }
    redde harena_formam_finire(p->piscina, s, &p->res[genus], lux);
}

/* corpora solida cellae unius; quod movetur separatim, axe in y */
interior b32
_machinas_struere (
    HarenaFurtiPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  a;
               s32  b;
               s32  c;
               i32  k;

    /* aspersorium: columna aenea cum rota rubra; caput volvitur */
    a = statua_structor_materia(s, 92.0f, 132.0f, 118.0f, FALSUM);
    b = statua_structor_materia(s, 214.0f, 74.0f, 62.0f, FALSUM);
    statua_structor_tubus(s, a, _v(0.0f, 0.0f, 0.0f), 0.36f, _v(0.0f,
        0.12f, 0.0f), 0.3f, X, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, a, _v(0.0f, 0.12f, 0.0f), 0.13f, _v(0.0f,
        0.86f, 0.0f), 0.11f, VIII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, a, _v(0.0f, 0.44f, 0.0f), 0.08f, _v(0.0f,
        0.44f, 0.3f), 0.08f, VI, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, b, _v(0.0f, 0.44f, 0.3f), 0.2f, _v(0.0f,
        0.44f, 0.36f), 0.2f, VIII, 0.0f, 1.0f, VERUM);
    si (!harena_formam_finire(p->piscina, s,
        &p->machinae[FURTI_ASPERSORIUM], -I))
    {
        redde FALSUM;
    }
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 206.0f, 164.0f, 84.0f, FALSUM);
    statua_structor_tubus(s, a, _v(0.0f, 0.86f, 0.0f), 0.14f, _v(0.0f,
        1.0f, 0.0f), 0.1f, VIII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, a, _v(-0.4f, 1.0f, 0.0f), 0.06f, _v(0.0f,
        0.92f, 0.0f), 0.07f, VI, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, a, _v(0.4f, 1.0f, 0.0f), 0.06f, _v(0.0f,
        0.92f, 0.0f), 0.07f, VI, 0.0f, 1.0f, VERUM);
    si (!harena_formam_finire(p->piscina, s,
        &p->rotae[FURTI_ASPERSORIUM], -I))
    {
        redde FALSUM;
    }
    /* cacabus in foculo ferreo */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 74.0f, 76.0f, 90.0f, FALSUM);
    b = statua_structor_materia(s, 255.0f, 132.0f, 60.0f, FALSUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        statua_structor_capsa(s, a, _v(k % II ? 0.28f : -0.28f, 0.0f,
            k / II ? 0.28f : -0.28f), _v(0.1f, 0.14f, 0.1f));
    }
    statua_structor_capsa(s, a, _v(0.0f, 0.12f, 0.0f), _v(0.76f, 0.44f,
        0.76f));
    statua_structor_capsa(s, a, _v(0.0f, 0.56f, 0.0f), _v(0.86f, 0.06f,
        0.86f));
    statua_structor_capsa(s, b, _v(0.0f, 0.2f, 0.385f), _v(0.4f, 0.2f,
        0.02f));
    si (!harena_formam_finire(p->piscina, s,
        &p->machinae[FURTI_CACABUS],
        b))
    {
        redde FALSUM;
    }
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 198.0f, 72.0f, 66.0f, FALSUM);
    b = statua_structor_materia(s, 60.0f, 56.0f, 64.0f, FALSUM);
    statua_structor_tubus(s, a, _v(0.0f, 0.62f, 0.0f), 0.3f, _v(0.0f,
        0.86f, 0.0f), 0.3f, X, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, a, _v(0.0f, 0.86f, 0.0f), 0.3f, _v(0.0f,
        1.0f, 0.0f), 0.12f, X, 0.0f, 1.0f, VERUM);
    statua_structor_gleba(s, b, _v(0.0f, 1.05f, 0.0f), _v(0.06f, 0.06f,
        0.06f), 0.0f, I);
    statua_structor_tubus(s, a, _v(0.24f, 0.74f, 0.0f), 0.08f,
        _v(0.52f, 0.96f, 0.0f), 0.05f, VI, 0.0f, 1.0f, VERUM);
    statua_structor_capsa(s, b, _v(-0.24f, 0.9f, 0.0f), _v(0.06f, 0.34f,
        0.06f));
    statua_structor_capsa(s, b, _v(0.24f, 0.9f, 0.0f), _v(0.06f, 0.34f,
        0.06f));
    statua_structor_capsa(s, b, _v(0.0f, 1.22f, 0.0f), _v(0.54f, 0.06f,
        0.08f));
    si (!harena_formam_finire(p->piscina, s, &p->rotae[FURTI_CACABUS],
        -I))
    {
        redde FALSUM;
    }
    /* capsa musica: operculo aperto avis parva circumit */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 126.0f, 78.0f, 140.0f, FALSUM);
    b = statua_structor_materia(s, 236.0f, 196.0f, 104.0f, FALSUM);
    c = statua_structor_materia(s, 214.0f, 92.0f, 104.0f, FALSUM);
    statua_structor_capsa(s, b, _v(0.0f, 0.0f, 0.0f), _v(0.9f, 0.08f,
        0.76f));
    statua_structor_capsa(s, a, _v(0.0f, 0.08f, 0.0f), _v(0.82f, 0.42f,
        0.68f));
    statua_structor_capsa(s, c, _v(0.0f, 0.5f, 0.0f), _v(0.72f, 0.02f,
        0.58f));
    statua_structor_capsa(s, a, _v(0.0f, 0.5f, -0.38f), _v(0.82f, 0.62f,
        0.08f));
    statua_structor_capsa(s, b, _v(0.0f, 0.58f, -0.33f), _v(0.62f,
        0.46f, 0.02f));
    statua_structor_capsa(s, b, _v(0.0f, 0.22f, 0.345f), _v(0.16f,
        0.16f, 0.02f));
    statua_structor_tubus(s, b, _v(0.41f, 0.28f, 0.0f), 0.04f, _v(0.56f,
        0.28f, 0.0f), 0.04f, VI, 0.0f, 1.0f, VERUM);
    statua_structor_capsa(s, b, _v(0.56f, 0.24f, 0.1f), _v(0.06f, 0.08f,
        0.26f));
    si (!harena_formam_finire(p->piscina, s, &p->machinae[FURTI_MUSICA],
        -I))
    {
        redde FALSUM;
    }
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 48.0f, 50.0f, 66.0f, FALSUM);
    b = statua_structor_materia(s, 240.0f, 176.0f, 70.0f, FALSUM);
    statua_structor_tubus(s, b, _v(0.0f, 0.52f, 0.0f), 0.03f, _v(0.0f,
        0.68f, 0.0f), 0.03f, VI, 0.0f, 1.0f, VERUM);
    statua_structor_gleba(s, a, _v(0.0f, 0.78f, 0.0f), _v(0.13f, 0.13f,
        0.2f), 0.0f, I);
    statua_structor_gleba(s, a, _v(0.0f, 0.95f, 0.13f), _v(0.1f, 0.1f,
        0.1f), 0.0f, II);
    statua_structor_tubus(s, b, _v(0.0f, 0.94f, 0.2f), 0.05f, _v(0.0f,
        0.92f, 0.38f), 0.0f, IV, 0.0f, 1.0f, VERUM);
    redde harena_formam_finire(p->piscina, s, &p->rotae[FURTI_MUSICA],
        -I);
}

interior b32
_corvos_struere (
    HarenaFurtiPictura* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < CORVI; k++)
    {
        IncolaePraescriptum c;

        commutatio (k)
        {
            casus ZEPHYRUM: incola_corvus(&c, VERUM); frange;
            casus I:        incola_scriba(&c); frange;
            casus II:       incola_diarius(&c); frange;
            casus III:      incola_raedarius(&c); frange;
            casus IV:       incola_vidua(&c); frange;
            ordinarius:     incola_sarcinatrix(&c); frange;
        }
        p->corvi[k] = incola_struere(&c, p->piscina);
        si (   !p->corvi[k]
            || !incola_motus_addere(p->corvi[k], &c, p->piscina))
        {
            redde FALSUM;
        }
        p->corvi_matrices[k] = (StereometriaMatrix*)
            piscina_allocare_ordinatum(p->piscina, p->corvi[k]->nodorum
            * magnitudo(StereometriaMatrix), VIII);
        si (!p->corvi_matrices[k])
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
harena_furti_picturam_vestire (
    HarenaFurtiPictura* p,
               Piscina* piscina,
          AsseclaForma  forma,
                Statua* statua)
{
    redde asseclae_picturam_vestire(&p->asseclae, piscina, forma,
        statua);
}

/* exemplaria rapulorum, si adsunt; aliter formae ex codice */
interior vacuum
_rapula_vestire (
     HarenaFurtiPictura* p,
       BibliothecaRerum* bibliotheca)
{
        character via[BIBLIOTHECA_RERUM_VIA_MAXIMA];
    StatuaFructus fructus;
              i32 k;

    per (k = ZEPHYRUM; k < ASSECLAE_FORMAE; k++)
    {
        si (!bibliotheca_rerum_invenire(bibliotheca, COLLECTIO,
            asseclae_statuae_via((AsseclaForma)k), NIHIL, via,
            BIBLIOTHECA_RERUM_VIA_MAXIMA))
        {
            perge;
        }
        fructus = statua_glb_legere(filum_legere_totum(via,
            p->piscina), p->piscina);
        si (fructus.successus)
        {
            (vacuum)harena_furti_picturam_vestire(p, p->piscina,
                (AsseclaForma)k, fructus.statua);
        }
    }
}

HarenaFurtiPictura*
harena_furti_pictura_creare (
             Piscina* piscina,
    BibliothecaRerum* bibliotheca)
{
    HarenaFurtiPictura* p = (HarenaFurtiPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);
                   i32 k;

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina = piscina;
    per (k = ZEPHYRUM; k < FURTI_RERUM_GENERA; k++)
    {
        si (!_rem_struere(p, (FurtiGenus)k))
        {
            redde NIHIL;
        }
    }
    si (   !_aulam_struere(p) || !_supellectilem_struere(p)
        || !_machinas_struere(p) || !_corvos_struere(p)
        || !asseclae_picturam_struere(&p->asseclae, piscina))
    {
        redde NIHIL;
    }
    si (bibliotheca)
    {
        _rapula_vestire(p, bibliotheca);
    }
    redde p;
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

/* sors stabilis cellae: 0 .. @limes - I */
interior i32
_cellae_sors (
    s32 columna,
    s32 ordo,
    i32 limes)
{
    i32 h = (i32)columna * 73856093u ^ (i32)ordo * 19349663u;

    h = (h ^ (h >> XIII)) * 1274126177u;
    redde (h ^ (h >> XVI)) % limes;
}

interior vacuum
_cellam_locare (
    HarenaFurtiPictura* p,
         StatuaLocatae* index,
                   s32  columna,
                   s32  ordo)
{
    constans FurtiCampus* c = &p->f->campus;
    f32 x                   = (f32)columna + 0.5f - FURTI_COLUMNAE
        * 0.5f;
    f32 z      = (f32)ordo + 0.5f - FURTI_ORDINES * 0.5f;
    i32 sors   = _cellae_sors(columna, ordo, C);
    f32 gyrus  = (f32)sors * 0.0628f;

    commutatio (c->cellae[ordo][columna])
    {
        casus '#':
            harena_formam_locare(index, &p->murus, x, 0.0f, z, 0.0f);
            frange;
        casus 'b':
            si (ordo == ZEPHYRUM && furti_in_angulo(c, x, z))
            {
                frange;                          /* armarium motum */
            }
            harena_formam_locare(index, sors % III == ZEPHYRUM
                ? &p->amphorae : sors % III == I ? &p->arca
                : &p->dolium, x, 0.0f, z, sors % III == I
                ? (f32)(sors % IV) * PI * 0.5f : gyrus);
            frange;
        casus 't':
            /* cellae II x II: a prima tantum */
            si (   (!columna || c->cellae[ordo][columna - 1] != 't')
                && (!ordo || c->cellae[ordo - 1][columna] != 't'))
            {
                harena_formam_locare(index, &p->mensa, x + 0.5f, 0.0f,
                    z + 0.5f, 0.0f);
            }
            frange;
        casus 'v':
            harena_formam_locare(index, &p->terra, x, 0.0f, z, 0.0f);
            si (sors < XLII)
            {
                /* rapa vera: eadem quae rapulum latens */
                forma_locanda_addere(index,
                    &p->asseclae.simulacra[p->f->forma], x, -0.32f,
                    z, gyrus);
            }
            alioquin si (sors < LXXX)
            {
                harena_formam_locare(index, &p->folia, x, 0.0f, z,
                    gyrus);
            }
            frange;
        ordinarius:
            frange;
    }
}

interior vacuum
_aulam_locare (
    HarenaFurtiPictura* p,
         StatuaLocatae* index)
{
    constans FurtiCampus* c = &p->f->campus;
                     s32  j;
                     s32  k;

    per (j = 0; j < II; j++)
    {
        per (k = 0; k < III; k++)
        {
            harena_formam_locare(index, &p->solum[(j + k) % VARIAE],
                ((f32)k - 1.0f) * TEGULA, 0.0f, ((f32)j - 0.5f)
                * TEGULA, 0.0f);
        }
    }
    /* muri duo ab oculo remoti: -z et +x */
    per (k = 0; k < MURI_X; k++)
    {
        harena_formam_locare(index, &p->muri[k % VARIAE], ((f32)k
            - 2.5f) * MURI_LATUS, 0.0f, -FURTI_ORDINES * 0.5f - 0.5f,
            0.0f);
    }
    per (k = 0; k < MURI_Z; k++)
    {
        harena_formam_locare(index, &p->muri[(k + 1) % VARIAE],
            FURTI_COLUMNAE * 0.5f + 0.5f, 0.0f, ((f32)k - 1.5f)
            * MURI_LATUS, -PI * 0.5f);
    }
    per (j = 0; j < FURTI_ORDINES; j++)
    {
        per (k = 0; k < FURTI_COLUMNAE; k++)
        {
            _cellam_locare(p, index, k, j);
        }
    }
    harena_formam_locare(index, &p->lucerna, -5.4f, 0.0f, -9.4f, 0.0f);
    harena_formam_locare(index, &p->lucerna, 5.4f, 0.0f, -9.4f, 0.0f);
    harena_formam_locare(index, &p->tapetum, c->tapetum[I].x, 0.0f,
        c->tapetum[I].z, 0.0f);
    si (p->f->armarium > 0.0f)
    {
        harena_formam_locare(index, &p->ostium, c->armarium.x, 0.0f,
            -FURTI_ORDINES * 0.5f, 0.0f);
    }
    harena_formam_locare(index, &p->armarium, c->armarium.x
        + c->armarii_iter * p->f->armarium, 0.0f, c->armarium.z, 0.0f);
}

/* res supina et compressa: ab oculo ut pictura in charta videtur */
interior vacuum
_picturam_rei_locare (
    HarenaFurtiPictura* p,
         StatuaLocatae* index,
     constans FurtiRes* r)
{
    f32 ad_x;
    f32 ad_z;
    f32 gyrus;

    harena_directio_mundi(0.0f, 1.0f, &ad_x, &ad_z);
    gyrus = (f32)atan2((f64)-ad_x, (f64)-ad_z);
    harena_formam_locare(index, &p->charta, r->locus_x, 0.0f,
        r->locus_z, 0.0f);
    si (r->status == FURTI_RES_REDDITA)
    {
        redde;
    }
    _locare(index, &p->res[r->genus], stereometria_multiplicare(
        _trs(r->locus_x - ad_x * 0.42f, 0.075f, r->locus_z - ad_z
        * 0.42f, gyrus, 1.0f, 0.05f, 1.0f),
        stereometria_rotatio_x(-PI * 0.5f)));
}

interior vacuum
_rem_locare (
    HarenaFurtiPictura* p,
         StatuaLocatae* index,
                   i32  k,
                   f32  pars,
                   f32  mundi)
{
    constans FurtiRes* r = &p->f->res[k];
                  f32  x = p->rerum_prius[k][ZEPHYRUM]
                      + (p->rerum_nunc[k][ZEPHYRUM]
                      - p->rerum_prius[k][ZEPHYRUM]) * pars;
                  f32 z = p->rerum_prius[k][I] + (p->rerum_nunc[k][I]
                      - p->rerum_prius[k][I]) * pars;
                  f32 y      = 0.0f;
                  f32 gyrus  = -PI * 0.25f; /* latus ad oculum */

    si (r->status == FURTI_RES_REDDITA)
    {
        f32 t = ((f32)r->gradus + pars) / (f32)SALTUS_GRADUS;

        t = t > 1.0f ? 1.0f : t;
        x = x + (r->locus_x - x) * t;
        z = z + (r->locus_z - z) * t;
        y = 0.07f + 4.0f * t * (1.0f - t) * 0.9f;
    }
    alioquin si (r->status == FURTI_RES_PORTATUR)
    {
        y = ONUS_ALTUM + 0.04f * (f32)sin((f64)(mundi * 9.0f));
    }
    alioquin si (r->status == FURTI_RES_TRAHITUR)
    {
        /* trahitur inclinata et titubans */
        gyrus  = (f32)atan2((f64)(p->nunc[ZEPHYRUM] - x),
            (f64)(p->nunc[I] - z)) + (p->f->it ? 0.12f
            * (f32)sin((f64)(mundi * 13.0f)) : 0.0f);
    }
    alioquin
    {
        harena_formam_locare(index, &p->orbis, x, 0.0f, z, 0.0f);
    }
    harena_formam_locare(index, &p->res[r->genus], x, y, z, gyrus);
}

interior vacuum
_machinam_locare (
       HarenaFurtiPictura* p,
            StatuaLocatae* index,
    constans FurtiMachina* m,
                      f32  mundi)
{
    f32 frons  = PI * -0.25f;           /* ad oculum */
    f32 y      = 0.0f;
    f32 gyrus  = frons;

    si (m->agit)
    {
        gyrus = m->genus == FURTI_CACABUS ? frons + 0.09f
            * (f32)sin((f64)(mundi * 34.0f)) : (f32)fmod((f64)(mundi
            * (m->genus == FURTI_MUSICA ? 2.4f : 7.0f)), 2.0 * PI);
        y = m->genus == FURTI_CACABUS ? 0.03f * (f32)fabs(
            sin((f64)(mundi * 27.0f))) : 0.0f;
    }
    alioquin si (!m->quiescit)
    {
        harena_formam_locare(index, &p->orbis, m->x, 0.0f, m->z, 0.0f);
    }
    harena_formam_locare(index, &p->machinae[m->genus], m->x, 0.0f,
        m->z, frons);
    harena_formam_locare(index, &p->rotae[m->genus], m->x, y, m->z,
        gyrus);
}

interior vacuum
_corvum_locare (
    HarenaFurtiPictura* p,
         StatuaLocatae* index,
                   f32  mundi)
{
    constans FurtiCorvus* c = &p->f->corvus;
             HarenaForma  forma;
                     f32  y = 0.0f;

    forma.statua    = p->corvi[p->corvus];
    forma.matrices  = p->corvi_matrices[p->corvus];
    statua_positura(p->corvi[p->corvus], c->it ? INCOLAE_CYCLUS_GRESSUS
        : c->loquitur || c->gestus ? INCOLAE_CYCLUS_SERMO
        : INCOLAE_CYCLUS_QUIES, mundi, p->corvi_matrices[p->corvus]);
    si (c->gestus && !c->it)
    {
        y = 0.22f * (f32)fabs(sin((f64)(mundi * 8.0f)));
    }
    harena_formam_locare(index, &forma, c->x, y, c->z,
        (f32)atan2((f64)c->ante_x, (f64)c->ante_z));
}

interior vacuum
_rapulum_locare (
    HarenaFurtiPictura* p,
         StatuaLocatae* index,
                   f32  pars,
                   f32  mundi)
{
        constans HarenaFurtum* f = p->f;
                      Assecla  c;
                          f32  x = p->prius[ZEPHYRUM]
                              + (p->nunc[ZEPHYRUM]
                              - p->prius[ZEPHYRUM]) * pars;
                          f32 z = p->prius[I] + (p->nunc[I]
                              - p->prius[I]) * pars;
                          f32 angulus = (f32)atan2((f64)p->ante_x,
                              (f64)p->ante_z);

    si (f->iacet)
    {
        /* volvitur, deinde surgit */
        f32 t               = 1.0f - (f32)f->iacet / 50.0f;
        FormaLocanda forma  = p->asseclae.simulacra[p->f->forma];
        StatuaLocata l;
        f32 volutus = t < 0.6f ? t / 0.6f * 2.0f * PI + PI * 0.5f
            : t < 0.85f ? PI * 0.5f : (1.0f - t) / 0.15f * PI * 0.5f;

        memset(&l, ZEPHYRUM, magnitudo(l));
        l.statua    = forma.statua;
        l.matrices  = forma.matrices;
        l.locatio   = stereometria_multiplicare(
            stereometria_multiplicare(stereometria_multiplicare(
            stereometria_translatio(_v(x, 0.4f + (t < 0.6f ? 1.2f * t
            * (0.6f - t) * 4.0f : 0.0f), z)),
            stereometria_rotatio_y(angulus)),
            stereometria_rotatio_x(-volutus)),
            forma_locanda_locatio(&forma, 0.0f, -0.4f, 0.0f, 0.0f));
        (vacuum)statua_locatae_addere(index, &l);
        redde;
    }
    si (f->latet && !f->sub_mensa)
    {
        forma_locanda_addere(index,
            &p->asseclae.simulacra[p->f->forma], x, -0.32f, z,
            angulus);
        redde;
    }
    memset(&c, ZEPHYRUM, magnitudo(c));
    c.adest  = VERUM;
    c.forma  = f->forma;
    c.x      = x;
    c.z      = z;
    /* pipiens salit */
    si (f->cantat)
    {
        /* saltitat, cum altitudine vocis altius */
        c.y = (0.10f + 0.06f * f->cantus_y) * (f32)fabs(sin((f64)(mundi
            * 7.0f)));
    }
    si (f->pipitus_mora > XL)
    {
        f32 t = (60.0f - (f32)f->pipitus_mora) / 20.0f;

        c.y = 4.0f * t * (1.0f - t) * 0.5f;
    }
    c.ante_x = p->ante_x;
    c.ante_z = p->ante_z;
    c.currit = f->it;
    c.passus = f->passus_iter;
    asseclam_locare(&p->asseclae, index, ZEPHYRUM, &c, mundi);
}

interior vacuum
_omnia_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
       HarenaFurtiPictura* p = (HarenaFurtiPictura*)datum;
                      f32  pars = mundi / PUGNA_DT - (f32)p->passus
                          + 1.0f;
                      i32 k;

    pars = pars < 0.0f ? 0.0f : pars > 1.0f ? 1.0f : pars;
    _aulam_locare(p, index);
    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        _picturam_rei_locare(p, index, &p->f->res[k]);
        _rem_locare(p, index, k, pars, mundi);
    }
    per (k = ZEPHYRUM; k < FURTI_MACHINAE; k++)
    {
        _machinam_locare(p, index, &p->f->machinae[k], mundi);
    }
    _corvum_locare(p, index, mundi);
    _rapulum_locare(p, index, pars, mundi);
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_loca_servare (
    HarenaFurtiPictura* p,
        constans Pugna* pugna,
                   b32  nova)
{
    constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
                      i32  k;

    p->prius[ZEPHYRUM]  = nova ? a->x : p->nunc[ZEPHYRUM];
    p->prius[I]         = nova ? a->z : p->nunc[I];
    p->nunc[ZEPHYRUM]   = a->x;
    p->nunc[I]          = a->z;
    p->ante_x           = a->ante_x;
    p->ante_z           = a->ante_z;
    p->pugna            = pugna;
    p->passus           = pugna->passus;
    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        constans FurtiRes* r     = &p->f->res[k];
                      b32  salit = nova || p->f->eventus.domum
                          == (s32)k;

        p->rerum_prius[k][ZEPHYRUM] = salit ? r->x
            : p->rerum_nunc[k][ZEPHYRUM];
        p->rerum_prius[k][I]        = salit ? r->z
            : p->rerum_nunc[k][I];
        p->rerum_nunc[k][ZEPHYRUM]  = r->x;
        p->rerum_nunc[k][I]         = r->z;
    }
}

vacuum
harena_furti_picturam_incipere (
       HarenaFurtiPictura* p,
            HarenaPictura* pictura,
    constans HarenaFurtum* f,
           constans Pugna* pugna,
                      i32  semen)
{
    p->f       = f;
    p->corvus  = _cellae_sors((s32)semen, (s32)p->f->circuitus, CORVI);
    _loca_servare(p, pugna, VERUM);
    harena_picturam_locum_ponere(pictura, _omnia_locare, p);
    harena_picturam_spectrum_ponere(pictura, ZEPHYRUM, FALSUM);
    harena_picturam_athletam_celare(pictura, ZEPHYRUM, VERUM);
    harena_picturae_focum_ponere(pictura, 0.0f, 0.0f, 0.0f);
}

vacuum
harena_furti_picturam_dimittere (
    HarenaFurtiPictura* p,
         HarenaPictura* pictura)
{
    si (p->f)
    {
        harena_picturam_athletam_celare(pictura, ZEPHYRUM, FALSUM);
        p->f = NIHIL;
    }
}

interior vacuum
_machinam_spargere (
            HarenaPictura* pictura,
    constans FurtiMachina* m)
{
    si (!m->agit)
    {
        redde;
    }
    si (m->genus == FURTI_ASPERSORIUM && m->gradus % IV == ZEPHYRUM)
    {
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_GLACIEI, m->x,
            1.0f, m->z, VI, 6.5f, 0.2f, 1.0f);
    }
    si (m->genus == FURTI_CACABUS && m->gradus % VII == ZEPHYRUM)
    {
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_NEBULAE,
            m->x + 0.35f, 1.1f, m->z, II, 1.2f, 0.3f, 0.7f);
    }
    si (m->genus == FURTI_MUSICA && m->gradus % XVI == ZEPHYRUM)
    {
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_STELLAE, m->x,
            1.1f, m->z, II, 2.2f, 0.2f, 0.9f);
    }
}

/* notae a cantante surgunt, custodes capti scintillant */
interior vacuum
_cantum_spargere (
     constans HarenaFurtum* f,
             HarenaPictura* pictura,
            constans Pugna* pugna)
{
    constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
                      i32  k;

    si (f->cantat && f->cantus_gradus % X == I)
    {
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_FULGORIS, a->x,
            0.9f + 0.4f * (f->cantus_y + 1.0f), a->z, I, 1.8f, 0.2f,
            1.0f);
    }
    per (k = ZEPHYRUM; k < FURTI_CUSTODES; k++)
    {
        constans FurtiCustos* g = &f->custodes[k];

        si (   g->adest && g->opus == CUSTOS_AUSCULTAT
            && (f->passus + k * VII) % XXXII == ZEPHYRUM)
        {
            constans PugnaCreatura* c = &pugna->creaturae[g->creatura];

            harena_picturam_spargere(pictura, HARENA_FRUSTUM_STELLAE,
                c->x, 1.5f, c->z, I, 0.8f, 0.17f, 0.9f);
        }
    }
}

vacuum
harena_furti_picturam_gradui (
    HarenaFurtiPictura* p,
         HarenaPictura* pictura,
        constans Pugna* pugna)
{
       constans FurtiEventus* e = &p->f->eventus;
       constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
                         i32  k;

    _loca_servare(p, pugna, FALSUM);
    cantus_virgae_manum_movere(&p->cantus, p->f->cantat,
        p->f->cantus_x, p->f->cantus_y);
    _cantum_spargere(p->f, pictura, pugna);
    per (k = ZEPHYRUM; k < FURTI_MACHINAE; k++)
    {
        _machinam_spargere(pictura, &p->f->machinae[k]);
    }
    si (e->tactum)
    {
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_STELLAE, a->x,
            0.8f, a->z, VIII, 4.0f, 0.3f, 0.7f);
        harena_picturam_quatere(pictura, 0.12f);
    }
    si (e->latuit && !p->f->sub_mensa)
    {
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_PULVERIS, a->x,
            0.1f, a->z, V, 1.6f, 0.3f, 0.4f);
    }
    si (e->capta >= 0 || e->relicta >= 0)
    {
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_PULVERIS, a->x,
            0.1f, a->z, III, 1.4f, 0.25f, 0.35f);
    }
    si (e->reddita >= 0)
    {
        constans FurtiRes* r = &p->f->res[e->reddita];

        harena_picturam_spargere(pictura, HARENA_FRUSTUM_STELLAE,
            r->locus_x, 0.6f, r->locus_z, X, 4.5f, 0.26f, 0.8f);
    }
    si (p->f->tenet >= 0 && p->f->it && p->f->passus % IX == ZEPHYRUM)
    {
        constans FurtiRes* r = &p->f->res[p->f->tenet];

        harena_picturam_spargere(pictura, HARENA_FRUSTUM_PULVERIS, r->x,
            0.05f, r->z, I, 0.7f, 0.22f, 0.4f);
    }
    si (   p->f->phasis      == FURTUM_PELLIT
        && p->f->gradus % VI == ZEPHYRUM)
    {
        constans FurtiCampus* c = &p->f->campus;

        harena_picturam_spargere(pictura, HARENA_FRUSTUM_PULVERIS,
            c->armarium.x + c->armarii_iter * p->f->armarium, 0.1f,
            c->armarium.z + 0.4f, II, 1.8f, 0.35f, 0.5f);
        harena_picturam_quatere(pictura, 0.03f);
    }
}

/* soni breves iterati: aqua, sibilus, cantilena */
interior vacuum
_machinam_sonare (
    constans FurtiMachina* m,
              HarenaSonus* sonus)
{
    /* gradus scalae; C: silet */
    hic_manens constans i32 CANTILENA[XVI] = {
        VII, IV, VII, IV, IX, VII, V, II, V, II, V, C, IV, II, I, C
    };
    i32 nota;

    si (!m->agit)
    {
        redde;
    }
    si (m->genus == FURTI_ASPERSORIUM && m->gradus % L == I)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_ASPERGO);
    }
    si (m->genus == FURTI_CACABUS && m->gradus % XL == I)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_VAPOR);
    }
    si (m->genus == FURTI_MUSICA && m->gradus % XIV == I)
    {
        nota = CANTILENA[(m->gradus / XIV) % XVI];
        si (nota < HARENA_SONUS_SCALAE)
        {
            harena_sonum_scalae(sonus, nota);
        }
    }
}

vacuum
harena_furtum_sonare (
    constans HarenaFurtum* f,
              HarenaSonus* sonus)
{
    constans FurtiEventus* e = &f->eventus;
                      i32  k;

    per (k = ZEPHYRUM; k < FURTI_MACHINAE; k++)
    {
        _machinam_sonare(&f->machinae[k], sonus);
    }
    harena_sonum_cantus(sonus, f->cantat, f->cantus_x, f->cantus_y);
    si (e->sistitur >= 0)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_EXSTINGUITUR);
    }
    si (e->accensa >= 0)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_VALVA);
    }
    si (e->capta >= 0)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_EMPTIO);
    }
    si (e->relicta >= 0 || e->domum >= 0)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_FIGITUR);
    }
    si (e->reddita >= 0)
    {
        harena_sonum_scalae(sonus, harena_furti_redditae(f) * III);
        harena_sonum_rei(sonus, HARENA_SONUS_SANAT);
    }
    si (e->pipiit)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_RESILIT);
    }
    si (e->negatum)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_NEGAT);
    }
    si (e->tactum)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_SOLVITUR);
    }
    si (e->latuit)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_GERMINAT);
    }
    si (e->dubitant)
    {
        harena_sonum_scalae(sonus, ZEPHYRUM);
    }
    si (e->exclamant)
    {
        harena_sonum_scalae(sonus, XII);
    }
    si (e->pellitur)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_STRIDOR);
    }
    si (e->patuit)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_VALVA);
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

/* bulla bullam non tegit: ascendit donec locus vacet */
interior vacuum
_voces_scribere (
     constans HarenaFurtum* f,
    constans HarenaPictura* pictura,
      constans HarenaMores* visus,
          constans Pictrix* pictrix,
           HarenaScriptura* s)
{
    Fines occupata[FURTI_VOCES];
      i32 numerus = ZEPHYRUM;
      i32 j;
      i32 k;

    per (k = ZEPHYRUM; k <= FURTI_VOX_CORVI; k++)
    {
        constans HarenaVox* vox = &f->voces[k];
                     Fines  g;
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
            g      = _bullae_fines(vox, s, x, y);
            vacat  = VERUM;
            per (j = ZEPHYRUM; j < numerus && vacat; j++)
            {
                vacat = !_tangunt(&g, &occupata[j]);
            }
            si (!vacat && g.summa <= XVII)
            {
                frange;
            }
            y -= vacat ? 0 : 2;
        }
        si (vacat)
        {
            harena_scriptura_vocem(s, vox, x, y);
            occupata[numerus++] = g;
        }
    }
}

/* "?" et "!" super capita, dum tacent */
interior vacuum
_signa_scribere (
    constans HarenaFurtiPictura* p,
         constans HarenaPictura* pictura,
           constans HarenaMores* visus,
               constans Pictrix* pictrix,
                         HarenaScriptura* s)
{
    i32 k;

    per (k = ZEPHYRUM; k < FURTI_CUSTODES; k++)
    {
          constans FurtiCustos* g = &p->f->custodes[k];
        constans PugnaCreatura* c;
                           b32  petit;
                           s32  x;
                           s32  y;

        si (   !g->adest || p->f->voces[k].adest
            || g->opus < CUSTOS_QUAERIT || g->opus == CUSTOS_PORTAT
            || g->opus == CUSTOS_AUSCULTAT)
        {
            perge;
        }
        c      = &p->pugna->creaturae[g->creatura];
        petit  = g->opus == CUSTOS_EXCLAMAT || g->opus == CUSTOS_PETIT;
        si (   _in_tabula(pictura, visus, pictrix, s, c->x, 1.7f, c->z,
            &x, &y) && x > VI && y > XVI
            && x < (s32)s->tabula->latitudo - XII
            && y < (s32)s->tabula->altitudo)
        {
            _scribere(s, (i32)(x - 6), (i32)(y - 14), petit ? RUBER
                : FLAVUS, II, petit ? "!" : "?");
        }
    }
}

interior vacuum
_indicem_scribere (
    constans HarenaFurtum* f,
          HarenaScriptura* s)
{
    character textus[LXIV];
          i32 k;

    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        constans FurtiRes* r = &f->res[k];

        sprintf(textus, "%c %s", r->status == FURTI_RES_REDDITA ? '+'
            : r->status == FURTI_RES_TRAHITUR ? '>' : '-',
            harena_furti_titulus(r->genus));
        _scribere(s, VI, VI + k * XI, r->status == FURTI_RES_REDDITA
            ? VIRIDIS : r->status == FURTI_RES_TRAHITUR ? FLAVUS
            : ALBUS, I, textus);
    }
    si (f->profunditas > ZEPHYRUM)
    {
        sprintf(textus, "Floor %d", f->profunditas);
    }
    alioquin
    {
        sprintf(textus, "Level %u", f->circuitus);
    }
    _scribere(s, s->tabula->latitudo - VI - (i32)strlen(textus) * VI,
        VI, PALLIDUS, I, textus);
}

interior vacuum
_rectangulum (
    HarenaScriptura* s,
                s32  x,
                s32  y,
                s32  latum,
                s32  altum,
                i32  color)
{
    s32 a;
    s32 b;

    per (b = y; b < y + altum; b++)
    {
        per (a = x; a < x + latum; a++)
        {
            si (   a >= ZEPHYRUM && b >= ZEPHYRUM
                && a < (s32)s->tabula->latitudo
                && b < (s32)s->tabula->altitudo)
            {
                tabula_pixelorum_ponere_pixelum(s->tabula, (i32)a,
                    (i32)b, color);
            }
        }
    }
}

/* scala altitudinis iuxta cantantem: gradus notae sunt, globus vox */
interior vacuum
_scalam_scribere (
    constans HarenaFurtiPictura* p,
         constans HarenaPictura* pictura,
           constans HarenaMores* visus,
                 constans Pugna* pugna,
               constans Pictrix* pictrix,
                HarenaScriptura* s)
{
    constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
                      s32  x;
                      s32  y;
                      s32  k;
                      s32  altitudo;

    si (   !p->f->cantat || !p->cantus.sonat || !_in_tabula(pictura,
        visus, pictrix, s, a->x, 0.6f, a->z, &x, &y))
    {
        redde;
    }
    x += 18;
    _rectangulum(s, x - 3, y - 28, 19, 57, RGBA(X, XIV, XX, CC));
    per (k = -12; k <= 12; k++)
    {
        f32 nota = CANTUS_VIRGAE_MEDIUM + (f32)k;

        si (cantus_virgae_nota_proxima(nota) == nota)
        {
            _rectangulum(s, x, y - k * 2, 13, 1, k % 12 ? PALLIDUS
                : ALBUS);
        }
    }
    altitudo = (s32)((cantus_virgae_nota_audita(&p->cantus)
        - CANTUS_VIRGAE_MEDIUM) * 2.0f);
    altitudo  = altitudo > 25 ? 25 : altitudo < -25 ? -25 : altitudo;
    k         = 4 + (s32)(p->f->cantus_x * 4.0f);
    _rectangulum(s, x + k, y - altitudo - 2, 5, 5, FLAVUS);
    _rectangulum(s, x + k + 1, y - altitudo - 1, 2, 2, ALBUS);
}

vacuum
harena_furtum_scribere (
    HarenaFurtiPictura* p,
constans HarenaPictura* pictura,
  constans HarenaMores* visus,
        constans Pugna* pugna,
      constans Pictrix* pictrix,
       HarenaScriptura* s)
{
    constans HarenaFurtum* f = p->f;
                character  textus[LXIV];
                      s32  proxima;
                      s32  machina;

    si (s->tacet)
    {
        redde;
    }
    _indicem_scribere(f, s);
    si (s->pausa || pugna->exitus != PUGNA_PUGNATUR)
    {
        redde;
    }
    _signa_scribere(p, pictura, visus, pictrix, s);
    _voces_scribere(f, pictura, visus, pictrix, s);
    _scalam_scribere(p, pictura, visus, pugna, pictrix, s);
    proxima = harena_furti_proxima(f, pugna);
    machina = harena_furti_machina_proxima(f, pugna);
    si (f->phasis == FURTUM_PATET)
    {
        _medium(s, s->tabula->altitudo - XVI, FLAVUS, I,
            "The way is open");
    }
    alioquin si (f->cantat)
    {
        _medium(s, s->tabula->altitudo - XVI, FLAVUS, I,
            "Up and down bends the song");
    }
    alioquin si (f->latet)
    {
        _medium(s, s->tabula->altitudo - XVI, VIRIDIS, I, "Hidden");
    }
    alioquin si (machina >= 0)
    {
        sprintf(textus, s->tactus ? "Turn on the %s"
            : "Strike: turn on the %s",
            harena_furti_machinae_titulus(f->machinae[machina].genus));
        _medium(s, s->tabula->altitudo - XVI, ALBUS, I, textus);
    }
    alioquin si (proxima >= 0)
    {
        sprintf(textus, s->tactus ? "Grab the %s"
            : "Strike: take the %s",
            harena_furti_titulus(f->res[proxima].genus));
        _medium(s, s->tabula->altitudo - XVI, ALBUS, I, textus);
    }
}
