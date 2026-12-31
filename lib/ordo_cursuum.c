/* ordo_cursuum.c - tabula tesserarum et regulae (vide caput) */
#include "latina.h"
#include "ordo_cursuum.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "iter_directoria.h"
#include "fenestra_tempus.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ORDO_NUMERI_LATITUDO  XXXII
#define ORDO_TENTAMINA_MOVENDI  L
#define ORDO_TENTAMINIS_MORA        20000

/* ---- textus ---- */

interior character*
_iungere (
    constans character* a,
    constans character* b,
    constans character* c,
               Piscina* piscina)
{
    memoriae_index  la = strlen(a);
    memoriae_index  lb = strlen(b);
    memoriae_index  lc = strlen(c);
         character* t;

    t = (character*)piscina_allocare(piscina, la + lb + lc + I);
    memcpy(t, a, la);
    memcpy(t + la, b, lb);
    memcpy(t + la + lb, c, lc);
    t[la + lb + lc] = '\0';
    redde t;
}

/* versus unus: fines linearum in spatia (lector per versus legit) */
interior character*
_versum_facere (
    constans character* textus,
               Piscina* piscina)
{
    character* t = _iungere(textus, "", "", piscina);
    character* p;

    per (p = t; *p != '\0'; p++)
    {
        si (*p == '\n' || *p == '\r' || *p == '\t')
        {
            *p = ' ';
        }
    }
    redde t;
}

interior s64
_numerum_legere (
    constans character* textus)
{
    s64 n = ZEPHYRUM;

    dum (*textus >= '0' && *textus <= '9')
    {
        n = n * X + (s64)(*textus - '0');
        textus++;
    }
    redde n;
}

/* valor campi 'titulus=' in versu proprio; "" si abest */
interior constans character*
_campum_legere (
    constans character* textus,
    constans character* titulus,
               Piscina* piscina)
{
        memoriae_index  l = strlen(titulus);
    constans character* p = textus;

    dum (*p != '\0')
    {
         constans character* finis = strchr(p, '\n');
             memoriae_index  n;

        n = (finis == NIHIL) ? strlen(p) : (memoriae_index)(finis - p);
        si (n > l && strncmp(p, titulus, l) == ZEPHYRUM && p[l] == '=')
        {
            character* valor;

            valor = (character*)piscina_allocare(piscina, n - l);
            memcpy(valor, p + l + I, n - l - I);
            valor[n - l - I] = '\0';
            redde valor;
        }
        si (finis == NIHIL)
        {
            frange;
        }
        p = finis + I;
    }
    redde "";
}

interior constans character*
_plagulam_legere (
    constans character* via,
               Piscina* piscina)
{
    si (!filum_existit(via))
    {
        redde "";
    }
    redde chorda_ut_cstr(filum_legere_totum(via, piscina), piscina);
}

constans character*
ordo_via (
    constans character* sedes,
    constans character* pars,
                   i32  numerus,
    constans character* titulus,
               Piscina* piscina)
{
    character  n[ORDO_NUMERI_LATITUDO];
    character* basis;

    sprintf(n, "/%u", numerus);
    basis = _iungere(sedes, "/", pars, piscina);
    si (titulus == NIHIL)
    {
        redde _iungere(basis, n, "", piscina);
    }
    redde _iungere(_iungere(basis, n, "/", piscina), titulus, "",
        piscina);
}

b32
ordo_plagulam_scribere (
    constans character* via,
    constans character* textus,
               Piscina* piscina)
{
     constans character* nova = _iungere(via, ".nova", "", piscina);
                    i32  k;

    si (!filum_scribere_literis(nova, textus))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < ORDO_TENTAMINA_MOVENDI; k++)
    {
        si (filum_movere(nova, via))
        {
            redde VERUM;
        }
        fenestra_dormire(ORDO_TENTAMINIS_MORA);
    }
    redde FALSUM;
}

