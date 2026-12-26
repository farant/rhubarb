/* grex.c - Greges: animalia mundi quae sua sponte vivunt (grex.h).
 *
 * Copia tenet GREX_GREGES_MAXIMI sedes; grex vivus animalia sua in
 * sede sua tenet. Quodque animal rivum sortis proprium habet (ex
 * semine, cella sedis et indice suo): ordo quo greges promoventur
 * nihil mutat. */

#include "grex.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* aqua profundior quam hoc sub superficie: animal non intrat */
#define VADUM_ANIMALIS      0.3f
/* quam cito animal ambulans se vertit, radiani per secundam */
#define VERSIO_GRESSUS      3.0f
/* quam longe a centro animal metam accipit antequam redit */
#define DISTANTIA_MAXIMA      1.6f
/* aqua: quam longe grex litus quaerit, et quot radiis */
#define AQUAE_SPATIUM       30.0f
#define AQUAE_PASSUS        1.5f
#define AQUAE_RADII         XII
/* iter ad aquam: quamdiu grex totus sitit */
#define AQUAE_ITER          45.0f
/* voces: intervallum gregis quieti die (secundae); horologium
 * fugientis VOCIS_FUGA celerius, nocte VOCIS_NOX tardius currit */
#define VOCIS_MORA_MINIMA   12.0f
#define VOCIS_MORA_MAXIMA   40.0f
#define VOCIS_FUGA          4.0f
#define VOCIS_NOX           0.25f

nomen structura {
    GrexAnimal res;
          Sors sors;
           f32 meta_x;
           f32 meta_z;
           f32 mora;        /* secundae in statu reliquae */
           f32 directio;    /* radiani; (sin, cos) = (x, z) */
           f32 declinatio;  /* fugiens impeditus: quo se vertat */
           b32 ad_aquam;    /* meta litus est */
           b32 potus;       /* hoc itinere iam bibit */
} Animal;

nomen structura {
       b32 vivus;
       s32 sedes_x;         /* cella sedium */
       s32 sedes_z;
       f32 domus_x;
       f32 domus_z;
       f32 centrum_x;
       f32 centrum_z;
       f32 vagatio;         /* secundae donec centrum movetur */
       f32 sitis;           /* secundae donec grex sitit */
       f32 iter_aquae;      /* secundae itineris reliquae; 0: nullum */
       f32 aqua_x;          /* litus electum */
       f32 aqua_z;
       f32 pavor;           /* secundae pavoris reliquae */
       f32 pavor_x;         /* ubi pavor ortus est */
       f32 pavor_z;
       i32 numerus;
       f32 vox_mora;        /* secundae donec grex vocat */
       b32 vox_parata;      /* hoc gradu vocavit */
       i32 vox_animal;      /* quod animal */
       b32 vox_pavida;
      Sors sors;
      Sors sors_vocis;     /* rivus proprius: mores non mutat */
    Animal animalia[GREX_GREGIS_MAXIMA];
} Unus;

structura Grex {
     GrexMores mores;
           i32 semen;
          Unus greges[GREX_GREGES_MAXIMI];
    GrexAnimal exitus[GREX_ANIMALIA_MAXIMA];
           i32 exitus_numerus;
           i32 vivi;
       GrexVox voces[GREX_VOCES_MAXIMAE];
           i32 voces_numerus;
};

interior f32
_cogere (
    f32 v,
    f32 imum,
    f32 summum)
{
    si (!(v >= imum))
    {
        redde imum;
    }
    redde v > summum ? summum : v;
}

/* punctum fortuitum in disco radii dati circa (x, z) */
interior vacuum
_in_disco (
    Sors* sors,
     f32  x,
     f32  z,
     f32  radius,
     f32* exitus_x,
     f32* exitus_z)
{
    f32 angulus  = sors_f32(sors) * 2.0f * STEREOMETRIA_PI;
    f32 distat   = radius * (f32)sqrt((f64)sors_f32(sors));

    *exitus_x = x + (f32)sin((f64)angulus) * distat;
    *exitus_z = z + (f32)cos((f64)angulus) * distat;
}

/* angulus in (-PI, PI] */
interior f32
_angulum_reducere (
    f32 angulus)
{
    dum (angulus > STEREOMETRIA_PI)
    {
        angulus -= 2.0f * STEREOMETRIA_PI;
    }
    dum (angulus <= -STEREOMETRIA_PI)
    {
        angulus += 2.0f * STEREOMETRIA_PI;
    }
    redde angulus;
}

