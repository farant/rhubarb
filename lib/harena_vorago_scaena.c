/* harena_vorago_scaena.c - vide harena_vorago_scaena.h */

#include "harena_vorago_scaena.h"
#include "harena_ludicrum.h"
#include <math.h>
#include <string.h>

#define GRAVITAS          16.0f
#define PAUCAE            LXIV      /* res; plures: mundus maior */
#define VOLUTATIO         0.02f
#define GRADUS_QUIETIS    M
#define MURI_ALTI         12.0f     /* nihil evadit */
#define MURI_CRASSI       4.0f
#define MURI_LONGI        30.0f
#define BESTIAE_RADIUS    0.42f
#define BESTIAE_ALTITUDO  0.95f
#define VAGATIO           1.3f
#define TIMOR             1.9f      /* ultra oram foraminis */
#define TIMOR_RADII       0.45f     /* magnum longius timetur */
#define SALTUS_TIMORIS    3.4f
#define A_MURO            0.8f
#define ABSENTIA          (-60.0f)
#define LAXITAS           1.12f     /* automaton: vide vorago_dux.c */
#define MORAE_CIRCUM      CLXXX
#define FACTOR_SIGILLI    16777619u


/* ==================================================
 * Mundus
 * ================================================== */

b32
harena_scaena_incipere (
    HarenaVoragoScaena* s,
               Piscina* piscina)
{
    CorporaCapacitas capacitas  = corpora_capacitas_ordinaria();
        CorporaMores leges      = corpora_mores_ordinarii();
    CorporaSoliMores solum      = fauces_solum(0.0f);

    capacitas.corpora    = CL;
    capacitas.formae     = CCC;
    capacitas.convexa    = CL;
    capacitas.tactus     = M;
    si (s->numerus > PAUCAE)
    {
        capacitas.corpora  = CCXL;
        capacitas.tactus   = 4000u;
    }
    leges.gravitas       = stereometria_vector(0.0f, -GRAVITAS, 0.0f);
    leges.limes_cadendi  = -fauces_mores_ordinarii().profunditas;
    s->mundus            = corpora_creare(piscina, &capacitas, &leges);
    redde s->mundus && corpora_solum_ponere(s->mundus, &solum);
}

interior b32
_fixum_addere (
                      HarenaVoragoScaena* s,
             constans StereometriaVector* puncta)
{
     CorporaConvexum convexum;
        CorporaForma forma;
        CorporaSitus situs = corpora_situs_identitas();

    si (corpora_convexum_struere(puncta, VIII, &convexum)
        != CORPORA_CONVEXUM_BONUM)
    {
        redde FALSUM;
    }
    forma = corpora_forma_convexum(&convexum);
    redde corpora_formam_addere(s->mundus, corpora_addere(s->mundus,
        CORPORA_FIXUM, &situs), &forma, NIHIL, NIHIL);
}

b32
harena_scaena_planum_addere (
    HarenaVoragoScaena* s,
                   f32  n_x,
                   f32  n_z,
                   f32  d)
{
    StereometriaVector puncta[VIII];
                   i32 j;

    per (j = ZEPHYRUM; j < VIII; j++)
    {
        f32 u = j & I ? MURI_LONGI : -MURI_LONGI;
        f32 w = j & II ? d + MURI_CRASSI : d;

        puncta[j] = stereometria_vector(n_x * w - n_z * u, j & IV
            ? MURI_ALTI : -0.2f, n_z * w + n_x * u);
    }
    redde _fixum_addere(s, puncta);
}

b32
harena_scaena_murum_addere (
    HarenaVoragoScaena* s,
                   f32  minimum_x,
                   f32  maximum_x,
                   f32  minimum_z,
                   f32  maximum_z)
{
    StereometriaVector puncta[VIII];
                   i32 j;

    per (j = ZEPHYRUM; j < VIII; j++)
    {
        puncta[j] = stereometria_vector(j & I ? maximum_x : minimum_x,
            j & IV ? MURI_ALTI : -0.2f, j & II ? maximum_z : minimum_z);
    }
    redde _fixum_addere(s, puncta);
}

