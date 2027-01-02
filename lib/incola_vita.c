/* incola_vita.c - vita incolarum in vico; vide incola_vita.h
 *
 * Via est series locorum, non punctorum retis: statio prima et ultima
 * quoque in ea sunt. Situs = locus in linea media + latus * normalis;
 * normalis ad flexus media inter partes duas est, ut situs numquam
 * saliat. Pedes sequuntur: tempus gressus ex via vere facta crescit. */

#include "incola_vita.h"
#include "incola_motus.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define ORBIS             (2.0f * STEREOMETRIA_PI)
#define INFINITUM         1.0e9f
#define MIXTIO_TEMPUS     0.30f
#define INTERVALLUM       0.95f    /* inter duos praetereuntes */
#define PRESSUS           0.72f    /* propius nemo ultro venit */
#define PROSPECTUS        2.2f     /* quam longe ante se videat */
#define VERTIGO           4.5f     /* radiani per secundam */
#define IMPETUS           2.2f     /* celeritatis auctus in secunda */
#define FRENUM            4.5f     /* celeritatis deminutio */
#define LATUS_SUMMA       0.75f    /* ad latus, in secunda */
#define LATUS_IMPETUS     2.2f
#define VITANDI_MAXIMI    XII
#define MOS_LATERIS       0.65f    /* dextra viae pars */
#define HAESITATIO        0.80f    /* secundae */
#define PERSONA_CITA      1.2f     /* celerior: transitus ei datur */
#define TUNDENDI_ORBIS    7.5f     /* secundae: heroes/smith.stml */
#define CALEFACIENDI_ORBIS 6.0f
#define FRONTIS_PROSPECTUS 1.3f /* quam longe frons viam praevideat */

interior f32
_modulus (
    f32 a)
{
    redde a < 0.0f ? -a : a;
}

interior f32
_cogere (
    f32 a,
    f32 imum,
    f32 summum)
{
    redde a < imum ? imum : a > summum ? summum : a;
}

/* @a ad @b, gradu non maiore quam @g */
interior f32
_appropinquare (
    f32 a,
    f32 b,
    f32 g)
{
    redde a + _cogere(b - a, -g, g);
}

/* in (-pi, pi] */
interior f32
_angulus (
    f32 a)
{
    dum (a > STEREOMETRIA_PI)
    {
        a -= ORBIS;
    }
    dum (a <= -STEREOMETRIA_PI)
    {
        a += ORBIS;
    }
    redde a;
}

interior f32
_directio (
    f32 x,
    f32 z)
{
    redde (f32)atan2((f64)x, (f64)z);
}

