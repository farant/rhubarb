/* munia.c - vide munia.h */
#include "munia.h"
#include "fixus.h"
#include <string.h>

#define U                 MUNIA_UNITAS
#define RIVUS_SEDIS       131u
#define RIVUS_VESTIGII    137u
#define RIVUS_MANDATI     139u
#define MARGO             VI          /* a fine parietis */
#define INTERVALLUM       VI          /* inter partes */
#define A_IANUA           XII         /* transitus ad ianuam liber */
#define GRADUS_LOCI       IV          /* passus quaesitionis */
#define SEDES_PRAVA       (-0x40000000)
#define DIEI_MINUTA       1440


/* ==================================================
 * Genera
 * ================================================== */

#define MEDIA    MUNIA_LOCATIO_MEDIA
#define PARIES   MUNIA_LOCATIO_PARIES
#define HAERET   MUNIA_LOCATIO_HAERET

hic_manens constans MuniaDescriptio DESCRIPTIONES[MUNIA_GENERUM] = {
    {
        "well", MUNIA_SEDES_LIBERA,
        ZEPHYRUM, { 0, 0, 0, 0 },
        I, { MUNIA_RES_AQUA, 0, 0, 0 },
        II, {
            { MUNIA_AB_AREA, 40 * U, 1000 },
            { MUNIA_A_COMPITO, 16 * U, 500 },
            { 0, 0, 0 }, { 0, 0, 0 }
        },
        IV, {
            /* genus, locatio, ad, t, d, necessaria, viva, vis */
            { MUNIA_PARS_CAPUT_PUTEI, MEDIA, -I, 0, 0, VERUM, FALSUM,
                1024 },
            { MUNIA_PARS_HUMOR, HAERET, 0, 0, 40, FALSUM, FALSUM, 700 },
            { MUNIA_PARS_ALVEUS, HAERET, 0, -112, 0, FALSUM, FALSUM,
                1024 },
            { MUNIA_PARS_SITULA, HAERET, 0, 74, 52, FALSUM, FALSUM,
                1024 }
        },
        II, {
            /* munus, actio, instrumentum, pars, t, d, vultus, manus */
            { MUNIA_MUNUS_VICINUS, MUNIA_ACTIO_HAURIT,
                MUNIA_INSTRUMENTUM_SITULA, 0, 0, 34, 0, 112 },
            { MUNIA_MUNUS_VICINUS, MUNIA_ACTIO_STAT,
                MUNIA_INSTRUMENTUM_SITULA, 0, 104, 34, 0, 0 }
        }
    },
    {
        "bakery", MUNIA_SEDES_PARIES,
        III, { MUNIA_RES_FARINA, MUNIA_RES_LIGNA, MUNIA_RES_AQUA, 0 },
        II, { MUNIA_RES_PANIS, MUNIA_RES_CINIS, 0, 0 },
        III, {
            { MUNIA_AB_AREA, 60 * U, 1000 },
            { MUNIA_AB_AQUA, 60 * U, 400 },
            { MUNIA_A_COMPITO, 16 * U, 200 },
            { 0, 0, 0 }
        },
        IX, {
            { MUNIA_PARS_FURNUS, PARIES, -I, 0, 0, VERUM, FALSUM,
                1024 },
            { MUNIA_PARS_MENSA, PARIES, -I, 0, 0, VERUM, FALSUM, 1024 },
            { MUNIA_PARS_LIGNA, PARIES, 0, 0, 0, FALSUM, FALSUM, 800 },
            { MUNIA_PARS_SACCI, PARIES, 1, 0, 0, FALSUM, FALSUM, 700 },
            { MUNIA_PARS_FULIGO, HAERET, 0, 0, 0, FALSUM, FALSUM, 800 },
            { MUNIA_PARS_CINIS, HAERET, 0, 34, 26, FALSUM, FALSUM,
                600 },
            { MUNIA_PARS_PANES, HAERET, 1, 0, 0, FALSUM, VERUM, 900 },
            { MUNIA_PARS_SIGNUM, HAERET, 1, 0, 0, FALSUM, FALSUM,
                1024 },
            { MUNIA_PARS_FUMUS, HAERET, 0, 0, 0, FALSUM, VERUM, 700 }
        },
        III, {
            { MUNIA_MUNUS_PISTOR, MUNIA_ACTIO_COQUIT,
                MUNIA_INSTRUMENTUM_PALA, 0, 0, 36, 0, 72 },
            { MUNIA_MUNUS_PISTOR, MUNIA_ACTIO_VENDIT,
                MUNIA_INSTRUMENTUM_NULLUM, 1, 0, 0, I, 64 },
            { MUNIA_MUNUS_VICINUS, MUNIA_ACTIO_EMIT,
                MUNIA_INSTRUMENTUM_CORBIS, 1, 0, 32, 0, 64 }
        }
    },
    {
        /* prope portam, ubi iumenta et plaustra adveniunt; a foro
         * procul propter strepitum et ignem */
        "smithy", MUNIA_SEDES_PARIES,
        III, { MUNIA_RES_CARBO, MUNIA_RES_FERRUM, MUNIA_RES_AQUA, 0 },
        I, { MUNIA_RES_FERRAMENTA, 0, 0, 0 },
        III, {
            { MUNIA_A_PORTA, 60 * U, 1000 },
            { MUNIA_AB_AREA, 24 * U, -400 },
            { MUNIA_AB_AQUA, 60 * U, 200 },
            { 0, 0, 0 }
        },
        VIII, {
            { MUNIA_PARS_FORNAX, PARIES, -I, 0, 0, VERUM, FALSUM,
                1024 },
            { MUNIA_PARS_INCUS, PARIES, 0, 0, 0, VERUM, FALSUM, 1024 },
            { MUNIA_PARS_LACUS, PARIES, 1, 0, 0, FALSUM, FALSUM, 1024 },
            { MUNIA_PARS_CARBONES, PARIES, 0, 0, 0, FALSUM, FALSUM,
                700 },
            { MUNIA_PARS_ARMA, HAERET, 1, 0, 0, FALSUM, FALSUM, 800 },
            { MUNIA_PARS_SIGNUM, HAERET, 1, 0, 0, FALSUM, FALSUM,
                1024 },
            { MUNIA_PARS_FULIGO, HAERET, 0, 0, 0, FALSUM, FALSUM, 900 },
            { MUNIA_PARS_FUMUS, HAERET, 0, 0, 0, FALSUM, VERUM, 900 }
        },
        III, {
            { MUNIA_MUNUS_FABER, MUNIA_ACTIO_CALEFACIT,
                MUNIA_INSTRUMENTUM_FORCEPS, 0, 0, 24, 0, 64 },
            { MUNIA_MUNUS_FABER, MUNIA_ACTIO_TUNDIT,
                MUNIA_INSTRUMENTUM_MALLEUS, 1, 0, 24, 0, 56 },
            { MUNIA_MUNUS_VICINUS, MUNIA_ACTIO_EMIT,
                MUNIA_INSTRUMENTUM_CORBIS, 1, 0, 62, 0, 64 }
        }
    },
    {
        /* ubi homines sunt: iuxta forum, et viatoribus prope portam */
        "tavern", MUNIA_SEDES_PARIES,
        IV, { MUNIA_RES_VINUM, MUNIA_RES_PANIS, MUNIA_RES_AQUA,
            MUNIA_RES_LIGNA },
        I, { MUNIA_RES_CENA, 0, 0, 0 },
        III, {
            { MUNIA_AB_AREA, 60 * U, 900 },
            { MUNIA_A_PORTA, 60 * U, 300 },
            { MUNIA_A_COMPITO, 16 * U, 400 },
            { 0, 0, 0 }
        },
        VII, {
            { MUNIA_PARS_DOLIA, PARIES, -I, 0, 0, VERUM, FALSUM, 1024 },
            { MUNIA_PARS_MENSULA, PARIES, -I, 0, 0, VERUM, FALSUM,
                1024 },
            { MUNIA_PARS_MENSULA, PARIES, 1, 0, 0, FALSUM, FALSUM,
                1024 },
            { MUNIA_PARS_SIGNUM, HAERET, 0, 0, 0, FALSUM, FALSUM,
                1024 },
            { MUNIA_PARS_LUCERNA, HAERET, 1, 0, 0, FALSUM, FALSUM,
                1024 },
            { MUNIA_PARS_POCULA, HAERET, 1, 0, 0, FALSUM, VERUM, 800 },
            { MUNIA_PARS_POCULA, HAERET, 2, 0, 0, FALSUM, VERUM, 500 }
        },
        IV, {
            { MUNIA_MUNUS_CAUPO, MUNIA_ACTIO_MINISTRAT,
                MUNIA_INSTRUMENTUM_NULLUM, 0, 0, 30, 0, 40 },
            { MUNIA_MUNUS_VICINUS, MUNIA_ACTIO_SEDET,
                MUNIA_INSTRUMENTUM_NULLUM, 1, -40, 0,
                MUNIA_VULTUS_LATERI, 50 },
            { MUNIA_MUNUS_VICINUS, MUNIA_ACTIO_SEDET,
                MUNIA_INSTRUMENTUM_NULLUM, 1, 40, 0,
                MUNIA_VULTUS_LATERI, 50 },
            { MUNIA_MUNUS_VICINUS, MUNIA_ACTIO_SEDET,
                MUNIA_INSTRUMENTUM_NULLUM, 2, 40, 0,
                MUNIA_VULTUS_LATERI, 50 }
        }
    },
    {
        /* extra portam: faenum et animalia intra muros non cadunt.
         * Partes locis certis stant, in area 640 x 512 */
        "farmyard", MUNIA_SEDES_CHORS,
        I, { MUNIA_RES_AQUA, 0, 0, 0 },
        II, { MUNIA_RES_OVA, MUNIA_RES_LIGNA, 0, 0 },
        I, {
            { MUNIA_A_PORTA, 60 * U, 1000 },
            { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }
        },
        VII, {
            { MUNIA_PARS_SAEPES, MEDIA, -I, 320, 256, VERUM, FALSUM,
                1024 },
            { MUNIA_PARS_META, MEDIA, -I, 130, 150, VERUM, FALSUM,
                800 },
            { MUNIA_PARS_GALLINARIUM, MEDIA, -I, 520, 90, VERUM, FALSUM,
                1024 },
            { MUNIA_PARS_ALVEUS, MEDIA, -I, 320, 60, FALSUM, FALSUM,
                1024 },
            { MUNIA_PARS_LIGNA, MEDIA, -I, 410, 24, FALSUM, FALSUM,
                1024 },
            { MUNIA_PARS_FIMUS, MEDIA, -I, 560, 290, FALSUM, FALSUM,
                800 },
            { MUNIA_PARS_CARRUS, MEDIA, -I, 130, 400, FALSUM, FALSUM,
                1024 }
        },
        III, {
            { MUNIA_MUNUS_RUSTICUS, MUNIA_ACTIO_PASCIT,
                MUNIA_INSTRUMENTUM_CORBIS, 2, 0, 40, 0, 56 },
            { MUNIA_MUNUS_RUSTICUS, MUNIA_ACTIO_CUMULAT,
                MUNIA_INSTRUMENTUM_FURCA, 1, 40, 34, 0, 72 },
            { MUNIA_MUNUS_VICINUS, MUNIA_ACTIO_EMIT,
                MUNIA_INSTRUMENTUM_CORBIS, 2, -70, 70, 0, 56 }
        }
    }
};