GrexMores
grex_mores_ovium (vacuum)
{
    GrexMores m;

    m.radius_corporis    = 0.35f;
    m.celeritas_gressus  = 1.1f;
    m.celeritas_cursus   = 5.5f;
    m.radius_gregis      = 7.0f;
    m.metus              = 5.0f;
    m.spatium_sedis      = 80.0f;
    m.frequentia         = 0.45f;
    m.minima             = IV;
    m.maxima             = IX;
    redde m;
}

interior vacuum
_mores_cogere (
    GrexMores* m)
{
    m->radius_corporis    = _cogere(m->radius_corporis, 0.05f, 2.0f);
    m->celeritas_gressus  = _cogere(m->celeritas_gressus, 0.1f, 10.0f);
    m->celeritas_cursus   = _cogere(m->celeritas_cursus,
        m->celeritas_gressus, 30.0f);
    m->radius_gregis  = _cogere(m->radius_gregis, 1.0f, 40.0f);
    m->metus          = _cogere(m->metus, 0.0f, 40.0f);
    m->spatium_sedis  = _cogere(m->spatium_sedis, 8.0f, 1000.0f);
    m->frequentia     = _cogere(m->frequentia, 0.0f, 1.0f);
    si (m->maxima > GREX_GREGIS_MAXIMA)
    {
        m->maxima = GREX_GREGIS_MAXIMA;
    }
    si (m->maxima < I)
    {
        m->maxima = I;
    }
    si (m->minima < I)
    {
        m->minima = I;
    }
    si (m->minima > m->maxima)
    {
        m->minima = m->maxima;
    }
}

Grex*
grex_creare (
               Piscina* piscina,
                   i32  semen,
    constans GrexMores* mores)
{
    Grex* g;

    si (!piscina)
    {
        redde NIHIL;
    }
    g = (Grex*)piscina_conari_allocare(piscina, magnitudo(Grex));
    si (!g)
    {
        redde NIHIL;
    }
    memset(g, ZEPHYRUM, magnitudo(Grex));
    g->semen = semen;
    g->mores = mores ? *mores : grex_mores_ovium();
    _mores_cogere(&g->mores);
    redde g;
}


/* ============================================================
 * SEDES
 * ============================================================ */

/* rivus sortis cellae sedium: ex semine et cella sola */
interior Sors
_sors_sedis (
    constans Grex* g,
              s32  sedes_x,
              s32  sedes_z)
{
    Sors s;
     i64 clavis = (i64)(i32)sedes_x * 0x9E3779B1u
         + (i64)(i32)sedes_z * 0x85EBCA77u + 0x27D4EB2Fu;

    sors_seminare(&s, (i64)g->semen, clavis);
    redde s;
}

/* habetne cella gregem, et ubi? Tres loci ex sorte temptantur;
 * primus aptus domus est. *sors: rivus post electionem (pro
 * animalibus) */
interior b32
_sedem_legere (
     constans Grex* g,
               s32  sedes_x,
               s32  sedes_z,
    GrexLocusAptus  aptus,
            vacuum* contextus,
               f32* domus_x,
               f32* domus_z,
               i32* numerus,
              Sors* sors)
{
    Sors s         = _sors_sedis(g, sedes_x, sedes_z);
     f32 spatium   = g->mores.spatium_sedis;
     b32 inventus  = FALSUM;
     i32 k;

    si (sors_f32(&s) >= g->mores.frequentia)
    {
        redde FALSUM;
    }
    *numerus = (i32)sors_inter(&s, (s32)g->mores.minima,
        (s32)g->mores.maxima);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 x = ((f32)sedes_x + 0.15f + 0.7f * sors_f32(&s)) * spatium;
        f32 z = ((f32)sedes_z + 0.15f + 0.7f * sors_f32(&s)) * spatium;

        si (!inventus && (!aptus || aptus(contextus, x, z)))
        {
            *domus_x = x;
            *domus_z = z;
            inventus = VERUM;
        }
    }
    *sors = s;
    redde inventus;
}

interior Unus*
_gregem_invenire (
    Grex* g,
     s32  sedes_x,
     s32  sedes_z)
{
    i32 k;

    per (k = ZEPHYRUM; k < GREX_GREGES_MAXIMI; k++)
    {
        si (   g->greges[k].vivus && g->greges[k].sedes_x == sedes_x
            && g->greges[k].sedes_z == sedes_z)
        {
            redde &g->greges[k];
        }
    }
    redde NIHIL;
}

