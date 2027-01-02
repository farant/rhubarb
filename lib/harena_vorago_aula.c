/* harena_vorago_aula.c - vide harena_vorago_aula.h */

#include "harena_vorago_aula.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265f
#define LATITUDO          68.0f     /* pugnae: cellas omnes capit */
#define PROFUNDITAS       24.0f
#define CAPSAE_MUROS      V         /* pugnae ipsius */
#define PORTAE            2.5f      /* dimidium apertum */
#define PORTAE_VIA        1.0f      /* centrum foraminis in porta */
#define ULTRA_MURUM       0.35f     /* pars radii */
#define ULTRA_SUMMUM      1.6f
#define RADIUS_PRIMUS     2.6f      /* summus, cum aula incipit */
#define GIGANTIS_X        23.0f
#define GIGANTIS_Z        (-2.5f)
#define GIGANTIS_VISUS    13.0f
#define GIGANTIS_CORPUS   2.4f      /* radius cadentis */
#define TRUCIS_CORPUS     1.7f
#define ORAE_ALTITUDO     (-0.8f)   /* supra: in ora adhuc nutat */
#define ORAE_TRACTUS      4.5f
#define GIGANTIS_FUNDUS   (-26.0f)
#define SAXI_CASUS        9.0f
#define SAXI_PARS         0.55f     /* velocitatis servata */
#define ILLECEBRA         8.0f      /* automaton: a gigante */

constans f32 HARENA_AULAE_FINES[HARENA_AULAE_CELLAE][IV] = {
    { -9.0f, 9.0f, -6.0f, 6.0f },
    { 10.0f, 32.0f, -9.0f, 7.0f },
    { -26.0f, -10.0f, -6.0f, 6.0f }
};

/* x minimum, maximum, z minimum, maximum */
hic_manens constans f32 MURI[HARENA_AULAE_MURI][IV] = {
    { -30.0f, 10.0f, -10.0f, -6.0f }, { -30.0f, 10.0f, 6.0f, 10.0f },
    { -30.0f, -26.0f, -6.0f, 6.0f },
    { -10.0f, -9.0f, -6.0f, -PORTAE }, { -10.0f, -9.0f, PORTAE, 6.0f },
    { 9.0f, 10.0f, -10.0f, -PORTAE }, { 9.0f, 10.0f, PORTAE, 10.0f },
    { 9.0f, 34.0f, -12.0f, -9.0f }, { 9.0f, 34.0f, 7.0f, 11.0f },
    { 32.0f, 34.0f, -9.0f, 7.0f }
};


/* ==================================================
 * Foramen
 * ================================================== */

/* quantum area foraminis crescat (radii quadratum), non ex volumine:
 * res magnae et parvae hic numero, non pondere aestimantur */
interior f32
_cibus (
    HarenaResGenus genus)
{
    commutatio (genus)
    {
        casus HARENA_RES_COLUMNA:
            redde 1.3f;
        casus HARENA_RES_SAXUM:
            redde 1.2f;
        casus HARENA_RES_LIMAX:
        casus HARENA_RES_SPORA:
            redde 0.6f;
        casus HARENA_RES_RUDERA:
            redde 0.0f;
        casus HARENA_RES_URNA:
            redde 0.25f;
        ordinarius:
            redde 0.5f;
    }
}

/* volumen quo radius @radius petatur */
interior f32
_volumen (
    constans Fauces* f,
                f32  radius)
{
    f32 r = f->mores.radius_initialis;

    redde (radius * radius - r * r) * PI / f->mores.incrementum;
}