hic_manens constans character* constans TITULI_RERUM[MUNIA_RERUM] = {
    "water", "firewood", "flour", "bread", "ash", "charcoal", "iron",
    "ironware", "wine", "meals", "eggs"
};

hic_manens constans character* constans TITULI_PARTIUM[MUNIA_PARTIUM] =
    {
    "well head", "trough", "bucket", "oven", "counter", "loaves",
        "sign",
    "woodpile", "sacks", "ash heap", "soot", "damp ground", "smoke",
    "forge", "anvil", "quenching tub", "charcoal heap", "tools",
    "barrels", "table with stools", "jug and cups", "lantern",
    "fence", "haystack", "hen house", "dung heap", "cart"
};

/* quomodo quaeque res feratur */
nomen structura {
    s32 instrumentum;
    s32 vices;
    s32 hora;           /* prima, minuta */
    s32 raritas;        /* una ex tot domibus rem cotidie petit */
    s32 actio;          /* quid ad fontem fiat */
} Vectura;

hic_manens constans Vectura VECTURAE[MUNIA_RERUM] = {
    { MUNIA_INSTRUMENTUM_SITULA, IV, 330, I, MUNIA_ACTIO_HAURIT },
    { MUNIA_INSTRUMENTUM_FASCIS, I, 420, I, MUNIA_ACTIO_EMIT },
    { MUNIA_INSTRUMENTUM_SACCUS, I, 480, I, MUNIA_ACTIO_EMIT },
    { MUNIA_INSTRUMENTUM_CORBIS, I, 420, I, MUNIA_ACTIO_EMIT },
    { MUNIA_INSTRUMENTUM_SITULA, I, 660, I, MUNIA_ACTIO_EMIT },
    { MUNIA_INSTRUMENTUM_SACCUS, I, 450, I, MUNIA_ACTIO_EMIT },
    { MUNIA_INSTRUMENTUM_SACCUS, I, 510, I, MUNIA_ACTIO_EMIT },
    { MUNIA_INSTRUMENTUM_CORBIS, I, 600, V, MUNIA_ACTIO_EMIT },
    { MUNIA_INSTRUMENTUM_NULLUM, I, 540, I, MUNIA_ACTIO_EMIT },
    { MUNIA_INSTRUMENTUM_NULLUM, I, 1080, III, MUNIA_ACTIO_SEDET },
    { MUNIA_INSTRUMENTUM_CORBIS, I, 540, IV, MUNIA_ACTIO_EMIT }
};