interior f32
_distantia (
    constans VitaIncola* a,
                    f32  x,
                    f32  z)
{
    f32 d_x = x - a->x;
    f32 d_z = z - a->z;

    redde (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
}

interior f32
_inter (
    Sors* s,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(s);
}


/* ==================================================
 * Quis habitet
 * ================================================== */

/* statura et ambitus paulum variantur: nemo alteri par */
interior vacuum
_variare (
    IncolaePraescriptum* p,
                   Sors* s)
{
    p->statura  *= _inter(s, 0.95f, 1.05f);
    p->ambitus  *= _inter(s, 0.93f, 1.07f);
    p->semen    = sors_proximum(s) % M + I;
}

/* quae vestis oppidani indici cedat: ordo ex semine */
interior i32
_vestitus (
    constans Sors* radix,
              s32  index)
{
     i32 vestitus[X];
    Sors s = sors_derivare(radix, M);
     i32 k;

    per (k = ZEPHYRUM; k < X; k++)
    {
        vestitus[k] = k;
    }
    sors_miscere(&s, vestitus, X, (i32)magnitudo(vestitus[0]));
    redde vestitus[(i32)index % X];
}

constans character*
incola_vitae_ars (
    i32 semen,
    s32 index)
{
    hic_manens constans character* constans NOTI[] = { "raedarius",
        "diarius", "vidua", "scriba", "olitrix", "agricola",
        "sarcinatrix" };
    IncolaePraescriptum p;
                   Sors radix;

    si (index < 0)
    {
        redde "corvus";
    }
    si (index < (s32)(magnitudo(NOTI) / magnitudo(NOTI[ZEPHYRUM])))
    {
        redde NOTI[index];
    }
    si (index % VI == IV && index % XII != IV)
    {
        redde "corvus";
    }
    sors_seminare(&radix, (i64)semen, 71);
    redde incola_oppidanus(&p, _vestitus(&radix, index));
}

vacuum
incola_vitae_praescriptum (
                    i32  semen,
                    s32  index,
    IncolaePraescriptum* p,
                    s32* munus)
{
    Sors radix;
    Sors s;

    sors_seminare(&radix, (i64)semen, 71);
    s       = sors_derivare(&radix, (i64)index);
    *munus  = VITA_MUNUS_VAGUS;
    commutatio (index)
    {
        casus 0:
            incola_raedarius(p);
            *munus = VITA_MUNUS_RAEDARIUS;
            redde;
        casus 1:
            incola_diarius(p);
            *munus = VITA_MUNUS_DIARIUS;
            redde;
        casus 2:
            incola_vidua(p);
            si (sors_casu(&s, I, II))
            {
                p->genus = INCOLAE_GENUS_MELES;
            }
            frange;
        casus 3:
            incola_scriba(p);
            frange;
        casus 4:
            incola_olitrix(p);
            frange;
        casus 5:
            incola_agricola(p);
            frange;
        casus 6:
            incola_sarcinatrix(p);
            frange;
        casus 7:
            incola_pistor(p);
            *munus = VITA_MUNUS_PISTOR;
            frange;
        ordinarius:
            /* corvus sextus quisque; ceteri meles */
            si (index % VI == IV)
            {
                si (index % XII == IV)
                {
                    /* corvus veste oppidani: vestes omnibus aptae */
                    incola_oppidanus(p, _vestitus(&radix, index));
                    p->genus    = INCOLAE_GENUS_CORVUS;
                    p->rostrum  = 1.18f;
                }
                alioquin
                {
                    incola_corvus(p, VERUM);
                }
            }
            alioquin
            {
                incola_oppidanus(p, _vestitus(&radix, index));
            }
            frange;
    }
    _variare(p, &s);
}


/* ==================================================
 * Via quaesita
 * ================================================== */

interior s32
_alter (
    constans VitaIter* iter,
                  s32  punctum)
{
    redde iter->a == punctum ? iter->b : iter->a;
}

/* itinera cuique incolae paulo aliter placent: ne omnes eadem eant */
interior f32
_pretium (
    constans IncolaVita* v,
                    s32  index,
                    s32  iter)
{
    constans VitaIter* i = &v->rete.itinera[iter];
                  i32  h;

    si (i->latitudo < INCOLA_VITAE_ANGUSTUM)
    {
        redde INFINITUM;
    }
    h = (i32)(index + I) * 2654435761u ^ (i32)(iter + I) * 40503u;
    h ^= h >> XIII;
    redde i->longitudo * (1.0f + 0.5f * (f32)(h % C) * 0.01f)
        + (i->a == v->clausum || i->b == v->clausum ? 80.0f : 0.0f);
}

/* a @finis retro: sequentes[p] punctum proximum versus finem */
interior vacuum
_vias_computare (
    IncolaVita* v,
           s32  index,
           s32  finis)
{
    s32 n      = v->rete.punctorum;
    s32 caput  = 0;
    s32 cauda  = 0;
    s32 k;

    /* ordo anulus est capacitatis n + I; punctum in eo semel est:
     * signum in sequentibus non sufficit, ergo distantiae solae */
    per (k = 0; k < n; k++)
    {
        v->distantiae[k]    = INFINITUM;
        v->sequentes[k]     = -1;
        v->ordo[n + 1 + k]  = 0;
    }
    v->distantiae[finis]    = 0.0f;
    v->ordo[cauda++]        = finis;
    v->ordo[n + 1 + finis]  = 1;
    dum (caput != cauda)
    {
                         s32  p = v->ordo[caput];
        constans VitaPunctum* q = &v->rete.puncta[p];

        caput               = caput == n ? 0 : caput + 1;
        v->ordo[n + 1 + p]  = 0;
        per (k = 0; k < q->numerus; k++)
        {
            s32 i = v->rete.vicini[q->primus + k];
            s32 r = _alter(&v->rete.itinera[i], p);
            f32 d = v->distantiae[p] + _pretium(v, index, i);

            si (d < v->distantiae[r])
            {
                v->distantiae[r]  = d;
                v->sequentes[r]   = p;
                si (!v->ordo[n + 1 + r])
                {
                    v->ordo[n + 1 + r]  = 1;
                    v->ordo[cauda]      = r;
                    cauda               = cauda == n ? 0 : cauda + 1;
                }
            }
        }
    }
}

interior vacuum
_locum_addere (
    VitaIncola* a,
           f32  x,
           f32  y,
           f32  z,
           f32  spatium,
           s32  punctum)
{
    VitaLocus* l = &a->via[a->viae++];

    l->x        = x;
    l->y        = y;
    l->z        = z;
    l->spatium  = spatium;
    l->punctum  = punctum;
}

/* via ab eo ubi stat, per punctum @a->punctum, ad stationem aut (si
 * statio -I) ad punctum @finis. FALSUM: via nulla */
interior b32
_viam_ponere (
    IncolaVita* v,
           s32  index,
           s32  finis)
{
    VitaIncola* a = &v->incolae[index];
           s32  p = a->punctum;

    _vias_computare(v, index, finis);
    si (v->distantiae[p] >= INFINITUM * 0.5f)
    {
        redde FALSUM;
    }
    a->viae        = 0;
    a->locus       = 0;
    a->progressus  = 0.0f;
    /* locus primus spatium nullum habet: statim ad morem, sine saltu */
    a->latus        = MOS_LATERIS;
    a->latus_velox  = 0.0f;
    a->petitum      = MOS_LATERIS;
    a->transit      = -1;
    a->integra      = VERUM;
    _locum_addere(a, a->x, a->y, a->z, 0.0f, -1);
    dum (p >= 0)
    {
        constans VitaPunctum* q = &v->rete.puncta[p];

        si (a->viae >= INCOLA_VITAE_VIA - 1)
        {
            a->integra = FALSUM;
            redde VERUM;
        }
        _locum_addere(a, q->x, q->y, q->z, _cogere(q->latitudo * 0.5f
            - INCOLA_VITAE_RADIUS, 0.0f, 3.0f), p);
        p = v->sequentes[p];
    }
    si (a->statio >= 0)
    {
        constans VitaStatio* s = &v->rete.stationes[a->statio];

        _locum_addere(a, s->x, s->y, s->z, 0.0f, -1);
    }
    redde VERUM;
}


/* ==================================================
 * Quo eat
 * ================================================== */

/* qui onus fert, cum eo stat et ambulat */
interior s32
_cum_onere (
    constans VitaIncola* a,
                    s32  cyclus)
{
    b32 ante = a->res == (s32)INCOLAE_INSTRUMENTUM_SACCUS || a->res
        == (s32)INCOLAE_INSTRUMENTUM_FASCIS;

    si (!a->res || cyclus >= (s32)INCOLAE_CYCLI)
    {
        redde cyclus;
    }
    si (cyclus == (s32)INCOLAE_CYCLUS_GRESSUS)
    {
        redde incola_opus_cyclus(ante ? INCOLAE_OPUS_GERIT
            : INCOLAE_OPUS_PORTAT);
    }
    redde incola_opus_cyclus(ante ? INCOLAE_OPUS_SUSTINET
        : INCOLAE_OPUS_TENET);
}

/* cyclus cuius tempus spatio, non horologio, procedit */
interior b32
_graditur (
    s32 cyclus)
{
    redde cyclus == (s32)INCOLAE_CYCLUS_GRESSUS || cyclus
        == incola_opus_cyclus(INCOLAE_OPUS_PORTAT) || cyclus
        == incola_opus_cyclus(INCOLAE_OPUS_GERIT);
}

interior vacuum
_cyclum_mutare (
    VitaIncola* a,
           s32  cyclus)
{
    cyclus = _cum_onere(a, cyclus);
    si (a->cyclus == cyclus)
    {
        redde;
    }
    a->cyclus_prior  = a->cyclus;
    a->tempus_prior  = a->tempus;
    a->cyclus        = cyclus;
    a->tempus        = 0.0f;
    a->mixtio        = 0.0f;
}

interior vacuum
_stationem_relinquere (
    IncolaVita* v,
           s32  index)
{
    VitaIncola* a = &v->incolae[index];

    si (a->statio >= 0 && v->occupatae[a->statio] == index)
    {
        v->occupatae[a->statio] = -1;
    }
    a->statio = -1;
}

/* an ibi aliquis solus stet qui loqui velit */
interior b32
_socius_paratus (
    constans IncolaVita* v,
                    s32  statio)
{
    s32 par = v->rete.stationes[statio].par;
    s32 i;

    si (par < 0 || v->occupatae[par] < 0)
    {
        redde FALSUM;
    }
    i = v->occupatae[par];
    redde v->incolae[i].status == VITA_STAT
        && v->incolae[i].taciturnus <= 0.0f;
}

interior s32
_stationem_eligere (
     IncolaVita* v,
            s32  index)
{
    VitaIncola* a        = &v->incolae[index];
           s32  optima   = -1;
           f32  pretium  = -1.0f;
           s32  k;

    per (k = 0; k < v->rete.stationum; k++)
    {
        constans VitaStatio* s = &v->rete.stationes[k];
                        f32  g;

        si (   v->occupatae[k] >= 0 || s->opus
            || s->genus        == VITA_STATIO_PORTA
            || (a->munus == VITA_MUNUS_DIARIUS && s->genus
                != VITA_STATIO_AREA && s->genus != VITA_STATIO_PUTEUS))
        {
            perge;
        }
        g  = 0.1f + sors_f32(&v->sors);
        g += _socius_paratus(v, k) && a->taciturnus <= 0.0f ? 0.8f
            : 0.0f;
        /* propinqua malit: vicus quisque suos habet */
        g -= _cogere(_distantia(a, s->x, s->z) * 0.008f, 0.0f, 0.6f);
        g -= _distantia(a, s->x, s->z) < 1.5f ? 2.0f : 0.0f;
        si (optima < 0 || g > pretium)
        {
            optima   = k;
            pretium  = g;
        }
    }
    redde optima;
}

/* punctum ubi nemo est, quantum paucis temptamentis inveniri potest */
interior s32
_punctum_eligere (
    IncolaVita* v)
{
    s32 p = 0;
    s32 k;
    s32 j;

    per (k = 0; k < 8; k++)
    {
        p = (s32)sors_intra(&v->sors, (i32)v->rete.punctorum);
        per (j = 0; j < v->incolarum; j++)
        {
            constans VitaIncola* b = &v->incolae[j];
            s32 finis = b->status == VITA_AMBULAT && b->viae
                ? b->via[b->viae - 1].punctum : -1;

            si (   finis == p || _distantia(b, v->rete.puncta[p].x,
                v->rete.puncta[p].z) < 1.6f)
            {
                frange;
            }
        }
        si (j == v->incolarum)
        {
            frange;
        }
    }
    redde p;
}

interior vacuum
_stare (
    IncolaVita* v,
           s32  index,
           f32  mora)
{
    VitaIncola* a = &v->incolae[index];

    a->status  = VITA_STAT;
    a->mora    = mora;
    a->socius  = -1;
    _cyclum_mutare(a, INCOLAE_CYCLUS_QUIES);
}

/* statio vacua operis @opus, -I si nulla */
interior s32
_opus_quaerere (
    constans IncolaVita* v,
                    s32  opus)
{
    s32 k;

    per (k = 0; k < v->rete.stationum; k++)
    {
        si (   v->rete.stationes[k].opus == opus && opus
            && v->occupatae[k] < 0)
        {
            redde k;
        }
    }
    redde -1;
}

interior s32
_ianuam_eligere (
     IncolaVita* v,
            s32  index)
{
    VitaIncola* a        = &v->incolae[index];
           s32  optima   = -1;
           f32  pretium  = 0.0f;
           s32  k;

    per (k = 0; k < v->rete.stationum; k++)
    {
        constans VitaStatio* s = &v->rete.stationes[k];
                        f32  g;

        si (   v->occupatae[k] >= 0 || s->opus || s->genus
            != VITA_STATIO_IANUA)
        {
            perge;
        }
        g = _distantia(a, s->x, s->z) + _inter(&v->sors, 0.0f, 16.0f);
        si (optima < 0 || g < pretium)
        {
            optima   = k;
            pretium  = g;
        }
    }
    redde optima;
}

interior s32
_mandati_opus (
    s32 mandatum)
{
    redde mandatum == VITA_MANDATUM_AQUA ? VITA_OPUS_HAURIT
        : VITA_OPUS_EMIT;
}

/* statio quam mandatum aut munus nunc petit; -I: nulla vacua */
interior s32
_operis_stationem (
    IncolaVita* v,
           s32  index)
{
    VitaIncola* a = &v->incolae[index];

    si (a->munus == VITA_MUNUS_PISTOR)
    {
        s32 coquit = _opus_quaerere(v, VITA_OPUS_COQUIT);
        s32 vendit = _opus_quaerere(v, VITA_OPUS_VENDIT);

        si (   coquit < 0 || (a->cyclus != incola_opus_cyclus(
            INCOLAE_OPUS_VENDIT) && vendit >= 0))
        {
            redde vendit;
        }
        redde coquit;
    }
    si (a->munus == VITA_MUNUS_FABER)
    {
        s32 statio;

        si (a->cyclus == VITA_CYCLUS_CALEFACIT)
        {
            statio = _opus_quaerere(v, VITA_OPUS_TUNDIT);
        }
        alioquin
        {
            /* ferro refrigerato ad ignem redit, interdum in vicum */
            statio = a->cyclus == VITA_CYCLUS_TUNDIT
                && sors_casu(&v->sors, I, VI)
                ? _stationem_eligere(v, index)
                : _opus_quaerere(v, VITA_OPUS_CALEFACIT);
        }
        redde statio;
    }
    si (a->gradus != VITA_GRADUS_AD_OPUS)
    {
        redde _ianuam_eligere(v, index);
    }
    redde _opus_quaerere(v, _mandati_opus(a->mandatum));
}

/* mandatum novum interdum suscipere, inceptum promovere */
interior vacuum
_mandatum_curare (
    IncolaVita* v,
           s32  index)
{
    VitaIncola* a = &v->incolae[index];

    si (a->mandatum && a->perfecta)
    {
        si (a->gradus == VITA_GRADUS_DOMUM)
        {
            /* domi deponit */
            a->mandatum  = VITA_MANDATUM_NULLUM;
            a->res       = (s32)INCOLAE_INSTRUMENTUM_NULLUM;
        }
        a->gradus++;
        a->perfecta = FALSUM;
        redde;
    }
    si (   a->mandatum || !a->operarius
        || !sors_casu(&v->sors, II, V))
    {
        redde;
    }
    a->mandatum = sors_casu(&v->sors, I, II) ? VITA_MANDATUM_AQUA
        : VITA_MANDATUM_PANIS;
    si (_opus_quaerere(v, _mandati_opus(a->mandatum)) < 0)
    {
        a->mandatum = VITA_MANDATUM_NULLUM;
        redde;
    }
    a->perfecta  = FALSUM;
    a->gradus    = a->statio >= 0 && v->rete.stationes[a->statio].genus
        == VITA_STATIO_IANUA ? VITA_GRADUS_AD_OPUS
        : VITA_GRADUS_AD_IANUAM;
}

interior vacuum
_proficisci (
    IncolaVita* v,
           s32  index)
{
    VitaIncola* a = &v->incolae[index];
           s32  finis;
    b32 locum_habet = a->munus == VITA_MUNUS_PISTOR || a->munus
        == VITA_MUNUS_FABER;

    _mandatum_curare(v, index);
    si (a->mandatum || locum_habet)
    {
        s32 statio = a->status == VITA_AMBULAT ? a->statio : -1;

        statio = statio >= 0 ? statio : _operis_stationem(v, index);
        si (statio < 0 && locum_habet)
        {
            _stare(v, index, _inter(&v->sors, 2.0f, 5.0f));
            redde;
        }
        si (statio < 0)
        {
            /* locus occupatus: nemo ad ianuam exspectat, ne ianuae
             * omnes redeuntibus claudantur. Vacuus mandatum omittit,
             * onustus interea alio it */
            statio = _stationem_eligere(v, index);
            si (!a->res)
            {
                a->mandatum = VITA_MANDATUM_NULLUM;
            }
        }
        _stationem_relinquere(v, index);
        a->statio = statio;
        si (a->gradus == VITA_GRADUS_AD_OPUS && !a->res && a->mandatum)
        {
            a->res = a->mandatum == VITA_MANDATUM_AQUA
                ? (s32)INCOLAE_INSTRUMENTUM_SITULA
                : (s32)INCOLAE_INSTRUMENTUM_CORBIS;
        }
    }
    alioquin
    {
        _stationem_relinquere(v, index);
        a->statio = _stationem_eligere(v, index);
    }
    si (a->statio >= 0)
    {
        v->occupatae[a->statio]  = index;
        finis                    = v->rete.stationes[a->statio].punctum;
    }
    alioquin
    {
        finis = _punctum_eligere(v);
    }
    si (!_viam_ponere(v, index, finis))
    {
        _stationem_relinquere(v, index);
        _stare(v, index, _inter(&v->sors, 3.0f, 8.0f));
        redde;
    }
    a->status     = VITA_AMBULAT;
    a->patientia  = 0.0f;
    a->socius     = -1;
    _cyclum_mutare(a, INCOLAE_CYCLUS_GRESSUS);
}


/* ==================================================
 * Colloquium
 * ================================================== */

interior vacuum
_colloqui (
    IncolaVita* v,
           s32  i,
           s32  j,
           f32  mora)
{
    VitaIncola* a = &v->incolae[i];
    VitaIncola* b = &v->incolae[j];

    a->status  = VITA_LOQUITUR;
    b->status  = VITA_LOQUITUR;
    a->socius  = j;
    b->socius  = i;
    a->mora    = mora;
    b->mora    = mora;
    a->dicit   = sors_casu(&v->sors, I, II);
    b->dicit   = !a->dicit;
    a->vices   = _inter(&v->sors, 2.5f, 5.0f);
    b->vices   = a->vices;
    _cyclum_mutare(a, a->dicit ? INCOLAE_CYCLUS_SERMO
        : INCOLAE_CYCLUS_QUIES);
    _cyclum_mutare(b, b->dicit ? INCOLAE_CYCLUS_SERMO
        : INCOLAE_CYCLUS_QUIES);
}

/* finis colloquii: qui in via stetit, viam suam pergit; in statione
 * alter post alterum abit */
interior vacuum
_valedicere (
    IncolaVita* v,
           s32  index,
           b32  prior)
{
    VitaIncola* a = &v->incolae[index];

    a->socius      = -1;
    a->taciturnus  = _inter(&v->sors, 25.0f, 50.0f);
    si (a->locus + 1 < a->viae)
    {
        a->status = VITA_AMBULAT;
        _cyclum_mutare(a, INCOLAE_CYCLUS_GRESSUS);
        redde;
    }
    _stare(v, index, prior ? _inter(&v->sors, 0.3f, 1.5f)
        : _inter(&v->sors, 5.0f, 11.0f));
}

interior vacuum
_loqui (
    IncolaVita* v,
           s32  index,
           f32  dt)
{
    VitaIncola* a       = &v->incolae[index];
    VitaIncola* b       = &v->incolae[a->socius];
           s32  socius  = a->socius;

    si (index > socius)
    {
        redde;    /* minor pro ambobus agit */
    }
    a->mora   -= dt;
    a->vices  -= dt;
    si (a->mora <= 0.0f)
    {
        _valedicere(v, index, a->dicit);
        _valedicere(v, socius, !a->dicit);
        redde;
    }
    si (a->vices <= 0.0f)
    {
        a->vices = _inter(&v->sors, 2.5f, 5.5f);
        a->dicit = !a->dicit;
        b->dicit = !a->dicit;
        _cyclum_mutare(a, a->dicit ? INCOLAE_CYCLUS_SERMO
            : INCOLAE_CYCLUS_QUIES);
        _cyclum_mutare(b, b->dicit ? INCOLAE_CYCLUS_SERMO
            : INCOLAE_CYCLUS_QUIES);
    }
}

/* obvii in via lata: consistuntne? */
interior b32
_obviam (
    IncolaVita* v,
           s32  index)
{
    VitaIncola* a = &v->incolae[index];
           s32  j;

    si (   a->taciturnus > 0.0f || a->munus != VITA_MUNUS_VAGUS
        || a->mandatum
        || a->via[a->locus].spatium < 0.9f
        || a->via[a->locus + 1].spatium < 0.9f)
    {
        redde FALSUM;
    }
    per (j = 0; j < v->incolarum; j++)
    {
        VitaIncola* b = &v->incolae[j];

        si (   j == index || b->status != VITA_AMBULAT || b->mandatum
            || b->taciturnus > 0.0f || b->munus != VITA_MUNUS_VAGUS
            || _modulus(b->y - a->y) > 1.0f
            || a->patientia > 0.0f || b->patientia > 0.0f
            || _distantia(a, b->x, b->z) > 1.9f
            || _distantia(a, b->x, b->z) < 0.95f
            || cos((f64)(a->angulus - b->angulus)) > -0.5)
        {
            perge;
        }
        si (sors_casu(&v->sors, III, V))
        {
            _colloqui(v, index, j, _inter(&v->sors, 9.0f, 22.0f));
            redde VERUM;
        }
        a->taciturnus = 10.0f;
        b->taciturnus = 10.0f;
        redde FALSUM;
    }
    redde FALSUM;
}


/* ==================================================
 * Gressus
 * ================================================== */

/* normalis dextra ad locum @k: media inter partem quae venit et quae
 * abit */
interior vacuum
_normalis (
    constans VitaIncola* a,
                    s32  k,
                    f32* n_x,
                    f32* n_z)
{
    f32 x = 0.0f;
    f32 z = 0.0f;
    s32 j;

    per (j = k - 1; j <= k; j++)
    {
        si (j >= 0 && j + 1 < a->viae)
        {
            f32 d_x  = a->via[j + 1].x - a->via[j].x;
            f32 d_z  = a->via[j + 1].z - a->via[j].z;
            f32 l    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

            si (l > 0.0001f)
            {
                x -= d_z / l;
                z += d_x / l;
            }
        }
    }
    {
        f32 l = (f32)sqrt((f64)(x * x + z * z));

        /* retro flexus: nulla media */
        *n_x = l > 0.2f ? x / l : 0.0f;
        *n_z = l > 0.2f ? z / l : 0.0f;
    }
}

interior f32
_partis_longitudo (
    constans VitaIncola* a,
                    s32  k)
{
    f32 d_x = a->via[k + 1].x - a->via[k].x;
    f32 d_y = a->via[k + 1].y - a->via[k].y;
    f32 d_z = a->via[k + 1].z - a->via[k].z;

    redde (f32)sqrt((f64)(d_x * d_x + d_y * d_y + d_z * d_z)) + 0.0001f;
}

interior f32
_spatium (
    constans VitaIncola* a)
{
    f32 t = a->progressus / _partis_longitudo(a, a->locus);

    redde a->via[a->locus].spatium + (a->via[a->locus + 1].spatium
        - a->via[a->locus].spatium) * t;
}

interior vacuum
_situm_ponere (
    VitaIncola* a,
           f32* x,
           f32* y,
           f32* z)
{
    constans VitaLocus* p = &a->via[a->locus];
    constans VitaLocus* q = p + 1;
                   f32  t = a->progressus / _partis_longitudo(a,
                       a->locus);
                   f32 u;
                   f32 w;
                   f32 n_x;
                   f32 n_z;
                   f32 m_x;
                   f32 m_z;

    _normalis(a, a->locus, &n_x, &n_z);
    _normalis(a, a->locus + 1, &m_x, &m_z);
    u   = _cogere(a->latus, -p->spatium, p->spatium);
    w   = _cogere(a->latus, -q->spatium, q->spatium);
    *x  = (p->x + n_x * u) * (1.0f - t) + (q->x + m_x * w) * t;
    *y  = p->y + (q->y - p->y) * t;
    *z  = (p->z + n_z * u) * (1.0f - t) + (q->z + m_z * w) * t;
}

/* directio partis viae in qua est, longitudo I */
interior vacuum
_tangens (
    constans VitaIncola* a,
                    f32* t_x,
                    f32* t_z)
{
    f32 d_x  = a->via[a->locus + 1].x - a->via[a->locus].x;
    f32 d_z  = a->via[a->locus + 1].z - a->via[a->locus].z;
    f32 l    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

    *t_x = l > 0.0001f ? d_x / l : (f32)sin((f64)a->angulus);
    *t_z = l > 0.0001f ? d_z / l : (f32)cos((f64)a->angulus);
}

/* locus viae @longe ultra praesentem, latere eodem */
interior vacuum
_locus_praevisus (
    constans VitaIncola* a,
                    f32  longe,
                    f32* x,
                    f32* z)
{
                   f32  l = a->progressus + longe;
                   s32  k = a->locus;
    constans VitaLocus* p;
                   f32  n_x;
                   f32  n_z;
                   f32  m_x;
                   f32  m_z;
                   f32  u;
                   f32  w;

    dum (k + II < a->viae && l > _partis_longitudo(a, k))
    {
        l -= _partis_longitudo(a, k);
        k++;
    }
    l = _cogere(l / _partis_longitudo(a, k), 0.0f, 1.0f);
    p = &a->via[k];
    _normalis(a, k, &n_x, &n_z);
    _normalis(a, k + 1, &m_x, &m_z);
    u   = _cogere(a->latus, -p->spatium, p->spatium);
    w   = _cogere(a->latus, -p[1].spatium, p[1].spatium);
    *x  = (p->x + n_x * u) * (1.0f - l) + (p[1].x + m_x * w) * l;
    *z  = (p->z + n_z * u) * (1.0f - l) + (p[1].z + m_z * w) * l;
}

/* quot unitates lineae mediae una unitas vera valeat: ad flexum
 * exterior longior est, interior brevior, et celeritas salire non
 * debet */
interior f32
_proportio (
    constans VitaIncola* a)
{
    constans VitaLocus* p = &a->via[a->locus];
    constans VitaLocus* q = p + 1;
                   f32  u = _cogere(a->latus, -p->spatium, p->spatium);
                   f32  w = _cogere(a->latus, -q->spatium, q->spatium);
                   f32  n_x;
                   f32  n_z;
                   f32  m_x;
                   f32  m_z;
                   f32  d_x;
                   f32  d_y;
                   f32  d_z;

    _normalis(a, a->locus, &n_x, &n_z);
    _normalis(a, a->locus + 1, &m_x, &m_z);
    d_x = q->x + m_x * w - p->x - n_x * u;
    d_y = q->y - p->y;
    d_z = q->z + m_z * w - p->z - n_z * u;
    d_x = (f32)sqrt((f64)(d_x * d_x + d_y * d_y + d_z * d_z)) + 0.01f;
    redde _cogere(_partis_longitudo(a, a->locus) / d_x, 0.0f, 3.0f);
}

/* corpus @j quod incola non est: incolarum persona, ultra hospites.
 * NIHIL: abest */
interior constans VitaSpectator*
_alienus (
       constans IncolaVita* v,
    constans VitaSpectator* spectator,
                       s32  j)
{
    constans VitaSpectator* s = j > v->incolarum ? &v->hospites[j
        - v->incolarum - 1] : spectator;

    redde s && s->adest ? s : NIHIL;
}

/* licetne @a corpus @j premere? transit = incolarum: omnes incolas */
interior b32
_transire_licet (
    constans IncolaVita* v,
    constans VitaIncola* a,
                    s32  j)
{
    redde j != v->incolarum && (a->transit == j || a->transit
        == v->incolarum);
}

/* nemo intra unitatem unam et tres decimas: transitus factus est */
interior b32
_transitum_est (
    constans IncolaVita* v,
                    s32  index)
{
    constans VitaIncola* a = &v->incolae[index];
                    s32  j;

    per (j = 0; j < v->incolarum; j++)
    {
        si (   j != index && _transire_licet(v, a, j)
            && _distantia(a, v->incolae[j].x, v->incolae[j].z) < 1.3f)
        {
            redde FALSUM;
        }
    }
    per (j = 0; j < v->hospitum; j++)
    {
        si (   _transire_licet(v, a, v->incolarum + 1 + j)
            && v->hospites[j].adest
            && _distantia(a, v->hospites[j].x, v->hospites[j].z) < 1.3f)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* latus liberum optimum. Loca corporum @media a linea media numerantur,
 * non ab ambulante: quod petitur ergo non mutatur dum ambulans cedit.
 * Pretium: a more recedere, consilium mutare. FALSUM: nullum liberum */
interior b32
_latus_eligere (
    constans f32* media,
             s32  numerus,
             f32  spatium,
             f32  mos,
             f32  prius,
             f32* optimum)
{
    f32 pretium = INFINITUM;
    s32 k;
    s32 j;

    per (k = -1; k < II * numerus; k++)
    {
        f32 u = k < 0 ? mos : media[k / II] + (k % II ? INTERVALLUM
            : -INTERVALLUM);
        f32 p = _modulus(u - mos) + _modulus(u - prius);

        si (_modulus(u) > spatium + 0.001f || p >= pretium)
        {
            perge;
        }
        per (j = 0; j < numerus; j++)
        {
            si (_modulus(u - media[j]) < INTERVALLUM - 0.001f)
            {
                frange;
            }
        }
        si (j == numerus)
        {
            pretium   = p;
            *optimum  = u;
        }
    }
    redde pretium < INFINITUM;
}

/* corpora ante se: latus petitum et celeritas. Omnia ex via, non ex
 * fronte, mensurantur, ne ipse motus consilium mutet. @impedit: quis
 * viam claudat, -I nullus */
interior vacuum
_cavere (
           constans IncolaVita* v,
                           s32  index,
        constans VitaSpectator* spectator,
                           f32* latus,
                           f32* celeritas,
                           s32* impedit)
{
    constans VitaIncola* a        = &v->incolae[index];
                    f32  spatium  = _spatium(a);
                    f32  media[VITANDI_MAXIMI];
                    f32  longe[VITANDI_MAXIMI];
                    f32  artissima  = INFINITUM;
                    f32  mos        = _cogere(*latus, 0.0f, spatium);
                    f32  suum      = _cogere(a->latus, -spatium,
                        spatium);
                    f32 t_x;
                    f32 t_z;
                    s32 numerus    = 0;
                    s32 propinqui  = 0;
                    s32 j;

    *impedit = -1;
    _tangens(a, &t_x, &t_z);
    per (j = 0; j <= v->incolarum + v->hospitum; j++)
    {
        constans VitaIncola* b = j < v->incolarum ? &v->incolae[j]
            : NIHIL;
        constans VitaSpectator* s = b ? NIHIL : _alienus(v, spectator,
            j);
        f32 d_x;
        f32 d_z;
        f32 b_x = 0.0f;
        f32 b_z = 0.0f;
        f32 f;
        f32 l;
        f32 limes;

        si (   j == index || (!b && !s)
            || _modulus((b ? b->y : s->y) - a->y) > 1.5f)
        {
            perge;
        }
        d_x  = (b ? b->x : s->x) - a->x;
        d_z  = (b ? b->z : s->z) - a->z;
        f    = d_x * t_x + d_z * t_z;
        l    = d_z * t_x - d_x * t_z;    /* ad dextram + */
        si (   f < -0.45f || f > PROSPECTUS
            || _modulus(l + suum) > spatium + INTERVALLUM)
        {
            perge;
        }
        si (b && b->status == VITA_AMBULAT)
        {
            _tangens(b, &b_x, &b_z);
        }
        si (   b && b->status == VITA_AMBULAT
            && t_x * b_x + t_z * b_z > 0.3f)
        {
            /* idem iter: sequitur, non praeterit */
            /* cum alter alterum ante se videt (viae concurrunt) aut
             * iuxta eunt, solus maior index cedit: aliter ambo in
             * perpetuum exspectarent */
            b32 mutuum = d_x * b_x + d_z * b_z < 0.15f;

            limes = b->velox + (f - 1.15f) * 1.6f;
            limes = limes > 0.0f ? limes : 0.0f;
            si (   (f > 0.15f || (f > -0.15f && mutuum))
                && (!mutuum || index > j)
                && !_transire_licet(v, a, j)
                && _modulus(l) < INTERVALLUM - 0.05f
                && *celeritas > limes)
            {
                *celeritas = limes;
                si (limes < 0.12f && limes < artissima)
                {
                    artissima  = limes;
                    *impedit   = j;
                }
            }
            perge;
        }
        /* persona currens: nemo ei praecurrit; stat et transire sinit */
        si (   numerus < VITANDI_MAXIMI && (j != v->incolarum
            || v->personae_velox < PERSONA_CITA))
        {
            media[numerus] = l + suum;
            longe[numerus] = f;
            numerus++;
        }
        si (f < 0.05f || _transire_licet(v, a, j))
        {
            perge;
        }
        /* paulatim consistit, eo tardius quo minus via clausa est */
        limes = (f - PRESSUS - 0.05f) * 1.8f + _cogere(_modulus(l)
            - 0.35f, 0.0f, 1.0f) * 3.0f;
        limes = limes > 0.0f ? limes : 0.0f;
        si (limes < *celeritas)
        {
            *celeritas = limes;
        }
        si (limes < 0.12f && limes < artissima)
        {
            artissima  = limes;
            *impedit   = j;
        }
    }
    si (!numerus)
    {
        redde;    /* mos ipse: _situm_ponere eum angustiis aptat */
    }
    si (_latus_eligere(media, numerus, spatium, mos, _cogere(a->petitum,
        -spatium, spatium), latus))
    {
        redde;
    }
    /* omnia vitare non potest: proxima saltem */
    per (j = 0; j < numerus; j++)
    {
        si (longe[j] < 1.4f)
        {
            media[propinqui++] = media[j];
        }
    }
    si (!_latus_eligere(media, propinqui, spatium, mos, a->petitum,
        latus))
    {
        /* neuter transitus: ad murum longiorem, nec sententiam mutat */
        f32 medium = media[ZEPHYRUM];

        *latus = _modulus(medium) < 0.15f && _modulus(a->petitum)
            > 0.01f ? (a->petitum > 0.0f ? spatium : -spatium)
            : medium > 0.0f ? -spatium : spatium;
    }
}

/* quem gressus ad (x, z) premat: index, incolarum si persona, -I si
 * nullum. Recedere semper licet */
interior s32
_quem_premat (
       constans IncolaVita* v,
                       s32  index,
    constans VitaSpectator* spectator,
                       f32  x,
                       f32  z)
{
    constans VitaIncola* a = &v->incolae[index];
                    s32  j;

    per (j = 0; j <= v->incolarum + v->hospitum; j++)
    {
        constans VitaSpectator* s = j < v->incolarum ? NIHIL
            : _alienus(v, spectator, j);
        f32 o_x;
        f32 o_y;
        f32 o_z;
        f32 d;

        si (j < v->incolarum)
        {
            o_x = v->incolae[j].x;
            o_y = v->incolae[j].y;
            o_z = v->incolae[j].z;
        }
        alioquin si (s)
        {
            o_x = s->x;
            o_y = s->y;
            o_z = s->z;
        }
        alioquin
        {
            perge;
        }
        d = (x - o_x) * (x - o_x) + (z - o_z) * (z - o_z);
        si (   j != index && d < PRESSUS * PRESSUS
            && _modulus(o_y - a->y) < 1.5f
            && d < (a->x - o_x) * (a->x - o_x) + (a->z - o_z) * (a->z
                - o_z))
        {
            redde j;
        }
    }
    redde -1;
}

/* persona via obstat: retro ad punctum quod ab ea abducit, et punctum
 * ei proximum in via nova vitatur */
interior vacuum
_vitare (
                IncolaVita* v,
                       s32  index,
    constans VitaSpectator* spectator)
{
    VitaIncola* a         = &v->incolae[index];
           s32  proximum  = a->punctum;
           s32  optimum   = a->punctum;
           f32  minimum   = INFINITUM;
           f32  summum    = -INFINITUM;
           s32  k;
           s32  j;

    /* candidata: puncta viae hinc et illinc, et vicini eorum */
    per (k = a->locus; k <= a->locus + 1; k++)
    {
        s32 p = a->via[k].punctum;

        si (p < 0)
        {
            p = a->punctum;
        }
        per (j = -1; j < v->rete.puncta[p].numerus; j++)
        {
            s32 q = j < 0 ? p : _alter(&v->rete.itinera[
                v->rete.vicini[v->rete.puncta[p].primus + j]], p);
            f32 d_x  = v->rete.puncta[q].x - a->x;
            f32 d_z  = v->rete.puncta[q].z - a->z;
            f32 l    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z)) + 0.001f;
            f32 g  = (d_x * (a->x - spectator->x) + d_z * (a->z
                - spectator->z)) / l - 0.03f * l;
            f32 d;

            d_x  = v->rete.puncta[q].x - spectator->x;
            d_z  = v->rete.puncta[q].z - spectator->z;
            d    = d_x * d_x + d_z * d_z;
            si (d < minimum)
            {
                minimum   = d;
                proximum  = q;
            }
            si (g > summum)
            {
                summum   = g;
                optimum  = q;
            }
        }
    }
    a->punctum = optimum;
    v->clausum = proximum == optimum ? -1 : proximum;
    _proficisci(v, index);
    v->clausum  = -1;
}

/* situla putei demittitur (cyclus manuum retro currit), impletur,
 * trahitur. Tempus cycli ex mora sola pendet, ergo situla semper eo
 * redit unde venit */
#define HAUSTUS_CYCLI     3.0f
#define HAUSTUS_DEMISSIO  1.7f    /* quanto celerius quam trahitur */
#define HAUSTUS_MERSIO    0.8f    /* secundae sub aqua */
#define HAUSTUS_TRACTUS   (HAUSTUS_CYCLI * INCOLAE_FUNIS_DURATIO)
#define HAUSTUS_DURATIO   (HAUSTUS_TRACTUS / HAUSTUS_DEMISSIO \
    + HAUSTUS_MERSIO + HAUSTUS_TRACTUS)