interior vacuum
_gregem_condere (
             Grex* g,
             Unus* u,
              s32  sedes_x,
              s32  sedes_z,
              f32  domus_x,
              f32  domus_z,
              i32  numerus,
    constans Sors* sors)
{
    i32 k;

    memset(u, ZEPHYRUM, magnitudo(Unus));
    u->vivus       = VERUM;
    u->sedes_x     = sedes_x;
    u->sedes_z     = sedes_z;
    u->domus_x     = domus_x;
    u->domus_z     = domus_z;
    u->centrum_x   = domus_x;
    u->centrum_z   = domus_z;
    u->numerus     = numerus;
    u->sors        = *sors;
    u->vagatio     = 20.0f + 40.0f * sors_f32(&u->sors);
    u->sitis       = 30.0f + 120.0f * sors_f32(&u->sors);
    u->sors_vocis  = sors_derivare(sors, (i64)M);
    u->vox_mora   = VOCIS_MORA_MINIMA * 0.5f + (VOCIS_MORA_MAXIMA
        - VOCIS_MORA_MINIMA) * sors_f32(&u->sors_vocis);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        Animal* a = &u->animalia[k];

        a->sors = sors_derivare(sors, (i64)(k + I));
        _in_disco(&a->sors, domus_x, domus_z,
            g->mores.radius_gregis * 0.6f, &a->res.x, &a->res.z);
        a->res.status  = GREX_LATET;
        a->res.index   = k;
        a->directio    = sors_f32(&a->sors) * 2.0f * STEREOMETRIA_PI;
        a->declinatio  = sors_f32(&a->sors) < 0.5f ? -0.9f : 0.9f;
    }
}

interior vacuum
_exitum_struere (
    Grex* g)
{
    i32 n     = ZEPHYRUM;
    i32 vivi  = ZEPHYRUM;
    i32 k;
    i32 q;

    per (k = ZEPHYRUM; k < GREX_GREGES_MAXIMI; k++)
    {
        Unus* u = &g->greges[k];

        si (!u->vivus)
        {
            perge;
        }
        per (q = ZEPHYRUM; q < u->numerus; q++)
        {
            g->exitus[n]       = u->animalia[q].res;
            g->exitus[n].grex  = vivi;
            g->exitus[n].gyrus  = u->animalia[q].directio * 180.0f
                / STEREOMETRIA_PI;
            n++;
        }
        vivi++;
    }
    g->exitus_numerus  = n;
    g->vivi            = vivi;
}

vacuum
grex_mores_ponere (
                  Grex* g,
    constans GrexMores* mores)
{
    GrexMores novi;
    GrexMores veteres;
          i32 k;

    si (!g)
    {
        redde;
    }
    novi = mores ? *mores : grex_mores_ovium();
    _mores_cogere(&novi);
    veteres   = g->mores;
    g->mores  = novi;
    si (   memcmp(&novi.spatium_sedis, &veteres.spatium_sedis,
               magnitudo(f32)) == ZEPHYRUM
        && memcmp(&novi.frequentia, &veteres.frequentia,
               magnitudo(f32)) == ZEPHYRUM
        && novi.minima == veteres.minima
        && novi.maxima == veteres.maxima)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < GREX_GREGES_MAXIMI; k++)
    {
        g->greges[k].vivus = FALSUM;
    }
    _exitum_struere(g);
}

