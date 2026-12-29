/* harena_elementa_pictura.c - vide harena_elementa_pictura.h */

#include "harena_elementa_pictura.h"
#include "statua.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI            3.14159265f
#define CRYSTALLI     IX
#define LAMINAE_FORMAE III
#define SOLVITUR      0.6f       /* ante finem crusta tremit */
#define ANHELITUS     VII        /* gradus inter frusta tardatae */
#define DOLII_CORONA  VIII
#define FULGURA       XLVIII
#define FULGURIS_VITA XIV        /* gradus */
#define FULGURIS_PARTES VII      /* per filum */
#define FULGURIS_CREBRITAS 26.0f /* figurae novae per secundam */
#define FULGURIS_ERROR 0.16f     /* pars longitudinis */
#define VESTIGIUM     III        /* gradus inter frusta glandis */
#define TURRIS_CAPUT  1.12f
#define FLAMMARUM     III        /* laminarum quota quaeque flammam
                                  * portat */

nomen structura {
                Statua* statua;
    StereometriaMatrix* matrices;
} Forma;

/* fulmen quod adhuc videtur */
nomen structura {
    StereometriaVector a;
    StereometriaVector b;
                   i32 restat;   /* gradus; 0: sedes vacua */
                   i32 semen;
} Fulgur;

structura HarenaElementaPictura {
    Forma crusta;                /* circa corpus radii 0.5 */
    Forma laminae[LAMINAE_FORMAE];
    Forma pruina;                /* dolium: cutis caerulea et nix */
    Forma pruina_ardens;
    Forma cineres[LAMINAE_FORMAE];
    Forma flamma;                /* altum I, radius fere 0.3 */
    Forma filum[II];             /* prisma altum I, latum I: album,
                                  * violaceum */
   Fulgur fulgura[FULGURA];
      i32 fulgur;                /* sedes proxima */
      i32 passus;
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

/* prisma quinque laterum cum cuspide, ab @a versus @b */
interior vacuum
_crystallus (
        StatuaStructor* s,
                   s32  corpus,
                   s32  cuspis,
    StereometriaVector  a,
    StereometriaVector  b,
                   f32  radius)
{
    StereometriaVector m = _v(a.x + (b.x - a.x) * 0.62f,
        a.y + (b.y - a.y) * 0.62f, a.z + (b.z - a.z) * 0.62f);

    statua_structor_tubus(s, corpus, a, radius * 0.8f, m, radius, V,
        0.0f, 1.0f, FALSUM);
    statua_structor_tubus(s, cuspis, m, radius, b, 0.0f, V, 0.0f, 1.0f,
        FALSUM);
}

interior b32
_crustam_struere (
    Piscina* piscina,
      Forma* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  a = statua_structor_materia(s, 64.0f, 150.0f,
                   222.0f, FALSUM);
               s32 b = statua_structor_materia(s, 214.0f, 244.0f,
                   255.0f, FALSUM);
               i32 k;

    per (k = ZEPHYRUM; k < CRYSTALLI; k++)
    {
        f32 angulus  = (f32)k * 2.0f * PI / (f32)CRYSTALLI;
        f32 altum    = 0.62f + 0.2f * (f32)((k * V) % IV);
        f32 c        = (f32)cos((f64)angulus);
        f32 d        = (f32)sin((f64)angulus);
        f32 foris    = 0.72f + 0.07f * (f32)(k % III);

        _crystallus(s, a, b, _v(c * 0.46f, -0.05f, d * 0.46f),
            _v(c * foris, altum, d * foris),
            0.12f + 0.03f * (f32)(k % II));
    }
    redde _finire(piscina, s, forma);
}

/* linguae tres, rubra flava aurantia: ne flammae multae in massam unam
 * coeant; omnia lucent */
interior b32
_flammam_struere (
    Piscina* piscina,
      Forma* forma)
{
    hic_manens constans f32 COLORES[III][III] = {
        { 255.0f, 128.0f, 24.0f }, { 255.0f, 206.0f, 78.0f },
        { 214.0f, 52.0f, 18.0f }
    };
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  a[III];
               i32  k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 angulus  = (f32)k * 2.0f * PI / 3.0f;
        f32 c        = (f32)cos((f64)angulus);
        f32 d        = (f32)sin((f64)angulus);
        f32 altum    = 1.0f - 0.24f * (f32)k;

        a[k] = statua_structor_materia(s, COLORES[k][ZEPHYRUM],
            COLORES[k][I], COLORES[k][II], FALSUM);
        statua_structor_tubus(s, a[k], _v(c * 0.12f, 0.0f, d * 0.12f),
            0.1f, _v(c * 0.18f, altum * 0.28f, d * 0.18f), 0.15f, V,
            0.0f, 1.0f, FALSUM);
        statua_structor_tubus(s, a[k], _v(c * 0.18f, altum * 0.28f, d
            * 0.18f), 0.15f, _v(c * 0.06f, altum, d * 0.06f), 0.0f, V,
            0.0f, 1.0f, FALSUM);
    }
    si (!_finire(piscina, s, forma))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        forma->statua->materiae[a[k]].emissiva    = VERUM;
        forma->statua->materiae[a[k]].sine_umbra  = VERUM;
    }
    redde VERUM;
}

