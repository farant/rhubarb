/* heros_scaenae.c - vide heros_scaenae.h */

#include "heros_scaenae.h"
#include "heros.h"
#include "heros_pannus.h"
#include "heros_sagittarius.h"
#include "pedes.h"
#include "sceletus.h"
#include "sessor_positura.h"
#include "unda_positura.h"
#include "vestis_iudex.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define GRADUS_TEMPORIS  (1.0f / 60.0f)
#define PRAEPARATIO      1.0f      /* secundae ante circulum: vestis et
                                    * cauda in numerum veniunt */
#define PRAEPARATIO_BREVIS  0.4f   /* stat, deinde semel agit */
#define TRANSITUS        0.25f   /* ab una positura in aliam */
#define IACENDI          0.79f    /* fere finis cycli "down" */
#define MIXTIO           0.10f
#define QUADRA_MAXIMA    D
#define RETE_MAXIMUM     20000
/* centesimae altitudinis */
#define VESTIS_LICET     1.5f
#define META_LICET       3.0f
/* crura brevia in sella pendent, ut pueri: id non vitium est */
#define PENDERE_LICET    14.0f
#define SOLUM_LICET      2.5f
#define VELOCITAS_VEHICULI  12.0f
#define SALTUS_INITIUM   0.50f
#define SALTUS_MORA      0.80f
#define SALTUS_GRAVITAS  20.0f
#define ARCUS_TENDIT     0.67f
#define ARCUS_EMITTIT    1.00f

/* metae quas manus aut pes attingere debet */
nomen enumeratio {
    META_MANUS_S = ZEPHYRUM,
    META_MANUS_D,
    META_PES_S,
    META_PES_D,
    METAE
} Meta;

nomen structura {
                   f32 modus;
                   f32 tempus;
    StereometriaVector locus;
                   b32 transit;
} Pessimum;

structura HerosScaenae {
                Piscina* piscina;
                 Statua* statua;
                 chorda* tituli;
               Sceletus  sceletus;
           PannusStatua* pannus;
     StereometriaMatrix* matrices;
            HerosScaena  scaenae[HEROS_SCAENAE_MAXIMAE];
                    i32  numerus;
                    f32  ambulat;     /* celeritas naturalis */
                    f32  currit;
                  Pedes  pedes;
           UndaPositura* unda;
              UndaLusor  lusor;
         SessorPositura* sessor;
            SessorSedes  sedes;
    HarenaIactusPictura* arcus;
           HarenaIactus* iactus;
       HerosSagittarius  sagittarius;
             VestisRete  rete;
    /* scaena quae agitur */
                Piscina* opus;
            HerosScaena* agit;
                    s32  gradus;      /* negativus: praeparatio */
                    i32  graduum;
              MotusActa  acta;
     StereometriaMatrix  locationes[QUADRA_MAXIMA];
               Pessimum  vestis[VESTIS_MEMBRA];
               Pessimum  metae[METAE];
               Pessimum  solum[II];
};

interior s32
_cyclus (
       constans Statua* s,
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->cyclorum; k++)
    {
        si (chorda_aequalis_literis(s->cycli[k].titulus, titulus))
        {
            redde (s32)k;
        }
    }
    redde -1;
}

/* quam cito figura ambulet ne pes labatur */
interior f32
_celeritas (
          HerosScaenae* s,
    constans character* titulus)
{
      s32  c = _cyclus(s->statua, titulus);
MotusActa  a;
  Piscina* p = piscina_generare_dynamicum("scaena_celeritas", M * M);
      f32  v = 0.0f;

    si (p && c >= ZEPHYRUM && motus_acta_ex_cyclo(&a, &s->sceletus, c,
        titulus, motus_naturam_coniicere(s->statua->cycli[c].titulus),
        p))
    {
        v = stereometria_longitudo(a.solum);
    }
    si (p)
    {
        piscina_destruere(p);
    }
    redde v;
}

