/* circuli_pictura.c - vide circuli_pictura.h */

#include "circuli_pictura.h"
#include "particulae.h"
#include "statua_structor.h"
#include "stereometria.h"

#include <math.h>
#include <string.h>

/* anulus radii I in plano x y, via per z */
#define SEGMENTA         XXVIII
#define LATERA           VI
#define CRASSITUDO       0.055f
#define GEMMAE           IV
#define GEMMA            0.17f

#define NASCENDI         0.35f      /* secundae */
#define CADENDI          0.3f
#define GYRUS            0.9f       /* radiani per secundam */
#define PULSUS           6.0f
#define PULSUS_VIS       0.07f
#define SCINTILLARUM     XXII       /* per circulum captum */

structura CirculiPictura {
       constans Statua* statuae[CIRCULORUM_GENERA];
    StereometriaMatrix* matrices[CIRCULORUM_GENERA];
       constans Statua* micae[CIRCULORUM_GENERA];
    StereometriaMatrix* micarum[CIRCULORUM_GENERA];
            Particulae* particulae;
                   f32  tempus;
};

hic_manens constans f32 TINCTURAE[CIRCULORUM_GENERA][III] = {
    { 40.0f, 170.0f, 255.0f },
    { 255.0f, 178.0f, 24.0f }
};

interior StereometriaVector
_in_circulo (
    f32 radius,
    i32 k,
    i32 partes)
{
    f64 a = 2.0 * (f64)STEREOMETRIA_PI * (f64)k / (f64)partes;

    redde stereometria_vector(radius * (f32)cos(a), radius
        * (f32)sin(a), 0.0f);
}

/* structor in statuam lucentem et quietam */
interior b32
_finire (
               Piscina*  piscina,
        StatuaStructor*  structor,
       constans Statua** statua,
    StereometriaMatrix** matrices)
{
    Statua* s = statua_structor_finire(structor);

    si (!s)
    {
        redde FALSUM;
    }
    s->materiae[ZEPHYRUM].emissiva = VERUM;
    *matrices = (StereometriaMatrix*)piscina_conari_allocare(piscina,
        ((memoriae_index)s->nodorum + I)
            * magnitudo(StereometriaMatrix));
    si (!*matrices)
    {
        redde FALSUM;
    }
    statua_positura(s, -I, 0.0f, *matrices);
    *statua = s;
    redde VERUM;
}

CirculiPictura*
circuli_picturam_creare (
    Piscina* piscina)
{
    CirculiPictura* p;
               i32  g;

    si (!piscina)
    {
        redde NIHIL;
    }
    p = (CirculiPictura*)piscina_conari_allocare(piscina,
        magnitudo(CirculiPictura));
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    per (g = ZEPHYRUM; g < (i32)CIRCULORUM_GENERA; g++)
    {
        StatuaStructor* s = statua_structor_creare(piscina);
        StatuaStructor* m = statua_structor_creare(piscina);
                   s32  color;
                   i32  k;

        si (!s || !m)
        {
            redde NIHIL;
        }
        color = statua_structor_materia(s, TINCTURAE[g][ZEPHYRUM],
            TINCTURAE[g][I], TINCTURAE[g][II], FALSUM);
        per (k = ZEPHYRUM; k < SEGMENTA; k++)
        {
            statua_structor_tubus(s, color,
                _in_circulo(1.0f, k, SEGMENTA), CRASSITUDO,
                _in_circulo(1.0f, k + I, SEGMENTA), CRASSITUDO,
                LATERA, 0.0f, 1.0f, FALSUM);
        }
        per (k = ZEPHYRUM; k < GEMMAE; k++)
        {
            statua_structor_gleba(s, color,
                _in_circulo(1.0f, k, GEMMAE),
                stereometria_vector(GEMMA, GEMMA, GEMMA), 0.0f,
                XVII + k);
        }
        color = statua_structor_materia(m, TINCTURAE[g][ZEPHYRUM],
            TINCTURAE[g][I], TINCTURAE[g][II], FALSUM);
        statua_structor_gleba(m, color,
            stereometria_vector(0.0f, 0.0f, 0.0f),
            stereometria_vector(0.4f, 0.4f, 0.4f), 0.1f, XXXI);
        si (   !_finire(piscina, s, &p->statuae[g], &p->matrices[g])
            || !_finire(piscina, m, &p->micae[g], &p->micarum[g]))
        {
            redde NIHIL;
        }
    }
    p->particulae = particulae_creare(piscina,
        CIRCULI_PICTURAE_SCINTILLAE, (i64)MMXXVII);
    redde p->particulae ? p : NIHIL;
}

