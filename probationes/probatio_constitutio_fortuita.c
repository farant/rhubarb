/* probatio_constitutio_fortuita.c - cursus fortuitus seminatus:
 * tabula communis contra exemplar tardum et simplex
 *
 * EXEMPLAR nihil incrementale habet: status editionum tabula parva est
 * quae tota copiatur (revocatio = index minor), et valor quisque post
 * gradum quemque ab imo solvitur. Exemplar praedicit etiam utrum grex
 * accipiatur. Post gradum quemque OMNES loci conferuntur; interdum
 * tabula altera ex actis eiusdem voluminis aedificatur, additamentis
 * ordine alio institutis, et textus integer confertur. */
#include "latina.h"
#include "piscina.h"
#include "sors.h"
#include "volumen.h"
#include "constitutio.h"
#include "constitutio_acta.h"
#include "credo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VALORES    6
#define ADDITA     6
#define RECORDA    20       /* 0-7 generatoris, 8-13 additamentorum,
                             * 14-19 manus */
#define CAMPI      3
#define ABSENS     (-1000)
#define HISTORIA_MAXIMA 6000

/* quod stratum unum dicit */
nomen structura {
    s32 valores[VALORES];
    s32 vitae[RECORDA];            /* ABSENS, 0, 1 */
    s32 campi[RECORDA][CAMPI];
} Dicta;

nomen structura {
    Dicta dicta;
      b32 volita[ADDITA];
      i32 ordinatio[ADDITA];
      i32 ordinatorum;
} Editiones;

nomen structura {
    Editiones* status;             /* historia tota */
          i32  cursor;
          i32  finis;
} Cauda;

nomen structura {
    Cauda manus;
    Cauda progressus;
    Dicta generator;
    Dicta additamenta[ADDITA];
      b32 adsunt[ADDITA];
} Exemplar;

nomen structura {
    s32 valores[VALORES];
    s32 vitae[RECORDA];
    s32 campi[RECORDA][CAMPI];
    i32 ordo[ADDITA];
    i32 numerus;
    b32 activa[ADDITA];
} Soluta;

hic_manens constans character* constans TITULI[ADDITA] = {
    "abies", "betula", "corylus", "daphne", "erica", "fagus"
};
/* fagus betulam postulat, abies daphnen */
hic_manens constans s32 POSTULATA[ADDITA] = { 3, -1, -1, -1, -1, 1 };
hic_manens constans character* constans VALORUM[VALORES] = {
    "mundus.v0", "mundus.v1", "mundus.v2", "mundus.v3", "mundus.v4",
    "mundus.dies"
};
hic_manens constans character* constans CAMPORUM[CAMPI] = {
    "altum", "latum", "patens"
};

interior chorda
_c (
    constans character* s)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)s;
    c.mensura  = (i32)strlen(s);
    redde c;
}

interior constans character*
_id (
    i32 r)
{
    hic_manens character  textus[RECORDA][LXIV];
               character* t;

    t = textus[r];
    si (r < 8)
    {
        sprintf(t, "mundus:regula:%u", (insignatus integer)r);
    }
    alioquin si (r < 14)
    {
        sprintf(t, "%s.res", TITULI[r - 8]);
    }
    alioquin
    {
        sprintf(t, "h%u", (insignatus integer)r);
    }
    redde t;
}

interior i32
_casus (
    Sors* s,
     i32  n)
{
    redde (i32)sors_intra(s, n);
}

interior ConstitutioValor
_valor (
    s32 v)
{
    redde constitutio_valor_numerus(v);
}

interior vacuum
_dicta_vacare (
    Dicta* d)
{
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < VALORES; i++)
    {
        d->valores[i] = ABSENS;
    }
    per (i = ZEPHYRUM; i < RECORDA; i++)
    {
        d->vitae[i] = ABSENS;
        per (k = ZEPHYRUM; k < CAMPI; k++)
        {
            d->campi[i][k] = ABSENS;
        }
    }
}


/* ==================================================
 * Exemplar
 * ================================================== */

