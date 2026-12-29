/* harena_hypogeum_pictura.c - vide harena_hypogeum_pictura.h */

#include "harena_hypogeum_pictura.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265f
#define OCULI_GYRUS       45.0f     /* idem ac harena_pictura.c */
#define SOLA_VARIA        III
#define MURI_VARII        III
#define PALLIA            IV        /* colores soli per profunditatem */
#define MURI_ALTITUDO     1.5f
#define MURI_IMUM         (-1.0f)   /* infra tesseras */
#define DEMISSIO          1.15f     /* murus propinquus: 0.35 manet */
#define DEMISSIO_GRADUS   0.14f
#define MURI_LONGITUDO    11.0f     /* angulos columnae tenent */
#define PORTAE_LAPSUS     1.9f
#define PORTAE_TEMPUS     0.7f
#define RUDERUM_ORTUS     1.6f      /* secundae quibus tolluntur */
#define COLUMNAE_X        (HYPOGEUM_COLUMNAE + I)
#define COLUMNAE_Z        (HYPOGEUM_ORDINES + I)

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Forma;

structura HarenaHypogeumPictura {
                    Piscina* piscina;
                      Forma  fundus;
                      Forma  sola[PALLIA][SOLA_VARIA];
                      Forma  demersum[PALLIA];
                      Forma  muri[MURI_VARII];
                      Forma  ostium;
                      Forma  columna;
                      Forma  lucernae;
                      Forma  lucernae_ostii;
                      Forma  porta;
                      Forma  clavis;
                      Forma  scala;
                      Forma  trochlea;
                      Forma  corbis;
                      Forma  rudera;
    constans HarenaHypogeum* h;
                        f32  demissi[HARENA_HYPOGEUM_MURI];
                        f32  axis_x;        /* signum: ab oculo */
                        f32  axis_z;
};


/* ==================================================
 * Formae
 * ================================================== */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior b32
_finire (
           Piscina* piscina,
    StatuaStructor* s,
             Forma* forma)
{
    Statua* statua = statua_structor_finire(s);

    si (!statua)
    {
        redde FALSUM;
    }
    forma->statua    = statua;
    forma->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

/* materia quae ipsa lucet: post finem ponitur */
interior vacuum
_accendere (
    Forma* forma,
      s32  materia)
{
    forma->statua->materiae[materia].emissiva = VERUM;
}

/* vertices communes, colores materiarum multiplicati */
interior b32
_pallium_dare (
           Piscina* piscina,
    constans Forma* prima,
             Forma* nova,
      constans f32* color)
{
    Statua* s = (Statua*)piscina_allocare_ordinatum(piscina,
        magnitudo(*s), VIII);
       i32 k;
       i32 j;

    si (!s)
    {
        redde FALSUM;
    }
    *s           = *prima->statua;
    s->materiae  = (StatuaMateria*)piscina_allocare_ordinatum(piscina,
        s->materiarum * magnitudo(StatuaMateria), VIII);
    si (!s->materiae)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->materiarum; k++)
    {
        s->materiae[k] = prima->statua->materiae[k];
        per (j = ZEPHYRUM; j < III && !s->materiae[k].emissiva; j++)
        {
            s->materiae[k].color[j] *= color[j];
        }
    }
    nova->statua    = s;
    nova->matrices  = prima->matrices;
    redde VERUM;
}

interior vacuum
_colores (
    StatuaStructor* s,
              Sors* sors,
               s32* materiae,
               i32  numerus,
               f32  r,
               f32  g,
               f32  b)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 u = 0.86f + sors_f32(sors) * 0.28f;

        materiae[k] = statua_structor_materia(s, r * u, g * u, b * u,
            FALSUM);
    }
}

