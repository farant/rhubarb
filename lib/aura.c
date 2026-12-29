/* aura.c - aura (vide include/aura.h et lib/aura.worklog.md) */
#include "aura.h"
#include <string.h>

/* mores ordinarii: numeri quos homo temperat, omnes hic */
hic_manens constans AuraMores ORDINARII = {
    /* metae generum: nubes, praecipitatio, umor, ventus */
    {
        { 0.05f, 0.00f, 0.00f, 1.00f },     /* serena */
        { 0.85f, 0.00f, 0.00f, 1.25f },     /* nubila */
        { 0.95f, 0.45f, 1.00f, 1.50f },     /* pluvia */
        { 1.00f, 1.00f, 1.00f, 2.60f },     /* imber */
        { 0.92f, 0.60f, 0.00f, 1.30f }      /* nix */
    },
    /* pondera generum: serena, nubila, pluvia, imber */
    {
        { 0.40f, 0.25f, 0.27f, 0.08f },     /* ver */
        { 0.58f, 0.20f, 0.12f, 0.10f },     /* aestas */
        { 0.38f, 0.30f, 0.24f, 0.08f },     /* autumnus */
        { 0.45f, 0.25f, 0.25f, 0.05f }      /* hiems */
    },
    50.0f,      /* tempus_nubium */
    25.0f,      /* tempus_pluviae */
    20.0f,      /* tempus_venti */
    40.0f,      /* tempus_madescendi */
    360.0f,     /* tempus_siccandi */
    0.60f,      /* nubes_pluviae */
    0.03f,      /* serena_minima */
    0.42f,      /* serena_spatium */
    0.50f,      /* serena_maxima */
    0.45f,      /* tectum_initium */
    0.40f,      /* tectum_spatium */
    0.92f,      /* sol_tecti */
    0.50f,      /* sol_pluviae */
    0.40f,      /* caelum_tecti */
    0.25f,      /* caelum_pluviae */
    0.28f,      /* pictum_tecti */
    0.14f,      /* pictum_pluviae */
    1.20f,      /* nebula_tecti */
    3.50f,      /* nebula_pluviae */
    0.50f,      /* discus_initium */
    0.30f       /* discus_spatium */
};

/* CONSTANTIA: formae regularum, non temperanda */

/* locus aridus (0) pondera pluviae et nubium dimidiat, umidus (1)
 * sesqui facit */
#define LOCI_FUNDAMENTUM    0.5f

/* infra hanc vim nihil iam cadit (nix et pluvia non miscentur) */
#define PLUVIA_NULLA        0.02f

/* supra hanc vim pluvia solum madefacit */
#define PLUVIA_MADEFACIENS  0.05f

/* pluvia tenuis quoque madefacit: celeritas ab hac parte incipit */
#define UMOR_MINIMUS        0.3f

/* finis venti in meta propria */
#define VENTUS_MAXIMUS      4.0f

/* gradus longissimus unius partis */
#define GRADUS_MAXIMUS      0.5f

hic_manens constans character* constans TITULI[AURA_GENERA] = {
    "serena", "nubila", "pluvia", "imber", "nix"
};

interior f32
_inter (
    f32 v,
    f32 infra,
    f32 supra)
{
    redde v < infra ? infra : v > supra ? supra : v;
}

/* mixtio integrorum: ex quattuor numeris unum bene sparsum */
interior i32
_miscere (
    i32 a,
    i32 b,
    i32 c,
    i32 d)
{
    i32 h = a * 0x9E3779B1u;

    h ^= b + 0x7F4A7C15u + (h << VI) + (h >> II);
    h ^= c + 0x165667B1u + (h << VI) + (h >> II);
    h ^= d + 0x27D4EB2Fu + (h << VI) + (h >> II);
    h ^= h >> XVI;
    h *= 0x85EBCA6Bu;
    h ^= h >> XIII;
    h *= 0xC2B2AE35u;
    h ^= h >> XVI;
    redde h;
}

/* v ad metam per dt, tempore characteristico 'tempus' (pars viae
 * dt / tempus, numquam ultra metam) */
interior f32
_accedere (
    f32 v,
    f32 meta,
    f32 dt,
    f32 tempus)
{
    f32 pars = dt / tempus;

    si (pars > 1.0f)
    {
        pars = 1.0f;
    }
    redde v + (meta - v) * pars;
}

/* quanta pars spatii ab initio transita sit, 0 .. 1; spatium nullum:
 * gradus subitus */
interior f32
_transitus (
    f32 v,
    f32 initium,
    f32 spatium)
{
    si (!(spatium > 0.0f))
    {
        redde v > initium ? 1.0f : 0.0f;
    }
    redde _inter((v - initium) / spatium, 0.0f, 1.0f);
}

interior constans AuraMores*
_mores (
    constans AuraMores* mores)
{
    redde mores ? mores : &ORDINARII;
}

AuraMores
aura_mores_ordinarii (vacuum)
{
    redde ORDINARII;
}

AuraNumeri
aura_meta (
    s32 genus)
{
    redde aura_meta_morum(NIHIL, genus);
}