interior b32
_filum_struere (
    Piscina* piscina,
      Forma* forma,
        f32  r,
        f32  g,
        f32  b)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m = statua_structor_materia(s, r, g, b, FALSUM);

    statua_structor_capsa(s, m, _v(0.0f, 0.0f, 0.0f), _v(1.0f, 1.0f,
        1.0f));
    si (!_finire(piscina, s, forma))
    {
        redde FALSUM;
    }
    forma->statua->materiae[m].emissiva    = VERUM;
    forma->statua->materiae[m].sine_umbra  = VERUM;
    redde VERUM;
}

/* lamina plana, angulis imparibus; superficies sursum spectat.
 * @ignis: solum ustum, non glacies */
interior b32
_laminam_struere (
    Piscina* piscina,
      Forma* forma,
        i32  index,
        b32  ignis)
{
    hic_manens constans f32 COLORES[II * LAMINAE_FORMAE][III] = {
        { 92.0f, 168.0f, 212.0f }, { 118.0f, 192.0f, 228.0f },
        { 150.0f, 212.0f, 238.0f }, { 58.0f, 32.0f, 26.0f },
        { 92.0f, 42.0f, 22.0f }, { 42.0f, 28.0f, 28.0f }
    };
           constans f32* color = COLORES[index
               + (ignis ? LAMINAE_FORMAE : ZEPHYRUM)];
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m = statua_structor_materia(s,
                   color[ZEPHYRUM], color[I], color[II], FALSUM);
               i32 latera = VI + index;
               i32 k;

    si (!ignis)
    {
        (vacuum)statua_structor_materiam_polire(s, m, 0.75f, 0.0f);
    }
    per (k = ZEPHYRUM; k < latera; k++)
    {
        f32 a = (f32)k * 2.0f * PI / (f32)latera;
        f32 b = (f32)((k + I) % latera) * 2.0f * PI / (f32)latera;
        f32 r = 0.8f + 0.1f * (f32)((k * III + index) % III);
        f32 q  = 0.8f + 0.1f * (f32)((((k + I) % latera) * III + index)
            % III);

        statua_structor_triangulum(s, m, _v(0.0f, 0.0f, 0.0f),
            _v((f32)cos((f64)a) * r, 0.0f, (f32)sin((f64)a) * r),
            _v((f32)cos((f64)b) * q, 0.0f, (f32)sin((f64)b) * q),
            _v(0.0f, -5.0f, 0.0f), NIHIL);
    }
    si (!_finire(piscina, s, forma))
    {
        redde FALSUM;
    }
    forma->statua->materiae[m].sine_umbra = VERUM;
    redde VERUM;
}

/* cutis dolii (harena_hypogeum_pictura: octogonum ex capsis binis,
 * altum I) paulo latior, ergo rubrum tegit; pileus nivis et stiriae.
 * @ardet: cutis ipsa lucet */