interior HerosScaena*
_addere (
          HerosScaenae* s,
    constans character* titulus,
                   i32  genus,
                   s32  cyclus,
                   f32  duratio,
                   f32  celeritas)
{
    HerosScaena* x = &s->scaenae[s->numerus];

    si (s->numerus == HEROS_SCAENAE_MAXIMAE)
    {
        redde NIHIL;
    }
    memset(x, ZEPHYRUM, magnitudo(*x));
    sprintf(x->titulus, "%.31s", titulus);
    x->genus      = genus;
    x->cyclus     = cyclus;
    x->duratio    = duratio;
    x->celeritas  = celeritas;
    s->numerus++;
    redde x;
}

interior vacuum
_scaenas_enumerare (
    HerosScaenae* s)
{
    s32 ambulat = _cyclus(s->statua, "walk");
    i32 k;

    per (k = ZEPHYRUM; k < s->statua->cyclorum; k++)
    {
        constans StatuaCyclus* c = &s->statua->cycli[k];
                    character  titulus[XXXII];
                          i32  n = c->titulus.mensura < XXXI
                              ? c->titulus.mensura : XXXI;
                  HerosScaena* x;

        memcpy(titulus, c->titulus.datum, (memoriae_index)n);
        titulus[n]  = '\0';
        x           = _addere(s, titulus, HEROS_SCAENA_CYCLUS, (s32)k,
            c->duratio, (s32)k == ambulat ? s->ambulat
            : strcmp(titulus, "run") == ZEPHYRUM ? s->currit : 0.0f);
        si (x)
        {
            x->natura  = motus_naturam_coniicere(c->titulus);
            x->murus   = strstr(titulus, "wall") || strstr(titulus,
                "climb") ? VERUM : FALSUM;
        }
    }
    si (ambulat >= ZEPHYRUM)
    {
        (vacuum)_addere(s, "walk_uphill", HEROS_SCAENA_CLIVUS, ambulat,
            s->statua->cycli[ambulat].duratio * 2.0f, s->ambulat
            * 0.85f);
        (vacuum)_addere(s, "walk_up_stairs", HEROS_SCAENA_SCALAE,
            ambulat, s->statua->cycli[ambulat].duratio * 2.0f,
            s->ambulat * 0.85f);
    }
    (vacuum)_addere(s, "running_jump", HEROS_SCAENA_SALTUS, _cyclus(
        s->statua, "run"), 1.8f, s->currit);
    (vacuum)_addere(s, "surfing", HEROS_SCAENA_UNDA, _cyclus(s->statua,
        "idle"), 2.0f, VELOCITAS_VEHICULI);
    (vacuum)_addere(s, "riding_cart", HEROS_SCAENA_SELLA, _cyclus(
        s->statua, "idle"), 2.0f, VELOCITAS_VEHICULI);
    (vacuum)_addere(s, "bow", HEROS_SCAENA_ARCUS, _cyclus(s->statua,
        "idle"), 1.7f, 0.0f);
}

HerosScaenae*
heros_scaenas_creare (
     Statua* statua,
     chorda* tituli,
    Piscina* piscina)
{
    HerosScaenae* s = (HerosScaenae*)piscina_allocare_ordinatum(piscina,
        magnitudo(HerosScaenae), VIII);

    si (!s || !statua || statua->nodorum != (i32)HEROIS_ARTICULI)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->piscina  = piscina;
    s->statua   = statua;
    s->tituli   = tituli;
    s->matrices = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, statua->nodorum * magnitudo(StereometriaMatrix), IV);
    s->iactus = (HarenaIactus*)piscina_allocare_ordinatum(piscina,
        magnitudo(HarenaIactus), VIII);
    s->unda    = unda_positura_creare(piscina);
    s->sessor  = sessor_posituram_creare(piscina);
    s->arcus   = harena_iactus_pictura_creare(piscina);
    si (   !s->matrices || !s->iactus || !s->unda || !s->sessor
        || !s->arcus || !vestis_rete_parare(&s->rete, RETE_MAXIMUM,
            piscina)
        || !sceletus_legere(&s->sceletus, statua, tituli, piscina))
    {
        redde NIHIL;
    }
    /* NIHIL licet: figura veste laxa caret */
    s->pannus = heros_pannus_creare(piscina, statua, tituli);
    (vacuum)unda_posituram_personae(s->unda, statua, tituli);
    (vacuum)sessor_posituram_personae(s->sessor, statua, tituli);
    s->ambulat  = _celeritas(s, "walk");
    s->currit   = _celeritas(s, "run");
    _scaenas_enumerare(s);
    redde s;
}