interior vacuum
_ordinem_solvere (
     constans Exemplar* x,
    constans Editiones* e,
                Soluta* s)
{
    i32 candidati[ADDITA];
    b32 positum[ADDITA];
    i32 n;
    i32 i;
    i32 k;

    n = ZEPHYRUM;
    per (i = ZEPHYRUM; i < ADDITA; i++)
    {
        positum[i] = FALSUM;
    }
    per (i = ZEPHYRUM; i < e->ordinatorum; i++)
    {
        k           = e->ordinatio[i];
        positum[k]  = VERUM;
        si (x->adsunt[k])
        {
            candidati[n++] = k;
        }
    }
    per (i = ZEPHYRUM; i < ADDITA; i++)
    {
        si (!positum[i] && x->adsunt[i])
        {
            candidati[n++] = i;
        }
        positum[i] = FALSUM;
    }
    s->numerus = ZEPHYRUM;
    dum (s->numerus < n)
    {
        per (i = ZEPHYRUM; i < n; i++)
        {
            k = candidati[i];
            si (   !positum[k] && (POSTULATA[k] < 0
                    || !x->adsunt[POSTULATA[k]]
                    || positum[POSTULATA[k]]))
            {
                frange;
            }
        }
        positum[k]             = VERUM;
        s->ordo[s->numerus++]  = k;
    }
    per (i = ZEPHYRUM; i < ADDITA; i++)
    {
        s->activa[i] = FALSUM;
    }
    per (i = ZEPHYRUM; i < n; i++)
    {
        k = s->ordo[i];
        s->activa[k] = e->volita[k] && (POSTULATA[k] < 0
            || (x->adsunt[POSTULATA[k]] && s->activa[POSTULATA[k]]));
    }
}

interior vacuum
_superponere (
            Soluta* s,
    constans Dicta* d)
{
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < VALORES; i++)
    {
        si (d->valores[i] != ABSENS)
        {
            s->valores[i] = d->valores[i];
        }
    }
    per (i = ZEPHYRUM; i < RECORDA; i++)
    {
        si (d->vitae[i] != ABSENS)
        {
            s->vitae[i] = d->vitae[i];
        }
        per (k = ZEPHYRUM; k < CAMPI; k++)
        {
            si (d->campi[i][k] != ABSENS)
            {
                s->campi[i][k] = d->campi[i][k];
            }
        }
    }
}

interior vacuum
_solvere (
     constans Exemplar* x,
    constans Editiones* manus,
    constans Editiones* progressus,
                Soluta* s)
{
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < VALORES; i++)
    {
        s->valores[i] = (s32)i;
    }
    per (i = ZEPHYRUM; i < RECORDA; i++)
    {
        s->vitae[i] = ZEPHYRUM;
        per (k = ZEPHYRUM; k < CAMPI; k++)
        {
            s->campi[i][k] = (s32)k;
        }
    }
    _ordinem_solvere(x, manus, s);
    _superponere(s, &x->generator);
    per (i = ZEPHYRUM; i < s->numerus; i++)
    {
        si (s->activa[s->ordo[i]])
        {
            _superponere(s, &x->additamenta[s->ordo[i]]);
        }
    }
    _superponere(s, &manus->dicta);
    _superponere(s, &progressus->dicta);
}


/* ==================================================
 * Tabula vera
 * ================================================== */

