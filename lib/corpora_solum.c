/*
 * corpora_solum.c - solum planum cum foramine (vide corpora_solum.h)
 *
 * Costa recta e et ora circuli (tangens t) se in uno loco transeunt:
 * vis inter duas acies secundum e x t agit. Costa plana iacens sursum
 * pellitur, costa recta stans medium versus, inclinata inter has.
 */

#include "corpora_solum.h"
#include "corpora_vector_interna.h"

#include <math.h>
#include <string.h>

/* angulus tam prope sub plano adhuc in plano iacet: foramen sub
 * corpore quieto transiens id neque trahit neque proicit */
#define LIMEN_PLANI          0.015f
/* conus normalium costae tanto laxatur */
#define TOLERANTIA_CONI      0.15f
/* anguli profundissimo tam pares ut quasi facies una sint */
#define PAR_PROFUNDITAS      0.002f
#define CANDIDATA_MAXIMA     (CORPORA_COSTAE_MAXIMAE * II)
#define ITERATIONES          VIII
/* vestigia */
#define VESTIGIUM_PLANI      0x1000u
#define VESTIGIUM_PARIETIS   0x2000u
#define VESTIGIUM_ORAE       0x3000u

nomen structura {
        constans CorporaSolum* solum;
    constans CorporaSoliMotus* motus;
                          f32  margo;
                          i32  planorum;
                          i32  laterum;
           CorporaSoliPunctum  plana[CORPORA_ANGULI_MAXIMI];
           CorporaSoliPunctum  latera[CANDIDATA_MAXIMA
                                   + CORPORA_ANGULI_MAXIMI];
} Collectio;


/* ==================================================
 * AUXILIA
 * ================================================== */

/* medium versus ab x; @distantia a centro. In centro ipso: -x */
interior StereometriaVector
_medium_versus (
    constans CorporaSolum* s,
       StereometriaVector  p,
                      f32* distantia)
{
    f32 x = s->foramen.x - p.x;
    f32 z = s->foramen.z - p.z;
    f32 d = (f32)sqrt((f64)(x * x + z * z));

    *distantia = d;
    si (!(d > 1.0e-6f))
    {
        redde _vector(-1.0f, 0.0f, 0.0f);
    }
    redde _vector(x / d, 0.0f, z / d);
}

interior StereometriaVector
_in_ora (
    constans CorporaSolum* s,
       StereometriaVector  intus)
{
    redde _vector(s->foramen.x - intus.x * s->foramen.radius,
        s->altitudo, s->foramen.z - intus.z * s->foramen.radius);
}

/* punctum colligere si satis prope est aut hoc gradu perveniet */
interior vacuum
_colligere (
             Collectio* c,
       CorporaSoliPars  pars,
    StereometriaVector  locus,
    StereometriaVector  normalis,
                   f32  profunditas,
                   i32  vestigium)
{
     constans CorporaForamen* f       = &c->solum->foramen;
          CorporaSoliPunctum* p;
          StereometriaVector  intus;
                         f32  distantia;
                         f32  accessus   = 0.0f;
                         f32  celeritas  = 0.0f;

    si (pars != CORPORA_SOLI_PLANUM)
    {
        intus      = _medium_versus(c->solum, locus, &distantia);
        /* ora et paries cum foramine moventur et radio recedunt */
        celeritas  = normalis.x * f->velocitas_x
            + normalis.z * f->velocitas_z
            - f->accretio * _productum(normalis, intus);
    }
    si (c->motus)
    {
        accessus = _productum(normalis, _addere(c->motus->velocitas,
            _crux(c->motus->angularis, _subtrahere(locus,
            c->motus->centrum))));
        accessus = (celeritas - accessus) * c->motus->tempus;
        accessus = accessus > 0.0f ? accessus : 0.0f;
    }
    si (   !(profunditas > -(c->margo + accessus))
        || (pars != CORPORA_SOLI_PLANUM
        && c->laterum == CANDIDATA_MAXIMA + CORPORA_ANGULI_MAXIMI))
    {
        redde;
    }
    p = pars == CORPORA_SOLI_PLANUM ? &c->plana[c->planorum++]
        : &c->latera[c->laterum++];
    /* medium inter superficies */
    p->locus        = _secundum(locus, normalis, profunditas * 0.5f);
    p->normalis     = normalis;
    p->profunditas  = profunditas;
    p->celeritas    = celeritas;
    p->vestigium    = vestigium;
    p->pars         = pars;
}


