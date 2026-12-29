/* harena_iactus_pictura.c - vide harena_iactus_pictura.h */

#include "harena_iactus_pictura.h"
#include "statua.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI             3.14159265f
#define ANULI          V
#define ANULI_CREBRITAS 40.0f      /* partes per radium */
#define ANULI_LATUM    0.03f       /* dimidia latitudo cum limbo */
#define ANULI_ALTUM    0.06f       /* supra solum */
#define CAPUT          2.05f       /* copia supra pedes */
#define SEGMENTUM      0.24f
#define INTERVALLUM    0.06f
#define OTIUM          1.5f        /* copia plena evanescit */
#define VERTIGO        11.0f       /* glandis volantis, per secundam */
#define REPULSUS       0.22f       /* turris iaciens retro nutat */
#define MAGNA          1.5f        /* area: iam terra tremit */

/* glans simplex 0.9, magna 1.8: hae ipsae */
hic_manens constans f32 ANULI_RADII[ANULI] = {
    0.5f, 0.9f, 1.3f, 1.8f, 2.8f
};

nomen structura {
                Statua* statua;
    StereometriaMatrix* matrices;
} Forma;

structura HarenaIactusPictura {
    Forma glans;                   /* radius I */
    Forma turris;
    Forma anulus[PUGNA_ATHLETAE][ANULI];   /* radii ANULI_RADII */
    Forma gutta[PUGNA_ATHLETAE];   /* viae punctum */
    Forma anulus_vanus;            /* in hiatum cadet */
    Forma plenum;                  /* segmentum */
    Forma crescens;
    Forma vacuum_segmentum;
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

interior s32
_color (
    StatuaStructor* s,
               f32  r,
               f32  g,
               f32  b)
{
    redde statua_structor_materia(s, r, g, b, FALSUM);
}

/* @lucet: materiae omnes lucem neglegunt */
interior b32
_finire (
           Piscina* piscina,
    StatuaStructor* s,
             Forma* forma,
               i32  materiae,
               b32  lucet)
{
    Statua* statua = statua_structor_finire(s);
       i32  k;

    si (!statua)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; lucet && k < materiae; k++)
    {
        statua->materiae[k].emissiva = VERUM;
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

interior vacuum
_gleba (
    StatuaStructor* s,
               s32  materia,
               f32  x,
               f32  y,
               f32  z,
               f32  latus,
               f32  altum)
{
    statua_structor_gleba(s, materia, _v(x, y, z), _v(latus, altum,
        latus), 0.0f, I);
}

/* medium in origine, radius fere I */
interior b32
_glandem_struere (
    Piscina* piscina,
      Forma* forma)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               s32  corpus  = _color(s, 236.0f, 160.0f, 58.0f);
               s32  cupula  = _color(s, 122.0f, 74.0f, 38.0f);

    _gleba(s, corpus, 0.0f, -0.12f, 0.0f, 0.82f, 1.05f);
    _gleba(s, cupula, 0.0f, 0.42f, 0.0f, 0.98f, 0.52f);
    statua_structor_capsa(s, cupula, _v(0.0f, 0.82f, 0.0f), _v(0.26f,
        0.5f, 0.26f));
    redde _finire(piscina, s, forma, ZEPHYRUM, FALSUM);
}

/* caulis, folia duo, caput glandis cum oculis et rostro; frons +z */
interior b32
_turrim_struere (
    Piscina* piscina,
      Forma* forma)
{
    StatuaStructor* s        = statua_structor_creare(piscina);
               s32  viridis  = _color(s, 96.0f, 178.0f, 70.0f);
               s32  folium   = _color(s, 134.0f, 214.0f, 92.0f);
               s32  corpus   = _color(s, 236.0f, 160.0f, 58.0f);
               s32  cupula   = _color(s, 122.0f, 74.0f, 38.0f);
               s32  albus    = _color(s, 255.0f, 252.0f, 240.0f);
               s32  niger    = _color(s, 28.0f, 22.0f, 24.0f);
               s32  terra    = _color(s, 104.0f, 74.0f, 52.0f);
               i32  k;

    _gleba(s, terra, 0.0f, 0.02f, 0.0f, 0.36f, 0.12f);
    statua_structor_tubus(s, viridis, _v(0.0f, 0.05f, 0.0f), 0.1f,
        _v(0.0f, 0.55f, 0.0f), 0.075f, VI, 0.0f, 1.0f, FALSUM);
    _gleba(s, corpus, 0.0f, 0.78f, 0.0f, 0.3f, 0.32f);
    _gleba(s, cupula, 0.0f, 0.98f, -0.02f, 0.36f, 0.19f);
    statua_structor_capsa(s, cupula, _v(0.0f, 1.12f, -0.02f), _v(0.09f,
        0.18f, 0.09f));
    statua_structor_tubus(s, viridis, _v(0.0f, 0.7f, 0.2f), 0.1f,
        _v(0.0f, 0.72f, 0.48f), 0.14f, VIII, 0.0f, 1.0f, FALSUM);
    statua_structor_tubus(s, niger, _v(0.0f, 0.718f, 0.45f), 0.11f,
        _v(0.0f, 0.719f, 0.47f), 0.11f, VIII, 0.0f, 1.0f, VERUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 1.0f : -1.0f;

        _gleba(s, albus, u * 0.13f, 0.86f, 0.23f, 0.075f, 0.085f);
        _gleba(s, niger, u * 0.125f, 0.86f, 0.295f, 0.035f, 0.05f);
        statua_structor_gleba(s, folium, _v(u * 0.32f, 0.2f, 0.04f),
            _v(0.28f, 0.05f, 0.15f), 0.0f, I);
    }
    redde _finire(piscina, s, forma, ZEPHYRUM, FALSUM);
}

/* pars plana anuli, sursum spectans, inter radios et angulos */
interior vacuum
_partem_anuli (
    StatuaStructor* s,
               s32  materia,
               f32  interna,
               f32  externa,
               f32  ab,
               f32  ad,
               f32  y)
{
    f32 c = (f32)cos((f64)ab);
    f32 d = (f32)sin((f64)ab);
    f32 e = (f32)cos((f64)ad);
    f32 f = (f32)sin((f64)ad);

    statua_structor_triangulum(s, materia, _v(c * interna, y,
        d * interna), _v(c * externa, y, d * externa), _v(e * externa,
        y, f * externa), _v(0.0f, -5.0f, 0.0f), NIHIL);
    statua_structor_triangulum(s, materia, _v(c * interna, y,
        d * interna), _v(e * externa, y, f * externa), _v(e * interna,
        y, f * interna), _v(0.0f, -5.0f, 0.0f), NIHIL);
}

/* anulus tenuis radii @radius super limbum obscurum (in glacie clara
 * quoque legitur); punctum in medio. Latitudo in mundo eadem,
 * quantacumque area: forma ad radium suum struitur */
interior b32
_anulum_struere (
    Piscina* piscina,
      Forma* forma,
        f32  radius,
        f32  r,
        f32  g,
        f32  b)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               s32  color   = _color(s, r, g, b);
               s32  limbus  = _color(s, 30.0f, 26.0f, 34.0f);
               i32  partes  = (i32)(radius * ANULI_CREBRITAS);
               f32  passus  = 2.0f * PI / (f32)partes;
               i32  k;

    per (k = ZEPHYRUM; k < partes; k++)
    {
        f32 u = (f32)k * passus;

        _partem_anuli(s, limbus, radius - ANULI_LATUM, radius
            + ANULI_LATUM, u, u + passus, 0.0f);
        _partem_anuli(s, color, radius - ANULI_LATUM * 0.62f, radius
            + ANULI_LATUM * 0.62f, u, u + passus, 0.012f);
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 u = (f32)k * 0.25f * PI;

        _partem_anuli(s, limbus, 0.0f, 0.075f, u, u + 0.25f * PI, 0.0f);
        _partem_anuli(s, color, 0.0f, 0.045f, u, u + 0.25f * PI,
            0.012f);
    }
    redde _finire(piscina, s, forma, II, VERUM);
}