interior b32
_pruinam_struere (
    Piscina* piscina,
      Forma* forma,
        b32  ardet)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  a = statua_structor_materia(s, 136.0f, 206.0f,
                   242.0f, FALSUM);
               s32 b = statua_structor_materia(s, 226.0f, 246.0f,
                   255.0f, FALSUM);
               s32 m = statua_structor_materia(s, ardet ? 200.0f
                   : 46.0f, ardet ? 244.0f : 112.0f, ardet ? 255.0f
                   : 176.0f, FALSUM);
               i32 k;

    per (k = ZEPHYRUM; k < V; k += II)
    {
        f32 l = k == II ? 0.97f : 0.83f;
        f32 y = (f32)k * 0.2f;

        statua_structor_capsa(s, m, _v(0.0f, y, 0.0f), _v(l, 0.2f,
            l * 0.5f + 0.02f));
        statua_structor_capsa(s, m, _v(0.0f, y, 0.0f), _v(l * 0.5f
            + 0.02f, 0.2f, l));
        statua_structor_capsa(s, m, _v(0.0f, y, 0.0f), _v(l * 0.8f
            + 0.02f, 0.2f, l * 0.8f + 0.02f));
    }
    statua_structor_gleba(s, b, _v(0.0f, 1.0f, 0.0f), _v(0.36f, 0.09f,
        0.36f), 0.15f, I);
    per (k = ZEPHYRUM; k < DOLII_CORONA; k++)
    {
        f32 angulus  = ((f32)k + 0.5f) * 2.0f * PI / (f32)DOLII_CORONA;
        f32 c        = (f32)cos((f64)angulus);
        f32 d        = (f32)sin((f64)angulus);
        f32 imum     = 0.72f - 0.14f * (f32)((k * III) % IV);

        /* stiria deorsum, crystallus sursum */
        statua_structor_tubus(s, b, _v(c * 0.48f, 1.0f, d * 0.48f),
            0.09f, _v(c * 0.52f, imum, d * 0.52f), 0.0f, V, 0.0f, 1.0f,
            FALSUM);
        si (k % II == ZEPHYRUM)
        {
            _crystallus(s, a, b, _v(c * 0.45f, -0.02f, d * 0.45f),
                _v(c * 0.74f, 0.34f + 0.05f * (f32)k, d * 0.74f),
                0.09f);
        }
    }
    si (!_finire(piscina, s, forma))
    {
        redde FALSUM;
    }
    forma->statua->materiae[m].emissiva = ardet;
    redde VERUM;
}

HarenaElementaPictura*
harena_elementa_pictura_creare (
    Piscina* piscina)
{
    HarenaElementaPictura* p
        = (HarenaElementaPictura*)piscina_allocare_ordinatum(piscina,
        magnitudo(*p), VIII);
    i32 k;

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    per (k = ZEPHYRUM; k < LAMINAE_FORMAE; k++)
    {
        si (   !_laminam_struere(piscina, &p->laminae[k], k, FALSUM)
            || !_laminam_struere(piscina, &p->cineres[k], k, VERUM))
        {
            redde NIHIL;
        }
    }
    redde _crustam_struere(piscina, &p->crusta)
        && _flammam_struere(piscina, &p->flamma)
        && _filum_struere(piscina, &p->filum[ZEPHYRUM], 250.0f, 250.0f,
            255.0f)
        && _filum_struere(piscina, &p->filum[I], 150.0f, 110.0f, 255.0f)
        && _pruinam_struere(piscina, &p->pruina, FALSUM)
        && _pruinam_struere(piscina, &p->pruina_ardens, VERUM)
        ? p : NIHIL;
}


/* ==================================================
 * Locare
 * ================================================== */