/* ==================================================
 * ROTUNDA
 * ================================================== */

/* sphaera circa punctum: planum aut paries. Quod super foramen est
 * ad oram pertinet */
interior vacuum
_sphaera_plana (
             Collectio* c,
    StereometriaVector  p,
                   f32  radius,
                   i32  vestigium)
{
    constans CorporaSolum* s = c->solum;
       StereometriaVector  intus;
                      f32  distantia;
                      f32  sub    = s->altitudo - p.y;
                      f32  extra;

    intus = _medium_versus(s, p, &distantia);
    extra = distantia - s->foramen.radius;
    si (   !(s->foramen.radius > 0.0f) || (extra >= 0.0f
        && sub <= extra))
    {
        _colligere(c, CORPORA_SOLI_PLANUM, _vector(p.x, p.y - radius,
            p.z), _vector(0.0f, 1.0f, 0.0f), radius + sub,
            VESTIGIUM_PLANI + vestigium);
    }
    alioquin si (sub > 0.0f)
    {
        _colligere(c, CORPORA_SOLI_PARIES, _secundum(p, intus,
            -radius), intus, radius + extra - s->recessus * sub,
            VESTIGIUM_PARIETIS + vestigium);
    }
}

/* punctum p corporis rotundi contra punctum orae */
interior vacuum
_sphaera_orae (
             Collectio* c,
    StereometriaVector  p,
    StereometriaVector  intus,
                   f32  radius,
                   i32  vestigium)
{
    StereometriaVector q = _in_ora(c->solum, intus);
    StereometriaVector n = _subtrahere(p, q);
                   f32 d = (f32)sqrt((f64)_productum(n, n));

    si (!(d > 1.0e-6f))
    {
        n = intus;
        d = 0.0f;
    }
    alioquin
    {
        n = _scalare(n, 1.0f / d);
    }
    /* q in medio inter superficies, ut in aliis: a corpore visum */
    _colligere(c, CORPORA_SOLI_ORA, _secundum(q, n, d - radius), n,
        radius - d, VESTIGIUM_ORAE + vestigium);
}

/* punctum rotundum super foramen: ora proxima, et si corpus foramine
 * latius est etiam latera reliqua, ut in ora sedere possit */
interior vacuum
_sphaera_super (
             Collectio* c,
    StereometriaVector  p,
                   f32  radius,
                   i32  vestigium)
{
    constans CorporaSolum* s = c->solum;
       StereometriaVector  intus;
       StereometriaVector  latus;
                      f32  distantia;

    intus = _medium_versus(s, p, &distantia);
    si (   !(distantia < s->foramen.radius) || p.y < s->altitudo)
    {
        redde;
    }
    latus = _vector(-intus.z, 0.0f, intus.x);
    _sphaera_orae(c, p, intus, radius, vestigium);
    _sphaera_orae(c, p, latus, radius, vestigium + I);
    _sphaera_orae(c, p, _scalare(latus, -1.0f), radius,
        vestigium + II);
    _sphaera_orae(c, p, _scalare(intus, -1.0f), radius,
        vestigium + III);
}

/* t ubi segmentum circulum transit; Redde: numerus (0 .. II) realium,
 * etiam extra 0 .. I */
interior b32
_transitus (
    constans CorporaSolum* s,
       StereometriaVector  a,
       StereometriaVector  e,
                      f32* t)
{
    f32 x   = a.x - s->foramen.x;
    f32 z   = a.z - s->foramen.z;
    f32 ee  = e.x * e.x + e.z * e.z;
    f32 pe  = x * e.x + z * e.z;
    f32 d  = pe * pe - ee * (x * x + z * z
        - s->foramen.radius * s->foramen.radius);

    si (!(ee > 1.0e-8f * (ee + e.y * e.y)) || !(d > 0.0f))
    {
        redde FALSUM;
    }
    d            = (f32)sqrt((f64)d);
    t[ZEPHYRUM]  = (-pe - d) / ee;
    t[I]         = (-pe + d) / ee;
    redde VERUM;
}

