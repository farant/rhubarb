/* ignis_area.c - vide ignis_area.h */

#include "ignis_area.h"
#include "corpora_forma.h"
#include <math.h>
#include <string.h>

#define LUSOR             VI
#define DOLII_LATERA      VIII
#define DOLII_DENSITAS    170.0f
#define CISTAE_DENSITAS   280.0f
#define LUSORIS_CELERITAS 4.5f
#define IACTUS_CELERITAS  8.0f
#define IACTUS_SURSUM     3.5f
#define MANUS             1.3f
/* dolium supra caput tentum */
#define TENTI_ALTITUDO    2.45f
#define PULSUS            7.0f
#define PULSUS_MANET      0.88f
/* unus gradus murum transire non potest */
#define PULSUS_MAXIMUS    12.0f

hic_manens constans IgnisMurus MURI[IGNIS_AREAE_MURI] = {
    { { 0.0f, 1.0f, -6.2f }, { 9.4f, 1.0f, 0.2f } },
    { { 0.0f, 0.4f, 6.2f }, { 9.4f, 0.4f, 0.2f } },
    { { -9.2f, 1.0f, 0.0f }, { 0.2f, 1.0f, 6.0f } },
    { { 9.2f, 1.0f, 0.0f }, { 0.2f, 1.0f, 6.0f } },
    { { 2.5f, 1.0f, -3.4f }, { 0.2f, 1.0f, 2.6f } }
};

/* catena a sinistra; tria post murum interiorem; tria ad iactum */
hic_manens constans f32 DOLIA[IGNIS_AREAE_DOLIA][II] = {
    { -7.0f, -3.5f }, { -4.9f, -3.9f }, { -2.8f, -3.5f },
    { -0.8f, -3.9f }, { 1.2f, -3.5f },
    { 4.2f, -3.6f }, { 6.0f, -4.4f }, { 7.8f, -3.4f },
    { -6.4f, 3.6f }, { -5.4f, 4.2f }, { -4.6f, 3.4f },
    { 5.4f, 2.0f }, { 6.1f, 2.0f }, { 5.75f, 2.65f },
    { 0.4f, 4.6f }, { 1.4f, 4.6f }
};