constans MuniaDescriptio*
munia_descriptio (
    s32 genus)
{
    redde genus < ZEPHYRUM || genus >= MUNIA_GENERUM ? NIHIL
        : &DESCRIPTIONES[genus];
}

constans character*
munia_rei_titulus (
    s32 res)
{
    redde res < ZEPHYRUM || res >= MUNIA_RERUM ? "?"
        : TITULI_RERUM[res];
}

constans character*
munia_partis_titulus (
    s32 pars)
{
    redde pars < ZEPHYRUM || pars >= MUNIA_PARTIUM ? "?"
        : TITULI_PARTIUM[pars];
}

interior s32
_absolutum (
    s32 v)
{
    redde v < ZEPHYRUM ? -v : v;
}

interior s32
_maior (
    s32 a,
    s32 b)
{
    redde a > b ? a : b;
}

interior s32
_minor (
    s32 a,
    s32 b)
{
    redde a < b ? a : b;
}

/* fortuita 0 .. summa - I */
interior s32
_sors (
    i32 semen,
    i32 rivus,
    i32 index,
    s32 summa)
{
    redde (s32)((s64)fixus_fortuitum(index, rivus, semen) * summa
        / FIXUS_UNUM);
}


/* ==================================================
 * Partes in sede
 * ================================================== */

