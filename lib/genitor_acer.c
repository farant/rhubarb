/* genitor_acer.c - acer saccharum: vide genitor_acer.h */
#include "genitor_acer.h"
#include "statua_structor.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

enumeratio {
    PAR_AETAS = 0,
    PAR_APERTURA,
    PAR_ALTITUDO,
    PAR_CRASSITUDO,
    PAR_COMA_LATITUDO,
    PAR_COMA_FORMA,
    PAR_RAMI,
    PAR_RAMI_ANGULUS,
    PAR_FOLIA_DENSITAS,
    PAR_FOLIA_MAGNITUDO,
    PAR_COLOR_AUTUMNI,
    PAR_LAMINAE,
    PARAMETRA
};

hic_manens constans GenitorParametrum PARAMETRA_ACERIS[PARAMETRA] = {
    { "aetas", "age (sapling 0 .. old 1)", 0.0f, 1.0f, 0.6f, 0.05f },
    { "apertura", "openness (forest 0 .. field 1)", 0.0f, 1.0f, 0.5f,
        0.05f },
    { "altitudo", "height scale", 0.7f, 1.4f, 1.0f, 0.05f },
    { "crassitudo", "trunk scale", 0.7f, 1.5f, 1.0f, 0.05f },
    { "coma_latitudo", "crown width scale", 0.6f, 1.5f, 1.0f, 0.05f },
    { "coma_forma", "crown shape (oval 0 .. gumdrop 1)", 0.0f, 1.0f,
        0.5f, 0.05f },
    { "rami", "branch pairs", 3.0f, 10.0f, 7.0f, 1.0f },
    { "rami_angulus", "branch angle (degrees)", 25.0f, 75.0f, 52.0f,
        1.0f },
    { "folia_densitas", "leaf density", 0.5f, 2.0f, 1.0f, 0.1f },
    { "folia_magnitudo", "leaf clump size", 0.5f, 1.8f, 1.0f, 0.05f },
    { "color_autumni", "autumn colour (gold 0 .. red 1)", 0.0f, 1.0f,
        0.5f, 0.05f },
    { "laminae", "bark plates", 0.0f, 1.0f, 0.8f, 0.05f }
};

#define TRUNCI_PARTES     VIII
#define TRUNCI_LATERA     VII
#define RAMI_PARTES       III
#define RAMI_LATERA       V
#define FURCAE_PARTES     II
#define FURCAE_LATERA     III
#define TEXTURA_LATITUDO  LXIV
#define TEXTURA_ALTITUDO  CCLVI
#define TEXTURA_UNITATES  6.0f    /* textura semel per tot unitates */
#define PI_NUMERUS        3.14159265f

/* rivi fortuitorum: structura a tempore anni non pendet */
#define RIVUS_STRUCTURAE  I
#define RIVUS_CORTICIS    II
#define RIVUS_LAPSUS      III

/* colores foliorum (sRGB) per tempus: exteriora (soli exposita) et
 * interiora. Autumnus ex parametro computatur; hiems non pingitur */
hic_manens constans f32 FOLIA_EXTERIORA[IV][III] = {
    { 172.0f, 208.0f, 88.0f },  { 88.0f, 146.0f, 60.0f },
    { 0.0f, 0.0f, 0.0f },       { 150.0f, 110.0f, 60.0f }
};
hic_manens constans f32 FOLIA_INTERIORA[IV][III] = {
    { 142.0f, 186.0f, 74.0f },  { 62.0f, 116.0f, 50.0f },
    { 0.0f, 0.0f, 0.0f },       { 130.0f, 96.0f, 54.0f }
};
/* autumnus: aureus, aurantius, ruber */
hic_manens constans f32 AUTUMNI[III][III] = {
    { 238.0f, 190.0f, 52.0f },  { 238.0f, 138.0f, 38.0f },
    { 212.0f, 72.0f, 40.0f }
};
/* magnitudo glebarum et pars lapsa per tempus */
hic_manens constans f32 FOLIA_MAGNITUDO[IV] = {
    0.75f, 1.0f, 0.95f, 0.0f
};
hic_manens constans f32 FOLIA_LAPSA[IV] = {
    0.06f, 0.0f, 0.2f, 1.0f
};

