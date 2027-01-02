/* harena_turba.c - vide harena_turba.h */

#include "harena_turba.h"
#include <math.h>
#include <string.h>

#define PRIMUM             VIII
#define GIGANTIS           III
#define SERIES             91u
#define MURI_ALTUM         30.0f
#define ASCENDI_POTEST     1.6f
#define PROPE              0.1f
#define MARGO              1.5f      /* a muro */
#define VACUUM_MEDIUM      5.0f      /* sine rupibus: initium */
#define RUPES_DISTANT      7.0f
#define TUTUM_ADVENAE      2.0f
#define TUTUM_REDITUS      3.0f
#define LEVATIO            1.5f
#define LEVATIO_PROPE      1.5f
#define VITA_LEVATI        II
/* anulus ubi nascuntur: extra picturam */
#define ANULUS             13.5f
#define ANULI_CRASSITUDO   3.0f
#define RELICTA            21.0f     /* ultra hanc ab altera parte redit */
#define TENTAMINA          XVI
#define TEMPTATIO_RUPIS    LX
/* quot simul: initio, per incrementum; ne sedes omnes impleantur (robusti
 * partiuntur) */
#define COPIA_PRIMA        28.0f
#define COPIAE_GRADUS      18.0f
#define COPIA_SUMMA        200.0f
#define COPIA_GIGANTIS     24.0f
#define COPIA_DUORUM       1.3f
/* CLEMENTIA: lusor qui cecidit vim novam statim eligit, turbam mitiorem
 * (non multo minorem: lumina ex ea sunt) et gigantem debiliorem invenit;
 * qui numquam cadit nihil mutatum videt */
#define CLEMENTIAE_GRADUS  0.13f     /* pro casu quoque */
#define CLEMENTIA_TURBAE   0.5f      /* pars eius in numero turbae */
#define CLEMENTIAE_SUMMA   V         /* casus qui valent */
#define GIGANTIS_PLAGA     8         /* pars vitae, cum lusor resurgit */
#define EMISSIO_PRIMA      5.0f      /* per secundam */
#define EMISSIONIS_GRADUS  1.8f
#define EMISSIO_DESUNT     0.45f     /* per secundam, pro quaque absente */
#define ROBUSTI_MORA       30.0f
#define ROBUSTI_SCALA      1.9f
#define ROBUSTI_PRETIUM    V
#define SPORARUM_AB        II        /* incrementum */
#define SPORARUM_PARS      0.25f
#define DONI_SORS          0.015f
#define LUMEN_CAPITUR      0.7f
#define LUMEN_TRAHIT       2.4f
#define MAGNETIS_GRADUS    1.7f
#define LUMINIS_CELERITAS  7.0f
#define LUMINIS_ACCELERAT  26.0f
#define OPUS_PRIMUM        VIII
#define OPERIS_GRADUS      VI
#define PEDUM_GRADUS       0.12f
#define CORDIS_VITA        II
#define FRAGORIS_RADIUS    3.0f
#define FRAGORIS_GRADUS    1.1f
#define FRAGORIS_IMPULSUS  9.0f
#define CATENAE_SORS       0.2f
#define CATENAE_RADIUS     1.9f
#define CATENAE_MORA       0.12f
#define TANGENDI_MORA      XXXV      /* gradus: pollex qui feriebat
                                      * chartam non tangit */
#define ELIGENDI_MORA      XVIII     /* gradus: bullae nondum valent */
#define BACULUS            0.5f
#define GIGAS_DISTAT       9.0f
#define CADAVERIS_TEMPUS   5.0f
#define SCALA_DISTAT       5.0f
#define SCALAE_RADIUS      1.3f
#define SCALAE_MORA        1.0f
#define ICTUS_PROPE        2.1f
#define RUPES_VITATUR      2.4f      /* automaton circumit */
#define OMNIA_NECAT        9999


/* ==================================================
 * Campus
 * ================================================== */

interior f32
_quadratum (
    f32 x,
    f32 z)
{
    redde x * x + z * z;
}

interior f32
_cogere (
    f32 valor,
    f32 limes)
{
    redde valor < -limes ? -limes : valor > limes ? limes : valor;
}

interior f32
_inter (
    Sors* sors,
     f32  a,
     f32  b)
{
    redde a + (b - a) * sors_f32(sors);
}

interior vacuum
_capsam_addere (
    HarenaTurba* t,
            f32  x,
            f32  z,
            f32  latus,
            f32  altum)
{
    CollisioCapsa* c = &t->capsae[t->capsarum++];

    c->id                   = t->capsarum;
    c->genus                = COLLISIO_SOLIDA;
    c->minimum[COLLISIO_X]  = x - latus * 0.5f;
    c->minimum[COLLISIO_Y]  = 0.0f;
    c->minimum[COLLISIO_Z]  = z - latus * 0.5f;
    c->maximum[COLLISIO_X]  = x + latus * 0.5f;
    c->maximum[COLLISIO_Y]  = altum;
    c->maximum[COLLISIO_Z]  = z + latus * 0.5f;
}