constans character**
ordo_argumenta_legere (
    constans character* via,
                   i32* numerus_out,
               Piscina* piscina)
{
                 chorda   c = filum_legere_totum(via, piscina);
     constans character** v;
              character*  textus;
                    i32   n = ZEPHYRUM;
                    i32   k;
                    i32   initium = ZEPHYRUM;

    per (k = ZEPHYRUM; k < c.mensura; k++)
    {
        si (c.datum[k] == ZEPHYRUM)
        {
            n++;
        }
    }
    v = (constans character**)piscina_allocare(piscina,
        (memoriae_index)(n + I) * magnitudo(constans character*));
    textus = (character*)piscina_allocare(piscina,
        (memoriae_index)c.mensura + I);
    si (c.mensura > ZEPHYRUM)
    {
        memcpy(textus, c.datum, (memoriae_index)c.mensura);
    }
    textus[c.mensura]  = '\0';
    n                  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < c.mensura; k++)
    {
        si (textus[k] == '\0')
        {
            v[n] = textus + initium;
            n++;
            initium = k + I;
        }
    }
    v[n]          = NIHIL;
    *numerus_out  = n;
    redde v;
}

constans character*
ordo_commissum_scribere (
    constans OrdoTessera* tessera,
                 Piscina* piscina)
{
    si (tessera->coeptum[0] == '\0')
    {
        redde tessera->currit ? "" : tessera->petitum;
    }
    si (   tessera->petitum[0]                        == '\0'
        || strcmp(tessera->petitum, tessera->coeptum) == ZEPHYRUM)
    {
        redde tessera->coeptum;
    }
    redde _iungere(_iungere(tessera->coeptum, ", petitum ",
        tessera->petitum, piscina), " (interim mutatum)", "", piscina);
}

s64
ordo_silentium (
      constans character* sedes,
    constans OrdoTessera* tessera,
                     s64  nunc,
                 Piscina* piscina)
{
    constans character* via;
                   s64  ultimum = tessera->coepta;

    si (!tessera->currit)
    {
        redde ZEPHYRUM;
    }
    via = ordo_via(sedes, "cursus", tessera->numerus, "ultimum",
        piscina);
    si (filum_existit(via))
    {
        ultimum = _numerum_legere(_plagulam_legere(via, piscina));
    }
    redde nunc > ultimum ? nunc - ultimum : ZEPHYRUM;
}

s64
ordo_otium (
      constans character* sedes,
    constans OrdoTessera* tessera,
                     s64  nunc,
                 Piscina* piscina)
{
    constans character* via;
                   s64  ultimum;

    via = ordo_via(sedes, "cursus", tessera->numerus, "labor",
        piscina);
    si (!tessera->currit || !filum_existit(via))
    {
        redde ZEPHYRUM;
    }
    ultimum = _numerum_legere(_plagulam_legere(via, piscina));
    redde ultimum > ZEPHYRUM && nunc > ultimum ? nunc - ultimum
                                               : ZEPHYRUM;
}

constans character*
ordo_monitum (
      constans character* sedes,
    constans OrdoTessera* tessera,
                     s64  nunc,
                     s64  limes_silentii,
                     s64  limes_otii,
                 Piscina* piscina)
{
          s64 silet = ordo_silentium(sedes, tessera, nunc, piscina);
          s64 otium = ordo_otium(sedes, tessera, nunc, piscina);
          b32 notus;
    character t[CXXVIII];

    si (!tessera->currit)
    {
        redde "";
    }
    si (otium >= limes_otii)
    {
        sprintf(t, "vix laborat (%s): exspectat aut pendet, et locum"
            " tenet", ordo_mora_scribere(otium, piscina));
        redde _iungere(t, "", "", piscina);
    }
    si (silet < limes_silentii)
    {
        redde "";
    }
    notus = filum_existit(ordo_via(sedes, "cursus", tessera->numerus,
        "labor", piscina));
    sprintf(t, "diu silet (%s): %s", ordo_mora_scribere(silet, piscina),
        notus ? "processor laborat, fortasse in circulo"
              : "fortasse pendet");
    redde _iungere(t, "", "", piscina);
}

constans character*
ordo_mora_scribere (
        s64  secundae,
    Piscina* piscina)
{
    character t[LXIV];
          i32 s;

    si (secundae < ZEPHYRUM)
    {
        secundae = ZEPHYRUM;
    }
    s = (i32)secundae;
    si (s >= 3600)
    {
        sprintf(t, "%uh%02um", s / 3600, (s / LX) % LX);
    }
    alioquin si (s >= LX)
    {
        sprintf(t, "%um%02us", s / LX, s % LX);
    }
    alioquin
    {
        sprintf(t, "%us", s);
    }
    redde _iungere(t, "", "", piscina);
}