/* latus capsulae contra oram: puncta proxima alternatim quaeruntur */
interior vacuum
_latus_capsulae (
             Collectio* c,
    StereometriaVector  a,
    StereometriaVector  b,
                   f32  radius)
{
    constans CorporaSolum* s   = c->solum;
       StereometriaVector  e   = _subtrahere(b, a);
                      f32  ee  = _productum(e, e);
                      f32  initia[III];
                      f32  fines[III];
                      b32  valent[III];
                      f32  bina[II];
                      i32  i;
                      i32  k;

    si (!(ee > 0.0f))
    {
        redde;
    }
    valent[ZEPHYRUM]  = _transitus(s, a, e, bina);
    valent[I]         = valent[ZEPHYRUM];
    initia[ZEPHYRUM]  = valent[ZEPHYRUM] ? bina[ZEPHYRUM] : 0.0f;
    initia[I]         = valent[I] ? bina[I] : 0.0f;
    valent[II]        = e.y * e.y > 1.0e-8f * ee;
    initia[II]        = valent[II] ? (s->altitudo - a.y) / e.y : 0.0f;
    per (i = ZEPHYRUM; i < III; i++)
    {
        StereometriaVector p;
        StereometriaVector intus;
                       f32 distantia;
                       f32 t = initia[i];

        si (!valent[i] || !(t > 0.0f) || !(t < 1.0f))
        {
            valent[i] = FALSUM;
            perge;
        }
        per (k = ZEPHYRUM; k < ITERATIONES; k++)
        {
            p      = _secundum(a, e, t);
            intus  = _medium_versus(s, p, &distantia);
            t      = _productum(_subtrahere(_in_ora(s, intus), a), e)
                / ee;
            t      = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        }
        /* capita ipsa ut sphaerae iam tractantur */
        valent[i]  = t > 0.0f && t < 1.0f;
        fines[i]   = t;
        per (k = ZEPHYRUM; k < i && valent[i]; k++)
        {
            valent[i] = !(valent[k] && (fines[i] - fines[k])
                * (fines[i] - fines[k]) * ee < 0.01f * radius * radius);
        }
        si (!valent[i])
        {
            perge;
        }
        p      = _secundum(a, e, t);
        intus  = _medium_versus(s, p, &distantia);
        /* ultra oram super planum: normalis foras inclinaretur */
        si (distantia > s->foramen.radius + 0.01f * radius)
        {
            valent[i] = FALSUM;
            perge;
        }
        _sphaera_orae(c, p, intus, radius, XVI + i);
    }
}


/* ==================================================
 * CONVEXUM
 * ================================================== */

interior vacuum
_anguli_tactus (
                   Collectio* c,
    constans CorporaConvexum* k,
 constans StereometriaVector* anguli)
{
    constans CorporaSolum* s       = c->solum;
       StereometriaVector  sursum  = _vector(0.0f, 1.0f, 0.0f);
                      f32  imum    = anguli[ZEPHYRUM].y;
                      i32  i;

    per (i = I; i < k->angulorum; i++)
    {
        imum = anguli[i].y < imum ? anguli[i].y : imum;
    }
    per (i = ZEPHYRUM; i < k->angulorum; i++)
    {
        StereometriaVector p    = anguli[i];
                       f32 sub  = s->altitudo - p.y;
        StereometriaVector intus;
                       f32 distantia;
                       f32 extra;
                       b32 planum;

        intus = _medium_versus(s, p, &distantia);
        extra = distantia - s->foramen.radius;
        si (!(s->foramen.radius > 0.0f))
        {
            planum = VERUM;
        }
        alioquin si (extra < 0.0f)
        {
            /* in foramine: paries si satis infra oram */
            si (sub > LIMEN_PLANI)
            {
                _colligere(c, CORPORA_SOLI_PARIES, p, intus, extra
                    - s->recessus * sub, VESTIGIUM_PARIETIS + i);
            }
            perge;
        }
        alioquin si (p.y <= imum + LIMEN_PLANI)
        {
            planum = sub <= LIMEN_PLANI || sub <= extra;
        }
        alioquin
        {
            /* angulus superior infra terram: corpus iam in foramine
             * est, sursum id retineret */
            planum = !(sub > 0.0f)
                || extra > 4.0f * sub + 2.0f * LIMEN_PLANI;
        }
        si (planum)
        {
            _colligere(c, CORPORA_SOLI_PLANUM, p, sursum, sub,
                VESTIGIUM_PLANI + i);
        }
        alioquin
        {
            _colligere(c, CORPORA_SOLI_PARIES, p, intus, extra
                - s->recessus * sub, VESTIGIUM_PARIETIS + i);
        }
    }
}