i32
grex_curare (
              Grex* g,
               f32  x,
               f32  z,
               f32  radius,
    GrexLocusAptus  aptus,
            vacuum* contextus)
{
    f32 spatium;
    f32 ultra;
    s32 ab_x;
    s32 ad_x;
    s32 ab_z;
    s32 ad_z;
    s32 sedes_x;
    s32 sedes_z;
    i32 k;

    si (!g)
    {
        redde ZEPHYRUM;
    }
    si (!(radius > 0.0f))
    {
        radius = 0.0f;
    }
    spatium  = g->mores.spatium_sedis;
    ultra    = radius * 1.25f;
    per (k = ZEPHYRUM; k < GREX_GREGES_MAXIMI; k++)
    {
        Unus* u    = &g->greges[k];
         f32  d_x  = u->domus_x - x;
         f32  d_z  = u->domus_z - z;

        si (u->vivus && d_x * d_x + d_z * d_z > ultra * ultra)
        {
            u->vivus = FALSUM;
        }
    }
    ab_x = (s32)floor((f64)((x - radius) / spatium));
    ad_x = (s32)floor((f64)((x + radius) / spatium));
    ab_z = (s32)floor((f64)((z - radius) / spatium));
    ad_z = (s32)floor((f64)((z + radius) / spatium));
    per (sedes_z = ab_z; sedes_z <= ad_z; sedes_z++)
    {
        per (sedes_x = ab_x; sedes_x <= ad_x; sedes_x++)
        {
            Sors sors;
             f32 domus_x = 0.0f;
             f32 domus_z = 0.0f;
             i32 numerus = ZEPHYRUM;

            si (   _gregem_invenire(g, sedes_x, sedes_z)
                || !_sedem_legere(g, sedes_x, sedes_z, aptus,
                       contextus, &domus_x, &domus_z, &numerus, &sors)
                || (domus_x - x) * (domus_x - x)
                    + (domus_z - z) * (domus_z - z) > radius * radius)
            {
                perge;
            }
            per (k = ZEPHYRUM; k < GREX_GREGES_MAXIMI; k++)
            {
                si (!g->greges[k].vivus)
                {
                    _gregem_condere(g, &g->greges[k], sedes_x,
                        sedes_z, domus_x, domus_z, numerus, &sors);
                    frange;
                }
            }
        }
    }
    _exitum_struere(g);
    redde g->vivi;
}


/* ============================================================
 * MOTUS
 * ============================================================ */

/* aqua nimis profunda in altitudine soli y? */
interior b32
_nimis_altum (
    constans MundusSolum* solum,
                     f32  y)
{
    redde solum->fundi != NIHIL
        && y < solum->aquae_altitudo - VADUM_ANIMALIS;
}

/* potestne animal in (x, z) stare? *y: solum ibi */
interior b32
_locus_bonus (
           constans Grex* g,
    constans MundusSolum* solum,
                     f32  x,
                     f32  z,
                     f32* y)
{
    redde mundus_solum_stare(solum, x, z, g->mores.radius_corporis)
        && mundus_solum_altitudo(solum, x, z, y)
        && !_nimis_altum(solum, *y);
}

/* passus in directionem datam; FALSUM (nihil motum) si regula
 * gressus aut aqua alta obstat */
interior b32
_ire (
           constans Grex* g,
                  Animal* a,
    constans MundusSolum* solum,
                     f32  directio,
                     f32  passus)
{
    f32 x = a->res.x + (f32)sin((f64)directio) * passus;
    f32 z = a->res.z + (f32)cos((f64)directio) * passus;
    f32 y = 0.0f;

    si (   !mundus_solum_licet(solum, a->res.x, a->res.z, x, z,
               g->mores.radius_corporis)
        || !mundus_solum_altitudo(solum, x, z, &y)
        || _nimis_altum(solum, y))
    {
        redde FALSUM;
    }
    a->res.x = x;
    a->res.y = y;
    a->res.z = z;
    redde VERUM;
}

interior vacuum
_statum_ponere (
        Animal* a,
    GrexStatus  status,
           f32  mora)
{
    si (a->res.status != status)
    {
        a->res.tempus = 0.0f;
    }
    a->res.status  = status;
    a->mora        = mora;
}

interior vacuum
_fugam_incipere (
    Animal* a,
       f32  periculum_x,
       f32  periculum_z)
{
    f32 d_x = a->res.x - periculum_x;
    f32 d_z = a->res.z - periculum_z;

    si (d_x * d_x + d_z * d_z > 0.0001f)
    {
        a->directio = (f32)atan2((f64)d_x, (f64)d_z);
    }
    /* non omnia recta eadem via fugiunt */
    a->directio += (sors_f32(&a->sors) - 0.5f) * 0.7f;
    a->ad_aquam = FALSUM;
    _statum_ponere(a, GREX_FUGIT, 1.5f + 1.5f * sors_f32(&a->sors));
}

