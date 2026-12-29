/* harena_circus_campus.c - vide harena_circus_campus.h */

#include "harena_circus_campus.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define PUNCTA            XII
#define TURBATIO          2.5f        /* puncta paulum moventur */
#define RECTA             0.013f      /* curvatura infra quam recta */
#define PAENE_RECTA       0.021f      /* si recta vera deest */
#define ARTA              0.024f      /* supra quam curva vera */
#define RECTA_MINIMA      15.0f
#define INITIUM_POST      34.0f       /* linea initii libera manet */
#define INITIUM_ANTE      26.0f
#define SALTUS_ASCENSUS   9.0f
#define SALTUS_ALTITUDO   1.35f
#define SALTUS_HIATUS     5.0f
#define SALTUS_CUSTODIA   70.0f       /* post labrum muri: impulsus in
                                       * curvam sequentem fert */
#define CURVA_CUSTODITA   0.028f      /* artior sine muro iniqua est */
#define LAMINAE_CUSTODIA  50.0f
#define SALTUS_SPATIUM    27.0f       /* recta quam saltus poscit */
#define TRACTUS_MAXIMI    XXIV

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    b32 praeceps;
} Punctum;

/* linea initii ad punctum primum, directio ad secundum. Dextrorsum
 * aut sinistrorsum: speculum utrumque dat */
hic_manens constans Punctum FORMAE[HARENA_CIRCI_FORMAE][PUNCTA] = {
    {   /* OCTO: via se ipsam ponte transit */
        { 0.0f, 0.0f, 0.0f, FALSUM },
        { 36.0f, 0.0f, 36.0f, FALSUM },
        { 76.0f, 2.0f, 38.0f, FALSUM },
        { 97.0f, 4.0f, 0.0f, FALSUM },
        { 76.0f, 6.5f, -38.0f, VERUM },
        { 36.0f, 8.0f, -36.0f, VERUM },
        { 0.0f, 8.0f, 0.0f, VERUM },
        { -36.0f, 6.5f, 36.0f, FALSUM },
        { -76.0f, 4.0f, 38.0f, FALSUM },
        { -97.0f, 2.0f, 0.0f, FALSUM },
        { -76.0f, 0.0f, -38.0f, FALSUM },
        { -36.0f, 0.0f, -36.0f, FALSUM }
    },
    {   /* SINUS: duo litora et angustiae mediae */
        { 0.0f, 0.0f, 0.0f, FALSUM },
        { 0.0f, 0.0f, 45.0f, FALSUM },
        { 12.0f, 2.0f, 86.0f, FALSUM },
        { 48.0f, 5.0f, 104.0f, VERUM },
        { 82.0f, 7.0f, 84.0f, VERUM },
        { 80.0f, 6.0f, 44.0f, FALSUM },
        { 58.0f, 4.0f, 12.0f, FALSUM },
        { 84.0f, 5.0f, -18.0f, FALSUM },
        { 112.0f, 7.0f, -50.0f, VERUM },
        { 88.0f, 6.0f, -86.0f, VERUM },
        { 42.0f, 3.0f, -88.0f, FALSUM },
        { 5.0f, 0.0f, -48.0f, FALSUM }
    },
    {   /* COLLIS: longus ascensus, descensus velox */
        { 0.0f, 0.0f, 0.0f, FALSUM },
        { 0.0f, 0.0f, 48.0f, FALSUM },
        { 26.0f, 3.0f, 86.0f, FALSUM },
        { 70.0f, 6.0f, 92.0f, FALSUM },
        { 98.0f, 9.0f, 58.0f, VERUM },
        { 80.0f, 11.0f, 18.0f, VERUM },
        { 66.0f, 11.0f, -20.0f, VERUM },
        { 92.0f, 9.0f, -56.0f, FALSUM },
        { 76.0f, 6.0f, -98.0f, FALSUM },
        { 32.0f, 3.0f, -106.0f, FALSUM },
        { -6.0f, 1.0f, -84.0f, FALSUM },
        { -8.0f, 0.0f, -42.0f, FALSUM }
    }
};

/* pars viae sine curva */
nomen structura {
    f32 s;
    f32 longitudo;
} Recta;

interior f32
_abs (
    f32 x)
{
    redde x < 0.0f ? -x : x;
}

/* distantia in circulo, utrimque */
interior f32
_distantia (
    constans Curriculum* via,
                    f32  a,
                    f32  b)
{
    f32 d = curriculi_circulus(via, a - b);

    redde d > via->longitudo * 0.5f ? via->longitudo - d : d;
}

