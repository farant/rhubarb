/* pictrix_ordo.c - ordo transituum quadri. Vide pictrix_ordo.h et
 * lib/pictrix_ordo.worklog.md. */
#include "pictrix_ordo.h"
#include "pictrix_ordo_umbratores.h"
#include <string.h>

#define META_NULLA     (-I)
#define META_FENESTRA  (-II)

nomen structura {
         character titulus[PICTRIX_ORDO_TITULUS_MAXIMUS];
               i32 forma;
    PictrixTextura textura;
               i32 latitudo_fixa;  /* ZEPHYRUM: picturae */
               i32 altitudo_fixa;
               b32 scripta;        /* hoc quadro */
               b32 praeterita;     /* scriptor eius vacabat */
               b32 manet;          /* a quadro in quadrum */
               b32 picta;          /* transitus in eam scripsit ex quo
                                    * creata est */
} Meta;

nomen structura {
                  character  titulus[PICTRIX_ORDO_TITULUS_MAXIMUS];
                        s32  legit[PICTRIX_ORDO_LECTAE_MAXIMAE];
                        s32  color;
                        s32  profunditas;
                        b32  colorem_purgat;
                        f32  purgatio[IV];
                        b32  profunditatem_purgat;
    PictrixTransitusFunctio  functio;
                     vacuum* contextus;
      PictrixTransitusVacat  vacat;
                        b32  activus;
                        b32  cucurrit;      /* quadro ultimo */
} Transitus;

structura PictrixOrdo {
             Pictrix* pictrix;
                 i32  horologium_primum;
                Meta  metae[PICTRIX_ORDO_METAE_MAXIMAE];
                 i32  metarum;
           Transitus  transitus[PICTRIX_ORDO_TRANSITUS_MAXIMI];
                 i32  transituum;
                 i32  latitudo;
                 i32  altitudo;
                 i32  fenestrae_latitudo;   /* rectangulum picturae */
                 i32  fenestrae_altitudo;
                 f32  scala;        /* metarum ad picturam; 0: I */
                 s32  monstrata;    /* index metae aut META_NULLA */
    PictrixApparatus  monstrator;
                 i32  cursus;
};

/* b3 monstratoris: structura GENERATA ex
 * lib/umbratores/monstrator.umbrator (ibi quid modus ferat);
 * textus HLSL eius in lib/pictrix_ordo_umbratores.c
 * (./tools/umbratores_generare.sh). Triangulum unum totum visum
 * tegit; sine verticibus. */
nomen UmbratorMonstratorMonstrator Monstratio;

interior b32
_titulus_valet (
    constans character* titulus)
{
    memoriae_index longitudo;

    si (!titulus)
    {
        redde FALSUM;
    }
    longitudo = strlen(titulus);
    redde longitudo > ZEPHYRUM
        && longitudo < PICTRIX_ORDO_TITULUS_MAXIMUS;
}

