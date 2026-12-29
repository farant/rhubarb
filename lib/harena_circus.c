/* harena_circus.c - vide harena_circus.h */

#include "harena_circus.h"
#include "harena_carrus.h"
#include "harena_saltus.h"
#include "mathematica.h"
#include <string.h>

#define PRIMUM            II          /* ut harena_saltus_solum_est */
#define QUIES_REDITUS     XL
#define CASUS_ALTITUDO    4.0f        /* infra viam: cecidit */
#define REDITUS_LIBERUM   7.0f        /* via sine hiatu ante reducem */
#define GLANDIS_RADIUS    1.7f
#define GLANDIS_REDITUS   1200u       /* gradus */
#define LIMACIS_RADIUS    0.9f
#define LIMACIS_REDITUS   420u
#define CONTORSIO         1.0f
#define GLANDES_AMISSAE   III
#define ORDO_INTERVALLUM  2.6f        /* ad lineam initii */
#define SEQUELA           55.0f       /* distantia quae plene valet */
#define INITII_MINIMUM    VI          /* gradus pedalis: impulsus */
#define INITII_MAXIMUM    XXXVI
#define PUGNAE_GRADUS     (1.0f / 60.0f)

/* mores aemulorum: quisque in alio bonus est */
nomen structura {
    f32 celeritas;
    f32 acceleratio;
    f32 gyrus;
    f32 moles;
    f32 peritia;
    f32 latus;
} Ingenium;

hic_manens constans Ingenium INGENIA[HARENA_CIRCI_CURRUS] = {
    { 0.95f, 1.0f, 1.0f, 1.0f, 0.8f, 0.0f },
    { 0.95f, 1.0f, 1.0f, 1.0f, 0.8f, 0.2f },
    { 0.985f, 0.85f, 0.95f, 1.6f, 0.9f, -0.3f },
    { 0.955f, 1.1f, 1.05f, 0.9f, 1.0f, 0.4f },
    { 0.93f, 1.2f, 1.1f, 0.7f, 0.6f, -0.7f },
    { 0.905f, 1.05f, 1.0f, 1.2f, 0.3f, 0.7f }
};

/* glandes loci primi, secundi .. */
hic_manens constans i32 PRAEMIA[HARENA_CIRCI_CURRUS] = {
    XV, X, VI, IV, III, II
};

interior f32
_abs (
    f32 x)
{
    redde x < 0.0f ? -x : x;
}

interior f32
_inter (
    f32 x,
    f32 minimum,
    f32 maximum)
{
    redde x < minimum ? minimum : x > maximum ? maximum : x;
}

b32
harena_circus_solum_est (
    s32 per_sola,
    s32 per_carros,
    s32 per_circos,
    s32 profunditas)
{
    s32 k;
    s32 index = ZEPHYRUM;

    si (   per_circos <= ZEPHYRUM
        || !harena_saltus_solum_est(per_sola, profunditas)
        || harena_carrus_solum_est(per_sola, per_carros, profunditas))
    {
        redde FALSUM;
    }
    per (k = PRIMUM; k <= profunditas; k += per_sola)
    {
        index += harena_carrus_solum_est(per_sola, per_carros, k)
            ? ZEPHYRUM : I;
    }
    redde per_circos == I || index % per_circos == ZEPHYRUM;
}

i32
harena_circi_praemium (
    i32 ordo)
{
    redde ordo < HARENA_CIRCI_CURRUS ? PRAEMIA[ordo] : I;
}


/* ==================================================
 * Nexus cum pugna: pictura et soni ex ea legunt
 * ================================================== */

interior vacuum
_nuntiare (
                  Pugna* p,
      PugnaEventusGenus  genus,
                    i32  index,
     StereometriaVector  locus,
                    f32  vis)
{
    PugnaEventus* e;

    si (p->eventuum >= PUGNA_EVENTUS)
    {
        redde;
    }
    e = &p->eventus[p->eventuum++];
    memset(e, ZEPHYRUM, magnitudo(*e));
    e->genus  = genus;
    e->index  = index;
    e->x      = locus.x;
    e->y      = locus.y;
    e->z      = locus.z;
    e->vis    = vis;
}

