/* sonus_phrasis_liber.c - vide sonus_phrasis_liber.h */

#include "sonus_phrasis_liber.h"
#include "sors.h"
#include "stml.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

#define NUMERI_MAXIMI     XVI
#define ALTITUDO_NIDI     IV
#define VICES_MAXIMAE     LXIV
#define INITIUM_PRIMUM    0.01f     /* secundae ante vocem */
#define SINE_NUMERO       (-1)

/* numerus, aut numerus nominatus per rationem */
nomen structura {
    s32 index;              /* SINE_NUMERO: ratio ipse valor est */
    f32 ratio;
} Terminus;

nomen structura {
    Terminus ab;
    Terminus ad;
         b32 sors;
         b32 adest;
} Valor;

nomen enumeratio {
    IUSSUM_NUMERUS = ZEPHYRUM,
    IUSSUM_SYLLABA,
    IUSSUM_ICTUS,
    IUSSUM_SILENTIUM,
    IUSSUM_ITERATIO
} IussumGenus;

/* ordo trahendi sortes in syllaba hic est, post moram et altitudinem */
nomen enumeratio {
    CAMPUS_VIS = ZEPHYRUM,
    CAMPUS_TREMOR,
    CAMPUS_TREMORIS,
    CAMPUS_RAUCITAS,
    CAMPUS_RAUCITAS_MUTATIO,
    CAMPUS_SPIRITUS,
    CAMPUS_SPIRITUS_MUTATIO,
    CAMPUS_SPIRITUS_FREQUENTIA,
    CAMPUS_SPIRITUS_ACUMEN,
    CAMPUS_ALTITUDO_RATIO,
    CAMPORUM
} Campus;

nomen structura {
    b32 adest;
    i32 residuum;
    i32 modulus;
} Condicio;

nomen structura Iussum {
          IussumGenus  genus;
             Condicio  ordo;
             Condicio  nisi;
             Condicio  vice;
                  i32  numerus;     /* index numeri, aut vices */
                Valor  mora;        /* aut est, aut passus */
                  b32  ab_initio;
                  b32  simul;
                Valor  puncta[SONUS_PHRASIS_PUNCTA];
                  i32  punctorum;
                Valor  campi[CAMPORUM];
         SonusSyllaba  forma;       /* quae sorte non trahuntur */
                  b32  harmonicae_adsunt;
                  b32  impetus_adest;
                  b32  cadens_adest;
                  b32  raucitatis_adest;
                  f32  mora_ratio;
                  f32  vis_ratio;
                  f32  altitudo_ratio;
    structura Iussum*  liberi;
                  i32  liberorum;
} Iussum;

nomen structura {
    character* titulus;
          i64  semen;
          f32  amplitudo;
       Iussum* iussa;
          i32  iussorum;
} Vox;

structura SonusPhrasisLiber {
    Vox* voces;
    i32  numerus;
};

nomen structura {
               Piscina* piscina;
    SonusPhrasisVitium* vitium;
                chorda  numeri[NUMERI_MAXIMI];
                   i32  numerorum;
                   i32  nidus;
} Lector;


/* ==================================================
 * LECTIO VALORUM
 * ================================================== */

interior b32
_recusare (
                Lector* l,
    constans StmlNodus* nodus,
    constans character* causa,
                chorda  quid)
{
    si (l->vitium)
    {
        i32 n = quid.mensura > XL ? XL : quid.mensura;

        l->vitium->linea = nodus ? nodus->linea : ZEPHYRUM;
        sprintf(l->vitium->causa, "%.70s: %.*s", causa, (integer)n,
            n ? (constans character*)quid.datum : "");
    }
    redde FALSUM;
}

interior chorda
_pars (
    chorda c,
       i32 ab,
       i32 ad)
{
    chorda p;

    p.datum    = c.datum + ab;
    p.mensura  = ad - ab;
    redde p;
}

/* index octeti primi, aut mensura si abest */
interior i32
_quaerere (
       chorda c,
    character quid)
{
    i32 k;

    per (k = ZEPHYRUM; k < c.mensura; k++)
    {
        si ((character)c.datum[k] == quid)
        {
            frange;
        }
    }
    redde k;
}

interior b32
_fractum (
    chorda  c,
       f32* fructus)
{
    f64 v;

    si (!chorda_ut_f64(c, &v) || !(v > -1.0e9 && v < 1.0e9))
    {
        redde FALSUM;
    }
    *fructus = (f32)v;
    redde VERUM;
}

