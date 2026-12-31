/* lampyrides.c - muscae lucentes; caput include/lampyrides.h */

#include "lampyrides.h"

#include <math.h>
#include <string.h>

#define PI_DUPLEX    6.2831853f

/* pratum concentus: latus, tempus (secundae) */
#define CONCENTUS_LATUS  48.0f
#define CONCENTUS_MORA   80.0
#define CONCENTUS_ORA    16.0f

/* femina post initium micationis maris */
#define FEMINAE_MORA     2.1f

nomen structura {
    i32 ordines;        /* per cellam plenam */
    f32 periodus;       /* secundae inter initia */
    f32 duratio;        /* micatio tota */
    f32 altum_minimum;  /* volatus supra herbam */
    f32 altum_maximum;
    f32 errat;          /* quam longe a domo volet */
    f32 celeritas;      /* radiani per secundam in errore */
    f32 color[III];     /* linearis, claritate fere aequali */
    f32 initium;        /* horae post occasum: primae surgunt, */
    f32 plenae;         /* omnes volant, */
    f32 minuuntur;      /* rarescere incipiunt, */
    f32 finis;          /* ultimae residunt */
    f32 vere;           /* pars quae iam vere volat */
} Genus;

hic_manens constans Genus GENERA[LAMPYRIDUM_GENERA] = {
    { XVI, 5.8f, 0.85f, 0.45f, 1.7f, 2.2f, 0.33f,
      { 0.80f, 1.00f, 0.10f }, 0.10f, 1.0f, 2.3f, 5.0f, 0.35f },
    { VI,  3.4f, 1.15f, 0.40f, 2.0f, 1.4f, 0.27f,
      { 1.00f, 0.66f, 0.08f }, 0.40f, 1.3f, 3.0f, 6.5f, 0.60f },
    { IV,  4.6f, 1.00f, 1.80f, 6.5f, 3.0f, 0.30f,
      { 0.42f, 1.00f, 0.20f }, 1.00f, 2.2f, 4.5f, 9.5f, 0.20f }
};

/* pars noctis qua paucae etiam post medium remanent */
#define SERAE  0.10f

interior i32
_miscere (
    i32 a,
    i32 b,
    i32 semen)
{
    i32 h;

    h = a * 0x9E3779B1U + b * 0x85EBCA77U + semen * 0xC2B2AE3DU;
    h ^= h >> XV;
    h *= 0x2C1B3C6DU;
    h ^= h >> XII;
    h *= 0x297A2D39U;
    h ^= h >> XV;
    redde h;
}

/* [0, 1) ex bitis XXIV */
interior f32
_unitas (
    i32 h)
{
    redde (f32)(h & 0xFFFFFFU) / 16777216.0f;
}

/* 0 sub a, 1 supra b, lenis inter */
interior f32
_gradus_lenis (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = (v - a) / (b - a);

    si (!(t > 0.0f))
    {
        redde 0.0f;
    }
    si (t >= 1.0f)
    {
        redde 1.0f;
    }
    redde t * t * (3.0f - 2.0f * t);
}

LampyridumMores
lampyrides_mores_ordinarii (vacuum)
{
    LampyridumMores m;

    m.copia      = 1.0f;
    m.claritas   = 1.0f;
    m.procul     = 96.0f;
    m.concentus  = 0.25f;
    m.fuga       = 3.2f;
    redde m;
}

b32
lampyrides_initiare (
    Lampyrides* l,
       Piscina* piscina)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    si (!piscina)
    {
        redde FALSUM;
    }
    l->cellae = (LampyridumCella*)piscina_conari_allocare(piscina,
        (memoriae_index)(LAMPYRIDES_LATUS * LAMPYRIDES_LATUS)
            * magnitudo(LampyridumCella));
    lampyrides_oblivisci(l);
    redde l->cellae != NIHIL;
}

vacuum
lampyrides_oblivisci (
    Lampyrides* l)
{
    si (l->cellae)
    {
        memset(l->cellae, ZEPHYRUM,
            (memoriae_index)(LAMPYRIDES_LATUS * LAMPYRIDES_LATUS)
                * magnitudo(LampyridumCella));
    }
}


/* ==================================================
 * Quando et quot
 * ================================================== */

/* horae ab occasu solis, 0 .. 24 */
interior f32
_post_occasum (
    f32 hora)
{
    f32 h = (f32)fmod((f64)hora - 18.0, 24.0);

    redde h < 0.0f ? h + 24.0f : h;
}