/* ultima: lusor */
hic_manens constans f32 PERSONAE[IGNIS_AREAE_METAE][II] = {
    { -3.9f, -2.2f }, { 0.2f, -2.4f }, { 3.4f, -2.0f },
    { 6.9f, -2.2f }, { 6.6f, 3.4f }, { 4.6f, 3.2f },
    { -7.6f, 1.0f }
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior f32
_quadratum (
    f32 x,
    f32 z)
{
    redde x * x + z * z;
}

b32
ignis_aream_creare (
    IgnisArea* area,
      Piscina* piscina)
{
    CorporaMores mores = corpora_mores_ordinarii();

    memset(area, ZEPHYRUM, magnitudo(*area));
    mores.limes_cadendi   = -5.0f;
    area->mundus          = corpora_creare(piscina, NIHIL, &mores);
    area->mores           = ignis_mores_ordinarii();
    area->mores.radius    = 3.2f;
    area->mores.impulsus  = 420.0f;
    redde area->mundus && ignis_aream_incipere(area);
}

interior CorporaManubrium
_corpus_ponere (
                CorporaMundus* mundus,
         CorporaCorporisGenus  genus,
           StereometriaVector  locus,
        constans CorporaForma* forma,
                          f32  densitas,
                          b32* bene)
{
      CorporaMateria materia  = corpora_materia_ordinaria();
        CorporaSitus situs    = corpora_situs_identitas();
    CorporaManubrium m;

    materia.densitas  = densitas;
    situs.positio     = locus;
    m                 = corpora_addere(mundus, genus, &situs);
    *bene = corpora_formam_addere(mundus, m, forma, NIHIL, &materia)
        && *bene;
    redde m;
}

interior b32
_dolia_ponere (
    IgnisArea* a)
{
    StereometriaVector puncta[DOLII_LATERA * II];
       CorporaConvexum solidum;
          CorporaForma forma;
                   b32 bene = VERUM;
                   i32 k;

    per (k = ZEPHYRUM; k < DOLII_LATERA; k++)
    {
        /* octagonum: sinus et cosinus computati, non ex math.h */
        hic_manens constans f32 COS[DOLII_LATERA] = {
            0.92388f, 0.38268f, -0.38268f, -0.92388f,
            -0.92388f, -0.38268f, 0.38268f, 0.92388f
        };
        f32 x = COS[k] * IGNIS_DOLII_RADIUS;
        f32 z = COS[(k + VI) % DOLII_LATERA] * IGNIS_DOLII_RADIUS;

        puncta[k] = _v(x, IGNIS_DOLII_ALTITUDO * 0.5f, z);
        puncta[k + DOLII_LATERA] = _v(x, -IGNIS_DOLII_ALTITUDO * 0.5f,
            z);
    }
    si (corpora_convexum_struere(puncta, DOLII_LATERA * II, &solidum)
        != CORPORA_CONVEXUM_BONUM)
    {
        redde FALSUM;
    }
    forma = corpora_forma_convexum(&solidum);
    per (k = ZEPHYRUM; k < IGNIS_AREAE_DOLIA; k++)
    {
        ignis_ponere(&a->dolia[k], _corpus_ponere(a->mundus,
            CORPORA_MOBILE, _v(DOLIA[k][0], IGNIS_DOLII_ALTITUDO * 0.5f,
            DOLIA[k][I]), &forma, DOLII_DENSITAS, &bene));
    }
    redde bene;
}

/* strues duae trium ordinum */
interior b32
_cistas_ponere (
    IgnisArea* a)
{
    CorporaConvexum solidum;
       CorporaForma forma;
                b32 bene = VERUM;
                i32 k;

    si (corpora_convexum_capsa(_v(IGNIS_CISTAE_DIMIDIUM,
        IGNIS_CISTAE_DIMIDIUM, IGNIS_CISTAE_DIMIDIUM), &solidum)
        != CORPORA_CONVEXUM_BONUM)
    {
        redde FALSUM;
    }
    forma = corpora_forma_convexum(&solidum);
    per (k = ZEPHYRUM; k < IGNIS_AREAE_CISTAE; k++)
    {
        f32 strues  = k < IX ? -1.0f : 5.6f;
        f32 z       = k < IX ? 1.6f : 0.6f;

        a->cistae[k] = _corpus_ponere(a->mundus, CORPORA_MOBILE,
            _v(strues + 0.64f * (f32)(k % III), IGNIS_CISTAE_DIMIDIUM
            * (1.0f + 2.0f * (f32)(k % IX / III)), z), &forma,
            CISTAE_DENSITAS, &bene);
    }
    redde bene;
}

b32
ignis_aream_incipere (
    IgnisArea* a)
{
    CorporaSoliMores solum    = corpora_solum_ordinarium();
        CorporaForma capsula  = corpora_forma_capsula(_v(0.0f,
            IGNIS_PERSONAE_RADIUS, 0.0f), _v(0.0f,
            IGNIS_PERSONAE_ALTITUDO
            - IGNIS_PERSONAE_RADIUS, 0.0f), IGNIS_PERSONAE_RADIUS);
                 b32 bene     = VERUM;
                 i32 k;

    corpora_vacare(a->mundus);
    memcpy(a->muri, MURI, magnitudo(MURI));
    a->visus_x      = 1.0f;
    a->visus_z      = 0.0f;
    a->tenetur      = -I;
    a->gradus       = ZEPHYRUM;
    a->explosionum  = ZEPHYRUM;
    a->fulgores     = ZEPHYRUM;
    bene            = corpora_solum_ponere(a->mundus, &solum);
    per (k = ZEPHYRUM; k < IGNIS_AREAE_MURI; k++)
    {
        CorporaConvexum solidum;
           CorporaForma forma;

        si (corpora_convexum_capsa(MURI[k].dimidium, &solidum)
            != CORPORA_CONVEXUM_BONUM)
        {
            redde FALSUM;
        }
        forma = corpora_forma_convexum(&solidum);
        (vacuum)_corpus_ponere(a->mundus, CORPORA_FIXUM, MURI[k].medium,
            &forma, 1000.0f, &bene);
    }
    bene = bene && _dolia_ponere(a) && _cistas_ponere(a);
    per (k = ZEPHYRUM; k < IGNIS_AREAE_METAE; k++)
    {
        IgnisPersona* p = &a->personae[k];

        memset(p, ZEPHYRUM, magnitudo(*p));
        p->x     = PERSONAE[k][0];
        p->z     = PERSONAE[k][I];
        p->vita  = IGNIS_AREAE_VITA;
        p->corpus  = _corpus_ponere(a->mundus, CORPORA_DUCTUM, _v(p->x,
            0.0f, p->z), &capsula, 1000.0f, &bene);
    }
    redde bene;
}


/* ==================================================
 * Gradus
 * ================================================== */

s32
ignis_areae_dolium_proximum (
    constans IgnisArea* a)
{
    constans IgnisPersona* l        = &a->personae[LUSOR];
                      f32  minima   = MANUS * MANUS;
                      s32  electum  = -I;
                      i32  k;

    per (k = ZEPHYRUM; k < IGNIS_AREAE_DOLIA; k++)
    {
        StereometriaVector p;
                       f32 d;

        si (a->dolia[k].status == IGNIS_ABEST || (s32)k == a->tenetur)
        {
            perge;
        }
        p  = corpora_situs(a->mundus, a->dolia[k].corpus).positio;
        /* paulum ante oculos quaeritur */
        d  = _quadratum(p.x - l->x - a->visus_x * 0.4f,
            p.z - l->z - a->visus_z * 0.4f);
        si (d < minima && p.y < 1.5f)
        {
            minima   = d;
            electum  = (s32)k;
        }
    }
    redde electum;
}

interior f32
_cogere (
    f32 v)
{
    redde v > PULSUS_MAXIMUS ? PULSUS_MAXIMUS : v < -PULSUS_MAXIMUS
        ? -PULSUS_MAXIMUS : v;
}

interior b32
_liberum (
    constans IgnisArea* a,
                   f32  x,
                   f32  z)
{
    i32 k;

    per (k = ZEPHYRUM; k < IGNIS_AREAE_MURI; k++)
    {
        constans IgnisMurus* m = &a->muri[k];

        si (   x > m->medium.x - m->dimidium.x - IGNIS_PERSONAE_RADIUS
            && x < m->medium.x + m->dimidium.x + IGNIS_PERSONAE_RADIUS
            && z > m->medium.z - m->dimidium.z - IGNIS_PERSONAE_RADIUS
            && z < m->medium.z + m->dimidium.z + IGNIS_PERSONAE_RADIUS)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* corpus DUCTUM per velocitatem ducitur, ut vicina pellat */
interior vacuum
_personam_movere (
       IgnisArea* a,
    IgnisPersona* p,
             f32  x,
             f32  z)
{
    f32 h  = corpora_mores_ordinarii().tempus;
    f32 vx;
    f32 vz;

    p->vx  = _cogere(p->vx);
    p->vz  = _cogere(p->vz);
    vx     = x + p->vx;
    vz     = z + p->vz;
    p->vx  *= PULSUS_MANET;
    p->vz  *= PULSUS_MANET;
    vx     = _liberum(a, p->x + vx * h, p->z) ? vx : 0.0f;
    p->x   += vx * h;
    vz     = _liberum(a, p->x, p->z + vz * h) ? vz : 0.0f;
    p->z   += vz * h;
    (vacuum)corpora_velocitatem_ponere(a->mundus, p->corpus, _v(vx,
        0.0f, vz), _v(0.0f, 0.0f, 0.0f));
}

interior vacuum
_manum_curare (
                 IgnisArea* a,
    constans IgnisVoluntas* v)
{
    constans IgnisPersona* l      = &a->personae[LUSOR];
             CorporaSitus  s      = corpora_situs_identitas();
       StereometriaVector  nulla  = _v(0.0f, 0.0f, 0.0f);

    si (v->manus && a->tenetur < ZEPHYRUM)
    {
        a->tenetur = ignis_areae_dolium_proximum(a);
    }
    alioquin si (v->manus)
    {
        (vacuum)corpora_velocitatem_ponere(a->mundus,
            a->dolia[a->tenetur].corpus, _v(a->visus_x
            * IACTUS_CELERITAS, IACTUS_SURSUM, a->visus_z
            * IACTUS_CELERITAS), _v(a->visus_z * 5.0f, 0.0f,
            -a->visus_x * 5.0f));
        a->tenetur = -I;
    }
    si (a->tenetur >= ZEPHYRUM)
    {
        s.positio = _v(l->x, TENTI_ALTITUDO, l->z);
        (vacuum)corpora_situm_ponere(a->mundus,
            a->dolia[a->tenetur].corpus, &s);
        (vacuum)corpora_velocitatem_ponere(a->mundus,
            a->dolia[a->tenetur].corpus, nulla, nulla);
    }
}

/* series tactorum fit damnum: pars vis, sursum rotundata */
interior vacuum
_metam_ferire (
                    IgnisArea* a,
    constans CorporaVisTactus* t)
{
    IgnisPersona* p = &a->personae[t->index];

    p->vx     += t->directio.x * PULSUS * t->pars;
    p->vz     += t->directio.z * PULSUS * t->pars;
    p->ictus  = a->gradus;
    si (t->index != LUSOR && p->vita > ZEPHYRUM)
    {
        p->vita -= (s32)ceil((f64)(t->pars * (f32)IGNIS_AREAE_VITA));
        si (p->vita <= ZEPHYRUM)
        {
            /* iacet: nemini obstat */
            (vacuum)corpora_tollere(a->mundus, p->corpus);
        }
    }
}

vacuum
ignis_aream_gradi (
                 IgnisArea* a,
    constans IgnisVoluntas* v)
{
    CorporaMeta metae[IGNIS_AREAE_METAE];
            f32 x = v->x;
            f32 z = v->z;
            f32 l = (f32)sqrt((f64)_quadratum(x, z));
            i32 k;

    a->gradus++;
    si (l > 1.0f)
    {
        x /= l;
        z /= l;
    }
    si (l > 0.1f)
    {
        a->visus_x = v->x / l;
        a->visus_z = v->z / l;
    }
    per (k = ZEPHYRUM; k < IGNIS_AREAE_METAE; k++)
    {
        _personam_movere(a, &a->personae[k], k == LUSOR ? x
            * LUSORIS_CELERITAS : 0.0f, k == LUSOR ? z
            * LUSORIS_CELERITAS : 0.0f);
    }
    si (v->accende)
    {
        s32 d = ignis_areae_dolium_proximum(a);

        d = a->tenetur >= ZEPHYRUM ? a->tenetur : d;
        si (d >= ZEPHYRUM)
        {
            (vacuum)ignis_accendere(&a->dolia[d], a->mores.mora);
        }
    }
    _manum_curare(a, v);
    corpora_gradi(a->mundus, NIHIL);
    memset(metae, ZEPHYRUM, magnitudo(metae));
    per (k = ZEPHYRUM; k < IGNIS_AREAE_METAE; k++)
    {
        constans IgnisPersona* p = &a->personae[k];

        metae[k].a = _v(p->x, IGNIS_PERSONAE_RADIUS, p->z);
        metae[k].b = _v(p->x, IGNIS_PERSONAE_ALTITUDO
            - IGNIS_PERSONAE_RADIUS, p->z);
        metae[k].radius = IGNIS_PERSONAE_RADIUS;
    }
    a->fulgores = ignes_gradi(a->dolia, IGNIS_AREAE_DOLIA, a->mundus,
        &a->mores, metae, IGNIS_AREAE_METAE, a->tacti,
        IGNIS_AREAE_TACTI, a->explosiones);
    a->explosionum += a->fulgores;
    per (k = ZEPHYRUM; k < a->fulgores; k++)
    {
        i32 j;

        per (j = ZEPHYRUM; j < a->explosiones[k].tactorum; j++)
        {
            constans CorporaVisTactus* t = &a->tacti[
                a->explosiones[k].primus + j];

            si (t->est_meta)
            {
                _metam_ferire(a, t);
            }
        }
    }
    si (   a->tenetur                  >= ZEPHYRUM
        && a->dolia[a->tenetur].status == IGNIS_ABEST)
    {
        a->tenetur = -I;
    }
}

/* via per loca; in quoque aut nihil aut actio una */
IgnisVoluntas
ignis_areae_dux (
    constans IgnisArea* a)
{
    /* x, z, I accende | II manus */
    hic_manens constans f32 VIA[][III] = {
        { -7.6f, -2.6f, 1.0f }, { -7.4f, 1.6f, 0.0f },
        { -6.4f, 2.7f, 2.0f }, { 2.4f, 3.0f, 0.0f },
        { 2.6f, 2.4f, 1.0f }, { 2.9f, 2.4f, 2.0f },
        { 0.0f, 3.2f, 0.0f }
    };
    hic_manens constans i32 GRADUS[] = { XC, 330u, 420u, 600u, 630u,
        650u, 900u };
             IgnisVoluntas  v;
     constans IgnisPersona* l = &a->personae[LUSOR];
                       i32  k = ZEPHYRUM;
                       f32  x;
                       f32  z;
                       f32  d;

    memset(&v, ZEPHYRUM, magnitudo(v));
    dum (k < VI && a->gradus >= GRADUS[k])
    {
        k++;
    }
    x = VIA[k][0] - l->x;
    z = VIA[k][I] - l->z;
    d = (f32)sqrt((f64)_quadratum(x, z));
    si (d > 0.15f)
    {
        v.x = x / d;
        v.z = z / d;
    }
    si (a->gradus + I == GRADUS[k])
    {
        v.accende  = VIA[k][II] == 1.0f;
        v.manus    = VIA[k][II] == 2.0f;
    }
    redde v;
}

i32
ignis_areae_digestum (
    constans IgnisArea* a)
{
    i32 d = corpora_digestum(a->mundus);
    i32 k;

    per (k = ZEPHYRUM; k < IGNIS_AREAE_METAE; k++)
    {
        d = (d ^ (i32)a->personae[k].vita) * 16777619u;
    }
    redde (d ^ a->explosionum) * 16777619u;
}