AuraNumeri
aura_meta_morum (
    constans AuraMores* mores,
                   s32  genus)
{
    si (genus < ZEPHYRUM || genus >= AURA_GENERA)
    {
        genus = AURA_SERENA;
    }
    redde _mores(mores)->metae[genus];
}

s32
aura_genus_partis (
    i32 semen,
    s32 tempus_anni,
    f32 locus,
    i32 dies,
    i32 pars)
{
    redde aura_genus_partis_morum(NIHIL, semen, tempus_anni, locus,
        dies, pars);
}

s32
aura_genus_partis_morum (
    constans AuraMores* mores,
                   i32  semen,
                   s32  tempus_anni,
                   f32  locus,
                   i32  dies,
                   i32  pars)
{
    f32 pondera[AURA_SORTIUM];
    f32 summa = 0.0f;
    f32 sors;
    f32 umidum;
    s32 genus = AURA_SERENA;
    s32 k;

    si (tempus_anni < ZEPHYRUM || tempus_anni >= AURA_TEMPORA_ANNI)
    {
        tempus_anni = I;
    }
    locus = _inter(locus, 0.0f, 1.0f);
    /* locus umidus pluviam et nubes auget (ad dimidium .. sesqui),
     * aridus minuit; serenitas reliquum tenet */
    umidum = LOCI_FUNDAMENTUM + locus;
    per (k = ZEPHYRUM; k < AURA_SORTIUM; k++)
    {
        pondera[k] = _mores(mores)->pondera[tempus_anni][k];
        si (k != AURA_SERENA)
        {
            pondera[k] *= umidum;
        }
        summa += pondera[k];
    }
    si (!(summa > 0.0f))
    {
        redde AURA_SERENA;
    }
    sors = (f32)(_miscere(semen, (i32)tempus_anni, dies, pars)
        >> VIII) / 16777216.0f * summa;
    per (k = ZEPHYRUM; k < AURA_SORTIUM; k++)
    {
        genus = k;
        si (sors < pondera[k])
        {
            frange;
        }
        sors -= pondera[k];
    }
    si (   tempus_anni == III
        && (genus == AURA_PLUVIA || genus == AURA_IMBER))
    {
        genus = AURA_NIX;
    }
    redde genus;
}

AuraNumeri
aura_meta_partis (
    i32  semen,
    s32  tempus_anni,
    f32  locus,
    i32  dies,
    i32  pars,
    s32* genus)
{
    redde aura_meta_partis_morum(NIHIL, semen, tempus_anni, locus,
        dies, pars, genus);
}

AuraNumeri
aura_meta_partis_morum (
    constans AuraMores* mores,
                   i32  semen,
                   s32  tempus_anni,
                   f32  locus,
                   i32  dies,
                   i32  pars,
                   s32* genus)
{
    constans AuraMores* m = _mores(mores);
                   s32  g = aura_genus_partis_morum(m, semen,
                       tempus_anni, locus, dies, pars);
            AuraNumeri n = aura_meta_morum(m, g);

    si (genus)
    {
        *genus = g;
    }
    si (g == AURA_SERENA)
    {
        /* sors alia quam generis (semen mutatum); quadrata, ut
         * caelum fere vacuum saepius sit quam nubes sparsae */
        f32 sors = (f32)(_miscere(semen ^ 0x5BD1E995u,
            (i32)tempus_anni, dies, pars) >> VIII) / 16777216.0f;

        n.nubes = m->serena_minima + m->serena_spatium
            * (LOCI_FUNDAMENTUM + _inter(locus, 0.0f,
            1.0f)) * sors * sors;
        si (n.nubes > m->serena_maxima)
        {
            n.nubes = m->serena_maxima;
        }
    }
    redde n;
}

vacuum
aura_metam_propriam_ponere (
          Aura* aura,
           s32  genus,
    AuraNumeri  meta)
{
    si (!aura)
    {
        redde;
    }
    si (genus < ZEPHYRUM || genus >= AURA_GENERA)
    {
        genus = AURA_SERENA;
    }
    meta.nubes          = _inter(meta.nubes, 0.0f, 1.0f);
    meta.praecipitatio  = _inter(meta.praecipitatio, 0.0f, 1.0f);
    meta.umor           = _inter(meta.umor, 0.0f, 1.0f);
    meta.ventus         = _inter(meta.ventus, 0.0f, VENTUS_MAXIMUS);
    aura->genus         = genus;
    aura->meta          = meta;
    /* nix et pluvia non miscentur: genus novum naturam mutat cum
     * praecipitatio vetus desiit, aut statim si nulla cadit */
    si (   aura->meta.praecipitatio > 0.0f
        && aura->status.praecipitatio <= PLUVIA_NULLA)
    {
        aura->nivalis = genus == AURA_NIX;
    }
}

vacuum
aura_metam_ponere (
    Aura* aura,
     s32  genus)
{
    aura_metam_propriam_ponere(aura, genus,
        aura_meta_morum(aura ? aura->mores : NIHIL, genus));
}