interior vacuum
_haurire (
    VitaIncola* a)
{
    f32 t = HAUSTUS_DURATIO - a->mora;

    si (t < HAUSTUS_TRACTUS / HAUSTUS_DEMISSIO)
    {
        a->tempus = HAUSTUS_TRACTUS - t * HAUSTUS_DEMISSIO;
    }
    alioquin
    {
        a->tempus = _cogere(HAUSTUS_TRACTUS - a->mora, 0.0f,
            HAUSTUS_TRACTUS);
    }
    a->funis = incola_funis_tractus(HAUSTUS_TRACTUS)
        - incola_funis_tractus(a->tempus);
}

interior vacuum
_operari (
    IncolaVita* v,
           s32  index)
{
    VitaIncola* a = &v->incolae[index];

    a->status = VITA_OPERATUR;
    a->socius = -1;
    commutatio (v->rete.stationes[a->statio].opus)
    {
        casus VITA_OPUS_HAURIT:
            a->mora = HAUSTUS_DURATIO;
            _cyclum_mutare(a, incola_opus_cyclus(INCOLAE_OPUS_HAURIT));
            _haurire(a);
            frange;
        casus VITA_OPUS_COQUIT:
            a->mora = 6.0f * (f32)(II + sors_intra(&v->sors, III));
            _cyclum_mutare(a, incola_opus_cyclus(INCOLAE_OPUS_COQUIT));
            frange;
        casus VITA_OPUS_VENDIT:
            a->mora = _inter(&v->sors, 18.0f, 35.0f);
            _cyclum_mutare(a, incola_opus_cyclus(INCOLAE_OPUS_VENDIT));
            frange;
        casus VITA_OPUS_CALEFACIT:
            a->mora = CALEFACIENDI_ORBIS * (f32)(I
                + sors_intra(&v->sors, II));
            _cyclum_mutare(a, VITA_CYCLUS_CALEFACIT);
            frange;
        casus VITA_OPUS_TUNDIT:
            a->mora = TUNDENDI_ORBIS * (f32)(II
                + sors_intra(&v->sors, III));
            _cyclum_mutare(a, VITA_CYCLUS_TUNDIT);
            frange;
        ordinarius:
            a->mora = INCOLAE_EMPTIO_DURATIO;
            _cyclum_mutare(a, incola_opus_cyclus(INCOLAE_OPUS_EMIT));
            frange;
    }
}

