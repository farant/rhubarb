/* aura.c - aura (vide include/aura.h et lib/aura.worklog.md) */
#include "aura.h"
#include <string.h>

/* metae generum: nubes, praecipitatio, umor, ventus */
hic_manens constans f32 METAE[AURA_GENERA][IV] = {
    { 0.05f, 0.00f, 0.00f, 1.00f },     /* serena */
    { 0.85f, 0.00f, 0.00f, 1.25f },     /* nubila */
    { 0.95f, 0.45f, 1.00f, 1.50f },     /* pluvia */
    { 1.00f, 1.00f, 1.00f, 2.60f },     /* imber */
    { 0.92f, 0.60f, 0.00f, 1.30f }      /* nix */
};

/* pondera generum per tempus anni in loco medio (locus 0.5):
 * serena, nubila, pluvia, imber. Hieme pluvia et imber nix fiunt */
hic_manens constans f32 PONDERA[AURA_TEMPORA_ANNI][IV] = {
    { 0.40f, 0.25f, 0.27f, 0.08f },     /* ver */
    { 0.58f, 0.20f, 0.12f, 0.10f },     /* aestas */
    { 0.38f, 0.30f, 0.24f, 0.08f },     /* autumnus */
    { 0.45f, 0.25f, 0.25f, 0.05f }      /* hiems */
};

/* tempora (secundae) quibus numerus ad metam accedit */
#define TEMPUS_NUBIUM       50.0f
#define TEMPUS_PLUVIAE      25.0f
#define TEMPUS_VENTI        20.0f
#define TEMPUS_MADESCENDI   40.0f
#define TEMPUS_SICCANDI     360.0f

/* pluvia non cadit donec nubes hanc partem tegunt */
#define NUBES_PLUVIAE       0.60f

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

AuraNumeri
aura_meta (
    s32 genus)
{
    AuraNumeri n;

    si (genus < ZEPHYRUM || genus >= AURA_GENERA)
    {
        genus = AURA_SERENA;
    }
    n.nubes          = METAE[genus][ZEPHYRUM];
    n.praecipitatio  = METAE[genus][I];
    n.umor           = METAE[genus][II];
    n.ventus         = METAE[genus][III];
    redde n;
}

s32
aura_genus_partis (
    i32 semen,
    s32 tempus_anni,
    f32 locus,
    i32 dies,
    i32 pars)
{
    f32 pondera[IV];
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
    umidum = 0.5f + locus;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        pondera[k] = PONDERA[tempus_anni][k];
        si (k != AURA_SERENA)
        {
            pondera[k] *= umidum;
        }
        summa += pondera[k];
    }
    sors = (f32)(_miscere(semen, (i32)tempus_anni, dies, pars)
        >> VIII) / 16777216.0f * summa;
    per (k = ZEPHYRUM; k < IV; k++)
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

vacuum
aura_metam_ponere (
    Aura* aura,
     s32  genus)
{
    si (!aura)
    {
        redde;
    }
    si (genus < ZEPHYRUM || genus >= AURA_GENERA)
    {
        genus = AURA_SERENA;
    }
    aura->genus  = genus;
    aura->meta   = aura_meta(genus);
    /* nix et pluvia non miscentur: genus novum naturam mutat cum
     * praecipitatio vetus desiit, aut statim si nulla cadit */
    si (   aura->meta.praecipitatio > 0.0f
        && aura->status.praecipitatio <= 0.02f)
    {
        aura->nivalis = genus == AURA_NIX;
    }
}

vacuum
aura_initiare (
    Aura* aura,
     s32  genus)
{
    si (!aura)
    {
        redde;
    }
    memset(aura, ZEPHYRUM, magnitudo(*aura));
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
           f32  pluvia  = aura->meta.praecipitatio;
           f32  umor;

    s->nubes   = _accedere(s->nubes, aura->meta.nubes, dt,
        TEMPUS_NUBIUM);
    s->ventus  = _accedere(s->ventus, aura->meta.ventus, dt,
        TEMPUS_VENTI);
    /* pluvia nubes densas exspectat; et genus alterius naturae
     * (nix post pluviam) veterem primum finire sinit */
    si (   s->nubes < NUBES_PLUVIAE
        || (   pluvia > 0.0f
            && aura->nivalis != (aura->genus == AURA_NIX)))
    {
        pluvia = 0.0f;
    }
    s->praecipitatio = _accedere(s->praecipitatio, pluvia, dt,
        TEMPUS_PLUVIAE);
    si (s->praecipitatio <= 0.02f && aura->meta.praecipitatio > 0.0f)
    {
        aura->nivalis = aura->genus == AURA_NIX;
    }
    /* solum pluvia madescit (nix non madefacit), aliter siccatur */
    umor = aura->nivalis ? 0.0f : s->praecipitatio > 0.05f ? 1.0f
        : 0.0f;
    s->umor = _accedere(s->umor, umor, dt,
        umor > s->umor ? TEMPUS_MADESCENDI / (0.3f + s->praecipitatio)
            : TEMPUS_SICCANDI);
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
    AuraEffectus e;
             f32 nubes;
             f32 pluvia;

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
    nubes   = _inter(aura->status.nubes, 0.0f, 1.0f);
    pluvia  = _inter(aura->status.praecipitatio, 0.0f, 1.0f);
    /* nubes solem directum fere tollunt (umbrae cum eo evanescunt);
     * lux eius diffusa de caelo toto venit, ergo lux caeli CRESCIT,
     * ne terra sub nubibus nocti similis sit. Pluvia utrumque
     * obscurat. Caelum pictum ipsum obscurius fit */
    e.sol = (1.0f - 0.92f * nubes * nubes) * (1.0f
        - 0.5f * pluvia);
    e.caelum   = (1.0f + 0.40f * nubes) * (1.0f - 0.25f * pluvia);
    e.pictum   = (1.0f - 0.28f * nubes) * (1.0f - 0.14f * pluvia);
    e.griseum  = nubes;
    e.discus   = 1.0f - _inter((nubes - 0.2f) / 0.5f, 0.0f, 1.0f);
    e.nebula   = 1.0f + 1.2f * nubes + 3.5f * pluvia;
    e.ventus   = aura->status.ventus;
    e.pluvia   = aura->nivalis ? 0.0f : pluvia;
    e.nix      = aura->nivalis ? pluvia : 0.0f;
    e.umor     = _inter(aura->status.umor, 0.0f, 1.0f);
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