interior vacuum
_campum_struere (
    HarenaTurba* t,
            i64  semen)
{
    Sors basis;
    Sors sors;
     i32 conatus;
     i32 k;

    sors_seminare(&basis, semen, SERIES);
    sors = sors_derivare(&basis, (i64)(i32)t->profunditas);
    per (conatus = ZEPHYRUM; conatus < TEMPTATIO_RUPIS
        && t->rupium < HARENA_TURBAE_RUPES; conatus++)
    {
        f32 x      = _inter(&sors, -24.0f, 24.0f);
        f32 z      = _inter(&sors, -24.0f, 24.0f);
        b32 licet  = _quadratum(x, z) > VACUUM_MEDIUM * VACUUM_MEDIUM;

        per (k = ZEPHYRUM; licet && k < t->rupium; k++)
        {
            licet = _quadratum(x - t->rupes[k].x, z - t->rupes[k].z)
                > RUPES_DISTANT * RUPES_DISTANT;
        }
        si (licet)
        {
            HarenaTurbaRes* r = &t->rupes[t->rupium++];

            r->x         = x;
            r->z         = z;
            r->varietas  = sors_intra(&sors, IV);
            _capsam_addere(t, x, z, HARENA_RUPIS_TURBAE_LATUS,
                HARENA_RUPIS_TURBAE_ALTUM);
        }
    }
    per (k = ZEPHYRUM; k < HARENA_TURBAE_ORNATUS; k++)
    {
        t->ornatus[k].x         = _inter(&sors, -28.5f, 28.5f);
        t->ornatus[k].z         = _inter(&sors, -28.5f, 28.5f);
        t->ornatus[k].varietas  = sors_proximum(&sors) >> II;
    }
}

/* PugnaTerra.movere. Campus planus est: ubi nulla rupes prope, muri et
 * solum sine collisione agnoscuntur (ducentae creaturae hac eunt) */
interior b32
_terra_movere (
    vacuum* contextus,
       b32  athleta,
       f32* x,
       f32* y,
       f32* z,
       f32  radius,
       f32  altitudo,
       f32  motus_x,
       f32  motus_y,
       f32  motus_z)
{
    constans HarenaTurba* t        = (constans HarenaTurba*)contextus;
                     f32  limes    = HARENA_TURBAE_LATUS - radius;
                     f32  novum_x  = _cogere(*x + motus_x, limes);
                     f32  novum_z  = _cogere(*z + motus_z, limes);
                     f32  spatium = radius + PROPE
                         + HARENA_RUPIS_TURBAE_LATUS * 0.5f;
           CollisioCapsa prope[HARENA_TURBAE_CAPSAE + I];
          CollisioCorpus corpus;
        CollisioEffectus effectus;
                     f32 motus[COLLISIO_AXES];
                     i32 numerus = ZEPHYRUM;
                     i32 k;

    (vacuum)athleta;
    per (k = ZEPHYRUM; k < t->capsarum; k++)
    {
        f32 medium_x  = t->rupes[k].x;
        f32 medium_z  = t->rupes[k].z;
        f32 minus_x   = *x < novum_x ? *x : novum_x;
        f32 maius_x   = *x < novum_x ? novum_x : *x;
        f32 minus_z   = *z < novum_z ? *z : novum_z;
        f32 maius_z   = *z < novum_z ? novum_z : *z;

        si (   maius_x > medium_x - spatium
            && minus_x < medium_x + spatium
            && maius_z > medium_z - spatium
            && minus_z < medium_z + spatium)
        {
            prope[numerus++] = t->capsae[k];
        }
    }
    si (numerus == ZEPHYRUM)
    {
        *x = novum_x;
        *z = novum_z;
        *y += motus_y;
        si (*y <= 0.0f)
        {
            *y = 0.0f;
            redde motus_y <= 0.0f;
        }
        redde FALSUM;
    }
    memset(&prope[numerus], ZEPHYRUM, magnitudo(prope[numerus]));
    prope[numerus].id                   = HARENA_TURBAE_CAPSAE + I;
    prope[numerus].genus                = COLLISIO_SOLIDA;
    prope[numerus].minimum[COLLISIO_X]  = -MURI_ALTUM * 2.0f;
    prope[numerus].minimum[COLLISIO_Y]  = -2.0f;
    prope[numerus].minimum[COLLISIO_Z]  = -MURI_ALTUM * 2.0f;
    prope[numerus].maximum[COLLISIO_X]  = MURI_ALTUM * 2.0f;
    prope[numerus].maximum[COLLISIO_Y]  = 0.0f;
    prope[numerus].maximum[COLLISIO_Z]  = MURI_ALTUM * 2.0f;
    numerus++;
    corpus.minimum[COLLISIO_X]  = *x - radius;
    corpus.minimum[COLLISIO_Y]  = *y;
    corpus.minimum[COLLISIO_Z]  = *z - radius;
    corpus.mensura[COLLISIO_X]  = radius * 2.0f;
    corpus.mensura[COLLISIO_Y]  = altitudo;
    corpus.mensura[COLLISIO_Z]  = radius * 2.0f;
    corpus.compressum           = FALSUM;
    motus[COLLISIO_X]           = novum_x - *x;
    motus[COLLISIO_Y]           = motus_y;
    motus[COLLISIO_Z]           = novum_z - *z;
    collisio_movere(&corpus, prope, numerus, motus, FALSUM, &effectus);
    *x = corpus.minimum[COLLISIO_X] + radius;
    *y = corpus.minimum[COLLISIO_Y];
    *z = corpus.minimum[COLLISIO_Z] + radius;
    redde effectus.retro[COLLISIO_Y] != COLLISIO_NULLA;
}

interior b32
_terra_solum (
    vacuum* contextus,
       f32  x,
       f32  z,
       f32* y)
{
    constans HarenaTurba* t = (constans HarenaTurba*)contextus;
                     i32  k;

    *y = 0.0f;
    per (k = ZEPHYRUM; k < t->capsarum; k++)
    {
        constans CollisioCapsa* c = &t->capsae[k];

        si (   c->maximum[COLLISIO_Y] < ASCENDI_POTEST
            && x >= c->minimum[COLLISIO_X]
            && x <= c->maximum[COLLISIO_X]
            && z >= c->minimum[COLLISIO_Z]
            && z <= c->maximum[COLLISIO_Z])
        {
            *y = c->maximum[COLLISIO_Y];
        }
    }
    redde VERUM;
}