interior vacuum
_pervenire (
    IncolaVita* v,
           s32  index)
{
    VitaIncola* a = &v->incolae[index];
           s32  k;

    a->locus       = a->viae - 1;
    a->progressus  = 0.0f;
    a->latus       = 0.0f;
    si (!a->integra)
    {
        /* via longior erat quam series: pergit */
        s32 finis = a->statio >= 0
            ? v->rete.stationes[a->statio].punctum : a->punctum;

        si (_viam_ponere(v, index, finis))
        {
            redde;
        }
    }
    a->perfecta = a->statio >= 0 && (a->gradus == VITA_GRADUS_AD_OPUS
        ? v->rete.stationes[a->statio].opus != VITA_OPUS_NULLUM
        : v->rete.stationes[a->statio].genus == VITA_STATIO_IANUA);
    si (a->statio >= 0 && v->rete.stationes[a->statio].opus)
    {
        _operari(v, index);
        redde;
    }
    si (a->mandatum)
    {
        /* ad ianuam */
        _stare(v, index, _inter(&v->sors, 1.5f, 3.5f));
        redde;
    }
    _stare(v, index, a->munus == VITA_MUNUS_DIARIUS ? _inter(&v->sors,
        18.0f, 40.0f) : _inter(&v->sors, 5.0f, 16.0f));
    k = a->statio >= 0 ? v->rete.stationes[a->statio].par : -1;
    si (k >= 0 && _socius_paratus(v, a->statio))
    {
        a->taciturnus = 0.0f;
        _colloqui(v, index, v->occupatae[k], _inter(&v->sors, 14.0f,
            35.0f));
    }
}

