/* statua.c - statua et positura eius (vide statua.h) */

#include "statua.h"
#include <math.h>
#include <string.h>


/* ==================================================
 * Claves
 * ================================================== */

/* valor canalis ad tempus (iam involutum): ante primam prima, post
 * ultimam ultima; inter claves mixtio aut (gradatim) clavis prior.
 * exitus: III valores, rotatio IV */
interior vacuum
_canalem_sumere (
    constans StatuaCanalis* k,
                       f32  tempus,
                       f32* exitus)
{
    StereometriaQuaternio a;
    StereometriaQuaternio b;
                      i32 latus;
                      i32 prior;
                      i32 finis;
                      i32 n;
                      f32 spatium;
                      f32 t;

    latus = k->proprietas == STATUA_ROTATIO ? IV : III;
    prior = ZEPHYRUM;
    finis = k->clavium;
    /* clavis ultima non post tempus (claves crescunt): spatium
     * [prior, finis) bisecatur */
    dum (prior + I < finis)
    {
        i32 media = prior + (finis - prior) / II;

        si (k->tempora[media] <= tempus)
        {
            prior = media;
        }
        alioquin
        {
            finis = media;
        }
    }
    si (   prior + I >= k->clavium || k->gradatim
        || tempus    <= k->tempora[prior])
    {
        per (n = ZEPHYRUM; n < latus; n++)
        {
            exitus[n] = k->valores[prior * latus + n];
        }
        redde;
    }
    spatium  = k->tempora[prior + I] - k->tempora[prior];
    t        = spatium > 0.0f ? (tempus - k->tempora[prior]) / spatium
                              : 0.0f;
    si (k->proprietas != STATUA_ROTATIO)
    {
        per (n = ZEPHYRUM; n < III; n++)
        {
            exitus[n] = k->valores[prior * III + n]
                + (k->valores[(prior + I) * III + n]
                    - k->valores[prior * III + n]) * t;
        }
        redde;
    }
    a.x               = k->valores[prior * IV];
    a.y               = k->valores[prior * IV + I];
    a.z               = k->valores[prior * IV + II];
    a.w               = k->valores[prior * IV + III];
    b.x               = k->valores[(prior + I) * IV];
    b.y               = k->valores[(prior + I) * IV + I];
    b.z               = k->valores[(prior + I) * IV + II];
    b.w               = k->valores[(prior + I) * IV + III];
    a                 = stereometria_quaternio_slerp(a, b, t);
    exitus[ZEPHYRUM]  = a.x;
    exitus[I]         = a.y;
    exitus[II]        = a.z;
    exitus[III]       = a.w;
}

/* partes locales nodi: quies, canalibus cycli superscripta */
nomen structura {
       StereometriaVector translatio;
    StereometriaQuaternio rotatio;
       StereometriaVector scala;
} Partes;

/* quot nodorum partes simul in acervo stant */
#define TURMA  LXIV

/* canalem in partes nodi sui scribere */
interior vacuum
_canalem_applicare (
    constans StatuaCanalis* canalis,
                       f32  tempus,
                    Partes* partes)
{
    f32 v[IV];

    _canalem_sumere(canalis, tempus, v);
    commutatio (canalis->proprietas)
    {
        casus STATUA_TRANSLATIO:
            partes->translatio = stereometria_vector(v[ZEPHYRUM], v[I],
                v[II]);
            frange;
        casus STATUA_SCALA:
            partes->scala = stereometria_vector(v[ZEPHYRUM], v[I],
                v[II]);
            frange;
        ordinarius:
            partes->rotatio.x  = v[ZEPHYRUM];
            partes->rotatio.y  = v[I];
            partes->rotatio.z  = v[II];
            partes->rotatio.w  = v[III];
            partes->rotatio    = stereometria_quaternio_normalizare(
                partes->rotatio);
            frange;
    }
}

/* partes nodorum [primus, primus + numerus): canales SEMEL
 * percurruntur, non semel per nodum */
interior vacuum
_partes_locales (
           constans Statua* s,
     constans StatuaCyclus* cyclus,
                       f32  tempus,
                       i32  primus,
                       i32  numerus,
                    Partes* partes)
{
    i32 k;
    i32 n;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        partes[k].translatio  = s->nodi[primus + k].translatio;
        partes[k].rotatio     = s->nodi[primus + k].rotatio;
        partes[k].scala       = s->nodi[primus + k].scala;
    }
    per (n = ZEPHYRUM; cyclus && n < cyclus->canalium; n++)
    {
        /* nodus ante primum: differentia sine signo ultra numerum */
        k = (i32)cyclus->canales[n].nodus - primus;
        si (k < numerus)
        {
            _canalem_applicare(&cyclus->canales[n], tempus, &partes[k]);
        }
    }
}