interior vacuum
_locare (
     StatuaLocatae* index,
    constans Forma* forma,
               f32  x,
               f32  y,
               f32  z,
               f32  gyrus,
               f32  latum,
               f32  altum)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_ex_trs(_v(x, y, z),
        stereometria_quaternio_ex_axe(_v(0.0f, 1.0f, 0.0f), gyrus),
        _v(latum, altum, latum));
    (vacuum)statua_locatae_addere(index, &l);
}

/* flamma tremens; @semen: ne omnes simul */
interior vacuum
_flammam_locare (
    HarenaElementaPictura* p,
            StatuaLocatae* index,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  latum,
                      f32  altum,
                      f32  mundi,
                      i32  semen)
{
    f32 t = mundi * 13.0f + (f32)(semen % XVII) * 2.4f;
    f32 q = (f32)sin((f64)t) + 0.6f * (f32)sin((f64)(t * 1.73f));

    _locare(index, &p->flamma, x, y, z, (f32)semen * 1.9f + 0.25f * q,
        latum * (1.0f - 0.08f * q), altum * (1.0f + 0.17f * q));
}

/* 0 .. 1, sine statu */
interior f32
_fors (
    i32 a)
{
    a ^= a >> XV;
    a *= 0x2C1B3C6Du;
    a ^= a >> XII;
    a *= 0x297A2D39u;
    a ^= a >> XV;
    redde (f32)(a & 0xFFFFu) / 65535.0f;
}

interior vacuum
_partem_fili_locare (
         StatuaLocatae* index,
        constans Forma* forma,
    StereometriaVector  a,
    StereometriaVector  b,
                   f32  latum)
{
    StereometriaVector d = _v(b.x - a.x, b.y - a.y, b.z - a.z);
                   f32 l = (f32)sqrt((f64)(d.x * d.x + d.y * d.y + d.z
                       * d.z));
          StatuaLocata q;
                   f32 c;

    si (l < 0.001f)
    {
        redde;
    }
    c = d.y / l;
    c = c > 1.0f ? 1.0f : (c < -1.0f ? -1.0f : c);
    memset(&q, ZEPHYRUM, magnitudo(q));
    q.statua    = forma->statua;
    q.matrices  = forma->matrices;
    q.locatio   = stereometria_ex_trs(a, stereometria_quaternio_ex_axe(
        d.x * d.x + d.z * d.z < 0.000001f ? _v(1.0f, 0.0f, 0.0f)
            : _v(d.z, 0.0f, -d.x), (f32)acos((f64)c)),
        _v(latum, l, latum));
    (vacuum)statua_locatae_addere(index, &q);
}

/* fila duo fracta inter fines; figura crebro mutatur */
interior vacuum
_fulgur_locare (
    HarenaElementaPictura* p,
            StatuaLocatae* index,
                      i32  sedes,
                      f32  mundi)
{
    constans Fulgur* f     = &p->fulgura[sedes];
                f32  vita  = (f32)f->restat / (f32)FULGURIS_VITA;
                f32  d_x   = f->b.x - f->a.x;
                f32  d_y   = f->b.y - f->a.y;
                f32  d_z   = f->b.z - f->a.z;
                f32  error = (f32)sqrt((f64)(d_x * d_x + d_y * d_y
                    + d_z * d_z)) * FULGURIS_ERROR;
                i32 figura = f->semen * 977u
                    + (i32)(mundi * FULGURIS_CREBRITAS) * 131u;
                i32 j;
                i32 k;

    error = error > 0.42f ? 0.42f : error;
    per (j = ZEPHYRUM; j < II; j++)
    {
        StereometriaVector ante = f->a;

        per (k = I; k <= FULGURIS_PARTES; k++)
        {
                           f32 u = (f32)k / (f32)FULGURIS_PARTES;
                           f32 e = k == FULGURIS_PARTES ? 0.0f : error;
                           i32 h = figura + k * XXXI + j * 1009u;
            StereometriaVector post = _v(
                f->a.x + d_x * u + (_fors(h) - 0.5f) * 2.0f * e,
                f->a.y + d_y * u + (_fors(h + VII) - 0.5f) * 2.0f * e,
                f->a.z + d_z * u + (_fors(h + XIII) - 0.5f) * 2.0f * e);

            _partem_fili_locare(index, &p->filum[j], ante, post,
                (j ? 0.045f : 0.075f) * (0.35f + 0.65f * vita));
            ante = post;
        }
    }
}