/* cubiculi solum XII x XII; @foramen: scala deorsum in medio */
interior b32
_solum_struere (
    HarenaHypogeumPictura* p,
                    Forma* forma,
                      i32  semen,
                      b32  foramen)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
              Sors  sors;
               s32  solum[VI];
               s32  lapis[II];
               s32  filum;
               s32  imum;
               i32  k;
               s32  x;
               s32  z;

    sors_seminare(&sors, (i64)semen, ZEPHYRUM);
    _colores(s, &sors, solum, VI, 74.0f, 92.0f, 100.0f);
    _colores(s, &sors, lapis, II, 112.0f, 122.0f, 138.0f);
    filum  = statua_structor_materia(s, 96.0f, 214.0f, 226.0f, FALSUM);
    imum   = statua_structor_materia(s, 14.0f, 20.0f, 28.0f, FALSUM);
    per (z = -VI; z < VI; z++)
    {
        per (x = -VI; x < VI; x++)
        {
            f32 h = sors_f32(&sors) * 0.03f;

            si (foramen && x >= -I && x < I && z >= -I && z < I)
            {
                perge;
            }
            statua_structor_capsa(s, solum[sors_intra(&sors, VI)],
                _v((f32)x + 0.5f, -0.2f, (f32)z + 0.5f),
                _v(0.95f, 0.17f + h, 0.95f));
        }
    }
    si (foramen)
    {
        /* gradus ab oculo recedentes descendunt */
        per (k = ZEPHYRUM; k < IV; k++)
        {
            statua_structor_capsa(s, lapis[k % II], _v(0.0f, -1.4f,
                p->axis_z * ((f32)k * 0.5f - 0.75f)), _v(2.0f,
                1.15f - (f32)k * 0.28f, 0.5f));
        }
        statua_structor_capsa(s, imum, _v(0.0f, -1.4f,
            p->axis_z * 1.02f), _v(2.0f, 1.2f, 0.04f));
        statua_structor_capsa(s, imum, _v(p->axis_x * 1.02f, -1.4f,
            0.0f), _v(0.04f, 1.2f, 2.0f));
        per (k = ZEPHYRUM; k < IV; k++)
        {
            f32 a = k % II ? 1.12f : -1.12f;
            f32 b = k / II ? 1.12f : -1.12f;

            statua_structor_capsa(s, lapis[I], _v(a, 0.0f, b),
                _v(0.28f, 0.42f, 0.28f));
            statua_structor_gleba(s, filum, _v(a, 0.55f, b),
                _v(0.12f, 0.16f, 0.12f), 0.1f, k + I);
        }
        /* rimae lucentes a foramine */
        per (k = ZEPHYRUM; k < X; k++)
        {
            f32 angulus  = (f32)k * 0.628f + sors_f32(&sors) * 0.4f;
            f32 radius   = 1.7f;
            i32 j;

            per (j = ZEPHYRUM; j < IV; j++)
            {
                f32 l = 0.35f + sors_f32(&sors) * 0.3f;

                statua_structor_capsa(s, filum, _v(radius
                    * (f32)cos((f64)angulus), -0.02f, radius
                    * (f32)sin((f64)angulus)), _v(j % II ? l : 0.05f,
                    0.045f, j % II ? 0.05f : l));
                radius   += l * 0.8f;
                angulus  += (sors_f32(&sors) - 0.5f) * 0.35f;
            }
        }
    }
    si (!_finire(p->piscina, s, forma))
    {
        redde FALSUM;
    }
    _accendere(forma, filum);
    redde VERUM;
}

/* ordines lapidum ab @a ad @b secundum x, crassitudo I */
interior vacuum
_lapides_struere (
    StatuaStructor* s,
              Sors* sors,
      constans s32* materiae,
               f32  a,
               f32  b)
{
    f32 ordo;
    i32 linea = ZEPHYRUM;

    per (ordo = MURI_IMUM; ordo < MURI_ALTITUDO - 0.01f; ordo += 0.5f)
    {
        f32 u = a;

        dum (u < b - 0.01f)
        {
            f32 l        = linea % II && u < a + 0.01f ? 0.6f
                : 1.0f + sors_f32(sors) * 0.5f;
            f32 recessus = sors_f32(sors) * 0.06f;

            si (u + l > b - 0.4f)
            {
                l = b - u;
            }
            statua_structor_capsa(s, materiae[sors_intra(sors, IV)],
                _v(u + l * 0.5f, ordo, 0.0f), _v(l - 0.05f, 0.46f,
                1.0f - recessus));
            u += l;
        }
        linea++;
    }
}