interior b32
_capsam_struere (
    Piscina* piscina,
      Forma* forma,
        f32  r,
        f32  g,
        f32  b)
{
    StatuaStructor* s = statua_structor_creare(piscina);

    statua_structor_capsa(s, _color(s, r, g, b), _v(0.0f, -0.5f, 0.0f),
        _v(1.0f, 1.0f, 1.0f));
    redde _finire(piscina, s, forma, I, VERUM);
}

HarenaIactusPictura*
harena_iactus_pictura_creare (
    Piscina* piscina)
{
    /* primus aureus, secundus caeruleus */
    hic_manens constans f32 COLORES[PUGNA_ATHLETAE][III] = {
        { 255.0f, 214.0f, 92.0f },
        { 120.0f, 206.0f, 255.0f }
    };
    HarenaIactusPictura* p = (HarenaIactusPictura*)piscina_allocare(
        piscina, magnitudo(HarenaIactusPictura));
    i32 k;
    i32 j;

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    si (   !_glandem_struere(piscina, &p->glans)
        || !_turrim_struere(piscina, &p->turris)
        || !_anulum_struere(piscina, &p->anulus_vanus, 0.36f, 150.0f,
            150.0f, 160.0f)
        || !_capsam_struere(piscina, &p->plenum, 255.0f, 188.0f, 60.0f)
        || !_capsam_struere(piscina, &p->crescens, 255.0f, 240.0f,
            196.0f)
        || !_capsam_struere(piscina, &p->vacuum_segmentum, 40.0f, 34.0f,
            40.0f))
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        constans f32* c = COLORES[k];

        si (!_capsam_struere(piscina, &p->gutta[k], c[ZEPHYRUM], c[I],
            c[II]))
        {
            redde NIHIL;
        }
        per (j = ZEPHYRUM; j < ANULI; j++)
        {
            si (!_anulum_struere(piscina, &p->anulus[k][j],
                ANULI_RADII[j], c[ZEPHYRUM], c[I], c[II]))
            {
                redde NIHIL;
            }
        }
    }
    redde p;
}