nomen structura {
    StereometriaVector pes;
    StereometriaVector latus_a;   /* curvatura: duo latera */
    StereometriaVector latus_b;
                   f32 altitudo;
                   f32 radius;
                   f32 tenuatio;  /* exponens: maior = apex tenuior */
                   f32 curva_a;
                   f32 curva_b;
} Truncus;

interior f32
_miscere (
    f32 a,
    f32 b,
    f32 pondus)
{
    redde a + (b - a) * pondus;
}

interior f32
_cogere (
    f32 valor,
    f32 imum,
    f32 summum)
{
    redde valor < imum ? imum : (valor > summum ? summum : valor);
}

interior f32
_inter (
    Sors* sors,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(sors);
}

interior StereometriaVector
_trunci_punctum (
    constans Truncus* t,
                 f32  pars)
{
    f32 a = t->curva_a * (f32)sin((f64)(PI_NUMERUS * pars));
    f32 b = t->curva_b * (f32)sin((f64)(2.0f * PI_NUMERUS * pars));

    redde stereometria_vector(
        t->pes.x + t->latus_a.x * a + t->latus_b.x * b,
        t->pes.y + t->altitudo * pars,
        t->pes.z + t->latus_a.z * a + t->latus_b.z * b);
}

/* radius: ad apicem tenuatur; ad pedem in radices dilatatur */
interior f32
_trunci_radius (
    constans Truncus* t,
                 f32  pars)
{
    redde t->radius * (0.06f
        + 0.94f * (f32)pow((f64)(1.0f - pars), (f64)t->tenuatio)
        + 0.45f * (f32)exp((f64)(-pars * t->altitudo / 0.7f)));
}

/*
 * LINEA COMAE: radius comae (0 .. 1) in altitudine t comae (0 imum,
 * 1 apex). forma 0 orbis (latissima in medio), 1 "gumdrop"
 * (latissima infra, humeri rotundi, imum plenum).
 */
interior f32
_lineae_radius (
    f32 t,
    f32 forma)
{
    f32 medium = 0.5f - 0.2f * forma;

    si (t >= 1.0f)
    {
        redde 0.0f;
    }
    si (t < 0.0f)
    {
        t = 0.0f;
    }
    si (t < medium)
    {
        f32 u      = t / medium;
        f32 orbis  = (f32)sqrt((f64)(1.0f - (1.0f - u) * (1.0f - u)));
        f32 gutta  = 0.7f
            + 0.3f * (f32)sin((f64)(0.5f * PI_NUMERUS * u));

        redde _miscere(orbis, gutta, forma);
    }
    {
        f32 u = (t - medium) / (1.0f - medium);
        f64 p = (f64)(2.0f + 0.6f * forma);

        redde (f32)pow(1.0 - pow((f64)u, p), 1.0 / p);
    }
}

vacuum
genitor_acer_mensurae (
    constans GenitorPetitio* petitio,
        GenitorAcerMensurae* mensurae)
{
    constans f32* v;
             f32  aetas;
             f32  apertura;
             f32  initium;

    si (!petitio || !mensurae)
    {
        redde;
    }
    v         = petitio->valores;
    aetas     = v[PAR_AETAS];
    apertura  = v[PAR_APERTURA];
    initium   = _miscere(0.32f + 0.30f * aetas, 0.22f + 0.06f * aetas,
        apertura);

    mensurae->altitudo = (6.0f + 15.0f * (f32)pow((f64)aetas, 0.8))
        * (1.0f - 0.22f * apertura) * v[PAR_ALTITUDO];
    mensurae->radius_trunci = (0.10f
        + 0.55f * (f32)pow((f64)aetas, 1.3))
        * (1.0f + 0.35f * apertura) * v[PAR_CRASSITUDO];
    mensurae->coma_initium = mensurae->altitudo * initium;
    mensurae->coma_radius = mensurae->altitudo
        * _miscere(0.24f, 0.36f, apertura) * (0.75f + 0.25f * aetas)
        * v[PAR_COMA_LATITUDO];
}

/* pixelum cum eo quod iam est miscere (pondus I: totum novum);
 * circum truncum involvitur */