interior b32
_murum_struere (
    HarenaHypogeumPictura* p,
                    Forma* forma,
                      i32  semen,
                      b32  ostium)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
              Sors  sors;
               s32  murus[IV];
               f32  l = MURI_LONGITUDO * 0.5f;
               f32  o = HARENA_HYPOGEUM_OSTIUM * 0.5f;

    sors_seminare(&sors, (i64)semen, I);
    _colores(s, &sors, murus, IV, 92.0f, 104.0f, 122.0f);
    si (ostium)
    {
        i32 k;

        _lapides_struere(s, &sors, murus, -l, -o);
        _lapides_struere(s, &sors, murus, o, l);
        /* postes ostii eminent, ut a longe videatur */
        per (k = ZEPHYRUM; k < II; k++)
        {
            f32 u = k ? o + 0.2f : -o - 0.2f;

            statua_structor_capsa(s, murus[k], _v(u, MURI_IMUM, 0.0f),
                _v(0.42f, MURI_ALTITUDO - MURI_IMUM + 0.3f, 1.12f));
        }
    }
    alioquin
    {
        _lapides_struere(s, &sors, murus, -l, l);
    }
    redde _finire(p->piscina, s, forma);
}

/* lucernae a latere +z muri */
interior b32
_lucernas_struere (
    HarenaHypogeumPictura* p,
                    Forma* forma,
                      f32  distantia)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  ferrum = statua_structor_materia(s, 70.0f, 78.0f,
                   92.0f, FALSUM);
               s32 lux = statua_structor_materia(s, 255.0f, 196.0f,
                   110.0f, FALSUM);
               i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? distantia : -distantia;

        statua_structor_capsa(s, ferrum, _v(u, 0.75f, 0.62f),
            _v(0.3f, 0.12f, 0.3f));
        statua_structor_gleba(s, lux, _v(u, 1.05f, 0.62f),
            _v(0.13f, 0.2f, 0.13f), 0.15f, k + I);
    }
    si (!_finire(p->piscina, s, forma))
    {
        redde FALSUM;
    }
    _accendere(forma, lux);
    redde VERUM;
}