interior b32
_viam_struere (
    HarenaCircusCampus* c,
                  Sors* sors,
               Piscina* piscina)
{
    CurriculiPunctum  puncta[PUNCTA];
    constans Punctum* f;
                 f32  speculum;
                 f32  mensura;
                 f32  ante_x;
                 f32  ante_z;
                 f32  post_x;
                 f32  post_z;
                 f32  q;
                 i32  k;
                 i32  a;
                 i32  b;

    c->forma  = sors_intra(sors, HARENA_CIRCI_FORMAE);
    speculum  = sors_casu(sors, I, II) ? -1.0f : 1.0f;
    mensura   = 1.0f + 0.08f * sors_f32(sors);
    memset(puncta, ZEPHYRUM, magnitudo(puncta));
    per (k = ZEPHYRUM; k < PUNCTA; k++)
    {
        f            = &FORMAE[c->forma][k];
        puncta[k].x  = f->x;
        puncta[k].z  = f->z;
        si (k > I && k + I < PUNCTA && c->forma != ZEPHYRUM)
        {
            /* octo immota manet, ne pons a via decidat */
            puncta[k].x += (sors_f32(sors) * 2.0f - 1.0f) * TURBATIO;
            puncta[k].z += (sors_f32(sors) * 2.0f - 1.0f) * TURBATIO;
        }
        puncta[k].x         *= mensura * speculum;
        puncta[k].z         *= mensura;
        puncta[k].y         = f->y;
        puncta[k].dimidium  = 6.0f + sors_f32(sors) * 1.2f;
        puncta[k].limbus    = f->praeceps ? 0.8f : 1.6f;
        puncta[k].sinistra  = f->praeceps ? CURRICULI_PRAECEPS
            : CURRICULI_MURUS;
        puncta[k].dextra    = puncta[k].sinistra;
    }
    puncta[ZEPHYRUM].dimidium  = 7.2f;
    puncta[I].dimidium         = 7.0f;
    per (k = ZEPHYRUM; k < PUNCTA; k++)
    {
        /* latus exterius curvae attollitur */
        a       = (k + PUNCTA - I) % PUNCTA;
        b       = (k + I) % PUNCTA;
        ante_x  = puncta[k].x - puncta[a].x;
        ante_z  = puncta[k].z - puncta[a].z;
        post_x  = puncta[b].x - puncta[k].x;
        post_z  = puncta[b].z - puncta[k].z;
        q   = (f32)sqrt((f64)((ante_x * ante_x + ante_z * ante_z)
            * (post_x * post_x + post_z * post_z)));
        /* dextra directionis a est (-ante_z, ante_x) */
        q = (post_x * -ante_z + post_z * ante_x) / q;
        puncta[k].transversum = -0.13f * q;
    }
    redde curriculum_struere(&c->via, puncta, PUNCTA, piscina);
}

/* rectae omnes, longissima prima; linea initii excluditur */
interior i32
_rectas_quaerere (
    constans Curriculum* via,
                    f32  limes,         /* curvatura summa */
                  Recta* rectae)
{
      i32 numerus  = ZEPHYRUM;
      i32 k;
      i32 j;
      i32 initium  = ZEPHYRUM;
      b32 intus    = FALSUM;
      b32 recta;
      f32 s;
      f32 longitudo;
    Recta r;

    per (k = ZEPHYRUM; k <= via->numerus; k++)
    {
        s      = (f32)k * via->gradus;
        recta  = k < via->numerus && s > INITIUM_POST
            && s < via->longitudo - INITIUM_ANTE
            && _abs(via->exempla[k].curvatura) < limes;
        si (recta && !intus)
        {
            initium = k;
        }
        si (!recta && intus)
        {
            longitudo = (f32)(k - initium) * via->gradus;
            si (longitudo >= RECTA_MINIMA && numerus < TRACTUS_MAXIMI)
            {
                r.s          = (f32)initium * via->gradus;
                r.longitudo  = longitudo;
                per (j = numerus; j > ZEPHYRUM
                    && rectae[j - I].longitudo < longitudo; j--)
                {
                    rectae[j] = rectae[j - I];
                }
                rectae[j] = r;
                numerus++;
            }
        }
        intus = recta;
    }
    redde numerus;
}

interior vacuum
_glandem_addere (
    HarenaCircusCampus* c,
                   f32  s,
                   f32  latus,
                   f32  supra)
{
    StereometriaVector p;

    si (c->glandium >= HARENA_CIRCI_GLANDES)
    {
        redde;
    }
    curriculum_ad(&c->via, s, latus, NIHIL, &p);
    p.y                        += supra;
    c->glandes[c->glandium++]  = p;
}