/* quid deinde? status quiescens finitus est */
interior vacuum
_eligere (
           constans Grex* g,
                    Unus* u,
                  Animal* a,
    constans MundusSolum* solum,
                     b32  nox)
{
    f32 d_x     = a->res.x - u->centrum_x;
    f32 d_z     = a->res.z - u->centrum_z;
    f32 radius  = g->mores.radius_gregis;
    f32 casus_f;
    f32 y        = 0.0f;
    i32 k;

    a->ad_aquam = FALSUM;
    si (u->iter_aquae > 0.0f && !a->potus)
    {
        /* ad litus, quisque paulo alibi */
        per (k = ZEPHYRUM; k < IV; k++)
        {
            _in_disco(&a->sors, u->aqua_x, u->aqua_z, 2.0f,
                &a->meta_x, &a->meta_z);
            si (_locus_bonus(g, solum, a->meta_x, a->meta_z, &y))
            {
                a->ad_aquam = VERUM;
                _statum_ponere(a, GREX_AMBULAT, 40.0f);
                redde;
            }
        }
    }
    si (d_x * d_x + d_z * d_z > radius * radius * DISTANTIA_MAXIMA
        * DISTANTIA_MAXIMA)
    {
        /* nimis procul: ad gregem redit */
        _in_disco(&a->sors, u->centrum_x, u->centrum_z, radius * 0.5f,
            &a->meta_x, &a->meta_z);
        _statum_ponere(a, GREX_AMBULAT, 30.0f);
        redde;
    }
    casus_f = sors_f32(&a->sors);
    si (nox)
    {
        si (casus_f < 0.8f)
        {
            _statum_ponere(a, GREX_STAT,
                15.0f + 25.0f * sors_f32(&a->sors));
        }
        alioquin
        {
            _statum_ponere(a, GREX_PASCITUR,
                5.0f + 5.0f * sors_f32(&a->sors));
        }
        redde;
    }
    si (casus_f < 0.5f)
    {
        _statum_ponere(a, GREX_PASCITUR,
            6.0f + 8.0f * sors_f32(&a->sors));
        redde;
    }
    si (casus_f < 0.82f)
    {
        per (k = ZEPHYRUM; k < IV; k++)
        {
            _in_disco(&a->sors, u->centrum_x, u->centrum_z, radius,
                &a->meta_x, &a->meta_z);
            si (_locus_bonus(g, solum, a->meta_x, a->meta_z, &y))
            {
                _statum_ponere(a, GREX_AMBULAT, 25.0f);
                redde;
            }
        }
    }
    _statum_ponere(a, GREX_STAT, 2.0f + 4.0f * sors_f32(&a->sors));
}