interior b32
_res_struere (
    HarenaHypogeumPictura* p)
{
    StatuaStructor* s;
               s32  a;
               s32  b;
               s32  c;
               i32  k;

    /* fundus: obscurum late circum */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 22.0f, 34.0f, 42.0f, FALSUM);
    statua_structor_capsa(s, a, _v(0.0f, -2.6f, 0.0f),
        _v(140.0f, 1.0f, 140.0f));
    si (!_finire(p->piscina, s, &p->fundus))
    {
        redde FALSUM;
    }

    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 104.0f, 116.0f, 134.0f, FALSUM);
    b = statua_structor_materia(s, 86.0f, 97.0f, 114.0f, FALSUM);
    statua_structor_capsa(s, b, _v(0.0f, MURI_IMUM, 0.0f),
        _v(1.1f, MURI_ALTITUDO - MURI_IMUM, 1.1f));
    statua_structor_capsa(s, a, _v(0.0f, MURI_ALTITUDO, 0.0f),
        _v(1.22f, 0.16f, 1.22f));
    si (!_finire(p->piscina, s, &p->columna))
    {
        redde FALSUM;
    }

    /* porta: clatri cum sera aurea, latitudo ostii secundum x */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 92.0f, 74.0f, 58.0f, FALSUM);
    b = statua_structor_materia(s, 240.0f, 190.0f, 74.0f, FALSUM);
    c = statua_structor_materia(s, 20.0f, 20.0f, 24.0f, FALSUM);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        statua_structor_capsa(s, a, _v(((f32)k - 3.0f) * 0.44f, 0.0f,
            0.0f), _v(0.14f, 1.62f, 0.14f));
    }
    statua_structor_capsa(s, a, _v(0.0f, 0.3f, 0.0f), _v(3.0f, 0.16f,
        0.2f));
    statua_structor_capsa(s, a, _v(0.0f, 1.25f, 0.0f), _v(3.0f, 0.16f,
        0.2f));
    statua_structor_capsa(s, b, _v(0.0f, 0.55f, 0.0f), _v(0.62f, 0.56f,
        0.36f));
    statua_structor_capsa(s, c, _v(0.0f, 0.7f, 0.0f), _v(0.12f, 0.26f,
        0.4f));
    si (!_finire(p->piscina, s, &p->porta))
    {
        redde FALSUM;
    }

    /* clavis: anulus, hasta, dentes; medium in origine */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 255.0f, 206.0f, 84.0f, FALSUM);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 angulus = (f32)k * PI * 0.25f;

        statua_structor_capsa(s, a, _v(0.2f * (f32)cos((f64)angulus),
            0.3f + 0.2f * (f32)sin((f64)angulus), 0.0f),
            _v(0.16f, 0.14f, 0.13f));
    }
    statua_structor_capsa(s, a, _v(0.0f, -0.55f, 0.0f), _v(0.12f, 0.75f,
        0.12f));
    statua_structor_capsa(s, a, _v(0.15f, -0.52f, 0.0f), _v(0.22f,
        0.12f, 0.12f));
    statua_structor_capsa(s, a, _v(0.12f, -0.28f, 0.0f), _v(0.16f,
        0.1f, 0.12f));
    si (!_finire(p->piscina, s, &p->clavis))
    {
        redde FALSUM;
    }
    _accendere(&p->clavis, a);

    /* scala sursum: unde lusor venit */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 118.0f, 130.0f, 148.0f, FALSUM);
    b = statua_structor_materia(s, 98.0f, 109.0f, 127.0f, FALSUM);
    per (k = ZEPHYRUM; k < V; k++)
    {
        statua_structor_capsa(s, k % II ? a : b, _v(0.0f, -0.05f,
            p->axis_z * ((f32)k - 2.0f) * 0.48f), _v(2.1f,
            0.05f + (f32)(k + I) * 0.34f, 0.48f));
    }
    statua_structor_capsa(s, b, _v(-1.12f, -0.05f, 0.0f),
        _v(0.16f, 0.4f, 2.4f));
    statua_structor_capsa(s, b, _v(1.12f, -0.05f, 0.0f),
        _v(0.16f, 0.4f, 2.4f));
    si (!_finire(p->piscina, s, &p->scala))
    {
        redde FALSUM;
    }

    /* rudera super scalam deorsum */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 128.0f, 134.0f, 144.0f, FALSUM);
    b = statua_structor_materia(s, 100.0f, 107.0f, 120.0f, FALSUM);
    c = statua_structor_materia(s, 82.0f, 88.0f, 101.0f, FALSUM);
    statua_structor_capsa(s, c, _v(0.0f, -0.4f, 0.0f), _v(1.9f, 0.62f,
        1.9f));
    statua_structor_capsa(s, a, _v(-0.42f, 0.1f, 0.3f), _v(0.95f, 0.7f,
        1.1f));
    statua_structor_capsa(s, b, _v(0.5f, 0.1f, 0.42f), _v(0.8f, 0.45f,
        0.9f));
    statua_structor_capsa(s, b, _v(-0.3f, 0.1f, -0.6f), _v(1.2f, 0.55f,
        0.6f));
    statua_structor_capsa(s, a, _v(0.55f, 0.1f, -0.45f), _v(0.75f, 0.9f,
        0.7f));
    statua_structor_gleba(s, c, _v(-0.35f, 0.9f, 0.15f), _v(0.36f,
        0.28f, 0.34f), 0.2f, III);
    statua_structor_gleba(s, a, _v(0.75f, 0.35f, 0.95f), _v(0.28f, 0.3f,
        0.26f), 0.2f, V);
    si (!_finire(p->piscina, s, &p->rudera))
    {
        redde FALSUM;
    }

    /* corbis lapidum in fune: sursum deorsum, cum trochlea movetur */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 150.0f, 104.0f, 62.0f, FALSUM);
    b = statua_structor_materia(s, 120.0f, 128.0f, 142.0f, FALSUM);
    statua_structor_capsa(s, a, _v(0.0f, 0.0f, 0.0f), _v(0.72f, 0.42f,
        0.72f));
    statua_structor_gleba(s, b, _v(0.0f, 0.46f, 0.0f), _v(0.3f, 0.2f,
        0.3f), 0.2f, II);
    si (!_finire(p->piscina, s, &p->corbis))
    {
        redde FALSUM;
    }

    /* trochlea: tignum, rota, funis */
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 122.0f, 86.0f, 56.0f, FALSUM);
    b = statua_structor_materia(s, 186.0f, 160.0f, 118.0f, FALSUM);
    c = statua_structor_materia(s, 96.0f, 104.0f, 118.0f, FALSUM);
    statua_structor_capsa(s, a, _v(0.0f, -0.05f, 0.0f), _v(1.6f, 0.3f,
        1.6f));
    statua_structor_capsa(s, a, _v(-0.68f, 0.2f, 0.0f), _v(0.18f, 2.0f,
        0.18f));
    statua_structor_capsa(s, a, _v(0.68f, 0.2f, 0.0f), _v(0.18f, 2.0f,
        0.18f));
    statua_structor_capsa(s, a, _v(0.0f, 2.15f, 0.0f), _v(1.7f, 0.2f,
        0.22f));
    statua_structor_capsa(s, c, _v(0.0f, 1.72f, 0.0f), _v(0.42f, 0.42f,
        0.16f));
    statua_structor_capsa(s, b, _v(0.0f, 0.25f, 0.0f), _v(0.07f, 1.6f,
        0.07f));
    redde _finire(p->piscina, s, &p->trochlea);
}