interior b32
_vacat (
    constans MuniaPositura* p,
                       s32  numerus,
                       s32  t,
                       s32  semi)
{
    s32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (_absolutum(p[k].t - t) < p[k].semi + semi + INTERVALLUM)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* t vacuum ipsi 'petito' proximum; -I si nullum */
interior s32
_ad_parietem (
       constans MuniaSedes* s,
    constans MuniaPositura* p,
                       s32  numerus,
                       s32  semi,
                       s32  petitum)
{
    s32 optimum = -I;
    s32 t;

    per (t = semi + MARGO; t <= s->longitudo - semi - MARGO; t
         += GRADUS_LOCI)
    {
        b32 ad_ianuam = s->ianua[I] > s->ianua[ZEPHYRUM]
            && t + semi + A_IANUA > s->ianua[ZEPHYRUM]
            && t - semi - A_IANUA < s->ianua[I];

        si (   !ad_ianuam && _vacat(p, numerus, t, semi)
            && (optimum < ZEPHYRUM || _absolutum(t - petitum)
                   < _absolutum(optimum - petitum)))
        {
            optimum = t;
        }
    }
    redde optimum;
}

s32
munia_partes_disponere (
                      s32  genus,
      constans MuniaSedes* sedes,
      constans MuniaForma* formae,
                      i32  semen,
            MuniaPositura* exitus)
{
    constans MuniaDescriptio* g = munia_descriptio(genus);
    s32 locus[MUNIA_PARTES_MAXIMAE];    /* index in exitu; -I: deest */
    s32 numerus = ZEPHYRUM;
    s32 orbis;
    s32 k;

    si (!g || !sedes || !formae || !exitus || g->sedes != sedes->genus)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < g->partium; k++)
    {
        locus[k] = -I;
    }
    /* orbe primo quae spatium capiunt, altero quae haerent */
    per (orbis = ZEPHYRUM; orbis < II; orbis++)
    {
        per (k = ZEPHYRUM; k < g->partium; k++)
        {
             constans MuniaPars* q = &g->partes[k];
            constans MuniaForma* f = &formae[q->genus];
                  MuniaPositura  p;
                            b32  stat = VERUM;

            si ((q->locatio == HAERET) != (orbis == I))
            {
                perge;
            }
            memset(&p, ZEPHYRUM, magnitudo(p));
            p.genus        = q->genus;
            p.index        = k;
            p.semi         = f->semi;
            p.profunditas  = f->profunditas;
            p.altitudo     = f->altitudo;
            p.viva         = q->viva;
            p.semen        = semen * M + (i32)k;
            p.vis          = _minor(MUNIA_VIS, q->vis
                + (q->vis < MUNIA_VIS ? _sors(semen, RIVUS_VESTIGII,
                (i32)k, 400) - CC : ZEPHYRUM));
            commutatio (q->locatio)
            {
                casus MEDIA:
                    p.t   = q->t;
                    p.d   = q->d;
                    stat  = f->semi <= sedes->longitudo;
                    frange;
                casus PARIES:
                {
                    s32 petitum = q->ad >= ZEPHYRUM && locus[q->ad]
                        >= ZEPHYRUM ? exitus[locus[q->ad]].t
                        : (sedes->ianua[ZEPHYRUM] + sedes->ianua[I])
                        / II;

                    p.t   = _ad_parietem(sedes, exitus, numerus,
                        f->semi, petitum);
                    p.d   = f->profunditas / II;
                    stat  = p.t >= ZEPHYRUM
                        && f->profunditas <= sedes->profunditas
                        && f->altitudo <= sedes->altitudo;
                    frange;
                }
                ordinarius:
                    stat = locus[q->ad] >= ZEPHYRUM;
                    si (stat)
                    {
                        p.t = exitus[locus[q->ad]].t + q->t;
                        p.d = exitus[locus[q->ad]].d + q->d;
                    }
                    frange;
            }
            si (stat)
            {
                locus[k]           = numerus;
                exitus[numerus++]  = p;
            }
            alioquin si (q->necessaria)
            {
                redde ZEPHYRUM;
            }
        }
    }
    redde numerus;
}

vacuum
munia_ad_mundum (
    constans MuniaSedes* sedes,
                    s32  t,
                    s32  d,
                    s32* x,
                    s32* z)
{
    /* t crescit in dextram eius qui ex vico parietem spectat */
    *x = sedes->x + (sedes->d_z * t + sedes->d_x * d) / MUNIA_DIRECTIO;
    *z = sedes->z + (-sedes->d_x * t + sedes->d_z * d)
        / MUNIA_DIRECTIO;
}