interior vacuum
_pixelum (
    Imago* imago,
      s32  x,
      s32  y,
      f32  rubrum,
      f32  viride,
      f32  caeruleum,
      f32  pondus)
{
    i8* p;

    si (y < ZEPHYRUM || y >= (s32)imago->altitudo)
    {
        redde;
    }
    x  = ((x % (s32)imago->latitudo) + (s32)imago->latitudo)
        % (s32)imago->latitudo;
    p  = imago->pixela + ((memoriae_index)y * imago->latitudo
        + (memoriae_index)x) * IV;
    p[ZEPHYRUM]  = (i8)(_miscere((f32)p[ZEPHYRUM], rubrum, pondus)
        + 0.5f);
    p[I]         = (i8)(_miscere((f32)p[I], viride, pondus) + 0.5f);
    p[II]        = (i8)(_miscere((f32)p[II], caeruleum, pondus)
        + 0.5f);
    p[III]       = (i8)255;
}

/*
 * cortex: fundus levis cinereus cum striis erectis tenuibus; super
 * eum LAMINAE (vis 0 .. 1): columnae latitudinis variae in laminas
 * longas sectae; sulcus obscurus ad latus sinistrum et inter
 * laminas, ora clara iuxta sulcum (lamina se attollens).
 */
interior b32
_corticem_pingere (
      Imago* imago,
        f32  vis,
        i32  semen,
    Piscina* piscina)
{
    Sors sors;
     s32 x;
     s32 y;

    imago->latitudo = TEXTURA_LATITUDO;
    imago->altitudo = TEXTURA_ALTITUDO;
    imago->pixela    = (i8*)piscina_allocare(piscina,
        (memoriae_index)TEXTURA_LATITUDO * TEXTURA_ALTITUDO * IV);
    si (!imago->pixela)
    {
        redde FALSUM;
    }
    memset(imago->pixela, ZEPHYRUM,
        (memoriae_index)TEXTURA_LATITUDO * TEXTURA_ALTITUDO * IV);
    sors_seminare(&sors, (i64)semen, (i64)RIVUS_CORTICIS);
    per (x = ZEPHYRUM; x < (s32)TEXTURA_LATITUDO; x++)
    {
        f32 stria = _inter(&sors, -6.0f, 6.0f);

        per (y = ZEPHYRUM; y < (s32)TEXTURA_ALTITUDO; y++)
        {
            f32 granum = _inter(&sors, -3.0f, 3.0f);

            _pixelum(imago, x, y, 146.0f + stria + granum,
                142.0f + stria + granum, 134.0f + stria + granum,
                1.0f);
        }
    }
    x = ZEPHYRUM;
    dum (x < (s32)TEXTURA_LATITUDO)
    {
        s32 lata = sors_inter(&sors, V, IX);

        si ((s32)TEXTURA_LATITUDO - x - lata < IV)
        {
            lata = (s32)TEXTURA_LATITUDO - x;
        }
        y = -sors_inter(&sors, ZEPHYRUM, XL);
        dum (y < (s32)TEXTURA_ALTITUDO)
        {
            s32 longa = sors_inter(&sors, XXX, XC);
            f32 tonus = _inter(&sors, -12.0f, 12.0f);
            s32 i;
            s32 j;

            per (j = ZEPHYRUM; j < longa; j++)
            {
                per (i = ZEPHYRUM; i < lata; i++)
                {
                    f32 granum = _inter(&sors, -5.0f, 5.0f);

                    si (i == ZEPHYRUM || j == longa - I)
                    {
                        _pixelum(imago, x + i, y + j, 74.0f + granum,
                            68.0f + granum, 62.0f + granum, vis);
                    }
                    alioquin si (i == I)
                    {
                        _pixelum(imago, x + i, y + j, 158.0f + granum,
                            152.0f + granum, 142.0f + granum, vis);
                    }
                    alioquin
                    {
                        _pixelum(imago, x + i, y + j,
                            130.0f + tonus + granum,
                            124.0f + tonus + granum,
                            114.0f + tonus + granum, vis);
                    }
                }
            }
            y += longa;
        }
        x += lata;
    }
    redde VERUM;
}