b32
ordo_fixae_communes (
    constans character* a,
    constans character* b)
{
    /* formae ' x y ': verbum cum spatiis ambobus quaeritur */
    constans character* p = a;

    dum (*p == ' ')
    {
         constans character* finis = strchr(p + I, ' ');
         constans character* q;
             memoriae_index  n;

        si (finis == NIHIL)
        {
            frange;
        }
        n = (memoriae_index)(finis - p) + I;
        per (q = b; *q != '\0'; q++)
        {
            si (strncmp(q, p, n) == ZEPHYRUM)
            {
                redde VERUM;
            }
        }
        p = finis;
    }
    redde FALSUM;
}

/* levis exspectans t quae gravem anteriorem transire numquam potest */
interior b32
_post_gravem_manet (
    constans OrdoTessera* tesserae,
                     i32  numerus,
    constans OrdoTessera* t)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   tesserae[k].gravis && !tesserae[k].currit
            && tesserae[k].numerus < t->numerus
            && (!t->transit
                || strcmp(tesserae[k].arbor, t->arbor) == ZEPHYRUM))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* Potestne ego tesseram exspectantem anteriorem t praevenire? */
interior b32
_transire_licet (
    constans OrdoTessera* tesserae,
                     i32  numerus,
    constans OrdoTessera* mea,
    constans OrdoTessera* t)
{
    si (mea->gravis || !mea->transit)
    {
        redde FALSUM;
    }
    /* cursus arboris unius ordinem suum semper servant */
    si (strcmp(t->arbor, mea->arbor) == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (t->gravis)
    {
        redde t->transitus < ORDO_TRANSITUS_MAXIMI;
    }
    redde _post_gravem_manet(tesserae, numerus, t);
}

b32
ordo_licet (
    constans OrdoTessera* tesserae,
                     i32  numerus,
                     i32  ego,
                     i32* obstat_out)
{
    constans OrdoTessera* mea    = &tesserae[ego];
                     i32  leves  = ZEPHYRUM;
                     i32  k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans OrdoTessera* t = &tesserae[k];
                         b32  obstat;

        si (k == ego)
        {
            perge;
        }
        si (!t->currit)
        {
            obstat = t->numerus < mea->numerus
                && !_transire_licet(tesserae, numerus, mea, t);
        }
        alioquin
        {
            obstat = t->gravis || mea->gravis
                || strcmp(t->arbor, mea->arbor) == ZEPHYRUM
                || ordo_fixae_communes(t->fixae, mea->fixae);
            leves++;
            obstat = obstat || leves >= ORDO_LEVES_MAXIMI;
        }
        si (obstat)
        {
            *obstat_out = k;
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
ordo_cedit (
    constans OrdoTessera* tesserae,
                     i32  numerus,
                     i32  ego)
{
    i32 obstat;
    i32 k;

    si (!tesserae[ego].gravis)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   !tesserae[k].currit && !tesserae[k].gravis
            && tesserae[k].transit
            && tesserae[k].numerus > tesserae[ego].numerus
            && ordo_licet(tesserae, numerus, k, &obstat))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior constans character*
_basis (
    constans character* via)
{
    constans character* p = via;
    constans character* b = via;

    per (; *p != '\0'; p++)
    {
        si (*p == '/' || *p == '\\')
        {
            b = p + I;
        }
    }
    redde b;
}

interior constans character*
_arborem_invenire (
    constans character* directorium,
               Piscina* piscina)
{
    character* t = _iungere(directorium, "", "", piscina);

    per (;;)
    {
        constans character* g = _iungere(t, "/.git", "", piscina);
                 character* finis;

        /* arbor adnexa (worktree) plagulam '.git' habet */
        si (filum_existit(g) || filum_directorium_existit(g))
        {
            redde t;
        }
        finis = strrchr(t, '/');
        si (finis == NIHIL || finis == t)
        {
            redde directorium;
        }
        *finis = '\0';
    }
}

/* cursor probationum notus: directorium suitarum eius, aut NIHIL */
interior constans character*
_suitas_invenire (
    constans character* scriptum,
    constans character* locus,
               Piscina* piscina)
{
    constans character* b = _basis(scriptum);

    si (   strcmp(b, "compile_tests.sh")       == ZEPHYRUM
        || strcmp(b, "compile_probationes.sh") == ZEPHYRUM
        || strcmp(b, "probationes_windows.sh") == ZEPHYRUM)
    {
        redde _iungere(locus, "/probationes", "", piscina);
    }
    si (strcmp(b, "probationes.sh") == ZEPHYRUM)
    {
        redde _iungere(locus, "/../../probationes", "", piscina);
    }
    redde NIHIL;
}

interior b32
_suitam_tangit (
                      chorda  titulus,
    constans character* constans* nomina,
                             i32  numerus,
                         Piscina* piscina)
{
     constans character* t = chorda_ut_cstr(titulus, piscina);
         memoriae_index  l = strlen(t);
                    i32  k;

    si (   strncmp(t, "probatio_", IX) != ZEPHYRUM || l < XI
        || strcmp(t + l - II, ".c")    != ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        /* via plagulae ipsa quoque nomen est */
        si (strstr(t, _basis(nomina[k])) != NIHIL)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

OrdoPondus
ordo_pondus_derivare (
    constans character* constans* argumenta,
                             i32  numerus,
             constans character*  locus,
             constans character*  directorium,
                         Piscina* piscina)
{
              OrdoPondus   p;
     DirectoriumIterator*  iter;
    DirectoriumIntroitus*  in;
      constans character*  suitae;
               character*  fixae;
                     i32   k       = ZEPHYRUM;
                     i32   tactae  = ZEPHYRUM;
      constans character** nomina;
                     i32   nominum  = ZEPHYRUM;

    p.gravis  = VERUM;
    p.fixae   = "";
    p.arbor   = _arborem_invenire(directorium, piscina);
    si (   numerus > ZEPHYRUM
        && (   strcmp(_basis(argumenta[0]), "bash") == ZEPHYRUM
                               || strcmp(_basis(argumenta[0]), "sh")
                                   == ZEPHYRUM))
    {
        k = I;
    }
    si (k >= numerus)
    {
        redde p;
    }
    suitae = _suitas_invenire(argumenta[k], locus, piscina);
    si (suitae == NIHIL)
    {
        redde p;
    }
    p.arbor = _arborem_invenire(locus, piscina);
    nomina = (constans character**)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(constans character*));
    per (k = k + I; k < numerus; k++)
    {
        si (strcmp(argumenta[k], "-operarii") == ZEPHYRUM)
        {
            k++;
            perge;
        }
        /* optio ignota aut nomen vacuum (omnia tangit): gravis */
        si (argumenta[k][0] == '-' || argumenta[k][0] == '\0')
        {
            redde p;
        }
        nomina[nominum] = argumenta[k];
        nominum++;
    }
    si (nominum == ZEPHYRUM)
    {
        redde p;
    }
    iter = directorium_iterator_aperire(suitae, piscina);
    si (iter == NIHIL)
    {
        redde p;
    }
    fixae = _iungere(" ", "", "", piscina);
    dum ((in = directorium_iterator_proximum(iter)) != NIHIL)
    {
        constans character* via;
        constans character* titulus;

        si (!_suitam_tangit(in->titulus, nomina, nominum, piscina))
        {
            perge;
        }
        tactae++;
        si (tactae > ORDO_SUITAE_LEVES)
        {
            frange;
        }
        titulus  = chorda_ut_cstr(in->titulus, piscina);
        via      = _iungere(suitae, "/", titulus, piscina);
        si (strstr(_plagulam_legere(via, piscina), "\"/tmp/") != NIHIL)
        {
            fixae = _iungere(fixae, titulus, " ", piscina);
        }
    }
    directorium_iterator_claudere(iter);
    si (tactae == ZEPHYRUM || tactae > ORDO_SUITAE_LEVES)
    {
        redde p;
    }
    p.gravis = FALSUM;
    si (fixae[I] != '\0')
    {
        p.fixae = fixae;
    }
    redde p;
}

b32
ordo_sedem_parare (
    constans character* sedes,
               Piscina* piscina)
{
    redde filum_directorium_creare_cum_parentibus(sedes)
        && filum_directorium_creare_cum_modo(sedes, 0700)
        && filum_directorium_creare_si_necesse(
               _iungere(sedes, "/viva", "", piscina))
        && filum_directorium_creare_si_necesse(
               _iungere(sedes, "/cursus", "", piscina));
}

interior integer
_numeros_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    i32 x = *(constans i32*)a;
    i32 y = *(constans i32*)b;

    redde (x > y) - (x < y);
}

/* tituli directorii qui numeri sunt, crescentes */
interior i32*
_numeros_legere (
    constans character* directorium,
                   i32* numerus_out,
               Piscina* piscina)
{
     DirectoriumIterator* iter;
    DirectoriumIntroitus* in;
                     i32* v;
                     i32  capax  = CCLVI;
                     i32  n      = ZEPHYRUM;

    v = (i32*)piscina_allocare(piscina,
        (memoriae_index)capax * magnitudo(i32));
    *numerus_out  = ZEPHYRUM;
    iter          = directorium_iterator_aperire(directorium, piscina);
    si (iter == NIHIL)
    {
        redde v;
    }
    dum ((in = directorium_iterator_proximum(iter)) != NIHIL)
    {
        s64 valor;

        si (   !chorda_ut_s64(in->titulus, &valor)
            || valor <= ZEPHYRUM || valor > 0x7fffffff)
        {
            perge;
        }
        si (n == capax)
        {
            i32* ampla = (i32*)piscina_allocare(piscina,
                (memoriae_index)capax * II * magnitudo(i32));

            memcpy(ampla, v, (memoriae_index)n * magnitudo(i32));
            v      = ampla;
            capax  = capax * II;
        }
        v[n] = (i32)valor;
        n++;
    }
    directorium_iterator_claudere(iter);
    qsort(v, (memoriae_index)n, magnitudo(i32), _numeros_comparare);
    *numerus_out = n;
    redde v;
}

/* finiti ultra C recentissimos delentur; vivus numquam. Defectus
 * (lector in Windows) cursum non impedit: proxima vice iterum. */
interior vacuum
_veteres_delere (
    constans character* sedes,
                   i32* cursus,
                   i32  numerus,
               Piscina* piscina)
{
    i32 finiti = ZEPHYRUM;
    i32 k;

    per (k = numerus; k > ZEPHYRUM; k--)
    {
        i32 n = cursus[k - I];

        si (filum_existit(ordo_via(sedes, "viva", n, NIHIL, piscina)))
        {
            perge;
        }
        finiti++;
        si (finiti > ORDO_FINITI_MAXIMI)
        {
            (vacuum)filum_arborem_delere(
                ordo_via(sedes, "cursus", n, NIHIL, piscina));
        }
    }
}

i32
ordo_tesseram_creare (
      constans character* sedes,
    constans OrdoTessera* forma,
                 Piscina* piscina)
{
    constans character* via_numeri;
             character* textus;
                   i32* cursus;
                   i32  numerus;
                   i32  n;

    via_numeri = _iungere(sedes, "/numerus", "", piscina);
    cursus = _numeros_legere(_iungere(sedes, "/cursus", "", piscina),
        &numerus, piscina);
    n = (i32)_numerum_legere(_plagulam_legere(via_numeri, piscina));
    si (numerus > ZEPHYRUM && cursus[numerus - I] > n)
    {
        n = cursus[numerus - I];
    }
    n++;
    textus = (character*)piscina_allocare(piscina,
        strlen(forma->arbor) + strlen(forma->scopus)
        + strlen(forma->fixae) + strlen(forma->petitum) + CCC);
    sprintf(textus, "%u\n", n);
    si (   !ordo_plagulam_scribere(via_numeri, textus, piscina)
        || !filum_directorium_creare(
               ordo_via(sedes, "cursus", n, NIHIL, piscina)))
    {
        redde ZEPHYRUM;
    }
    sprintf(textus,
        "gravis=%d\npetita=%lld\nterminus=%lld\narbor=%s\nscopus=%s\n"
        "fixae=%s\ntransit=1\nmensura=%d\npetitum=%s\n",
        (integer)forma->gravis,
        forma->petita,
        forma->terminus, _versum_facere(forma->arbor, piscina),
        _versum_facere(forma->scopus, piscina), forma->fixae,
        (integer)forma->mensura, forma->petitum);
    si (!ordo_plagulam_scribere(
            ordo_via(sedes, "cursus", n, "tessera", piscina), textus,
            piscina))
    {
        redde ZEPHYRUM;
    }
    _veteres_delere(sedes, cursus, numerus, piscina);
    redde n;
}

b32
ordo_tesseram_legere (
    constans character* sedes,
                   i32  numerus,
           OrdoTessera* tessera,
               Piscina* piscina)
{
    constans character* t;
    constans character* s;

    memset(tessera, ZEPHYRUM, magnitudo(*tessera));
    t = _plagulam_legere(
        ordo_via(sedes, "cursus", numerus, "tessera", piscina),
        piscina);
    s = _plagulam_legere(
        ordo_via(sedes, "cursus", numerus, "status", piscina), piscina);
    tessera->numerus  = numerus;
    tessera->gravis   = _campum_legere(t, "gravis", piscina)[0] != '0';
    tessera->petita    = _numerum_legere(
        _campum_legere(t, "petita", piscina));
    tessera->terminus  = _numerum_legere(
        _campum_legere(t, "terminus", piscina));
    tessera->arbor    = _campum_legere(t, "arbor", piscina);
    tessera->scopus   = _campum_legere(t, "scopus", piscina);
    tessera->fixae    = _campum_legere(t, "fixae", piscina);
    tessera->petitum  = _campum_legere(t, "petitum", piscina);
    tessera->coeptum = _campum_legere(
        _plagulam_legere(ordo_via(sedes, "cursus", numerus, "coeptum",
            piscina), piscina),
        "coeptum", piscina);
    tessera->transit = _campum_legere(t, "transit", piscina)[0]
        == '1';
    tessera->mensura = _campum_legere(t, "mensura", piscina)[0]
        == '1';
    tessera->coepta    = _numerum_legere(
        _campum_legere(s, "coepta", piscina));
    tessera->causa   = _campum_legere(s, "causa", piscina);
    tessera->currit  = tessera->coepta > ZEPHYRUM;
    redde t[0] != '\0';
}

OrdoTessera*
ordo_vivas_legere (
    constans character* sedes,
                   i32  ego,
                   i32* numerus_out,
               Piscina* piscina)
{
    OrdoTessera* v;
            i32* numeri;
            i32  numerus;
            i32  n = ZEPHYRUM;
            i32  k;

    numeri = _numeros_legere(_iungere(sedes, "/viva", "", piscina),
        &numerus, piscina);
    v = (OrdoTessera*)piscina_allocare(piscina,
        (memoriae_index)(numerus + I) * magnitudo(OrdoTessera));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (numeri[k] != ego)
        {
            constans character* via = ordo_via(sedes, "viva", numeri[k],
                NIHIL, piscina);
                      FilumSera* sera = filum_seram_capere(via,
                          ZEPHYRUM,
                          piscina);

            si (sera != NIHIL)
            {
                               i32  codex;
                constans character* causa;

                si (!ordo_exitum_legere(sedes, numeri[k], &codex,
                    &causa,
                        piscina))
                {
                    (vacuum)ordo_exitum_scribere(sedes, numeri[k],
                        ORDO_EXITUS_OCCISUS, "custos periit", piscina);
                }
                filum_seram_liberare(sera);
                (vacuum)filum_delere(via);
                perge;
            }
        }
        (vacuum)ordo_tesseram_legere(sedes, numeri[k], &v[n], piscina);
        n++;
    }
    *numerus_out = n;
    redde v;
}

vacuum
ordo_transitus_numerare (
    constans character* sedes,
           OrdoTessera* tesserae,
                   i32  numerus,
               Piscina* piscina)
{
    i32* cursus;
    i32  minima = ZEPHYRUM;
    i32  n;
    i32  k;
    i32  j;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        tesserae[k].transitus = ZEPHYRUM;
        si (   tesserae[k].gravis && !tesserae[k].currit
            && (minima == ZEPHYRUM || tesserae[k].numerus < minima))
        {
            minima = tesserae[k].numerus;
        }
    }
    si (minima == ZEPHYRUM)
    {
        redde;
    }
    cursus = _numeros_legere(_iungere(sedes, "/cursus", "", piscina),
        &n, piscina);
    per (j = n; j > ZEPHYRUM && cursus[j - I] > minima; j--)
    {
        OrdoTessera t;

        (vacuum)ordo_tesseram_legere(sedes, cursus[j - I], &t, piscina);
        si (!t.currit)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            si (   tesserae[k].gravis && !tesserae[k].currit
                && tesserae[k].numerus < t.numerus)
            {
                tesserae[k].transitus++;
            }
        }
    }
}

