/* probatio_muri_clausura.c - murus clausus (MuriStatuaClausura): radii
 * a foris missi idem tangunt quod in muro toto, aut tabulam ubi totus
 * interiora ostendit; numquam vacuum, numquam altius */

#include "latina.h"
#include "credo.h"
#include "muri.h"
#include "muri_arcus.h"
#include "muri_materia.h"
#include "muri_statua.h"
#include "piscina.h"
#include "statua.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define RADII        2500
#define LONGISSIME   1e9
/* color tabulae signum eius est */
#define TABULA_RUBRA 255.0f

/* domus temptatae */
enumeratio {
    ARCUS_PLANI = ZEPHYRUM,
    ARCUS_ANGULARES,
    LIMINA_ANGULARIA,
    CLIVUS_LENIS,
    CLIVUS_ARDUUS,
    GAMMA,              /* domus cum angulo intro verso */
    TURRIS,
    DOMUS_GENERA
};

nomen structura {
    f64 x;
    f64 z;
} Clivus;

interior f64
_clivus (
    vacuum* datum,
       f64  x,
       f64  z)
{
    constans Clivus* c = (constans Clivus*)datum;

    redde c->x * x + c->z * z;
}

interior vacuum
_arcum_addere (
    MuriConsilium* c,
              s32  cursus,
              f64  s,
              f64  latitudo,
              s32  imum,
              s32  ortus)
{
    MuriArcus* a = &c->arcus[c->arcus_numerus++];

    a->cursus      = cursus;
    a->s           = s;
    a->latitudo    = latitudo;
    a->imum        = imum;
    a->ortus       = ortus;
    a->crassitudo  = 0.5;
}

interior vacuum
_fenestram_addere (
    MuriConsilium* c,
              s32  cursus,
              f64  s,
              s32  imum,
              s32  summum)
{
    MuriFenestra* f = &c->fenestrae[c->fenestrae_numerus++];

    f->cursus    = cursus;
    f->s         = s;
    f->latitudo  = 0.5;
    f->imum      = imum;
    f->summum    = summum;
}

interior Murus*
_domus (
    Piscina* piscina,
        s32  genus,
     Clivus* clivus)
{
    hic_manens constans f64 X_GAMMA[VI] = { 0.0, 11.0, 11.0, 5.0, 5.0,
        0.0 };
    hic_manens constans f64 Z_GAMMA[VI] = { 0.0, 0.0, 5.0, 5.0, 10.0,
        10.0 };
    MuriConsilium  c;
    MuriPraecepta  p = muri_praecepta_ordinaria();
            Murus* m;
              s32  i;

    memset(&c, ZEPHYRUM, magnitudo(c));
    clivus->x           = clivus->z = 0.0;
    c.clausus           = VERUM;
    p.lapis.cellula     = 1.0;
    p.ordo_altitudo     = 0.5;
    p.ordines           = XVIII;
    p.crassitudo        = 1.0;
    p.pinnae            = ZEPHYRUM;
    p.fasciae           = FALSUM;
    p.lateres           = FALSUM;
    p.semen             = VII;
    c.vertices_numerus  = IV;
    c.vertices[I].x     = 10.0;
    c.vertices[I].z     = -0.6;
    c.vertices[II].x    = 10.8;
    c.vertices[II].z    = 7.1;
    c.vertices[III].x   = -0.5;
    c.vertices[III].z   = 6.7;
    si (genus != ARCUS_PLANI && genus != TURRIS)
    {
        p.angulares.longior    = 1.5;
        p.angulares.brevior    = 0.75;
        p.angulares.aperturae  = VERUM;
    }
    si (genus == TURRIS)
    {
        c.rotundum          = VERUM;
        c.vertices_numerus  = ZEPHYRUM;
        c.turris.radius     = 5.0;
        p.turris            = 5.0;
    }
    alioquin si (genus == GAMMA)
    {
        c.vertices_numerus = VI;
        per (i = ZEPHYRUM; i < VI; i++)
        {
            c.vertices[i].x = X_GAMMA[i];
            c.vertices[i].z = Z_GAMMA[i];
        }
        _arcum_addere(&c, ZEPHYRUM, 5.0, 1.2, -I, IV);
    }
    alioquin si (genus == LIMINA_ANGULARIA)
    {
        _fenestram_addere(&c, ZEPHYRUM, 5.0, -I, V);
        _fenestram_addere(&c, ZEPHYRUM, 2.5, X, XII);
        _fenestram_addere(&c, I, 3.5, VIII, X);
    }
    alioquin
    {
        _arcum_addere(&c, ZEPHYRUM, 5.0, 1.2, -I, IV);
        _arcum_addere(&c, II, 4.0, 0.6, IX, XII);
        _arcum_addere(&c, I, 3.5, 0.6, IX, XII);
    }
    si (genus == CLIVUS_LENIS || genus == CLIVUS_ARDUUS)
    {
        clivus->x       = genus == CLIVUS_LENIS ? 0.3 : 0.4;
        clivus->z       = genus == CLIVUS_LENIS ? 0.4 : 1.6;
        p.ordines       = genus == CLIVUS_LENIS ? XXX : L;
        p.pes.sequitur  = VERUM;
        p.pes.libratus  = VERUM;
        p.pes.y         = _clivus(clivus, 5.0, -0.3);
    }
    m = muri_struere(piscina, &c, &p, _clivus, clivus);
    redde m && muri_incipere(m) ? m : NIHIL;
}