interior vacuum
_ambulare (
                IncolaVita* v,
                       s32  index,
                       f32  dt,
    constans VitaSpectator* spectator)
{
    VitaIncola* a          = &v->incolae[index];
           f32  celeritas  = a->celeritas;
           f32  latus;
           f32  x;
           f32  y;
           f32  z;
           f32  d;
           f32  t_x;
           f32  t_z;
           f32  progressus_prior;
           f32  latus_prior;
           s32  impedit;

    si (_obviam(v, index))
    {
        redde;
    }
    /* mos: dextra viae pars */
    latus    = MOS_LATERIS;
    _cavere(v, index, spectator, &latus, &celeritas, &impedit);
    si (   spectator && spectator->adest && v->personae_velox
        >= PERSONA_CITA && _modulus(spectator->y - a->y) < 1.5f
        && _distantia(a, spectator->x, spectator->z) < PROSPECTUS)
    {
        /* dum transit, latus idem */
        latus = a->petitum;
    }
    a->petitum = latus;
    /* qui constitit non statim iterum incipit */
    si (celeritas < 0.12f && impedit == v->incolarum)
    {
        a->haesitat = HAESITATIO;
    }
    alioquin si (a->haesitat > 0.0f)
    {
        a->haesitat  -= dt;
        celeritas    = a->velox < 0.12f ? 0.0f : celeritas;
    }
    a->velox    += _cogere(celeritas - a->velox, -FRENUM * dt, IMPETUS
        * dt);
    /* ad latus lenius quo tardius procedit; paulatim et incipit et
     * desinit */
    d = 0.3f + 0.6f * a->velox;
    d = d < LATUS_SUMMA ? d : LATUS_SUMMA;
    a->latus_velox += _cogere(_cogere((latus - a->latus) * 2.5f, -d, d)
        - a->latus_velox, -LATUS_IMPETUS * dt, LATUS_IMPETUS * dt);
    progressus_prior  = a->progressus;
    latus_prior       = a->latus;
    a->latus          += a->latus_velox * dt;
    a->progressus     += a->velox * dt * _proportio(a);
    a->progressus     = _cogere(a->progressus, 0.0f,
        _partis_longitudo(a, a->locus) + 0.05f);
    si (a->transit >= 0 && _transitum_est(v, index))
    {
        a->transit = -1;
    }
    si (a->progressus < _partis_longitudo(a, a->locus))
    {
        s32 premit;

        _situm_ponere(a, &x, &y, &z);
        premit = _quem_premat(v, index, spectator, x, z);
        si (premit >= 0 && !_transire_licet(v, a, premit))
        {
            impedit        = premit;
            a->progressus  = progressus_prior;
            a->velox       = 0.0f;
            si (premit == v->incolarum)
            {
                a->haesitat = HAESITATIO;
            }
            _situm_ponere(a, &x, &y, &z);
            premit = _quem_premat(v, index, spectator, x, z);
            si (premit >= 0 && !_transire_licet(v, a, premit))
            {
                a->latus        = latus_prior;
                a->latus_velox  = 0.0f;
            }
        }
        si (impedit >= 0)
        {
            a->patientia += dt;
            /* haerent: minor prior transit, maior serius. Inter plures
             * clausus post secundas sex omnes transit, ne licentia
             * inter eos erret. Personam nemo transit */
            si (   impedit != v->incolarum
                && a->patientia > (index < impedit
                ? 1.5f : 4.0f))
            {
                a->transit = a->patientia > 6.0f ? v->incolarum
                    : impedit;
            }
            si (impedit == v->incolarum && a->patientia > 4.0f)
            {
                /* persona non cedit: alio it */
                _vitare(v, index, spectator);
                redde;
            }
        }
        alioquin
        {
            a->patientia = _appropinquare(a->patientia, 0.0f, dt
                * 2.0f);
        }
    }
    dum (a->progressus >= _partis_longitudo(a, a->locus))
    {
        a->progressus -= _partis_longitudo(a, a->locus);
        a->locus++;
        si (a->via[a->locus].punctum >= 0)
        {
            a->punctum = a->via[a->locus].punctum;
        }
        si (a->locus + 1 >= a->viae)
        {
            /* sine statione ad latus viae manet, ubi iam est */
            si (a->statio >= 0 && a->integra)
            {
                constans VitaLocus* l = &a->via[a->viae - 1];

                a->x = l->x;
                a->y = l->y;
                a->z = l->z;
            }
            _pervenire(v, index);
            redde;
        }
    }
    _situm_ponere(a, &x, &y, &z);
    /* frons ex consilio, non ex loco: via praevisa et ad latus */
    _locus_praevisus(a, FRONTIS_PROSPECTUS, &t_x, &t_z);
    t_x  -= x;
    t_z  -= z;
    d    = (f32)sqrt((f64)(t_x * t_x + t_z * t_z));
    si (d > 0.15f)
    {
        t_x /= d;
        t_z /= d;
    }
    alioquin
    {
        t_x = (f32)sin((f64)a->angulus);
        t_z = (f32)cos((f64)a->angulus);
    }
    d = a->velox > 0.5f ? a->velox : 0.5f;
    si (a->velox > 0.02f || _modulus(a->latus_velox) > 0.05f)
    {
        f32 w = a->latus_velox * 0.8f;
        f32 g = _angulus(_directio(t_x * d - t_z * w, t_z * d + t_x
            * w) - a->angulus);

        a->angulus = _angulus(a->angulus + _cogere(g * 7.0f, -VERTIGO,
            VERTIGO) * dt);
    }
    d          = _distantia(a, x, z);
    d          = (f32)sqrt((f64)(d * d + (y - a->y) * (y - a->y)));
    a->tempus  += d * a->cadentia;
    a->x       = x;
    a->y       = y;
    a->z       = z;
    /* impeditus stat, non in loco graditur; inter duos limites manet
     * quod erat */
    si (   celeritas < 0.06f && a->velox < 0.06f
        && _modulus(a->latus_velox) < 0.06f)
    {
        _cyclum_mutare(a, INCOLAE_CYCLUS_QUIES);
    }
    alioquin si (a->velox > 0.22f || _modulus(a->latus_velox) > 0.15f)
    {
        _cyclum_mutare(a, INCOLAE_CYCLUS_GRESSUS);
    }
}