interior vacuum
_athletam_scribere (
    constans HarenaCircus* c,
                    Pugna* p,
                      i32  k)
{
    constans Vehiculum* v = &c->currus[k].corpus;
          PugnaAthleta* a = &p->athletae[k];
                   f64  s;
                   f64  cosinus;

    mathematica_sinus_cosinus((f64)v->gyrus, &s, &cosinus);
    a->x        = v->locus.x;
    a->y        = v->locus.y;
    a->z        = v->locus.z;
    a->vx       = 0.0f;
    a->vy       = 0.0f;
    a->vz       = 0.0f;
    a->in_solo  = VERUM;
    a->solum    = v->locus.y;
    a->ante_x   = (f32)s;
    a->ante_z   = (f32)cosinus;
}

/* limaces ut creaturae pugnae, ut pictura communis eas pingat */
interior vacuum
_limaces_scribere (
    constans HarenaCircus* c,
                    Pugna* p)
{
          PugnaCreatura* q;
     StereometriaVector  locus;
     StereometriaVector  ante;
                    f32  latus;
                    i32  k;

    per (k = ZEPHYRUM; k < c->campus.limacum; k++)
    {
        q = &p->creaturae[k];
        harena_circus_limacem_locare(&c->campus, k, (f32)c->passus
            * PUGNAE_GRADUS, &locus, &ante, &latus);
        si (c->strati[k] > ZEPHYRUM)
        {
            /* ubi strata est manet, dum moritur */
            q->tempus  += PUGNAE_GRADUS;
            q->adest   = q->adest && q->tempus < 0.8f;
            perge;
        }
        si (!q->adest || q->motus != PUGNA_AMBULAT)
        {
            memset(q, ZEPHYRUM, magnitudo(*q));
            q->adest  = VERUM;
            q->id     = p->id_proximum++;
            q->genus  = PUGNA_LIMAX;
            q->scala  = 1.5f;
            q->motus  = PUGNA_AMBULAT;
            q->vita   = I;
        }
        q->tempus  += PUGNAE_GRADUS;
        q->x       = locus.x;
        q->y       = locus.y;
        q->z       = locus.z;
        q->solum   = locus.y;
        q->ante_x  = ante.x;
        q->ante_z  = ante.z;
    }
}


/* ==================================================
 * Initium
 * ================================================== */

interior vacuum
_in_via_ponere (
           HarenaCircus* c,
     HarenaCircusCurrus* q,
                    f32  s,
                    f32  latus,
                    f32  supra)
{
        CurriculiLocus locus;
    StereometriaVector p;
                   i32 glandes = q->corpus.glandes;

    curriculum_ad(&c->campus.via, s, latus, &locus, &p);
    vehiculum_ponere(&q->corpus, p.x, p.y + supra, p.z,
        (f32)mathematica_arcus_tangens((f64)locus.ante_x,
        (f64)locus.ante_z));
    q->corpus.glandes    = glandes;
    q->corpus.vestigium  = locus.index;
    q->corpus.pronum     = locus.clivus;
    q->corpus.volutatio  = locus.transversum;
    q->s                 = curriculi_circulus(&c->campus.via, s);
}

interior vacuum
_ingenium_dare (
              HarenaCircus* c,
                       i32  k,
    constans VehiculiMores* communes)
{
    constans Ingenium* n = &INGENIA[k];
        VehiculiMores* m = &c->currus[k].mores;

    *m                        = *communes;
    m->celeritas              *= n->celeritas;
    m->acceleratio            *= n->acceleratio;
    m->gyrus                  *= n->gyrus;
    m->gyrus_celer            *= n->gyrus;
    m->moles                  *= n->moles;
    c->currus[k].dux.peritia  = n->peritia;
    c->currus[k].dux.latus    = n->latus;
}