interior Statua*
_pingere (
              Piscina* piscina,
       constans Murus* m,
               vacuum* clivus,
                  s32  strata,
      MuriStatuaSumma* summa)
{
        StatuaStructor* s = statua_structor_creare(piscina);
    MuriStatuaMateriae  materiae;
           MuriColores  colores;

    si (   !s || !muri_statua_colores(MURI_LAPIS_ARENARIUS, &colores)
        || !muri_statua_materias_parare(s, &colores, FALSUM, NIHIL,
               &materiae)
        || !muri_statua_cuneos_parare(s, &colores, NIHIL, 0.04,
               &materiae))
    {
        redde NIHIL;
    }
    si (strata > ZEPHYRUM)
    {
        materiae.clausura.strata  = strata;
        materiae.clausura.tecta   = VERUM;
        materiae.clausura.iuncta  = VERUM;
        materiae.clausura.tabula   = statua_structor_materia(s,
            TABULA_RUBRA, 0.0f, TABULA_RUBRA, VERUM);
    }
    si (!muri_statua_murum_addere(piscina, s, &materiae, m, ZEPHYRUM,
        0.0, _clivus, clivus, summa))
    {
        redde NIHIL;
    }
    redde statua_structor_finire(s);
}

/* ictus proximus radii in facies versas; materia: eius */
interior f64
_radium_mittere (
    constans Statua* s,
       constans f64* o,
       constans f64* d,
                f64  finis,
                s32* materia)
{
    f64 optimus = finis;
    i32 q;
    i32 i;

    *materia = -I;
    per (q = ZEPHYRUM; q < s->partium; q++)
    {
        constans StatuaPars* pars = &s->partes[q];

        per (i = ZEPHYRUM; i < pars->indicum; i += III)
        {
            f64 a[III];
            f64 u[III];
            f64 v[III];
            f64 n[III];
            f64 r[III];
            f64 w[III];
            f64 det;
            f64 t;
            f64 b;
            f64 c;
            s32 j;

            per (j = ZEPHYRUM; j < III; j++)
            {
                constans i32* k = &s->indices[pars->index_primus + i];

                a[j] = (f64)s->positiones[k[ZEPHYRUM] * III + (i32)j];
                u[j] = (f64)s->positiones[k[I] * III + (i32)j] - a[j];
                v[j] = (f64)s->positiones[k[II] * III + (i32)j] - a[j];
                r[j] = o[j] - a[j];
            }
            n[0]  = u[1] * v[2] - u[2] * v[1];
            n[1]  = u[2] * v[0] - u[0] * v[2];
            n[2]  = u[0] * v[1] - u[1] * v[0];
            det   = -(d[0] * n[0] + d[1] * n[1] + d[2] * n[2]);
            si (det <= 1e-12)
            {
                perge;
            }
            t = (r[0] * n[0] + r[1] * n[1] + r[2] * n[2]) / det;
            si (t <= 0.0 || t >= optimus)
            {
                perge;
            }
            w[0]  = r[1] * d[2] - r[2] * d[1];
            w[1]  = r[2] * d[0] - r[0] * d[2];
            w[2]  = r[0] * d[1] - r[1] * d[0];
            b     = (v[0] * w[0] + v[1] * w[1] + v[2] * w[2]) / det;
            c     = -(u[0] * w[0] + u[1] * w[1] + u[2] * w[2]) / det;
            si (b >= -1e-7 && c >= -1e-7 && b + c <= 1.0 + 1e-7)
            {
                optimus   = t;
                *materia  = pars->materia;
            }
        }
    }
    redde optimus;
}