/* axes circuli: @dextra, @sursum ad directionem recta */
interior vacuum
_axes (
    constans CirculusUndae* o,
        StereometriaVector* dextra,
        StereometriaVector* sursum)
{
    StereometriaVector d = stereometria_vector(o->directio[ZEPHYRUM],
        o->directio[I], o->directio[II]);
    StereometriaVector v = d.y > 0.9f || d.y < -0.9f
        ? stereometria_vector(0.0f, 0.0f, 1.0f)
        : stereometria_vector(0.0f, 1.0f, 0.0f);
    f32 x = v.y * d.z - v.z * d.y;
    f32 y = v.z * d.x - v.x * d.z;
    f32 z = v.x * d.y - v.y * d.x;
    f32 l = (f32)sqrt((f64)(x * x + y * y + z * z));

    *dextra = stereometria_vector(x / l, y / l, z / l);
    *sursum = stereometria_vector(d.y * dextra->z - d.z * dextra->y,
        d.z * dextra->x - d.x * dextra->z,
        d.x * dextra->y - d.y * dextra->x);
}

interior vacuum
_dissilire (
            CirculiPictura* p,
    constans CirculusUndae* o)
{
     ParticulaeRecepta r = particulae_recepta_ordinaria();
    StereometriaVector dextra;
    StereometriaVector sursum;
                   i32 k;

    _axes(o, &dextra, &sursum);
    r.genus              = (s32)o->genus;
    r.vita_minima        = 0.35f;
    r.vita_maxima        = 0.75f;
    r.dispersio          = 0.5f;
    r.celeritas_minima   = 2.0f;
    r.celeritas_maxima   = 7.0f;
    r.radius             = 0.1f;
    r.gravitas           = 5.0f;
    r.resistentia        = 1.5f;
    r.mensura_initio     = 0.45f;
    r.mensura_summa      = 0.5f;
    r.mensura_fine       = 0.0f;
    r.summum             = 0.15f;
    r.mensurae_varietas  = 0.4f;
    r.gyrus              = 300.0f;
    per (k = ZEPHYRUM; k < SCINTILLARUM; k++)
    {
        StereometriaVector c = _in_circulo(1.0f, k, SCINTILLARUM);
                       f32 impetus[III];
                       f32 v[III];
                       i32 a;

        v[ZEPHYRUM]  = dextra.x * c.x + sursum.x * c.y;
        v[I]         = dextra.y * c.x + sursum.y * c.y;
        v[II]        = dextra.z * c.x + sursum.z * c.y;
        per (a = ZEPHYRUM; a < III; a++)
        {
            /* paulum cum persona eunt */
            impetus[a]     = 9.0f * o->directio[a];
            r.directio[a]  = v[a];
        }
        (vacuum)particulae_emittere(p->particulae, &r,
            o->x + o->radius * v[ZEPHYRUM], o->y + o->radius * v[I],
            o->z + o->radius * v[II], I, impetus);
    }
}

b32
circuli_picturam_gradui (
           CirculiPictura* p,
    constans CirculiUndae* c,
                      f32  secundae)
{
    si (!p || !c || !(secundae > 0.0f))
    {
        redde FALSUM;
    }
    p->tempus += secundae;
    si (c->captus >= ZEPHYRUM)
    {
        _dissilire(p, &c->circuli[c->captus]);
    }
    si (particulae_numerus(p->particulae) == ZEPHYRUM)
    {
        redde FALSUM;
    }
    particulae_gradi(p->particulae, secundae, NIHIL, NIHIL, NIHIL);
    redde particulae_numerus(p->particulae) > ZEPHYRUM;
}

