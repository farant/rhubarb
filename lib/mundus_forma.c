/* mundus_forma.c - vide mundus_forma.h */

#include "mundus_forma.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* titulus fragmentum continet? (litterae ut scriptae) */
interior b32
_titulus_continet (
                chorda  titulus,
    constans character* fragmentum)
{
    i32 longitudo = (i32)strlen(fragmentum);
    i32 k;

    per (k = ZEPHYRUM; k + longitudo <= titulus.mensura; k++)
    {
        si (memcmp(titulus.datum + k, fragmentum, longitudo)
            == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* scala statuae cuius positura quietis 'altitudo' alta est (> 0):
 * statua mensurae ignotae ad altitudinem corporis aptatur; statua
 * in unitatibus mundi magnitudinem suam servat, intra fines */
interior f32
_scala_altitudinis (
    constans Statua* statua,
                f32  altitudo)
{
    si (!statua->unitates_mundi)
    {
        redde MUNDUS_CORPORIS_ALTITUDO / altitudo;
    }
    si (altitudo < MUNDUS_CORPORIS_ALTITUDO_MINIMA)
    {
        redde MUNDUS_CORPORIS_ALTITUDO_MINIMA / altitudo;
    }
    si (altitudo > MUNDUS_CORPORIS_ALTITUDO_MAXIMA)
    {
        redde MUNDUS_CORPORIS_ALTITUDO_MAXIMA / altitudo;
    }
    redde 1.0f;
}

MundusForma
mundus_forma (
    constans Statua* statua,
            Piscina* piscina)
{
    constans StatuaRete* rete;
    constans StatuaPars* pars;
            MundusForma  f;
     StereometriaMatrix* matrices = NIHIL;
     StereometriaVector  p;
                    f32  minima[III];
                    f32  maxima[III];
                    f32  altitudo;
                    f32  latitudo;
                    f32  coordinata;
                    b32  aliquid = FALSUM;
                    i32  n;
                    i32  j;
                    i32  k;
                    i32  i;
                    i32  vertex;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.statua                   = statua;
    f.cyclus_ambulandi         = -I;
    f.cyclus_quietis           = -I;
    f.cyclus_currendi          = -I;
    f.cyclus_saltus            = -I;
    f.cyclus_casus             = -I;
    f.cyclus_descensus         = -I;
    f.cyclus_volutionis        = -I;
    f.cyclus_natandi           = -I;
    f.cyclus_fluitandi         = -I;
    f.cyclus_ictus             = -I;
    f.cyclus_pendendi          = -I;
    f.cyclus_prehensionis      = -I;
    f.cyclus_scandendi         = -I;
    f.cyclus_rependi_sinistra  = -I;
    f.cyclus_rependi_dextra    = -I;
    f.cyclus_prosilitionis     = -I;
    f.cyclus_emersionis        = -I;
    f.scala                    = 1.0f;
    f.altitudo                 = MUNDUS_CORPORIS_ALTITUDO;
    si (!statua)
    {
        redde f;
    }
    per (k = ZEPHYRUM; k < statua->cyclorum; k++)
    {
        si (   f.cyclus_ambulandi < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "walk"))
        {
            f.cyclus_ambulandi = (s32)k;
        }
        si (   f.cyclus_currendi < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "run"))
        {
            f.cyclus_currendi = (s32)k;
        }
        si (   f.cyclus_saltus < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "takeoff"))
        {
            f.cyclus_saltus = (s32)k;
        }
        si (   f.cyclus_casus < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "fall"))
        {
            f.cyclus_casus = (s32)k;
        }
        si (   f.cyclus_descensus < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "land"))
        {
            f.cyclus_descensus = (s32)k;
        }
        si (   f.cyclus_volutionis < ZEPHYRUM
            && (   _titulus_continet(statua->cycli[k].titulus,
                       "somersault")
                || _titulus_continet(statua->cycli[k].titulus,
                       "roll")))
        {
            f.cyclus_volutionis = (s32)k;
        }
        si (   f.cyclus_natandi < ZEPHYRUM
            && (   _titulus_continet(statua->cycli[k].titulus,
                       "breaststroke")
                || _titulus_continet(statua->cycli[k].titulus,
                       "swim")))
        {
            f.cyclus_natandi = (s32)k;
        }
        si (   f.cyclus_fluitandi < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "tread"))
        {
            f.cyclus_fluitandi = (s32)k;
        }
        si (   f.cyclus_ictus < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "dash"))
        {
            f.cyclus_ictus = (s32)k;
        }
        si (   f.cyclus_pendendi < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "hang"))
        {
            f.cyclus_pendendi = (s32)k;
        }
        si (   f.cyclus_prehensionis < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "grab"))
        {
            f.cyclus_prehensionis = (s32)k;
        }
        si (   f.cyclus_emersionis < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "ledge"))
        {
            f.cyclus_emersionis = (s32)k;
        }
        si (   f.cyclus_scandendi < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "climb")
            && !_titulus_continet(statua->cycli[k].titulus, "ledge"))
        {
            f.cyclus_scandendi = (s32)k;
        }
        si (   f.cyclus_rependi_sinistra < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus,
                   "shuffle_left"))
        {
            f.cyclus_rependi_sinistra = (s32)k;
        }
        si (   f.cyclus_rependi_dextra < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus,
                   "shuffle_right"))
        {
            f.cyclus_rependi_dextra = (s32)k;
        }
        si (   f.cyclus_prosilitionis < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "lunge"))
        {
            f.cyclus_prosilitionis = (s32)k;
        }
        si (   f.cyclus_quietis < ZEPHYRUM
            && _titulus_continet(statua->cycli[k].titulus, "idle"))

        {
            f.cyclus_quietis = (s32)k;
        }
    }
    si (f.cyclus_ambulandi < ZEPHYRUM && statua->cyclorum > ZEPHYRUM)
    {
        f.cyclus_ambulandi = ZEPHYRUM;
    }
    /* capsa positurae quietis (sine piscina: per sphaeram
     * ambientem) */
    si (piscina)
    {
        matrices = (StereometriaMatrix*)piscina_allocare(piscina,
            ((memoriae_index)statua->nodorum + I)
                * magnitudo(StereometriaMatrix));
    }
    si (matrices)
    {
        statua_positura(statua, -I, 0.0f, matrices);
    }
    per (n = ZEPHYRUM; matrices && n < statua->nodorum; n++)
    {
        si (statua->nodi[n].rete < ZEPHYRUM)
        {
            perge;
        }
        rete = &statua->retia[statua->nodi[n].rete];
        per (j = ZEPHYRUM; j < rete->partium; j++)
        {
            pars = &statua->partes[rete->pars_prima + j];
            per (k = ZEPHYRUM; k < pars->indicum; k++)
            {
                vertex  = statua->indices[pars->index_primus + k] * III;
                p       = stereometria_punctum_transformare(matrices[n],
                    stereometria_vector(statua->positiones[vertex],
                        statua->positiones[vertex + I],
                        statua->positiones[vertex + II]), NIHIL);
                per (i = ZEPHYRUM; i < III; i++)
                {
                    coordinata = i == ZEPHYRUM ? p.x
                        : (i == I ? p.y : p.z);
                    si (!aliquid || coordinata < minima[i])
                    {
                        minima[i] = coordinata;
                    }
                    si (!aliquid || coordinata > maxima[i])
                    {
                        maxima[i] = coordinata;
                    }
                }
                aliquid = VERUM;
            }
        }
    }
    si (!aliquid)
    {
        si (statua->radius > 0.000001f)
        {
            /* sine capsa: sphaera ambiens */
            f.scala     = _scala_altitudinis(statua,
                2.0f * statua->radius);
            f.altitudo  = 2.0f * statua->radius * f.scala;
            f.imum      = statua->centrum.y - statua->radius;
            f.medium_x  = statua->centrum.x;
            f.medium_z  = statua->centrum.z;
        }
        redde f;
    }
    altitudo = maxima[I] - minima[I];
    latitudo = maxima[ZEPHYRUM] - minima[ZEPHYRUM];
    si (maxima[II] - minima[II] > latitudo)
    {
        latitudo = maxima[II] - minima[II];
    }
    si (altitudo > 0.000001f)
    {
        f.scala = _scala_altitudinis(statua, altitudo);
    }
    si (latitudo * f.scala > MUNDUS_CORPORIS_LATITUDO_MAXIMA)
    {
        f.scala = MUNDUS_CORPORIS_LATITUDO_MAXIMA / latitudo;
    }
    si (altitudo > 0.000001f)
    {
        f.altitudo = altitudo * f.scala;
    }
    f.imum      = minima[I];
    f.medium_x  = (minima[ZEPHYRUM] + maxima[ZEPHYRUM]) * 0.5f;
    f.medium_z  = (minima[II] + maxima[II]) * 0.5f;
    redde f;
}