b32
harena_circus_incipere (
             HarenaCircus* c,
                    Pugna* p,
      constans PugnaMores* mores,
   constans VehiculiMores* vehiculi,
                      i64  semen,
                      s32  profunditas,
                  Piscina* piscina)
{
       Curriculum  via;
     PugnaAthleta* a;
              i32  k;
              i32  sedes;
              f32  retro;

    via  = c->campus.via;             /* memoriam suam servat */
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->campus.via = via;
    si (!harena_circus_campum_generare(&c->campus, semen, profunditas,
            piscina))
    {
        redde FALSUM;
    }
    c->profunditas  = profunditas;
    c->lusores      = p->athletarum;
    memset(p->creaturae, ZEPHYRUM, magnitudo(p->creaturae));
    memset(p->dona, ZEPHYRUM, magnitudo(p->dona));
    p->eventuum  = ZEPHYRUM;
    p->exitus    = PUGNA_PUGNATUR;
    per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
    {
        /* lusor postremus incipit: transire iucundius est */
        sedes = HARENA_CIRCI_CURRUS - I - k;
        retro = 3.0f + (f32)sedes * ORDO_INTERVALLUM;
        _ingenium_dare(c, k, vehiculi);
        _in_via_ponere(c, &c->currus[k], -retro,
            (sedes & I) != ZEPHYRUM ? 2.6f : -2.6f, 0.0f);
        c->currus[k].progressus      = -retro;
        c->currus[k].gyrus           = I;
        c->currus[k].ordo            = sedes;
        c->currus[k].corpus.glandes  = k < p->athletarum ? ZEPHYRUM : V;
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        a          = &p->athletae[k];
        a->vita    = a->vita < I ? I : a->vita;
        a->vita    = a->vita > mores->vita ? mores->vita : a->vita;
        a->meta    = PUGNA_NEMO;
        a->tutum   = 0.0f;
        a->gelu    = 0.0f;
        a->series  = ZEPHYRUM;
        a->actus   = PUGNA_LIBER;
        a->tempus  = 0.0f;
        _athletam_scribere(c, p, k);
    }
    _limaces_scribere(c, p);
    redde VERUM;
}


/* ==================================================
 * Voluntates
 * ================================================== */

interior VehiculiVoluntas
_lusoris_voluntas (
    constans PugnaVoluntas* v)
{
    VehiculiVoluntas w;
                 f32 x = _inter(v->x, -1.0f, 1.0f);

    memset(&w, ZEPHYRUM, magnitudo(w));
    /* baculus prope medium lenior */
    w.directio  = x * (0.55f + 0.45f * _abs(x));
    w.pedale    = v->saltus || v->z < -0.4f ? 1.0f : 0.0f;
    w.frenum    = v->ictus || (!v->saltus && v->z > 0.5f) ? 1.0f : 0.0f;
    w.lapsus    = v->fuga;
    redde w;
}

/* quid proxime ante vehiculum vitandum sit: currus tardior aut limax */
interior b32
_vitandum (
    constans HarenaCircus* c,
                      i32  k,
                      f32* latus)
{
    constans HarenaCircusCurrus* q   = &c->currus[k];
             StereometriaVector  locus;
             StereometriaVector  ante;
                 CurriculiLocus  a;
                 CurriculiLocus  b;
                            f32  proximum = 1.0e9f;
                            f32  d;
                            f32  l;
                            s32  vestigium = q->corpus.vestigium;
                            i32  j;

    curriculum_quaerere(&c->campus.via, q->corpus.locus.x,
        q->corpus.locus.y, q->corpus.locus.z, &vestigium, &a);
    per (j = ZEPHYRUM; j < HARENA_CIRCI_CURRUS; j++)
    {
        d = c->currus[j].progressus - q->progressus;
        si (   j == k || d < 0.5f || d > 9.0f
            || vehiculi_celeritas(&c->currus[j].corpus)
               > vehiculi_celeritas(&q->corpus) - 0.5f)
        {
            perge;
        }
        vestigium = c->currus[j].corpus.vestigium;
        curriculum_quaerere(&c->campus.via, c->currus[j].corpus.locus.x,
            c->currus[j].corpus.locus.y, c->currus[j].corpus.locus.z,
            &vestigium, &b);
        si (_abs(b.latus - a.latus) < 2.2f && d < proximum)
        {
            proximum  = d;
            *latus    = b.latus;
        }
    }
    si (q->dux.peritia > 0.5f && q->corpus.impulsus <= 0.0f)
    {
        per (j = ZEPHYRUM; j < c->campus.limacum; j++)
        {
            d = curriculi_circulus(&c->campus.via,
                c->campus.limaces[j].s
                - q->s);
            si (d > 16.0f || c->strati[j] > ZEPHYRUM)
            {
                perge;
            }
            /* ubi limax erit cum advenerit */
            harena_circus_limacem_locare(&c->campus, j, ((f32)c->passus)
                * PUGNAE_GRADUS + d / 24.0f, &locus, &ante, &l);
            si (_abs(l - a.latus) < 2.8f && d < proximum)
            {
                proximum  = d;
                *latus    = l;
            }
        }
    }
    redde proximum < 1.0e8f;
}

