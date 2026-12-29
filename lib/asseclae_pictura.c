/* asseclae_pictura.c - vide asseclae_pictura.h */

#include "asseclae_pictura.h"
#include "statua_mensura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define MISCENDI      0.09f        /* motus in motum */
#define RESILIENDI    0.26f        /* ab hoste in locum suum */
#define RESILIT_ALTUS 0.7f
#define ANTE_HOSTEM   0.35f        /* citra medium hostem ferit */
#define IUXTA         0.28f        /* ne plures in unam coeant */

nomen enumeratio {
    MOTUS_QUIES = ZEPHYRUM,
    MOTUS_GRESSUS,
    MOTUS_SALTUS,
    MOTUS_REDITUS
} AsseclaeMotus;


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

interior s32
_color (
    StatuaStructor* s,
               f32  r,
               f32  g,
               f32  b)
{
    redde statua_structor_materia(s, r, g, b, FALSUM);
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

/* quod formam a simplici procul discernit */
interior vacuum
_ornare (
    StatuaStructor* s,
      AsseclaForma  species)
{
    s32 a;
    s32 b;
    i32 k;

    si (species == ASSECLA_SPINA)
    {
        a = _color(s, 250.0f, 236.0f, 200.0f);
        per (k = ZEPHYRUM; k < V; k++)
        {
            f32 z = 0.12f - (f32)k * 0.09f;
            f32 l = k == II ? 0.24f : (k % II ? 0.19f : 0.13f);

            /* crista a fronte ad tergum, et latera */
            statua_structor_capsa(s, a, _v(0.0f, 0.44f - (f32)k * 0.03f,
                z), _v(0.06f, l, 0.06f));
        }
        statua_structor_capsa(s, a, _v(0.24f, 0.28f, 0.0f), _v(0.18f,
            0.06f, 0.06f));
        statua_structor_capsa(s, a, _v(-0.24f, 0.28f, 0.0f), _v(0.18f,
            0.06f, 0.06f));
    }
    si (species == ASSECLA_BOLETUS)
    {
        a = _color(s, 104.0f, 56.0f, 176.0f);
        b = _color(s, 248.0f, 238.0f, 255.0f);
        _gleba(s, a, 0.0f, 0.66f, 0.0f, 0.38f, 0.17f);
        _gleba(s, b, 0.16f, 0.78f, 0.12f, 0.07f, 0.05f);
        _gleba(s, b, -0.14f, 0.79f, 0.06f, 0.08f, 0.05f);
        _gleba(s, b, 0.02f, 0.8f, -0.16f, 0.07f, 0.05f);
    }
    si (species == ASSECLA_FLOS)
    {
        a = _color(s, 255.0f, 246.0f, 250.0f);
        b = _color(s, 255.0f, 204.0f, 70.0f);
        per (k = ZEPHYRUM; k < VI; k++)
        {
            f64 u = (f64)k * 1.0471976;

            _gleba(s, a, 0.21f * (f32)cos(u), 0.68f,
                0.21f * (f32)sin(u), 0.14f, 0.06f);
        }
        _gleba(s, b, 0.0f, 0.73f, 0.0f, 0.11f, 0.08f);
    }
}

/* res emendae et comes ipse; origo in imo */
interior b32
_comitem_struere (
                Piscina* piscina,
           FormaLocanda* forma,
           AsseclaForma  species,
                    f32  gressus)
{
    hic_manens constans f32 CUTES[ASSECLAE_FORMAE][III] = {
        { 250.0f, 206.0f, 92.0f },
        { 226.0f, 74.0f, 58.0f },
        { 164.0f, 110.0f, 226.0f },
        { 250.0f, 166.0f, 200.0f }
    };
    StatuaStructor* s     = statua_structor_creare(piscina);
               s32  cutis = _color(s, CUTES[species][ZEPHYRUM],
                   CUTES[species][I], CUTES[species][II]);
               s32 folium  = _color(s, 96.0f, 206.0f, 92.0f);
               s32 niger   = _color(s, 28.0f, 24.0f, 28.0f);
               i32 k;

    _gleba(s, cutis, 0.0f, 0.3f, 0.0f, 0.2f, 0.23f);
    statua_structor_capsa(s, folium, _v(0.0f, 0.48f, 0.0f), _v(0.05f,
        0.2f, 0.05f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 1.0f : -1.0f;

        _gleba(s, niger, u * 0.08f, 0.36f, 0.18f, 0.035f, 0.055f);
        _gleba(s, cutis, u * 0.1f, 0.05f, u * gressus, 0.075f, 0.07f);
        si (species == ASSECLA_SIMPLEX || species == ASSECLA_SPINA)
        {
            statua_structor_capsa(s, folium, _v(u * 0.13f, 0.66f, 0.0f),
                _v(0.24f, 0.05f, 0.14f));
        }
    }
    _ornare(s, species);
    redde forma_locanda_finire(piscina, s, forma);
}

b32
asseclae_picturam_struere (
    AsseclaePictura* p,
            Piscina* piscina)
{
    i32 k;

    memset(p, ZEPHYRUM, magnitudo(*p));
    per (k = ZEPHYRUM; k < ASSECLAE_FORMAE; k++)
    {
        si (   !_comitem_struere(piscina, &p->simulacra[k],
                (AsseclaForma)k, 0.0f)
            || !_comitem_struere(piscina, &p->comes[k][ZEPHYRUM],
                (AsseclaForma)k, 0.1f)
            || !_comitem_struere(piscina, &p->comes[k][I],
                (AsseclaForma)k, -0.1f))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

constans character*
asseclae_statuae_via (
    AsseclaForma forma)
{
    hic_manens constans character* constans VIAE[ASSECLAE_FORMAE] = {
        "statuae/pet-sproutling.glb", "statuae/pet-thornling.glb",
        "statuae/pet-puffling.glb", "statuae/pet-bloomling.glb"
    };

    redde (i32)forma < ASSECLAE_FORMAE ? VIAE[forma] : NIHIL;
}

b32
asseclae_picturam_vestire (
     AsseclaePictura* pictura,
                 Piscina* piscina,
            AsseclaForma  forma,
                  Statua* statua)
{
    hic_manens constans character* constans CYCLI[ASSECLAE_MOTUS] = {
        "idle", "walk", "leap", "hurry"
    };
    /* summa cuiusque forma: corpora fere paria fiunt */
    hic_manens constans f32 ALTITUDINES[ASSECLAE_FORMAE] = {
        0.92f, 0.90f, 0.98f, 1.12f
    };
    FormaLocanda f;
             i32 k;

    si (   !pictura || !statua || (i32)forma >= ASSECLAE_FORMAE
        || !forma_locanda_vestire(piscina, statua, ALTITUDINES[forma],
        &f))
    {
        redde FALSUM;
    }
    si (statua->nodorum > pictura->capacitas)
    {
        per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS; k++)
        {
            StereometriaMatrix* novae =
                (StereometriaMatrix*)piscina_allocare_ordinatum(
                piscina, statua->nodorum
                * magnitudo(StereometriaMatrix), VIII);

            si (!novae)
            {
                redde FALSUM;
            }
            pictura->positurae[k].matrices = novae;
        }
        pictura->capacitas = statua->nodorum;
    }
    pictura->vivit[forma] = VERUM;
    per (k = ZEPHYRUM; k < ASSECLAE_MOTUS; k++)
    {
        pictura->cycli[forma][k] = statua_cyclum_invenire(statua,
            CYCLI[k], NIHIL);
        si (pictura->cycli[forma][k] < ZEPHYRUM)
        {
            pictura->vivit[forma] = FALSUM;
        }
    }
    pictura->comes[forma][ZEPHYRUM]                 = f;
    pictura->comes[forma][I]                        = f;
    pictura->simulacra[forma]                       = f;
    redde VERUM;
}


/* ==================================================
 * Locare
 * ================================================== */

/* tempus in cyclo: quies et gressus volvuntur, arcus iter sequuntur */
interior f32
_motus_tempus (
    constans Statua* statua,
                s32  cyclus,
                i32  motus,
   constans Assecla* c,
                f32  mundi)
{
    f32 duratio = statua->cycli[cyclus].duratio;

    si (motus == MOTUS_SALTUS || motus == MOTUS_REDITUS)
    {
        /* finis ipse in initium volveretur */
        redde asseclae_pars(c) * duratio * 0.99f;
    }
    si (motus == MOTUS_GRESSUS)
    {
        mundi = c->passus;       /* pedes cum itinere congruunt */
    }
    redde (f32)fmod((f64)mundi, (f64)duratio);
}

/* Locus pictus. Ludus saltum in medio hoste finit et comitem statim
 * in locum pristinum reddit; oculo autem citra hostem ferit, quaeque
 * suo latere, et arcu resilit. */
interior vacuum
_comitis_locum_ponere (
     AsseclaePositura* q,
                 i32  index,
    constans Assecla* c,
                 f32  mundi)
{
    f32 u;

    si (c->actus == ASSECLA_INSILIT)
    {
        f32 latus = IUXTA * ((f32)(index % III) - 1.0f);

        u           = asseclae_pars(c);
        q->locus    = _v(c->x - (c->ante_x * ANTE_HOSTEM - c->ante_z
            * latus) * u, c->y, c->z - (c->ante_z * ANTE_HOSTEM
            + c->ante_x * latus) * u);
        q->saltus   = q->locus;
        q->resilit  = FALSUM;
        redde;
    }
    si (q->motus == MOTUS_SALTUS && c->actus == ASSECLA_SEQUITUR)
    {
        q->resilit     = VERUM;
        q->resilit_ab  = mundi;
    }
    q->locus  = _v(c->x, c->y, c->z);
    u         = (mundi - q->resilit_ab) / RESILIENDI;
    si (   !q->resilit || c->actus != ASSECLA_SEQUITUR || u < 0.0f
        || u >= 1.0f)
    {
        q->resilit = FALSUM;
        redde;
    }
    q->locus = _v(q->saltus.x + (c->x - q->saltus.x) * u,
        q->saltus.y + (c->y - q->saltus.y) * u + RESILIT_ALTUS * 4.0f
        * u * (1.0f - u), q->saltus.z + (c->z - q->saltus.z) * u);
}

interior vacuum
_comitem_movere (
    AsseclaePictura* p,
                    i32  index,
       constans Assecla* c,
                    f32  mundi)
{
    AsseclaePositura* q       = &p->positurae[index];
    constans Statua* statua  = p->comes[c->forma][ZEPHYRUM].statua;
       constans s32* cycli   = p->cycli[c->forma];
                i32  motus;
                f32  t;
                f32  pondus;

    _comitis_locum_ponere(q, index, c, mundi);
    motus = c->actus == ASSECLA_INSILIT ? MOTUS_SALTUS
        : c->actus == ASSECLA_REDIT || q->resilit ? MOTUS_REDITUS
        : c->currit ? MOTUS_GRESSUS : MOTUS_QUIES;
    t     = q->resilit ? (mundi - q->resilit_ab) / RESILIENDI
        * statua->cycli[cycli[motus]].duratio * 0.99f
        : _motus_tempus(statua, cycli[motus], motus, c,
            mundi + (f32)index * 0.37f);
    si (motus != q->motus)
    {
        q->prior         = q->motus;
        q->tempus_prius  = q->tempus;
        q->motus         = motus;
        q->ab            = mundi;
    }
    q->tempus  = t;
    pondus     = (mundi - q->ab) / MISCENDI;
    si (pondus >= 1.0f || pondus < 0.0f)
    {
        statua_positura(statua, cycli[motus], t, q->matrices);
        redde;
    }
    statua_positura_mixta(statua, cycli[q->prior], q->tempus_prius,
        cycli[motus], t, pondus, q->matrices);
}

vacuum
asseclae_simulacrum_movere (
    AsseclaePictura* p,
       AsseclaForma  forma,
                f32  mundi)
{
    si (p->vivit[forma])
    {
        statua_positura(p->simulacra[forma].statua,
            p->cycli[forma][MOTUS_QUIES], mundi,
            p->simulacra[forma].matrices);
    }
}

vacuum
asseclam_locare (
     AsseclaePictura* p,
       StatuaLocatae* index,
                 i32  k,
    constans Assecla* c,
                 f32  mundi)
{
    i32 gressus  = (i32)(mundi * 10.0f + (f32)k) % II;
    f32 salit    = c->currit && c->actus == ASSECLA_SEQUITUR
        ? 0.12f * (f32)fabs(sin((f64)(mundi * 16.0f + (f32)k))) : 0.0f;
    f32 angulus  = (f32)atan2((f64)c->ante_x, (f64)c->ante_z);

    si (p->vivit[c->forma])
    {
        constans StereometriaVector* v = &p->positurae[k].locus;
                       FormaLocanda f = p->comes[c->forma][ZEPHYRUM];

        _comitem_movere(p, k, c, mundi);
        f.matrices = p->positurae[k].matrices;
        forma_locanda_addere(index, &f, v->x, v->y, v->z, angulus);
        redde;
    }
    forma_locanda_addere(index, &p->comes[c->forma][c->currit ? gressus
        : ZEPHYRUM], c->x, c->y + salit, c->z, angulus);
}