/* ==================================================
 * Stans
 * ================================================== */

interior vacuum
_in_statione (
    IncolaVita* v,
           s32  index,
           f32  dt)
{
    VitaIncola* a = &v->incolae[index];

    a->mora   -= dt;
    a->funis  = 0.0f;
    si (a->mora > 0.0f)
    {
        si (   a->status                         == VITA_OPERATUR
            && v->rete.stationes[a->statio].opus == VITA_OPUS_HAURIT)
        {
            _haurire(a);
        }
        redde;
    }
    si (a->status == VITA_OPERATUR && a->mandatum)
    {
        a->res = a->mandatum == VITA_MANDATUM_AQUA
            ? (s32)INCOLAE_INSTRUMENTUM_SITULA_PLENA
            : (s32)INCOLAE_INSTRUMENTUM_CORBIS_PLENA;
    }
    si (a->munus == VITA_MUNUS_RAEDARIUS)
    {
        a->status  = VITA_CANIT;
        a->mora    = 5.2f;
        _cyclum_mutare(a, INCOLAE_CYCLUS_BUCINA);
        redde;
    }
    si (a->munus == VITA_MUNUS_DIARIUS && sors_casu(&v->sors, II, III))
    {
        /* clamat, tacet, clamat */
        b32 tacet = a->cyclus == INCOLAE_CYCLUS_SERMO;

        _cyclum_mutare(a, tacet ? INCOLAE_CYCLUS_QUIES
            : INCOLAE_CYCLUS_SERMO);
        a->mora = tacet ? _inter(&v->sors, 3.0f, 8.0f)
            : _inter(&v->sors, 4.0f, 9.0f);
        redde;
    }
    _proficisci(v, index);
}