/* quod glans aut turris portat: glacies circum, flamma supra, scintillae
 * fili */
interior vacuum
_auram_locare (
    HarenaElementaPictura* p,
            StatuaLocatae* index,
     constans IactusForma* forma,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  radius,
                      f32  mundi,
                      i32  semen)
{
    si (forma->campi[IACTUS_ONUS_FRIGORIS] > 0.0f)
    {
        _locare(index, &p->crusta, x, y - radius * 0.7f, z, mundi
            * 6.0f, radius * 1.9f, radius * 1.7f);
    }
    si (forma->campi[IACTUS_ONUS_IGNIS] > 0.0f)
    {
        _flammam_locare(p, index, x, y - radius * 0.2f, z, radius
            * 3.4f, radius * 4.0f, mundi, semen);
    }
    si (forma->campi[IACTUS_ONUS_FULMINIS] > 0.0f)
    {
        i32 figura = semen * 389u
            + (i32)(mundi * FULGURIS_CREBRITAS) * 57u;
        StereometriaVector ante = _v(0.0f, 0.0f, 0.0f);
                       i32 k;

        per (k = ZEPHYRUM; k < VII; k++)
        {
            f32 a = (f32)k * 2.0f * PI / 6.0f + mundi * 9.0f;
            f32 r = radius * (1.5f + 0.9f * _fors(figura + k % VI));
            StereometriaVector post = _v(x + (f32)cos((f64)a) * r,
                y + (_fors(figura + k % VI + XX) - 0.5f) * radius
                    * 2.4f, z + (f32)sin((f64)a) * r);

            si (k)
            {
                _partem_fili_locare(index, &p->filum[k % II], ante,
                    post, 0.035f + radius * 0.06f);
            }
            ante = post;
        }
    }
}

interior vacuum
_iactus_locare (
    HarenaElementaPictura* p,
        constans Missilia* m,
            StatuaLocatae* index,
                      f32  mundi,
                      f32  pars)
{
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        constans Missile* v = &m->volantia[k];

        si (v->adest)
        {
            f32 r = v->forma.campi[IACTUS_CORPUS];

            _auram_locare(p, index, &v->forma, v->prior_x + (v->x
                - v->prior_x) * pars, v->prior_y + (v->y - v->prior_y)
                * pars + r, v->prior_z + (v->z - v->prior_z) * pars, r,
                mundi, k);
        }
    }
    per (k = ZEPHYRUM; k < MISSILIA_TURRES; k++)
    {
        constans MissiliaTurris* t = &m->turres[k];

        si (t->adest)
        {
            f32 q = missilia_turris_pars(t);

            _auram_locare(p, index, &t->forma, t->x, t->y
                + TURRIS_CAPUT * q, t->z, 0.2f * q, mundi, k + XL);
        }
    }
}

interior vacuum
_maculas_locare (
    HarenaElementaPictura* p,
   constans PugnaElementa* e,
            StatuaLocatae* index,
                      f32  mundi)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_MACULAE; k++)
    {
        constans PugnaElementaMacula* m = &e->maculae[k];
                                 f32  pars;

        si (!m->adest)
        {
            perge;
        }
        pars = pugna_elementa_maculae_pars(m);
        per (j = ZEPHYRUM; j < PUGNA_ELEMENTA_LAMINAE; j++)
        {
            f32 x;
            f32 z;
            f32 mensura;

            si (!(m->laminae & ((i32)I << j)))
            {
                perge;
            }
            pugna_elementa_laminae_locus(j, &x, &z, &mensura);
            si (   m->genus      == PUGNA_ELEMENTUM_IGNIS
                && j % FLAMMARUM == ZEPHYRUM)
            {
                _flammam_locare(p, index, m->x + x * m->radius * pars,
                    m->y, m->z + z * m->radius * pars, 0.7f * pars,
                    (0.35f + 0.5f * mensura) * pars, mundi, j * V + k);
            }
            /* altitudines impares: laminae se non mordent */
            _locare(index, m->genus == PUGNA_ELEMENTUM_IGNIS
                ? &p->cineres[(j + k) % LAMINAE_FORMAE]
                : &p->laminae[(j + k) % LAMINAE_FORMAE],
                m->x + x * m->radius * pars, m->y + 0.012f + 0.0022f
                * (f32)j + 0.0011f * (f32)(k % II),
                m->z + z * m->radius * pars, (f32)(j * VII + k),
                PUGNA_ELEMENTA_LAMINAE_LATUS * m->radius * mensura
                    * pars,
                1.0f);
        }
    }
}