f32
lampyrides_vis (
    constans LampyridumCaelum* caelum,
                          s32  genus)
{
    constans Genus* g;
               f32  h;
               f32  vis;

    si (   genus < ZEPHYRUM || genus >= (s32)LAMPYRIDUM_GENERA
        || caelum->tempus_anni < ZEPHYRUM || caelum->tempus_anni > I)
    {
        redde 0.0f;
    }
    g = &GENERA[genus];
    h = _post_occasum(caelum->hora);
    vis  = _gradus_lenis(g->initium, g->plenae, h)
        * (1.0f - (1.0f - SERAE) * _gradus_lenis(g->minuuntur, g->finis,
              h))
        * (1.0f - _gradus_lenis(g->finis, 10.5f, h));
    /* imber omnes premit, ventus fortis plurimas */
    vis *= 1.0f - _gradus_lenis(0.02f, 0.25f, caelum->pluvia);
    vis *= 1.0f - _gradus_lenis(1.3f, 2.2f, caelum->ventus);
    redde caelum->tempus_anni == ZEPHYRUM ? vis * g->vere : vis;
}

f32
lampyrides_concentus (
    constans LampyridumMores* mores,
                         f32  x,
                         f32  z,
                         f64  tempus)
{
    i32 a = (i32)(s32)floor((f64)(x / CONCENTUS_LATUS));
    i32 b = (i32)(s32)floor((f64)(z / CONCENTUS_LATUS));
    f64 t      = tempus / CONCENTUS_MORA
        + (f64)_unitas(_miscere(a, b, CI));
    f64 aetas  = floor(t);
    f32 u      = (f32)((t - aetas) * CONCENTUS_MORA);

    si (_unitas(_miscere(a, b, (i32)(s32)aetas + CXXXIX))
        >= mores->concentus)
    {
        redde 0.0f;
    }
    redde _gradus_lenis(0.0f, CONCENTUS_ORA, u)
        * (1.0f - _gradus_lenis((f32)CONCENTUS_MORA - CONCENTUS_ORA,
              (f32)CONCENTUS_MORA, u));
}


/* ==================================================
 * Terra circa spectatorem
 * ================================================== */

/* prata alia aliis laetiora: macula lenis latere XL */
interior f32
_macula (
    f32 x,
    f32 z,
    i32 semen)
{
    f32 px   = (f32)floor((f64)(x / 40.0f));
    f32 p_z  = (f32)floor((f64)(z / 40.0f));
    f32 u    = _gradus_lenis(0.0f, 1.0f, x / 40.0f - px);
    f32 v    = _gradus_lenis(0.0f, 1.0f, z / 40.0f - p_z);
    i32 ix   = (i32)(s32)px;
    i32 i_z  = (i32)(s32)p_z;
    f32 a    = _unitas(_miscere(ix, i_z, semen));
    f32 b    = _unitas(_miscere(ix + I, i_z, semen));
    f32 c    = _unitas(_miscere(ix, i_z + I, semen));
    f32 d    = _unitas(_miscere(ix + I, i_z + I, semen));

    redde (a + (b - a) * u) * (1.0f - v) + (c + (d - c) * u) * v;
}

interior vacuum
_cellam_quaerere (
             LampyridumCella* cella,
                         s32  cx,
                         s32  c_z,
    constans LampyridumTerra* terra)
{
    LampyridumLocus locus;
                f32 x         = (f32)cx * LAMPYRIDES_CELLA;
                f32 z         = (f32)c_z * LAMPYRIDES_CELLA;
                f32 dimidium  = 0.5f * LAMPYRIDES_CELLA;
                f32 laetum;
                i32 k;

    memset(&locus, ZEPHYRUM, magnitudo(locus));
    cella->nota  = VERUM;
    cella->x     = cx;
    cella->z     = c_z;
    terra->locus(terra->datum, x + dimidium, z + dimidium, &locus);
    cella->copia[LAMPYRIS_PRATENSIS]   = locus.gramen
        * (1.0f - 0.6f * locus.margo);
    cella->copia[LAMPYRIS_PALUSTRIS]   = locus.umidum;
    cella->copia[LAMPYRIS_SILVESTRIS]  = locus.margo;
    laetum                             = 0.0f;
    per (k = ZEPHYRUM; k < LAMPYRIDUM_GENERA; k++)
    {
        cella->copia[k] *= 0.40f + 0.60f * _gradus_lenis(0.25f, 0.75f,
            _macula(x, z, CVII + k));
        laetum += cella->copia[k];
    }
    si (!(laetum > 0.0f))
    {
        /* nulla umquam hic volat: altitudines non quaeruntur */
        redde;
    }
    per (k = ZEPHYRUM; k < IX; k++)
    {
        cella->solum[k] = terra->altitudo(terra->datum,
            x + (f32)(k % III) * dimidium, z + (f32)(k
                / III) * dimidium);
    }
}