interior vacuum
_stationes_ponere (
    constans MuniaSedes* s,
             MuniaLocus* l)
{
    constans MuniaDescriptio* g = munia_descriptio(l->genus);
                         s32  k;
                         s32  i;

    per (k = ZEPHYRUM; k < g->operum; k++)
    {
            constans MuniaOpus* q = &g->opera[k];
                   MuniaStatio* e =
                       &l->stationes[l->stationum];
        constans MuniaPositura* p = NIHIL;
                           s32  signum;

        per (i = ZEPHYRUM; i < l->partium; i++)
        {
            si (l->partes[i].index == q->pars)
            {
                p = &l->partes[i];
            }
        }
        si (!p)
        {
            perge;
        }
        /* venditor iuxta mensam, tergo ad parietem */
        si (q->vultus == MUNIA_VULTUS_VIAE)
        {
            s32 latus = p->t * II > s->longitudo ? -I : I;

            munia_ad_mundum(s, p->t + latus * (p->semi + XXX), XXXII,
                &e->x, &e->z);
        }
        alioquin si (q->vultus == MUNIA_VULTUS_LATERI)
        {
            munia_ad_mundum(s, p->t + q->t, p->d + q->d, &e->x, &e->z);
        }
        alioquin
        {
            munia_ad_mundum(s, p->t + q->t, p->d + p->profunditas / II
                + q->d, &e->x, &e->z);
        }
        signum  = q->vultus == MUNIA_VULTUS_VIAE ? I : -I;
        e->y    = s->y;
        e->d_x  = signum * s->d_x;
        e->d_z  = signum * s->d_z;
        si (q->vultus == MUNIA_VULTUS_LATERI)
        {
            /* t crescit per (d_z, -d_x) */
            signum = q->t > ZEPHYRUM ? -I : I;
            e->d_x = signum * s->d_z;
            e->d_z = -signum * s->d_x;
        }
        e->munus         = q->munus;
        e->actio         = q->actio;
        e->instrumentum  = q->instrumentum;
        e->manus         = q->manus;
        l->stationum++;
    }
}


/* ==================================================
 * Sedes et copiae
 * ================================================== */

nomen structura {
    constans MuniaPetitio* p;
                    Munia* m;
                      b32* occupatae;
} Opus;

interior s32
_aestimare (
    constans MuniaDescriptio* g,
         constans MuniaSedes* s)
{
    s32 summa = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < g->legum; k++)
    {
        constans MuniaLex* l = &g->leges[k];
        s32 d = _minor(s->distantiae[l->distantia], l->finis);

        summa += (s32)((s64)l->pondus * (l->finis - d) / l->finis);
    }
    redde summa;
}

/* index loci novi; -I si nulla sedes eum capit */
interior s32
_locum_ponere (
    Opus* o,
     s32  genus,
     b32  additus)
{
    constans MuniaDescriptio* g = munia_descriptio(genus);
               MuniaPositura  partes[MUNIA_PARTES_MAXIMAE];
                         s32  optima  = -I;
                         s32  valor   = SEDES_PRAVA;
                  MuniaLocus* l;
                         i32  semen;
                         s32  k;

    si (o->m->locorum >= MUNIA_LOCI_MAXIMI)
    {
        redde -I;
    }
    per (k = ZEPHYRUM; k < o->p->sedium; k++)
    {
        constans MuniaSedes* s = &o->p->sedes[k];
                        s32  v;

        si (o->occupatae[k] || s->genus != g->sedes)
        {
            perge;
        }
        v = _aestimare(g, s) + _sors(o->p->semen, RIVUS_SEDIS + (i32)
            genus, (i32)k, LXXX);
        si (   v > valor && munia_partes_disponere(genus, s,
            o->p->formae, o->p->semen, partes) > ZEPHYRUM)
        {
            valor   = v;
            optima  = k;
        }
    }
    si (optima < ZEPHYRUM)
    {
        o->m->negata[genus]++;
        redde -I;
    }
    o->occupatae[optima]  = VERUM;
    l                     = &o->m->loci[o->m->locorum];
    memset(l, ZEPHYRUM, magnitudo(*l));
    semen        = o->p->semen * M + (i32)optima;
    l->genus     = genus;
    l->sedes     = optima;
    l->additus   = additus;
    l->accensus  = VERUM;
    l->partium    = munia_partes_disponere(genus, &o->p->sedes[optima],
        o->p->formae, semen, l->partes);
    _stationes_ponere(&o->p->sedes[optima], l);
    redde o->m->locorum++;
}