/* locus proximus in cellis et portis, ubi centrum esse licet */
interior vacuum
_retinere (
    Fauces* f)
{
    f32 margo   = f->radius * ULTRA_MURUM;
    f32 minima  = 1.0e30f;
    f32 x       = f->x;
    f32 z       = f->z;
    i32 k;

    margo = margo > ULTRA_SUMMUM ? ULTRA_SUMMUM : margo;
    per (k = ZEPHYRUM; k < HARENA_AULAE_CELLAE + II; k++)
    {
        f32 fines[IV];
        f32 u;
        f32 w;
        f32 d;

        si (k < HARENA_AULAE_CELLAE)
        {
            fines[ZEPHYRUM]  = HARENA_AULAE_FINES[k][ZEPHYRUM] + margo;
            fines[I]         = HARENA_AULAE_FINES[k][I] - margo;
            fines[II]        = HARENA_AULAE_FINES[k][II] + margo;
            fines[III]       = HARENA_AULAE_FINES[k][III] - margo;
        }
        alioquin
        {
            f32 medium = k == HARENA_AULAE_CELLAE ? 9.5f : -9.5f;

            fines[ZEPHYRUM]  = medium - 0.6f - margo;
            fines[I]         = medium + 0.6f + margo;
            fines[II]        = -PORTAE_VIA;
            fines[III]       = PORTAE_VIA;
        }
        u  = f->x < fines[ZEPHYRUM] ? fines[ZEPHYRUM]
            : (f->x > fines[I] ? fines[I] : f->x);
        w  = f->z < fines[II] ? fines[II]
            : (f->z > fines[III] ? fines[III] : f->z);
        d  = (u - f->x) * (u - f->x) + (w - f->z) * (w - f->z);
        si (d < minima)
        {
            minima  = d;
            x       = u;
            z       = w;
        }
    }
    f->x = x;
    f->z = z;
}


/* ==================================================
 * Initium
 * ================================================== */

b32
harena_aula_parare (
    HarenaVoragoAula* a,
             Piscina* piscina,
   HarenaCameraGenus  genus,
                 i64  semen)
{
    HarenaVoragoScaena* s = &a->scaena;
                   i32  k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    a->genus    = genus;
    s->numerus  = harena_vorago_aulam_instruere(s->res, genus, semen);
    si (!harena_scaena_incipere(s, piscina))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < HARENA_AULAE_MURI; k++)
    {
        si (!harena_scaena_murum_addere(s, MURI[k][ZEPHYRUM],
            MURI[k][I], MURI[k][II], MURI[k][III]))
        {
            redde FALSUM;
        }
    }
    si (!harena_scaena_componere(s))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        s->cibi[k].volumen = _cibus(s->res[k].genus) * PI;
        si (s->res[k].genus == HARENA_RES_RUDERA)
        {
            a->rudera = k;
        }
    }
    redde VERUM;
}

/* @mores NIHIL: ordinarii loci */
interior vacuum
_mores_ponere (
       HarenaVoragoAula* a,
    constans GigasMores* mores)
{
    b32 truces = a->genus == HARENA_CAMERA_OFFICINAE;

    a->mores           =
        mores ? *mores : truces ? trux_mores_ordinarii()
        : gigas_mores_ordinarii();
    a->mores.altitudo  *= truces ? HARENA_TRUCIS_FACTOR
        : HARENA_GIGANTIS_FACTOR;
    a->mores.damnum    = ZEPHYRUM;
}

vacuum
harena_aula_incipere (
             HarenaVoragoAula* a,
                        Pugna* p,
          constans PugnaMores* pugnae,
          constans GigasMores* gigantis,
              constans Fauces* camerae,
                          i64  semen)
{
    FaucesMores mores = fauces_mores_ordinarii();

    /* foramen idem manet, paulo minus fit dum oculus recedit */
    mores.radius_initialis  = camerae->radius < RADIUS_PRIMUS
        ? camerae->radius : RADIUS_PRIMUS;
    mores.incrementum = 1.0f;
    fauces_incipere(&a->scaena.fauces, &mores, 0.0f, camerae->x,
        camerae->z);
    fauces_aperire(&a->scaena.fauces);
    a->scaena.fauces.radius  = camerae->radius;

    harena_scaena_pugnam_parare(p, pugnae, LATITUDO, PROFUNDITAS,
        semen);
    harena_aula_ante(a, p);
    harena_scaena_creaturas_addere(&a->scaena, p, pugnae);
    _mores_ponere(a, gigantis);
    a->fauces_gigantis = a->genus == HARENA_CAMERA_OFFICINAE
        ? HARENA_AULAE_TRUCIS : HARENA_AULAE_GIGANTIS;
    si (gigantes_ponere(&a->gigantes, p, pugnae, &a->mores,
        a->genus == HARENA_CAMERA_OFFICINAE ? HARENA_TRUCES : I,
        GIGANTIS_X, GIGANTIS_Z, -0.8f, 0.6f))
    {
        gigantes_visum_ponere(&a->gigantes, 0.01f, 0.0f);
        gigantes_fines_ponere(&a->gigantes,
            HARENA_AULAE_FINES[I][ZEPHYRUM],
            HARENA_AULAE_FINES[I][I], HARENA_AULAE_FINES[I][II],
            HARENA_AULAE_FINES[I][III]);
    }
    alioquin
    {
        a->gigas_devoratus = VERUM;
    }
}

