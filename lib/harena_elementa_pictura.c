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
#define LAMINAE_LATUS 0.44f      /* pars radii maculae */
#define ANHELITUS     VII        /* gradus inter frusta tardatae */
#define FRIGIDA       0.12f      /* tarditas: iam videtur */
#define DOLII_CORONA  VIII

nomen structura {
                Statua* statua;
    StereometriaMatrix* matrices;
} Forma;

structura HarenaElementaPictura {
    Forma crusta;                /* circa corpus radii 0.5 */
    Forma laminae[LAMINAE_FORMAE];
    Forma pruina;                /* dolium: cutis caerulea et nix */
    Forma pruina_ardens;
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
               s32  a = statua_structor_materia(s, 120.0f, 196.0f,
                   238.0f, FALSUM);
               s32 b = statua_structor_materia(s, 214.0f, 244.0f,
                   255.0f, FALSUM);
               i32 k;

    per (k = ZEPHYRUM; k < CRYSTALLI; k++)
    {
        f32 angulus  = (f32)k * 2.0f * PI / (f32)CRYSTALLI;
        f32 altum    = 0.42f + 0.16f * (f32)((k * V) % IV);
        f32 c        = (f32)cos((f64)angulus);
        f32 d        = (f32)sin((f64)angulus);
        f32 foris    = 0.72f + 0.07f * (f32)(k % III);

        _crystallus(s, a, b, _v(c * 0.46f, -0.05f, d * 0.46f),
            _v(c * foris, altum, d * foris),
            0.1f + 0.02f * (f32)(k % II));
    }
    redde _finire(piscina, s, forma);
}

/* lamina plana, angulis imparibus; superficies sursum spectat */
interior b32
_laminam_struere (
    Piscina* piscina,
      Forma* forma,
        i32  index)
{
    hic_manens constans f32 COLORES[LAMINAE_FORMAE][III] = {
        { 92.0f, 168.0f, 212.0f }, { 118.0f, 192.0f, 228.0f },
        { 150.0f, 212.0f, 238.0f }
    };
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m = statua_structor_materia(s,
                   COLORES[index][ZEPHYRUM], COLORES[index][I],
                   COLORES[index][II], FALSUM);
               i32 latera = VI + index;
               i32 k;

    (vacuum)statua_structor_materiam_polire(s, m, 0.75f, 0.0f);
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
        si (!_laminam_struere(piscina, &p->laminae[k], k))
        {
            redde NIHIL;
        }
    }
    redde _crustam_struere(piscina, &p->crusta)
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

interior vacuum
_maculas_locare (
    HarenaElementaPictura* p,
   constans PugnaElementa* e,
            StatuaLocatae* index)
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
            /* altitudines impares: laminae se non mordent */
            _locare(index, &p->laminae[(j + k) % LAMINAE_FORMAE],
                m->x + x * m->radius * pars, m->y + 0.012f + 0.0022f
                * (f32)j + 0.0011f * (f32)(k % II),
                m->z + z * m->radius * pars, (f32)(j * VII + k),
                LAMINAE_LATUS * m->radius * mensura * pars, 1.0f);
        }
    }
}

vacuum
harena_elementa_locare (
      HarenaElementaPictura* p,
    constans HarenaElementa* elementa,
    constans HarenaHypogeum* h,
             constans Pugna* pugna,
              StatuaLocatae* index,
                        f32  mundi)
{
    constans PugnaElementa* e = &elementa->leges;
                       i32  k;

    _maculas_locare(p, e, index);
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

vacuum
harena_elementa_picturam_gradui (
    constans HarenaElementa* elementa,
             constans Pugna* pugna,
              HarenaPictura* pictura)
{
    constans PugnaElementa* e = &elementa->leges;
                       i32  k;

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
            casus PUGNA_ELEMENTA_EVENTUS_MACULA:
            ordinarius:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_GLACIEI, v->x, v->y + 0.3f, v->z,
                    XXIV, 4.0f + v->vis * 2.0f, 0.18f, 0.7f);
                frange;
        }
    }
    /* tardata frusta parva amittit */
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];

        si (   c->adest && c->tarditas > FRIGIDA && c->tarditas < 1.0f
            && (elementa->passus + k * III) % ANHELITUS == ZEPHYRUM)
        {
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_GLACIEI,
                c->x, c->y + 0.5f * c->scala, c->z, I, 1.2f, 0.09f,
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
        SONI[PUGNA_ELEMENTA_EVENTUS_MACULA + I] = {
        HARENA_SONUS_RIGET, HARENA_SONUS_FRANGITUR,
        HARENA_SONUS_SOLVITUR, HARENA_SONUS_GLACIES
    };
    constans PugnaElementa* e = &elementa->leges;
                       b32  adest[PUGNA_ELEMENTA_EVENTUS_MACULA + I];
                       i32  k;

    memset(adest, ZEPHYRUM, magnitudo(adest));
    per (k = ZEPHYRUM; k < e->eventuum; k++)
    {
        adest[e->eventus[k].genus] = VERUM;
    }
    per (k = ZEPHYRUM; k <= PUGNA_ELEMENTA_EVENTUS_MACULA; k++)
    {
        si (adest[k])
        {
            harena_sonum_rei(sonus, SONI[k]);
        }
    }
}