interior b32
_dat (
    s32 genus,
    s32 res)
{
    constans MuniaDescriptio* g = munia_descriptio(genus);
                         s32  k;

    per (k = ZEPHYRUM; k < g->dantur; k++)
    {
        si (g->dat[k] == res)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* locus proximus qui rem dat; si nullus, novus; aliter foris */
interior s32
_fontem_petere (
    Opus* o,
     s32  res,
     s32  cui)
{
    constans MuniaSedes* s = cui >= ZEPHYRUM
        ? &o->p->sedes[o->m->loci[cui].sedes] : NIHIL;
    s64 minima   = ZEPHYRUM;
    s32 optimus  = -I;
    s32 k;

    per (k = ZEPHYRUM; k < o->m->locorum; k++)
    {
        constans MuniaSedes* q  = &o->p->sedes[o->m->loci[k].sedes];
                        s64  x   = s ? (s64)q->x
                            - s->x : ZEPHYRUM;
                        s64 z   = s ? (s64)q->z
                            - s->z : ZEPHYRUM;
                        s64 d   = x * x + z * z;

        si (   k != cui && _dat(o->m->loci[k].genus, res)
            && (optimus < ZEPHYRUM || d < minima))
        {
            optimus  = k;
            minima   = d;
        }
    }
    per (k = ZEPHYRUM; optimus < ZEPHYRUM && k < MUNIA_GENERUM; k++)
    {
        si (_dat(k, res) && o->m->negata[k] == ZEPHYRUM)
        {
            optimus = _locum_ponere(o, k, VERUM);
        }
    }
    redde optimus < ZEPHYRUM ? MUNIA_FORIS : optimus;
}

interior vacuum
_nectere (
    Opus* o,
     s32  res,
     s32  a,
     s32  ad)
{
    si (o->m->nexuum < MUNIA_NEXUS_MAXIMI)
    {
        MuniaNexus* n = &o->m->nexus[o->m->nexuum++];

        n->res    = res;
        n->a      = a;
        n->ad     = ad;
        n->fluit  = VERUM;
        si (a == MUNIA_FORIS)
        {
            o->m->aliunde[res] = VERUM;
        }
    }
}

/* maximum quod stat: omnes accensi vigent, deinde quibus copia deest
 * cadunt donec nihil mutatur */
interior s32
_vigorem_computare (
    Munia* m)
{
    b32 ante[MUNIA_LOCI_MAXIMI];
    b32 mutatum  = VERUM;
    s32 mutati   = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < m->locorum; k++)
    {
        ante[k]           = m->loci[k].viget;
        m->loci[k].viget  = m->loci[k].accensus;
    }
    dum (mutatum)
    {
        mutatum = FALSUM;
        per (k = ZEPHYRUM; k < m->nexuum; k++)
        {
            MuniaNexus* n = &m->nexus[k];

            n->fluit = n->a >= ZEPHYRUM ? m->loci[n->a].viget
                : m->aliunde[n->res];
            si (!n->fluit && n->ad >= ZEPHYRUM && m->loci[n->ad].viget)
            {
                m->loci[n->ad].viget  = FALSUM;
                mutatum               = VERUM;
            }
        }
    }
    per (k = ZEPHYRUM; k < m->locorum; k++)
    {
        mutati += ante[k] != m->loci[k].viget;
    }
    redde mutati;
}


/* ==================================================
 * Mandata
 * ================================================== */

/* statio loci ubi 'actio' fit; prima si nulla talis; -I extra locum */
interior s32
_stationem_petere (
    constans Munia* m,
               s32  locus,
               s32  actio)
{
    s32 k;

    si (locus < ZEPHYRUM || m->loci[locus].stationum == ZEPHYRUM)
    {
        redde -I;
    }
    per (k = ZEPHYRUM; k < m->loci[locus].stationum; k++)
    {
        si (m->loci[locus].stationes[k].actio == actio)
        {
            redde k;
        }
    }
    redde ZEPHYRUM;
}

interior vacuum
_mandare (
    Munia* m,
      s32  nexus,
      s32  munus,
      s32  domus)
{
    constans MuniaNexus* n = &m->nexus[nexus];
       constans Vectura* v = &VECTURAE[n->res];
          MuniaMandatum* e;

    si (m->mandatorum >= MUNIA_MANDATA_MAXIMA)
    {
        redde;
    }
    e                = &m->mandata[m->mandatorum];
    e->munus         = munus;
    e->res           = n->res;
    e->instrumentum  = v->instrumentum;
    e->nexus         = nexus;
    e->a             = n->a;
    e->a_statio      = _stationem_petere(m, n->a, v->actio);
    e->ad            = n->ad;
    e->ad_statio     = _stationem_petere(m, n->ad, MUNIA_ACTIO_COQUIT);
    e->domus         = domus;
    /* domus aliae mane, aliae serius */
    e->hora          = v->hora + _sors(m->semen, RIVUS_MANDATI,
        (i32)m->mandatorum, domus >= ZEPHYRUM ? 240 : XXX);
    e->vices         = domus >= ZEPHYRUM ? I : v->vices;
    m->mandatorum++;
}

interior vacuum
_mandata_scribere (
    Opus* o)
{
    Munia* m = o->m;
      s32  k;
      s32  i;

    per (k = ZEPHYRUM; k < m->nexuum; k++)
    {
        si (m->nexus[k].ad != MUNIA_DOMUS)
        {
            _mandare(m, k, m->nexus[k].a == MUNIA_FORIS
                || m->nexus[k].ad == MUNIA_FORIS ? MUNIA_MUNUS_VECTOR
                : MUNIA_MUNUS_PUER, -I);
        }
    }
    /* domus per vices: quaeque aquam, deinde panem petit */
    per (i = ZEPHYRUM; i < o->p->domuum; i++)
    {
        per (k = ZEPHYRUM; k < m->nexuum; k++)
        {
            si (   m->nexus[k].ad                        == MUNIA_DOMUS
                && m->nexus[k].a                         != MUNIA_FORIS
                && i % VECTURAE[m->nexus[k].res].raritas == ZEPHYRUM)
            {
                _mandare(m, k, MUNIA_MUNUS_VICINUS, i);
            }
        }
    }
}


/* ==================================================
 * Publica
 * ================================================== */

Munia*
munia_struere (
                  Piscina* piscina,
    constans MuniaPetitio* petitio)
{
    Opus o;
     s32 k;
     s32 i;

    si (   !piscina || !petitio || !petitio->formae
        || petitio->sedium < ZEPHYRUM
        || (petitio->sedium > ZEPHYRUM && !petitio->sedes))
    {
        redde NIHIL;
    }
    o.p = petitio;
    o.m = (Munia*)piscina_conari_allocare(piscina, magnitudo(Munia));
    o.occupatae = (b32*)piscina_conari_allocare(piscina,
        (memoriae_index)(petitio->sedium + I) * magnitudo(b32));
    si (!o.m || !o.occupatae)
    {
        redde NIHIL;
    }
    memset(o.m, ZEPHYRUM, magnitudo(Munia));
    memset(o.occupatae, ZEPHYRUM, (memoriae_index)(petitio->sedium + I)
        * magnitudo(b32));
    o.m->semen  = petitio->semen;
    o.m->loci   = (MuniaLocus*)piscina_conari_allocare(piscina,
        MUNIA_LOCI_MAXIMI * magnitudo(MuniaLocus));
    o.m->nexus  = (MuniaNexus*)piscina_conari_allocare(piscina,
        MUNIA_NEXUS_MAXIMI * magnitudo(MuniaNexus));
    o.m->mandata = (MuniaMandatum*)piscina_conari_allocare(piscina,
        MUNIA_MANDATA_MAXIMA * magnitudo(MuniaMandatum));
    si (!o.m->loci || !o.m->nexus || !o.m->mandata)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < MUNIA_GENERUM; k++)
    {
        per (i = ZEPHYRUM; i < petitio->copia[k]; i++)
        {
            (vacuum)_locum_ponere(&o, k, FALSUM);
        }
    }
    /* loci additi in fine huius ordinis ipsi copias poscunt */
    per (k = ZEPHYRUM; k < o.m->locorum; k++)
    {
        constans MuniaDescriptio* g = munia_descriptio(
            o.m->loci[k].genus);

        per (i = ZEPHYRUM; i < g->poscuntur; i++)
        {
            _nectere(&o, g->poscit[i], _fontem_petere(&o, g->poscit[i],
                k), k);
        }
    }
    si (petitio->domuum > ZEPHYRUM)
    {
        hic_manens constans s32 DOMI[V] = { MUNIA_RES_AQUA,
            MUNIA_RES_PANIS, MUNIA_RES_FERRAMENTA,
            MUNIA_RES_CENA, MUNIA_RES_OVA };

        per (i = ZEPHYRUM; i < V; i++)
        {
            s32 fons = MUNIA_FORIS;

            per (k = ZEPHYRUM; k < o.m->locorum; k++)
            {
                si (   fons == MUNIA_FORIS && _dat(o.m->loci[k].genus,
                    DOMI[i]))
                {
                    fons = k;
                }
            }
            _nectere(&o, DOMI[i], fons, MUNIA_DOMUS);
        }
    }
    (vacuum)_vigorem_computare(o.m);
    _mandata_scribere(&o);
    redde o.m;
}