vacuum
harena_elementa_locare (
      HarenaElementaPictura* p,
    constans HarenaElementa* elementa,
    constans HarenaHypogeum* h,
          constans Missilia* missilia,
             constans Pugna* pugna,
              StatuaLocatae* index,
                        f32  mundi,
                        f32  pars)
{
    constans PugnaElementa* e = &elementa->leges;
                       i32  k;

    _maculas_locare(p, e, index, mundi);
    si (missilia)
    {
        _iactus_locare(p, missilia, index, mundi, pars);
    }
    per (k = ZEPHYRUM; k < FULGURA; k++)
    {
        si (p->fulgura[k].restat > ZEPHYRUM)
        {
            _fulgur_locare(p, index, k, mundi);
        }
    }
    per (k = ZEPHYRUM; pugna && k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           i32  j;

        per (j = ZEPHYRUM; pugna_elementa_ardet(e, pugna, k) && j < IV;
            j++)
        {
            f32 a = (f32)j * 0.5f * PI + (f32)c->id;
            f32 r = 0.34f * c->scala;

            _flammam_locare(p, index, c->x + (f32)cos((f64)a) * r, c->y
                + 0.18f * c->scala, c->z + (f32)sin((f64)a) * r,
                c->scala * 0.85f, c->scala * (1.15f + 0.15f * (f32)(j
                % III)), mundi, k * V + j);
        }
    }
    per (k = ZEPHYRUM; pugna && k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           f32  crescit;
                           f32  tremor = 0.0f;

        si (!pugna_elementa_riget(e, pugna, k))
        {
            perge;
        }
        /* paulum ultra modum, tum residit */
        crescit = e->corpora[k].riguit / PUGNA_ELEMENTA_CRESCIT;
        crescit = crescit > 1.0f ? 1.0f : crescit;
        crescit = crescit * (1.0f + 0.9f * (1.0f - crescit));
        si (e->corpora[k].rigor < SOLVITUR)
        {
            tremor = 0.03f * (f32)sin((f64)(mundi * 70.0f));
        }
        _locare(index, &p->crusta, c->x + tremor, c->y, c->z, (f32)c->id
            * 1.7f, c->scala * (0.4f + 0.6f * crescit), c->scala
            * crescit);
    }
    per (k = ZEPHYRUM; h && elementa->dolia && k < h->doliorum; k++)
    {
        constans HarenaDolium* d = &h->dolia[k];

        si (   d->status != HARENA_DOLIUM_ABEST
            && harena_hypogeum_patet(h, d->cubiculum))
        {
            /* micat ut dolium ipsum, celerius sub finem */
            b32 candet = d->status == HARENA_DOLIUM_ARDET
                && (d->mora / (d->mora > XXX ? VIII : III)) % II
                    == ZEPHYRUM;

            _locare(index, candet ? &p->pruina_ardens : &p->pruina,
                d->x, 0.0f, d->z, (f32)k * 0.7f,
                1.0f, 1.0f);
        }
    }
}


/* ==================================================
 * Ornatus et soni
 * ================================================== */