HarenaHypogeumPictura*
harena_hypogeum_pictura_creare (
    Piscina* piscina)
{
    /* glaucum, muscosum, violaceum, rubiginosum */
    hic_manens constans f32 COLORES[PALLIA][III] = {
        { 0.62f, 1.0f, 1.0f },
        { 0.85f, 1.05f, 0.55f },
        { 1.0f, 0.72f, 1.25f },
        { 1.45f, 0.78f, 0.55f }
    };
    HarenaHypogeumPictura* p;
       StereometriaVector  axis;
                      i32  j;
                      i32  k;

    p = (HarenaHypogeumPictura*)piscina_allocare_ordinatum(piscina,
        magnitudo(*p), VIII);
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina  = piscina;
    axis        = statua_oculi_axis(OCULI_GYRUS, 0.0f);
    p->axis_x   = axis.x > 0.0f ? 1.0f : -1.0f;
    p->axis_z   = axis.z > 0.0f ? 1.0f : -1.0f;
    per (k = ZEPHYRUM; k < SOLA_VARIA; k++)
    {
        Forma prima;

        si (!_solum_struere(p, &prima, XXIII + k, FALSUM))
        {
            redde NIHIL;
        }
        per (j = ZEPHYRUM; j < PALLIA; j++)
        {
            si (!_pallium_dare(piscina, &prima, &p->sola[j][k],
                COLORES[j]))
            {
                redde NIHIL;
            }
        }
    }
    {
        Forma prima;

        si (!_solum_struere(p, &prima, XL, VERUM))
        {
            redde NIHIL;
        }
        per (j = ZEPHYRUM; j < PALLIA; j++)
        {
            si (!_pallium_dare(piscina, &prima, &p->demersum[j],
                COLORES[j]))
            {
                redde NIHIL;
            }
        }
    }
    per (k = ZEPHYRUM; k < MURI_VARII; k++)
    {
        si (!_murum_struere(p, &p->muri[k], LX + k, FALSUM))
        {
            redde NIHIL;
        }
    }
    si (   !_murum_struere(p, &p->ostium, LXX, VERUM)
        || !_lucernas_struere(p, &p->lucernae, 2.9f)
        || !_lucernas_struere(p, &p->lucernae_ostii, 3.4f)
        || !_res_struere(p))
    {
        redde NIHIL;
    }
    redde p;
}


