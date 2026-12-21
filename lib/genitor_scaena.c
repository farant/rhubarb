/* genitor_scaena.c - scaena probationis: vide genitor_scaena.h */
#include "genitor_scaena.h"
#include "statua_structor.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define DUO_PI             6.2831853f
#define CONATUS_SPARSIONIS XL       /* per rem */
#define SOLIDI_ALTITUDO    8.0f     /* supra humum: non transilitur */
#define RIVUS_HUMI         XI
#define RIVUS_DISPERSIONIS  LXXI
#define RIVUS_SPARSIONIS   XII

/* colores humi (sRGB) per tempus: ver, aestas, autumnus, hiems */
hic_manens constans f32 HUMUS_CLARA[IV][III] = {
    { 126.0f, 170.0f, 84.0f },  { 104.0f, 150.0f, 76.0f },
    { 150.0f, 144.0f, 78.0f },  { 232.0f, 236.0f, 240.0f }
};
hic_manens constans f32 HUMUS_OBSCURA[IV][III] = {
    { 121.0f, 165.0f, 81.0f },  { 99.0f, 145.0f, 73.0f },
    { 145.0f, 138.0f, 75.0f },  { 224.0f, 230.0f, 237.0f }
};

nomen structura {
                constans Statua* statua;
    constans StereometriaMatrix* matrices;
         constans StatuaSphaera* sphaerae;
} Forma;

nomen structura {
        constans Forma* forma;
    StereometriaMatrix  locatio;
                   f32  x;
                   f32  z;
} Res;

structura GenitorScaena {
        Piscina* piscina;
            f32  latus;
            f32  tumuli;
            f32  phases[VI];
            i32  facies;       /* per latus */
         Statua* humus;
          Forma  humi_forma;
    MundusSolum  solum;
          Forma  formae[GENITOR_SCAENA_REGULAE_MAXIMAE
                     * GENITOR_SCAENA_FORMAE_MAXIMAE];
            i32 formarum;
            Res res[GENITOR_SCAENA_RES_MAXIMAE];
            i32 rerum;
};

interior f32
_inter (
    Sors* sors,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(sors);
}

/* tumuli: summa undarum lenium; in angulis facierum rogatur */
interior f32
_tumulus (
    constans GenitorScaena* s,
                       f32  x,
                       f32  z)
{
    redde s->tumuli * (
          0.50f * (f32)sin((f64)(x * 0.11f + s->phases[ZEPHYRUM]))
            * (f32)cos((f64)(z * 0.09f + s->phases[I]))
        + 0.30f * (f32)sin((f64)(x * 0.05f + z * 0.07f
            + s->phases[II]))
        + 0.20f * (f32)sin((f64)(z * 0.21f + s->phases[III]))
            * (f32)sin((f64)(x * 0.17f + s->phases[IV])));
}

/* angulus faciei (i, k) in mundo */
interior StereometriaVector
_angulus (
    constans GenitorScaena* s,
                       i32  i,
                       i32  k)
{
    f32 x = -s->latus * 0.5f + (f32)i * GENITOR_SCAENA_FACIES;
    f32 z = -s->latus * 0.5f + (f32)k * GENITOR_SCAENA_FACIES;

    redde stereometria_vector(x, _tumulus(s, x, z), z);
}

f32
genitor_scaena_altitudo (
    constans GenitorScaena* s,
                       f32  x,
                       f32  z)
{
    StereometriaVector a;
    StereometriaVector b;
    StereometriaVector c;
    StereometriaVector d;
                   f32 u;
                   f32 v;
                   s32 i;
                   s32 k;

    si (!s)
    {
        redde 0.0f;
    }
    u = (x + s->latus * 0.5f) / GENITOR_SCAENA_FACIES;
    v = (z + s->latus * 0.5f) / GENITOR_SCAENA_FACIES;
    i = (s32)floor((f64)u);
    k = (s32)floor((f64)v);
    si (   i < ZEPHYRUM || k < ZEPHYRUM || i >= (s32)s->facies
        || k >= (s32)s->facies)
    {
        redde 0.0f;
    }
    u -= (f32)i;
    v -= (f32)k;
    a = _angulus(s, (i32)i, (i32)k);
    b = _angulus(s, (i32)i + I, (i32)k);
    c = _angulus(s, (i32)i + I, (i32)k + I);
    d = _angulus(s, (i32)i, (i32)k + I);
    /* facies in duo triangula secta: a b c et a c d (ut pingitur) */
    si (u >= v)
    {
        redde a.y + (b.y - a.y) * u + (c.y - b.y) * v;
    }
    redde a.y + (c.y - d.y) * u + (d.y - a.y) * v;
}