b32
ordo_statum_scribere (
    constans character* sedes,
                   i32  numerus,
                   s64  coepta,
    constans character* causa,
               Piscina* piscina)
{
    character* t = (character*)piscina_allocare(piscina,
        strlen(causa) + LXIV);

    sprintf(t, "coepta=%lld\ncausa=%s\n", coepta,
        _versum_facere(causa, piscina));
    redde ordo_plagulam_scribere(
        ordo_via(sedes, "cursus", numerus, "status", piscina), t,
        piscina);
}

b32
ordo_exitum_scribere (
    constans character* sedes,
                   i32  numerus,
                   i32  codex,
    constans character* causa,
               Piscina* piscina)
{
    character* t = (character*)piscina_allocare(piscina,
        strlen(causa) + CXXVIII);

    sprintf(t, "codex=%u\nfinita=%lld\ncausa=%s\n", codex,
        fenestra_tempus_parietis_ms() / M,
        _versum_facere(causa, piscina));
    redde ordo_plagulam_scribere(
        ordo_via(sedes, "cursus", numerus, "exitus", piscina), t,
        piscina);
}

b32
ordo_exitum_legere (
     constans character*  sedes,
                    i32   numerus,
                    i32*  codex_out,
     constans character** causa_out,
                Piscina*  piscina)
{
    constans character* t = _plagulam_legere(
        ordo_via(sedes, "cursus", numerus, "exitus", piscina), piscina);

    si (t[0] == '\0')
    {
        redde FALSUM;
    }
    *codex_out = (i32)_numerum_legere(_campum_legere(t, "codex",
        piscina));
    *causa_out = _campum_legere(t, "causa", piscina);
    redde VERUM;
}