/* ==================================================
 * Locare
 * ================================================== */

interior vacuum
_locare (
           StatuaLocatae* index,
          constans Forma* forma,
      StereometriaVector  locus,
   StereometriaQuaternio  gyrus,
      StereometriaVector  scala)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_ex_trs(locus, gyrus, scala);
    (vacuum)statua_locatae_addere(index, &l);
}

interior StereometriaQuaternio
_gyrus (
    f32 angulus)
{
    redde stereometria_quaternio_ex_axe(_v(0.0f, 1.0f, 0.0f), angulus);
}

interior vacuum
_missilia_locare (
     HarenaIactusPictura* p,
       constans Missilia* m,
           StatuaLocatae* index,
                     f32  pars)
{
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        constans Missile* v = &m->volantia[k];
                     f32  r;

        si (!v->adest)
        {
            perge;
        }
        r = v->forma.campi[IACTUS_CORPUS];
        /* circa axem viae transversum volvitur */
        _locare(index, &p->glans, _v(v->prior_x + (v->x - v->prior_x)
            * pars, v->prior_y + (v->y - v->prior_y) * pars + r,
            v->prior_z + (v->z - v->prior_z) * pars),
            stereometria_quaternio_ex_axe(_v(v->vz, 0.0f, -v->vx),
            v->tempus * VERTIGO), _v(r, r, r));
    }
    per (k = ZEPHYRUM; k < MISSILIA_TURRES; k++)
    {
        constans MissiliaTurris* t      = &m->turres[k];
                            f32  q;
                            f32  latum;
                            f32  altum;
                            f32  ictus;

        si (!t->adest)
        {
            perge;
        }
        q      = missilia_turris_pars(t);
        ictus  = t->iecit < REPULSUS ? 1.0f - t->iecit / REPULSUS
            : 0.0f;
        /* crescens paulum ultra modum salit; iaciens comprimitur */
        altum  = q + 0.5f * q * (1.0f - q);
        latum  = (0.4f + 0.6f * q) * (1.0f + 0.25f * ictus);
        altum  = altum * (1.0f - 0.25f * ictus) + 0.02f;
        q      = t->forma.campi[IACTUS_CORPUS] > 0.3f ? 1.35f : 1.0f;
        _locare(index, &p->turris, _v(t->x, t->y, t->z),
            _gyrus((f32)atan2((f64)t->ante_x, (f64)t->ante_z)),
            _v(latum * q, altum * q, latum * q));
    }
}