/* index metae; META_NULLA si ignota */
interior s32
_metam_quaerere (
    constans PictrixOrdo* ordo,
      constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; titulus && k < ordo->metarum; k++)
    {
        si (strcmp(ordo->metae[k].titulus, titulus) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde META_NULLA;
}

interior s32
_transitum_quaerere (
    constans PictrixOrdo* ordo,
      constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; titulus && k < ordo->transituum; k++)
    {
        si (strcmp(ordo->transitus[k].titulus, titulus) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde -I;
}

interior b32
_monstratorem_creare (
    PictrixOrdo* ordo)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus         = "pictrix_ordo: monstrator";
    d.fons_hlsl       = UMBRATOR_MONSTRATOR_HLSL;
    d.fons_metal      = UMBRATOR_MONSTRATOR_METAL;
    d.facies          = PICTRIX_FACIES_AMBAE;
    ordo->monstrator  = pictrix_apparatum_creare(ordo->pictrix, &d);
    redde ordo->monstrator.ansa != ZEPHYRUM;
}

PictrixOrdo*
pictrix_ordo_creare (
    Piscina* piscina,
    Pictrix* pictrix,
        i32  horologium_primum)
{
    PictrixOrdo* ordo;

    si (   !piscina || !pictrix
        || horologium_primum + PICTRIX_ORDO_TRANSITUS_MAXIMI + I
            > PICTRIX_HOROLOGIA)
    {
        redde NIHIL;
    }
    ordo = (PictrixOrdo*)piscina_allocare_ordinatum(piscina,
        magnitudo(PictrixOrdo), VIII);
    si (!ordo)
    {
        redde NIHIL;
    }
    memset(ordo, ZEPHYRUM, magnitudo(PictrixOrdo));
    ordo->pictrix            = pictrix;
    ordo->horologium_primum  = horologium_primum;
    ordo->monstrata          = META_NULLA;
    pictrix_horologium_nominare(pictrix, horologium_primum
        + PICTRIX_ORDO_TRANSITUS_MAXIMI, "monstrare");
    redde _monstratorem_creare(ordo) ? ordo : NIHIL;
}

interior vacuum
_metas_solvere (
    PictrixOrdo* ordo,
            b32  omnes)     /* FALSUM: servatae manent */
{
    i32 k;

    per (k = ZEPHYRUM; k < ordo->metarum; k++)
    {
        si (!omnes && ordo->metae[k].manet)
        {
            perge;
        }
        pictrix_texturam_solvere(ordo->pictrix,
            ordo->metae[k].textura);
        ordo->metae[k].textura.ansa  = ZEPHYRUM;
        ordo->metae[k].scripta       = FALSUM;
        ordo->metae[k].picta         = FALSUM;
    }
    ordo->latitudo = ZEPHYRUM;
    ordo->altitudo = ZEPHYRUM;
}

vacuum
pictrix_ordo_destruere (
    PictrixOrdo* ordo)
{
    si (!ordo || !ordo->pictrix)
    {
        redde;
    }
    _metas_solvere(ordo, VERUM);
    pictrix_apparatum_solvere(ordo->pictrix, ordo->monstrator);
    memset(ordo, ZEPHYRUM, magnitudo(PictrixOrdo));
}

b32
pictrix_ordo_restituere (
    PictrixOrdo* ordo)
{
    i32 k;

    si (!ordo || !ordo->pictrix)
    {
        redde FALSUM;
    }
    /* ansae irritae: obliviscimur, non solvimus */
    per (k = ZEPHYRUM; k < ordo->metarum; k++)
    {
        ordo->metae[k].textura.ansa  = ZEPHYRUM;
        ordo->metae[k].scripta       = FALSUM;
    }
    ordo->latitudo = ZEPHYRUM;
    ordo->altitudo = ZEPHYRUM;
    redde _monstratorem_creare(ordo);
}

interior b32
_metam_declarare (
           PictrixOrdo* ordo,
    constans character* titulus,
                   i32  forma,
                   i32  latitudo,
                   i32  altitudo)
{
    Meta* m;

    si (   !ordo || !ordo->pictrix || !_titulus_valet(titulus)
        || strcmp(titulus, PICTRIX_ORDO_FENESTRA) == ZEPHYRUM
        || ordo->metarum >= PICTRIX_ORDO_METAE_MAXIMAE
        || _metam_quaerere(ordo, titulus) != META_NULLA
        || (   forma != PICTRIX_META_RGBA8
            && forma != PICTRIX_META_RGBA16F
            && forma != PICTRIX_META_PROFUNDITAS))
    {
        redde FALSUM;
    }
    m = &ordo->metae[ordo->metarum++];
    memset(m, ZEPHYRUM, magnitudo(Meta));
    strcpy(m->titulus, titulus);
    m->forma          = forma;
    m->latitudo_fixa  = latitudo;
    m->altitudo_fixa  = altitudo;
    /* metae magnitudine sequenti creantur */
    si (ordo->latitudo != ZEPHYRUM)
    {
        _metas_solvere(ordo, FALSUM);
    }
    redde VERUM;
}

b32
pictrix_ordo_metam_declarare (
           PictrixOrdo* ordo,
    constans character* titulus,
                   i32  forma)
{
    redde _metam_declarare(ordo, titulus, forma, ZEPHYRUM, ZEPHYRUM);
}

b32
pictrix_ordo_metam_fixam_declarare (
           PictrixOrdo* ordo,
    constans character* titulus,
                   i32  forma,
                   i32  latitudo,
                   i32  altitudo)
{
    redde latitudo != ZEPHYRUM && altitudo != ZEPHYRUM
        && _metam_declarare(ordo, titulus, forma, latitudo, altitudo);
}

/* nomen metae scriptae in indicem; FALSUM si prava. profunda: locus
 * profunditatis (forma profunditatis poscitur, fenestra negatur) */
interior b32
_scriptam_solvere (
    constans PictrixOrdo* ordo,
      constans character* titulus,
                     b32  profunda,
                     s32* index)
{
    *index = META_NULLA;
    si (!titulus)
    {
        redde VERUM;
    }
    si (strcmp(titulus, PICTRIX_ORDO_FENESTRA) == ZEPHYRUM)
    {
        *index = META_FENESTRA;
        redde !profunda;
    }
    *index = _metam_quaerere(ordo, titulus);
    si (*index == META_NULLA)
    {
        redde FALSUM;
    }
    redde (ordo->metae[*index].forma == PICTRIX_META_PROFUNDITAS)
        == (profunda ? VERUM : FALSUM);
}

b32
pictrix_ordo_transitum_addere (
                           PictrixOrdo* ordo,
    constans PictrixTransitusDescriptio* d)
{
    Transitus t;
          i32 k;

    si (   !ordo || !ordo->pictrix || !d || !d->functio
        || !_titulus_valet(d->titulus)
        || ordo->transituum >= PICTRIX_ORDO_TRANSITUS_MAXIMI
        || _transitum_quaerere(ordo, d->titulus) >= 0)
    {
        redde FALSUM;
    }
    memset(&t, ZEPHYRUM, magnitudo(t));
    strcpy(t.titulus, d->titulus);
    si (   !_scriptam_solvere(ordo, d->color, FALSUM, &t.color)
        || !_scriptam_solvere(ordo, d->profunditas, VERUM,
            &t.profunditas)
        || (t.color == META_NULLA && t.profunditas == META_NULLA)
        || (t.color == META_FENESTRA && t.profunditas != META_NULLA)
        || (   t.color >= 0 && t.profunditas >= 0
            && (   ordo->metae[t.color].latitudo_fixa
                    != ordo->metae[t.profunditas].latitudo_fixa
                || ordo->metae[t.color].altitudo_fixa
                    != ordo->metae[t.profunditas].altitudo_fixa)))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < PICTRIX_ORDO_LECTAE_MAXIMAE; k++)
    {
        t.legit[k] = META_NULLA;
        si (!d->legit[k])
        {
            perge;
        }
        t.legit[k] = _metam_quaerere(ordo, d->legit[k]);
        si (   t.legit[k] == META_NULLA || t.legit[k] == t.color
            || t.legit[k] == t.profunditas)
        {
            redde FALSUM;
        }
    }
    t.colorem_purgat        = d->colorem_purgat;
    t.profunditatem_purgat  = d->profunditatem_purgat;
    memcpy(t.purgatio, d->purgatio, magnitudo(t.purgatio));
    t.functio    = d->functio;
    t.contextus  = d->contextus;
    t.vacat      = d->vacat;
    t.activus    = VERUM;
    pictrix_horologium_nominare(ordo->pictrix,
        ordo->horologium_primum + ordo->transituum, t.titulus);
    ordo->transitus[ordo->transituum++]  = t;
    redde VERUM;
}