/* ==================================================
 * Gradus
 * ================================================== */

/* cubiculum muri ab oculo ultra murum, aut citra */
interior s32
_ultra (
    constans HarenaHypogeumPictura* p,
              constans HarenaMurus* m)
{
    redde (m->secundum_x ? p->axis_z : p->axis_x) > 0.0f ? m->b : m->a;
}

interior s32
_citra (
    constans HarenaHypogeumPictura* p,
              constans HarenaMurus* m)
{
    redde (m->secundum_x ? p->axis_z : p->axis_x) > 0.0f ? m->a : m->b;
}

interior f32
_meta_demissionis (
    constans HarenaHypogeumPictura* p,
           constans HarenaHypogeum* h,
                               i32  index)
{
    HarenaMurus m = harena_hypogeum_murus(h, index);

    s32 ultra      = _ultra(p, &m);

    /* cubicula sine persona NULLUM sunt, ut ultra muros externos */
    redde m.adest && (ultra == h->cubiculum || (ultra
        != HARENA_HYPOGEUM_NULLUM && ultra == h->cubiculum_socii))
        ? 1.0f : 0.0f;
}

vacuum
harena_hypogeum_picturam_incipere (
     HarenaHypogeumPictura* p,
   constans HarenaHypogeum* h)
{
    i32 k;

    p->h = h;
    per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_MURI; k++)
    {
        p->demissi[k] = _meta_demissionis(p, h, k);
    }
}

vacuum
harena_hypogeum_picturam_gradui (
     HarenaHypogeumPictura* p,
   constans HarenaHypogeum* h)
{
    i32 k;

    p->h = h;
    per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_MURI; k++)
    {
        p->demissi[k] += (_meta_demissionis(p, h, k) - p->demissi[k])
            * DEMISSIO_GRADUS;
    }
}


/* ==================================================
 * Locatio
 * ================================================== */

interior vacuum
_locare (
     StatuaLocatae* index,
    constans Forma* forma,
               f32  x,
               f32  y,
               f32  z,
               f32  angulus)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_multiplicare(stereometria_translatio(
        _v(x, y, z)), stereometria_rotatio_y(angulus));
    (vacuum)statua_locatae_addere(index, &l);
}