interior vacuum
_colorem_miscere (
    constans f32  colores[IV][III],
    constans f32* pondera,
             f32* exitus)
{
    i32 k;
    i32 c;

    per (c = ZEPHYRUM; c < III; c++)
    {
        exitus[c] = 0.0f;
        per (k = ZEPHYRUM; k < IV; k++)
        {
            exitus[c] += colores[k][c] * pondera[k];
        }
    }
}

interior b32
_formam_parare (
    GenitorScaena* s,
            Forma* forma,
           Statua* statua)
{
    StereometriaMatrix* m;

    si (!statua)
    {
        redde FALSUM;
    }
    m = (StereometriaMatrix*)piscina_allocare(s->piscina,
        (memoriae_index)statua->nodorum
            * magnitudo(StereometriaMatrix));
    si (!m)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, m);
    forma->statua    = statua;
    forma->matrices  = m;
    forma->sphaerae  = statua_sphaerae_partium(statua, s->piscina);
    redde VERUM;
}

interior b32
_humum_struere (
    GenitorScaena* s,
              f32  tempus_anni)
{
    StatuaStructor* structor = statua_structor_creare(s->piscina);
               f32  pondera[IV];
               f32  clarus[III];
               f32  obscurus[III];
               s32  materia_clara;
               s32  materia_obscura;
               i32  i;
               i32  k;

    si (!structor)
    {
        redde FALSUM;
    }
    genitor_temporum_pondera(tempus_anni, pondera);
    _colorem_miscere(HUMUS_CLARA, pondera, clarus);
    _colorem_miscere(HUMUS_OBSCURA, pondera, obscurus);
    materia_clara    = statua_structor_materia(structor,
        clarus[ZEPHYRUM], clarus[I], clarus[II], FALSUM);
    materia_obscura  = statua_structor_materia(structor,
        obscurus[ZEPHYRUM], obscurus[I], obscurus[II], FALSUM);
    per (k = ZEPHYRUM; k < s->facies; k++)
    {
        per (i = ZEPHYRUM; i < s->facies; i++)
        {
            StereometriaVector a = _angulus(s, i, k);
            StereometriaVector b = _angulus(s, i + I, k);
            StereometriaVector c = _angulus(s, i + I, k + I);
            StereometriaVector d = _angulus(s, i, k + I);
            /* sub facie: normalis sursum */
            StereometriaVector intus = stereometria_vector(a.x,
                a.y - 100.0f, a.z);

            statua_structor_triangulum(structor, materia_clara, a, b,
                c, intus, NIHIL);
            statua_structor_triangulum(structor, materia_obscura, a,
                c, d, intus, NIHIL);
        }
    }
    s->humus = statua_structor_finire(structor);
    redde _formam_parare(s, &s->humi_forma, s->humus);
}

interior b32
_tabulam_struere (
    GenitorScaena* s)
{
       MundusSolum* t      = &s->solum;
               i32  cellae = (i32)(s->latus / GENITOR_SCAENA_CELLA
                   + 0.5f);
    memoriae_index n      = (memoriae_index)cellae * cellae;
               i32 i;
               i32 k;

    memset(t, ZEPHYRUM, magnitudo(*t));
    t->origo_x   = -s->latus * 0.5f;
    t->origo_z   = -s->latus * 0.5f;
    t->latitudo  = cellae;
    t->altitudo  = cellae;
    t->genera    = (i8*)piscina_allocare(s->piscina, n);
    t->altitudines  = (f32*)piscina_allocare(s->piscina,
        n * magnitudo(f32));
    si (!t->genera || !t->altitudines)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        per (i = ZEPHYRUM; i < cellae; i++)
        {
            memoriae_index q = (memoriae_index)k * cellae + i;

            t->genera[q]       = (i8)MUNDUS_SOLUM_GRESSIBILE;
            t->altitudines[q]  = genitor_scaena_altitudo(s,
                t->origo_x + ((f32)i + 0.5f) * GENITOR_SCAENA_CELLA,
                t->origo_z + ((f32)k + 0.5f) * GENITOR_SCAENA_CELLA);
        }
    }
    redde VERUM;
}

