/* vorago_murus.c - vide vorago_murus.h */

#include "vorago_murus.h"
#include "compages.h"
#include "mathematica.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI            3.14159265358979323846
#define HIATUS        0.008f    /* inter lapides, utrimque: metra */
#define DENSITAS      2200.0f
#define FRICTIO       0.65f
#define TONI          III
/* post tonos faciei */
#define TONUS_NUCLEI  III
#define TONUS_FASCIAE IV
#define TONUS_LIMINIS V
#define TONORUM       VI
/* foramen paulo latius minimo certo */
#define LAXITAS       1.02f

/* color 0 .. 255 */
hic_manens constans f32 COLORES[VORAGO_LAPIS_NUMERUS][TONORUM][III] = {
    {
        { 176.0f, 172.0f, 168.0f }, { 158.0f, 156.0f, 156.0f },
        { 190.0f, 184.0f, 174.0f }, { 132.0f, 126.0f, 118.0f },
        { 146.0f, 150.0f, 160.0f }, { 206.0f, 200.0f, 188.0f }
    },
    {
        { 206.0f, 164.0f, 118.0f }, { 190.0f, 146.0f, 102.0f },
        { 218.0f, 180.0f, 134.0f }, { 156.0f, 118.0f, 84.0f },
        { 176.0f, 112.0f, 84.0f }, { 226.0f, 194.0f, 150.0f }
    },
    {
        { 224.0f, 212.0f, 184.0f }, { 208.0f, 194.0f, 164.0f },
        { 236.0f, 226.0f, 202.0f }, { 176.0f, 160.0f, 132.0f },
        { 196.0f, 128.0f, 98.0f }, { 240.0f, 232.0f, 212.0f }
    }
};

/* directio muri recti et longitudo */
nomen structura {
    f64 x;
    f64 z;
    f64 longitudo;
} Cursus;

interior f64
_planum (
    vacuum* datum,
       f64  x,
       f64  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 0.0;
}

interior Cursus
_cursus (
    constans VoragoMurusPraecepta* p)
{
    Cursus c;

    c.x          = (f64)p->x_finis - (f64)p->x;
    c.z          = (f64)p->z_finis - (f64)p->z;
    c.longitudo  = sqrt(c.x * c.x + c.z * c.z);
    si (c.longitudo > 0.0)
    {
        c.x /= c.longitudo;
        c.z /= c.longitudo;
    }
    redde c;
}

VoragoMurusPraecepta
vorago_muri_praecepta (vacuum)
{
    VoragoMurusPraecepta p;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.rotunda         = VERUM;
    p.radius          = 3.0f;
    p.crassitudo      = 1.5f;
    p.altitudo        = 0.6f;
    p.passus          = 1.2f;
    p.ordines         = X;
    p.pinnae          = II;
    p.portae_ordines  = IV;
    p.lapis           = VORAGO_LAPIS_CALCARIUS;
    p.incrementum     = 1.0f;
    redde p;
}