i32
heros_scaenarum_numerus (
    constans HerosScaenae* s)
{
    redde s->numerus;
}

constans HerosScaena*
heros_scaena (
    constans HerosScaenae* s,
                      i32  index)
{
    redde index < s->numerus ? &s->scaenae[index] : NIHIL;
}

f32
heros_scaenarum_altitudo (
    constans HerosScaenae* s)
{
    redde s->sceletus.altitudo;
}

b32
heros_scaenae_solum (
    constans HerosScaena* scaena,
                     f32  z,
                     b32  gradatim,
                     f32* y)
{
    *y = 0.0f;
    si (scaena->genus == (i32)HEROS_SCAENA_CLIVUS)
    {
        *y = z * HEROS_CLIVUS;
        redde VERUM;
    }
    si (scaena->genus == (i32)HEROS_SCAENA_SCALAE)
    {
        z   /= HEROS_GRADUS_LONGUM;
        *y  = HEROS_GRADUS_ALTUM * (gradatim ? (f32)floor((f64)z)
            : z - 0.5f);
        redde VERUM;
    }
    redde FALSUM;
}

interior b32
_solum_legere (
    vacuum* ctx,
       f32  x,
       f32  z,
       b32  gradatim,
       f32* y)
{
    (vacuum)x;
    redde heros_scaenae_solum((constans HerosScaena*)ctx, z, gradatim,
        y);
}

/* sella ficta, ut in alis vehiculi */
interior vacuum
_sedem_ponere (
    SessorSedes* s,
            f32  z)
{
    i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->vehiculum  = stereometria_translatio(stereometria_vector(0.0f,
        0.0f, z));
    s->pronum  = 12.0f;
    s->sella   = stereometria_vector(0.0f, 0.75f, z - 0.10f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 l = k ? -1.0f : 1.0f;

        s->pedes[k] = stereometria_vector(l * 0.17f, k ? 0.42f : 0.22f,
            z + 0.30f);
        s->manus[k] = stereometria_vector(l * 0.24f, 1.15f, z + 0.45f);
    }
}

b32
heros_scaenam_incipere (
    HerosScaenae* s,
             i32  index)
{
    f32 ante;

    si (s->opus)
    {
        piscina_destruere(s->opus);
    }
    s->opus = piscina_generare_dynamicum("scaena", M * M);
    si (!s->opus || index >= s->numerus)
    {
        redde FALSUM;
    }
    s->agit     = &s->scaenae[index];
    s->graduum  = (i32)(s->agit->duratio / GRADUS_TEMPORIS + 0.5f) + I;
    s->graduum  = s->graduum < QUADRA_MAXIMA ? s->graduum
        : QUADRA_MAXIMA;
    ante = s->agit->genus != (i32)HEROS_SCAENA_CYCLUS
        || (s->agit->natura & MOTUS_CIRCULUS) ? PRAEPARATIO
        : PRAEPARATIO_BREVIS;
    s->gradus = -(s32)(ante / GRADUS_TEMPORIS + 0.5f);
    memset(s->vestis, ZEPHYRUM, magnitudo(s->vestis));
    memset(s->metae, ZEPHYRUM, magnitudo(s->metae));
    memset(s->solum, ZEPHYRUM, magnitudo(s->solum));
    memset(&s->lusor, ZEPHYRUM, magnitudo(s->lusor));
    memset(&s->sagittarius, ZEPHYRUM, magnitudo(s->sagittarius));
    memset(s->iactus, ZEPHYRUM, magnitudo(*s->iactus));
    pedes_initiare(&s->pedes);
    si (s->pannus)
    {
        pannus_statua_quiescere(s->pannus);
    }
    redde motus_acta_parare(&s->acta, &s->sceletus, s->agit->titulus,
        s->agit->natura, GRADUS_TEMPORIS, s->graduum, s->opus);
}