/* aemuli nec evanescunt nec manent post tergum: qui longe ante
 * lusorem est paulo tardior, qui longe post paulo celerior */
interior f32
_sequela (
    constans HarenaCircus* c,
           constans Pugna* p,
                      i32  k)
{
    f32 primus = c->currus[ZEPHYRUM].progressus;
    f32 d;

    si (p->athletarum > I && c->currus[I].progressus > primus)
    {
        primus = c->currus[I].progressus;
    }
    d = _inter((primus - c->currus[k].progressus) / SEQUELA, -1.0f,
        1.0f);
    redde 1.0f + d * (d > 0.0f ? 0.06f : 0.09f);
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_reducere (
    HarenaCircus* c,
             i32  k)
{
           HarenaCircusCurrus* q    = &c->currus[k];
          constans Curriculum* via  = &c->campus.via;
                          f32  s    = q->s;
                          i32  conatus;
                          i32  j;
                          i32  e;
                          b32  libera = FALSUM;

    si (--q->quies > ZEPHYRUM)
    {
        redde;
    }
    /* post hiatum, ne lente iterum cadat */
    per (conatus = ZEPHYRUM; conatus < XXXII && !libera; conatus++)
    {
        libera  = VERUM;
        e       = (i32)(curriculi_circulus(via, s) / via->gradus);
        per (j = ZEPHYRUM; j < (i32)REDITUS_LIBERUM; j++)
        {
            libera = libera && !via->exempla[(e + j) % via->numerus]
                .hiatus && !via->exempla[(e + j) % via->numerus].labrum;
        }
        s += libera ? 0.0f : 1.0f;
    }
    q->progressus += curriculi_circulus(via, s - q->s);
    _in_via_ponere(c, q, s, 0.0f, 1.2f);
    q->corpus.immune  = 2.0f;
    q->dux.labitur    = FALSUM;
    q->dux.haeret     = 0.0f;
    q->res            |= HARENA_CIRCUS_REDIIT;
}

interior vacuum
_glandes_capere (
    HarenaCircus* c,
             i32  k,
             b32  lusor)
{
    constans StereometriaVector* locus = &c->currus[k].corpus.locus;
                            f32  x;
                            f32  y;
                            f32  z;
                            i32  j;

    per (j = ZEPHYRUM; j < c->campus.glandium; j++)
    {
        si (c->captae[j] > ZEPHYRUM)
        {
            perge;
        }
        x = c->campus.glandes[j].x - locus->x;
        y = c->campus.glandes[j].y - locus->y - 0.8f;
        z = c->campus.glandes[j].z - locus->z;
        si (   x * x + z * z < GLANDIS_RADIUS * GLANDIS_RADIUS
            && _abs(y) < 1.6f)
        {
            c->captae[j]      = GLANDIS_REDITUS;
            c->currus[k].res  |= HARENA_CIRCUS_GLANS;
            c->currus[k].corpus.glandes +=
                c->currus[k].corpus.glandes < VEHICULI_GLANDES ? I
                : ZEPHYRUM;
            si (lusor)
            {
                c->capti++;
            }
        }
    }
}

interior vacuum
_glandes_perdere (
    Vehiculum* v)
{
    v->glandes -= v->glandes < GLANDES_AMISSAE ? v->glandes
        : GLANDES_AMISSAE;
}

interior vacuum
_limaces_tangere (
    HarenaCircus* c,
           Pugna* p,
             i32  k)
{
    HarenaCircusCurrus* q = &c->currus[k];
         PugnaCreatura* l;
                   f32  x;
                   f32  z;
                   f32  d = LIMACIS_RADIUS + 0.75f;
                   i32  j;

    per (j = ZEPHYRUM; j < c->campus.limacum; j++)
    {
        l = &p->creaturae[j];
        x = l->x - q->corpus.locus.x;
        z = l->z - q->corpus.locus.z;
        si (   c->strati[j] > ZEPHYRUM || x * x + z * z > d * d
            || _abs(l->y - q->corpus.locus.y) > 1.1f)
        {
            perge;
        }
        si (q->corpus.impulsus <= 0.0f)
        {
            si (!vehiculum_contorquere(&q->corpus, CONTORSIO))
            {
                perge;
            }
            _glandes_perdere(&q->corpus);
            q->res |= HARENA_CIRCUS_TORTUS;
            si (k < p->athletarum)
            {
                _nuntiare(p, PUGNA_EVENTUS_LAEDITUR, k,
                    q->corpus.locus, 0.0f);
            }
        }
        alioquin
        {
            q->res |= HARENA_CIRCUS_LIMACEM;
        }
        c->strati[j]  = LIMACIS_REDITUS;
        l->motus      = PUGNA_MORITUR;
        l->tempus     = 0.0f;
        _nuntiare(p, PUGNA_EVENTUS_MORITUR, j,
            stereometria_vector(l->x, l->y, l->z), 0.0f);
    }
}

interior vacuum
_progredi (
    HarenaCircus* c,
             i32  k)
{
     HarenaCircusCurrus* q    = &c->currus[k];
    constans Curriculum* via  = &c->campus.via;
         CurriculiLocus  l;
                    f32  ds;
                    i32  gyrus;

    curriculum_quaerere(via, q->corpus.locus.x, q->corpus.locus.y,
        q->corpus.locus.z, &q->corpus.vestigium, &l);
    ds  = l.s - q->s;
    ds += ds < -via->longitudo * 0.5f ? via->longitudo
        : ds > via->longitudo * 0.5f ? -via->longitudo : 0.0f;
    q->s           = l.s;
    q->progressus  += ds;
    gyrus = q->progressus > 0.0f ? (i32)(q->progressus
        / via->longitudo) + I : I;
    si (gyrus > q->gyrus && q->meta == ZEPHYRUM)
    {
        q->gyrus  = gyrus;
        q->res    |= HARENA_CIRCUS_GYRUS;
        si (gyrus > HARENA_CIRCI_GYRI)
        {
            q->gyrus  = HARENA_CIRCI_GYRI;
            q->meta   = c->passus;
            q->ordo   = c->pervenerunt++;
            q->res    |= HARENA_CIRCUS_META;
        }
    }
    si (q->corpus.locus.y < l.altitudo - CASUS_ALTITUDO)
    {
        q->quies  = QUIES_REDITUS;
        q->res    |= HARENA_CIRCUS_CECIDIT;
        _glandes_perdere(&q->corpus);
    }
}

/* qui pervenerunt locum suum servant */
interior vacuum
_ordinare (
    HarenaCircus* c)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
    {
        HarenaCircusCurrus* q = &c->currus[k];

        si (q->meta > ZEPHYRUM)
        {
            perge;
        }
        q->ordo = c->pervenerunt;
        per (j = ZEPHYRUM; j < HARENA_CIRCI_CURRUS; j++)
        {
            si (   j != k && c->currus[j].meta == ZEPHYRUM
                && (c->currus[j].progressus > q->progressus
                || (c->currus[j].progressus == q->progressus && j < k)))
            {
                q->ordo++;
            }
        }
    }
}