/* locus lapidis: @s in locis ab initio, @stratum a foris */
interior vacuum
_locare (
           constans VoragoMurus* m,
                            f64  s,
                            i32  stratum,
                            f32  y,
             StereometriaVector* positio,
          StereometriaQuaternio* versio)
{
    constans VoragoMurusPraecepta* p = &m->praecepta;
                              f64  profunditas = ((f64)stratum + 0.5)
                                  * (f64)p->crassitudo
                                  / (f64)MURI_STRATA;
                              f64  sinus;
                              f64  cosinus;

    *versio     = stereometria_quaternio_identitas();
    positio->y  = y;
    si (p->rotunda)
    {
        f64 angulus = 2.0 * PI * s / (f64)m->murus->loci;

        profunditas = (f64)p->radius - profunditas;
        mathematica_sinus_cosinus(angulus, &sinus, &cosinus);
        positio->x = (f32)((f64)p->x + sinus * profunditas);
        positio->z = (f32)((f64)p->z - cosinus * profunditas);
        mathematica_sinus_cosinus((PI - angulus) * 0.5, &sinus,
            &cosinus);
    }
    alioquin
    {
        Cursus c = _cursus(p);
           f64 longe = s * (f64)m->passus;

        /* a media crassitudine foras: (z, -x) */
        profunditas  = (f64)p->crassitudo * 0.5 - profunditas;
        positio->x   = (f32)((f64)p->x + c.x * longe
            + c.z * profunditas);
        positio->z   = (f32)((f64)p->z + c.z * longe
            - c.x * profunditas);
        cosinus  = sqrt(c.x < 1.0 ? (1.0 - c.x) * 0.5 : 0.0);
        sinus    = sqrt(c.x > -1.0 ? (1.0 + c.x) * 0.5 : 0.0);
        sinus    = c.z < 0.0 ? -sinus : sinus;
    }
    versio->y = (f32)sinus;
    versio->w = (f32)cosinus;
}

b32
vorago_murum_struere (
    constans VoragoMurusPraecepta* p,
                      VoragoMurus* m,
                          Piscina* piscina)
{
    MuriConsilium* c;
    MuriPraecepta  q = muri_praecepta_ordinaria();
              f64  u = (f64)p->altitudo;
              i32  k;
              i32  d;

    memset(m, ZEPHYRUM, magnitudo(*m));
    m->praecepta = *p;
    si (   !(p->altitudo > 0.0f) || !(p->passus > 0.0f)
        || !(p->crassitudo > 0.0f) || p->ordines == ZEPHYRUM
        || p->ordines > C || p->pinnae > X
        || (i32)p->lapis >= VORAGO_LAPIS_NUMERUS
        || (p->rotunda ? !(p->radius > p->crassitudo)
            : !(_cursus(p).longitudo > (f64)p->passus)))
    {
        redde FALSUM;
    }
    c = (MuriConsilium*)piscina_allocare_ordinatum(piscina,
        magnitudo(*c), VIII);
    si (!c)
    {
        redde FALSUM;
    }
    memset(c, ZEPHYRUM, magnitudo(*c));
    si (p->rotunda)
    {
        c->clausus        = VERUM;
        c->rotundum       = VERUM;
        c->turris.radius  = (f64)p->radius / u;
    }
    alioquin
    {
        c->vertices_numerus  = II;
        c->vertices[I].x     = _cursus(p).longitudo / u;
        c->porta             = p->porta > 0.0f;
        c->porta_x           = c->vertices[I].x * 0.5;
    }
    q.lapis.cellula   = (f64)p->passus / u;
    q.crassitudo      = (f64)p->crassitudo / u;
    q.ordines         = (s32)p->ordines;
    q.pinnae          = (s32)p->pinnae;
    q.fasciae         = p->fasciae;
    q.porta_latitudo  = (f64)p->porta * 0.5 / u;
    q.porta_limen     = (f64)p->passus * 0.9 / u;
    q.porta_ordines   = (s32)p->portae_ordines;
    si (!p->fenestrae)
    {
        q.sola_foramina_numerus = ZEPHYRUM;
    }
    m->murus = muri_struere(piscina, c, &q, _planum, NIHIL);
    si (!m->murus)
    {
        redde FALSUM;
    }
    m->passus = (f32)(m->murus->passus * u);
    m->fundamenta = (StereometriaVector*)piscina_allocare_ordinatum(
        piscina, (i32)m->murus->loci * MURI_STRATA
        * magnitudo(StereometriaVector), VIII);
    si (!m->fundamenta)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < (i32)m->murus->loci; k++)
    {
        per (d = ZEPHYRUM; d < MURI_STRATA; d++)
        {
            StereometriaQuaternio versio;

            /* humus plana: ordo ZEPHYRUM sepultus est */
            _locare(m, (f64)k + 0.5, d, 0.0f, &m->fundamenta[k
                * MURI_STRATA + d], &versio);
        }
    }
    redde VERUM;
}