interior vacuum
_additamentum_instituere (
    constans Exemplar* x,
          Constitutio* t,
                  i32  p)
{
    ConstitutioAdditamentum  a;
      ConstitutioPostulatum  postulatum;
             constans Dicta* d;
                        i32  stratum;
                        i32  i;
                        i32  k;

    memset(&a, ZEPHYRUM, magnitudo(a));
    a.titulus = TITULI[p];
    si (POSTULATA[p] >= 0)
    {
        postulatum.titulus  = TITULI[POSTULATA[p]];
        postulatum.versio   = I;
        a.postulata         = &postulatum;
        a.postulatorum      = I;
    }
    CREDO_VERUM(constitutio_additamentum_instituere(t, &a, NIHIL));
    stratum  = constitutio_stratum_additamenti(t, TITULI[p], NIHIL);
    d        = &x->additamenta[p];
    per (i = ZEPHYRUM; i < VALORES; i++)
    {
        si (d->valores[i] != ABSENS)
        {
            CREDO_VERUM(constitutio_strato_valorem_ponere(t, stratum,
                VALORUM[i], _valor(d->valores[i]), NIHIL));
        }
    }
    per (i = ZEPHYRUM; i < RECORDA; i++)
    {
        si (d->vitae[i] == I)
        {
            CREDO_VERUM(constitutio_strato_recordum_addere(t, stratum,
                "mundus.res", _c(_id(i)), NIHIL) != ZEPHYRUM);
        }
        si (d->vitae[i] == ZEPHYRUM)
        {
            CREDO_VERUM(constitutio_strato_recordum_removere(t,
                stratum, "mundus.res", _c(_id(i)), NIHIL));
        }
        per (k = ZEPHYRUM; k < CAMPI; k++)
        {
            si (d->campi[i][k] != ABSENS)
            {
                CREDO_VERUM(constitutio_strato_campum_ponere(t,
                    stratum, "mundus.res", _c(_id(i)), CAMPORUM[k],
                    _valor(d->campi[i][k]), NIHIL));
            }
        }
    }
}

interior vacuum
_generatorem_ponere (
    constans Exemplar* x,
          Constitutio* t,
                  i32  r)
{
    i32 stratum;
    i32 k;

    stratum = constitutio_stratum_generatoris(t, "mundus", NIHIL);
    CREDO_VERUM(constitutio_strato_recordum_addere(t, stratum,
        "mundus.res", _c(_id(r)), NIHIL) != ZEPHYRUM);
    per (k = ZEPHYRUM; k < CAMPI; k++)
    {
        si (x->generator.campi[r][k] != ABSENS)
        {
            CREDO_VERUM(constitutio_strato_campum_ponere(t, stratum,
                "mundus.res", _c(_id(r)), CAMPORUM[k],
                _valor(x->generator.campi[r][k]), NIHIL));
        }
    }
}

/* tabula declarata; retro = additamenta ordine inverso */
interior Constitutio*
_tabulam_struere (
    constans Exemplar* x,
              Piscina* piscina,
                  b32  retro)
{
    ConstitutioDeclaratio  d[VALORES];
    ConstitutioDeclaratio  campi[CAMPI];
  ConstitutioGenusRecordi  g;
              Constitutio* t;
                character  numeri[VALORES + CAMPI][IV];
                      i32  i;

    t = constitutio_creare(piscina);
    CREDO_VERUM(constitutio_modulum_instituere(t, "mundus", I,
        NIHIL));
    memset(d, ZEPHYRUM, magnitudo(d));
    memset(campi, ZEPHYRUM, magnitudo(campi));
    memset(&g, ZEPHYRUM, magnitudo(g));
    per (i = ZEPHYRUM; i < VALORES; i++)
    {
        sprintf(numeri[i], "%u", (insignatus integer)i);
        d[i].titulus       = VALORUM[i];
        d[i].genus         = CONSTITUTIO_NUMERUS;
        d[i].praestitutum  = numeri[i];
        d[i].minimum       = "-100";
        d[i].maximum       = "100";
        d[i].progreditur   = i == VALORES - I;
    }
    per (i = ZEPHYRUM; i < CAMPI; i++)
    {
        sprintf(numeri[VALORES + i], "%u", (insignatus integer)i);
        campi[i].titulus       = CAMPORUM[i];
        campi[i].genus         = CONSTITUTIO_NUMERUS;
        campi[i].praestitutum  = numeri[VALORES + i];
        campi[i].minimum       = "-100";
        campi[i].maximum       = "100";
        campi[i].progreditur   = i == CAMPI - I;
    }
    g.titulus   = "mundus.res";
    g.campi     = campi;
    g.camporum  = CAMPI;
    CREDO_VERUM(constitutio_valores_declarare(t, "mundus", d, VALORES,
        NIHIL));
    CREDO_VERUM(constitutio_genus_declarare(t, "mundus", &g, NIHIL));
    per (i = ZEPHYRUM; i < VALORES; i++)
    {
        si (x->generator.valores[i] != ABSENS)
        {
            CREDO_VERUM(constitutio_strato_valorem_ponere(t,
                constitutio_stratum_generatoris(t, "mundus", NIHIL),
                VALORUM[i], _valor(x->generator.valores[i]), NIHIL));
        }
    }
    per (i = ZEPHYRUM; i < RECORDA; i++)
    {
        si (x->generator.vitae[i] == I)
        {
            _generatorem_ponere(x, t, i);
        }
    }
    per (i = ZEPHYRUM; i < ADDITA; i++)
    {
        i32 p;

        p = retro ? ADDITA - I - i : i;
        si (x->adsunt[p])
        {
            _additamentum_instituere(x, t, p);
        }
    }
    redde t;
}