/* pedale paulo ante signum pressum: impulsus */
interior vacuum
_initium_curare (
                 HarenaCircus* c,
                        Pugna* p,
       constans PugnaVoluntas* voluntates)
{
    VehiculiVoluntas w;
                 i32 k;

    per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
    {
        HarenaCircusCurrus* q = &c->currus[k];

        si (k >= p->athletarum)
        {
            q->pedale_tentum = k % II == ZEPHYRUM ? XX : ZEPHYRUM;
        }
        alioquin
        {
            w = _lusoris_voluntas(&voluntates[k]);
            q->pedale_tentum = w.pedale > 0.0f ? q->pedale_tentum + I
                : ZEPHYRUM;
        }
        si (   c->passus        == HARENA_CIRCI_PRAELUDIUM
            && q->pedale_tentum >= INITII_MINIMUM
            && q->pedale_tentum <= INITII_MAXIMUM)
        {
            vehiculum_impellere(&q->corpus, 0.8f);
            q->eventus |= VEHICULUM_PRAEMIUM;
        }
    }
}

interior vacuum
_sonos_nuntiare (
    constans HarenaCircus* c,
                    Pugna* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        constans HarenaCircusCurrus* q = &c->currus[k];

        si ((q->eventus & VEHICULUM_SALUIT) != ZEPHYRUM)
        {
            _nuntiare(p, PUGNA_EVENTUS_SALIT, k, q->corpus.locus, 0.0f);
        }
        si ((q->eventus & VEHICULUM_TETIGIT) != ZEPHYRUM)
        {
            _nuntiare(p, PUGNA_EVENTUS_DESCENDIT, k, q->corpus.locus,
                0.0f);
        }
        si ((q->eventus & (VEHICULUM_PRAEMIUM | VEHICULUM_LAMINA
            | VEHICULUM_GESTUS_BONUS)) != ZEPHYRUM)
        {
            _nuntiare(p, PUGNA_EVENTUS_FUGIT, k, q->corpus.locus, 0.0f);
        }
        si ((q->res & HARENA_CIRCUS_META) != ZEPHYRUM)
        {
            _nuntiare(p, PUGNA_EVENTUS_VICTORIA, k, q->corpus.locus,
                0.0f);
        }
    }
}