vacuum
aura_initiare (
    Aura* aura,
     s32  genus)
{
    aura_initiare_morum(aura, NIHIL, genus);
}

vacuum
aura_initiare_morum (
                  Aura* aura,
    constans AuraMores* mores,
                   s32  genus)
{
    si (!aura)
    {
        redde;
    }
    memset(aura, ZEPHYRUM, magnitudo(*aura));
    aura->mores = mores;
    aura_metam_ponere(aura, genus);
    aura->status   = aura->meta;
    aura->nivalis  = aura->genus == AURA_NIX;
}

interior vacuum
_gradus (
    Aura* aura,
     f32  dt)
{
             AuraNumeri* s       = &aura->status;
    constans  AuraMores* m       = _mores(aura->mores);
                    f32  pluvia  = aura->meta.praecipitatio;
                    f32  umor;

    s->nubes   = _accedere(s->nubes, aura->meta.nubes, dt,
        m->tempus_nubium);
    s->ventus  = _accedere(s->ventus, aura->meta.ventus, dt,
        m->tempus_venti);
    /* pluvia nubes densas exspectat; et genus alterius naturae
     * (nix post pluviam) veterem primum finire sinit */
    si (   s->nubes < m->nubes_pluviae
        || (   pluvia > 0.0f
            && aura->nivalis != (aura->genus == AURA_NIX)))
    {
        pluvia = 0.0f;
    }
    s->praecipitatio = _accedere(s->praecipitatio, pluvia, dt,
        m->tempus_pluviae);
    si (   s->praecipitatio <= PLUVIA_NULLA
        && aura->meta.praecipitatio > 0.0f)
    {
        aura->nivalis = aura->genus == AURA_NIX;
    }
    /* solum pluvia madescit (nix non madefacit), aliter siccatur */
    umor = aura->nivalis ? 0.0f : s->praecipitatio
        > PLUVIA_MADEFACIENS ? 1.0f
        : 0.0f;
    s->umor = _accedere(s->umor, umor, dt,
        umor > s->umor ? m->tempus_madescendi / (UMOR_MINIMUS
            + s->praecipitatio)
            : m->tempus_siccandi);
}

vacuum
aura_gradi (
    Aura* aura,
     f32  dt)
{
    si (!aura || !(dt > 0.0f))
    {
        redde;
    }
    dum (dt > GRADUS_MAXIMUS)
    {
        _gradus(aura, GRADUS_MAXIMUS);
        dt -= GRADUS_MAXIMUS;
    }
    _gradus(aura, dt);
}

AuraEffectus
aura_effectus (
    constans Aura* aura)
{
    constans AuraMores* m;
          AuraEffectus  e;
                   f32  nubes;
                   f32  tectum;
                   f32  pluvia;

    e.sol      = 1.0f;
    e.caelum   = 1.0f;
    e.pictum   = 1.0f;
    e.griseum  = 0.0f;
    e.discus   = 1.0f;
    e.nebula   = 1.0f;
    e.ventus   = 1.0f;
    e.pluvia   = 0.0f;
    e.nix      = 0.0f;
    e.umor     = 0.0f;
    si (!aura)
    {
        redde e;
    }
    m       = _mores(aura->mores);
    nubes   = _inter(aura->status.nubes, 0.0f, 1.0f);
    pluvia  = _inter(aura->status.praecipitatio, 0.0f, 1.0f);
    /* nubes SPARSAE caelum non mutant: inter eas apertum manet, et
     * umbrae singularum lucem minuunt (pictrix). Tectum est pars qua
     * caelum clausum est */
    tectum  = _transitus(nubes, m->tectum_initium, m->tectum_spatium);
    /* nubes solem directum fere tollunt (umbrae cum eo evanescunt);
     * lux eius diffusa de caelo toto venit, ergo lux caeli CRESCIT,
     * ne terra sub nubibus nocti similis sit. Pluvia utrumque
     * obscurat. Caelum pictum ipsum obscurius fit */
    e.sol = (1.0f - m->sol_tecti * tectum * tectum) * (1.0f
        - m->sol_pluviae * pluvia);
    e.caelum   = (1.0f + m->caelum_tecti * tectum)
        * (1.0f - m->caelum_pluviae * pluvia);
    e.pictum   = (1.0f - m->pictum_tecti * tectum)
        * (1.0f - m->pictum_pluviae * pluvia);
    e.griseum  = tectum;
    e.discus   = 1.0f - _transitus(nubes, m->discus_initium,
        m->discus_spatium);
    e.nebula   = 1.0f + m->nebula_tecti * tectum
        + m->nebula_pluviae * pluvia;
    e.ventus  = aura->status.ventus;
    e.pluvia  = aura->nivalis ? 0.0f : pluvia;
    e.nix     = aura->nivalis ? pluvia : 0.0f;
    e.umor    = _inter(aura->status.umor, 0.0f, 1.0f);
    redde e;
}

constans character*
aura_generis_titulus (
    s32 genus)
{
    si (genus < ZEPHYRUM || genus >= AURA_GENERA)
    {
        redde "ignota";
    }
    redde TITULI[genus];
}