/* a + (b - a) * t per axem */
interior StereometriaVector
_vectores_miscere (
    StereometriaVector a,
    StereometriaVector b,
                   f32 t)
{
    redde stereometria_vector(a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t);
}

/* positura ad tempora iam involuta; cyclus NIHIL = quies. pondus 0:
 * cyclus_a solus (cyclus_b non legitur); aliter partes utriusque per
 * nodum miscentur ANTE compositionem */
interior vacuum
_positura (
           constans Statua* s,
     constans StatuaCyclus* cyclus_a,
                       f32  tempus_a,
     constans StatuaCyclus* cyclus_b,
                       f32  tempus_b,
                       f32  pondus,
        StereometriaMatrix* matrices)
{
    Partes a[TURMA];
    Partes b[TURMA];
       i32 primus;
       i32 numerus;
       i32 k;
       i32 nodus;

    /* primum matrices LOCALES per turmas, deinde secundum ordinem
     * (parentes ante liberos) in loco suo componuntur */
    per (primus = ZEPHYRUM; primus < s->nodorum; primus += TURMA)
    {
        numerus = s->nodorum - primus < TURMA ? s->nodorum - primus
            : TURMA;
        _partes_locales(s, cyclus_a, tempus_a, primus, numerus, a);
        si (pondus > 0.0f)
        {
            _partes_locales(s, cyclus_b, tempus_b, primus, numerus, b);
        }
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            si (pondus > 0.0f)
            {
                a[k].translatio  = _vectores_miscere(a[k].translatio,
                    b[k].translatio, pondus);
                a[k].rotatio     = stereometria_quaternio_slerp(
                    a[k].rotatio, b[k].rotatio, pondus);
                a[k].scala       = _vectores_miscere(a[k].scala,
                    b[k].scala, pondus);
            }
            matrices[primus + k] = stereometria_ex_trs(a[k].translatio,
                a[k].rotatio, a[k].scala);
        }
    }
    per (k = ZEPHYRUM; k < s->nodorum; k++)
    {
        nodus = s->ordo[k];
        si (s->nodi[nodus].parens >= ZEPHYRUM)
        {
            matrices[nodus] = stereometria_multiplicare(
                matrices[s->nodi[nodus].parens], matrices[nodus]);
        }
    }
}

/* cyclus indicis (NIHIL = quies: -1 aut extra fines); tempus per
 * durationem eius involvitur */
interior constans StatuaCyclus*
_cyclum_involvere (
    constans Statua* statua,
                s32  cyclus,
                f32* tempus)
{
    constans StatuaCyclus* c;

    si (cyclus < ZEPHYRUM || cyclus >= (s32)statua->cyclorum)
    {
        redde NIHIL;
    }
    c = &statua->cycli[cyclus];
    si (c->duratio > 0.0f)
    {
        *tempus = *tempus - (f32)floor((f64)(*tempus / c->duratio))
            * c->duratio;
        /* rotundatio: numquam ad durationem ipsam */
        si (*tempus >= c->duratio || *tempus < 0.0f)
        {
            *tempus = 0.0f;
        }
    }
    alioquin
    {
        *tempus = 0.0f;
    }
    redde c;
}

vacuum
statua_positura (
       constans Statua* statua,
                   s32  cyclus,
                   f32  tempus,
    StereometriaMatrix* matrices)
{
    constans StatuaCyclus* c;

    si (!statua || !matrices)
    {
        redde;
    }
    c = _cyclum_involvere(statua, cyclus, &tempus);
    _positura(statua, c, tempus, NIHIL, 0.0f, 0.0f, matrices);
}

vacuum
statua_positura_mixta (
       constans Statua* statua,
                   s32  cyclus_a,
                   f32  tempus_a,
                   s32  cyclus_b,
                   f32  tempus_b,
                   f32  pondus,
    StereometriaMatrix* matrices)
{
    constans StatuaCyclus* a;
    constans StatuaCyclus* b;

    si (!statua || !matrices)
    {
        redde;
    }
    a = _cyclum_involvere(statua, cyclus_a, &tempus_a);
    b = _cyclum_involvere(statua, cyclus_b, &tempus_b);
    /* pondus non positivum (aut non numerus): _positura a solum
     * sumit */
    si (pondus >= 1.0f)
    {
        _positura(statua, b, tempus_b, NIHIL, 0.0f, 0.0f, matrices);
        redde;
    }
    _positura(statua, a, tempus_a, b, tempus_b, pondus, matrices);
}


/* ==================================================
 * Finire: probatio, ordo, sphaera
 * ================================================== */