/* directio qua ora costam pellit, inter sursum et @intus artata */
interior StereometriaVector
_normalis_orae (
    StereometriaVector e,
    StereometriaVector intus)
{
    StereometriaVector sursum = _vector(0.0f, 1.0f, 0.0f);
    StereometriaVector n = _crux(e, _vector(-intus.z, 0.0f, intus.x));
                   f32 altum = n.y;
                   f32 medium = _productum(n, intus);
                   f32 q = altum * altum + medium * medium;

    /* costa orae parallela: iacet */
    si (!(q > 1.0e-6f * _productum(e, e)))
    {
        redde sursum;
    }
    si (altum + medium < 0.0f)
    {
        altum   = -altum;
        medium  = -medium;
    }
    si (!(medium > 0.0f))
    {
        redde sursum;
    }
    si (!(altum > 0.0f))
    {
        redde intus;
    }
    q = 1.0f / (f32)sqrt((f64)q);
    redde _vector(intus.x * medium * q, altum * q,
        intus.z * medium * q);
}

/* solidum hac costa ab ora secundum n pelli potest? */
interior b32
_in_cono (
    StereometriaVector n,
    StereometriaVector prima,
    StereometriaVector altera)
{
    StereometriaVector m = _addere(prima, altera);
                   f32 q = _productum(m, m);

    si (!(q > 1.0e-6f))
    {
        redde VERUM;
    }
    m = _scalare(m, 1.0f / (f32)sqrt((f64)q));
    redde -_productum(n, m) >= _productum(prima, m) - TOLERANTIA_CONI;
}

/* p infra oram, inter circulum et parietem? */
interior b32
_sub_ora (
    constans CorporaSolum* s,
       StereometriaVector  p)
{
    f32 distantia;
    f32 sub = s->altitudo - p.y;

    (vacuum)_medium_versus(s, p, &distantia);
    distantia -= s->foramen.radius;
    /* angulus summae terrae proximus solo fertur, non ora: aliter
     * foramen transiens costas verticales secum traheret */
    redde sub > LIMEN_PLANI && distantia >= 0.0f
        && distantia <= s->recessus * sub + LIMEN_PLANI;
}