b32
harena_scaena_rem_ponere (
    HarenaVoragoScaena* s,
                   i32  k)
{
         constans HarenaRes* r        = &s->res[k];
    constans HarenaResForma* f        = harena_res_forma(r->genus);
             CorporaMateria  materia  = corpora_materia_ordinaria();
               CorporaSitus  situs;
                        i32  j;

    si (!f)
    {
        redde VERUM;              /* creatura */
    }
    situs.positio = stereometria_vector(r->x, r->y, r->z);
    situs.versio = r->versio;
    s->corpora[k] = corpora_addere(s->mundus, CORPORA_MOBILE, &situs);
    materia.densitas = f->densitas;
    materia.volutatio = VOLUTATIO;
    per (j = ZEPHYRUM; j < f->partium; j++)
    {
        CorporaConvexum convexum;
           CorporaForma forma;

        si (harena_res_solidum(&f->partes[j], &convexum)
            != CORPORA_CONVEXUM_BONUM)
        {
            redde FALSUM;
        }
        forma = corpora_forma_convexum(&convexum);
        si (!corpora_formam_addere(s->mundus, s->corpora[k], &forma,
            NIHIL, &materia))
        {
            redde FALSUM;
        }
    }
    s->cibi[k].corpus    = s->corpora[k];
    s->cibi[k].volumen   = corpora_moles(s->mundus, s->corpora[k]).moles
        / f->densitas * harena_ludicri_alimentum(r->genus);
    s->cibi[k].extensio  = harena_res_extensio(r->genus);
    redde VERUM;
}

b32
harena_scaena_componere (
    HarenaVoragoScaena* s)
{
    CorporaNumeri numeri;
              i32 k;

    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        s->creaturae[k] = PUGNA_NEMO;
        si (!harena_scaena_rem_ponere(s, k))
        {
            redde FALSUM;
        }
    }
    fac
    {
        corpora_gradi(s->mundus, NIHIL);
        corpora_numeri(s->mundus, &numeri);
    } dum (numeri.vigilantia > ZEPHYRUM
        && numeri.gradus < GRADUS_QUIETIS);
    s->reliquae = s->numerus;
    redde s->numerus > ZEPHYRUM;
}

vacuum
harena_scaena_agere (
    HarenaVoragoScaena* s,
       HarenaDevoratio* d)
{
    i32 k;

    (vacuum)fauces_petere(&s->fauces, s->mundus, PUGNA_DT);
    corpora_gradi(s->mundus, NIHIL);
    d->nummi   = ZEPHYRUM;
    d->maxima  = 0.0f;
    d->numerus  = fauces_devorare(&s->fauces, s->mundus, s->cibi,
        s->numerus, d->indices);
    per (k = ZEPHYRUM; k < d->numerus; k++)
    {
        HarenaResGenus genus     = s->res[d->indices[k]].genus;
                   f32 latitudo  = harena_res_latitudo(genus);

        s->devorata[d->indices[k]] = VERUM;
        s->reliquae--;
        d->nummi   += genus == HARENA_RES_NUMMUS ? I : ZEPHYRUM;
        d->maxima  = latitudo > d->maxima ? latitudo : d->maxima;
    }
}


/* ==================================================
 * Creaturae
 * ================================================== */

vacuum
harena_scaena_creaturas_addere (
    HarenaVoragoScaena* s,
                 Pugna* p,
   constans PugnaMores* mores)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        constans HarenaRes* r      = &s->res[k];
                       b32  limax  = r->genus == HARENA_RES_LIMAX;
             PugnaCreatura* c;
                       i32  index;

        si (!limax && r->genus != HARENA_RES_SPORA)
        {
            perge;
        }
        index = pugna_creaturam_addere(p, mores, limax ? PUGNA_LIMAX
            : PUGNA_SPORA, limax ? 1.0f : PUGNA_SPORAE_SCALA, r->x,
            r->z);
        s->creaturae[k] = index;
        si (index == PUGNA_NEMO)
        {
            s->devorata[k] = VERUM;
            s->reliquae--;
            perge;
        }
        c           = &p->creaturae[index];
        c->vagatio  = VAGATIO;
        c->sedes_x  = r->x;
        c->sedes_z  = r->z;
        c->ante_x   = r->x > 0.0f ? -0.8f : 0.8f;
        c->ante_z   = r->z > 0.0f ? -0.6f : 0.6f;
    }
}

/* corpus creaturae loco eius sequitur; sublata non adest */
interior vacuum
_cadentem_sequi (
    HarenaVoragoScaena* s,
                 Pugna* p,
                   i32  k)
{
     PugnaCreatura* c = &p->creaturae[s->creaturae[k]];
      CorporaSitus  situs;

    si (!corpora_vivit(s->mundus, s->corpora[k]))
    {
        c->adest         = FALSUM;
        s->creaturae[k]  = PUGNA_NEMO;
        redde;
    }
    situs  = corpora_situs(s->mundus, s->corpora[k]);
    c->x   = situs.positio.x;
    c->y   = situs.positio.y;
    c->z   = situs.positio.z;
    c->vx  = 0.0f;
    c->vy  = 0.0f;
    c->vz  = 0.0f;
}