/* [primus, primus + numerus) intra [0, summa)? (sine superfluxu) */
interior b32
_intra (
    i32 primus,
    i32 numerus,
    i32 summa)
{
    redde primus <= summa && numerus <= summa - primus;
}

interior b32
_canalis_sanus (
    constans StatuaCanalis* k,
                       i32  nodorum)
{
    i32 n;

    si (   k->nodus < ZEPHYRUM || k->nodus >= (s32)nodorum
        || k->clavium < I || !k->tempora || !k->valores
        || (   k->proprietas != STATUA_TRANSLATIO
            && k->proprietas != STATUA_ROTATIO
            && k->proprietas != STATUA_SCALA))
    {
        redde FALSUM;
    }
    per (n = ZEPHYRUM; n < k->clavium; n++)
    {
        /* comparatio negata NaN quoque recusat */
        si (!(k->tempora[n] >= 0.0f))
        {
            redde FALSUM;
        }
        si (n > ZEPHYRUM && !(k->tempora[n] >= k->tempora[n - I]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_sana (
    constans Statua* s)
{
    i32 n;
    i32 k;

    si (   (s->nodorum && !s->nodi) || (s->retium && !s->retia)
        || (s->partium && !s->partes) || (s->indicum && !s->indices)
        || (s->materiarum && !s->materiae)
        || (s->texturarum && !s->texturae)
        || (s->cyclorum && !s->cycli)
        || (s->verticum
            && (!s->positiones || !s->normales || !s->coordinatae)))
    {
        redde FALSUM;
    }
    per (n = ZEPHYRUM; n < s->nodorum; n++)
    {
        si (   s->nodi[n].parens < -I
            || s->nodi[n].parens >= (s32)s->nodorum
            || s->nodi[n].rete < -I
            || s->nodi[n].rete   >= (s32)s->retium)
        {
            redde FALSUM;
        }
    }
    per (n = ZEPHYRUM; n < s->retium; n++)
    {
        si (!_intra(s->retia[n].pars_prima, s->retia[n].partium,
            s->partium))
        {
            redde FALSUM;
        }
    }
    per (n = ZEPHYRUM; n < s->partium; n++)
    {
        si (   !_intra(s->partes[n].index_primus, s->partes[n].indicum,
                   s->indicum)
            || s->partes[n].indicum % III != ZEPHYRUM
            || s->partes[n].materia < -I
            || s->partes[n].materia       >= (s32)s->materiarum)
        {
            redde FALSUM;
        }
    }
    per (n = ZEPHYRUM; n < s->indicum; n++)
    {
        si (s->indices[n] >= s->verticum)
        {
            redde FALSUM;
        }
    }
    per (n = ZEPHYRUM; n < s->materiarum; n++)
    {
        si (   s->materiae[n].textura < -I
            || s->materiae[n].textura >= (s32)s->texturarum
            || s->materiae[n].tabula_normalium > s->texturarum
            || s->materiae[n].tabula_physica > s->texturarum
            || !(s->materiae[n].proiecta >= 0.0f)
            || s->materiae[n].proiecta > 1.0e9f
            || !(s->materiae[n].mixtio >= 0.0f)
            || s->materiae[n].mixtio > 1000.0f
            || (   s->materiae[n].mixtio > 0.0f
                && s->materiae[n].mixtio <= 1.0f)
            || !(s->materiae[n].tempestas >= 0.0f)
            || s->materiae[n].tempestas > 1.0f)
        {
            redde FALSUM;
        }
    }
    per (n = ZEPHYRUM; n < s->texturarum; n++)
    {
        si (   !s->texturae[n].pixela || s->texturae[n].latitudo < I
            || s->texturae[n].altitudo < I)
        {
            redde FALSUM;
        }
    }
    per (n = ZEPHYRUM; n < s->cyclorum; n++)
    {
        si (   (s->cycli[n].canalium && !s->cycli[n].canales)
            || !(s->cycli[n].duratio >= 0.0f))
        {
            redde FALSUM;
        }
        per (k = ZEPHYRUM; k < s->cycli[n].canalium; k++)
        {
            si (!_canalis_sanus(&s->cycli[n].canales[k], s->nodorum))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* ordo: transitus repetiti, nodus ponitur cum parens positus est;
 * transitus sine progressu = circulus */
interior b32
_ordinem_computare (
     Statua* s,
    Piscina* piscina)
{
    b32* positus;
    i32  positi = ZEPHYRUM;
    i32  ante;
    i32  n;

    si (s->nodorum == ZEPHYRUM)
    {
        s->ordo = NIHIL;
        redde VERUM;
    }
    s->ordo  = (i32*)piscina_allocare(piscina,
        s->nodorum * magnitudo(i32));
    positus  = (b32*)piscina_allocare(piscina,
        s->nodorum * magnitudo(b32));
    si (!s->ordo || !positus)
    {
        redde FALSUM;
    }
    memset(positus, ZEPHYRUM, s->nodorum * magnitudo(b32));
    dum (positi < s->nodorum)
    {
        ante = positi;
        per (n = ZEPHYRUM; n < s->nodorum; n++)
        {
            si (   !positus[n]
                && (   s->nodi[n].parens < ZEPHYRUM
                    || positus[s->nodi[n].parens]))
            {
                positus[n]         = VERUM;
                s->ordo[positi++]  = n;
            }
        }
        si (positi == ante)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* vertices nodorum cum retibus, in positura data, visitati: modus 0
 * capsam (minimum, maximum) extendit, modus I distantiam maximam a
 * centro */
interior vacuum
_vertices_metiri (
                constans Statua* s,
    constans StereometriaMatrix* matrices,
                            b32  radium,
             StereometriaVector* minimum,
             StereometriaVector* maximum,
                            b32* coeptum,
                            f32* radius)
{
    constans StatuaRete* rete;
    constans StatuaPars* pars;
     StereometriaVector  p;
                    i32  n;
                    i32  k;
                    i32  j;
                    i32  v;
                    f32  d;

    per (n = ZEPHYRUM; n < s->nodorum; n++)
    {
        si (s->nodi[n].rete < ZEPHYRUM)
        {
            perge;
        }
        rete = &s->retia[s->nodi[n].rete];
        per (k = ZEPHYRUM; k < rete->partium; k++)
        {
            pars = &s->partes[rete->pars_prima + k];
            per (j = ZEPHYRUM; j < pars->indicum; j++)
            {
                v = s->indices[pars->index_primus + j];
                p = stereometria_punctum_transformare(matrices[n],
                    stereometria_vector(s->positiones[v * III],
                        s->positiones[v * III + I],
                        s->positiones[v * III + II]), NIHIL);
                si (radium)
                {
                    d = stereometria_longitudo(
                        stereometria_subtrahere(p, s->centrum));
                    si (d > *radius)
                    {
                        *radius = d;
                    }
                    perge;
                }
                si (!*coeptum)
                {
                    *minimum = p;
                    *maximum = p;
                    *coeptum = VERUM;
                    perge;
                }
                si (p.x < minimum->x)
                {
                    minimum->x = p.x;
                }
                si (p.y < minimum->y)
                {
                    minimum->y = p.y;
                }
                si (p.z < minimum->z)
                {
                    minimum->z = p.z;
                }
                si (p.x > maximum->x)
                {
                    maximum->x = p.x;
                }
                si (p.y > maximum->y)
                {
                    maximum->y = p.y;
                }
                si (p.z > maximum->z)
                {
                    maximum->z = p.z;
                }
            }
        }
    }
}

/* sphaera positurae quietis: transitus primus capsam verticum,
 * secundus distantiam maximam a centro capsae. Cycli NON intrant:
 * pars quae in cyclo longe volat (saxum iactum) sphaeram, et ergo
 * mensuram statuae in pictura, ne regat */
interior b32
_sphaeram_computare (
     Statua* s,
    Piscina* piscina)
{
    StereometriaMatrix* matrices;
    StereometriaVector  minimum;
    StereometriaVector  maximum;
                   b32  coeptum = FALSUM;
                   b32  radium;

    s->centrum  = stereometria_vector(0.0f, 0.0f, 0.0f);
    s->radius   = 0.0f;
    minimum     = s->centrum;
    maximum     = s->centrum;
    si (s->nodorum == ZEPHYRUM)
    {
        redde VERUM;
    }
    matrices = (StereometriaMatrix*)piscina_allocare(piscina,
        s->nodorum * magnitudo(StereometriaMatrix));
    si (!matrices)
    {
        redde FALSUM;
    }
    _positura(s, NIHIL, 0.0f, NIHIL, 0.0f, 0.0f, matrices);
    per (radium = FALSUM; radium <= VERUM; radium++)
    {
        _vertices_metiri(s, matrices, radium, &minimum, &maximum,
            &coeptum, &s->radius);
        si (!radium)
        {
            s->centrum = stereometria_scalare(
                stereometria_addere(minimum, maximum), 0.5f);
        }
    }
    redde VERUM;
}

b32
statua_finire (
     Statua* statua,
    Piscina* piscina)
{
    si (statua)
    {
        statua->textus = NIHIL;      /* geometria nova: vetus fallit */
    }
    redde statua && piscina && _sana(statua)
        && _ordinem_computare(statua, piscina)
        && _sphaeram_computare(statua, piscina);
}