interior vacuum
_costae_tactus (
                   Collectio* c,
    constans CorporaConvexum* k,
 constans StereometriaVector* anguli,
       constans CorporaSitus* situs)
{
    constans CorporaSolum* s = c->solum;
                      i32  i;
                      i32  ramus;

    per (i = ZEPHYRUM; i < k->costarum; i++)
    {
        constans CorporaCosta* costa  = &k->costae[i];
           StereometriaVector  a      = anguli[costa->a];
           StereometriaVector  b      = anguli[costa->b];
           StereometriaVector  e      = _subtrahere(b, a);
           StereometriaVector  prima;
           StereometriaVector  altera;
                          f32  imus     = a.y < b.y ? a.y : b.y;
                          f32  t[II];
                          b32  transit;
                          b32  descendit;
                          f32  t_plani  = -1.0f;

        si (imus > s->altitudo + c->margo
            + (c->motus ? c->motus->tempus * (f32)sqrt((f64)_productum(
            c->motus->velocitas, c->motus->velocitas)) * 2.0f : 0.0f))
        {
            perge;
        }
        transit = _transitus(s, a, e, t);
        si (e.y * e.y > 1.0e-8f * _productum(e, e))
        {
            t_plani = (s->altitudo - a.y) / e.y;
        }
        prima   = _vertere(situs->versio,
            k->facies[costa->facies[ZEPHYRUM]].normalis);
        altera  = _vertere(situs->versio,
            k->facies[costa->facies[I]].normalis);
        descendit = e.y < 0.0f;
        si (transit)
        {
            /* angulus imus inter circulum et parietem recedentem:
             * costae eius oram adhuc attingunt */
            si (t[ZEPHYRUM] > 1.0f && _sub_ora(s, b))
            {
                t[ZEPHYRUM] = 1.0f;
            }
            si (t[I] < 0.0f && _sub_ora(s, a))
            {
                t[I] = 0.0f;
            }
        }
        /* ramus ZEPHYRUM: ab a ad b in foramen intrat; I: exit */
        per (ramus = ZEPHYRUM; ramus < II; ramus++)
        {
            StereometriaVector p;
            StereometriaVector intus;
            StereometriaVector n;
            StereometriaVector exterior;
                           f32 distantia;
                           f32 profunditas;
                           b32 circuli = transit && t[ramus] >= 0.0f
                               && t[ramus] <= 1.0f;
                           b32 plani   = t_plani >= 0.0f
                               && t_plani <= 1.0f
                               && descendit == (ramus == ZEPHYRUM)
                               && s->altitudo - imus > LIMEN_PLANI;

            si (circuli)
            {
                p      = _secundum(a, e, t[ramus]);
                intus  = _medium_versus(s, p, &distantia);
                n      = _normalis_orae(e, intus);
                si (n.y >= 0.5f || !plani)
                {
                    profunditas = (s->altitudo - p.y) * n.y;
                    /* caput exterius infra terram paulo ultra parietem
                     * est: angulus ille medium versus pellitur */
                    exterior  = ramus == ZEPHYRUM ? a : b;
                    (vacuum)_medium_versus(s, exterior, &distantia);
                    distantia -= s->foramen.radius;
                    si (   _in_cono(n, prima, altera)
                        && (profunditas <= LIMEN_PLANI
                        || exterior.y >= s->altitudo
                        || distantia >= profunditas))
                    {
                        _colligere(c, CORPORA_SOLI_ORA, p, n,
                            profunditas, VESTIGIUM_ORAE + i * II
                            + ramus);
                    }
                    perge;
                }
            }
            si (!plani)
            {
                perge;
            }
            p          = _secundum(a, e, t_plani);
            intus      = _medium_versus(s, p, &distantia);
            n          = _normalis_orae(e, intus);
            distantia  -= s->foramen.radius;
            /* costa tota extra foramen: angulus eius imus iudicat */
            si (   (!circuli && distantia > s->altitudo - imus)
                || !_in_cono(n, prima, altera))
            {
                perge;
            }
            _colligere(c, CORPORA_SOLI_ORA, p, n, distantia
                * _productum(n, intus), VESTIGIUM_ORAE + i * II
                + ramus);
        }
    }
}


/* ==================================================
 * ELIGERE
 * ================================================== */

interior f32
_quadratum_distantiae (
    StereometriaVector a,
    StereometriaVector b)
{
    StereometriaVector d = _subtrahere(a, b);

    redde _productum(d, d);
}

/* bis area trianguli in plano, cum signo */
interior f32
_area (
    StereometriaVector a,
    StereometriaVector b,
    StereometriaVector p)
{
    redde (b.x - a.x) * (p.z - a.z) - (b.z - a.z) * (p.x - a.x);
}

/* septem aut octo anguli circum: alterni, non ordine circuli. Solutor
 * puncta deinceps percurrit; si eodem semper sensu circumit, res altas
 * in perpetuum torquet (corpora_solum.worklog.md) */
hic_manens constans i32 ALTERNI[CORPORA_SOLI_PLANA_MAXIMA] = {
    ZEPHYRUM, IV, II, VI, I, V, III, VII
};

/* Ex paribus profundissimo quattuor quae aream maximam tenent, deinde
 * ceterorum profundissima. Area sola inter omnes eligi non licet: in
 * imo rotundo anguli exteriores altiores sunt, et profundi sine tactu
 * mergerentur */