vacuum
harena_aula_ante (
    constans HarenaVoragoAula* a,
                        Pugna* p)
{
    i32 k;

    p->capsarum = CAPSAE_MUROS;
    per (k = ZEPHYRUM; k < HARENA_AULAE_MURI; k++)
    {
        constans f32* m = MURI[k];

        (vacuum)pugna_capsam_addere(p, (m[ZEPHYRUM] + m[I]) * 0.5f,
            (m[II] + m[III]) * 0.5f, m[I] - m[ZEPHYRUM], m[III]
            - m[II]);
    }
    harena_scaena_capsas_ponere(&a->scaena, p);
}


/* ==================================================
 * Gigas
 * ================================================== */

/* saxum prope solum corpus fit. FALSUM: locus deest, frangatur */
interior b32
_saxum_tradere (
        HarenaVoragoAula* a,
     constans GigasSaxum* saxum)
{
    HarenaVoragoScaena* s = &a->scaena;
             HarenaRes* r;
                   i32  k;
                   f32  velocitas = saxum->volatus > 0.0f
                       ? SAXI_PARS / saxum->volatus : 0.0f;

    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        si (   s->res[k].genus == HARENA_RES_SAXUM && s->devorata[k]
            && !corpora_vivit(s->mundus, s->corpora[k]))
        {
            frange;
        }
    }
    si (k == HARENA_VORAGO_RES)
    {
        redde FALSUM;
    }
    r = &s->res[k];
    memset(r, ZEPHYRUM, magnitudo(*r));
    memset(&s->cibi[k], ZEPHYRUM, magnitudo(s->cibi[k]));
    r->genus = HARENA_RES_SAXUM;
    (vacuum)gigas_saxi_locus(saxum, &r->x, &r->y, &r->z);
    r->versio        = stereometria_quaternio_identitas();
    s->creaturae[k]  = PUGNA_NEMO;
    si (!harena_scaena_rem_ponere(s, k))
    {
        redde FALSUM;
    }
    s->devorata[k]      = FALSUM;
    s->cibi[k].volumen  = _cibus(HARENA_RES_SAXUM) * PI;
    s->numerus          = k == s->numerus ? k + I : s->numerus;
    s->reliquae++;
    corpora_velocitatem_ponere(s->mundus, s->corpora[k],
        stereometria_vector((saxum->ad_x - saxum->ab_x) * velocitas,
        -SAXI_CASUS, (saxum->ad_z - saxum->ab_z) * velocitas),
        stereometria_vector(1.5f, 0.0f, 1.0f));
    redde VERUM;
}

interior vacuum
_gigantem_deicere (
    HarenaVoragoAula* a,
               Pugna* p,
                 i32  index)
{
            Gigas* g = &a->gigantes.singuli[index];
    PugnaCreatura* c = &p->creaturae[g->index];
      FaucesCibus  cibus;
              i32  k;

    a->cadentes[index] = fauces_personam_tradere(a->scaena.mundus,
        stereometria_vector(c->x, 0.0f, c->z),
        stereometria_vector((a->scaena.fauces.x - c->x) * 0.8f, 0.0f,
        (a->scaena.fauces.z - c->z) * 0.8f),
        a->genus == HARENA_CAMERA_OFFICINAE ? TRUCIS_CORPUS
        : GIGANTIS_CORPUS,
        a->mores.altitudo, &cibus);
    a->cadunt[index]  = VERUM;
    a->gigas_cadit    = VERUM;
    g->actus          = GIGAS_TITUBAT;
    g->tempus         = 0.0f;
    /* solum tremit, pulvis surgit */
    g->eventuum                 = I;
    g->eventus[ZEPHYRUM].genus  = GIGAS_EVENTUS_CADIT;
    g->eventus[ZEPHYRUM].x      = c->x;
    g->eventus[ZEPHYRUM].y      = 0.0f;
    g->eventus[ZEPHYRUM].z      = c->z;
    g->eventus[ZEPHYRUM].vis    = 1.0f;
    per (k = ZEPHYRUM; k < GIGAS_SAXA; k++)
    {
        g->saxa[k].adest = FALSUM;
    }
    per (k = ZEPHYRUM; k < GIGAS_UNDAE; k++)
    {
        g->undae[k].adest = FALSUM;
    }
}

/* corpus cadentem ducit; in fundo tollitur. Locus eius manet infra
 * omnem visum: pictura fratris stantis utrumque pingit */