/* ubi vehicula celerrima volant, orae praecipites non sunt */
interior vacuum
_muros_ponere (
    Curriculum* via,
           f32  s,
           f32  longitudo)
{
    i32 e = (i32)(curriculi_circulus(via, s) / via->gradus);
    i32 n = (i32)(longitudo / via->gradus);
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        via->exempla[(e + k) % via->numerus].sinistra = CURRICULI_MURUS;
        via->exempla[(e + k) % via->numerus].dextra = CURRICULI_MURUS;
    }
}

interior vacuum
_saltus_ponere (
    HarenaCircusCampus* c,
        constans Recta* rectae,
                   i32  rectarum,
                   s32  profunditas)
{
    f32 labrum;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < rectarum && c->saltuum < HARENA_CIRCI_SALTUS;
        k++)
    {
        si (rectae[k].longitudo < SALTUS_SPATIUM
            - (f32)c->saltuum * 4.0f)
        {
            perge;
        }
        labrum = rectae[k].s + rectae[k].longitudo * 0.45f;
        si (labrum < rectae[k].s + SALTUS_ASCENSUS)
        {
            labrum = rectae[k].s + SALTUS_ASCENSUS;
        }
        curriculum_salientem_ponere(&c->via, labrum, SALTUS_ASCENSUS,
            SALTUS_ALTITUDO, profunditas > X || c->saltuum == ZEPHYRUM
            ? SALTUS_HIATUS : 0.0f);
        _muros_ponere(&c->via, labrum + 8.0f, SALTUS_CUSTODIA);
        /* lamina ante saltum: hiatus semper superatur */
        (vacuum)curriculum_laminam_addere(&c->via, labrum - 16.0f, 0.0f,
            4.0f, 2.6f, VEHICULI_SOLUM_IMPULSUS);
        per (j = ZEPHYRUM; j < III; j++)
        {
            _glandem_addere(c, labrum + 5.0f + (f32)j * 3.0f, 0.0f,
                2.1f);
        }
        c->saltus[c->saltuum++] = labrum;
    }
}

/* glandes in interiore curvarum, laminae ubi curva desinit */
interior vacuum
_curvas_ornare (
    HarenaCircusCampus* c)
{
    Curriculum* via      = &c->via;
           f32  proxima  = 0.0f;
           f32  s;
           f32  k_media = 0.0f;
           f32  tractus = 0.0f;
           f32  latus;
           i32  laminarum  = ZEPHYRUM;
           i32  k;
           b32  arta;

    per (k = ZEPHYRUM; k < via->numerus; k++)
    {
        s     = (f32)k * via->gradus;
        arta  = _abs(via->exempla[k].curvatura) > ARTA;
        si (arta)
        {
            tractus += via->gradus;
            k_media = via->exempla[k].curvatura;
            si (tractus > 6.0f && s >= proxima)
            {
                latus = via->exempla[k].dimidium * 0.5f;
                _glandem_addere(c, s, k_media > 0.0f ? latus : -latus,
                    0.7f);
                proxima = s + 3.6f;
                /* quinque, deinde intervallum */
                si (c->glandium % V == ZEPHYRUM)
                {
                    proxima = s + 22.0f;
                }
            }
            perge;
        }
        si (   tractus > 24.0f && laminarum < III
            && s < via->longitudo - INITIUM_ANTE)
        {
            (vacuum)curriculum_laminam_addere(via, s + 2.0f,
                k_media > 0.0f ? -2.6f : 2.6f, 4.0f, 1.7f,
                VEHICULI_SOLUM_IMPULSUS);
            _muros_ponere(via, s, LAMINAE_CUSTODIA);
            laminarum++;
        }
        si (_abs(via->exempla[k].curvatura) < RECTA)
        {
            tractus = 0.0f;
        }
    }
}