/* status copiari potest: index ad se ipsum quoque gradu ponitur */
interior vacuum
_terram_iungere (
    HarenaTurba* t,
          Pugna* p)
{
    t->terra.contextus  = t;
    t->terra.movere     = _terra_movere;
    t->terra.solum      = _terra_solum;
    p->terra            = &t->terra;
}


/* ==================================================
 * Mores
 * ================================================== */

b32
harena_turba_solum_est (
    s32 per_sola,
    s32 minimum,
    s32 puncta,
    s32 profunditas)
{
    redde per_sola > ZEPHYRUM && puncta >= minimum
        && profunditas >= PRIMUM
        && (profunditas - PRIMUM) % per_sola == ZEPHYRUM
        && profunditas % GIGANTIS != ZEPHYRUM;
}

/* 0 .. HARENA_TURBAE_GRADUS - I */
interior i32
_incrementum (
    constans HarenaTurba* t)
{
    f32 pars  = t->secundae > 0.0f ? t->tempus / t->secundae : 1.0f;
    i32 k     = (i32)(pars * (f32)HARENA_TURBAE_GRADUS);

    redde k < HARENA_TURBAE_GRADUS ? k : HARENA_TURBAE_GRADUS - I;
}

/* 1: numquam cecidit */
interior f32
_clementia (
    constans HarenaTurba* t)
{
    i32 n = t->lapsus < CLEMENTIAE_SUMMA ? t->lapsus : CLEMENTIAE_SUMMA;

    redde 1.0f - CLEMENTIAE_GRADUS * (f32)n;
}

/* singuli debiles, multi simul audent */
interior PugnaMores
_mores_turbae (
    constans HarenaTurba* t,
     constans PugnaMores* mores)
{
    PugnaMores m      = *mores;
           s32 totum  = (s32)_incrementum(t);
           s32 altum  = totum > (s32)t->lapsus ? totum - (s32)t->lapsus
               : ZEPHYRUM;
           s32 vita   = I + (altum >= IV) + (altum >= VIII)
               + t->profunditas / XII;

    m.doni_sors         = m.doni_sors < DONI_SORS ? m.doni_sors
        : DONI_SORS;
    m.spora_timida      = FALSUM;
    m.limax_vita_parva  = vita;
    m.spora_vita        = vita;
    m.limax_partitur    = VERUM;       /* robusti soli satis magni */
    m.limax_celeritas   *= 1.35f + 0.06f * (f32)altum;
    m.limax_mora        *= 0.45f;
    m.limax_mora_varia  *= 0.6f;
    m.spora_celeritas   *= 1.15f + 0.04f * (f32)altum;
    m.oppugnantes       = (s32)((f32)(II + altum / II) * _clementia(t)
        + 0.5f);
    m.celeritas         *= 1.0f + PEDUM_GRADUS
        * (f32)t->aucta.gradus[TURBA_AUCTUS_PEDES];
    redde m;
}

i32
harena_turba_copia (
    constans HarenaTurba* t,
                     i32  athletarum)
{
    f32 copia = t->phasis == HARENA_TURBA_GIGAS ? COPIA_GIGANTIS
        : COPIA_PRIMA + COPIAE_GRADUS * (f32)_incrementum(t);

    si (t->phasis == HARENA_TURBA_SCALA)
    {
        redde ZEPHYRUM;
    }
    copia *= (athletarum > I ? COPIA_DUORUM : 1.0f) * (1.0f
        - (1.0f - _clementia(t)) * CLEMENTIA_TURBAE);
    redde (i32)(copia < COPIA_SUMMA ? copia : COPIA_SUMMA);
}


/* ==================================================
 * Initium
 * ================================================== */

interior vacuum
_athletam_ponere (
                  Pugna* p,
    constans PugnaMores* mores,
                    i32  index,
                    f32  x,
                    f32  z,
                    f32  tutum)
{
    PugnaAthleta* a = &p->athletae[index];

    pugna_athletam_erigere(p, mores, index, tutum);
    a->x       = x;
    a->y       = 0.0f;
    a->z       = z;
    a->vx      = 0.0f;
    a->vy      = 0.0f;
    a->vz      = 0.0f;
    a->ante_x  = 1.0f;
    a->ante_z  = 0.0f;
    a->solum   = 0.0f;
}

vacuum
harena_turba_incipere (
           HarenaTurba* t,
                 Pugna* pugna,
   constans PugnaMores* mores,
   constans GigasMores* gigantis,
                   i64  semen,
                   s32  profunditas)
{
    i32 athletarum  = pugna->athletarum;
    i64 suum        = semen * XXXI + (i64)(i32)profunditas;
    s32 vita[PUGNA_ATHLETAE];
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        vita[k] = pugna->athletae[k].vita;
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->profunditas   = profunditas;
    t->secundae      = HARENA_TURBAE_SECUNDAE;
    t->opus          = OPUS_PRIMUM;
    t->robusti_mora  = ROBUSTI_MORA;
    t->cum_gigante   = gigantis != NIHIL;
    si (gigantis)
    {
        t->gigantis = *gigantis;
    }
    sors_seminare(&t->sors, suum, SERIES + I);
    turba_aucta_incipere(&t->aucta);
    _campum_struere(t, semen);
    t->facies.solum.profunditas  = profunditas;
    t->facies.semen              = semen;
    t->facies.cubiculum          = HARENA_HYPOGEUM_NULLUM;
    t->facies.cubiculum_socii    = HARENA_HYPOGEUM_NULLUM;
    _terram_iungere(t, pugna);
    pugna_in_terra_incipere(pugna, mores, &t->terra, athletarum, suum);
    per (k = ZEPHYRUM; k < athletarum; k++)
    {
        _athletam_ponere(pugna, mores, k, 0.0f, k ? 1.4f
            : athletarum > I ? -1.4f : 0.0f, TUTUM_ADVENAE);
        pugna->athletae[k].vita = vita[k] < I ? I
            : vita[k] > mores->vita ? mores->vita : vita[k];
    }
}