interior vacuum
_currum_agere (
                 HarenaCircus* c,
                        Pugna* p,
      constans VehiculiMores* vehiculi,
      constans PugnaVoluntas* voluntates,
                          i32  k)
{
    HarenaCircusCurrus* q      = &c->currus[k];
      VehiculiVoluntas  w;
         VehiculiMores  mores   = *vehiculi;
        VehiculiCampus  campus  = curriculum_campus(&c->campus.via);
                   f32  latus   = 0.0f;
                   b32  lusor   = k < p->athletarum;
                   b32  vitat;

    si (q->quies > ZEPHYRUM)
    {
        _reducere(c, k);
        redde;
    }
    si (!lusor)
    {
        mores            = q->mores;
        mores.celeritas  *= _sequela(c, p, k);
    }
    si (c->passus < HARENA_CIRCI_PRAELUDIUM)
    {
        memset(&w, ZEPHYRUM, magnitudo(w));
    }
    alioquin si (lusor && q->meta == ZEPHYRUM)
    {
        w = _lusoris_voluntas(&voluntates[k]);
    }
    alioquin
    {
        vitat  = _vitandum(c, k, &latus);
        w      = curriculum_ducere(&c->campus.via, &q->corpus, &mores,
            &q->dux, vitat, latus, PUGNAE_GRADUS);
        si (q->meta > ZEPHYRUM)
        {
            w.pedale *= 0.6f;
        }
    }
    q->eventus |= vehiculum_gradi(&q->corpus, &mores, &campus, &w,
        PUGNAE_GRADUS);
    _progredi(c, k);
    si (q->quies == ZEPHYRUM && q->meta == ZEPHYRUM)
    {
        _glandes_capere(c, k, lusor);
        _limaces_tangere(c, p, k);
    }
}