/* cellae quarum medium intra radium est solidae fiunt */
interior vacuum
_solidum_ponere (
    GenitorScaena* s,
              f32  x,
              f32  z,
              f32  radius)
{
    MundusSolum* t   = &s->solum;
            s32  i0  = (s32)floor((f64)((x - radius - t->origo_x)
                / GENITOR_SCAENA_CELLA));
            s32 i1  = (s32)floor((f64)((x + radius - t->origo_x)
                / GENITOR_SCAENA_CELLA));
            s32 k0  = (s32)floor((f64)((z - radius - t->origo_z)
                / GENITOR_SCAENA_CELLA));
            s32 k1  = (s32)floor((f64)((z + radius - t->origo_z)
                / GENITOR_SCAENA_CELLA));
            s32 i;
            s32 k;

    per (k = k0; k <= k1; k++)
    {
        per (i = i0; i <= i1; i++)
        {
            f32 medium_x = t->origo_x + ((f32)i
                + 0.5f) * GENITOR_SCAENA_CELLA;
            f32 medium_z = t->origo_z + ((f32)k
                + 0.5f) * GENITOR_SCAENA_CELLA;
            memoriae_index q;

            si (   i < ZEPHYRUM || k < ZEPHYRUM
                || i >= (s32)t->latitudo || k >= (s32)t->altitudo
                || (medium_x - x) * (medium_x - x) + (medium_z
                    - z) * (medium_z - z)
                    > radius * radius)
            {
                perge;
            }
            q = (memoriae_index)k * t->latitudo + (memoriae_index)i;
            t->genera[q] = (i8)MUNDUS_SOLUM_SOLIDUM;
            t->altitudines[q] += SOLIDI_ALTITUDO;
        }
    }
}

interior vacuum
_rem_ponere (
              GenitorScaena* s,
             constans Forma* forma,
                        f32  x,
                        f32  z,
                        f32  gyrus,
                        f32  scala,
                        f32  obstaculum)
{
    StereometriaQuaternio  rotatio;
                      Res* res;

    si (s->rerum >= GENITOR_SCAENA_RES_MAXIMAE)
    {
        redde;
    }
    rotatio.x   = 0.0f;
    rotatio.y   = (f32)sin((f64)(gyrus * 0.5f));
    rotatio.z   = 0.0f;
    rotatio.w   = (f32)cos((f64)(gyrus * 0.5f));
    res         = &s->res[s->rerum++];
    res->forma  = forma;
    res->x      = x;
    res->z      = z;
    res->locatio  = stereometria_ex_trs(
        stereometria_vector(x, genitor_scaena_altitudo(s, x, z), z),
        rotatio, stereometria_vector(scala, scala, scala));
    si (obstaculum > 0.0f)
    {
        _solidum_ponere(s, x, z, obstaculum * scala);
    }
}

interior vacuum
_regulam_struere (
                       GenitorScaena* s,
    constans GenitorScaenaDescriptio* d,
        constans GenitorScaenaRegula* r)
{
    GenitorPetitio petitio    = r->petitio;
               i32 formae     = r->formae;
               i32 numerus    = r->numerus;
               i32 prima      = s->formarum;
               i32 prima_res  = s->rerum;
               f32 margo      = s->latus * 0.5f - 1.5f;
              Sors sors;
               i32 k;

    si (!r->genitor || numerus < I)
    {
        redde;
    }
    si (formae < I)
    {
        formae = I;
    }
    si (formae > GENITOR_SCAENA_FORMAE_MAXIMAE)
    {
        formae = GENITOR_SCAENA_FORMAE_MAXIMAE;
    }
    si (formae > numerus)
    {
        formae = numerus;
    }
    petitio.tempus_anni = d->tempus_anni;
    per (k = ZEPHYRUM; k < formae; k++)
    {
        Sors varia;
         i32 q;

        petitio              = r->petitio;
        petitio.tempus_anni  = d->tempus_anni;
        petitio.semen        = r->petitio.semen + k;
        /* rivus proprius formae: forma k eadem manet quotcumque
         * formae sunt */
        sors_seminare(&varia, (i64)r->semen * (i64)M + (i64)k,
            (i64)RIVUS_DISPERSIONIS);
        per (q = ZEPHYRUM; q < genitor_parametra_numerus(r->genitor)
            && q < GENITOR_PARAMETRA_MAXIMA; q++)
        {
            /* sors semper hauritur: dispersio unius parametri
             * mutata alios non movet */
            f32 pars = sors_f32(&varia) * 2.0f - 1.0f;

            si (r->dispersiones[q] > 0.0f)
            {
                petitio.valores[q] += pars * r->dispersiones[q];
            }
        }
        si (_formam_parare(s, &s->formae[s->formarum],
            genitor_gignere(r->genitor, &petitio, s->piscina)))
        {
            s->formarum++;
        }
    }
    formae = s->formarum - prima;
    si (formae == ZEPHYRUM)
    {
        redde;
    }
    sors_seminare(&sors, (i64)r->semen, (i64)RIVUS_SPARSIONIS);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Forma* forma = &s->formae[prima + k % formae];
                   i32  conatus;

        si (!(r->radius > 0.0f))
        {
            /* res in centro ipso: gyrus et magnitudo non mutantur */
            _rem_ponere(s, forma, r->centrum_x, r->centrum_z, 0.0f,
                1.0f, r->obstaculum);
            perge;
        }
        per (conatus = ZEPHYRUM; conatus < CONATUS_SPARSIONIS;
            conatus++)
        {
            /* radix: densitas aequa per discum */
            f32 distantia =
                r->radius * (f32)sqrt((f64)sors_f32(&sors));
            f32 angulus = _inter(&sors, 0.0f, DUO_PI);
            f32 x = r->centrum_x
                + distantia * (f32)cos((f64)angulus);
            f32 z = r->centrum_z
                + distantia * (f32)sin((f64)angulus);
            f32 gyrus = _inter(&sors, 0.0f, DUO_PI);
            f32 scala = _inter(&sors, 0.85f, 1.15f);
            b32 licet = x > -margo && x < margo && z > -margo
                && z < margo
                && (x - d->vacuum_x) * (x - d->vacuum_x)
                    + (z - d->vacuum_z) * (z - d->vacuum_z)
                    >= d->vacuum_radius * d->vacuum_radius;
            i32 q;

            /* res omnes priores (etiam regularum aliarum) vitantur */
            per (q = ZEPHYRUM; licet && q < s->rerum; q++)
            {
                f32 spatium_x = s->res[q].x - x;
                f32 spatium_z = s->res[q].z - z;
                f32 minimum  = q >= prima_res ? r->spatium
                    : r->spatium * 0.5f;

                si (spatium_x * spatium_x + spatium_z * spatium_z
                    < minimum * minimum)
                {
                    licet = FALSUM;
                }
            }
            si (licet)
            {
                _rem_ponere(s, forma, x, z, gyrus, scala,
                    r->obstaculum);
                frange;
            }
        }
    }
}