/* ==================================================
 * Turba
 * ================================================== */

/* index stantis proximi et quadratum distantiae; PUGNA_NEMO */
interior i32
_stans_proximus (
    constans Pugna* p,
               f32  x,
               f32  z,
               f32* quadratum)
{
    i32 electus = PUGNA_NEMO;
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        constans PugnaAthleta* a = &p->athletae[k];
                          f32  q = _quadratum(a->x - x, a->z - z);

        si (   a->actus != PUGNA_IACET
            && (electus == PUGNA_NEMO || q < *quadratum))
        {
            electus     = k;
            *quadratum  = q;
        }
    }
    redde electus;
}

/* locus in anulo circa stantem aliquem, intra campum, extra rupes et ab
 * omnibus satis longe */
interior b32
_locum_anuli (
       HarenaTurba* t,
    constans Pugna* p,
               f32* x,
               f32* z)
{
    i32 conatus;
    i32 k;

    per (conatus = ZEPHYRUM; conatus < TENTAMINA; conatus++)
    {
        constans PugnaAthleta* a = &p->athletae[sors_intra(&t->sors,
            p->athletarum)];
        f32 d_x        = _inter(&t->sors, -1.0f, 1.0f);
        f32 d_z        = _inter(&t->sors, -1.0f, 1.0f);
        f32 l          = (f32)sqrt((f64)_quadratum(d_x, d_z));
        f32 r          = ANULUS + ANULI_CRASSITUDO * sors_f32(&t->sors);
        f32 minimum    = ANULUS - 1.0f;
        f32 quadratum  = 0.0f;
        b32 licet;

        si (l < 0.2f || l > 1.0f)
        {
            perge;
        }
        *x = a->x + d_x / l * r;
        *z = a->z + d_z / l * r;
        licet  = *x < HARENA_TURBAE_LATUS - MARGO
            && *x > MARGO - HARENA_TURBAE_LATUS
            && *z < HARENA_TURBAE_LATUS - MARGO
            && *z > MARGO - HARENA_TURBAE_LATUS
            && _stans_proximus(p, *x, *z, &quadratum) != PUGNA_NEMO
            && quadratum > minimum * minimum;
        per (k = ZEPHYRUM; licet && k < t->rupium; k++)
        {
            licet = _quadratum(*x - t->rupes[k].x, *z - t->rupes[k].z)
                > HARENA_RUPIS_TURBAE_LATUS * HARENA_RUPIS_TURBAE_LATUS;
        }
        si (licet)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_robustum_mittere (
           HarenaTurba* t,
                 Pugna* p,
   constans PugnaMores* m)
{
    f32 x;
    f32 z;
    i32 k;

    si (!_locum_anuli(t, p, &x, &z))
    {
        redde;                         /* gradu proximo iterum */
    }
    k = pugna_creaturam_addere(p, m, PUGNA_LIMAX, ROBUSTI_SCALA, x, z);
    si (k != PUGNA_NEMO)
    {
        p->creaturae[k].vita = XII + III * (s32)_incrementum(t)
            + t->profunditas / II;
    }
    t->robusti_mora = ROBUSTI_MORA - 2.0f * (f32)_incrementum(t);
}

interior vacuum
_turbam_mittere (
           HarenaTurba* t,
                 Pugna* p,
   constans PugnaMores* m)
{
    i32 altum = _incrementum(t);
    i32 copia = harena_turba_copia(t, p->athletarum);
    i32 vivae = pugna_vivae(p);

    si (t->phasis == HARENA_TURBA_DURAT)
    {
        t->robusti_mora -= PUGNA_DT;
        si (t->robusti_mora <= 0.0f)
        {
            _robustum_mittere(t, p, m);
        }
    }
    si (vivae >= copia)
    {
        t->emissio = 0.0f;
        redde;
    }
    /* quo plures desunt, eo celerius veniunt: lusor validus campum
     * vacuum non videt */
    t->emissio += (EMISSIO_PRIMA + EMISSIONIS_GRADUS * (f32)altum
        + EMISSIO_DESUNT * (f32)(copia - vivae)) * PUGNA_DT;
    dum (t->emissio >= 1.0f)
    {
        b32 spora = altum >= SPORARUM_AB
            && sors_f32(&t->sors) < SPORARUM_PARS;
        f32 x;
        f32 z;
        i32 k;

        t->emissio -= 1.0f;
        si (!_locum_anuli(t, p, &x, &z))
        {
            perge;
        }
        k = pugna_creaturam_addere(p, m, spora ? PUGNA_SPORA
            : PUGNA_LIMAX, spora ? PUGNA_SPORAE_SCALA
            : _inter(&t->sors, 0.6f, 0.85f), x, z);
        si (k != PUGNA_NEMO)
        {
            p->creaturae[k].irata = VERUM;
        }
    }
}

/* quae longe relicta est ab altera parte redit; id novum: pictor eam per
 * campum non trahit */
interior vacuum
_relictas_revocare (
    HarenaTurba* t,
          Pugna* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        PugnaCreatura* c          = &p->creaturae[k];
                  f32  quadratum  = 0.0f;
                  f32  x;
                  f32  z;

        si (   !c->adest || c->aliena || c->motus == PUGNA_MORITUR
            || _stans_proximus(p, c->x, c->z, &quadratum) == PUGNA_NEMO
            || quadratum < RELICTA * RELICTA
            || !_locum_anuli(t, p, &x, &z))
        {
            perge;
        }
        c->id     = ++p->id_proximum;
        c->x      = x;
        c->y      = 0.0f;
        c->z      = z;
        c->vx     = 0.0f;
        c->vy     = 0.0f;
        c->vz     = 0.0f;
        c->solum  = 0.0f;
    }
}


/* ==================================================
 * Fragores
 * ================================================== */

interior vacuum
_fragorem_addere (
    HarenaTurba* t,
            f32  x,
            f32  z,
            f32  radius,
            f32  mora,
            s32  damnum)
{
    HarenaFragor* f;

    si (t->fragorum >= HARENA_TURBAE_FRAGORES)
    {
        redde;
    }
    f          = &t->fragores[t->fragorum++];
    f->x       = x;
    f->z       = z;
    f->radius  = radius;
    f->mora    = mora;
    f->damnum  = damnum;
}

interior vacuum
_displodere (
           HarenaTurba* t,
                 Pugna* p,
   constans PugnaMores* m,
 constans HarenaFragor* f)
{
    i32 k;

    si (t->displosorum < HARENA_TURBAE_FRAGORES)
    {
        t->displosi[t->displosorum++] = *f;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &p->creaturae[k];
                           f32  x = c->x - f->x;
                           f32  z = c->z - f->z;
                           f32  l;

        si (   !c->adest || c->motus == PUGNA_MORITUR
            || _quadratum(x, z) > f->radius * f->radius)
        {
            perge;
        }
        l = (f32)sqrt((f64)_quadratum(x, z));
        (vacuum)pugna_creaturam_percutere(p, m, k, f->damnum,
            l > PROPE ? x / l : 1.0f, l > PROPE ? z / l : 0.0f,
            FRAGORIS_IMPULSUS);
    }
}

/* qui moram impleverunt feriunt; ceteri ordine manent */
interior vacuum
_fragores_curare (
           HarenaTurba* t,
                 Pugna* p,
   constans PugnaMores* m)
{
    i32 manent = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < t->fragorum; k++)
    {
        HarenaFragor f = t->fragores[k];

        f.mora -= PUGNA_DT;
        si (f.mora <= 0.0f)
        {
            _displodere(t, p, m, &f);
        }
        alioquin
        {
            t->fragores[manent++] = f;
        }
    }
    t->fragorum = manent;
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_levare (
           HarenaTurba* t,
                 Pugna* p,
   constans PugnaMores* mores)
{
    i32 iacens = p->athletae[ZEPHYRUM].actus == PUGNA_IACET ? ZEPHYRUM
        : I;
    constans PugnaAthleta* a = &p->athletae[iacens];
    constans PugnaAthleta* c = &p->athletae[I - iacens];

    si (   p->athletarum < II || a->actus != PUGNA_IACET
        || c->actus == PUGNA_IACET
        || _quadratum(a->x - c->x, a->z - c->z)
            > LEVATIO_PROPE * LEVATIO_PROPE)
    {
        t->levatio = 0.0f;
        redde;
    }
    t->levatio += PUGNA_DT;
    si (t->levatio >= LEVATIO)
    {
        t->levatio = 0.0f;
        pugna_athletam_erigere(p, mores, iacens, TUTUM_REDITUS);
        p->athletae[iacens].vita = VITA_LEVATI;
    }
}

/* locus @distantia a primo stante versus medium campi */
interior vacuum
_versus_medium (
    constans Pugna* p,
               f32  distantia,
               f32* x,
               f32* z)
{
    constans PugnaAthleta* a = &p->athletae[
        p->athletae[ZEPHYRUM].actus == PUGNA_IACET && p->athletarum > I
        ? I : ZEPHYRUM];
    f32 l    = (f32)sqrt((f64)_quadratum(a->x, a->z));
    f32 d_x  = l > 1.0f ? -a->x / l : 1.0f;
    f32 d_z  = l > 1.0f ? -a->z / l : 0.0f;

    *x = a->x + d_x * distantia;
    *z = a->z + d_z * distantia;
}

interior vacuum
_scalam_aperire (
           HarenaTurba* t,
                 Pugna* p,
   constans PugnaMores* m)
{
    i32 k;

    t->phasis = HARENA_TURBA_SCALA;
    _versus_medium(p, SCALA_DISTAT, &t->scala_x, &t->scala_z);
    per (k = ZEPHYRUM; k < t->rupium; k++)
    {
        /* rupes eam non tegat */
        f32 x = t->scala_x - t->rupes[k].x;
        f32 z = t->scala_z - t->rupes[k].z;

        si (_quadratum(x, z) < 3.2f * 3.2f)
        {
            t->scala_x = t->rupes[k].x + (x < 0.0f ? -3.2f : 3.2f);
            t->scala_z = t->rupes[k].z + (z < 0.0f ? -1.0f : 1.0f);
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (p->creaturae[k].adest && !p->creaturae[k].aliena)
        {
            (vacuum)pugna_creaturam_percutere(p, m, k, OMNIA_NECAT,
                1.0f, 0.0f, 0.0f);
        }
    }
}

interior vacuum
_gigantem_curare (
           HarenaTurba* t,
                 Pugna* p,
   constans PugnaMores* m)
{
    t->gigas.eventuum = ZEPHYRUM;
    si (t->phasis == HARENA_TURBA_DURAT)
    {
        f32 x;
        f32 z;

        t->tempus += PUGNA_DT;
        si (t->tempus < t->secundae)
        {
            redde;
        }
        _versus_medium(p, GIGAS_DISTAT, &x, &z);
        t->phasis = HARENA_TURBA_GIGAS;
        t->gigantis.vita = (s32)((f32)t->gigantis.vita * _clementia(t)
            + 0.5f);
        si (   !t->cum_gigante || !gigas_ponere(&t->gigas, p, m,
            &t->gigantis, x, z, x > p->athletae[ZEPHYRUM].x ? -1.0f
            : 1.0f, 0.0f))
        {
            _scalam_aperire(t, p, m);
            redde;
        }
        t->gigas.visus        = 200.0f;
        t->gigas.visus_finis  = 400.0f;
        gigas_fines_ponere(&t->gigas, -HARENA_TURBAE_LATUS,
            HARENA_TURBAE_LATUS, -HARENA_TURBAE_LATUS,
            HARENA_TURBAE_LATUS);
        t->gigas_venit = VERUM;
        redde;
    }
    si (!t->gigas.adest)
    {
        redde;
    }
    gigas_curare(&t->gigas, p, m, &t->gigantis, PUGNA_DT);
    si (t->phasis == HARENA_TURBA_GIGAS && t->gigas.cecidit)
    {
        t->gigas_victus = VERUM;
        _scalam_aperire(t, p, m);
    }
    si (t->gigas.cecidit && t->gigas.tempus > CADAVERIS_TEMPUS)
    {
        gigas_tollere(&t->gigas, p);
    }
}

vacuum
harena_turba_gradi (
             HarenaTurba* t,
                   Pugna* pugna,
     constans PugnaMores* mores,
  constans PugnaVoluntas* voluntates)
{
    PugnaMores m         = _mores_turbae(t, mores);
           b32 stat      = FALSUM;
           b32 in_scala  = FALSUM;
           i32 k;

    t->captae        = ZEPHYRUM;
    t->impleta       = FALSUM;
    t->electum       = FALSUM;
    t->gigas_venit   = FALSUM;
    t->gigas_victus  = FALSUM;
    t->displosorum   = ZEPHYRUM;
    _terram_iungere(t, pugna);
    si (t->phasis != HARENA_TURBA_SCALA)
    {
        _turbam_mittere(t, pugna, &m);
        _relictas_revocare(t, pugna);
    }
    pugna_gradi(pugna, &m, voluntates, PUGNA_DT);
    _fragores_curare(t, pugna, &m);
    _gigantem_curare(t, pugna, &m);
    _levare(t, pugna, &m);
    t->patet_tempus += t->phasis == HARENA_TURBA_SCALA ? PUGNA_DT
        : 0.0f;
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a = &pugna->athletae[k];

        si (a->actus == PUGNA_IACET)
        {
            perge;
        }
        stat      = VERUM;
        in_scala  = in_scala || (t->patet_tempus > SCALAE_MORA
            && _quadratum(a->x - t->scala_x, a->z - t->scala_z)
                < SCALAE_RADIUS * SCALAE_RADIUS);
    }
    si (!stat)
    {
        pugna->exitus = PUGNA_PERDITA;
    }
    si (t->finis > ZEPHYRUM || in_scala)
    {
        t->finis++;
    }
}


/* ==================================================
 * Lumina
 * ================================================== */

interior vacuum
_lumen_addere (
    HarenaTurba* t,
            f32  x,
            f32  z,
            i32  valor)
{
    HarenaLumenTurbae* l;

    si (t->luminum >= HARENA_TURBAE_LUMINA)
    {
        /* series plena: valor alicui iacenti accedit, nihil perit */
        t->lumina[t->victi % HARENA_TURBAE_LUMINA].valor += valor;
        redde;
    }
    l            = &t->lumina[t->luminum++];
    l->x         = _cogere(x, HARENA_TURBAE_LATUS - 0.5f);
    l->z         = _cogere(z, HARENA_TURBAE_LATUS - 0.5f);
    l->prior_x   = l->x;
    l->prior_z   = l->z;
    l->valor     = valor;
    l->trahitur  = 0.0f;
}

interior vacuum
_victos_numerare (
       HarenaTurba* t,
    constans Pugna* p)
{
    i32 catena = t->aucta.gradus[TURBA_AUCTUS_CATENA];
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &p->creaturae[k];

        si (   !c->adest || c->aliena || t->numeratae[k] == c->id
            || (c->motus != PUGNA_MORITUR
                && c->motus != PUGNA_PARTITUR))
        {
            perge;
        }
        t->numeratae[k] = c->id;
        t->victi++;
        _lumen_addere(t, c->x, c->z, c->scala > 1.0f ? ROBUSTI_PRETIUM
            : I);
        si (   catena && t->phasis != HARENA_TURBA_SCALA
            && sors_f32(&t->sors) < CATENAE_SORS * (f32)catena)
        {
            _fragorem_addere(t, c->x, c->z, CATENAE_RADIUS,
                CATENAE_MORA, II);
        }
    }
}