/* metas ad magnitudinem aptare; FALSUM si creari non possunt */
interior b32
_metas_aptare (
    PictrixOrdo* ordo,
            i32  latitudo,
            i32  altitudo)
{
    i32 k;

    si (ordo->latitudo == latitudo && ordo->altitudo == altitudo)
    {
        redde VERUM;
    }
    _metas_solvere(ordo, FALSUM);
    per (k = ZEPHYRUM; k < ordo->metarum; k++)
    {
        si (ordo->metae[k].textura.ansa != ZEPHYRUM)
        {
            perge;
        }
        ordo->metae[k].textura = pictrix_metam_creare(ordo->pictrix,
            ordo->metae[k].titulus,
            ordo->metae[k].latitudo_fixa ? ordo->metae[k].latitudo_fixa
                : latitudo,
            ordo->metae[k].altitudo_fixa ? ordo->metae[k].altitudo_fixa
                : altitudo,
            ordo->metae[k].forma);
        si (ordo->metae[k].textura.ansa == ZEPHYRUM)
        {
            _metas_solvere(ordo, VERUM);
            redde FALSUM;
        }
    }
    ordo->latitudo = latitudo;
    ordo->altitudo = altitudo;
    redde VERUM;
}

hic_manens constans f32 PURGATIO_NULLA[IV] = {
    0.0f, 0.0f, 0.0f, 0.0f
};