/* estne punctum intra ambitum muri? */
interior b32
_intra_ambitum (
    constans Murus* m,
               f64  x,
               f64  z)
{
    b32 intra  = FALSUM;
    s32 n      = CXX;
    s32 i;

    per (i = ZEPHYRUM; i < n * m->via->numerus; i++)
    {
        constans MuriSegmentum* g = &m->via->segmenta[i / n];
                           f64  l = (g->s1 - g->s0) / (f64)n;
                           f64  a_x;
                           f64  a_z;
                           f64  b_x;
                           f64  b_z;
                           f64  n_x;
                           f64  n_z;

        muri_in_via(g, (f64)(i % n) * l, &a_x, &a_z, &n_x, &n_z);
        muri_in_via(g, (f64)(i % n + I) * l, &b_x, &b_z, &n_x, &n_z);
        si (   (a_z > z) != (b_z > z)
            && x < a_x + (b_x - a_x) * (z - a_z) / (b_z - a_z))
        {
            intra = !intra;
        }
    }
    redde intra;
}

nomen structura {
    s32 eadem;
    s32 tabulae;        /* tabula pro interioribus */
    s32 altius;         /* VITIUM: quod totus tegit patet */
    s32 aliena;         /* VITIUM: propius, nec tabula */
} Iudicium;

interior b32
_est_tabula (
    constans Statua* s,
                s32  materia)
{
    redde materia >= ZEPHYRUM
        && s->materiae[materia].color[I]
            < s->materiae[materia].color[ZEPHYRUM] * 0.01f;
}

interior f64
_fors (
    i32 n,
    f64 q)
{
    redde fmod(0.137 + (f64)n * q, 1.0);
}

interior vacuum
_iudicare (
     constans Murus* m,
    constans Statua* totus,
    constans Statua* clausus,
             vacuum* clivus,
           Iudicium* iudicium)
{
    f64 cacumen = (f64)(m->basis + m->ordines) * m->ordo_altitudo;
    i32 i;

    memset(iudicium, ZEPHYRUM, magnitudo(*iudicium));
    per (i = ZEPHYRUM; i < RADII; i++)
    {
        constans MuriSegmentum* g;
                           f64  s = _fors(i, 0.6180339887498949)
                               * m->via->summa;
                           f64 o[III];
                           f64 d[III];
                           f64 x;
                           f64 z;
                           f64 n_x;
                           f64 n_z;
                           f64 latus;
                           f64 procul;
                           f64 humus;
                           f64 finis;
                           f64 a;
                           f64 b;
                           s32 j;
                           s32 materia_a;
                           s32 materia_b;

        g = &m->via->segmenta[m->via->numerus - I];
        per (j = ZEPHYRUM; j < m->via->numerus; j++)
        {
            si (s < m->via->segmenta[j].s1)
            {
                g = &m->via->segmenta[j];
                frange;
            }
        }
        muri_in_via(g, s - g->s0, &x, &z, &n_x, &n_z);
        /* oculus foris: comminus et oblique, aut longius */
        procul   = 0.2 + 7.0 * _fors(i, 0.7548776662466927)
            * _fors(i, 0.7548776662466927);
        latus  = (_fors(i, 0.5698402909980532) - 0.5) * 8.0;
        o[0]   = x - n_x * procul - n_z * latus;
        o[2]   = z - n_z * procul + n_x * latus;
        humus  = _clivus(clivus, o[0], o[2]);
        si (humus > cacumen - 0.5 || _intra_ambitum(m, o[0], o[2]))
        {
            perge;
        }
        o[1] = humus + 0.1 + (cacumen - 0.3 - humus)
            * _fors(i, 0.8191725133961645);
        humus  = _clivus(clivus, x, z);
        d[0]   = x - o[0];
        d[1]  = humus + (cacumen - humus - 0.05)
            * _fors(i, 0.6710436067037893) - o[1];
        d[2]  = z - o[2];
        /* humus radium finit */
        finis = d[1] - _clivus(clivus, d[0], d[2]);
        finis = finis < -1e-9 ? (o[1] - _clivus(clivus, o[0], o[2]))
            / -finis : LONGISSIME;
        a = _radium_mittere(totus, o, d, finis, &materia_a);
        b = _radium_mittere(clausus, o, d, finis, &materia_b);
        si (fabs(a - b) < 1e-3 || fabs(b - 1.0) < 1e-5)
        {
            /* idem; aut facies vera muri: totus in angulo non recto
             * latus latens VI millesimas trans eam eminet */
            iudicium->eadem++;
        }
        alioquin si (b > a)
        {
            iudicium->altius++;
            si (iudicium->altius < IV)
            {
                imprimere("    altius: s %.3f y %.3f a %.4f b %.4f\n",
                    s, o[1] + d[1] * a, a, b);
            }
        }
        alioquin si (_est_tabula(clausus, materia_b))
        {
            iudicium->tabulae++;
        }
        alioquin
        {
            iudicium->aliena++;
        }
    }
}