/* altitudo soli intra cellam et paulo extra eam (clivus pergit) */
interior f32
_solum (
    constans LampyridumCella* cella,
                         f32  u,
                         f32  v)
{
    constans f32* s;
             i32  i;
             i32  j;

    u = u < -0.4f ? -0.8f : u > 1.4f ? 2.8f : u * 2.0f;
    v = v < -0.4f ? -0.8f : v > 1.4f ? 2.8f : v * 2.0f;
    i = u < 1.0f ? ZEPHYRUM : I;
    j = v < 1.0f ? ZEPHYRUM : I;
    u -= (f32)i;
    v -= (f32)j;
    s = &cella->solum[j * III + i];
    redde (s[ZEPHYRUM] + (s[I] - s[ZEPHYRUM]) * u) * (1.0f - v)
        + (s[III] + (s[IV] - s[III]) * u) * v;
}


/* ==================================================
 * Lampyris una
 * ================================================== */

/* quantum luceat @u secundis post initium micationis */
interior f32
_micatio (
    s32 genus,
    f32 u)
{
    commutatio (genus)
    {
        casus LAMPYRIS_PRATENSIS:
            redde _gradus_lenis(0.0f, 0.16f, u)
                * (1.0f - _gradus_lenis(0.50f, 0.85f, u));
        casus LAMPYRIS_PALUSTRIS:
            redde _gradus_lenis(0.0f, 0.30f, u)
                * (1.0f - _gradus_lenis(0.75f, 1.15f, u))
                * (0.55f + 0.45f * (f32)sin((f64)(u * PI_DUPLEX
                    * 8.0f)));
        ordinarius:
        {
            f32 v = u - 0.36f * (f32)floor((f64)(u / 0.36f));

            redde u >= 1.0f ? 0.0f : _gradus_lenis(0.0f, 0.05f, v)
                * (1.0f - _gradus_lenis(0.08f, 0.22f, v));
        }
    }
}

/* tempus commune omnium lampyridum unius vocationis */
nomen structura {
           constans LampyridumMores* mores;
       constans LampyridumSpectator* spectator;
                                f64  tempus;
                                f32  horae;     /* post occasum */
                                f32  vires[LAMPYRIDUM_GENERA];
                    StatuaScintilla* scintillae;
                                i32  capacitas;
                                i32  numerus;
                         Lampyrides* l;
} Opus;

/* punctum in seriem, spectatore proximo fugato et procul evanescens */
interior vacuum
_addere (
            Opus* o,
             f32  x,
             f32  y,
             f32  z,
             f32  vis,
    constans f32* color)
{
    StatuaScintilla* s;
                f32  d_x = x - o->spectator->x;
                f32  d_y = y - o->spectator->y - 0.9f;
                f32  d_z = z - o->spectator->z;
                f32  d    = (f32)sqrt((f64)(d_x * d_x + d_y * d_y
                    + d_z * d_z));
                f32 fuga = o->mores->fuga;
                f32 e;
                i32 k;

    si (d < fuga)
    {
        vis *= _gradus_lenis(0.35f * fuga, 0.85f * fuga, d);
        si (d > 0.01f)
        {
            /* recedit: quo propior spectator, eo magis */
            e = 0.6f * (fuga - d) / d;
            x += d_x * e;
            z += d_z * e;
            y += 0.25f * (fuga - d);
        }
    }
    d_x  = x - o->spectator->oculus_x;
    d_z  = z - o->spectator->oculus_z;
    d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    vis  *= 1.0f - _gradus_lenis(0.7f * o->mores->procul,
        o->mores->procul, d);
    si (!(vis > 0.01f) || o->numerus >= o->capacitas)
    {
        redde;
    }
    s           = &o->scintillae[o->numerus++];
    s->x        = x;
    s->y        = y;
    s->z        = z;
    s->radius   = 0.032f;
    s->ambitus  = 1.3f * (1.0f - _gradus_lenis(10.0f, 24.0f, d));
    si (s->ambitus < 0.3f)
    {
        s->ambitus = 0.0f;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        s->lux[k] = 6.5f * vis * o->mores->claritas * color[k];
    }
}