/* loci qui discrepant */
interior i32
_conferre (
         constans Soluta* s,
    constans Constitutio* t)
{
    i32 i;
    i32 k;
    i32 r;
    i32 genus;
    i32 mali;

    mali   = ZEPHYRUM;
    genus  = constitutio_genus(t, "mundus.res", NIHIL);
    per (i = ZEPHYRUM; i < VALORES; i++)
    {
        si (constitutio_numerus(t, constitutio_ansa(t, VALORUM[i],
                CONSTITUTIO_NUMERUS, NIHIL)) != s->valores[i])
        {
            mali++;
        }
    }
    per (i = ZEPHYRUM; i < RECORDA; i++)
    {
        r = constitutio_recordum(t, _c(_id(i)));
        si ((s32)constitutio_recordum_vivit(t, r) != s->vitae[i])
        {
            mali++;
        }
        per (k = ZEPHYRUM; r && k < CAMPI; k++)
        {
            si (constitutio_numerus(t, constitutio_campi_ansa(t, r,
                    constitutio_campus(t, genus, CAMPORUM[k],
                    CONSTITUTIO_NUMERUS, NIHIL))) != s->campi[i][k])
            {
                mali++;
            }
        }
    }
    redde mali;
}


/* ==================================================
 * Greges fortuiti: exemplar iudicat dum grex struitur
 * ================================================== */