vacuum
genitor_scaena_descriptio_ordinaria (
           constans Genitor* g,
    constans GenitorPetitio* petitio,
    GenitorScaenaDescriptio* descriptio)
{
    GenitorScaenaRegula* una;
    GenitorScaenaRegula* lucus;

    si (!g || !descriptio)
    {
        redde;
    }
    memset(descriptio, ZEPHYRUM, magnitudo(*descriptio));
    descriptio->latus   = 64.0f;
    descriptio->tumuli  = 1.6f;
    descriptio->semen   = I;
    descriptio->tempus_anni    = petitio ? petitio->tempus_anni
        : GENITOR_AESTAS;
    descriptio->vacuum_x       = 0.0f;
    descriptio->vacuum_z       = 7.0f;
    descriptio->vacuum_radius  = 4.0f;
    descriptio->regularum      = II;

    una = &descriptio->regulae[ZEPHYRUM];
    si (petitio)
    {
        una->petitio = *petitio;
    }
    alioquin
    {
        genitor_petitio_ordinaria(g, &una->petitio);
    }
    una->genitor     = g;
    una->numerus     = I;
    una->formae      = I;
    una->obstaculum  = 0.35f;

    lucus                 = &descriptio->regulae[I];
    *lucus                = *una;
    lucus->petitio.semen  = una->petitio.semen + I;
    lucus->numerus        = XXVIII;
    lucus->formae         = VI;
    lucus->centrum_x      = 0.0f;
    lucus->centrum_z      = -14.0f;
    lucus->radius         = 17.0f;
    lucus->spatium        = 4.5f;
    lucus->semen          = VII;
}

GenitorScaena*
genitor_scaena_struere (
    constans GenitorScaenaDescriptio* descriptio,
                             Piscina* piscina)
{
    GenitorScaena* s;
             Sors  sors;
              i32  k;

    si (!descriptio || !piscina)
    {
        redde NIHIL;
    }
    s = (GenitorScaena*)piscina_allocare(piscina,
        magnitudo(GenitorScaena));
    si (!s)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->piscina  = piscina;
    s->latus    = descriptio->latus;
    si (!(s->latus >= GENITOR_SCAENA_LATUS_MINIMUM))
    {
        s->latus = GENITOR_SCAENA_LATUS_MINIMUM;
    }
    si (s->latus > GENITOR_SCAENA_LATUS_MAXIMUM)
    {
        s->latus = GENITOR_SCAENA_LATUS_MAXIMUM;
    }
    /* latus in facies integras */
    s->facies  = (i32)(s->latus / GENITOR_SCAENA_FACIES + 0.5f);
    s->latus   = (f32)s->facies * GENITOR_SCAENA_FACIES;
    s->tumuli  = descriptio->tumuli > 0.0f ? descriptio->tumuli : 0.0f;
    sors_seminare(&sors, (i64)descriptio->semen, (i64)RIVUS_HUMI);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        s->phases[k] = _inter(&sors, 0.0f, DUO_PI);
    }
    si (   !_humum_struere(s,
               genitor_tempus_cogere(descriptio->tempus_anni))
        || !_tabulam_struere(s))
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < descriptio->regularum
        && k < GENITOR_SCAENA_REGULAE_MAXIMAE; k++)
    {
        _regulam_struere(s, descriptio, &descriptio->regulae[k]);
    }
    redde s;
}