interior vacuum
_cadentem_ducere (
    HarenaVoragoAula* a,
               Pugna* p,
                 i32  index)
{
            Gigas* g = &a->gigantes.singuli[index];
    PugnaCreatura* c = &p->creaturae[g->index];

    g->eventuum  = ZEPHYRUM;
    g->tempus    += PUGNA_DT;
    si (corpora_vivit(a->scaena.mundus, a->cadentes[index]))
    {
        CorporaSitus situs = corpora_situs(a->scaena.mundus,
            a->cadentes[index]);

        c->adest  = VERUM;
        c->x      = situs.positio.x;
        c->y      = situs.positio.y;
        c->z      = situs.positio.z;
        si (c->y > ORAE_ALTITUDO)
        {
            constans Fauces* f = &a->scaena.fauces;
                        f32  x = f->x - c->x;
                        f32  z = f->z - c->z;
                        f32  l = (f32)sqrt((f64)(x * x + z * z));

            si (l > f->radius)
            {
                /* foramen abiit: in pedes redit */
                (vacuum)corpora_tollere(a->scaena.mundus,
                    a->cadentes[index]);
                a->cadunt[index]  = FALSUM;
                c->y              = 0.0f;
                redde;
            }
            si (l > 0.5f)
            {
                StereometriaVector velocitas = corpora_velocitas(
                    a->scaena.mundus, a->cadentes[index]);

                velocitas.x = f->vx + x / l * ORAE_TRACTUS;
                velocitas.z = f->vz + z / l * ORAE_TRACTUS;
                corpora_velocitatem_ponere(a->scaena.mundus,
                    a->cadentes[index], velocitas,
                    stereometria_vector(0.0f, 0.0f, 0.0f));
            }
        }
        si (c->y > GIGANTIS_FUNDUS)
        {
            redde;
        }
        (vacuum)corpora_tollere(a->scaena.mundus, a->cadentes[index]);
    }
    c->adest  = FALSUM;
    c->y      = GIGANTIS_FUNDUS * 8.0f;
    g->adest  = FALSUM;
}

interior vacuum
_gigantes_curare (
       HarenaVoragoAula* a,
                  Pugna* p,
    constans PugnaMores* pugnae)
{
        Fauces* f         = &a->scaena.fauces;
  PugnaAthleta  servatus  = p->athletae[ZEPHYRUM];
           b32  adsunt[GIGANTES_MAXIMI];
           i32  reliqui  = ZEPHYRUM;
           i32  j;
           i32  k;

    si (a->gigas_devoratus)
    {
        redde;
    }
    per (j = ZEPHYRUM; j < a->gigantes.numerus; j++)
    {
                Gigas* g = &a->gigantes.singuli[j];
        PugnaCreatura* c = &p->creaturae[g->index];

        si (g->adest && a->cadunt[j])
        {
            _cadentem_ducere(a, p, j);
        }
        /* saliens foramen transvolat, nisi in id descendit */
        alioquin si (   g->adest && !(g->altum > 0.0f)
                     && fauces_solum_deest(f, stereometria_vector(c->x,
                     0.0f,
                     c->z), a->fauces_gigantis))
        {
            _gigantem_deicere(a, p, j);
        }
        /* cadentem pugna non regit */
        adsunt[j]  = g->adest;
        reliqui    += g->adest ? I : ZEPHYRUM;
        g->adest   = g->adest && !a->cadunt[j];
        per (k = ZEPHYRUM; g->adest && k < GIGAS_SAXA; k++)
        {
            GigasSaxum* saxum = &g->saxa[k];

            si (   saxum->adest && saxum->tempus + 2.0f * PUGNA_DT
                >= saxum->volatus && _saxum_tradere(a, saxum))
            {
                saxum->adest = FALSUM;
            }
        }
        g->petitus = ZEPHYRUM;
    }
    /* foramen pro athleta petunt; in aula demum expergiscuntur */
    gigantes_visum_ponere(&a->gigantes,
        f->x > HARENA_AULAE_FINES[I][ZEPHYRUM] - 2.0f
        ? GIGANTIS_VISUS : 0.01f, 0.0f);
    p->athletae[ZEPHYRUM].x      = f->x;
    p->athletae[ZEPHYRUM].y      = 0.0f;
    p->athletae[ZEPHYRUM].solum  = 0.0f;
    p->athletae[ZEPHYRUM].z      = f->z;
    p->athletae[ZEPHYRUM].vx     = f->vx;
    p->athletae[ZEPHYRUM].vz     = f->vz;
    p->athletae[ZEPHYRUM].tutum  = 1.0f;
    {
        /* eventus casus huius gradus servantur */
        Gigas cadentes[GIGANTES_MAXIMI];

        memcpy(cadentes, a->gigantes.singuli, magnitudo(cadentes));
        gigantes_curare(&a->gigantes, p, pugnae, &a->mores, PUGNA_DT);
        per (j = ZEPHYRUM; j < a->gigantes.numerus; j++)
        {
            si (a->cadunt[j])
            {
                a->gigantes.singuli[j]        = cadentes[j];
                a->gigantes.singuli[j].adest  = adsunt[j];
            }
        }
    }
    p->athletae[ZEPHYRUM] = servatus;
    si (!reliqui)
    {
        a->gigas_devoratus  = VERUM;
        f->volumen          = _volumen(f, HARENA_AULAE_ULTIMUS);
    }
}