/* cursus, saltus, descensus, cursus */
interior f32
_salire (
    HerosScaenae* s,
             f32  t)
{
    hic_manens constans character* constans TITULI[V] = { "run",
        "jump_takeoff", "fall", "jump_land", "run" };
    f32 initia[V];
    f32 u;
    i32 k = ZEPHYRUM;

    initia[ZEPHYRUM]  = -PRAEPARATIO;
    initia[I]         = SALTUS_INITIUM;
    initia[II]        = SALTUS_INITIUM + 0.36f;
    initia[III]       = SALTUS_INITIUM + SALTUS_MORA;
    initia[IV]        = SALTUS_INITIUM + SALTUS_MORA + 0.22f;
    dum (k < IV && t >= initia[k + I])
    {
        k++;
    }
    u = k ? (t - initia[k]) / MIXTIO : 1.0f;
    statua_positura_mixta(s->statua, _cyclus(s->statua, TITULI[k ? k
        - I : k]), t - initia[k ? k - I : k], _cyclus(s->statua,
            TITULI[k]), t - initia[k], u > 1.0f ? 1.0f : u,
            s->matrices);
    t -= SALTUS_INITIUM;
    redde t > 0.0f && t < SALTUS_MORA ? t * (SALTUS_MORA - t)
        * SALTUS_GRAVITAS * 0.5f : 0.0f;
}

interior vacuum
_sagittare (
    HerosScaenae* s,
             f32  t,
    StatuaLocata* l,
      HerosArcus* arcus)
{
    HarenaIactusLusor* q      = &s->iactus->lusores[ZEPHYRUM];
                  f32  mundi  = t + PRAEPARATIO;

    s->iactus->agitur  = VERUM;
    q->gerit           = VERUM;
    q->manus.telum     = TELUM_ARCUS;
    q->spectat_z       = 1.0f;
    q->vultus          = 1.0f;
    q->manus.tendit    = t >= 0.0f && t < ARCUS_EMITTIT;
    q->manus.tensio    = !q->manus.tendit ? 0.0f : t < ARCUS_TENDIT
        ? t / ARCUS_TENDIT : 1.0f;
    harena_iactus_picturam_figurae(s->arcus, ZEPHYRUM, l->statua, 1.0f);
    *arcus = harena_iactus_arcum_invenire(s->arcus, s->iactus, ZEPHYRUM,
        mundi);
    heros_sagittarium_locare(&s->sagittarius, arcus, mundi, l);
}

interior vacuum
_notare (
              Pessimum* p,
                   f32  modus,
                   f32  tempus,
    StereometriaVector  locus,
                   b32  transit)
{
    si (modus > p->modus)
    {
        p->modus    = modus;
        p->tempus   = tempus;
        p->locus    = locus;
        p->transit  = transit;
    }
}