/* @adest: quota pars ordinum cellae nunc volet */
interior vacuum
_lampyris (
                        Opus* o,
    constans LampyridumCella* cella,
                         s32  genus,
                         i32  ordo,
                         f32  adest,
                         f32  concentus)
{
    constans Genus* g = &GENERA[genus];
               i32  h       = _miscere((i32)cella->x, (i32)cella->z,
                   (i32)genus * XXXI + ordo * VII + CIX);
               f32 sors    = _unitas(h);
               f32 phasis  = _unitas(_miscere(h, I, CXIII));
               f32 u       = _unitas(_miscere(h, II, CXIII));
               f32 v       = _unitas(_miscere(h, III, CXIII));
               f32 altum   = _unitas(_miscere(h, IV, CXIII));
               f64 t;
               f64 vices;
               f32 s;
               f32 vis;
               f32 x;
               f32 y;
               f32 z;
               f32 w;
               f32 surgit;

    si (sors >= adest)
    {
        redde;
    }
    o->l->adsunt++;
    /* in concentu phases ad unam eunt; unda tenuis per pratum currit,
     * ut in grege vero. Paucae suum tempus servant, ne pratum inter
     * micationes omnino vacuum sit */
    s  = _unitas(_miscere(h, IX, CXIII)) < 0.15f ? 0.0f : concentus;
    t  = o->tempus / (f64)g->periodus + (f64)(phasis * (1.0f - s)
        + s * (0.02f * (u + v) + 0.02f * phasis));
    vices  = floor(t);
    w      = (f32)(t - vices) * g->periodus;
    si (   w >= g->duratio
        && (genus != LAMPYRIS_PRATENSIS || w < FEMINAE_MORA
            || w > FEMINAE_MORA + 0.7f))
    {
        redde;
    }
    /* quae modo advenit aut abit, hebes est */
    vis = _gradus_lenis(0.0f, 0.06f, adest - sors)
        * (0.75f + 0.5f * _unitas(_miscere(h, V, CXIII)));
    si (w >= g->duratio)
    {
        /* FEMINA: una in tribus, non semper, in herba sedens */
        si (   h % III != ZEPHYRUM
            || _unitas(_miscere(h, (i32)(s32)vices, CXXVII)) > 0.6f)
        {
            redde;
        }
        w -= FEMINAE_MORA;
        u = _unitas(_miscere(h, VI, CXIII));
        v = _unitas(_miscere(h, VII, CXIII));
        _addere(o, ((f32)cella->x + u) * LAMPYRIDES_CELLA,
            _solum(cella, u, v) + 0.16f,
            ((f32)cella->z + v) * LAMPYRIDES_CELLA,
            0.35f * vis * _gradus_lenis(0.0f, 0.18f, w)
                * (1.0f - _gradus_lenis(0.35f, 0.7f, w)), g->color);
        redde;
    }
    /* volatus: circa domum errat, quisque sua celeritate */
    s = PI_DUPLEX * phasis;
    t = o->tempus * (f64)(g->celeritas * (0.75f + 0.5f * altum));
    x  = ((f32)cella->x + u) * LAMPYRIDES_CELLA
        + g->errat * (f32)(sin(t + (f64)s) + 0.4 * sin(2.3 * t));
    z  = ((f32)cella->z + v) * LAMPYRIDES_CELLA
        + g->errat * (f32)(cos(0.83 * t + 1.7 * (f64)s)
            + 0.4 * sin(1.9 * t + (f64)s));
    /* de herba paulatim per horam primam surgit, quisque suo tempore */
    surgit = _gradus_lenis(g->initium, g->initium + 1.3f,
        o->horae - 0.5f * sors);
    y  = 0.2f + surgit * (g->altum_minimum - 0.2f + altum
        * (g->altum_maximum - g->altum_minimum));
    y  += 0.12f * (f32)sin(2.9 * t + (f64)s);
    si (genus == LAMPYRIS_PRATENSIS)
    {
        /* J: paulum descendit, deinde lucens ascendit */
        s  = w / g->duratio;
        y  += (0.4f + 0.6f * surgit)
            * (0.55f * _gradus_lenis(0.30f, 1.0f, s)
                - 0.16f * _gradus_lenis(0.0f, 0.35f, s));
        /* et progreditur: hamus infra latus est */
        s = PI_DUPLEX * _unitas(_miscere(h, (i32)(s32)vices, CXXXI));
        w /= g->duratio;
        x += 0.45f * w * (1.6f - w) * (f32)cos((f64)s);
        z += 0.45f * w * (1.6f - w) * (f32)sin((f64)s);
        w *= g->duratio;
    }
    y += _solum(cella, x / LAMPYRIDES_CELLA - (f32)cella->x,
        z / LAMPYRIDES_CELLA - (f32)cella->z);
    _addere(o, x, y, z, vis * _micatio(genus, w), g->color);
}