interior vacuum
_fulgur_addere (
            HarenaElementaPictura* p,
    constans PugnaElementaEventus* v)
{
    Fulgur* f = &p->fulgura[p->fulgur];

    f->a       = _v(v->ab_x, v->ab_y, v->ab_z);
    f->b       = _v(v->x, v->y, v->z);
    f->restat  = FULGURIS_VITA;
    f->semen   = p->passus * XXXI + p->fulgur;
    p->fulgur  = (p->fulgur + I) % FULGURA;
}

/* volantes frusta elementi sui relinquunt; rupta fulgent */
interior vacuum
_iactus_ornare (
    HarenaElementaPictura* p,
        constans Missilia* m,
            HarenaPictura* pictura)
{
    hic_manens constans HarenaFrustum FRUSTA[PUGNA_ELEMENTA_GENERA] = {
        HARENA_FRUSTUM_GLACIEI, HARENA_FRUSTUM_FLAMMAE,
        HARENA_FRUSTUM_FULGORIS
    };
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        constans Missile* v = &m->volantia[k];

        per (j = ZEPHYRUM; v->adest && j < PUGNA_ELEMENTA_GENERA; j++)
        {
            si (   v->forma.campi[IACTUS_ONUS_FRIGORIS + j] > 0.0f
                && (p->passus + k + j) % VESTIGIUM == ZEPHYRUM)
            {
                harena_picturam_spargere(pictura, FRUSTA[j], v->x, v->y
                    + v->forma.campi[IACTUS_CORPUS], v->z, I, 0.8f,
                    0.1f + 0.3f * v->forma.campi[IACTUS_CORPUS], 0.4f);
            }
        }
    }
    per (k = ZEPHYRUM; k < m->eventuum; k++)
    {
        constans MissiliaEventus* v = &m->eventus[k];

        per (j = ZEPHYRUM; v->genus == MISSILIA_EVENTUS_RUMPITUR
            && j < PUGNA_ELEMENTA_GENERA; j++)
        {
            si (v->forma.campi[IACTUS_ONUS_FRIGORIS + j] > 0.0f)
            {
                harena_picturam_spargere(pictura, FRUSTA[j], v->x, v->y
                    + 0.25f, v->z, VIII, 3.5f + 1.5f * v->vis, 0.16f,
                    0.45f);
            }
        }
    }
}