/* quo corpus stantis et caput cuiusque spectent */
interior vacuum
_spectare (
                IncolaVita* v,
                       s32  index,
                       f32  dt,
    constans VitaSpectator* spectator)
{
    VitaIncola* a       = &v->incolae[index];
           f32  caput   = 0.0f;
           f32  corpus  = a->angulus;
           f32  d      = spectator && spectator->adest
               && _modulus(spectator->y - a->y) < 3.0f
               ? _distantia(a, spectator->x, spectator->z) : INFINITUM;

    si (a->status == VITA_LOQUITUR)
    {
        corpus = _directio(v->incolae[a->socius].x - a->x,
            v->incolae[a->socius].z - a->z);
    }
    alioquin si (a->status != VITA_AMBULAT && a->statio >= 0)
    {
        constans VitaStatio* s = &v->rete.stationes[a->statio];

        corpus = _directio(s->d_x, s->d_z);
    }
    si (d < 4.5f && d > 0.05f && a->status != VITA_CANIT)
    {
        f32 g = _directio(spectator->x - a->x, spectator->z - a->z);

        si (a->status == VITA_STAT && d < 3.0f)
        {
            corpus = g;
        }
        g      = _angulus(g - a->angulus);
        /* quod a tergo est non videt */
        caput  = _modulus(g) < 2.0f ? _cogere(g, -1.0f, 1.0f) : 0.0f;
        /* inter loquendum breviter tantum aspicit */
        si (   (a->status == VITA_LOQUITUR && (a->dicit || d > 2.5f))
            || (a->status == VITA_OPERATUR && a->mandatum))
        {
            caput = 0.0f;
        }
    }
    a->caput += (caput - a->caput) * _cogere(5.0f * dt, 0.0f, 1.0f);
    si (a->status != VITA_AMBULAT)
    {
        f32 g = _angulus(corpus - a->angulus);

        a->angulus = _angulus(a->angulus + _cogere(g * 4.0f, -2.6f,
            2.6f) * dt);
    }
}


/* ==================================================
 * Exposita
 * ================================================== */

interior b32
_rete_sanum (
    constans VitaRete* r)
{
    s32 k;
    s32 j;

    si (   !r || r->punctorum <= 0 || !r->puncta || r->iterum < 0
        || r->stationum < 0 || (r->iterum && (!r->itinera
            || !r->vicini)) || (r->stationum && !r->stationes))
    {
        redde FALSUM;
    }
    per (k = 0; k < r->iterum; k++)
    {
        si (   r->itinera[k].a < 0 || r->itinera[k].a >= r->punctorum
            || r->itinera[k].b < 0 || r->itinera[k].b >= r->punctorum)
        {
            redde FALSUM;
        }
    }
    per (k = 0; k < r->punctorum; k++)
    {
        per (j = 0; j < r->puncta[k].numerus; j++)
        {
            s32 i = r->puncta[k].primus + j;

            si (   i < 0 || i >= II * r->iterum || r->vicini[i] < 0
                || r->vicini[i] >= r->iterum)
            {
                redde FALSUM;
            }
        }
    }
    per (k = 0; k < r->stationum; k++)
    {
        constans VitaStatio* s = &r->stationes[k];

        si (   s->punctum < 0 || s->punctum >= r->punctorum
            || s->par < -1 || s->par >= r->stationum || s->par == k)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* numeri vicinorum et longitudines ex punctis et itineribus: vocans
 * series puncta (primus, numerus vacua) et vicini dat */
vacuum
incola_vitae_rete_nectere (
    VitaRete* r)
{
    s32 primus = 0;
    s32 k;
    s32 j;

    per (k = 0; k < r->punctorum; k++)
    {
        VitaPunctum* p = &r->puncta[k];

        p->primus   = primus;
        p->numerus  = 0;
        per (j = 0; j < r->iterum; j++)
        {
            si (r->itinera[j].a == k || r->itinera[j].b == k)
            {
                r->vicini[primus++] = j;
                p->numerus++;
            }
        }
    }
    per (j = 0; j < r->iterum; j++)
    {
                    VitaIter* i    = &r->itinera[j];
        constans VitaPunctum* a    = &r->puncta[i->a];
        constans VitaPunctum* b    = &r->puncta[i->b];
                         f32  d_x  = b->x - a->x;
                         f32  d_y  = b->y - a->y;
                         f32  d_z  = b->z - a->z;

        i->longitudo  = (f32)sqrt((f64)(d_x * d_x + d_y * d_y
            + d_z * d_z));
        i->latitudo   = a->latitudo < b->latitudo ? a->latitudo
            : b->latitudo;
    }
}

/* vicus exemplaris: area cum novem punctis, viae quattuor cum
 * latitudine sua, circuitus exterior */
b32
incola_vitae_exemplar (
     Piscina* piscina,
    VitaRete* r)
{
    hic_manens constans f32 LATITUDINES[IV] = {
        3.4f, 2.4f, 2.0f, 1.6f
    };
    hic_manens constans f32 STATIONES[XX][VIII] = {
        /* x, z, d_x, d_z, genus, punctum, par, opus */
        { -2.5f, -1.8f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f },
        { -1.1f, -1.8f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 1.8f, -2.5f, 0.0f, 1.0f, 0.0f, 2.0f, 3.0f },
        { 1.8f, -1.1f, 0.0f, -1.0f, 0.0f, 2.0f, 2.0f },
        { 1.1f, 1.8f, 1.0f, 0.0f, 0.0f, 8.0f, 5.0f },
        { 2.5f, 1.8f, -1.0f, 0.0f, 0.0f, 8.0f, 4.0f },
        { -1.8f, 1.8f, 0.7f, 0.7f, 4.0f, 6.0f, -1.0f },
        { 7.0f, 1.2f, 0.0f, -1.0f, 1.0f, 9.0f, -1.0f },
        { -13.0f, 0.9f, 0.0f, -1.0f, 1.0f, 15.0f, -1.0f },
        { 0.9f, 10.0f, -1.0f, 0.0f, 1.0f, 18.0f, -1.0f },
        { -1.0f, -13.0f, 1.0f, 0.0f, 2.0f, 23.0f, -1.0f },
        { 17.0f, 1.8f, -1.0f, 0.0f, 5.0f, 12.0f, -1.0f },
        { 12.0f, 12.9f, 0.0f, -1.0f, 3.0f, 25.0f, -1.0f },
        { -12.0f, 12.9f, 0.0f, -1.0f, 3.0f, 26.0f, -1.0f },
        { -12.0f, -12.9f, 0.0f, 1.0f, 2.0f, 27.0f, -1.0f },
        { 12.0f, -12.9f, 0.0f, 1.0f, 1.0f, 28.0f, -1.0f },
        { -7.7f, 1.0f, 0.0f, 1.0f, 4.0f, 14.0f, -1.0f, 1.0f },
        { 8.2f, 1.9f, 0.0f, 1.0f, 1.0f, 10.0f, -1.0f, 2.0f },
        { 10.4f, 1.9f, 0.0f, -1.0f, 1.0f, 11.0f, -1.0f, 3.0f },
        { 10.4f, 1.2f, 0.0f, 1.0f, 1.0f, 11.0f, -1.0f, 4.0f }
    };
    s32 k;
    s32 j;

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->puncta  = (VitaPunctum*)piscina_allocare_ordinatum(piscina, XXIX
        * magnitudo(VitaPunctum), IV);
    r->itinera = (VitaIter*)piscina_allocare_ordinatum(piscina, L
        * magnitudo(VitaIter), IV);
    r->vicini = (s32*)piscina_allocare_ordinatum(piscina, C
        * magnitudo(s32), IV);
    r->stationes = (VitaStatio*)piscina_allocare_ordinatum(piscina, XX
        * magnitudo(VitaStatio), IV);
    si (!r->puncta || !r->itinera || !r->vicini || !r->stationes)
    {
        redde FALSUM;
    }
    memset(r->puncta, ZEPHYRUM, XXIX * magnitudo(VitaPunctum));
    r->punctorum = 29;
    r->stationum = 20;
    per (k = 0; k < 9; k++)
    {
        r->puncta[k].x         = 3.5f * (f32)(k % 3 - 1);
        r->puncta[k].z         = 3.5f * (f32)(k / 3 - 1);
        r->puncta[k].latitudo  = 3.4f;
        per (j = 0; j < k; j++)
        {
            s32 d_x = k % 3 - j % 3;
            s32 d_z = k / 3 - j / 3;

            si (d_x * d_x + d_z * d_z == 1)
            {
                r->itinera[r->iterum].a = j;
                r->itinera[r->iterum].b = k;
                r->iterum++;
            }
        }
    }
    per (k = 0; k < 4; k++)
    {
        /* +x, -x, +z, -z: quattuor puncta usque ad circuitum */
        s32 initium = k == 0 ? 5 : k == 1 ? 3 : k == 2 ? 7 : 1;

        per (j = 0; j < 4; j++)
        {
            s32 n = 9 + k * 4 + j;
            f32 d = 5.5f + 2.17f * (f32)j;

            r->puncta[n].x           = k == 0 ? d : k == 1 ? -d : 0.0f;
            r->puncta[n].z           = k == 2 ? d : k == 3 ? -d : 0.0f;
            r->puncta[n].latitudo    = LATITUDINES[k];
            r->itinera[r->iterum].a  = j ? n - 1 : initium;
            r->itinera[r->iterum].b  = n;
            r->iterum++;
        }
    }
    per (k = 0; k < 4; k++)
    {
        /* anguli circuitus: (+ +), (- +), (- -), (+ -) */
        hic_manens constans s32 VIAE[IV][II] = {
            { 12, 20 }, { 16, 20 }, { 16, 24 }, { 12, 24 }
        };
        s32 n = 25 + k;

        r->puncta[n].x         = k == 0 || k == 3 ? 12.0f : -12.0f;
        r->puncta[n].z         = k < 2 ? 12.0f : -12.0f;
        r->puncta[n].latitudo  = 2.6f;
        per (j = 0; j < 2; j++)
        {
            r->itinera[r->iterum].a = VIAE[k][j];
            r->itinera[r->iterum].b = n;
            r->iterum++;
        }
    }
    per (k = 0; k < r->stationum; k++)
    {
        r->stationes[k].x        = STATIONES[k][ZEPHYRUM];
        r->stationes[k].z        = STATIONES[k][I];
        r->stationes[k].d_x      = STATIONES[k][II];
        r->stationes[k].d_z      = STATIONES[k][III];
        r->stationes[k].y        = 0.0f;
        r->stationes[k].genus    = (s32)STATIONES[k][IV];
        r->stationes[k].punctum  = (s32)STATIONES[k][V];
        r->stationes[k].par      = (s32)STATIONES[k][VI];
        r->stationes[k].opus     = (s32)STATIONES[k][VII];
    }
    incola_vitae_rete_nectere(r);
    redde VERUM;
}

interior b32
_ferrariam_habet (
    constans VitaRete* r)
{
    b32 ignis  = FALSUM;
    b32 incus  = FALSUM;
    s32 k;

    per (k = 0; k < r->stationum; k++)
    {
        ignis = ignis || r->stationes[k].opus == VITA_OPUS_CALEFACIT;
        incus = incus || r->stationes[k].opus == VITA_OPUS_TUNDIT;
    }
    redde ignis && incus;
}

/* mensurae tantum: quam altus, quam cito; pingitur aliter */
interior vacuum
_fabri_praescriptum (
    IncolaePraescriptum* p)
{
    incola_raedarius(p);
    p->genus    = INCOLAE_GENUS_MELES;
    p->ornatus  = ZEPHYRUM;
}

/* locus primus: raedarius ad portam, ceteri per stationes et vias */
interior vacuum
_collocare (
    IncolaVita* v,
           s32  index)
{
    VitaIncola* a = &v->incolae[index];
           s32  k = -1;
           s32  j;

    a->socius      = -1;
    a->statio      = -1;
    a->mixtio      = 1.0f;
    a->tempus      = _inter(&v->sors, 0.0f, 4.0f);
    a->taciturnus  = _inter(&v->sors, 0.0f, 12.0f);
    per (j = 0; j < v->rete.stationum; j++)
    {
        si (   a->munus == VITA_MUNUS_RAEDARIUS && v->occupatae[j] < 0
            && v->rete.stationes[j].genus == VITA_STATIO_PORTA)
        {
            k = j;
            frange;
        }
    }
    si (k < 0 && a->munus == VITA_MUNUS_RAEDARIUS)
    {
        a->munus = VITA_MUNUS_VAGUS;    /* vicus sine porta */
    }
    si (a->munus == VITA_MUNUS_PISTOR)
    {
        k = _opus_quaerere(v, VITA_OPUS_COQUIT);
        si (k < 0)
        {
            a->munus = VITA_MUNUS_VAGUS;    /* vicus sine pistrino */
        }
    }
    si (a->munus == VITA_MUNUS_FABER)
    {
        k = _opus_quaerere(v, VITA_OPUS_CALEFACIT);
    }
    a->operarius = a->munus == VITA_MUNUS_VAGUS
        && !a->praescriptum.laeva && !a->praescriptum.dextra
        && !(a->praescriptum.ornatus & INCOLAE_ORNATUS_SINUS);
    /* dimidia pars iam in via est */
    si (k < 0 && (a->munus == VITA_MUNUS_DIARIUS || index % II))
    {
        k = _stationem_eligere(v, index);
    }
    si (k >= 0)
    {
        constans VitaStatio* s = &v->rete.stationes[k];

        a->statio        = k;
        v->occupatae[k]  = index;
        a->punctum       = s->punctum;
        a->x             = s->x;
        a->y             = s->y;
        a->z             = s->z;
        a->angulus       = _directio(s->d_x, s->d_z);
        a->mora          = _inter(&v->sors, 2.0f, 16.0f);
        si (s->opus)
        {
            _operari(v, index);
        }
        redde;
    }
    a->punctum  = _punctum_eligere(v);
    a->x        = v->rete.puncta[a->punctum].x;
    a->y        = v->rete.puncta[a->punctum].y;
    a->z        = v->rete.puncta[a->punctum].z;
    a->mora     = 0.0f;
}

IncolaVita*
incola_vitam_creare (
              Piscina* piscina,
    constans VitaRete* rete,
                  i32  semen,
                  s32  numerus)
{
    IncolaVita* v;
           s32  faber;
           s32  k;

    si (!piscina || !_rete_sanum(rete) || numerus <= 0)
    {
        redde NIHIL;
    }
    numerus  = numerus > INCOLA_VITA_MAXIMI ? INCOLA_VITA_MAXIMI
        : numerus;
    faber    = _ferrariam_habet(rete) && numerus < INCOLA_VITA_MAXIMI
        ? numerus++ : -1;
    v = (IncolaVita*)piscina_allocare_ordinatum(piscina,
        magnitudo(IncolaVita), VIII);
    si (!v)
    {
        redde NIHIL;
    }
    memset(v, ZEPHYRUM, magnitudo(*v));
    v->rete       = *rete;
    v->incolarum  = numerus;
    v->clausum    = -1;
    v->incolae    = (VitaIncola*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)numerus * magnitudo(VitaIncola), VIII);
    v->occupatae  = (s32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(rete->stationum + 1) * magnitudo(s32), IV);
    v->distantiae  = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)rete->punctorum * magnitudo(f32), IV);
    v->sequentes   = (s32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)rete->punctorum * magnitudo(s32), IV);
    /* anulus et signa */
    v->ordo        = (s32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(II * rete->punctorum + 1) * magnitudo(s32),
        IV);
    si (   !v->incolae || !v->occupatae || !v->distantiae
        || !v->sequentes || !v->ordo)
    {
        redde NIHIL;
    }
    memset(v->incolae, ZEPHYRUM, (memoriae_index)numerus
        * magnitudo(VitaIncola));
    per (k = 0; k < rete->stationum; k++)
    {
        v->occupatae[k] = -1;
    }
    sors_seminare(&v->sors, (i64)semen, 72);
    per (k = 0; k < numerus; k++)
    {
        VitaIncola* a = &v->incolae[k];
               f32  propria;

        incola_vitae_praescriptum(semen, k, &a->praescriptum,
            &a->munus);
        si (k == faber)
        {
            _fabri_praescriptum(&a->praescriptum);
            a->munus = VITA_MUNUS_FABER;
        }
        /* alacrius quam in specimine: via longa est */
        propria       = incola_motus_celeritas(&a->praescriptum);
        a->celeritas  = propria * _inter(&v->sors, 1.25f, 1.6f);
        a->cadentia   = 1.0f / propria;
        _collocare(v, k);
    }
    redde v;
}