/* quo ab foramine fugiat, intra cellam suam */
interior vacuum
_fugere (
       constans Fauces* f,
         PugnaCreatura* c,
          constans f32* cella)
{
    f32 x = c->x - f->x;
    f32 z = c->z - f->z;
    f32 d = (f32)sqrt((f64)(x * x + z * z));
    b32 ducebatur;

    ducebatur  = c->ducitur;
    c->ducitur = !fauces_clausae(f) && d < f->radius * (1.0f
        + TIMOR_RADII) + TIMOR && d > 0.01f;
    si (!c->ducitur)
    {
        redde;
    }
    si (!ducebatur && c->y < 0.05f)
    {
        c->vy = SALTUS_TIMORIS;        /* territa exsilit */
    }
    x = c->x + x / d * 3.0f;
    z = c->z + z / d * 3.0f;
    /* contra murum: secundum eum fugit */
    si (x < cella[ZEPHYRUM] + A_MURO || x > cella[I] - A_MURO)
    {
        z += c->z > f->z ? 1.5f : -1.5f;
    }
    si (z < cella[II] + A_MURO || z > cella[III] - A_MURO)
    {
        x += c->x > f->x ? 1.5f : -1.5f;
    }
    x = x < cella[ZEPHYRUM] + A_MURO ? cella[ZEPHYRUM] + A_MURO
        : (x > cella[I] - A_MURO ? cella[I] - A_MURO : x);
    z = z < cella[II] + A_MURO ? cella[II] + A_MURO
        : (z > cella[III] - A_MURO ? cella[III] - A_MURO : z);
    c->dux_x    = x;
    c->dux_z    = z;
    c->sedes_x  = x;
    c->sedes_z  = z;
}

vacuum
harena_scaena_creaturas_curare (
       HarenaVoragoScaena* s,
                    Pugna* p,
             constans f32  cellae[][IV],
                      i32  n)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
             PugnaCreatura* c;
        StereometriaVector  pedes;

        si (s->creaturae[k] == PUGNA_NEMO)
        {
            perge;
        }
        si (s->corpora[k].generatio != ZEPHYRUM)
        {
            _cadentem_sequi(s, p, k);
            perge;
        }
        c      = &p->creaturae[s->creaturae[k]];
        pedes  = stereometria_vector(c->x, 0.0f, c->z);
        si (fauces_solum_deest(&s->fauces, pedes, BESTIAE_RADIUS))
        {
            s->corpora[k] = fauces_personam_tradere(s->mundus, pedes,
                stereometria_vector(c->vx, 0.0f, c->vz), BESTIAE_RADIUS,
                BESTIAE_ALTITUDO, &s->cibi[k]);
            c->dormit   = VERUM;
            c->ducitur  = FALSUM;
            perge;
        }
        per (j = ZEPHYRUM; j < n; j++)
        {
            si (   (c->x >= cellae[j][ZEPHYRUM]
                && c->x <= cellae[j][I]) || j + I == n)
            {
                _fugere(&s->fauces, c, cellae[j]);
                frange;
            }
        }
    }
}

vacuum
harena_scaena_capsas_ponere (
    constans HarenaVoragoScaena* s,
                          Pugna* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        HarenaResGenus genus = s->res[k].genus;
          CorporaSitus situs;
                   f32 lata;
                   f32 alta;

        si (   genus < HARENA_RES_SELLA || genus >= HARENA_RES_FORMAE
            || genus == HARENA_RES_CANDELABRUM
            || !corpora_vivit(s->mundus, s->corpora[k]))
        {
            perge;
        }
        situs = corpora_situs(s->mundus, s->corpora[k]);
        si (situs.positio.y < -0.15f)
        {
            perge;
        }
        lata = harena_res_latitudo(genus) * 1.5f;
        alta = genus == HARENA_RES_PLUTEUS ? 0.5f : lata;
        si (genus == HARENA_RES_MENSA)
        {
            lata = HARENA_MENSAE_LONGA * 2.0f;
            alta = HARENA_MENSAE_LATA * 2.0f;
        }
        (vacuum)pugna_capsam_addere(p, situs.positio.x, situs.positio.z,
            lata, alta);
    }
}


/* ==================================================
 * Lusor machinalis
 * ================================================== */

b32
harena_scaena_petenda (
    constans HarenaVoragoScaena* s,
                 constans Pugna* p,
                            i32  k,
             StereometriaVector* locus)
{
    si (s->devorata[k])
    {
        redde FALSUM;
    }
    si (corpora_vivit(s->mundus, s->corpora[k]))
    {
        *locus = corpora_situs(s->mundus, s->corpora[k]).positio;
        redde locus->y > -0.3f;   /* cadens iam sua sponte venit */
    }
    si (s->creaturae[k] == PUGNA_NEMO)
    {
        redde FALSUM;
    }
    *locus = stereometria_vector(p->creaturae[s->creaturae[k]].x, 0.0f,
        p->creaturae[s->creaturae[k]].z);
    redde VERUM;
}