f32
harena_turba_trahit (
    constans HarenaTurba* t)
{
    redde LUMEN_TRAHIT + MAGNETIS_GRADUS
        * (f32)t->aucta.gradus[TURBA_AUCTUS_MAGNES];
}

interior vacuum
_lumina_colligere (
       HarenaTurba* t,
    constans Pugna* p)
{
    f32 trahit  = harena_turba_trahit(t);
    b32 omnia   = t->phasis == HARENA_TURBA_SCALA;
    i32 k       = ZEPHYRUM;

    dum (k < t->luminum)
    {
        HarenaLumenTurbae* l          = &t->lumina[k];
                      f32  quadratum  = 0.0f;
                      i32  index;

        l->prior_x  = l->x;
        l->prior_z  = l->z;
        index       = _stans_proximus(p, l->x, l->z, &quadratum);
        si (index == PUGNA_NEMO)
        {
            k++;
            perge;
        }
        si (quadratum < LUMEN_CAPITUR * LUMEN_CAPITUR)
        {
            t->lucis   += l->valor;
            t->captae  += l->valor;
            *l         = t->lumina[--t->luminum];
            perge;                     /* ultimum huc venit */
        }
        si (l->trahitur > 0.0f || omnia || quadratum < trahit * trahit)
        {
            constans PugnaAthleta* a  = &p->athletae[index];
            f32 distantia             = (f32)sqrt((f64)quadratum);
            f32 iter;

            l->trahitur  += PUGNA_DT;
            iter         = (LUMINIS_CELERITAS + LUMINIS_ACCELERAT
                * l->trahitur) * PUGNA_DT;
            iter = iter < distantia ? iter : distantia;
            l->x += (a->x - l->x) / distantia * iter;
            l->z += (a->z - l->z) / distantia * iter;
        }
        k++;
    }
}