vacuum
incola_vitae_hospites_dare (
                IncolaVita* v,
    constans VitaSpectator* hospites,
                       s32  numerus)
{
    si (v)
    {
        v->hospites = hospites;
        v->hospitum = hospites && numerus > 0 ? numerus : 0;
    }
}

vacuum
incola_vitam_agere (
                IncolaVita* v,
                       f32  dt,
    constans VitaSpectator* spectator)
{
    s32 k;

    si (!v || dt <= 0.0f)
    {
        redde;
    }
    dt = dt > 0.1f ? 0.1f : dt;
    si (spectator && spectator->adest)
    {
        f32 d_x  = spectator->x - v->personae_x;
        f32 d_z  = spectator->z - v->personae_z;
        f32 d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z)) / dt;

        /* longius: posita est, non ambulavit */
        d = d > 40.0f ? 0.0f : d;
        v->personae_velox += (d - v->personae_velox) * _cogere(dt
            * (d > v->personae_velox ? 12.0f : 3.0f), 0.0f, 1.0f);
        v->personae_x = spectator->x;
        v->personae_z = spectator->z;
    }
    per (k = 0; k < v->incolarum; k++)
    {
        VitaIncola* a = &v->incolae[k];

        a->taciturnus = a->taciturnus > 0.0f ? a->taciturnus - dt
            : 0.0f;
        a->mixtio = _cogere(a->mixtio + dt / MIXTIO_TEMPUS, 0.0f, 1.0f);
        si (!_graditur(a->cyclus))
        {
            a->tempus += dt;
        }
        si (a->status != VITA_AMBULAT)
        {
            a->velox = 0.0f;
        }
        commutatio (a->status)
        {
            casus VITA_AMBULAT:
                _ambulare(v, k, dt, spectator);
                frange;
            casus VITA_LOQUITUR:
                _loqui(v, k, dt);
                frange;
            casus VITA_CANIT:
                a->mora -= dt;
                si (a->mora <= 0.0f)
                {
                    _stare(v, k, _inter(&v->sors, 30.0f, 70.0f));
                }
                frange;
            ordinarius:
                _in_statione(v, k, dt);
                frange;
        }
        _spectare(v, k, dt, spectator);
    }
}