interior vacuum
_vias_locare (
          HarenaIactusPictura* p,
   constans HarenaIactusLusor* l,
                          i32  lusor,
                          f32  area,
                StatuaLocatae* index,
                          f32  mundi)
{
    f32 pulsus  = 1.0f + 0.02f * (f32)sin((f64)(mundi * 7.0f));
    i32 forma   = ZEPHYRUM;
    f32 scala;
    i32 k;
    i32 j;

    /* forma proxima non maior, ergo latitudo paene eadem manet */
    dum (forma + I < ANULI && area >= ANULI_RADII[forma + I] - 0.01f)
    {
        forma++;
    }
    scala = area * pulsus / ANULI_RADII[forma];
    per (k = ZEPHYRUM; k < l->viarum; k++)
    {
        constans HarenaIactusVia* via = &l->viae[k];

        per (j = ZEPHYRUM; j < via->punctorum; j++)
        {
            _locare(index, &p->gutta[lusor], _v(via->puncta[j].x,
                via->puncta[j].y, via->puncta[j].z), _gyrus(0.0f),
                _v(0.045f, 0.045f, 0.045f));
        }
        si (via->cadit)
        {
            _locare(index, &p->anulus[lusor][forma], _v(via->meta.x,
                via->meta.y + ANULI_ALTUM, via->meta.z),
                _gyrus(mundi * 0.4f), _v(scala, 1.0f, scala));
            perge;
        }
        /* in hiatum: ubi viam reliquit */
        _locare(index, &p->anulus_vanus, _v(via->meta.x,
            l->locus[I][I] + ANULI_ALTUM, via->meta.z), _gyrus(0.0f),
            _v(1.0f, 1.0f, 1.0f));
    }
}

interior vacuum
_copiam_locare (
          HarenaIactusPictura* p,
   constans HarenaIactusLusor* l,
                          s32  copia,
                StatuaLocatae* index,
                          f32  pars)
{
    f32 x      = l->locus[ZEPHYRUM][ZEPHYRUM] + (l->locus[I][ZEPHYRUM]
        - l->locus[ZEPHYRUM][ZEPHYRUM]) * pars;
    f32 y      = l->locus[ZEPHYRUM][I] + (l->locus[I][I]
        - l->locus[ZEPHYRUM][I]) * pars + CAPUT;
    f32 z      = l->locus[ZEPHYRUM][II] + (l->locus[I][II]
        - l->locus[ZEPHYRUM][II]) * pars;
    f32 latus  = (f32)copia * (SEGMENTUM + INTERVALLUM) - INTERVALLUM;
    f32 dextra_x;
    f32 dextra_z;
    s32 k;

    StereometriaQuaternio gyrus;

    si (   !l->stat || (l->glandes >= copia && l->otium > OTIUM
        && l->viarum == ZEPHYRUM))
    {
        redde;
    }
    harena_directio_mundi(1.0f, 0.0f, &dextra_x, &dextra_z);
    gyrus = _gyrus((f32)atan2(-(f64)dextra_z, (f64)dextra_x));
    per (k = ZEPHYRUM; k < copia; k++)
    {
        f32 ab = (f32)k * (SEGMENTUM + INTERVALLUM) - latus * 0.5f;
        f32 q  = k < l->glandes ? 1.0f
            : (k == l->glandes ? l->refectio : 0.0f);
        f32 medium = ab + SEGMENTUM * 0.5f;

        _locare(index, &p->vacuum_segmentum, _v(x + dextra_x * medium,
            y, z + dextra_z * medium), gyrus, _v(SEGMENTUM + 0.04f,
            0.14f, 0.04f));
        si (q > 0.05f)
        {
            medium = ab + SEGMENTUM * q * 0.5f;
            _locare(index, q < 1.0f ? &p->crescens : &p->plenum,
                _v(x + dextra_x * medium, y, z + dextra_z * medium),
                gyrus, _v(SEGMENTUM * q, 0.1f, 0.1f));
        }
    }
}