/* a @meta ad cutem proximam ossis, centesimae altitudinis */
interior f32
_ad_cutem (
    constans HerosScaenae* s,
    constans StatuaLocata* l,
                      s32  nodus,
       StereometriaVector  meta)
{
     constans Statua* t     = s->statua;
  StereometriaMatrix  m;
                 f32  minima  = 1.0e9f;
 constans StatuaRete* r;
                 i32  j;
                 i32  k;

    si (nodus < ZEPHYRUM || t->nodi[nodus].rete < ZEPHYRUM)
    {
        redde 0.0f;
    }
    m = stereometria_multiplicare(l->locatio, l->matrices[nodus]);
    r = &t->retia[t->nodi[nodus].rete];
    per (j = r->pars_prima; j < r->pars_prima + r->partium; j++)
    {
        per (k = ZEPHYRUM; k < t->partes[j].indicum; k++)
        {
            constans f32* v = t->positiones + (memoriae_index)III
                * t->indices[t->partes[j].index_primus + k];
                     f32 d = stereometria_longitudo(
                         stereometria_subtrahere(meta,
                         stereometria_punctum_transformare(m,
                         stereometria_vector(v[ZEPHYRUM], v[I], v[II]),
                         NIHIL)));

            minima = d < minima ? d : minima;
        }
    }
    redde minima * 100.0f / s->sceletus.altitudo;
}

interior vacuum
_metam_notare (
              HerosScaenae* s,
     constans StatuaLocata* l,
                       i32  meta,
                       i32  os,
        StereometriaVector  locus,
                       f32  t)
{
    _notare(&s->metae[meta], _ad_cutem(s, l, s->sceletus.nodi[os],
        locus), t, locus, FALSUM);
}

interior vacuum
_solum_notare (
              HerosScaenae* s,
     constans StatuaLocata* l,
                       f32  t)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < II; k++)
    {
        per (j = ZEPHYRUM; j < s->sceletus.solearum[k]; j++)
        {
            StereometriaVector p = stereometria_punctum_transformare(
                l->locatio, sceletus_soleam_locare(&s->sceletus,
                    l->matrices, k, j), NIHIL);
                           f32 y;

            si (heros_scaenae_solum(s->agit, p.z, VERUM, &y))
            {
                _notare(&s->solum[k], (y - p.y) * 100.0f
                    / s->sceletus.altitudo, t, p, FALSUM);
            }
        }
    }
}

interior vacuum
_vestem_notare (
              HerosScaenae* s,
     constans StatuaLocata* l,
     constans StatuaLocata* velum,
                       f32  t)
{
    hic_manens constans i32 RIGIDAE[] = { HEROIS_STOLA_ANTERIOR,
        HEROIS_STOLA_POSTERIOR, HEROIS_LACINIA_SINISTRA,
        HEROIS_LACINIA_DEXTRA };
    VestisVitium v[VESTIS_MEMBRA];
             i32 k;

    s->rete.triangulorum = ZEPHYRUM;
    si (velum->statua)
    {
        per (k = ZEPHYRUM; k < velum->statua->nodorum; k++)
        {
            (vacuum)vestis_rete_addere(&s->rete, velum->statua, k,
                &velum->locatio);
        }
    }
    alioquin
    {
        per (k = ZEPHYRUM; k < IV; k++)
        {
            StereometriaMatrix m = stereometria_multiplicare(
                l->locatio, l->matrices[RIGIDAE[k]]);

            (vacuum)vestis_rete_addere(&s->rete, s->statua, RIGIDAE[k],
                &m);
        }
    }
    si (!s->rete.triangulorum)
    {
        redde;
    }
    vestis_iudicare(&s->sceletus, l->matrices, &l->locatio, &s->rete,
        v);
    per (k = ZEPHYRUM; k < VESTIS_MEMBRA; k++)
    {
        _notare(&s->vestis[k], v[k].altum * 100.0f
            / s->sceletus.altitudo, t, v[k].locus, v[k].transit);
    }
}