vacuum
harena_elementa_picturam_gradui (
      HarenaElementaPictura* p,
    constans HarenaElementa* elementa,
          constans Missilia* missilia,
             constans Pugna* pugna,
              HarenaPictura* pictura)
{
    constans PugnaElementa* e = &elementa->leges;
                       i32  k;

    p->passus++;
    per (k = ZEPHYRUM; k < FULGURA; k++)
    {
        si (p->fulgura[k].restat > ZEPHYRUM)
        {
            p->fulgura[k].restat--;
        }
    }
    si (missilia)
    {
        _iactus_ornare(p, missilia, pictura);
    }
    per (k = ZEPHYRUM; k < e->eventuum; k++)
    {
        constans PugnaElementaEventus* v = &e->eventus[k];

        commutatio (v->genus)
        {
            casus PUGNA_ELEMENTA_EVENTUS_RIGET:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_GLACIEI, v->x, v->y + 0.3f, v->z, X,
                    3.0f, 0.12f, 0.45f);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_FRANGITUR:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_GLACIEI, v->x, v->y + 0.4f, v->z,
                    XXVIII, 8.5f, 0.24f, 0.8f);
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_STELLAE, v->x, v->y + 0.4f, v->z, X,
                    7.0f, 0.2f, 0.25f);
                harena_picturam_quatere(pictura, 0.09f);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_SOLVITUR:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_GLACIEI, v->x, v->y + 0.2f, v->z,
                    VIII, 2.4f, 0.12f, 0.5f);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_ACCENDITUR:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_FLAMMAE, v->x, v->y + 0.4f, v->z,
                    XII, 4.0f, 0.24f, 0.5f);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_EXSTINGUITUR:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_NEBULAE, v->x, v->y + 0.3f, v->z,
                    VI, 3.0f, 0.3f, 0.7f);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_VAPOR:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_NEBULAE, v->x, v->y + 0.4f, v->z,
                    XXX, 13.0f, 0.75f, 0.95f);
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_GLACIEI, v->x, v->y + 0.4f, v->z,
                    XII, 7.0f, 0.18f, 0.6f);
                harena_picturam_quatere(pictura, 0.12f);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_FLAGRAT:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_FLAMMAE, v->x, v->y + 0.4f, v->z,
                    XL, 11.0f, 0.42f, 0.6f);
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_FULGORIS, v->x, v->y + 0.4f, v->z,
                    XII, 9.0f, 0.2f, 0.4f);
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_PULVERIS, v->x, v->y + 0.3f, v->z,
                    XII, 5.0f, 0.7f, 0.7f);
                harena_picturam_quatere(pictura, 0.15f);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_FULMEN:
                _fulgur_addere(p, v);
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_FULGORIS, v->x, v->y, v->z, VII,
                    6.0f, 0.16f, 0.35f);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_CONDUCIT:
                harena_picturam_quatere(pictura, 0.1f);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_MACULA:
            casus PUGNA_ELEMENTA_EVENTUUM_GENERA:
            ordinarius:
                harena_picturam_spargere(pictura, v->elementum
                    == PUGNA_ELEMENTUM_IGNIS ? HARENA_FRUSTUM_FLAMMAE
                        : HARENA_FRUSTUM_GLACIEI, v->x, v->y + 0.3f,
                    v->z, XXIV, 4.0f + v->vis * 2.0f, 0.18f, 0.7f);
                frange;
        }
    }
    /* tardata frusta parva amittit, ardens flammas, stupens fulgores */
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];

        si (   c->adest && c->affectus != PUGNA_AFFECTUS_NULLUS
            && c->affectus != PUGNA_AFFECTUS_RIGET
            && (elementa->passus + k * III) % ANHELITUS == ZEPHYRUM)
        {
            harena_picturam_spargere(pictura, c->affectus
                == PUGNA_AFFECTUS_FRIGET ? HARENA_FRUSTUM_GLACIEI
                : (c->affectus == PUGNA_AFFECTUS_ARDET
                ? HARENA_FRUSTUM_FLAMMAE : HARENA_FRUSTUM_FULGORIS),
                c->x, c->y + 0.6f * c->scala, c->z, I, 1.2f,
                c->affectus == PUGNA_AFFECTUS_FRIGET ? 0.09f : 0.15f,
                0.45f);
        }
    }
}

vacuum
harena_elementa_sonare (
    constans HarenaElementa* elementa,
                HarenaSonus* sonus)
{
    hic_manens constans HarenaSonusRei
        SONI[PUGNA_ELEMENTA_EVENTUUM_GENERA] = {
        HARENA_SONUS_RIGET, HARENA_SONUS_FRANGITUR,
        HARENA_SONUS_SOLVITUR, HARENA_SONUS_GLACIES,
        HARENA_SONUS_ACCENDITUR, HARENA_SONUS_EXSTINGUITUR,
        HARENA_SONUS_VAPOR, HARENA_SONUS_FLAGRAT, HARENA_SONUS_FULMEN,
        HARENA_SONUS_FULMEN
    };
    constans PugnaElementa* e = &elementa->leges;
                       b32  adest[HARENA_SONI_RERUM];
                       i32  k;

    /* sonus quisque semel per gradum */
    memset(adest, ZEPHYRUM, magnitudo(adest));
    per (k = ZEPHYRUM; k < e->eventuum; k++)
    {
        constans PugnaElementaEventus* v = &e->eventus[k];

        adest[v->genus == PUGNA_ELEMENTA_EVENTUS_MACULA
            && v->elementum == PUGNA_ELEMENTUM_IGNIS
            ? HARENA_SONUS_ACCENDITUR : SONI[v->genus]] = VERUM;
    }
    per (k = ZEPHYRUM; k < HARENA_SONI_RERUM; k++)
    {
        si (adest[k])
        {
            harena_sonum_rei(sonus, (HarenaSonusRei)k);
        }
    }
}