/* primus cyclorum datorum qui adest; aliter -1 */
interior s32
_cyclus_primus (
    s32 a,
    s32 b,
    s32 tertius)
{
    redde a >= ZEPHYRUM ? a : b >= ZEPHYRUM ? b : tertius;
}

/* cyclus statuae quem status corporis vult */
interior s32
_cyclus_status (
    constans MundusForma* forma,
                     s32  status)
{
    commutatio (status)
    {
        casus MUNDUS_STATUS_QUIES:
            redde forma->cyclus_quietis;
        casus MUNDUS_STATUS_CURRIT:
            redde _cyclus_primus(forma->cyclus_currendi,
                forma->cyclus_ambulandi, -I);
        casus MUNDUS_STATUS_SALIT:
            redde _cyclus_primus(forma->cyclus_saltus,
                forma->cyclus_casus, forma->cyclus_quietis);
        casus MUNDUS_STATUS_CADIT:
            redde _cyclus_primus(forma->cyclus_casus,
                forma->cyclus_saltus, forma->cyclus_quietis);
        casus MUNDUS_STATUS_DESCENDIT:
            redde _cyclus_primus(forma->cyclus_descensus,
                forma->cyclus_quietis, -I);
        casus MUNDUS_STATUS_VOLVIT:
            redde _cyclus_primus(forma->cyclus_volutionis,
                forma->cyclus_saltus, forma->cyclus_casus);
        casus MUNDUS_STATUS_NATAT:
            redde _cyclus_primus(forma->cyclus_natandi,
                forma->cyclus_ambulandi, -I);
        casus MUNDUS_STATUS_FLUITAT:
            redde _cyclus_primus(forma->cyclus_fluitandi,
                forma->cyclus_quietis, -I);
        casus MUNDUS_STATUS_ICIT:
            redde _cyclus_primus(forma->cyclus_ictus,
                forma->cyclus_volutionis,
                _cyclus_primus(forma->cyclus_currendi,
                    forma->cyclus_ambulandi, -I));
        casus MUNDUS_STATUS_PENDET:
            redde forma->cyclus_pendendi;
        casus MUNDUS_STATUS_PREHENDIT:
            redde _cyclus_primus(forma->cyclus_prehensionis,
                forma->cyclus_pendendi, -I);
        casus MUNDUS_STATUS_SCANDIT:
            redde _cyclus_primus(forma->cyclus_scandendi,
                forma->cyclus_pendendi, -I);
        casus MUNDUS_STATUS_REPIT_SINISTRA:
            redde _cyclus_primus(forma->cyclus_rependi_sinistra,
                forma->cyclus_pendendi, -I);
        casus MUNDUS_STATUS_REPIT_DEXTRA:
            redde _cyclus_primus(forma->cyclus_rependi_dextra,
                forma->cyclus_pendendi, -I);
        casus MUNDUS_STATUS_PROSILIT:
            redde _cyclus_primus(forma->cyclus_prosilitionis,
                forma->cyclus_scandendi, forma->cyclus_pendendi);
        casus MUNDUS_STATUS_EMERGIT:
            redde _cyclus_primus(forma->cyclus_emersionis,
                forma->cyclus_scandendi, forma->cyclus_pendendi);
        ordinarius:
            redde forma->cyclus_ambulandi;
    }
}