b32
heros_scaenam_gradi (
    HerosScaenae* s,
    StatuaLocata* l,
    StatuaLocata* velum)
{
    constans HerosScaena* x = s->agit;
              HerosArcus  arcus;
                     f32  t;
                     f32  y = 0.0f;
                     f32  z;
                     i32  k;

    si (!x || s->gradus >= (s32)s->graduum)
    {
        redde FALSUM;
    }
    t = (f32)s->gradus * GRADUS_TEMPORIS;
    z = x->celeritas * t;
    si (x->genus == (i32)HEROS_SCAENA_SALTUS)
    {
        y = _salire(s, t);
    }
    alioquin si (   x->genus == (i32)HEROS_SCAENA_CYCLUS && t < 0.0f
                 && !(x->natura & MOTUS_CIRCULUS))
    {
        b32 iacet = x->cyclus == _cyclus(s->statua, "get_up");

        /* ut in ludo: positura prior in novam miscetur, ne crura per
         * pannum saliant */
        statua_positura_mixta(s->statua, _cyclus(s->statua, iacet
            ? "down" : x->murus ? "wall_hang" : "idle"), iacet
            ? IACENDI : -t, x->cyclus, 0.0f,
            (t + TRANSITUS) / TRANSITUS, s->matrices);
    }
    alioquin si (   x->genus == (i32)HEROS_SCAENA_CYCLUS && t < 0.0f
                 && !x->murus)
    {
        f32 d = s->statua->cycli[x->cyclus].duratio;

        statua_positura_mixta(s->statua, _cyclus(s->statua, "idle"),
            0.0f, x->cyclus, t + d * (f32)ceil((f64)(PRAEPARATIO / d)),
            (t + PRAEPARATIO - GRADUS_TEMPORIS) / TRANSITUS,
            s->matrices);
    }
    alioquin
    {
        f32 d = x->cyclus >= ZEPHYRUM ? s->statua->cycli[x->cyclus
            ].duratio : 1.0f;

        /* tempus negativum in circulo */
        statua_positura(s->statua, x->cyclus, x->genus
            == (i32)HEROS_SCAENA_CYCLUS && t >= 0.0f ? t : t + d
                * (f32)ceil((f64)(PRAEPARATIO / d)), s->matrices);
    }
    (vacuum)heros_scaenae_solum(x, z, VERUM, &y);
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->statua    = s->statua;
    l->matrices  = s->matrices;
    l->locatio   = stereometria_translatio(stereometria_vector(0.0f, y,
        z));
    memset(&arcus, ZEPHYRUM, magnitudo(arcus));
    commutatio (x->genus)
    {
        casus HEROS_SCAENA_CLIVUS:
        casus HEROS_SCAENA_SCALAE:
        {
            HerosScaena copia = *x;

            (vacuum)pedes_aptare(&s->pedes, &s->sceletus, s->matrices,
                &l->locatio, _solum_legere, &copia, VERUM,
                GRADUS_TEMPORIS);
            frange;
        }
        casus HEROS_SCAENA_UNDA:
            s->lusor.vehitur    = VERUM;
            s->lusor.celeritas  = x->celeritas;
            s->lusor.tempus     += GRADUS_TEMPORIS;
            (vacuum)unda_posituram_gradui(s->unda, &s->lusor,
                GRADUS_TEMPORIS);
            unda_posituram_locare(s->unda, &s->lusor, l);
            frange;
        casus HEROS_SCAENA_SELLA:
            _sedem_ponere(&s->sedes, z);
            sessor_posituram_locare(s->sessor, &s->sedes, 0.0f, 1.0f,
                l);
            frange;
        casus HEROS_SCAENA_ARCUS:
            _sagittare(s, t, l, &arcus);
            frange;
        ordinarius:
            frange;
    }
    /* matrices proprias: laciniae in eis celantur, acta ante */
    si (l->matrices != s->matrices)
    {
        memcpy(s->matrices, l->matrices, s->statua->nodorum
            * magnitudo(StereometriaMatrix));
        l->matrices = s->matrices;
    }
    memset(velum, ZEPHYRUM, magnitudo(*velum));
    si (s->pannus)
    {
        pannus_statua_suspendere(s->pannus, x->genus
            == (i32)HEROS_SCAENA_CYCLUS && heros_pannus_sine_solo(
                s->statua, x->cyclus));
        pannus_statua_gradi(s->pannus, s->matrices, &l->locatio,
            stereometria_vector(0.0f, 0.0f, 0.0f), GRADUS_TEMPORIS);
        pannus_statua_locare(s->pannus, velum);
    }
    si (s->gradus >= ZEPHYRUM)
    {
        s->locationes[s->gradus] = l->locatio;
        (vacuum)motus_acta_addere(&s->acta, s->matrices);
        _vestem_notare(s, l, velum, t);
        _solum_notare(s, l, t);
        si (x->genus == (i32)HEROS_SCAENA_SELLA)
        {
            per (k = ZEPHYRUM; k < II; k++)
            {
                _metam_notare(s, l, (i32)META_MANUS_S + k,
                    (i32)SCELETUS_MANUS + k, s->sedes.manus[k], t);
                _metam_notare(s, l, (i32)META_PES_S + k,
                    (i32)SCELETUS_PES + k, s->sedes.pedes[k], t);
            }
        }
        si (   x->genus == (i32)HEROS_SCAENA_ARCUS && arcus.intentus
            && t > 0.3f && t < ARCUS_EMITTIT)
        {
            _metam_notare(s, l, (i32)META_MANUS_S,
                (i32)SCELETUS_MANUS, arcus.manubrium, t);
            si (arcus.tendit)
            {
                _metam_notare(s, l, (i32)META_MANUS_D,
                    (i32)SCELETUS_MANUS_DEXTRA, arcus.nervus, t);
            }
        }
    }
    si (s->pannus)
    {
        pannus_statua_innixum_ponere(s->pannus, s->matrices,
            &l->locatio);
        pannus_statua_celare(s->pannus, s->matrices);
    }
    s->gradus++;
    redde VERUM;
}