/* color autumni: 0 aureus, 0.5 aurantius, 1 ruber */
interior vacuum
_colorem_autumni (
    f32  tinctura,
    f32  lux,
    f32* exitus)
{
    f32 t = _cogere(tinctura, 0.0f, 1.0f) * 2.0f;
    i32 k = t >= 1.0f ? I : ZEPHYRUM;
    i32 c;

    per (c = ZEPHYRUM; c < III; c++)
    {
        exitus[c] = _miscere(AUTUMNI[k][c], AUTUMNI[k + I][c],
            t - (f32)k) * lux;
    }
}

nomen structura {
    StatuaStructor* structor;
               s32  cortex;
               s32  virgae;
               s32  folia_exteriora;
               s32  folia_interiora;
               f32  folia_magnitudo;   /* ex tempore; 0 = nulla */
               f32  folia_lapsa;       /* pars lapsa ex tempore */
              Sors  figura;
              Sors  lapsus;
} Opus;

/* gleba foliorum: fortuita structurae SEMPER trahuntur (arbor eadem
 * omni tempore), gleba ipsa tempore pendet */
interior vacuum
_glebam_foliorum (
                  Opus* o,
    StereometriaVector  centrum,
                   f32  mensura,
                   b32  exterior)
{
    f32 m        = mensura * _inter(&o->figura, 0.8f, 1.2f);
    b32 versa    = sors_f32(&o->figura) < 0.25f;
    i32 semen    = (i32)sors_intra(&o->figura, 1000000);
    f32 casus_g  = sors_f32(&o->lapsus);

    m *= o->folia_magnitudo;
    si (m < 0.05f || casus_g < o->folia_lapsa)
    {
        redde;
    }
    si (versa)
    {
        exterior = !exterior;
    }
    statua_structor_gleba(o->structor,
        exterior ? o->folia_exteriora : o->folia_interiora, centrum,
        stereometria_vector(m, m * 0.82f, m), 0.5f, semen);
}

/* virga: tubi per partes, sursum arcuata. puncta[partes + I]
 * implentur; directio finalis in *directio manet */
interior vacuum
_virgam_struere (
                  Opus* o,
                   s32  materia,
    StereometriaVector* puncta,
    StereometriaVector* directio,
                   f32  longitudo,
                   f32  radius,
                   i32  partes,
                   i32  latera,
                   f32  arcus)
{
    f32 gradus = longitudo / (f32)partes;
    i32 k;

    per (k = ZEPHYRUM; k < partes; k++)
    {
        f32 r0 = radius * (1.0f - 0.75f * (f32)k / (f32)partes);
        f32 r1 = radius * (1.0f - 0.75f * (f32)(k + I) / (f32)partes);

        puncta[k + I] = stereometria_addere(puncta[k],
            stereometria_scalare(*directio, gradus));
        statua_structor_tubus(o->structor, materia, puncta[k], r0,
            puncta[k + I], r1, latera,
            (f32)k * gradus / TEXTURA_UNITATES,
            (f32)(k + I) * gradus / TEXTURA_UNITATES, FALSUM);
        directio->y  += arcus;
        *directio    = stereometria_normalizare(*directio);
    }
}

/* directionem circa axem erectum vertere */
interior StereometriaVector
_gyrare (
    StereometriaVector v,
                   f32 angulus)
{
    f32 cosinus  = (f32)cos((f64)angulus);
    f32 sinus    = (f32)sin((f64)angulus);

    redde stereometria_vector(v.x * cosinus - v.z * sinus, v.y,
        v.x * sinus + v.z * cosinus);
}

nomen structura {
    f32 initium;      /* altitudo imi comae */
    f32 altitudo;     /* altitudo comae (apex minus initium) */
    f32 radius;
    f32 forma;
} Coma;

/*
 * ramus: ex trunco in directione data usque ad lineam comae; ad duas
 * tertias in duas furcas dividitur; glebae in parte exteriore rami
 * et in furcis
 */