interior f32
_mensura (
    constans CirculiPictura* p,
     constans CirculusUndae* o,
                        b32  proximus)
{
    f32 t;

    si (o->status == CIRCULUS_EXSTAT)
    {
        t = o->aetas / NASCENDI;
        t = t > 1.0f ? 1.0f : t;
        t = 1.0f - (1.0f - t) * (1.0f - t);
        si (proximus)
        {
            t *= 1.0f + PULSUS_VIS * (f32)sin((f64)(p->tempus
                * PULSUS));
        }
        redde o->radius * t;
    }
    t = 1.0f - o->aetas / CADENDI;
    si (t <= 0.0f)
    {
        redde 0.0f;
    }
    /* captus dilatatur dum tenuatur, omissus subsidit */
    redde o->radius * (o->status == CIRCULUS_CAPTUS ? t * (2.2f - t)
        : t);
}

i32
circuli_picturam_locare (
    constans CirculiPictura* p,
      constans CirculiUndae* c,
              StatuaLocatae* index)
{
    s32 proximus;
    i32 numerus;
    i32 n = ZEPHYRUM;
    i32 k;

    si (!p || !c || !index)
    {
        redde ZEPHYRUM;
    }
    proximus = circuli_undae_proximus(c);
    per (k = ZEPHYRUM; k < CIRCULI_MAXIMI; k++)
    {
        constans CirculusUndae* o = &c->circuli[k];
            StereometriaVector  dextra;
            StereometriaVector  sursum;
                  StatuaLocata  l;
                           f32* e;
                           f32  m;
                           f32  co;
                           f32  si_n;

        si (o->status == CIRCULUS_VACAT)
        {
            perge;
        }
        m = _mensura(p, o, (s32)k == proximus);
        si (m <= 0.02f)
        {
            perge;
        }
        _axes(o, &dextra, &sursum);
        co          = m * (f32)cos((f64)(p->tempus * GYRUS));
        si_n        = m * (f32)sin((f64)(p->tempus * GYRUS));
        l.statua    = p->statuae[o->genus];
        l.matrices  = p->matrices[o->genus];
        l.sphaerae  = NIHIL;
        l.locatio   = stereometria_translatio(
            stereometria_vector(o->x, o->y, o->z));
        e            = l.locatio.e;
        e[ZEPHYRUM]  = co * dextra.x + si_n * sursum.x;
        e[I]         = co * dextra.y + si_n * sursum.y;
        e[II]        = co * dextra.z + si_n * sursum.z;
        e[IV]        = co * sursum.x - si_n * dextra.x;
        e[V]         = co * sursum.y - si_n * dextra.y;
        e[VI]        = co * sursum.z - si_n * dextra.z;
        e[VIII]      = m * o->directio[ZEPHYRUM];
        e[IX]        = m * o->directio[I];
        e[X]         = m * o->directio[II];
        n            += statua_locatae_seriem_addere(index, &l, I);
    }
    numerus = particulae_numerus(p->particulae);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        ParticulaVisa v;
         StatuaLocata l;

        si (   !particulae_legere(p->particulae, k, &v)
            || v.genus < ZEPHYRUM || v.genus >= (s32)CIRCULORUM_GENERA
            || v.mensura <= 0.01f)
        {
            perge;
        }
        l.statua    = p->micae[v.genus];
        l.matrices  = p->micarum[v.genus];
        l.sphaerae  = NIHIL;
        l.locatio   = stereometria_ex_trs(
            stereometria_vector(v.x, v.y, v.z),
            stereometria_quaternio_ex_axe(
                stereometria_vector(0.0f, 1.0f, 0.0f),
                v.angulus * STEREOMETRIA_PI / 180.0f),
            stereometria_vector(v.mensura, v.mensura, v.mensura));
        n += statua_locatae_seriem_addere(index, &l, I);
    }
    redde n;
}

vacuum
circuli_picturam_purgare (
    CirculiPictura* p)
{
    si (p)
    {
        particulae_purgare(p->particulae);
    }
}