/* os ad quod vitium mensurae pertinet */
interior i32
_os_mensurae (
    constans MotusVitium* v)
{
    commutatio (v->quid)
    {
        casus SCELETUS_CUBITUS_FLEXIO:
        casus SCELETUS_CUBITUS_POLUS:
            redde (i32)SCELETUS_ANTEBRACCHIUM + v->latus;
        casus SCELETUS_COXA_FLEXIO:
        casus SCELETUS_COXA_ABDUCTIO:
            redde (i32)SCELETUS_CRUS + v->latus;
        casus SCELETUS_GENU_FLEXIO:
        casus SCELETUS_GENU_POLUS:
            redde (i32)SCELETUS_TIBIA + v->latus;
        casus SCELETUS_PES_GYRUS:
        casus SCELETUS_PES_INCLINATIO:
            redde (i32)SCELETUS_PES + v->latus;
        casus SCELETUS_CAPUT_GYRUS:
        casus SCELETUS_CAPUT_NUTUS:
            redde (i32)SCELETUS_CAPUT;
        ordinarius:
            redde (i32)SCELETUS_CORPUS;
    }
}

interior HerosScaenaeVitium*
_vitium_addere (
    HerosScaenaeVitium* vitia,
                   i32  capacitas,
                   i32* n,
    constans character* genus,
    constans character* pars,
     constans Pessimum* p)
{
    HerosScaenaeVitium* v = &vitia[*n];

    si (*n == capacitas)
    {
        redde NIHIL;
    }
    memset(v, ZEPHYRUM, magnitudo(*v));
    sprintf(v->genus, "%.15s", genus);
    /* latera eadem habentur */
    sprintf(v->pars, "%.31s", strncmp(pars, "left ", V) == ZEPHYRUM
        ? pars + V : strncmp(pars, "right ", VI) == ZEPHYRUM ? pars + VI
        : pars);
    v->tempus  = p->tempus;
    v->modus   = p->modus;
    v->locus   = p->locus;
    (*n)++;
    redde v;
}