interior vacuum
_offerre (
       HarenaTurba* t,
    constans Pugna* p,
               s32  plena,
      constans i32* habiti,
               i32  telum)
{
    b32 laesus = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        laesus = laesus || p->athletae[k].vita < plena;
    }
    t->lucis  -= t->opus;
    t->opus   += OPERIS_GRADUS;
    t->impletiones++;
    t->impleta          = VERUM;
    t->oblatorum        = turba_auctus_offerre(&t->aucta, habiti, telum,
        laesus, &t->sors, t->oblati);
    t->electus          = t->oblatorum > I ? I : ZEPHYRUM;
    t->eligendi_gradus  = ZEPHYRUM;
    t->tenetur          = VERUM;
    t->baculus          = VERUM;
    t->eligit           = t->oblatorum > ZEPHYRUM;
    t->tacta            = ZEPHYRUM;
    /* pictori: lumina stant */
    per (k = ZEPHYRUM; k < t->luminum; k++)
    {
        t->lumina[k].prior_x = t->lumina[k].x;
        t->lumina[k].prior_z = t->lumina[k].z;
    }
}

vacuum
harena_turba_post (
           HarenaTurba* t,
                 Pugna* pugna,
   constans PugnaMores* mores,
          constans i32* habiti,
                   i32  telum)
{
    _victos_numerare(t, pugna);
    _lumina_colligere(t, pugna);
    si (   t->lucis      >= t->opus && t->phasis != HARENA_TURBA_SCALA
        && pugna->exitus == PUGNA_PUGNATUR)
    {
        _offerre(t, pugna, mores->vita, habiti, telum);
    }
}