Statua*
genitor_scaena_humus (
    GenitorScaena* s)
{
    redde s ? s->humus : NIHIL;
}

MundusSolum*
genitor_scaena_solum (
    GenitorScaena* s)
{
    redde s ? &s->solum : NIHIL;
}

i32
genitor_scaena_res (
    constans GenitorScaena* s)
{
    redde s ? s->rerum : ZEPHYRUM;
}

interior vacuum
_locatam_scribere (
          StatuaLocata* locata,
        constans Forma* forma,
    StereometriaMatrix  locatio)
{
    locata->statua    = forma->statua;
    locata->matrices  = forma->matrices;
    locata->sphaerae  = forma->sphaerae;
    locata->locatio   = locatio;
}

i32
genitor_scaena_locatas (
    constans GenitorScaena* s,
              StatuaLocata* locatae,
                       i32  capacitas)
{
    i32 n = ZEPHYRUM;
    i32 k;

    si (!s || !locatae || capacitas == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    _locatam_scribere(&locatae[n++], &s->humi_forma,
        stereometria_identitas());
    per (k = ZEPHYRUM; k < s->rerum && n < capacitas; k++)
    {
        _locatam_scribere(&locatae[n++], s->res[k].forma,
            s->res[k].locatio);
    }
    redde n;
}

i32
genitor_scaena_statuas (
    constans GenitorScaena*  s,
           constans Statua** statuae,
                       i32   capacitas)
{
    i32 n = ZEPHYRUM;
    i32 k;

    si (!s || !statuae || capacitas == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    statuae[n++] = s->humus;
    per (k = ZEPHYRUM; k < s->formarum && n < capacitas; k++)
    {
        statuae[n++] = s->formae[k].statua;
    }
    redde n;
}

b32
genitor_scaena_solum_transcribere (
    constans GenitorScaena* s,
               MundusSolum* tabula,
                   Piscina* piscina)
{
    memoriae_index n;

    si (!s || !tabula)
    {
        redde FALSUM;
    }
    n = (memoriae_index)s->solum.latitudo * s->solum.altitudo;
    si (!tabula->genera)
    {
            i8* genera;
           f32* altitudines;

        si (!piscina)
        {
            redde FALSUM;
        }
        genera       = (i8*)piscina_allocare(piscina, n);
        altitudines  = (f32*)piscina_allocare(piscina,
            n * magnitudo(f32));
        si (!genera || !altitudines)
        {
            redde FALSUM;
        }
        *tabula              = s->solum;
        tabula->genera       = genera;
        tabula->altitudines  = altitudines;
    }
    alioquin si (   tabula->latitudo != s->solum.latitudo
                 || tabula->altitudo != s->solum.altitudo)
    {
        redde FALSUM;
    }
    tabula->origo_x = s->solum.origo_x;
    tabula->origo_z = s->solum.origo_z;
    memcpy(tabula->genera, s->solum.genera, n);
    memcpy(tabula->altitudines, s->solum.altitudines,
        n * magnitudo(f32));
    redde VERUM;
}

Statua*
genitor_scaena_locus_vacuus (
    Piscina* piscina)
{
         Statua* s;
    StatuaNodus* nodus;

    si (!piscina)
    {
        redde NIHIL;
    }
    s      = (Statua*)piscina_allocare(piscina, magnitudo(Statua));
    nodus  = (StatuaNodus*)piscina_allocare(piscina,
        magnitudo(StatuaNodus));
    si (!s || !nodus)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(nodus, ZEPHYRUM, magnitudo(*nodus));
    nodus->parens      = -I;
    nodus->rete        = -I;
    nodus->rotatio.w   = 1.0f;
    nodus->scala.x     = 1.0f;
    nodus->scala.y     = 1.0f;
    nodus->scala.z     = 1.0f;
    s->nodi            = nodus;
    s->nodorum         = I;
    s->unitates_mundi  = VERUM;
    redde statua_finire(s, piscina) ? s : NIHIL;
}