i32
corpora_soli_plana_eligere (
    constans CorporaSoliPunctum* plana,
                            i32  planorum,
                            i32* electa)
{
    i32 numerus = ZEPHYRUM;
    i32 i;

    si (planorum <= CORPORA_SOLI_PLANA_MAXIMA)
    {
        i32 locorum = planorum > VI ? CORPORA_SOLI_PLANA_MAXIMA
            : planorum;

        per (i = ZEPHYRUM; i < locorum; i++)
        {
            i32 k = planorum > VI ? ALTERNI[i] : i;

            si (k < planorum)
            {
                electa[numerus++] = k;
            }
        }
    }
    alioquin
    {
        f32 optima = -1.0f;
        f32 minima = 0.0f;
        f32 limen;

        electa[ZEPHYRUM] = ZEPHYRUM;
        per (i = I; i < planorum; i++)
        {
            si (plana[i].profunditas
                > plana[electa[ZEPHYRUM]].profunditas)
            {
                electa[ZEPHYRUM] = i;
            }
        }
        limen = plana[electa[ZEPHYRUM]].profunditas
            - PAR_PROFUNDITAS;
        electa[I] = electa[ZEPHYRUM];
        per (i = ZEPHYRUM; i < planorum; i++)
        {
            f32 d = _quadratum_distantiae(plana[i].locus,
                plana[electa[ZEPHYRUM]].locus);

            si (d > optima && plana[i].profunditas >= limen)
            {
                optima     = d;
                electa[I]  = i;
            }
        }
        optima       = 0.0f;
        electa[II]   = electa[ZEPHYRUM];
        electa[III]  = electa[ZEPHYRUM];
        per (i = ZEPHYRUM; i < planorum; i++)
        {
            f32 a = _area(plana[electa[ZEPHYRUM]].locus,
                plana[electa[I]].locus, plana[i].locus);

            si (plana[i].profunditas < limen)
            {
                perge;
            }
            si (a > optima)
            {
                optima      = a;
                electa[II]  = i;
            }
            si (a < minima)
            {
                minima       = a;
                electa[III]  = i;
            }
        }
        numerus = electa[I] != electa[ZEPHYRUM] ? II : I;
        si (electa[II] != electa[ZEPHYRUM])
        {
            electa[numerus++] = electa[II];
        }
        si (electa[III] != electa[ZEPHYRUM])
        {
            electa[numerus++] = electa[III];
        }
        dum (numerus < CORPORA_SOLI_PLANA_MAXIMA)
        {
            i32 proxima = planorum;
            i32 k;

            per (i = ZEPHYRUM; i < planorum; i++)
            {
                b32 electum = plana[i].profunditas >= limen;

                per (k = ZEPHYRUM; k < numerus && !electum; k++)
                {
                    electum = electa[k] == i;
                }
                si (   !electum && (proxima == planorum
                    || plana[i].profunditas
                    > plana[proxima].profunditas))
                {
                    proxima = i;
                }
            }
            si (proxima == planorum)
            {
                frange;
            }
            electa[numerus++] = proxima;
        }
    }
    redde numerus;
}

interior vacuum
_plana_eligere (
    constans Collectio* c,
     CorporaSoliTactus* tactus)
{
    i32 electa[CORPORA_SOLI_PLANA_MAXIMA];
    i32 numerus = corpora_soli_plana_eligere(c->plana, c->planorum,
        electa);
    i32 i;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        tactus->puncta[tactus->punctorum++] = c->plana[electa[i]];
    }
    tactus->planorum = numerus;
}

/* profundissimum, deinde quae ab electis longissime absunt; profunda
 * praeferuntur */
interior vacuum
_latera_eligere (
            Collectio* c,
    CorporaSoliTactus* tactus)
{
    f32 merita[CANDIDATA_MAXIMA + CORPORA_ANGULI_MAXIMI];
    i32 numerus;
    i32 i;

    per (i = ZEPHYRUM; i < c->laterum; i++)
    {
        merita[i] = 1.0e6f;
    }
    per (numerus = ZEPHYRUM; numerus < CORPORA_SOLI_LATERA_MAXIMA
        && numerus < c->laterum; numerus++)
    {
        i32 optimum = c->laterum;
        f32 maximum = -1.0f;

        per (i = ZEPHYRUM; i < c->laterum; i++)
        {
            f32 m = c->latera[i].profunditas;

            si (merita[i] < 0.0f)
            {
                perge;
            }
            m = merita[i] * (m > 0.0f ? 1.0f + 100.0f * m : 1.0f);
            si (m > maximum)
            {
                maximum = m;
                optimum = i;
            }
        }
        si (optimum == c->laterum)
        {
            frange;
        }
        tactus->puncta[tactus->punctorum++]  = c->latera[optimum];
        merita[optimum]                      = -1.0f;
        per (i = ZEPHYRUM; i < c->laterum; i++)
        {
            f32 d = _quadratum_distantiae(c->latera[i].locus,
                c->latera[optimum].locus);

            si (merita[i] >= 0.0f && d < merita[i])
            {
                merita[i] = d;
            }
        }
    }
}