s32
munia_accendere (
    Munia* m,
      s32  locus,
      b32  accensus)
{
    si (!m || locus < ZEPHYRUM || locus >= m->locorum)
    {
        redde ZEPHYRUM;
    }
    m->loci[locus].accensus = accensus ? VERUM : FALSUM;
    redde _vigorem_computare(m);
}

s32
munia_aliunde (
    Munia* m,
      s32  res,
      b32  venit)
{
    si (!m || res < ZEPHYRUM || res >= MUNIA_RERUM)
    {
        redde ZEPHYRUM;
    }
    m->aliunde[res] = venit ? VERUM : FALSUM;
    redde _vigorem_computare(m);
}

b32
munia_pars_apparet (
       constans MuniaLocus* locus,
    constans MuniaPositura* pars)
{
    redde locus && pars && (locus->viget || !pars->viva);
}

b32
munia_mandatum_instat (
            constans Munia* m,
    constans MuniaMandatum* mandatum,
                       s32  ab_hora,
                       s32  ad_horam)
{
    s32 k;

    si (   !m || !mandatum || mandatum->nexus < ZEPHYRUM
        || mandatum->nexus >= m->nexuum
        || !m->nexus[mandatum->nexus].fluit)
    {
        redde FALSUM;
    }
    /* vices per horas lucis aequaliter */
    per (k = ZEPHYRUM; k < mandatum->vices; k++)
    {
        s32 hora = (mandatum->hora + k * 720 / mandatum->vices)
            % DIEI_MINUTA;

        si (hora >= ab_hora && hora < ad_horam)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Horae
 * ================================================== */

nomen structura {
    s32 ab;
    s32 ad;
    s32 vis;          /* ignis; laboris: nihil refert */
} Spatium;

#define SPATIA_DIEI       II
#define HORA(h, m)        ((h) * 60 + (m))
/* minuta quibus ignis crescit, et post finem decrescit */
#define IGNIS_ORTUS       20
#define IGNIS_OCCASUS     40

#define RIVUS_FOCI        97u

hic_manens constans Spatium LABORES[MUNIA_GENERUM][SPATIA_DIEI] = {
    { { HORA(6, 0), HORA(20, 0), 0 }, { 0, 0, 0 } },      /* puteus */
    { { HORA(4, 0), HORA(13, 0), 0 }, { 0, 0, 0 } },      /* pistrinum */
    { { HORA(7, 0), HORA(12, 0), 0 },
        { HORA(13, 30), HORA(18, 0), 0 } },               /* ferraria */
    { { HORA(10, 30), HORA(14, 30), 0 },
        { HORA(17, 0), HORA(23, 0), 0 } },                /* taberna */
    { { HORA(6, 0), HORA(19, 0), 0 }, { 0, 0, 0 } }       /* chors */
};

/* pistor ante lucem accendit, ut mane panis adsit */
hic_manens constans Spatium IGNES[MUNIA_GENERUM][SPATIA_DIEI] = {
    { { 0, 0, 0 }, { 0, 0, 0 } },
    { { HORA(3, 0), HORA(9, 30), 1024 }, { 0, 0, 0 } },
    { { HORA(7, 0), HORA(12, 0), 1024 },
        { HORA(13, 30), HORA(18, 0), 1024 } },
    { { HORA(10, 30), HORA(14, 0), 700 },
        { HORA(17, 0), HORA(22, 0), 900 } },
    { { 0, 0, 0 }, { 0, 0, 0 } }
};

interior s32
_minuta (
    s32 hora)
{
    hora %= DIEI_MINUTA;
    redde hora < ZEPHYRUM ? hora + DIEI_MINUTA : hora;
}

interior s32
_ardor (
    s32 ab,
    s32 ad,
    s32 vis,
    s32 hora)
{
    si (vis <= ZEPHYRUM || hora < ab || hora >= ad + IGNIS_OCCASUS)
    {
        redde ZEPHYRUM;
    }
    si (hora >= ad)
    {
        redde vis * (ad + IGNIS_OCCASUS - hora) / IGNIS_OCCASUS;
    }
    redde hora - ab < IGNIS_ORTUS ? vis * (hora - ab + I) / IGNIS_ORTUS
        : vis;
}

b32
munia_laborat (
    s32 genus,
    s32 hora)
{
    s32 k;

    si (genus < ZEPHYRUM || genus >= MUNIA_GENERUM)
    {
        redde FALSUM;
    }
    hora = _minuta(hora);
    per (k = ZEPHYRUM; k < SPATIA_DIEI; k++)
    {
        si (hora >= LABORES[genus][k].ab && hora < LABORES[genus][k].ad)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
munia_ignem_habet (
    s32 genus)
{
    redde genus >= ZEPHYRUM && genus < MUNIA_GENERUM
        && IGNES[genus][ZEPHYRUM].vis > ZEPHYRUM;
}

s32
munia_ignis (
    constans MuniaLocus* locus,
                    s32  hora)
{
    s32 vis = ZEPHYRUM;
    s32 k;

    si (!locus || !locus->viget || !munia_ignem_habet(locus->genus))
    {
        redde ZEPHYRUM;
    }
    hora = _minuta(hora);
    per (k = ZEPHYRUM; k < SPATIA_DIEI; k++)
    {
        constans Spatium* q = &IGNES[locus->genus][k];

        vis = _maior(vis, _ardor(q->ab, q->ad, q->vis, hora));
    }
    redde vis;
}

s32
munia_focus (
    i32 semen,
    s32 hora)
{
    s32 vesper = HORA(16, 30) + _sors(semen, RIVUS_FOCI, ZEPHYRUM,
        120);
    s32 meridies  = HORA(11, 0) + _sors(semen, RIVUS_FOCI, I, 60);
    s32 mane      = HORA(5, 45) + _sors(semen, RIVUS_FOCI, II, 60);
    s32 vis;

    hora  = _minuta(hora);
    vis   = _ardor(vesper, vesper + 150 + _sors(semen, RIVUS_FOCI, III,
        90), 700 + _sors(semen, RIVUS_FOCI, IV, 324), hora);
    si (_sors(semen, RIVUS_FOCI, V, C) < 45)
    {
        vis = _maior(vis, _ardor(meridies, meridies + 75, 500, hora));
    }
    si (_sors(semen, RIVUS_FOCI, VI, C) < 30)
    {
        vis = _maior(vis, _ardor(mane, mane + 50, 400, hora));
    }
    redde vis;
}