/* facies tonis variatur; idem semper in eadem cellula */
interior i32
_tonus (
    constans VoragoMurus* m,
                     i32  cellula)
{
    i32 x = cellula * 2654435761u;

    commutatio (m->murus->genera[cellula])
    {
        casus MURI_NUCLEUS:
            redde TONUS_NUCLEI;
        casus MURI_FASCIA:
            redde TONUS_FASCIAE;
        casus MURI_LIMEN_SUPERUM:
            redde TONUS_LIMINIS;
        ordinarius:
            redde (x >> XVI) % TONI;
    }
}

i32
vorago_muri_lapides (
    constans VoragoMurus* m,
             VoragoLapis* lapides,
                     i32  maximum)
{
    constans Murus* w        = m->murus;
               i32  n        = (i32)w->loci;
               i32  numerus  = ZEPHYRUM;
               i32  h;
               i32  k;
               i32  d;
               i32  pars;

    per (h = I; h < (i32)w->ordines; h++)
    {
        per (k = ZEPHYRUM; k < n; k++)
        {
            /* fines muri recti in ordine impari */
            b32 primus = !w->clausus && (h & I) && k == ZEPHYRUM;
            b32 ultimus = !w->clausus && (h & I) && k == n - I;

            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                i32 c = (i32)muri_cellula(w, (s32)h, (s32)k, (s32)d);

                per (pars = ZEPHYRUM; pars < (primus ? II : I)
                    && w->status[c] == MURI_STANS; pars++)
                {
                    VoragoLapis l;
                            f64 s = (f64)k + 0.5 + (h & I ? 0.5 : 0.0);

                    l.cellula   = c;
                    l.stratum   = d;
                    l.dimidius  = pars == I || ultimus;
                    l.tonus     = _tonus(m, c);
                    s = pars == I ? 0.25 : ultimus ? (f64)n - 0.25 : s;
                    _locare(m, s, d, m->praecepta.altitudo
                        * (f32)(h - I), &l.positio, &l.versio);
                    si (numerus < maximum)
                    {
                        lapides[numerus] = l;
                    }
                    numerus++;
                }
            }
        }
    }
    redde numerus;
}

vacuum
vorago_lapidis_titulus (
    constans VoragoMurus* m,
    constans VoragoLapis* l,
               character  titulus[VORAGO_FORMAE_TITULUS])
{
    constans VoragoMurusPraecepta* p = &m->praecepta;

    /* recti strata omnia pares sunt */
    sprintf(titulus, "lapis_%u_%u_%u%u%u%u",
        p->rotunda ? (i32)(p->radius * 100.0f + 0.5f) % 10000u
        : ZEPHYRUM, (i32)(m->passus * 1000.0f + 0.5f) % 10000u,
        p->rotunda ? l->stratum : ZEPHYRUM, l->dimidius ? I : ZEPHYRUM,
        l->tonus, (i32)p->lapis);
}