i32
heros_scaenam_iudicare (
         HerosScaenae* s,
    HerosScaenaeVitium* vitia,
                   i32  capacitas)
{
    hic_manens constans character* constans METARUM[METAE] = {
        "left hand", "right hand", "left foot", "right foot"
    };
           MotusVitium  motus[HEROS_SCAENAE_VITIA];
    HerosScaenaeVitium* v;
                   i32  n = ZEPHYRUM;
                   i32  m;
                   i32  k;

    per (k = ZEPHYRUM; k < VESTIS_MEMBRA; k++)
    {
        si (   s->vestis[k].modus > VESTIS_LICET && (v = _vitium_addere(
            vitia, capacitas, &n, "clothes", sceletus_os_anglice(
                (i32)SCELETUS_CRUS + k), &s->vestis[k])) != NIHIL)
        {
            sprintf(v->sententia, "%s %s the clothes by %.1f%% of the"
                " height", sceletus_os_anglice((i32)SCELETUS_CRUS + k),
                s->vestis[k].transit ? "goes right through"
                : "pokes through", (f64)s->vestis[k].modus);
        }
    }
    per (k = ZEPHYRUM; k < METAE; k++)
    {
        si (   s->metae[k].modus > (k >= (i32)META_PES_S ? PENDERE_LICET
            : META_LICET) && (v = _vitium_addere(vitia,
            capacitas, &n, "reach", METARUM[k], &s->metae[k])) != NIHIL)
        {
            sprintf(v->sententia, "%s misses its %s by %.1f%% of the"
                " height", METARUM[k], k >= (i32)META_PES_S ? "rest"
                : s->agit->genus == (i32)HEROS_SCAENA_ARCUS
                ? "place on the bow" : "grip", (f64)s->metae[k].modus);
        }
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        si (   s->solum[k].modus > SOLUM_LICET && (v = _vitium_addere(
            vitia, capacitas, &n, "ground", METARUM[META_PES_S + k],
                &s->solum[k])) != NIHIL)
        {
            sprintf(v->sententia, "%s sinks into the ground by %.1f%%"
                " of the height", METARUM[META_PES_S + k],
                (f64)s->solum[k].modus);
        }
    }
    si (!motus_acta_finire(&s->acta, s->opus))
    {
        redde n;
    }
    m = motus_iudicare(&s->acta, motus, HEROS_SCAENAE_VITIA);
    per (k = ZEPHYRUM; k < m; k++)
    {
        character sententia[CCLVI];
        character quid[CXXVIII];
         Pessimum p;
              i32 os = motus[k].genus == (i32)MOTUS_VITIUM_FINIS
                  ? _os_mensurae(&motus[k]) : motus[k].quid;

        memset(&p, ZEPHYRUM, magnitudo(p));
        p.modus   = (f32)fabs((f64)motus[k].valor);
        p.tempus  = (f32)motus[k].pessimum * GRADUS_TEMPORIS;
        p.locus   = stereometria_punctum_transformare(s->locationes[
            motus[k].pessimum], s->acta.habitus[motus[k].pessimum
                ].loci[os], NIHIL);
        v = _vitium_addere(vitia, capacitas, &n, motus_vitii_genus(
            motus[k].genus), motus_vitii_quid(&motus[k], quid,
                CXXVIII), &p);
        si (v)
        {
            (vacuum)motus_vitium_describere(&s->acta, &motus[k],
                sententia, CCLVI);
            sprintf(v->sententia, "%.127s", sententia);
        }
    }
    redde n;
}

HarenaIactusPictura*
heros_scaenae_arcus (
      constans HerosScaenae*  s,
      constans HarenaIactus** iactus)
{
    *iactus = s->iactus;
    redde s->agit && s->agit->genus == (i32)HEROS_SCAENA_ARCUS
        ? s->arcus : NIHIL;
}

vacuum
heros_scaenas_claudere (
    HerosScaenae* s)
{
    si (s && s->opus)
    {
        piscina_destruere(s->opus);
        s->opus = NIHIL;
        s->agit = NIHIL;
    }
}

s32
heros_scaenae_gradus (
    constans HerosScaenae* s)
{
    redde s->gradus - I;
}