interior vacuum
_animal_promovere (
           constans Grex* g,
                    Unus* u,
                  Animal* a,
    constans MundusSolum* solum,
                     f32  dt,
                     b32  periculum,
                     f32  periculum_x,
                     f32  periculum_z,
                     b32  nox)
{
    f32 y = 0.0f;
    f32 d_x;
    f32 d_z;

    si (!solum)
    {
        a->res.status = GREX_LATET;
        redde;
    }
    si (a->res.status == GREX_LATET)
    {
        si (_locus_bonus(g, solum, a->res.x, a->res.z, &y))
        {
            a->res.y = y;
            _statum_ponere(a, GREX_STAT, 3.0f * sors_f32(&a->sors));
            a->res.tempus = 0.0f;
        }
        alioquin
        {
            /* locus alius prope centrum; gradu proximo iudicatur */
            f32 x = 0.0f;
            f32 z = 0.0f;

            _in_disco(&a->sors, u->centrum_x, u->centrum_z,
                g->mores.radius_gregis * 0.7f, &x, &z);
            si (_locus_bonus(g, solum, x, z, &y))
            {
                a->res.x = x;
                a->res.z = z;
            }
        }
        redde;
    }
    si (!mundus_solum_altitudo(solum, a->res.x, a->res.z, &y))
    {
        /* tabula sub pedibus abiit (fenestra mota) */
        a->res.status = GREX_LATET;
        redde;
    }
    a->res.y       = y;
    a->res.tempus  += dt;

    si (periculum && a->res.status != GREX_FUGIT)
    {
        f32 metus = g->mores.metus;

        d_x = a->res.x - periculum_x;
        d_z = a->res.z - periculum_z;
        si (d_x * d_x + d_z * d_z < metus * metus)
        {
            _fugam_incipere(a, periculum_x, periculum_z);
            u->pavor    = 1.0f;
            u->pavor_x  = a->res.x;
            u->pavor_z  = a->res.z;
        }
        alioquin si (u->pavor > 0.0f)
        {
            d_x = a->res.x - u->pavor_x;
            d_z = a->res.z - u->pavor_z;
            si (d_x * d_x + d_z * d_z < metus * metus * 4.0f)
            {
                _fugam_incipere(a, periculum_x, periculum_z);
            }
        }
    }

    commutatio (a->res.status)
    {
    casus GREX_FUGIT:
        a->mora -= dt;
        si (!_ire(g, a, solum, a->directio,
                g->mores.celeritas_cursus * dt))
        {
            a->directio = _angulum_reducere(a->directio
                + a->declinatio);
            (vacuum)_ire(g, a, solum, a->directio,
                g->mores.celeritas_cursus * dt);
        }
        si (a->mora <= 0.0f)
        {
            d_x = a->res.x - periculum_x;
            d_z = a->res.z - periculum_z;
            si (   periculum && d_x * d_x + d_z * d_z
                < g->mores.metus * g->mores.metus * 4.0f)
            {
                _fugam_incipere(a, periculum_x, periculum_z);
            }
            alioquin
            {
                _statum_ponere(a, GREX_STAT,
                    1.0f + 2.0f * sors_f32(&a->sors));
            }
        }
        frange;
    casus GREX_AMBULAT:
    {
        f32 versio;
        f32 ad_metam;

        a->mora  -= dt;
        d_x      = a->meta_x - a->res.x;
        d_z      = a->meta_z - a->res.z;
        si (d_x * d_x + d_z * d_z < 0.35f * 0.35f)
        {
            si (a->ad_aquam)
            {
                a->potus = VERUM;
                _statum_ponere(a, GREX_BIBIT,
                    5.0f + 4.0f * sors_f32(&a->sors));
            }
            alioquin
            {
                _statum_ponere(a, GREX_PASCITUR,
                    6.0f + 8.0f * sors_f32(&a->sors));
            }
            frange;
        }
        ad_metam  = (f32)atan2((f64)d_x, (f64)d_z);
        versio    = _angulum_reducere(ad_metam - a->directio);
        versio    = _cogere(versio, -VERSIO_GRESSUS * dt,
            VERSIO_GRESSUS * dt);
        a->directio = _angulum_reducere(a->directio + versio);
        si (   !_ire(g, a, solum, a->directio,
                   g->mores.celeritas_gressus * dt)
            || a->mora <= 0.0f)
        {
            /* impeditum aut serum: prope litus bibit, aliter stat
             * et metam aliam eliget */
            si (   a->ad_aquam
                && d_x * d_x + d_z * d_z < 4.0f * 4.0f)
            {
                a->potus = VERUM;
                _statum_ponere(a, GREX_BIBIT,
                    5.0f + 4.0f * sors_f32(&a->sors));
            }
            alioquin
            {
                _statum_ponere(a, GREX_STAT,
                    0.5f + sors_f32(&a->sors));
            }
        }
        frange;
    }
    ordinarius:
        a->mora -= dt;
        si (a->mora <= 0.0f)
        {
            _eligere(g, u, a, solum, nox);
        }
        frange;
    }
}

/* litus proximum circa centrum: radii in omnes partes; punctum
 * ultimum ubi stari potest ante aquam */
interior b32
_aquam_quaerere (
           constans Grex* g,
                    Unus* u,
    constans MundusSolum* solum)
{
    f32 optima   = AQUAE_SPATIUM * 2.0f;
    b32 inventa  = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < AQUAE_RADII; k++)
    {
        f32 angulus  = (f32)k * 2.0f * STEREOMETRIA_PI
            / (f32)AQUAE_RADII;
        f32 sinus    = (f32)sin((f64)angulus);
        f32 cosinus  = (f32)cos((f64)angulus);
        f32 bonus_x  = u->centrum_x;
        f32 bonus_z  = u->centrum_z;
        b32 bonus    = FALSUM;
        f32 d;

        per (d = AQUAE_PASSUS; d <= AQUAE_SPATIUM; d += AQUAE_PASSUS)
        {
                        f32 x      = u->centrum_x + sinus * d;
                        f32 z      = u->centrum_z + cosinus * d;
                        f32 y      = 0.0f;
            MundusSoliGenus genus  = mundus_solum_genus(solum, x, z);

            si (genus == MUNDUS_SOLUM_NIHIL)
            {
                frange;
            }
            si (   genus == MUNDUS_SOLUM_AQUA
                || (   genus == MUNDUS_SOLUM_GRESSIBILE
                    && mundus_solum_summum(solum, x, z, &y)
                    && _nimis_altum(solum, y)))
            {
                si (bonus && d < optima)
                {
                    optima     = d;
                    u->aqua_x  = bonus_x;
                    u->aqua_z  = bonus_z;
                    inventa    = VERUM;
                }
                frange;
            }
            si (_locus_bonus(g, solum, x, z, &y))
            {
                bonus_x  = x;
                bonus_z  = z;
                bonus    = VERUM;
            }
        }
    }
    redde inventa;
}