b32
vorago_lapidis_formam_struere (
    constans VoragoMurus* m,
    constans VoragoLapis* l,
             VoragoForma* f,
                 Piscina* piscina)
{
    constans VoragoMurusPraecepta* p = &m->praecepta;
              CompagesStructor  s;
                      Compages  c;
            StereometriaVector  puncta[VIII];
                           f32  t       = p->crassitudo
                               / (f32)MURI_STRATA;
                           f32  foris   = m->passus * 0.5f;
                           f32  intus   = foris;
                           i32  k;
                  constans f32* color   = COLORES[p->lapis][l->tonus];

    memset(f, ZEPHYRUM, magnitudo(*f));
    si (!compages_incipere(&s, piscina))
    {
        redde FALSUM;
    }
    si (p->rotunda)
    {
        /* trapezium intra arcum: anguli facierum in radiis */
        f32 medius = p->radius - ((f32)l->stratum + 0.5f) * t;
        f64 sinus;
        f64 cosinus;

        mathematica_sinus_cosinus(PI / (f64)m->murus->loci, &sinus,
            &cosinus);
        foris = (medius + t * 0.5f) * (f32)(sinus / cosinus);
        intus = (medius - t * 0.5f) * (f32)(sinus / cosinus);
    }
    si (l->dimidius)
    {
        foris *= 0.5f;
        intus *= 0.5f;
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 x = (k & II ? foris : intus) - HIATUS;

        puncta[k] = stereometria_vector(k & I ? x : -x,
            k & IV ? p->altitudo - HIATUS : 0.0f,
            (t * 0.5f - HIATUS) * (k & II ? 1.0f : -1.0f));
    }
    compages_molem(&s, COMPAGES_UTRUMQUE, compages_materia(&s,
        color[ZEPHYRUM], color[I], color[II]), puncta);
    si (!compages_finire(&s, &c))
    {
        redde FALSUM;
    }
    vorago_lapidis_titulus(m, l, f->titulus);
    f->genus      = VORAGO_COMPOSITA;
    f->partes     = c.partes;
    f->partium    = c.partium;
    f->latitudo   = c.latitudo;
    f->extensio   = c.extensio;
    f->medium     = c.medium;
    f->ambitus    = c.ambitus;
    f->statua     = c.statua;
    f->scala      = 1.0f;
    f->densitas   = DENSITAS;
    f->frictio    = FRICTIO;
    redde VERUM;
}

interior i32
_cellulae (
    constans Murus* m)
{
    redde (i32)m->loci * (i32)m->ordines * MURI_STRATA;
}

Murus*
vorago_muri_statum_creare (
    constans VoragoMurus* m,
                 Piscina* piscina)
{
    Murus* s = (Murus*)piscina_allocare_ordinatum(piscina,
        magnitudo(Murus), VIII);

    si (!s)
    {
        redde NIHIL;
    }
    *s         = *m->murus;
    s->status  = (i8*)piscina_allocare(piscina, _cellulae(s));
    s->gradus  = (i8*)piscina_allocare(piscina, _cellulae(s));
    si (!s->status || !s->gradus)
    {
        redde NIHIL;
    }
    vorago_muri_statum_integrare(m, s);
    redde s;
}

vacuum
vorago_muri_statum_integrare (
    constans VoragoMurus* m,
                   Murus* s)
{
    memcpy(s->status, m->murus->status, _cellulae(s));
    memset(s->gradus, ZEPHYRUM, _cellulae(s));
}

i32
vorago_murum_subruere (
    constans VoragoMurus* m,
                   Murus* s,
                     f32  x,
                     f32  z,
                     f32  radius)
{
    b32 mutatum = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < (i32)s->loci * MURI_STRATA; k++)
    {
        StereometriaVector p = m->fundamenta[k];
                       i32 c = (i32)muri_cellula(s, ZEPHYRUM,
                           (s32)(k / MURI_STRATA),
                           (s32)(k % MURI_STRATA));
                       i8 status;

        p.x     -= x;
        p.z     -= z;
        status  = (i8)(p.x * p.x + p.z * p.z < radius * radius
            ? MURI_NULLA : MURI_SEPULTA);
        /* quod redit nihil deicit */
        mutatum = mutatum || (s->status[c] == MURI_SEPULTA
            && status == MURI_NULLA);
        s->status[c] = status;
    }
    redde mutatum ? muri_sustinere(s) : ZEPHYRUM;
}

f32
vorago_muri_minimum (
    constans VoragoMurus* m)
{
    /* sex fundamenta simul: duo vicina, in stratis omnibus */
    f32 longe  = m->passus * 0.5f;
    f32 lateri = m->praecepta.crassitudo / (f32)MURI_STRATA;

    redde (f32)sqrt((f64)(longe * longe + lateri * lateri)) * LAXITAS;
}