interior vacuum
_ramum_struere (
                  Opus* o,
         constans Coma* coma,
    StereometriaVector  origo,
    StereometriaVector  directio,
                   f32  radius,
                   f32  arcus,
                   f32  gleba,
                   i32  glebae,
                   i32  glebae_furcae)
{
    StereometriaVector puncta[RAMI_PARTES + I];
    StereometriaVector furca[FURCAE_PARTES + I];
    StereometriaVector medius;
                   f32 foras = (f32)sqrt((f64)(directio.x * directio.x
                       + directio.z * directio.z));
                   f32 longitudo  = 0.0f;
                   f32 passus     = coma->radius / 16.0f;
                   i32 k;
                   i32 f;

    /* longitudo: donec linea comae attingitur */
    per (k = ZEPHYRUM; k < LXIV; k++)
    {
        f32 t = (origo.y + longitudo * directio.y - coma->initium)
            / coma->altitudo;

        si (   t >= 0.97f
            || longitudo * foras >= 0.95f * coma->radius
                * _lineae_radius(t, coma->forma))
        {
            frange;
        }
        longitudo += passus;
    }
    longitudo *= _inter(&o->figura, 0.86f, 1.08f);
    si (longitudo < 2.0f * passus)
    {
        longitudo = 2.0f * passus;
    }
    puncta[ZEPHYRUM] = origo;
    _virgam_struere(o, o->cortex, puncta, &directio, longitudo, radius,
        RAMI_PARTES, RAMI_LATERA, arcus);
    medius = stereometria_normalizare(stereometria_subtrahere(
        puncta[II], puncta[I]));

    per (k = ZEPHYRUM; k < glebae; k++)
    {
        f32 pars    = 0.55f + 0.45f * ((f32)k + 0.7f) / (f32)glebae;
        f32 locus   = pars * (f32)RAMI_PARTES;
        i32 pars_i  = (i32)locus;

        si (pars_i >= RAMI_PARTES)
        {
            pars_i = RAMI_PARTES - I;
        }
        _glebam_foliorum(o, stereometria_miscere(puncta[pars_i],
            puncta[pars_i + I], locus - (f32)pars_i), gleba,
            k == glebae - I);
    }
    per (f = ZEPHYRUM; f < II; f++)
    {
        f32 angulus = (f == ZEPHYRUM ? 1.0f : -1.0f)
            * _inter(&o->figura, 0.55f, 0.85f);
        f32 longa = longitudo * _inter(&o->figura, 0.42f, 0.58f);

        StereometriaVector d = _gyrare(medius, angulus);

        d.y              -= 0.08f;
        d                = stereometria_normalizare(d);
        furca[ZEPHYRUM]  = puncta[II];
        _virgam_struere(o, o->virgae, furca, &d, longa, radius * 0.45f,
            FURCAE_PARTES, FURCAE_LATERA, 0.12f);
        per (k = ZEPHYRUM; k < glebae_furcae; k++)
        {
            _glebam_foliorum(o, stereometria_miscere(furca[I],
                furca[II], ((f32)k + 1.0f) / (f32)glebae_furcae),
                gleba * 0.9f, k == glebae_furcae - I);
        }
    }
}