interior b32
_numerum_invenire (
    constans Lector* l,
             chorda  titulus,
                i32* index)
{
    i32 k;

    per (k = ZEPHYRUM; k < l->numerorum; k++)
    {
        si (chorda_aequalis(l->numeri[k], titulus))
        {
            *index = k;
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_terminum_legere (
    constans Lector* l,
             chorda  c,
           Terminus* t)
{
    i32 stella;
    i32 index;

    t->index  = SINE_NUMERO;
    t->ratio  = 1.0f;
    si (_fractum(c, &t->ratio))
    {
        redde VERUM;
    }
    stella = _quaerere(c, '*');
    si (!_numerum_invenire(l, _pars(c, ZEPHYRUM, stella), &index))
    {
        redde FALSUM;
    }
    t->index = (s32)index;
    redde stella == c.mensura
        || _fractum(_pars(c, stella + I, c.mensura), &t->ratio);
}

interior b32
_valorem_ex_chorda (
    constans Lector* l,
             chorda  c,
              Valor* v)
{
    i32 k;

    v->adest  = VERUM;
    v->sors   = FALSUM;
    per (k = ZEPHYRUM; k + I < c.mensura; k++)
    {
        si (   (character)c.datum[k]     == '.'
            && (character)c.datum[k + I] == '.')
        {
            v->sors = VERUM;
            redde _terminum_legere(l, _pars(c, ZEPHYRUM, k), &v->ab)
                && _terminum_legere(l, _pars(c, k + II, c.mensura),
                    &v->ad);
        }
    }
    redde _terminum_legere(l, c, &v->ab);
}

/* absens: VERUM, v->adest FALSUM */
interior b32
_valorem_legere (
                Lector* l,
    constans StmlNodus* nodus,
    constans character* titulus,
                 Valor* v)
{
    chorda* c = stml_attributum_capere(nodus, titulus);

    v->adest = FALSUM;
    si (!c)
    {
        redde VERUM;
    }
    redde _valorem_ex_chorda(l, *c, v)
        || _recusare(l, nodus, "value not understood", *c);
}

interior b32
_fractum_legere (
                Lector* l,
    constans StmlNodus* nodus,
    constans character* titulus,
                   f64* fructus,
                   b32* adest)
{
    chorda* c = stml_attributum_capere(nodus, titulus);

    *adest = c != NIHIL;
    redde !c || chorda_ut_f64(*c, fructus)
        || _recusare(l, nodus, "number expected", *c);
}

interior b32
_ratio_legere (
                Lector* l,
    constans StmlNodus* nodus,
    constans character* titulus,
                   f32* fructus)
{
    f64 v = 1.0;
    b32 adest;

    si (!_fractum_legere(l, nodus, titulus, &v, &adest))
    {
        redde FALSUM;
    }
    *fructus = (f32)v;
    redde VERUM;
}

/* pars proxima inter spatia; FALSUM si nulla */
interior b32
_verbum_proximum (
    chorda  c,
       i32* locus,
    chorda* verbum)
{
    i32 ab;

    dum (   *locus < c.mensura
         && (character)c.datum[*locus] <= ' ')
    {
        (*locus)++;
    }
    ab = *locus;
    dum (   *locus < c.mensura
         && (character)c.datum[*locus] > ' ')
    {
        (*locus)++;
    }
    *verbum = _pars(c, ab, *locus);
    redde verbum->mensura > ZEPHYRUM;
}

interior b32
_condicionem_legere (
                Lector* l,
    constans StmlNodus* nodus,
    constans character* titulus,
              Condicio* condicio)
{
    chorda* c = stml_attributum_capere(nodus, titulus);
       i32  medium;

    condicio->adest = c != NIHIL;
    si (!c)
    {
        redde VERUM;
    }
    medium = _quaerere(*c, '/');
    si (   medium >= c->mensura
        || !chorda_ut_i32(_pars(*c, ZEPHYRUM, medium),
            &condicio->residuum)
        || !chorda_ut_i32(_pars(*c, medium + I, c->mensura),
            &condicio->modulus)
        || condicio->residuum >= condicio->modulus)
    {
        redde _recusare(l, nodus, "expected something like 0/2", *c);
    }
    redde VERUM;
}


/* ==================================================
 * LECTIO ELEMENTORUM
 * ================================================== */

interior constans character* constans CAMPORUM_TITULI[CAMPORUM] = {
    "vis", "tremor", "tremoris", "raucitas", "raucitas_mutatio",
    "spiritus", "spiritus_mutatio", "spiritus_frequentia",
    "spiritus_acumen", "altitudo_ratio"
};

interior constans character* constans CONDICIONES[] = {
    "ordo", "nisi", "vice", NIHIL
};
interior constans character* constans ATTRIBUTA_VOCIS[] = {
    "titulus", "semen", "amplitudo", NIHIL
};
interior constans character* constans ATTRIBUTA_NUMERI[] = {
    "titulus", "est", NIHIL
};
interior constans character* constans ATTRIBUTA_SYLLABAE[] = {
    "mora", "altitudo", "vis", "tremor", "tremoris", "raucitas",
    "raucitas_mutatio", "raucitatis", "spiritus", "spiritus_mutatio",
    "spiritus_frequentia", "spiritus_acumen", "impetus", "cadens",
    "harmonicae", "simul", NIHIL
};
interior constans character* constans ATTRIBUTA_ICTUS[] = {
    "modi", "vis", "altitudo_ratio", "spiritus", "spiritus_frequentia",
    "spiritus_acumen", "impetus", "simul", NIHIL
};
interior constans character* constans ATTRIBUTA_SILENTII[] = {
    "mora", "passus", NIHIL
};
interior constans character* constans ATTRIBUTA_ITERATIONIS[] = {
    "numerus", "mora_ratio", "vis_ratio", "altitudo_ratio", NIHIL
};

interior b32
_in_tabula (
                           chorda  c,
    constans character* constans*  tabula)
{
    i32 k;

    per (k = ZEPHYRUM; tabula[k]; k++)
    {
        si (chorda_aequalis_literis(c, tabula[k]))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_attributa_probare (
                           Lector* l,
               constans StmlNodus* nodus,
    constans character* constans*  licita,
                              b32  condiciones)
{
    i32 n  = nodus->attributa ? xar_numerus(nodus->attributa)
        : ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        constans StmlAttributum* a = (constans StmlAttributum*)
            xar_obtinere(nodus->attributa, k);

        si (   !_in_tabula(*a->titulus, licita)
            && !(condiciones && _in_tabula(*a->titulus, CONDICIONES)))
        {
            redde _recusare(l, nodus, "unknown attribute", *a->titulus);
        }
    }
    redde VERUM;
}

interior b32
_simul_legere (
                Lector* l,
    constans StmlNodus* nodus,
                   b32* simul)
{
    chorda* c = stml_attributum_capere(nodus, "simul");

    *simul = c != NIHIL && chorda_aequalis_literis(*c, "verum");
    redde !c || *simul || chorda_aequalis_literis(*c, "falsum")
        || _recusare(l, nodus, "simul is verum or falsum", *c);
}

interior b32
_numerum_legere (
                Lector* l,
    constans StmlNodus* nodus,
                Iussum* i)
{
    chorda* titulus = stml_attributum_capere(nodus, "titulus");
       f32  v;

    si (   !titulus || _quaerere(*titulus, '*') < titulus->mensura
        || _quaerere(*titulus, '.') < titulus->mensura
        || _fractum(*titulus, &v))
    {
        redde _recusare(l, nodus, "a number needs a name",
            titulus ? *titulus : *nodus->titulus);
    }
    si (!_valorem_legere(l, nodus, "est", &i->mora))
    {
        redde FALSUM;
    }
    si (!i->mora.adest)
    {
        redde _recusare(l, nodus, "est is missing", *titulus);
    }
    si (!_numerum_invenire(l, *titulus, &i->numerus))
    {
        si (l->numerorum >= NUMERI_MAXIMI)
        {
            redde _recusare(l, nodus, "too many names", *titulus);
        }
        i->numerus             = l->numerorum;
        l->numeri[i->numerus]  = *titulus;
        l->numerorum++;
    }
    redde VERUM;
}

interior b32
_altitudinem_legere (
                Lector* l,
    constans StmlNodus* nodus,
                Iussum* i)
{
    chorda* c           = stml_attributum_capere(nodus, "altitudo");
       i32  locus       = ZEPHYRUM;
       i32  locatorum   = ZEPHYRUM;
       f32  ante        = -1.0f;
    chorda  verbum;

    si (!c)
    {
        redde VERUM;
    }
    dum (_verbum_proximum(*c, &locus, &verbum))
    {
        i32 signum = _quaerere(verbum, '@');
        i32 k      = i->punctorum;

        si (k >= SONUS_PHRASIS_PUNCTA)
        {
            redde _recusare(l, nodus, "too many pitches", *c);
        }
        si (!_valorem_ex_chorda(l, _pars(verbum, ZEPHYRUM, signum),
            &i->puncta[k]))
        {
            redde _recusare(l, nodus, "pitch not understood", verbum);
        }
        si (signum < verbum.mensura)
        {
            f32 u;

            si (   !_fractum(_pars(verbum, signum + I, verbum.mensura),
                    &u)
                || u < 0.0f || u > 1.0f || u <= ante)
            {
                redde _recusare(l, nodus, "bad place after @", verbum);
            }
            i->forma.loca[k] = u;
            ante             = u;
            locatorum++;
        }
        alioquin
        {
            i->forma.loca[k] = -1.0f;
        }
        i->punctorum++;
    }
    si (!locatorum)
    {
        redde VERUM;
    }
    /* sine '@': primum 0, ultimum 1; media locum suum poscunt */
    si (i->forma.loca[ZEPHYRUM] < 0.0f)
    {
        i->forma.loca[ZEPHYRUM] = 0.0f;
    }
    si (i->forma.loca[i->punctorum - I] < 0.0f)
    {
        i->forma.loca[i->punctorum - I] = 1.0f;
    }
    per (locus = ZEPHYRUM; locus < i->punctorum; locus++)
    {
        si (   i->forma.loca[locus] < 0.0f
            || (locus && i->forma.loca[locus]
                <= i->forma.loca[locus - I]))
        {
            redde _recusare(l, nodus, "middle pitches need a place",
                *c);
        }
    }
    i->forma.locata = VERUM;
    redde VERUM;
}

interior b32
_harmonicas_legere (
                Lector* l,
    constans StmlNodus* nodus,
                Iussum* i)
{
    chorda* c      = stml_attributum_capere(nodus, "harmonicae");
       i32  locus  = ZEPHYRUM;
       i32  k      = ZEPHYRUM;
    chorda  verbum;

    i->harmonicae_adsunt = c != NIHIL;
    dum (c && _verbum_proximum(*c, &locus, &verbum))
    {
        si (   k >= SONUS_PHRASIS_HARMONICAE
            || !_fractum(verbum, &i->forma.harmonicae[k])
            || i->forma.harmonicae[k] < 0.0f)
        {
            redde _recusare(l, nodus, "bad overtones", *c);
        }
        k++;
    }
    redde VERUM;
}

interior b32
_modos_legere (
                Lector* l,
    constans StmlNodus* nodus,
                Iussum* i)
{
    chorda* c      = stml_attributum_capere(nodus, "modi");
       i32  locus  = ZEPHYRUM;
    chorda  verbum;

    dum (c && _verbum_proximum(*c, &locus, &verbum))
    {
        i32 a = _quaerere(verbum, ':');
        i32 b;
        f32 f;
        f32 v;
        f32 m;

        si (a >= verbum.mensura)
        {
            redde _recusare(l, nodus, "expected pitch:strength:seconds",
                verbum);
        }
        b = a + I + _quaerere(_pars(verbum, a + I, verbum.mensura),
            ':');
        si (   b >= verbum.mensura
            || !_fractum(_pars(verbum, ZEPHYRUM, a), &f)
            || !_fractum(_pars(verbum, a + I, b), &v)
            || !_fractum(_pars(verbum, b + I, verbum.mensura), &m)
            || !(f > 0.0f) || v < 0.0f || !(m > 0.0f) || m > 10.0f)
        {
            redde _recusare(l, nodus, "expected pitch:strength:seconds",
                verbum);
        }
        si (!sonus_ictui_modum_addere(&i->forma, f, v, m))
        {
            redde _recusare(l, nodus, "too many modes", *c);
        }
    }
    redde VERUM;
}

/* attributa communia syllabae et ictus */
interior b32
_syllabam_legere (
                Lector* l,
    constans StmlNodus* nodus,
                Iussum* i)
{
    f64 v = 0.0;
    i32 k;

    per (k = ZEPHYRUM; k < (i32)CAMPORUM; k++)
    {
        si (!_valorem_legere(l, nodus, CAMPORUM_TITULI[k],
            &i->campi[k]))
        {
            redde FALSUM;
        }
    }
    si (!_simul_legere(l, nodus, &i->simul)
        || !_fractum_legere(l, nodus, "impetus", &i->forma.impetus,
            &i->impetus_adest)
        || !_fractum_legere(l, nodus, "cadens", &i->forma.cadens,
            &i->cadens_adest)
        || !_fractum_legere(l, nodus, "raucitatis", &v,
            &i->raucitatis_adest))
    {
        redde FALSUM;
    }
    i->forma.raucitatis = v;
    si (i->genus == IUSSUM_ICTUS)
    {
        redde _modos_legere(l, nodus, i);
    }
    si (   !_valorem_legere(l, nodus, "mora", &i->mora)
        || !_altitudinem_legere(l, nodus, i)
        || !_harmonicas_legere(l, nodus, i))
    {
        redde FALSUM;
    }
    si (!i->mora.adest)
    {
        redde _recusare(l, nodus, "mora is missing", *nodus->titulus);
    }
    redde i->punctorum || i->campi[CAMPUS_SPIRITUS_FREQUENTIA].adest
        || _recusare(l, nodus, "altitudo is missing", *nodus->titulus);
}

interior b32
_silentium_legere (
                Lector* l,
    constans StmlNodus* nodus,
                Iussum* i)
{
    i->ab_initio = stml_attributum_habet(nodus, "passus");
    si (i->ab_initio == stml_attributum_habet(nodus, "mora"))
    {
        redde _recusare(l, nodus, "needs mora or passus",
            *nodus->titulus);
    }
    redde _valorem_legere(l, nodus, i->ab_initio ? "passus" : "mora",
        &i->mora);
}

interior b32
_iussa_legere (
                Lector* l,
    constans StmlNodus* parens,
               Iussum** iussa,
                   i32* numerus);

interior b32
_iterationem_legere (
                Lector* l,
    constans StmlNodus* nodus,
                Iussum* i)
{
    chorda* c = stml_attributum_capere(nodus, "numerus");
       b32  bene;

    si (   !c || !chorda_ut_i32(*c, &i->numerus)
        || i->numerus > VICES_MAXIMAE)
    {
        redde _recusare(l, nodus, "numerus is 0 to 64",
            c ? *c : *nodus->titulus);
    }
    si (   !_ratio_legere(l, nodus, "mora_ratio", &i->mora_ratio)
        || !_ratio_legere(l, nodus, "vis_ratio", &i->vis_ratio)
        || !_ratio_legere(l, nodus, "altitudo_ratio",
            &i->altitudo_ratio))
    {
        redde FALSUM;
    }
    si (l->nidus >= ALTITUDO_NIDI)
    {
        redde _recusare(l, nodus, "nested too deep", *nodus->titulus);
    }
    l->nidus++;
    bene = _iussa_legere(l, nodus, &i->liberi, &i->liberorum);
    l->nidus--;
    redde bene;
}

interior b32
_iussum_legere (
                Lector* l,
    constans StmlNodus* nodus,
                Iussum* i)
{
    chorda t = *nodus->titulus;

    si (   !_condicionem_legere(l, nodus, "ordo", &i->ordo)
        || !_condicionem_legere(l, nodus, "nisi", &i->nisi)
        || !_condicionem_legere(l, nodus, "vice", &i->vice))
    {
        redde FALSUM;
    }
    si (chorda_aequalis_literis(t, "numerus"))
    {
        i->genus = IUSSUM_NUMERUS;
        redde _attributa_probare(l, nodus, ATTRIBUTA_NUMERI, VERUM)
            && _numerum_legere(l, nodus, i);
    }
    si (chorda_aequalis_literis(t, "syllaba"))
    {
        i->genus = IUSSUM_SYLLABA;
        redde _attributa_probare(l, nodus, ATTRIBUTA_SYLLABAE, VERUM)
            && _syllabam_legere(l, nodus, i);
    }
    si (chorda_aequalis_literis(t, "ictus"))
    {
        i->genus = IUSSUM_ICTUS;
        redde _attributa_probare(l, nodus, ATTRIBUTA_ICTUS, VERUM)
            && _syllabam_legere(l, nodus, i);
    }
    si (chorda_aequalis_literis(t, "silentium"))
    {
        i->genus = IUSSUM_SILENTIUM;
        redde _attributa_probare(l, nodus, ATTRIBUTA_SILENTII, VERUM)
            && _silentium_legere(l, nodus, i);
    }
    si (chorda_aequalis_literis(t, "iteratio"))
    {
        i->genus = IUSSUM_ITERATIO;
        redde _attributa_probare(l, nodus, ATTRIBUTA_ITERATIONIS, VERUM)
            && _iterationem_legere(l, nodus, i);
    }
    redde _recusare(l, nodus, "unknown element", t);
}

interior i32
_elementa_numerare (
    constans StmlNodus* parens)
{
    i32 n         = parens->liberi ? xar_numerus(parens->liberi)
        : ZEPHYRUM;
    i32 elementa  = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        constans StmlNodus* nodus = *(StmlNodus**)
            xar_obtinere(parens->liberi, k);

        elementa += nodus->genus == (i8)STML_NODUS_ELEMENTUM
            ? I : ZEPHYRUM;
    }
    redde elementa;
}

interior b32
_iussa_legere (
                Lector* l,
    constans StmlNodus* parens,
               Iussum** iussa,
                   i32* numerus)
{
    i32 n         = parens->liberi ? xar_numerus(parens->liberi)
        : ZEPHYRUM;
    i32 elementa  = _elementa_numerare(parens);
    i32 k;

    *numerus  = ZEPHYRUM;
    *iussa    = (Iussum*)piscina_allocare(l->piscina,
        ((memoriae_index)elementa + I) * magnitudo(Iussum));
    si (!*iussa)
    {
        redde _recusare(l, parens, "out of memory", *parens->titulus);
    }
    memset(*iussa, ZEPHYRUM,
        ((memoriae_index)elementa + I) * magnitudo(Iussum));
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans StmlNodus* nodus = *(StmlNodus**)
            xar_obtinere(parens->liberi, k);

        si (nodus->genus == (i8)STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (nodus->genus != (i8)STML_NODUS_ELEMENTUM)
        {
            redde _recusare(l, nodus, "text between elements",
                *parens->titulus);
        }
        si (!_iussum_legere(l, nodus, &(*iussa)[*numerus]))
        {
            redde FALSUM;
        }
        (*numerus)++;
    }
    redde VERUM;
}

interior b32
_vocem_legere (
                Lector* l,
    constans StmlNodus* nodus,
                   Vox* v)
{
    chorda* titulus  = stml_attributum_capere(nodus, "titulus");
    chorda* semen    = stml_attributum_capere(nodus, "semen");
       i32  s        = I;

    si (!chorda_aequalis_literis(*nodus->titulus, "vox"))
    {
        redde _recusare(l, nodus, "expected <vox>", *nodus->titulus);
    }
    si (!_attributa_probare(l, nodus, ATTRIBUTA_VOCIS, FALSUM))
    {
        redde FALSUM;
    }
    si (!titulus || !titulus->mensura)
    {
        redde _recusare(l, nodus, "titulus is missing",
            *nodus->titulus);
    }
    si (semen && !chorda_ut_i32(*semen, &s))
    {
        redde _recusare(l, nodus, "number expected", *semen);
    }
    v->semen      = (i64)s;
    v->titulus    = chorda_ut_cstr(*titulus, l->piscina);
    l->numerorum  = ZEPHYRUM;
    l->nidus      = ZEPHYRUM;
    redde _ratio_legere(l, nodus, "amplitudo", &v->amplitudo)
        && _iussa_legere(l, nodus, &v->iussa, &v->iussorum);
}

SonusPhrasisLiber*
sonus_phrasis_librum_legere (
                chorda  textus,
               Piscina* piscina,
   InternamentumChorda* intern,
    SonusPhrasisVitium* vitium)
{
         StmlResultus  r;
    SonusPhrasisLiber* liber;
               Lector  l;
                  i32  n;
                  i32  k;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.piscina  = piscina;
    l.vitium   = vitium;
    si (vitium)
    {
        memset(vitium, ZEPHYRUM, magnitudo(*vitium));
    }
    r = stml_legere(textus, piscina, intern);
    si (!r.successus || !r.elementum_radix)
    {
        (vacuum)_recusare(&l, NIHIL, "not valid STML", r.error);
        si (vitium)
        {
            vitium->linea = r.linea_erroris;
        }
        redde NIHIL;
    }
    si (!chorda_aequalis_literis(*r.elementum_radix->titulus, "voces"))
    {
        (vacuum)_recusare(&l, r.elementum_radix, "expected <voces>",
            *r.elementum_radix->titulus);
        redde NIHIL;
    }
    n      = _elementa_numerare(r.elementum_radix);
    liber  = (SonusPhrasisLiber*)piscina_allocare(piscina,
        magnitudo(SonusPhrasisLiber));
    si (!liber)
    {
        redde NIHIL;
    }
    liber->numerus  = ZEPHYRUM;
    liber->voces    = (Vox*)piscina_allocare(piscina,
        ((memoriae_index)n + I) * magnitudo(Vox));
    si (!liber->voces)
    {
        redde NIHIL;
    }
    n = r.elementum_radix->liberi
        ? xar_numerus(r.elementum_radix->liberi) : ZEPHYRUM;
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans StmlNodus* nodus = *(StmlNodus**)
            xar_obtinere(r.elementum_radix->liberi, k);
                       i32  idem;

        si (nodus->genus != (i8)STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (!_vocem_legere(&l, nodus, &liber->voces[liber->numerus]))
        {
            redde NIHIL;
        }
        si (sonus_phrasis_libri_invenire(liber,
            liber->voces[liber->numerus].titulus, &idem))
        {
            (vacuum)_recusare(&l, nodus, "name used twice",
                *stml_attributum_capere(nodus, "titulus"));
            redde NIHIL;
        }
        liber->numerus++;
    }
    redde liber;
}

i32
sonus_phrasis_libri_numerus (
    constans SonusPhrasisLiber* liber)
{
    redde liber->numerus;
}

constans character*
sonus_phrasis_libri_titulus (
    constans SonusPhrasisLiber* liber,
                           i32  index)
{
    redde index < liber->numerus ? liber->voces[index].titulus : NIHIL;
}

b32
sonus_phrasis_libri_invenire (
    constans SonusPhrasisLiber* liber,
            constans character* titulus,
                           i32* index)
{
    i32 k;

    per (k = ZEPHYRUM; k < liber->numerus; k++)
    {
        si (strcmp(liber->voces[k].titulus, titulus) == ZEPHYRUM)
        {
            *index = k;
            redde VERUM;
        }
    }
    redde FALSUM;
}

f32
sonus_phrasis_libri_amplitudo (
    constans SonusPhrasisLiber* liber,
                           i32  index)
{
    redde index < liber->numerus ? liber->voces[index].amplitudo : 0.0f;
}


/* ==================================================
 * PHRASIS EX LIBRO
 * ================================================== */

nomen structura {
    SonusPhrasis* phrasis;
            Sors  sors;
             i32  varietas;
             f32  numeri[NUMERI_MAXIMI];
             f32  tempus;       /* initium syllabae ultimae */
             f32  progressus;   /* ab eo ad proximam */
} Cantor;

interior f32
_inter (
    Sors* s,
     f32  ab,
     f32  ad)
{
    redde ab + (ad - ab) * sors_f32(s);
}

interior f32
_terminus (
      constans Cantor* c,
    constans Terminus* t)
{
    redde t->index == SINE_NUMERO ? t->ratio
        : c->numeri[(i32)t->index] * t->ratio;
}

interior f32
_valor (
            Cantor* c,
    constans Valor* v)
{
    f32 ab = _terminus(c, &v->ab);

    redde v->sors ? _inter(&c->sors, ab, _terminus(c, &v->ad)) : ab;
}

interior b32
_congruit (
    constans Condicio* condicio,
                  i32  k)
{
    redde k % condicio->modulus == condicio->residuum;
}

interior vacuum
_syllabam_canere (
             Cantor* c,
    constans Iussum* i,
                f32  vis_ratio,
                f32  altitudo_ratio)
{
    b32           ictus  = i->genus == IUSSUM_ICTUS;
    f32           mora   = 0.0f;
    SonusSyllaba* y;
    i32           k;

    si (!ictus)
    {
        mora = _valor(c, &i->mora);
    }
    si (!i->simul)
    {
        c->tempus      = c->tempus + c->progressus;
        c->progressus  = 0.0f;
    }
    y = ictus ? sonus_phrasi_ictum_addere(c->phrasis, c->tempus, 0.7f)
        : sonus_phrasi_syllabam_addere(c->phrasis, c->tempus, mora);
    si (!y)
    {
        redde;
    }
    y->semen = (i64)c->varietas * C + (i64)c->phrasis->numerus;
    per (k = ZEPHYRUM; k < i->punctorum; k++)
    {
        y->puncta[k]  = _valor(c, &i->puncta[k]) * altitudo_ratio;
        y->loca[k]    = i->forma.loca[k];
    }
    y->numerus  = i->punctorum;
    y->locata   = i->forma.locata;
    per (k = ZEPHYRUM; k < (i32)CAMPORUM; k++)
    {
        f32 v;

        si (!i->campi[k].adest)
        {
            perge;
        }
        v = _valor(c, &i->campi[k]);
        commutatio ((Campus)k)
        {
            casus CAMPUS_VIS:
                y->vis = v;
                frange;
            casus CAMPUS_TREMOR:
                y->tremor = v;
                frange;
            casus CAMPUS_TREMORIS:
                y->tremoris = v;
                frange;
            casus CAMPUS_RAUCITAS:
                y->raucitas = v;
                frange;
            casus CAMPUS_RAUCITAS_MUTATIO:
                y->raucitas_mutatio = v;
                frange;
            casus CAMPUS_SPIRITUS:
                y->spiritus = v;
                frange;
            casus CAMPUS_SPIRITUS_MUTATIO:
                y->spiritus_mutatio = v;
                frange;
            casus CAMPUS_SPIRITUS_FREQUENTIA:
                y->spiritus_frequentia = v;
                frange;
            casus CAMPUS_SPIRITUS_ACUMEN:
                y->spiritus_acumen = v;
                frange;
            casus CAMPUS_ALTITUDO_RATIO:
                altitudo_ratio = altitudo_ratio * v;
                frange;
            casus CAMPORUM:
            ordinarius:
                frange;
        }
    }
    y->vis = y->vis * vis_ratio;
    si (i->impetus_adest)
    {
        y->impetus = i->forma.impetus;
    }
    si (i->cadens_adest)
    {
        y->cadens = i->forma.cadens;
    }
    si (i->raucitatis_adest)
    {
        y->raucitatis = i->forma.raucitatis;
    }
    si (i->harmonicae_adsunt)
    {
        memcpy(y->harmonicae, i->forma.harmonicae,
            magnitudo(y->harmonicae));
    }
    per (k = ZEPHYRUM; k < i->forma.modorum; k++)
    {
        (vacuum)sonus_ictui_modum_addere(y,
            i->forma.modi[k].frequentia * altitudo_ratio,
            i->forma.modi[k].vis, i->forma.modi[k].mora);
    }
    c->progressus = y->mora > c->progressus ? y->mora : c->progressus;
}

interior vacuum
_iussa_canere (
             Cantor* c,
    constans Iussum* iussa,
                i32  numerus,
                i32  vicis,
                f32  mora_ratio,
                f32  vis_ratio,
                f32  altitudo_ratio)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < numerus && !c->phrasis->deest; k++)
    {
        constans Iussum* i = &iussa[k];

        si (   (i->ordo.adest && !_congruit(&i->ordo, vicis))
            || (i->nisi.adest && _congruit(&i->nisi, vicis))
            || (i->vice.adest
                && !_congruit(&i->vice, vicis + c->varietas)))
        {
            perge;
        }
        commutatio (i->genus)
        {
            casus IUSSUM_NUMERUS:
                c->numeri[i->numerus] = _valor(c, &i->mora);
                frange;
            casus IUSSUM_SILENTIUM:
            {
                f32 mora = _valor(c, &i->mora) * mora_ratio;

                c->progressus = i->ab_initio ? mora
                    : c->progressus + mora;
                frange;
            }
            casus IUSSUM_ITERATIO:
            {
                f32 m  = mora_ratio;
                f32 v  = vis_ratio;
                f32 a  = altitudo_ratio;

                per (j = ZEPHYRUM; j < i->numerus; j++)
                {
                    _iussa_canere(c, i->liberi, i->liberorum, j, m, v,
                        a);
                    m = m * i->mora_ratio;
                    v = v * i->vis_ratio;
                    a = a * i->altitudo_ratio;
                }
                frange;
            }
            casus IUSSUM_SYLLABA:
            casus IUSSUM_ICTUS:
            ordinarius:
                _syllabam_canere(c, i, vis_ratio, altitudo_ratio);
                frange;
        }
    }
}

b32
sonus_phrasis_libri_phrasis (
    constans SonusPhrasisLiber* liber,
                           i32  index,
                           i32  varietas,
                  SonusPhrasis* phrasis)
{
    constans Vox* v;
          Cantor  c;

    sonus_phrasim_parare(phrasis);
    si (index >= liber->numerus)
    {
        redde FALSUM;
    }
    v = &liber->voces[index];
    memset(&c, ZEPHYRUM, magnitudo(c));
    c.phrasis   = phrasis;
    c.varietas  = varietas;
    c.tempus    = INITIUM_PRIMUM;
    sors_seminare(&c.sors, (i64)varietas + I, v->semen);
    _iussa_canere(&c, v->iussa, v->iussorum, ZEPHYRUM, 1.0f, 1.0f,
        1.0f);
    redde !phrasis->deest;
}