interior vacuum
_muros_locare (
    HarenaHypogeumPictura* p,
            StatuaLocatae* index)
{
    constans HarenaHypogeum* h = p->h;
                        b32  anguli[COLUMNAE_X][COLUMNAE_Z];
                        f32  demissio[COLUMNAE_X][COLUMNAE_Z];
                        i32  j;
                        i32  k;

    memset(anguli, ZEPHYRUM, magnitudo(anguli));
    memset(demissio, ZEPHYRUM, magnitudo(demissio));
    per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_MURI; k++)
    {
        HarenaMurus m = harena_hypogeum_murus(h, k);
                f32 y = -DEMISSIO * p->demissi[k];
                /* frons +z formae ad oculum */
                f32 angulus = m.secundum_x
                    ? (p->axis_z > 0.0f ? PI : 0.0f)
                    : -p->axis_x * PI * 0.5f;

        si (   !m.adest || (!harena_hypogeum_patet(h, m.a)
            && !harena_hypogeum_patet(h, m.b)))
        {
            perge;
        }
        _locare(index, m.ostium ? &p->ostium : &p->muri[k % MURI_VARII],
            m.x, y, m.z, angulus);
        si (   harena_hypogeum_patet(h, _citra(p, &m))
            && p->demissi[k] < 0.5f)
        {
            _locare(index, m.ostium ? &p->lucernae_ostii : &p->lucernae,
                m.x, y, m.z, angulus);
        }
        si (m.porta && h->portae_tempus < PORTAE_TEMPUS)
        {
            f32 pars = h->portae_tempus / PORTAE_TEMPUS;

            _locare(index, &p->porta, m.x, -PORTAE_LAPSUS * pars * pars,
                m.z, angulus);
        }
        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 u = j ? 6.0f : -6.0f;
            s32 x = (s32)floor((f64)((m.x + (m.secundum_x ? u : 0.0f)
                + 24.0f) / HARENA_HYPOGEUM_LATUS + 0.5f));
            s32 z = (s32)floor((f64)((m.z + (m.secundum_x ? 0.0f : u)
                + 18.0f) / HARENA_HYPOGEUM_LATUS + 0.5f));

            anguli[x][z] = VERUM;
            si (p->demissi[k] > demissio[x][z])
            {
                demissio[x][z] = p->demissi[k];
            }
        }
    }
    per (k = ZEPHYRUM; k < COLUMNAE_X; k++)
    {
        per (j = ZEPHYRUM; j < COLUMNAE_Z; j++)
        {
            si (anguli[k][j])
            {
                _locare(index, &p->columna, (f32)k
                    * HARENA_HYPOGEUM_LATUS - 24.0f, -DEMISSIO
                    * demissio[k][j], (f32)j * HARENA_HYPOGEUM_LATUS
                    - 18.0f, 0.0f);
            }
        }
    }
}

vacuum
harena_hypogeum_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
      HarenaHypogeumPictura* p = (HarenaHypogeumPictura*)datum;
    constans HarenaHypogeum* h = p->h;
                        s32  k;
                        f32  x;
                        f32  z;

    si (!h)
    {
        redde;
    }
    _locare(index, &p->fundus, 0.0f, 0.0f, 0.0f, 0.0f);
    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
        i32 pallium = (i32)(h->solum.profunditas - I) % PALLIA;

        si (!harena_hypogeum_patet(h, k))
        {
            perge;
        }
        harena_hypogeum_medium(h, k, &x, &z);
        si (k == h->solum.demersum)
        {
            _locare(index, &p->demersum[pallium], x, 0.0f, z, 0.0f);
        }
        alioquin
        {
            _locare(index, &p->sola[pallium][(i32)k % SOLA_VARIA], x,
                0.0f, z, 0.0f);
        }
        si (k == h->solum.scala)
        {
            _locare(index, &p->scala, x, 0.0f, z, 0.0f);
        }
        si (k == h->solum.trochlea)
        {
            _locare(index, &p->trochlea, x, 0.0f, z, 0.0f);
            _locare(index, &p->corbis, x, h->trochlea ? 0.3f
                + 0.45f * (1.0f - (f32)cos((f64)(h->trochleae_tempus
                    * 1.8f))) : 0.3f, z, 0.0f);
        }
        si (   k == h->solum.demersum && (!h->trochlea
            || h->trochleae_tempus < RUDERUM_ORTUS))
        {
            f32 t = h->trochlea ? h->trochleae_tempus / RUDERUM_ORTUS
                : 0.0f;

            _locare(index, &p->rudera, x, t * t * 12.0f, z, 0.0f);
        }
        si (k == h->solum.clavis && !h->clavis)
        {
            _locare(index, &p->clavis, x, 0.95f
                + 0.1f * (f32)sin((f64)(mundi * 2.6f)), z,
                mundi * 1.8f);
        }
    }
    _muros_locare(p, index);
}