/* animalia eiusdem gregis quae se tangunt leniter separantur */
interior vacuum
_separare (
           constans Grex* g,
                    Unus* u,
    constans MundusSolum* solum)
{
    f32 minimum = g->mores.radius_corporis * 2.2f;
    i32 k;
    i32 q;

    per (k = ZEPHYRUM; k < u->numerus; k++)
    {
        per (q = k + I; q < u->numerus; q++)
        {
            Animal* a    = &u->animalia[k];
            Animal* b    = &u->animalia[q];
               f32  d_x  = b->res.x - a->res.x;
               f32  d_z  = b->res.z - a->res.z;
               f32  d2   = d_x * d_x + d_z * d_z;
               f32  d;
               f32  directio;

            si (   a->res.status == GREX_LATET
                || b->res.status == GREX_LATET
                || d2            >= minimum * minimum)
            {
                perge;
            }
            d         = (f32)sqrt((f64)d2);
            directio  = d > 0.001f ? (f32)atan2((f64)d_x, (f64)d_z)
                : (f32)(k + q);
            (vacuum)_ire(g, b, solum, directio, (minimum - d) * 0.5f);
            (vacuum)_ire(g, a, solum,
                directio + STEREOMETRIA_PI, (minimum - d) * 0.5f);
        }
    }
}

interior vacuum
_gregem_promovere (
           constans Grex* g,
                    Unus* u,
    constans MundusSolum* solum,
                     f32  dt,
                     b32  periculum,
                     f32  periculum_x,
                     f32  periculum_z,
                     b32  nox)
{
    f32 media_x  = 0.0f;
    f32 media_z  = 0.0f;
    i32 visa     = ZEPHYRUM;
    b32 fugiunt  = FALSUM;
    i32 k;

    si (u->pavor > 0.0f)
    {
        u->pavor -= dt;
    }
    si (solum)
    {
        u->vagatio -= dt;
        si (u->vagatio <= 0.0f)
        {
            f32 x = 0.0f;
            f32 z = 0.0f;
            f32 y = 0.0f;

            _in_disco(&u->sors, u->domus_x, u->domus_z,
                g->mores.radius_gregis * 1.5f, &x, &z);
            si (_locus_bonus(g, solum, x, z, &y))
            {
                u->centrum_x = x;
                u->centrum_z = z;
            }
            u->vagatio = 30.0f + 60.0f * sors_f32(&u->sors);
        }
        si (u->iter_aquae > 0.0f)
        {
            u->iter_aquae -= dt;
            si (u->iter_aquae <= 0.0f)
            {
                u->iter_aquae  = 0.0f;
                u->sitis       = 120.0f + 120.0f * sors_f32(&u->sors);
                per (k = ZEPHYRUM; k < u->numerus; k++)
                {
                    u->animalia[k].potus = FALSUM;
                }
            }
        }
        alioquin
        {
            u->sitis -= dt;
            si (u->sitis <= 0.0f && !nox)
            {
                si (_aquam_quaerere(g, u, solum))
                {
                    u->iter_aquae = AQUAE_ITER;
                }
                alioquin
                {
                    u->sitis = 60.0f;
                }
            }
        }
    }
    per (k = ZEPHYRUM; k < u->numerus; k++)
    {
        Animal* a = &u->animalia[k];

        _animal_promovere(g, u, a, solum, dt, periculum, periculum_x,
            periculum_z, nox);
        si (a->res.status != GREX_LATET)
        {
            media_x += a->res.x;
            media_z += a->res.z;
            visa++;
            si (a->res.status == GREX_FUGIT)
            {
                fugiunt = VERUM;
            }
        }
    }
    /* vox: horologium gregis; fugiens saepius, nocte rarius */
    u->vox_mora -= dt * (fugiunt ? VOCIS_FUGA : nox ? VOCIS_NOX : 1.0f);
    si (u->vox_mora <= 0.0f)
    {
        u->vox_mora = VOCIS_MORA_MINIMA + (VOCIS_MORA_MAXIMA
            - VOCIS_MORA_MINIMA) * sors_f32(&u->sors_vocis);
        si (visa > ZEPHYRUM)
        {
            i32 electum = (i32)sors_inter(&u->sors_vocis, ZEPHYRUM,
                (s32)visa - I);

            per (k = ZEPHYRUM; k < u->numerus; k++)
            {
                si (u->animalia[k].res.status == GREX_LATET)
                {
                    perge;
                }
                si (electum == ZEPHYRUM)
                {
                    u->vox_parata = VERUM;
                    u->vox_animal = k;
                    u->vox_pavida = fugiunt;
                    frange;
                }
                electum--;
            }
        }
    }
    si (fugiunt && visa > ZEPHYRUM)
    {
        /* grex fugatus ubi constitit pascitur, non domum recta
         * redit (ad personam) */
        f32 pondus = _cogere(dt * 0.8f, 0.0f, 1.0f);

        u->centrum_x += (media_x / (f32)visa - u->centrum_x) * pondus;
        u->centrum_z += (media_z / (f32)visa - u->centrum_z) * pondus;
    }
    si (solum)
    {
        _separare(g, u, solum);
    }
}