/* ==================================================
 * Electio
 * ================================================== */

interior vacuum
_sumere (
           HarenaTurba* t,
                 Pugna* p,
   constans PugnaMores* mores)
{
    constans TurbaAuctus* a = &t->oblati[t->electus];
                     i32  gradus;
                     i32  k;

    turba_auctum_sumere(&t->aucta, a);
    gradus      = t->aucta.gradus[TURBA_AUCTUS_FRAGOR];
    t->eligit   = FALSUM;
    t->electum  = VERUM;
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        PugnaAthleta* s = &p->athletae[k];

        si (s->actus == PUGNA_IACET)
        {
            perge;
        }
        si (a->genus == TURBA_AUCTUS_COR)
        {
            s->vita += CORDIS_VITA;
            s->vita = s->vita > mores->vita ? mores->vita : s->vita;
        }
        /* idem ictus post electionem non ferit */
        s->prior_ictus   = VERUM;
        s->prior_saltus  = VERUM;
        /* sine auctu leniter repellit: lusor respirat */
        _fragorem_addere(t, s->x, s->z, FRAGORIS_RADIUS
            + FRAGORIS_GRADUS * (f32)gradus, 0.0f, gradus
            ? (s32)(gradus * II) : ZEPHYRUM);
    }
}

vacuum
harena_turba_eligere (
              HarenaTurba* t,
                    Pugna* pugna,
      constans PugnaMores* mores,
   constans PugnaVoluntas* voluntates)
{
    f32 directio = 0.0f;
    b32 premitur = FALSUM;
    i32 k;

    t->captae        = ZEPHYRUM;
    t->impleta       = FALSUM;
    t->displosorum   = ZEPHYRUM;
    t->gigas_venit   = FALSUM;
    t->gigas_victus  = FALSUM;
    t->eligendi_gradus++;
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        /* schirmi dextrum in mundo (1, 1) est: oculus obliquus */
        directio += voluntates[k].x + voluntates[k].z;
        premitur = premitur || voluntates[k].saltus;
    }
    si (directio < BACULUS && directio > -BACULUS)
    {
        t->baculus = FALSUM;
    }
    alioquin si (!t->baculus)
    {
        t->baculus  = VERUM;
        t->electus  = (t->electus + (directio > 0.0f ? I
            : t->oblatorum - I)) % t->oblatorum;
    }
    /* saltus solus eligit; qui iam tenebatur tacet */
    si (   premitur && !t->tenetur
        && t->eligendi_gradus > ELIGENDI_MORA)
    {
        _sumere(t, pugna, mores);
    }
    alioquin si (t->tacta)
    {
        t->electus = t->tacta - I;
        _sumere(t, pugna, mores);
    }
    t->tacta    = ZEPHYRUM;
    t->tenetur  = premitur;
}

vacuum
harena_turba_tangere (
    HarenaTurba* t,
            i32  index)
{
    si (harena_turba_tangenda(t) && index < t->oblatorum)
    {
        t->tacta = index + I;
    }
}

b32
harena_turba_tangenda (
    constans HarenaTurba* t)
{
    redde t->eligit && t->eligendi_gradus > TANGENDI_MORA;
}


/* ==================================================
 * Finis, casus, socius
 * ================================================== */

b32
harena_turba_peractum (
    constans HarenaTurba* t)
{
    redde t->finis > HARENA_TURBAE_FINIS;
}

vacuum
harena_turba_resurgere (
           HarenaTurba* t,
                 Pugna* pugna,
   constans PugnaMores* mores)
{
    i32 k;

    pugna->exitus  = PUGNA_PUGNATUR;
    t->finis       = ZEPHYRUM;
    t->levatio     = 0.0f;
    t->lucis       = t->lapsus < CLEMENTIAE_SUMMA ? t->opus
        : t->lucis / II;
    t->lapsus++;
    si (   t->gigas.adest && !t->gigas.cecidit
        && t->gigas.vita > t->gigas.vita_summa / GIGANTIS_PLAGA)
    {
        t->gigas.vita -= t->gigas.vita_summa / GIGANTIS_PLAGA;
    }
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        pugna_athletam_erigere(pugna, mores, k, TUTUM_REDITUS);
        pugna->athletae[k].prior_ictus = VERUM;
        _fragorem_addere(t, pugna->athletae[k].x, pugna->athletae[k].z,
            7.0f, 0.0f, II);
    }
}