/* metam nondum scriptam vacuam facere: nihil ex quadro priore */
interior vacuum
_metam_vacuare (
    PictrixOrdo* ordo,
            s32  index)
{
              PictrixTextura  nulla;
                        Meta* m;

    si (index < 0 || ordo->metae[index].scripta)
    {
        redde;
    }
    m           = &ordo->metae[index];
    nulla.ansa  = ZEPHYRUM;
    si (m->forma == PICTRIX_META_PROFUNDITAS)
    {
        (vacuum)pictrix_metam_ponere(ordo->pictrix, nulla, m->textura,
            NIHIL, VERUM);
    }
    alioquin
    {
        (vacuum)pictrix_metam_ponere(ordo->pictrix, m->textura, nulla,
            PURGATIO_NULLA, FALSUM);
    }
    m->scripta = VERUM;
}

interior vacuum
_transitum_currere (
          PictrixOrdo* ordo,
                  i32  index,
                  i32  x,
                  i32  y,
      constans vacuum* quadrum)
{
           Transitus* t = &ordo->transitus[index];
    PictrixTransitus  status;
      PictrixTextura  color;
      PictrixTextura  profunditas;
                 s32  scripta;
                 b32  colorem_purgat;
                 b32  profunditatem_purgat;
                 i32  k;

    memset(&status, ZEPHYRUM, magnitudo(status));
    per (k = ZEPHYRUM; k < PICTRIX_ORDO_LECTAE_MAXIMAE; k++)
    {
        /* praeterita: lectori ansa ZEPHYRA, sine purgatione */
        si (   t->legit[k] >= 0
            && (ordo->metae[t->legit[k]].scripta
                || !ordo->metae[t->legit[k]].praeterita))
        {
            _metam_vacuare(ordo, t->legit[k]);
            status.lectae[k] = ordo->metae[t->legit[k]].textura;
        }
    }
    color.ansa            = ZEPHYRUM;
    profunditas.ansa      = ZEPHYRUM;
    colorem_purgat        = FALSUM;
    profunditatem_purgat  = FALSUM;
    si (t->color >= 0)
    {
        color           = ordo->metae[t->color].textura;
        colorem_purgat  = t->colorem_purgat
            || !ordo->metae[t->color].scripta;
        ordo->metae[t->color].scripta  = VERUM;
        ordo->metae[t->color].picta    = VERUM;
    }
    si (t->profunditas >= 0)
    {
        profunditas           = ordo->metae[t->profunditas].textura;
        profunditatem_purgat  = t->profunditatem_purgat
            || !ordo->metae[t->profunditas].scripta;
        ordo->metae[t->profunditas].scripta  = VERUM;
        ordo->metae[t->profunditas].picta    = VERUM;
    }
    si (!pictrix_metam_ponere(ordo->pictrix, color, profunditas,
        colorem_purgat ? (t->colorem_purgat ? t->purgatio
            : PURGATIO_NULLA) : NIHIL, profunditatem_purgat))
    {
        redde;
    }
    si (t->color == META_FENESTRA)
    {
        pictrix_visum_ponere(ordo->pictrix, x, y,
            ordo->fenestrae_latitudo, ordo->fenestrae_altitudo);
    }
    status.pictrix   = ordo->pictrix;
    status.latitudo  = ordo->latitudo;
    status.altitudo  = ordo->altitudo;
    scripta          = t->color >= 0 ? t->color : t->profunditas;
    status.metae_latitudo  = scripta >= 0
        && ordo->metae[scripta].latitudo_fixa != ZEPHYRUM
        ? ordo->metae[scripta].latitudo_fixa : ordo->latitudo;
    status.metae_altitudo  = scripta >= 0
        && ordo->metae[scripta].altitudo_fixa != ZEPHYRUM
        ? ordo->metae[scripta].altitudo_fixa : ordo->altitudo;
    status.contextus  = t->contextus;
    status.quadrum    = quadrum;
    pictrix_horologium_incipere(ordo->pictrix,
        ordo->horologium_primum + index);
    t->functio(&status);
    pictrix_horologium_finire(ordo->pictrix,
        ordo->horologium_primum + index);
    t->cucurrit = VERUM;
    ordo->cursus++;
}