vacuum
grex_gradus (
                    Grex* g,
    constans MundusSolum* solum,
                     f32  secundae,
                     b32  periculum,
                     f32  periculum_x,
                     f32  periculum_z,
                     f32  hora)
{
    b32 nox;
    i32 k;
    i32 vivi = ZEPHYRUM;

    si (!g || !(secundae > 0.0f))
    {
        redde;
    }
    si (secundae > 0.1f)
    {
        secundae = 0.1f;
    }
    si (solum && !solum->genera)
    {
        solum = NIHIL;
    }
    nox = hora >= 0.0f && (hora < 5.0f || hora > 21.0f);
    per (k = ZEPHYRUM; k < GREX_GREGES_MAXIMI; k++)
    {
        si (g->greges[k].vivus)
        {
            Unus* u = &g->greges[k];

            _gregem_promovere(g, u, solum, secundae, periculum,
                periculum_x, periculum_z, nox);
            si (u->vox_parata)
            {
                u->vox_parata = FALSUM;
                si (g->voces_numerus < GREX_VOCES_MAXIMAE)
                {
                    constans GrexAnimal* a =
                        &u->animalia[u->vox_animal].res;
                                GrexVox* v =
                                    &g->voces[g->voces_numerus++];

                    v->x       = a->x;
                    v->y       = a->y;
                    v->z       = a->z;
                    v->grex    = vivi;
                    v->index   = u->vox_animal;
                    v->pavida  = u->vox_pavida;
                }
            }
            vivi++;
        }
    }
    _exitum_struere(g);
}

i32
grex_voces_haurire (
       Grex* g,
    GrexVox* voces,
        i32  maxima)
{
    i32 n;
    i32 k;

    si (!g || !voces || maxima == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    n = g->voces_numerus < maxima ? g->voces_numerus : maxima;
    per (k = ZEPHYRUM; k < n; k++)
    {
        voces[k] = g->voces[k];
    }
    per (k = n; k < g->voces_numerus; k++)
    {
        g->voces[k - n] = g->voces[k];
    }
    g->voces_numerus -= n;
    redde n;
}

constans GrexAnimal*
grex_animalia (
    constans Grex* g,
              i32* numerus)
{
    si (numerus)
    {
        *numerus = g ? g->exitus_numerus : ZEPHYRUM;
    }
    si (!g || g->exitus_numerus == ZEPHYRUM)
    {
        redde NIHIL;
    }
    redde g->exitus;
}

i32
grex_greges (
    constans Grex* g)
{
    redde g ? g->vivi : ZEPHYRUM;
}

b32
grex_centrum (
    constans Grex* g,
              i32  index,
              f32* centrum_x,
              f32* centrum_z,
              f32* domus_x,
              f32* domus_z)
{
    i32 vivi = ZEPHYRUM;
    i32 k;

    si (!g)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < GREX_GREGES_MAXIMI; k++)
    {
        constans Unus* u = &g->greges[k];

        si (!u->vivus)
        {
            perge;
        }
        si (vivi == index)
        {
            si (centrum_x)
            {
                *centrum_x = u->centrum_x;
            }
            si (centrum_z)
            {
                *centrum_z = u->centrum_z;
            }
            si (domus_x)
            {
                *domus_x = u->domus_x;
            }
            si (domus_z)
            {
                *domus_z = u->domus_z;
            }
            redde VERUM;
        }
        vivi++;
    }
    redde FALSUM;
}