/* cella tabulae, si nota est aut nunc quaeri licet */
interior LampyridumCella*
_cella (
                  Lampyrides* l,
                         s32  cx,
                         s32  c_z,
    constans LampyridumTerra* terra)
{
    LampyridumCella* c = &l->cellae[
        ((i32)c_z & (LAMPYRIDES_LATUS - I)) * LAMPYRIDES_LATUS
            + ((i32)cx & (LAMPYRIDES_LATUS - I))];

    si (c->nota && c->x == cx && c->z == c_z)
    {
        redde c;
    }
    si (l->quaesitae >= LAMPYRIDES_QUAESTIONES)
    {
        redde NIHIL;
    }
    l->quaesitae++;
    _cellam_quaerere(c, cx, c_z, terra);
    redde c;
}

i32
lampyrides_locare (
                      Lampyrides* l,
        constans LampyridumMores* mores,
       constans LampyridumCaelum* caelum,
    constans LampyridumSpectator* spectator,
                             f64  tempus,
        constans LampyridumTerra* terra,
                 StatuaScintilla* scintillae,
                             i32  capacitas)
{
    LampyridumMores m = *mores;
               Opus o;
                s32 medium_x;
                s32 medium_z;
                s32 radius;
                s32 a;
                s32 b;
                f32 summa  = 0.0f;
                s32 genus;

    l->quaesitae  = ZEPHYRUM;
    l->adsunt     = ZEPHYRUM;
    l->lucentes   = ZEPHYRUM;
    si (!l->cellae || !(m.copia > 0.0f) || !(m.procul > 0.0f))
    {
        redde ZEPHYRUM;
    }
    per (genus = ZEPHYRUM; genus < (s32)LAMPYRIDUM_GENERA; genus++)
    {
        o.vires[genus]  = m.copia * lampyrides_vis(caelum, genus);
        summa           += o.vires[genus];
    }
    si (!(summa > 0.0f))
    {
        redde ZEPHYRUM;
    }
    si (m.procul > LAMPYRIDES_PROCUL_MAXIMUM)
    {
        m.procul = LAMPYRIDES_PROCUL_MAXIMUM;
    }
    o.mores       = &m;
    o.spectator   = spectator;
    o.tempus      = tempus;
    o.horae       = _post_occasum(caelum->hora);
    o.scintillae  = scintillae;
    o.capacitas   = scintillae ? capacitas : ZEPHYRUM;
    o.numerus     = ZEPHYRUM;
    o.l           = l;
    medium_x  = (s32)floor((f64)(spectator->oculus_x
        / LAMPYRIDES_CELLA));
    medium_z  = (s32)floor((f64)(spectator->oculus_z
        / LAMPYRIDES_CELLA));
    radius    = (s32)ceil((f64)(m.procul / LAMPYRIDES_CELLA));
    per (b = -radius; b <= radius; b++)
    {
        per (a = -radius; a <= radius; a++)
        {
            LampyridumCella* c;
                        f32  concentus;

            si (a * a + b * b > radius * radius)
            {
                perge;
            }
            c = _cella(l, medium_x + a, medium_z + b, terra);
            si (!c)
            {
                perge;
            }
            concentus = c->copia[LAMPYRIS_PRATENSIS] > 0.0f
                ? lampyrides_concentus(&m, (f32)c->x * LAMPYRIDES_CELLA,
                      (f32)c->z * LAMPYRIDES_CELLA, tempus) : 0.0f;
            per (genus = ZEPHYRUM; genus < (s32)LAMPYRIDUM_GENERA;
                genus++)
            {
                f32 adest = o.vires[genus] * c->copia[genus];
                i32 k;

                per (k = ZEPHYRUM; adest > 0.0f
                    && k < GENERA[genus].ordines; k++)
                {
                    _lampyris(&o, c, genus, k, adest,
                        genus == LAMPYRIS_PRATENSIS ? concentus : 0.0f);
                }
            }
        }
    }
    l->lucentes = o.numerus;
    redde o.numerus;
}