/* ==================================================
 * Gradus
 * ================================================== */

vacuum
harena_aula_gradi (
       HarenaVoragoAula* a,
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* gigantis,
                    f32  x,
                    f32  z,
       HarenaDevoratio* d)
{
    Fauces* f = &a->scaena.fauces;
       f32  summum;

    si (gigantis)
    {
        _mores_ponere(a, gigantis);
    }
    fauces_ducere(f, x, z, PUGNA_DT);
    _retinere(f);
    harena_scaena_agere(&a->scaena, d);
    summum = _volumen(f, a->gigas_devoratus ? HARENA_AULAE_ULTIMUS
        : HARENA_AULAE_LIMES);
    f->volumen = f->volumen > summum ? summum : f->volumen;
    harena_scaena_creaturas_curare(&a->scaena, p, HARENA_AULAE_FINES,
        HARENA_AULAE_CELLAE);
    _gigantes_curare(a, p, pugnae);
}

b32
harena_aula_peracta (
    constans HarenaVoragoAula* a)
{
    redde a->scaena.devorata[a->rudera];
}


/* ==================================================
 * Lusor machinalis
 * ================================================== */

/* -I sinistra, 0 media, I dextra */
interior s32
_cella (
    f32 x)
{
    redde x > 9.5f ? (s32)I : x < -9.5f ? -(s32)I : (s32)ZEPHYRUM;
}

PugnaVoluntas
harena_aula_automaton (
    constans HarenaVoragoAula* a,
               constans Pugna* p,
                          i32  ieiunium)
{
       constans Fauces* f = &a->scaena.fauces;
    StereometriaVector  meta;
                   s32  hic;
                   s32  ibi;

    meta = stereometria_vector(GIGANTIS_X - ILLECEBRA, 0.0f, 1.5f);
    si (a->gigas_devoratus)
    {
        si (f->radius > harena_res_latitudo(HARENA_RES_RUDERA))
        {
            (vacuum)harena_scaena_petenda(&a->scaena, p, a->rudera,
                &meta);
        }
    }
    alioquin si (   a->gigas_cadit
                 || f->radius > a->fauces_gigantis)
    {
        i32 k;

        /* qui primus stat; si omnes cadunt, manet */
        meta = stereometria_vector(f->x, 0.0f, f->z);
        per (k = ZEPHYRUM; k < a->gigantes.numerus; k++)
        {
            constans Gigas* g = &a->gigantes.singuli[k];

            si (g->adest && !a->cadunt[k])
            {
                meta.x = p->creaturae[g->index].x;
                meta.z = p->creaturae[g->index].z;
                frange;
            }
        }
    }
    alioquin
    {
        (vacuum)harena_scaena_proximam_quaerere(&a->scaena, p,
            ieiunium / CDXX % IV, FALSUM, &meta);
    }
    hic = _cella(f->x);
    ibi = _cella(meta.x);
    si (hic != ibi)
    {
        /* per portam proximam */
        b32 dextrorsum = ibi > hic;
        f32 porta = hic == ZEPHYRUM ? (dextrorsum ? 9.5f : -9.5f)
            : hic > ZEPHYRUM ? 9.5f : -9.5f;

        redde harena_scaena_petere(&a->scaena, porta + (dextrorsum
            ? 2.5f : -2.5f), 0.0f, ZEPHYRUM);
    }
    redde harena_scaena_petere(&a->scaena, meta.x, meta.z, ieiunium);
}