/* ---- ludus apertus ---- */

OrdoLudus
ordo_ludum_promovere (
      constans OrdoLudus* prior,
                     b32  apertus,
                     b32  in_fronte,
      constans character* programma,
                     s64  nunc,
                     s64  oblitus)
{
    OrdoLudus novus;
          b32 oblitus_erat;
          b32 lacuna;

    memset(&novus, ZEPHYRUM, magnitudo(novus));
    novus.visum      = nunc;
    novus.programma  = "";
    si (!apertus)
    {
        redde novus;
    }
    lacuna        = nunc < prior->visum
        || nunc - prior->visum > ORDO_LUDUS_LACUNA_S;
    oblitus_erat  = prior->apertus
        && prior->visum - prior->fronte >= oblitus;
    novus.apertus    = VERUM;
    novus.programma  = programma;
    novus.ab         = prior->apertus ? prior->ab : nunc;
    novus.fronte     = (   in_fronte || !prior->apertus
                        || (lacuna && !oblitus_erat))
        ? nunc : prior->fronte;
    redde novus;
}

b32
ordo_ludus_tenet (
    constans OrdoLudus* ludus,
                   s64  nunc,
                   s64  oblitus)
{
    redde ludus->apertus && nunc - ludus->fronte < oblitus;
}

vacuum
ordo_ludum_legere (
    constans character* sedes,
             OrdoLudus* ludus,
               Piscina* piscina)
{
    constans character* t = _plagulam_legere(
        _iungere(sedes, "/ludus", "", piscina), piscina);

    ludus->apertus    = _campum_legere(t, "apertus", piscina)[0] == '1';
    ludus->ab         = _numerum_legere(
        _campum_legere(t, "ab", piscina));
    ludus->fronte     = _numerum_legere(
        _campum_legere(t, "fronte", piscina));
    ludus->visum      = _numerum_legere(
        _campum_legere(t, "visum", piscina));
    ludus->programma  = _campum_legere(t, "programma", piscina);
}

b32
ordo_ludum_scribere (
    constans character* sedes,
    constans OrdoLudus* ludus,
               Piscina* piscina)
{
    character* t = (character*)piscina_allocare(piscina,
        strlen(ludus->programma) + CC);

    sprintf(t, "apertus=%d\nab=%lld\nfronte=%lld\nvisum=%lld\n"
        "programma=%s\n", (integer)ludus->apertus, ludus->ab,
        ludus->fronte, ludus->visum,
        _versum_facere(ludus->programma, piscina));
    redde ordo_plagulam_scribere(
        _iungere(sedes, "/ludus", "", piscina), t, piscina);
}

b32
ordo_ludus_observatur (
    constans character* sedes,
               Piscina* piscina)
{
    redde filum_existit(
        _iungere(sedes, "/ludus.observa", "", piscina));
}