b32
harena_scaena_proximam_quaerere (
    constans HarenaVoragoScaena* s,
                 constans Pugna* p,
                            i32  vices,
                            b32  in_atrio,
             StereometriaVector* locus)
{
    f32 prior    = -1.0f;
    f32 minima;
    b32 inventa  = FALSUM;
    i32 k;

    fac
    {
        minima = 1.0e30f;
        per (k = ZEPHYRUM; k < s->numerus; k++)
        {
            StereometriaVector l;
                           f32 x;
                           f32 z;

            si (   harena_res_latitudo(s->res[k].genus) * LAXITAS
                >= s->fauces.radius
                || !harena_scaena_petenda(s, p, k, &l)
                || (in_atrio && !harena_ludicri_in_atrio(l.x, l.z)))
            {
                perge;
            }
            x = l.x - s->fauces.x;
            z = l.z - s->fauces.z;
            x = x * x + z * z;
            si (x > prior && x < minima)
            {
                minima   = x;
                *locus   = l;
                inventa  = VERUM;
            }
        }
        prior = minima;
    } dum (vices-- > ZEPHYRUM && prior < 1.0e29f);
    redde inventa;
}

PugnaVoluntas
harena_scaena_petere (
    constans HarenaVoragoScaena* s,
                            f32  x,
                            f32  z,
                            i32  ieiunium)
{
    PugnaVoluntas v;
              f32 l;

    memset(&v, ZEPHYRUM, magnitudo(v));
    si (ieiunium > MORAE_CIRCUM)
    {
        i32 pars  = ieiunium / XXX % IV;
        f32 d     = s->fauces.radius * 0.6f;

        x += pars == ZEPHYRUM ? d : pars == II ? -d : 0.0f;
        z += pars == I ? d : pars == III ? -d : 0.0f;
    }
    v.x  = (x - s->fauces.x) * 2.0f;
    v.z  = (z - s->fauces.z) * 2.0f;
    l    = (f32)sqrt((f64)(v.x * v.x + v.z * v.z));
    si (l > 1.0f)
    {
        v.x /= l;
        v.z /= l;
    }
    redde v;
}


/* ==================================================
 * Pugna et signatura
 * ================================================== */

vacuum
harena_athletam_celare (
    PugnaAthleta* a)
{
    a->alienus  = VERUM;
    a->x        = 0.0f;
    a->y        = ABSENTIA;
    a->z        = ABSENTIA;
    a->vx       = 0.0f;
    a->vy       = 0.0f;
    a->vz       = 0.0f;
    a->in_solo  = VERUM;
    a->actus    = PUGNA_LIBER;
    a->meta     = PUGNA_NEMO;
    a->gelu     = 0.0f;
    a->tutum    = 0.0f;
    a->series   = ZEPHYRUM;
}

vacuum
harena_scaena_pugnam_parare (
                  Pugna* p,
    constans PugnaMores* mores,
                    f32  latitudo,
                    f32  profunditas,
                    i64  semen)
{
    PugnaAthleta athletae[PUGNA_ATHLETAE];
             i32 passus = p->passus;
             i32 k;

    memcpy(athletae, p->athletae, magnitudo(athletae));
    pugna_incipere(p, mores, latitudo, profunditas, p->athletarum,
        semen);
    p->passus      = passus;
    p->sine_undis  = VERUM;
    memcpy(p->athletae, athletae, magnitudo(athletae));
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        PugnaAthleta* a = &p->athletae[k];

        a->vita = a->vita < I ? I : a->vita;
        a->vita = a->vita > mores->vita ? mores->vita : a->vita;
        harena_athletam_celare(a);
    }
}

interior i32
_miscere (
                i32  summa,
    constans vacuum* datum,
                i32  octeti)
{
    constans i8* q = (constans i8*)datum;
            i32  k;

    per (k = ZEPHYRUM; k < octeti; k++)
    {
        summa = (summa ^ q[k]) * FACTOR_SIGILLI;
    }
    redde summa;
}

i32
harena_scaena_miscere (
                            i32  summa,
    constans HarenaVoragoScaena* s)
{
    f32 numeri[IV];
    i32 digestum = corpora_digestum(s->mundus);

    numeri[ZEPHYRUM]  = s->fauces.x;
    numeri[I]         = s->fauces.z;
    numeri[II]        = s->fauces.radius;
    numeri[III]       = s->fauces.volumen;
    summa             = _miscere(summa, numeri, (i32)magnitudo(numeri));
    summa             = _miscere(summa, &digestum, IV);
    redde _miscere(summa, &s->reliquae, IV);
}