interior vacuum
_metam_monstrare (
    PictrixOrdo* ordo,
            i32  x,
            i32  y)
{
     PictrixTextura  nulla;
      PictrixPictio  pictio;
         Monstratio  propria;
               Meta* m = &ordo->metae[ordo->monstrata];

    _metam_vacuare(ordo, ordo->monstrata);
    nulla.ansa = ZEPHYRUM;
    si (!pictrix_metam_ponere(ordo->pictrix, nulla, nulla, NIHIL,
        FALSUM))
    {
        redde;
    }
    pictrix_visum_ponere(ordo->pictrix, x, y,
        ordo->fenestrae_latitudo, ordo->fenestrae_altitudo);
    memset(&propria, ZEPHYRUM, magnitudo(propria));
    propria.modus[0] = m->forma == PICTRIX_META_PROFUNDITAS ? 2.0f
        : m->forma == PICTRIX_META_RGBA16F ? 1.0f : 0.0f;
    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus        = ordo->monstrator;
    pictio.numerus          = III;
    pictio.texturae[0]      = m->textura;
    pictio.captores[0]      = PICTRIX_CAPTOR_PUNCTUM;
    pictio.propria          = &propria;
    pictio.propria_mensura  = (i32)magnitudo(propria);
    pictrix_horologium_incipere(ordo->pictrix,
        ordo->horologium_primum + PICTRIX_ORDO_TRANSITUS_MAXIMI);
    (vacuum)pictrix_pingere(ordo->pictrix, &pictio, I);
    pictrix_horologium_finire(ordo->pictrix,
        ordo->horologium_primum + PICTRIX_ORDO_TRANSITUS_MAXIMI);
}

vacuum
pictrix_ordo_scalam_ponere (
    PictrixOrdo* ordo,
            f32  scala)
{
    si (ordo)
    {
        ordo->scala = scala > 0.0f && scala < 1.0f ? scala : 0.0f;
    }
}

i32
pictrix_ordo_ad_scalam (
    constans PictrixOrdo* ordo,
                     i32  latus)
{
    i32 n;

    si (!ordo || ordo->scala <= 0.0f)
    {
        redde latus;
    }
    n = (i32)((f32)latus * ordo->scala + 0.5f);
    redde n > ZEPHYRUM ? n : (latus > ZEPHYRUM ? I : ZEPHYRUM);
}

b32
pictrix_ordo_metam_mensurare (
           PictrixOrdo* ordo,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo)
{
    s32 k = ordo && titulus ? _metam_quaerere(ordo, titulus)
        : META_NULLA;

    si (   k == META_NULLA || (latitudo == ZEPHYRUM)
        != (altitudo == ZEPHYRUM))
    {
        redde FALSUM;
    }
    si (   ordo->metae[k].latitudo_fixa != latitudo
        || ordo->metae[k].altitudo_fixa != altitudo)
    {
        ordo->metae[k].latitudo_fixa = latitudo;
        ordo->metae[k].altitudo_fixa = altitudo;
        pictrix_texturam_solvere(ordo->pictrix, ordo->metae[k].textura);
        ordo->metae[k].textura.ansa  = ZEPHYRUM;
        ordo->metae[k].scripta       = FALSUM;
        ordo->metae[k].picta         = FALSUM;
        _metas_solvere(ordo, FALSUM);
    }
    redde VERUM;
}

b32
pictrix_ordo_metam_servare (
           PictrixOrdo* ordo,
    constans character* titulus)
{
    s32 k = ordo && titulus ? _metam_quaerere(ordo, titulus)
        : META_NULLA;

    si (k == META_NULLA || ordo->metae[k].latitudo_fixa == ZEPHYRUM)
    {
        redde FALSUM;
    }
    ordo->metae[k].manet = VERUM;
    redde VERUM;
}

b32
pictrix_ordo_meta_integra (
    constans PictrixOrdo* ordo,
      constans character* titulus)
{
    s32 k = ordo && titulus ? _metam_quaerere(ordo, titulus)
        : META_NULLA;

    redde k != META_NULLA && ordo->metae[k].manet
        && ordo->metae[k].picta
        && ordo->metae[k].textura.ansa != ZEPHYRUM;
}