/* tempus in cyclo
: 'tempus' est tempus status. Cursus sine cyclo suo
 * celerior; cycli saltus SEMEL currunt, in tempus status pressi, et
 * in fine manent (casus solus volvitur) */
interior f32
_tempus_status (
    constans MundusForma* forma,
                     s32  status,
                     f32  tempus)
{
    s32 cyclus   = _cyclus_status(forma, status);
    f32 spatium  = 0.0f;
    f32 duratio;

    si (status == MUNDUS_STATUS_CURRIT)
    {
        redde forma->cyclus_currendi < ZEPHYRUM
            ? tempus * MUNDUS_FORMA_CURSUS_SINE_CYCLO : tempus;
    }
    si (status == MUNDUS_STATUS_SALIT)
    {
        spatium = MUNDUS_FORMA_SALTUS_TEMPUS;
    }
    alioquin si (   status == MUNDUS_STATUS_DESCENDIT
                 && cyclus == forma->cyclus_descensus)
    {
        spatium = MUNDUS_DESCENSUS;
    }
    alioquin si (status == MUNDUS_STATUS_VOLVIT)
    {
        spatium = MUNDUS_VOLUTIO;
    }
    alioquin si (   status == MUNDUS_STATUS_ICIT
                 && (   cyclus == forma->cyclus_ictus
                     || cyclus == forma->cyclus_volutionis))
    {
        spatium = MUNDUS_ICTUS_TEMPUS;
    }
    alioquin si (   status == MUNDUS_STATUS_PREHENDIT
                 && cyclus == forma->cyclus_prehensionis)
    {
        spatium = MUNDUS_PREHENSIO;
    }
    alioquin si (   status == MUNDUS_STATUS_PROSILIT
                 && cyclus == forma->cyclus_prosilitionis)
    {
        spatium = MUNDUS_PROSILITIO_TEMPUS;
    }
    alioquin si (   status == MUNDUS_STATUS_EMERGIT
                 && cyclus == forma->cyclus_emersionis)
    {
        spatium = MUNDUS_EMERSIO;
    }
    alioquin si (   status == MUNDUS_STATUS_CADIT
                 && cyclus != forma->cyclus_casus)

    {
        /* sine cyclo casus: finis cycli saltus tenetur */
        tempus   = 1.0f;
        spatium  = 1.0f;
    }
    si (   !(spatium > 0.0f) || cyclus < ZEPHYRUM
        || (i32)cyclus >= forma->statua->cyclorum)
    {
        redde tempus;
    }
    duratio  = forma->statua->cycli[cyclus].duratio;
    tempus   = tempus / spatium;
    redde (tempus < 0.999f ? tempus : 0.999f) * duratio;
}