f32
harena_iactus_pars (
    constans HarenaIactus* iactus,
                      f32  mundi)
{
    f32 pars = mundi / PUGNA_DT - (f32)iactus->passus + 1.0f;

    redde pars < 0.0f ? 0.0f : (pars > 1.0f ? 1.0f : pars);
}

vacuum
harena_iactus_locare (
    HarenaIactusPictura* p,
  constans HarenaIactus* iactus,
          StatuaLocatae* index,
                    f32  mundi)
{
    f32 pars = harena_iactus_pars(iactus, mundi);
    i32 k;

    si (!iactus->agitur)
    {
        redde;
    }
    _missilia_locare(p, &iactus->missilia, index, pars);
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        _vias_locare(p, &iactus->lusores[k], k,
            iactus->formae[k].campi[IACTUS_AREA], index, mundi);
        _copiam_locare(p, &iactus->lusores[k], iactus->copia, index,
            pars);
    }
}


/* ==================================================
 * Ornatus et soni
 * ================================================== */

vacuum
harena_iactus_picturam_gradui (
    constans HarenaIactus* iactus,
            HarenaPictura* pictura)
{
    i32 k;

    per (k = ZEPHYRUM; k < iactus->missilia.eventuum; k++)
    {
        constans MissiliaEventus* e = &iactus->missilia.eventus[k];

        si (e->genus == MISSILIA_EVENTUS_RUMPITUR)
        {
            b32 magna = e->vis > MAGNA;

            harena_picturam_spargere(pictura, HARENA_FRUSTUM_SCINTILLAE,
                e->x, e->y + 0.2f, e->z, magna ? XVI : VI, magna ? 7.0f
                : 4.0f, magna ? 0.16f : 0.1f, 0.35f);
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_PULVERIS,
                e->x, e->y + 0.1f, e->z, magna ? VIII : II, magna ? 3.0f
                : 1.2f, magna ? 0.5f : 0.3f, 0.4f);
            si (magna)
            {
                harena_picturam_quatere(pictura, 0.07f);
            }
        }
        si (   e->genus == MISSILIA_EVENTUS_RESILIT
            || e->genus == MISSILIA_EVENTUS_RECIPITUR)
        {
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_SCINTILLAE,
                e->x, e->y + 0.2f, e->z, IV, 3.0f, 0.08f, 0.25f);
        }
        si (   e->genus == MISSILIA_EVENTUS_GERMINAT
            || e->genus == MISSILIA_EVENTUS_MARCESCIT)
        {
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_SPORAE,
                e->x, e->y + 0.3f, e->z, VIII, 2.4f, 0.12f, 0.5f);
        }
    }
}

vacuum
harena_iactus_sonare (
    constans HarenaIactus* iactus,
              HarenaSonus* sonus)
{
    b32 adest[MISSILIA_EVENTUUM_GENERA];
    i32 k;

    /* genus semel per gradum; turres iacientes tacent */
    memset(adest, ZEPHYRUM, magnitudo(adest));
    per (k = ZEPHYRUM; k < iactus->missilia.eventuum; k++)
    {
        constans MissiliaEventus* e = &iactus->missilia.eventus[k];

        adest[e->genus] = adest[e->genus]
            || e->genus != MISSILIA_EVENTUS_IACTUM || e->vis > 0.5f;
    }
    si (adest[MISSILIA_EVENTUS_IACTUM])
    {
        harena_sonum_rei(sonus, HARENA_SONUS_IACTUS);
    }
    si (adest[MISSILIA_EVENTUS_RUMPITUR])
    {
        harena_sonum_rei(sonus, HARENA_SONUS_RUMPITUR);
    }
    si (   adest[MISSILIA_EVENTUS_RESILIT]
        || adest[MISSILIA_EVENTUS_RECIPITUR])
    {
        harena_sonum_rei(sonus, HARENA_SONUS_RESILIT);
    }
    si (adest[MISSILIA_EVENTUS_GERMINAT])
    {
        harena_sonum_rei(sonus, HARENA_SONUS_GERMINAT);
    }
}