vacuum
harena_turba_socium_ponere (
           HarenaTurba* t,
                 Pugna* pugna,
   constans PugnaMores* mores,
                   b32  adest)
{
    constans PugnaAthleta* primus  = &pugna->athletae[ZEPHYRUM];
             PugnaAthleta* a       = &pugna->athletae[I];

    si (adest == (pugna->athletarum > I))
    {
        redde;
    }
    t->levatio         = 0.0f;
    pugna->athletarum  = adest ? II : I;
    si (t->gigas.adest)
    {
        gigas_socium_ponere(&t->gigas, pugna, mores, &t->gigantis,
            adest);
    }
    si (!adest)
    {
        redde;
    }
    *a = *primus;
    si (primus->actus != PUGNA_IACET)
    {
        memset(a, ZEPHYRUM, magnitudo(*a));
        a->x        = primus->x;
        a->y        = primus->y;
        a->z        = primus->z;
        a->ante_x   = primus->ante_x;
        a->ante_z   = primus->ante_z;
        a->in_solo  = primus->in_solo;
        a->solum    = primus->solum;
        a->portata  = primus->portata;
        a->meta     = PUGNA_NEMO;
        pugna_athletam_erigere(pugna, mores, I, TUTUM_REDITUS);
    }
}


/* ==================================================
 * Automaton
 * ================================================== */

/* lumen proximum petit, prope hostem ferit, in electione medium sumit */
PugnaVoluntas
harena_turba_automaton (
    constans HarenaTurba* t,
          constans Pugna* pugna,
                     i32  athleta)
{
    constans PugnaAthleta* a = &pugna->athletae[athleta];
            PugnaVoluntas  v;
                      f32  proximum  = RELICTA * RELICTA;
                      f32  hostis    = RELICTA * RELICTA;
                      f32  x         = -a->x;
                      f32  z         = -a->z;
                      f32  l;
                      i32  k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    si (t->eligit || pugna->exitus == PUGNA_PERDITA)
    {
        v.saltus  = t->eligit && t->eligendi_gradus % XL > XXX;
        v.ictus   = !t->eligit && pugna->passus % XL > XXX;
        redde v;
    }
    si (   t->gigas.adest && !t->gigas.cecidit
        && gigas_automaton_vitat(&t->gigas, pugna, &t->gigantis,
            athleta, &v))
    {
        redde v;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           f32  q = _quadratum(c->x - a->x, c->z
                               - a->z);

        si (c->adest && c->motus != PUGNA_MORITUR && q < hostis)
        {
            hostis  = q;
            x       = c->x - a->x;
            z       = c->z - a->z;
        }
    }
    per (k = ZEPHYRUM; k < t->luminum; k++)
    {
        f32 q = _quadratum(t->lumina[k].x - a->x, t->lumina[k].z
            - a->z);

        si (q < proximum && hostis > ICTUS_PROPE * ICTUS_PROPE)
        {
            proximum  = q;
            x         = t->lumina[k].x - a->x;
            z         = t->lumina[k].z - a->z;
        }
    }
    si (t->phasis == HARENA_TURBA_SCALA)
    {
        x = t->scala_x - a->x;
        z = t->scala_z - a->z;
    }
    l = (f32)sqrt((f64)_quadratum(x, z));
    si (l > 0.3f)
    {
        v.x = x / l;
        v.z = z / l;
    }
    per (k = ZEPHYRUM; k < t->rupium; k++)
    {
        f32 ad_x  = t->rupes[k].x - a->x;
        f32 ad_z  = t->rupes[k].z - a->z;
        f32 q     = (f32)sqrt((f64)_quadratum(ad_x, ad_z));
        f32 latus;

        si (   q > RUPES_VITATUR || q <= 0.0f
            || v.x * ad_x + v.z * ad_z <= 0.0f)
        {
            perge;
        }
        latus  = v.z * ad_x - v.x * ad_z < 0.0f ? -1.0f : 1.0f;
        v.x    = -latus * ad_z / q;
        v.z    = latus * ad_x / q;
        frange;
    }
    v.ictus = hostis < ICTUS_PROPE * ICTUS_PROPE
        && pugna->passus % XII < VI;
    redde v;
}


/* ==================================================
 * Signatura
 * ================================================== */

i32
harena_turba_signatura (
    constans HarenaTurba* t)
{
    f32 tempus  = t->tempus + 0.0f;
    i32 summa   = 2166136261u;
    i32 bita;
    i32 k;

    memcpy(&bita, &tempus, magnitudo(bita));
    summa = (summa ^ bita) * 16777619u;
    summa = (summa ^ t->victi) * 16777619u;
    summa = (summa ^ t->luminum) * 16777619u;
    summa = (summa ^ t->lucis) * 16777619u;
    summa = (summa ^ t->impletiones) * 16777619u;
    summa = (summa ^ (i32)t->phasis) * 16777619u;
    summa = (summa ^ t->finis) * 16777619u;
    per (k = ZEPHYRUM; k < (i32)TURBA_AUCTUUM; k++)
    {
        summa = (summa ^ t->aucta.gradus[k]) * 16777619u;
    }
    per (k = ZEPHYRUM; k < t->luminum; k++)
    {
        f32 x = t->lumina[k].x + 0.0f;

        memcpy(&bita, &x, magnitudo(bita));
        summa = (summa ^ bita) * 16777619u;
    }
    redde summa;
}