interior vacuum
_sectio_radii (
    CredoContextus* contextus)
{
    s32 genus;
    s32 strata;

    CREDO_GRADUS("a foris idem videtur, aut tabula; numquam foramen");
    per (genus = ZEPHYRUM; genus < DOMUS_GENERA; genus++)
    {
             Clivus  clivus;
              Murus* m = _domus(contextus->piscina, genus, &clivus);
             Statua* totus;
    MuriStatuaSumma  summa;

        CREDO_NECESSE (m != NIHIL);
        totus = _pingere(contextus->piscina, m, &clivus, ZEPHYRUM,
            &summa);
        CREDO_NECESSE (totus != NIHIL);
        CREDO_AEQUALIS_I32 (summa.tabulae, ZEPHYRUM);
        per (strata = I; strata <= III; strata++)
        {
            Iudicium  v;
              Statua* clausus = _pingere(contextus->piscina, m,
                  &clivus, strata, &summa);

            CREDO_NECESSE (clausus != NIHIL);
            _iudicare(m, totus, clausus, &clivus, &v);
            imprimere("  domus %d strata %d: %u -> %u triangula; eadem "
                "%d, tabulae %d, altius %d, aliena %d\n", genus, strata,
                totus->indicum / III, clausus->indicum / III, v.eadem,
                v.tabulae, v.altius, v.aliena);
            CREDO_AEQUALIS_S32 (v.altius, ZEPHYRUM);
            CREDO_AEQUALIS_S32 (v.aliena, ZEPHYRUM);
            CREDO_VERUM (summa.tabulae > ZEPHYRUM);
            CREDO_VERUM (clausus->indicum * II < totus->indicum * (
                strata == III ? II : I) + totus->indicum / V);
        }
    }
}

/* lapis unus deest: murus totus redit, eadem triangula ut sine
 * clausura */
interior vacuum
_sectio_ruina (
    CredoContextus* contextus)
{
             Clivus  clivus;
              Murus* m = _domus(contextus->piscina, ARCUS_ANGULARES,
                  &clivus);
             Statua* totus;
             Statua* clausus;
    MuriStatuaSumma  a;
    MuriStatuaSumma  b;
                b32  idem = VERUM;
                i32  i;

    CREDO_GRADUS("lapis ablatus: murus totus pingitur");
    CREDO_NECESSE (m != NIHIL);
    m->status[muri_cuneus(m, m->arcus[ZEPHYRUM].primus
        + m->arcus[ZEPHYRUM].cunei / II, ZEPHYRUM)] = MURI_ABLATA;
    CREDO_VERUM (muri_sustinere(m) > ZEPHYRUM);
    totus    = _pingere(contextus->piscina, m, &clivus, ZEPHYRUM, &a);
    clausus  = _pingere(contextus->piscina, m, &clivus, II, &b);
    CREDO_NECESSE (totus != NIHIL && clausus != NIHIL);
    CREDO_AEQUALIS_I32 (b.tabulae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (a.facies, b.facies);
    CREDO_NECESSE (totus->indicum == clausus->indicum
        && totus->verticum == clausus->verticum);
    per (i = ZEPHYRUM; i < totus->verticum * III; i++)
    {
        idem = idem && fabs((f64)totus->positiones[i]
            - (f64)clausus->positiones[i]) < 1e-9;
    }
    CREDO_VERUM (idem);

    CREDO_GRADUS("aetas acta, murus apertus, strata prava");
    m = _domus(contextus->piscina, ARCUS_PLANI, &clivus);
    CREDO_NECESSE (m != NIHIL && muri_aetatem_agere(m));
    CREDO_NECESSE (_pingere(contextus->piscina, m, &clivus, II, &b)
        != NIHIL);
    CREDO_AEQUALIS_I32 (b.tabulae, ZEPHYRUM);
    m = _domus(contextus->piscina, ARCUS_PLANI, &clivus);
    CREDO_NECESSE (m != NIHIL);
    CREDO_VERUM (_pingere(contextus->piscina, m, &clivus, IV, &b)
        == NIHIL);
    m->clausus = FALSUM;
    CREDO_NECESSE (_pingere(contextus->piscina, m, &clivus, II, &b)
        != NIHIL);
    CREDO_AEQUALIS_I32 (b.tabulae, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "radii", _sectio_radii, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ruina", _sectio_ruina, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("muri_clausura", SECTIONES);
}