/* ==================================================
 * INTERFACIES
 * ================================================== */

b32
corpora_solum_attingit (
    constans CorporaSolum* s,
    constans CorporaCapsa* capsa,
                      f32  margo)
{
    f32 radius;
    f32 x;
    f32 z;

    si (   !s || !capsa || !(s->foramen.radius > 0.0f)
        || capsa->imum.y > s->altitudo + margo)
    {
        redde FALSUM;
    }
    radius  = s->foramen.radius + margo;
    x       = s->foramen.x < capsa->imum.x
        ? capsa->imum.x - s->foramen.x
        : s->foramen.x > capsa->summum.x
        ? s->foramen.x - capsa->summum.x : 0.0f;
    z       = s->foramen.z < capsa->imum.z
        ? capsa->imum.z - s->foramen.z
        : s->foramen.z > capsa->summum.z
        ? s->foramen.z - capsa->summum.z : 0.0f;
    redde x * x + z * z <= radius * radius;
}

b32
corpora_solum_quaerere (
        constans CorporaSolum* solum,
        constans CorporaForma* forma,
        constans CorporaSitus* situs,
    constans CorporaSoliMotus* motus,
                          f32  margo,
            CorporaSoliTactus* tactus)
{
             Collectio c;
    StereometriaVector a;
    StereometriaVector b;

    si (!tactus)
    {
        redde FALSUM;
    }
    memset(tactus, ZEPHYRUM, magnitudo(*tactus));
    si (   !solum || !situs || !corpora_forma_valida(forma)
        || !(margo >= 0.0f))
    {
        redde FALSUM;
    }
    c.solum     = solum;
    c.motus     = motus;
    c.margo     = margo;
    c.planorum  = ZEPHYRUM;
    c.laterum   = ZEPHYRUM;
    si (forma->genus == CORPORA_CONVEXUM)
    {
        StereometriaVector anguli[CORPORA_ANGULI_MAXIMI];
              CorporaCapsa capsa;
                       i32 i;

        per (i = ZEPHYRUM; i < forma->convexum->angulorum; i++)
        {
            anguli[i] = _addere(situs->positio, _vertere(situs->versio,
                forma->convexum->anguli[i]));
            si (i == ZEPHYRUM)
            {
                capsa.imum    = anguli[i];
                capsa.summum  = anguli[i];
            }
            capsa.imum.x = anguli[i].x < capsa.imum.x ? anguli[i].x
                : capsa.imum.x;
            capsa.imum.y = anguli[i].y < capsa.imum.y ? anguli[i].y
                : capsa.imum.y;
            capsa.imum.z = anguli[i].z < capsa.imum.z ? anguli[i].z
                : capsa.imum.z;
            capsa.summum.x = anguli[i].x > capsa.summum.x
                ? anguli[i].x : capsa.summum.x;
            capsa.summum.y = anguli[i].y > capsa.summum.y
                ? anguli[i].y : capsa.summum.y;
            capsa.summum.z = anguli[i].z > capsa.summum.z
                ? anguli[i].z : capsa.summum.z;
        }
        _anguli_tactus(&c, forma->convexum, anguli);
        /* altitudinem costae ipsae iudicant */
        capsa.imum.y = solum->altitudo;
        si (corpora_solum_attingit(solum, &capsa, margo))
        {
            _costae_tactus(&c, forma->convexum, anguli, situs);
        }
    }
    alioquin
    {
        a = corpora_situs_punctum(situs, forma->a);
        _sphaera_plana(&c, a, forma->radius, ZEPHYRUM);
        si (solum->foramen.radius > 0.0f)
        {
            _sphaera_super(&c, a, forma->radius, ZEPHYRUM);
        }
        si (forma->genus == CORPORA_CAPSULA)
        {
            b = corpora_situs_punctum(situs, forma->b);
            _sphaera_plana(&c, b, forma->radius, I);
            si (solum->foramen.radius > 0.0f)
            {
                _sphaera_super(&c, b, forma->radius, VIII);
                _latus_capsulae(&c, a, b, forma->radius);
            }
        }
    }
    _plana_eligere(&c, tactus);
    _latera_eligere(&c, tactus);
    redde tactus->punctorum > ZEPHYRUM;
}