b32
mundus_corpus_locare (
    constans MundusCorpus* c,
     constans MundusForma* forma,
             StatuaLocata* locata,
                  Piscina* piscina)
{
       constans Statua* statua;
    StereometriaMatrix* matrices;
 StereometriaQuaternio  rotatio;
                   f32  dimidium;
                   f32  tempus;
                   s32  status;
                   s32  prior;

    si (!c || !forma || !forma->statua || !locata || !piscina)
    {
        redde FALSUM;
    }
    statua    = forma->statua;
    matrices  = (StereometriaMatrix*)piscina_allocare(piscina,
        ((memoriae_index)statua->nodorum + I)
            * magnitudo(StereometriaMatrix));
    si (!matrices)
    {
        redde FALSUM;
    }
    /* dum transitus restat, a positura cycli relicti (ad tempus
     * prius) in novam; pondus 0 gradu mutationis ipso */
    /* status ex 'movetur' cogitur, ut corpus manu positum (movetur
     * solum scriptum) ut antea pingatur: motum sine statu ambulat,
     * et stans a motu venit */
    status = c->status >= MUNDUS_STATUS_SALIT ? c->status
        : !c->movetur ? MUNDUS_STATUS_QUIES
        : c->status == MUNDUS_STATUS_CURRIT ? MUNDUS_STATUS_CURRIT
        : MUNDUS_STATUS_AMBULAT;
    prior = c->movetur || c->status_prior >= MUNDUS_STATUS_SALIT
        ? c->status_prior
        : c->status_prior == MUNDUS_STATUS_CURRIT
        ? MUNDUS_STATUS_CURRIT : MUNDUS_STATUS_AMBULAT;
    tempus = _tempus_status(forma, status,
        c->status >= MUNDUS_STATUS_SALIT ? c->tempus_status
        : c->movetur ? c->tempus_motus : c->tempus_quietis);
    si (   status == MUNDUS_STATUS_SCANDIT && c->celeritas_y < 0.0f
        && forma->cyclus_scandendi >= ZEPHYRUM)
    {
        /* deorsum: cyclus scandendi retro currit */
        f32 duratio = statua->cycli[forma->cyclus_scandendi].duratio;

        si (duratio > 0.0f)
        {
            tempus = duratio - (tempus - duratio
                * (f32)floor((f64)(tempus / duratio)));
        }
    }
    statua_positura_mixta(statua, _cyclus_status(forma, prior),
        _tempus_status(forma, prior, c->tempus_prius),
        _cyclus_status(forma, status), tempus,
        1.0f - c->transitus_restat / MUNDUS_TRANSITUS, matrices);
    /* locatio: pedes et medium statuae ad locum corporis, scalata,
     * facie versa (0 = +z, crescit versus +x: rotatio circa y) */
    dimidium          = c->facies * STEREOMETRIA_PI / 360.0f;
    rotatio.x         = 0.0f;
    rotatio.y         = (f32)sin((f64)dimidium);
    rotatio.z         = 0.0f;
    rotatio.w         = (f32)cos((f64)dimidium);
    locata->statua    = statua;
    locata->matrices  = matrices;
    locata->sphaerae  = NIHIL;
    locata->locatio   = stereometria_multiplicare(
        stereometria_ex_trs(stereometria_vector(c->x, c->y, c->z),
            rotatio,
            stereometria_vector(forma->scala, forma->scala,
                forma->scala)),
        stereometria_translatio(stereometria_vector(-forma->medium_x,
            -forma->imum, -forma->medium_z)));
    redde VERUM;
}