b32
pictrix_ordo_currere (
         PictrixOrdo* ordo,
                 i32  x,
                 i32  y,
                 i32  latitudo,
                 i32  altitudo,
     constans vacuum* quadrum)
{
    i32 k;

    si (   !ordo || !ordo->pictrix || latitudo == ZEPHYRUM
        || altitudo == ZEPHYRUM
        || !_metas_aptare(ordo,
               pictrix_ordo_ad_scalam(ordo, latitudo),
               pictrix_ordo_ad_scalam(ordo, altitudo)))
    {
        redde FALSUM;
    }
    ordo->fenestrae_latitudo = latitudo;
    ordo->fenestrae_altitudo = altitudo;
    per (k = ZEPHYRUM; k < ordo->metarum; k++)
    {
        ordo->metae[k].scripta     = ordo->metae[k].manet
            && ordo->metae[k].scripta;
        ordo->metae[k].praeterita  = FALSUM;
    }
    per (k = ZEPHYRUM; k < ordo->transituum; k++)
    {
        ordo->transitus[k].cucurrit = FALSUM;
        si (   !ordo->transitus[k].activus
            || (   ordo->monstrata != META_NULLA
                && ordo->transitus[k].color == META_FENESTRA))
        {
            perge;
        }
        si (   ordo->transitus[k].vacat
            && ordo->transitus[k].vacat(ordo->transitus[k].contextus))
        {
            si (ordo->transitus[k].color >= 0)
            {
                ordo->metae[ordo->transitus[k].color].praeterita
                    = VERUM;
            }
            perge;
        }
        _transitum_currere(ordo, k, x, y, quadrum);
    }
    si (ordo->monstrata != META_NULLA)
    {
        _metam_monstrare(ordo, x, y);
    }
    redde VERUM;
}

b32
pictrix_ordo_transitum_ponere (
           PictrixOrdo* ordo,
    constans character* titulus,
                   b32  activus)
{
    s32 index;

    si (!ordo || !ordo->pictrix)
    {
        redde FALSUM;
    }
    index = _transitum_quaerere(ordo, titulus);
    si (index < 0)
    {
        redde FALSUM;
    }
    ordo->transitus[index].activus = activus ? VERUM : FALSUM;
    redde VERUM;
}

b32
pictrix_ordo_transitus_activus (
     constans PictrixOrdo* ordo,
       constans character* titulus)
{
    s32 index;

    si (!ordo || !ordo->pictrix)
    {
        redde FALSUM;
    }
    index = _transitum_quaerere(ordo, titulus);
    redde index >= 0 && ordo->transitus[index].activus;
}

b32
pictrix_ordo_monstrare (
           PictrixOrdo* ordo,
    constans character* titulus)
{
    s32 index;

    si (!ordo || !ordo->pictrix)
    {
        redde FALSUM;
    }
    si (!titulus)
    {
        ordo->monstrata = META_NULLA;
        redde VERUM;
    }
    index = _metam_quaerere(ordo, titulus);
    si (index == META_NULLA)
    {
        redde FALSUM;
    }
    ordo->monstrata = index;
    redde VERUM;
}

constans character*
pictrix_ordo_monstrata (
    constans PictrixOrdo* ordo)
{
    si (!ordo || !ordo->pictrix || ordo->monstrata == META_NULLA)
    {
        redde NIHIL;
    }
    redde ordo->metae[ordo->monstrata].titulus;
}

i32
pictrix_ordo_transitus (
    constans PictrixOrdo* ordo)
{
    redde ordo && ordo->pictrix ? ordo->transituum : ZEPHYRUM;
}

constans character*
pictrix_ordo_transitus_titulus (
    constans PictrixOrdo* ordo,
                     i32  index)
{
    si (!ordo || !ordo->pictrix || index >= ordo->transituum)
    {
        redde NIHIL;
    }
    redde ordo->transitus[index].titulus;
}

f64
pictrix_ordo_transitus_ms (
    constans PictrixOrdo* ordo,
                     i32  index)
{
    si (   !ordo || !ordo->pictrix || index >= ordo->transituum
        || !ordo->transitus[index].cucurrit)
    {
        redde -1.0;
    }
    redde pictrix_horologium_ms(ordo->pictrix,
        ordo->horologium_primum + index);
}

i32
pictrix_ordo_metae (
    constans PictrixOrdo* ordo)
{
    redde ordo && ordo->pictrix ? ordo->metarum : ZEPHYRUM;
}

constans character*
pictrix_ordo_metae_titulus (
    constans PictrixOrdo* ordo,
                     i32  index)
{
    si (!ordo || !ordo->pictrix || index >= ordo->metarum)
    {
        redde NIHIL;
    }
    redde ordo->metae[index].titulus;
}

PictrixTextura
pictrix_ordo_meta (
    constans PictrixOrdo* ordo,
      constans character* titulus)
{
    PictrixTextura nulla;
               s32 index;

    nulla.ansa = ZEPHYRUM;
    si (!ordo || !ordo->pictrix)
    {
        redde nulla;
    }
    index = _metam_quaerere(ordo, titulus);
    redde index == META_NULLA ? nulla : ordo->metae[index].textura;
}

i32
pictrix_ordo_cursus (
    constans PictrixOrdo* ordo)
{
    redde ordo && ordo->pictrix ? ordo->cursus : ZEPHYRUM;
}