vacuum
harena_circus_gradi (
               HarenaCircus* c,
                      Pugna* p,
    constans VehiculiMores* vehiculi,
    constans PugnaVoluntas* voluntates)
{
    b32 omnes = VERUM;
    f32 vis;
    i32 k;
    i32 j;

    p->eventuum = ZEPHYRUM;
    p->passus++;
    c->passus++;
    c->lusores  = p->athletarum;
    c->capti    = ZEPHYRUM;
    c->finis    += c->finis > ZEPHYRUM ? I : ZEPHYRUM;
    per (k = ZEPHYRUM; k < c->campus.glandium; k++)
    {
        c->captae[k] -= c->captae[k] > ZEPHYRUM ? I : ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < c->campus.limacum; k++)
    {
        c->strati[k] -= c->strati[k] > ZEPHYRUM ? I : ZEPHYRUM;
    }
    _limaces_scribere(c, p);
    per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
    {
        c->currus[k].eventus  = ZEPHYRUM;
        c->currus[k].res      = ZEPHYRUM;
    }
    si (c->passus <= HARENA_CIRCI_PRAELUDIUM)
    {
        _initium_curare(c, p, voluntates);
    }
    per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
    {
        _currum_agere(c, p, vehiculi, voluntates, k);
    }
    per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
    {
        per (j = k + I; j < HARENA_CIRCI_CURRUS; j++)
        {
            si (   c->currus[k].quies > ZEPHYRUM
                || c->currus[j].quies > ZEPHYRUM)
            {
                perge;
            }
            vis = vehicula_collidere(&c->currus[k].corpus,
                k < p->athletarum ? vehiculi : &c->currus[k].mores,
                &c->currus[j].corpus,
                j < p->athletarum ? vehiculi : &c->currus[j].mores);
            si (vis > 1.5f)
            {
                c->currus[k].res |= HARENA_CIRCUS_CONCURSUS;
                c->currus[j].res |= HARENA_CIRCUS_CONCURSUS;
            }
        }
    }
    _ordinare(c);
    _sonos_nuntiare(c, p);
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        p->athletae[k].tempus        += PUGNAE_GRADUS;
        p->athletae[k].prior_ictus   = voluntates[k].ictus;
        p->athletae[k].prior_saltus  = voluntates[k].saltus;
        _athletam_scribere(c, p, k);
        si (k < p->athletarum)
        {
            omnes = omnes && c->currus[k].meta > ZEPHYRUM;
            si ((c->currus[k].res & HARENA_CIRCUS_META) != ZEPHYRUM)
            {
                c->capti += harena_circi_praemium(c->currus[k].ordo);
            }
        }
    }
    c->summa += c->capti;
    si (omnes && c->finis == ZEPHYRUM)
    {
        c->finis = I;
    }
}

b32
harena_circus_peractum (
    constans HarenaCircus* c)
{
    redde c->finis > HARENA_CIRCI_FINIS;
}

vacuum
harena_circus_socium_ponere (
           HarenaCircus* c,
                  Pugna* p,
    constans PugnaMores* mores,
                    b32  adest)
{
    (vacuum)c;
    si (!adest)
    {
        p->athletarum = I;
        redde;
    }
    si (p->athletarum > I)
    {
        redde;
    }
    /* currum aemuli primi accipit, ubi est */
    p->athletarum          = II;
    p->athletae[I].meta    = PUGNA_NEMO;
    p->athletae[I].series  = ZEPHYRUM;
    pugna_athletam_erigere(p, mores, I, 0.0f);
    _athletam_scribere(c, p, I);
}

PugnaVoluntas
harena_circus_automaton (
    constans HarenaCircus* c,
                      i32  athleta)
{
    constans HarenaCircusCurrus* q = &c->currus[athleta];
                  PugnaVoluntas  v;
               VehiculiVoluntas  w;
                   CurriculiDux  dux = q->dux;
                  VehiculiMores  mores;
                            f32  latus = 0.0f;
                            b32  vitat;

    memset(&v, ZEPHYRUM, magnitudo(v));
    si (c->passus < HARENA_CIRCI_PRAELUDIUM)
    {
        v.saltus = c->passus + XX > HARENA_CIRCI_PRAELUDIUM;
        redde v;
    }
    si (q->quies > ZEPHYRUM || q->meta > ZEPHYRUM)
    {
        redde v;
    }
    mores        = q->mores;
    /* memoria ducis ex vehiculo legitur: circus constans est */
    dux.labitur  = q->corpus.bulla;
    vitat        = _vitandum(c, athleta, &latus);
    w            = curriculum_ducere(&c->campus.via, &q->corpus, &mores,
        &dux, vitat, latus, PUGNAE_GRADUS);
    /* inversa curvae baculi: x (0.55 + 0.45 |x|) */
    latus        = _abs(w.directio);
    latus        = latus > 0.0f ? ((f32)-0.55f + (f32)
        mathematica_potentia((f64)(0.3025f + 1.8f * latus), 0.5))
        / 0.9f : 0.0f;
    v.x       = w.directio < 0.0f ? -latus : latus;
    v.saltus  = w.pedale > 0.5f;
    v.ictus   = w.frenum > 0.5f;
    v.fuga    = w.lapsus;
    redde v;
}