interior vacuum
_limaces_ponere (
    HarenaCircusCampus* c,
                  Sors* sors,
                   s32  profunditas)
{
    HarenaCircusLimax* l;
                  f32  s;
                  b32  libera;
                  i32  conatus;
                  i32  k;
                  i32  quot = profunditas > XX ? III : profunditas > X
                      ? II : I;

    per (conatus = ZEPHYRUM; conatus < LX
        && c->limacum < quot; conatus++)
    {
        s       = INITIUM_POST + 20.0f + sors_f32(sors)
            * (c->via.longitudo - 100.0f);
        libera  = !c->via.exempla[(i32)(s / c->via.gradus)
            % c->via.numerus].hiatus;
        per (k = ZEPHYRUM; k < c->saltuum; k++)
        {
            libera = libera && _distantia(&c->via, s, c->saltus[k])
                > 32.0f;
        }
        per (k = ZEPHYRUM; k < c->limacum; k++)
        {
            libera = libera && _distantia(&c->via, s, c->limaces[k].s)
                > 60.0f;
        }
        si (!libera)
        {
            perge;
        }
        l             = &c->limaces[c->limacum++];
        l->s          = s;
        l->amplitudo  = 4.6f;
        l->phasis     = sors_f32(sors);
        l->celeritas  = 0.13f + 0.05f * sors_f32(sors);
    }
}

b32
harena_circus_campum_generare (
    HarenaCircusCampus* c,
                   i64  semen,
                   s32  profunditas,
               Piscina* piscina)
{
      Sors sors;
Curriculum via;
     Recta rectae[TRACTUS_MAXIMI + I];
       i32 rectarum;
       i32 k;

    via  = c->via;                    /* memoriam suam servat */
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->via = via;
    sors_seminare(&sors, semen, (i64)profunditas * XCVII + LXXI);
    si (!_viam_struere(c, &sors, piscina))
    {
        redde FALSUM;
    }
    rectarum = _rectas_quaerere(&c->via, RECTA, rectae);
    _saltus_ponere(c, rectae, rectarum, profunditas);
    si (c->saltuum == ZEPHYRUM)
    {
        rectarum = _rectas_quaerere(&c->via, PAENE_RECTA, rectae);
        _saltus_ponere(c, rectae, rectarum, profunditas);
    }
    _curvas_ornare(c);
    per (k = ZEPHYRUM; k < c->via.numerus; k++)
    {
        si (_abs(c->via.exempla[k].curvatura) > CURVA_CUSTODITA)
        {
            _muros_ponere(&c->via, (f32)k * c->via.gradus - 6.0f,
                20.0f);
        }
    }
    _limaces_ponere(c, &sors, profunditas);
    c->imum = c->via.exempla[ZEPHYRUM].y;
    per (k = ZEPHYRUM; k < c->via.numerus; k++)
    {
        si (c->via.exempla[k].y < c->imum)
        {
            c->imum = c->via.exempla[k].y;
        }
    }
    redde VERUM;
}

vacuum
harena_circus_limacem_locare (
    constans HarenaCircusCampus* c,
                            i32  k,
                            f32  t,
             StereometriaVector* locus,
             StereometriaVector* ante,
                            f32* latus)
{
    constans HarenaCircusLimax* l = &c->limaces[k];
                CurriculiLocus  q;
                           f32  u       = l->phasis + t * l->celeritas;
                           f32  signum  = 1.0f;

    u -= (f32)(i32)u;                 /* tempus numquam negativum */
    u *= 2.0f;
    si (u > 1.0f)
    {
        u       = 2.0f - u;
        signum  = -1.0f;
    }
    u       = u * u * (3.0f - 2.0f * u) * 2.0f - 1.0f;
    *latus  = u * l->amplitudo;
    curriculum_ad(&c->via, l->s, *latus, &q, locus);
    ante->x = q.dextra_x * signum;
    ante->y = 0.0f;
    ante->z = q.dextra_z * signum;
}

vacuum
harena_circi_chartam_legere (
    constans HarenaCircusCampus* c,
                            f32  x,
                            f32  z,
                            f32* u,
                            f32* v)
{
    constans Curriculum* via = &c->via;
                    f32  a_x = x;
                    f32  b_x = x;
                    f32  a_z = z;
                    f32  b_z = z;
                    f32  latus;
                    i32  k;

    per (k = ZEPHYRUM; k < via->numerus; k += IV)
    {
        constans CurriculiExemplum* e = &via->exempla[k];

        a_x = k == ZEPHYRUM || e->x < a_x ? e->x : a_x;
        b_x = k == ZEPHYRUM || e->x > b_x ? e->x : b_x;
        a_z = k == ZEPHYRUM || e->z < a_z ? e->z : a_z;
        b_z = k == ZEPHYRUM || e->z > b_z ? e->z : b_z;
    }
    latus  = b_x - a_x > b_z - a_z ? b_x - a_x : b_z - a_z;
    /* +z sursum in charta, +x sinistrorsum (dextra viae -x est) */
    *u = 0.5f - (x - (a_x + b_x) * 0.5f) / latus;
    *v = 0.5f - (z - (a_z + b_z) * 0.5f) / latus;
}