interior b32
_postulatur (
    constans Soluta* s,
                i32  p)
{
    i32 i;

    per (i = ZEPHYRUM; i < ADDITA; i++)
    {
        si (s->activa[i] && POSTULATA[i] == (s32)p)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* operatio una in 'e' et in gregem; FALSUM si recusanda */
interior b32
_operatio_fortuita (
                 Sors* sors,
    constans Exemplar* x,
            Editiones* e,
    constans Editiones* altera,
                  b32  progressus,
      ConstitutioGrex* g)
{
       Soluta s;
    character tituli[CXXVIII];
          i32 r;
          i32 k;
          i32 i;
          i32 n;
          s32 v;
          b32 licet;

    si (progressus)
    {
        _solvere(x, altera, e, &s);
    }
    alioquin
    {
        _solvere(x, e, altera, &s);
    }
    r      = _casus(sors, RECORDA);
    /* mortua rarius: aliter plerique greges recusarentur */
    per (i = ZEPHYRUM; i < VI && !s.vitae[r]; i++)
    {
        r = _casus(sors, RECORDA);
    }
    k      = _casus(sors, CAMPI);
    v      = (s32)_casus(sors, 21) - X;
    licet  = VERUM;
    si (_casus(sors, 40) == ZEPHYRUM)
    {
        v      = 101;
        licet  = FALSUM;
    }
    n = _casus(sors, progressus ? 45 : 100);
    si (n < 20)
    {
        k = _casus(sors, VALORES);
        constitutio_grex_ponere(g, VALORUM[k], _valor(v));
        e->dicta.valores[k] = v;
        redde licet && (!progressus || k == VALORES - I);
    }
    si (n < 28)
    {
        k      = _casus(sors, VALORES);
        licet  = e->dicta.valores[k] != ABSENS;
        constitutio_grex_tollere(g, VALORUM[k]);
        e->dicta.valores[k] = ABSENS;
        redde licet;
    }
    si (n < 40)
    {
        constitutio_grex_campum_ponere(g, _c(_id(r)), CAMPORUM[k],
            _valor(v));
        e->dicta.campi[r][k] = v;
        redde licet && s.vitae[r]
            && (!progressus || k == CAMPI - I);
    }
    si (n < 45)
    {
        licet = s.vitae[r] && e->dicta.campi[r][k] != ABSENS;
        constitutio_grex_campum_tollere(g, _c(_id(r)), CAMPORUM[k]);
        e->dicta.campi[r][k] = ABSENS;
        redde licet;
    }
    si (n < 55)
    {
        constitutio_grex_recordum_addere(g, "mundus.res",
            _c(_id(r)));
        licet              = r >= 14 && e->dicta.vitae[r] == ABSENS;
        e->dicta.vitae[r]  = I;
        redde licet;
    }
    si (n < 65)
    {
        constitutio_grex_recordum_removere(g, _c(_id(r)));
        e->dicta.vitae[r] = ZEPHYRUM;
        redde s.vitae[r] != ZEPHYRUM;
    }
    si (n < 73)
    {
        constitutio_grex_recordum_restituere(g, _c(_id(r)));
        licet              = e->dicta.vitae[r] == ZEPHYRUM;
        e->dicta.vitae[r]  = r >= 14 ? I : ABSENS;
        redde licet;
    }
    i = _casus(sors, ADDITA);
    si (n < 83)
    {
        constitutio_grex_activare(g, TITULI[i]);
        licet = x->adsunt[i] && !e->volita[i] && (POSTULATA[i] < 0
            || s.activa[POSTULATA[i]]);
        e->volita[i] = VERUM;
        redde licet;
    }
    si (n < 91)
    {
        constitutio_grex_deactivare(g, TITULI[i]);
        licet = x->adsunt[i] && e->volita[i] && !_postulatur(&s, i);
        e->volita[i] = FALSUM;
        redde licet;
    }
    /* ordinatio: pars fortuita permutationis */
    e->ordinatorum    = _casus(sors, ADDITA + I);
    tituli[ZEPHYRUM]  = '\0';
    per (i = ZEPHYRUM; i < e->ordinatorum; i++)
    {
        b32 iam;

        fac
        {
            r    = _casus(sors, ADDITA);
            iam  = FALSUM;
            per (k = ZEPHYRUM; k < i; k++)
            {
                iam = iam || e->ordinatio[k] == r;
            }
        } dum (iam);
        e->ordinatio[i] = r;
        strcat(tituli, TITULI[r]);
        strcat(tituli, " ");
        licet = licet && x->adsunt[r];
    }
    /* v malus hic nihil refert */
    licet = licet || v == 101;
    per (i = ZEPHYRUM; i < e->ordinatorum; i++)
    {
        licet = licet && x->adsunt[e->ordinatio[i]];
    }
    constitutio_grex_ordinare(g, tituli);
    _solvere(x, e, altera, &s);
    per (i = I; licet && i < e->ordinatorum; i++)
    {
        i32 prior;
        i32 post;

        prior  = ZEPHYRUM;
        post   = ZEPHYRUM;
        per (k = ZEPHYRUM; k < s.numerus; k++)
        {
            si (s.ordo[k] == e->ordinatio[i - I])
            {
                prior = k;
            }
            si (s.ordo[k] == e->ordinatio[i])
            {
                post = k;
            }
        }
        licet = prior < post;
    }
    redde licet;
}

nomen structura {
    i32 accepti;
    i32 recusati;
    i32 revocati;
    i32 refecti;
    i32 additamentorum;
    i32 aperturae;
} Numeri;

interior vacuum
_cursus (
    CredoContextus* c,
               i64  semen,
               i32  graduum,
               b32  cum_actis,
            Numeri* numeri)
{
    ConstitutioActaOptiones  optiones;
          ConstitutioAuctor  auctor;
            ConstitutioActa* acta[III];
            ConstitutioActa* altera;
            ConstitutioActa* alia;
            ConstitutioGrex* g;
           ConstitutioCausa  causa;
                Constitutio* t;
                Constitutio* u;
                    Volumen* volumina[III];
                    Piscina* piscina;
                    Piscina* scheda;
                   Exemplar* x;
                  Editiones  nova;
                      Cauda* cauda;
                      Cauda* contra;
                     Soluta  soluta;
                       Sors  sors;
         ConstitutioMutatio  m;
                        s32  umbra[VALORES + RECORDA];
                        i32  gradus;
                        i32  n;
                        i32  i;
                        i32  k;
                        i32  p;
                        b32  licet;
                        b32  factum;

    piscina = c->piscina;
    scheda = piscina_generare_dynamicum("fortuita", 64000);
    x = (Exemplar*)piscina_allocare(piscina, magnitudo(Exemplar));
    memset(x, ZEPHYRUM, magnitudo(Exemplar));
    x->manus.status = (Editiones*)calloc(HISTORIA_MAXIMA,
        magnitudo(Editiones));
    x->progressus.status = (Editiones*)calloc(HISTORIA_MAXIMA,
        magnitudo(Editiones));
    CREDO_NECESSE(x->manus.status && x->progressus.status);
    _dicta_vacare(&x->manus.status[ZEPHYRUM].dicta);
    _dicta_vacare(&x->progressus.status[ZEPHYRUM].dicta);
    _dicta_vacare(&x->generator);
    sors_seminare(&sors, semen, I);

    /* additamenta: dicta fixa sed fortuita */
    per (p = ZEPHYRUM; p < ADDITA; p++)
    {
        _dicta_vacare(&x->additamenta[p]);
        per (i = ZEPHYRUM; i < VALORES; i++)
        {
            si (_casus(&sors, II))
            {
                x->additamenta[p].valores[i] = (s32)(p * X + i);
            }
        }
        per (i = ZEPHYRUM; i < 8; i++)
        {
            si (_casus(&sors, V) == ZEPHYRUM)
            {
                x->additamenta[p].vitae[i] = ZEPHYRUM;
            }
            k                              = _casus(&sors, CAMPI);
            x->additamenta[p].campi[i][k]  = (s32)(p * X + k);
        }
        x->additamenta[p].vitae[8 + p]  = I;
        x->adsunt[p]                    = _casus(&sors, II) != ZEPHYRUM;
    }
    x->generator.valores[I] = 77;

    t = _tabulam_struere(x, piscina, FALSUM);
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.intervallum  = XIII;
    acta[I]               = NIHIL;
    acta[II]              = NIHIL;
    si (cum_actis)
    {
        volumina[I]   = volumen_temporarium(piscina, "fortuita-manus");
        volumina[II]  = volumen_temporarium(piscina, "fortuita-prog");
        CREDO_NECESSE(volumina[I] && volumina[II]);
        per (i = I; i <= II; i++)
        {
            acta[i] = constitutio_acta_aperire(t, i, volumina[i],
                &optiones, piscina, &causa);
            CREDO_NECESSE_NON_NIHIL(acta[i]);
        }
    }

    /* umbra: quod lector novit qui nuntios solos audit */
    dum (constitutio_mutatio_proxima(t, &m))
    {
        ;
    }
    per (i = ZEPHYRUM; i < VALORES + RECORDA; i++)
    {
        umbra[i] = i < VALORES ? constitutio_numerus(t,
            constitutio_ansa(t, VALORUM[i], CONSTITUTIO_NULLUM, NIHIL))
            : (s32)constitutio_recordum_vivit(t, constitutio_recordum(
                t, _c(_id(i - VALORES))));
    }

    per (gradus = ZEPHYRUM; gradus < graduum; gradus++)
    {
        piscina_vacare(scheda);
        n = _casus(&sors, 100);
        k = _casus(&sors, IV) == ZEPHYRUM ? CONSTITUTIO_PROGRESSUS
                                          : CONSTITUTIO_MANUS;
        cauda   = k == CONSTITUTIO_MANUS ? &x->manus : &x->progressus;
        contra  = k == CONSTITUTIO_MANUS ? &x->progressus : &x->manus;
        si (n < 58 || (!cum_actis && n < 85))
        {
            auctor.auctor = _c("sors");
            auctor.additamentum = _c("");
            auctor.tempus = (s64)gradus;
            g = constitutio_gregem_incipere(t, k, &auctor, scheda);
            nova = cauda->status[cauda->cursor];
            licet = VERUM;
            n      = _casus(&sors, III) == ZEPHYRUM
                   ? I + _casus(&sors, IV) : I;
            per (i = ZEPHYRUM; licet && i < n; i++)
            {
                licet = _operatio_fortuita(&sors, x, &nova,
                    &contra->status[contra->cursor],
                    k == CONSTITUTIO_PROGRESSUS, g);
            }
            factum = constitutio_gregem_committere(g, &causa);
            si (factum != licet)
            {
                printf("semen %u gradus %u: exemplar %u, tabula %u (%s)"
                    "\n", (insignatus integer)semen,
                    (insignatus integer)gradus,
                    (insignatus integer)licet,
                    (insignatus integer)factum,
                    factum ? "" : causa.textus);
            }
            CREDO_NECESSE(factum == licet);
            si (factum)
            {
                numeri->accepti++;
                CREDO_NECESSE(cauda->cursor + I < HISTORIA_MAXIMA);
                cauda->cursor++;
                cauda->status[cauda->cursor]  = nova;
                cauda->finis                  = cauda->cursor;
            }
            alioquin
            {
                numeri->recusati++;
            }
        }
        alioquin si (n < 72 && cum_actis)
        {
            factum = constitutio_acta_revocare(acta[k]);
            CREDO_NECESSE(factum == (cauda->cursor > ZEPHYRUM));
            si (factum)
            {
                cauda->cursor--;
                numeri->revocati++;
            }
        }
        alioquin si (n < 85 && cum_actis)
        {
            factum = constitutio_acta_reficere(acta[k]);
            CREDO_NECESSE(factum == (cauda->cursor < cauda->finis));
            si (factum)
            {
                cauda->cursor++;
                numeri->refecti++;
            }
        }
        alioquin si (n < 92)
        {
            p = _casus(&sors, ADDITA);
            si (x->adsunt[p])
            {
                CREDO_NECESSE(constitutio_additamentum_removere(t,
                    TITULI[p], &causa));
                x->adsunt[p] = FALSUM;
            }
            alioquin
            {
                x->adsunt[p] = VERUM;
                _additamentum_instituere(x, t, p);
            }
            numeri->additamentorum++;
        }
        alioquin
        {
            p = _casus(&sors, 8);
            si (x->generator.vitae[p] == I)
            {
                constitutio_strati_recordum_oblivisci(t,
                    constitutio_stratum_generatoris(t, "mundus",
                    NIHIL), _c(_id(p)));
                x->generator.vitae[p] = ABSENS;
                per (i = ZEPHYRUM; i < CAMPI; i++)
                {
                    x->generator.campi[p][i] = ABSENS;
                }
            }
            alioquin
            {
                x->generator.vitae[p]            = I;
                x->generator.campi[p][ZEPHYRUM]  = (s32)(gradus % 90);
                _generatorem_ponere(x, t, p);
            }
        }

        _solvere(x, &x->manus.status[x->manus.cursor],
            &x->progressus.status[x->progressus.cursor], &soluta);
        n = _conferre(&soluta, t);
        si (n)
        {
            printf("semen %u gradus %u: %u loci discrepant\n",
                (insignatus integer)semen, (insignatus integer)gradus,
                (insignatus integer)n);
        }
        CREDO_NECESSE(n == ZEPHYRUM);
        dum (constitutio_mutatio_proxima(t, &m))
        {
            per (i = ZEPHYRUM; i < VALORES + RECORDA; i++)
            {
                si (   i < VALORES && m.ansa == constitutio_ansa(t,
                        VALORUM[i], CONSTITUTIO_NULLUM, NIHIL))
                {
                    umbra[i] = constitutio_numerus(t, m.ansa);
                }
                si (   i        >= VALORES && m.recordum
                    && m.campus == ZEPHYRUM
                    && m.recordum == constitutio_recordum(t,
                        _c(_id(i - VALORES))))
                {
                    umbra[i] = m.genus == CONSTITUTIO_RECORDUM_NATUM;
                }
            }
        }
        CREDO_NECESSE(memcmp(umbra, soluta.valores,
            magnitudo(soluta.valores)) == ZEPHYRUM);
        CREDO_NECESSE(memcmp(umbra + VALORES, soluta.vitae,
            magnitudo(soluta.vitae)) == ZEPHYRUM);
        CREDO_NECESSE(constitutio_probare(t, &causa));

        si (cum_actis && gradus % 150 == 149)
        {
            CREDO_VERUM(constitutio_acta_probare(acta[I], &causa));
            CREDO_VERUM(constitutio_acta_probare(acta[II], &causa));
            u = _tabulam_struere(x, scheda, VERUM);
            altera = constitutio_acta_aperire(u, I, volumina[I],
                &optiones, scheda, &causa);
            alia = constitutio_acta_aperire(u, II, volumina[II],
                &optiones, scheda, &causa);
            CREDO_NECESSE(altera && alia);
            CREDO_CHORDA_AEQUALIS(constitutio_tabulam_scribere(u,
                scheda), constitutio_tabulam_scribere(t, scheda));
            CREDO_AEQUALIS_I32(xar_numerus(constitutio_acta_suspensa(
                altera, scheda)), ZEPHYRUM);
            constitutio_acta_claudere(altera);
            constitutio_acta_claudere(alia);
            constitutio_destruere(u);
            numeri->aperturae++;
        }
    }

    per (i = I; cum_actis && i <= II; i++)
    {
        constitutio_acta_claudere(acta[i]);
        volumen_claudere(volumina[i]);
    }
    constitutio_destruere(t);
    free(x->manus.status);
    free(x->progressus.status);
    piscina_destruere(scheda);
}

interior vacuum
_narrare (
    constans Numeri* n)
{
    printf("accepti %u, recusati %u, revocati %u, refecti %u, "
        "additamenta %u, aperturae %u\n",
        (insignatus integer)n->accepti,
        (insignatus integer)n->recusati,
        (insignatus integer)n->revocati,
        (insignatus integer)n->refecti,
        (insignatus integer)n->additamentorum,
        (insignatus integer)n->aperturae);
}

interior vacuum
_sectio_cum_actis (
    CredoContextus* c)
{
    Numeri n;
       i64 semen;

    memset(&n, ZEPHYRUM, magnitudo(n));
    per (semen = I; semen <= X; semen++)
    {
        _cursus(c, semen, 2000, VERUM, &n);
    }
    _narrare(&n);
    CREDO_MAIOR_I32(n.accepti, M);
    CREDO_MAIOR_I32(n.recusati, D);
    CREDO_MAIOR_I32(n.revocati, M);
}

interior vacuum
_sectio_in_memoria (
    CredoContextus* c)
{
    Numeri n;
       i64 semen;

    memset(&n, ZEPHYRUM, magnitudo(n));
    per (semen = 101; semen <= 104; semen++)
    {
        _cursus(c, semen, 3000, FALSUM, &n);
    }
    _narrare(&n);
    CREDO_MAIOR_I32(n.accepti, M);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "cum_actis", _sectio_cum_actis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "in_memoria", _sectio_in_memoria, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("constitutio_fortuita", SECTIONES);
}