interior vacuum
_colores_miscere (
    constans f32  colores[IV][III],
    constans f32* autumnus,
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
            exitus[c] += (k == II ? autumnus[c] : colores[k][c])
                * pondera[k];
        }
    }
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
           constans f32* v = petitio->valores;
    GenitorAcerMensurae  mensurae;
                   Opus  o;
                  Imago  cortex;
                Truncus  t;
                   Coma  coma;
                    f32  pondera[IV];
                    f32  autumnus[III];
                    f32  exteriora[III];
                    f32  interiora[III];
                    f32  aetas     = v[PAR_AETAS];
                    f32  apertura  = v[PAR_APERTURA];
                    f32  densitas  = v[PAR_FOLIA_DENSITAS];
                    i32  paria;
                    i32  glebae;
                    i32  glebae_furcae;
                    f32  gleba;
                    f32  gyrus;
                    i32  k;

    memset(&o, ZEPHYRUM, magnitudo(o));
    memset(&t, ZEPHYRUM, magnitudo(t));
    genitor_acer_mensurae(petitio, &mensurae);
    o.structor = statua_structor_creare(piscina);
    si (   !o.structor
        || !_corticem_pingere(&cortex,
            _cogere(v[PAR_LAMINAE] * (0.15f + 1.2f * aetas), 0.0f,
                1.0f), petitio->semen, piscina))
    {
        redde NIHIL;
    }
    genitor_temporum_pondera(petitio->tempus_anni, pondera);
    _colorem_autumni(v[PAR_COLOR_AUTUMNI] + 0.22f, 1.0f, autumnus);
    _colores_miscere(FOLIA_EXTERIORA, autumnus, pondera, exteriora);
    _colorem_autumni(v[PAR_COLOR_AUTUMNI] - 0.15f, 0.9f, autumnus);
    _colores_miscere(FOLIA_INTERIORA, autumnus, pondera, interiora);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        o.folia_magnitudo  += FOLIA_MAGNITUDO[k] * pondera[k];
        o.folia_lapsa      += FOLIA_LAPSA[k] * pondera[k];
    }
    o.cortex           = statua_structor_materia_texturae(o.structor,
        &cortex);
    o.virgae           = statua_structor_materia(o.structor, 84.0f,
        76.0f, 68.0f, FALSUM);
    o.folia_exteriora  = statua_structor_materia(o.structor,
        exteriora[ZEPHYRUM], exteriora[I], exteriora[II], FALSUM);
    o.folia_interiora  = statua_structor_materia(o.structor,
        interiora[ZEPHYRUM], interiora[I], interiora[II], FALSUM);
    /* VENTUS: arbor tota flectitur (omnes materiae pariter, ne
     * partes discedant); folia insuper tremunt */
    (vacuum)statua_structor_materiam_ventilare(o.structor, o.cortex,
        1.0f, 0.0f);
    (vacuum)statua_structor_materiam_ventilare(o.structor, o.virgae,
        1.0f, 0.0f);
    (vacuum)statua_structor_materiam_ventilare(o.structor,
        o.folia_exteriora, 1.0f, 1.0f);
    (vacuum)statua_structor_materiam_ventilare(o.structor,
        o.folia_interiora, 1.0f, 1.0f);
    sors_seminare(&o.figura, (i64)petitio->semen,
        (i64)RIVUS_STRUCTURAE);
    sors_seminare(&o.lapsus, (i64)petitio->semen, (i64)RIVUS_LAPSUS);

    /* truncus: rectus, paulum curvus; pes sub humo */
    gyrus = _inter(&o.figura, 0.0f, 2.0f * PI_NUMERUS);
    t.pes = stereometria_vector(0.0f, -0.3f, 0.0f);
    t.latus_a   = stereometria_vector((f32)cos((f64)gyrus), 0.0f,
        (f32)sin((f64)gyrus));
    t.latus_b   = stereometria_vector(-t.latus_a.z, 0.0f,
        t.latus_a.x);
    t.altitudo  = mensurae.altitudo * 0.92f + 0.3f;
    t.radius    = mensurae.radius_trunci;
    t.tenuatio  = _miscere(0.95f, 1.5f, apertura);
    t.curva_a   = mensurae.altitudo * 0.022f
        * _inter(&o.figura, -1.0f, 1.0f);
    t.curva_b   = mensurae.altitudo * 0.012f
        * _inter(&o.figura, -1.0f, 1.0f);
    per (k = ZEPHYRUM; k < TRUNCI_PARTES; k++)
    {
        f32 p0 = (f32)k / (f32)TRUNCI_PARTES;
        f32 p1 = (f32)(k + I) / (f32)TRUNCI_PARTES;

        statua_structor_tubus(o.structor, o.cortex,
            _trunci_punctum(&t, p0), _trunci_radius(&t, p0),
            _trunci_punctum(&t, p1), _trunci_radius(&t, p1),
            TRUNCI_LATERA, p0 * t.altitudo / TEXTURA_UNITATES,
            p1 * t.altitudo / TEXTURA_UNITATES,
            k == TRUNCI_PARTES - I);
    }

    coma.initium = mensurae.coma_initium;
    coma.altitudo = mensurae.altitudo - mensurae.coma_initium;
    coma.radius = mensurae.coma_radius;
    coma.forma = v[PAR_COMA_FORMA];
    paria = (i32)(v[PAR_RAMI] * (0.55f + 0.45f * aetas) + 0.5f);
    si (paria < II)
    {
        paria = II;
    }
    glebae         = (i32)(3.0f * densitas + 0.5f);
    glebae_furcae  = (i32)(densitas + 0.5f);
    glebae         = glebae < I ? I : glebae;
    glebae_furcae  = glebae_furcae < I ? I : glebae_furcae;
    gleba          = coma.radius * 0.28f;
    gleba          = (gleba < 0.55f ? 0.55f : gleba)
        * v[PAR_FOLIA_MAGNITUDO];

    /* paria ramorum: oppositi, par quodque quarta parte gyri versum */
    gyrus = _inter(&o.figura, 0.0f, 2.0f * PI_NUMERUS);
    per (k = ZEPHYRUM; k < paria; k++)
    {
        f32 locus = 0.04f + 0.80f
            * ((f32)k + _inter(&o.figura, 0.0f, 0.5f)) / (f32)paria;
        f32 versus = gyrus + (f32)k * 0.5f * PI_NUMERUS
            + _inter(&o.figura, -0.35f, 0.35f);
        /* unus ex pari interdum periit */
        f32 perditus = sors_f32(&o.figura);
        i32 r;

        per (r = ZEPHYRUM; r < II; r++)
        {
            f32 t_rami  = locus + (r == I ? 0.015f : 0.0f);
            f32 altum   = coma.initium + t_rami * coma.altitudo;
            f32 pars    = (altum - t.pes.y) / t.altitudo;
            f32 a = versus + (f32)r * PI_NUMERUS
                + _inter(&o.figura, -0.25f, 0.25f);
            /* rami imi arboris apertae fere plani: coma infra plena */
            f32 angulus = (v[PAR_RAMI_ANGULUS] * (1.0f - 0.5f * t_rami)
                + 28.0f * apertura * (1.0f - t_rami)
                + _inter(&o.figura, -6.0f, 6.0f))
                * PI_NUMERUS / 180.0f;
            f32 radius = _trunci_radius(&t, pars) * 0.5f;

            StereometriaVector directio = stereometria_vector(
                (f32)cos((f64)a) * (f32)sin((f64)angulus),
                (f32)cos((f64)angulus),
                (f32)sin((f64)a) * (f32)sin((f64)angulus));

            si (radius < 0.04f)
            {
                radius = 0.04f;
            }
            /* fortuita rami SEMPER trahuntur; ramus perditus non
             * struitur nisi in arbore duorum parium */
            si (   paria > II
                && (   (r == ZEPHYRUM && perditus < 0.06f)
                    || (r == I && perditus > 0.94f)))
            {
                perge;
            }
            _ramum_struere(&o, &coma,
                _trunci_punctum(&t, pars), directio, radius,
                0.03f + 0.09f * t_rami, gleba, glebae, glebae_furcae);
        }
        /* nucleus comae circa truncum: truncum tegit, comam densat */
        {
            f32 t_nuclei = locus + 0.5f / (f32)paria;
            f32 latus = coma.radius * _lineae_radius(t_nuclei,
                coma.forma) * 0.62f;

            si (latus < 0.5f)
            {
                latus = 0.5f;
            }
            _glebam_foliorum(&o, _trunci_punctum(&t, (coma.initium
                + t_nuclei * coma.altitudo - t.pes.y) / t.altitudo),
                latus, FALSUM);
        }
    }
    /* apex */
    _glebam_foliorum(&o, stereometria_vector(
        _trunci_punctum(&t, 1.0f).x,
        mensurae.altitudo - gleba * 0.75f,
        _trunci_punctum(&t, 1.0f).z), gleba * 1.15f, VERUM);
    redde statua_structor_finire(o.structor);
}

constans Genitor*
genitor_acer (vacuum)
{
    hic_manens constans Genitor ACER = {
        "acer", "sugar maple", PARAMETRA_ACERIS, PARAMETRA, _gignere,
        NIHIL, NIHIL, FALSUM
    };

    redde &ACER;
}
