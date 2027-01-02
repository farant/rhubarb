/* heros_descriptio.c - vide heros_descriptio.h */

#include "heros_descriptio.h"
#include "filum.h"
#include "heros.h"
#include "heros_formae.h"
#include "heros_motus.h"
#include "heros_otia.h"
#include "heros_partes.h"
#include "heros_vestiarium.h"
#include "incola_fabrica.h"
#include "internamentum.h"
#include "stml.h"
#include "xar.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PARTES_MAXIMAE     XXXII
#define PICTURAE_MAXIMAE   XXXII
#define TINCTURAE_MAXIMAE  XVI
#define GRADUS_MAXIMI      IV       /* "ex" intra "ex" */
#define GESTUS_MAXIMI      LXIV
#define NOTAE_MAXIMAE      CC
#define OTIA_MAXIMA        XVI
#define ERRORIS_MENSURA    CC

/* tinctura: differentia coloris quae adhuc eadem habetur */
#define TINCTURAE_LIMES    0.22f

nomen enumeratio {
    MODUS_SIMPLEX = ZEPHYRUM,
    MODUS_GRANUM,
    MODUS_PILI,
    MODUS_LANA,
    MODUS_TESSELLATA,
    MODUS_STRIATA,
    MODUS_MACULAE,
    MODI
} PicturaeModus;

nomen structura {
    chorda titulus;
       i32 modus;
       f32 color[III];          /* 0 .. 255 */
       f32 alter[III];
       i32 modulus;          /* texella */
       f32 pars;
       i32 semen;
} Pictura;

nomen structura {
    f32 ex[III];
    f32 ad[III];
} Tinctura;

nomen structura {
    Tinctura t[TINCTURAE_MAXIMAE];
         i32 numerus;
} Tincturae;

/* pars figurae: parata aut hic scripta */
nomen structura {
                 chorda  locus;
     constans HerosPars* pars;
    constans HerosGenus* genus;
     constans StmlNodus* forma;
              Tincturae  tincturae;
} ParsFigurae;

nomen structura {
              Piscina* piscina;
            HerosFons  fons;
               vacuum* ctx;
    HerosProportiones  proportiones;
          ParsFigurae  partes[PARTES_MAXIMAE];
                  i32  partium;
              Pictura  picturae[PICTURAE_MAXIMAE];
                  i32  picturarum;
            Tincturae  tincturae;
           HerosMores  mores;
          HerosGestus  gestus[GESTUS_MAXIMI];
                  i32  gestuum;
           HerosOtium  otia[OTIA_MAXIMA];
                  i32  otiorum;
                  b32  fractum;
            character  error[ERRORIS_MENSURA];
                  i32  linea;
} Lector;

/* quo pictor tinctus utitur */
nomen structura {
    constans HerosGenus* genus;
     constans Tincturae* propriae;
     constans Tincturae* communes;
} Tinctor;


/* ==================================================
 * Recusatio
 * ================================================== */

interior vacuum
_appone (
       Lector* l,
  constans i8* octeti,
          i32  mensura)
{
    i32 n = (i32)strlen(l->error);
    i32 k;

    per (k = ZEPHYRUM; k < mensura && n + I < ERRORIS_MENSURA; k++)
    {
        l->error[n++] = (character)octeti[k];
    }
    l->error[n] = '\0';
}

/* "ante 'quid' post"; @quid NIHIL licet */
interior b32
_recusare (
                Lector* l,
                   i32  linea,
    constans character* ante,
       constans chorda* quid,
    constans character* post)
{
    si (l->fractum)
    {
        redde FALSUM;
    }
    l->fractum          = VERUM;
    l->linea            = linea;
    l->error[ZEPHYRUM]  = '\0';
    _appone(l, (constans i8*)ante, (i32)strlen(ante));
    si (quid)
    {
        _appone(l, quid->datum, quid->mensura);
    }
    _appone(l, (constans i8*)post, (i32)strlen(post));
    redde FALSUM;
}

interior b32
_recusare_attributum (
                 Lector* l,
     constans StmlNodus* nodus,
     constans character* titulus,
     constans character* quid)
{
    si (!l->fractum)
    {
        (vacuum)_recusare(l, nodus->linea, "<", nodus->titulus,
            "> attribute '");
        _appone(l, (constans i8*)titulus, (i32)strlen(titulus));
        _appone(l, (constans i8*)"' ", II);
        _appone(l, (constans i8*)quid, (i32)strlen(quid));
    }
    redde FALSUM;
}


/* ==================================================
 * Valores
 * ================================================== */

interior b32
_est (
       constans chorda* titulus,
    constans character* literae)
{
    redde titulus && chorda_aequalis_literis(*titulus, literae);
}

interior b32
_spatium (
    i8 c)
{
    redde c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

/* ordines commatibus divisi, in quoque @columnae numeri. Redde:
 * numerus ordinum; 0 si male scripti aut plures quam @maximum */
interior i32
_tabula (
    constans chorda* valor,
                i32  columnae,
                i32  maximum,
                f32* exitus)
{
    i32 k        = ZEPHYRUM;
    i32 ordo     = ZEPHYRUM;
    i32 columna  = ZEPHYRUM;

    dum (VERUM)
    {
        i32 initium;
        f64 x;

        dum (k < valor->mensura && _spatium(valor->datum[k]))
        {
            k++;
        }
        si (k >= valor->mensura || valor->datum[k] == ',')
        {
            si (columna != columnae)
            {
                redde ZEPHYRUM;
            }
            ordo++;
            columna = ZEPHYRUM;
            si (k >= valor->mensura)
            {
                redde ordo;
            }
            k++;
            perge;
        }
        initium = k;
        dum (   k < valor->mensura && !_spatium(valor->datum[k])
             && valor->datum[k] != ',')
        {
            k++;
        }
        si (   ordo >= maximum || columna >= columnae
            || !chorda_ut_f64(chorda_sectio(*valor, initium, k), &x)
            || !(x > -1000000.0 && x < 1000000.0))
        {
            redde ZEPHYRUM;
        }
        exitus[ordo * columnae + columna] = (f32)x;
        columna++;
    }
}

/* attributum @columnae numerorum; absens: @exitus manet, nisi
 * @requisitum */
interior b32
_numeri (
                 Lector* l,
     constans StmlNodus* nodus,
     constans character* titulus,
                    i32  columnae,
                    b32  requisitum,
     constans character* quid,
                    f32* exitus)
{
    constans chorda* valor = stml_attributum_capere(nodus, titulus);

    si (!valor)
    {
        redde requisitum ? _recusare_attributum(l, nodus, titulus,
            "is required") : VERUM;
    }
    redde _tabula(valor, columnae, I, exitus) == I ? VERUM
        : _recusare_attributum(l, nodus, titulus, quid);
}

interior s32
_digitus (
    i8 c)
{
    redde c >= '0' && c <= '9' ? (s32)c - '0'
        : c >= 'a' && c <= 'f' ? (s32)c - 'a' + X
        : c >= 'A' && c <= 'F' ? (s32)c - 'A' + X : -I;
}

/* "#rgb" aut "#rrggbb", 0 .. 255 */
interior b32
_color (
                 Lector* l,
     constans StmlNodus* nodus,
     constans character* titulus,
                    b32  requisitum,
                    f32* exitus)
{
    constans chorda* v = stml_attributum_capere(nodus, titulus);
                i32  k;

    si (!v)
    {
        redde requisitum ? _recusare_attributum(l, nodus, titulus,
            "is required") : VERUM;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        s32 a = -I;
        s32 b = -I;

        si (v->mensura == IV && v->datum[ZEPHYRUM] == '#')
        {
            a = _digitus(v->datum[I + k]);
            b = a;
        }
        alioquin si (v->mensura == VII && v->datum[ZEPHYRUM] == '#')
        {
            a = _digitus(v->datum[I + k * II]);
            b = _digitus(v->datum[II + k * II]);
        }
        si (a < ZEPHYRUM || b < ZEPHYRUM)
        {
            redde _recusare_attributum(l, nodus, titulus,
                "needs a color like #c86432");
        }
        exitus[k] = (f32)(a * (s32)XVI + b);
    }
    redde VERUM;
}

interior b32
_licita (
                          Lector* l,
              constans StmlNodus* nodus,
    constans character* constans* licita)
{
    i32 n = nodus->attributa ? xar_numerus(nodus->attributa) : ZEPHYRUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < n; k++)
    {
        constans StmlAttributum* a = (constans StmlAttributum*)
            xar_obtinere(nodus->attributa, k);

        per (j = ZEPHYRUM; licita[j] && !_est(a->titulus, licita[j]);
            j++)
        {
        }
        si (!licita[j])
        {
            redde _recusare(l, nodus->linea, "unknown attribute '",
                a->titulus, "'");
        }
    }
    redde VERUM;
}

interior constans StmlNodus*
_liber (
    constans StmlNodus* nodus,
                   i32  k)
{
    redde *(StmlNodus**)xar_obtinere(nodus->liberi, k);
}

interior i32
_liberorum (
    constans StmlNodus* nodus)
{
    redde nodus->liberi ? xar_numerus(nodus->liberi) : ZEPHYRUM;
}


/* ==================================================
 * Pictores
 * ================================================== */

interior vacuum
_maculas_pingere (
             constans Pictura* p,
      constans IncolaTexellum* t,
                           i8* rgb,
                          f32  lux)
{
    s32 m = (s32)p->modulus;
    s32 a = (t->x + 4096 * m) / m;
    s32 b = (t->y + 4096 * m) / m;
    s32 i;
    s32 j;

    per (i = a - I; i <= a + I; i++)
    {
        per (j = b - I; j <= b + I; j++)
        {
            f32 cx = ((f32)i + 0.25f + 0.5f * (f32)heros_sors(i, j,
                p->semen) / 255.0f) * (f32)m;
            f32 cy = ((f32)j + 0.25f + 0.5f * (f32)heros_sors(i, j,
                p->semen + I) / 255.0f) * (f32)m;
            f32 r = (0.18f + 0.22f * (f32)heros_sors(i, j, p->semen
                + II) / 255.0f) * (f32)m;
            f32 dx = (f32)(t->x + 4096 * m) + 0.5f - cx;
            f32 dy = (f32)(t->y + 4096 * m) + 0.5f - cy;

            si (   (f32)heros_sors(i, j, p->semen + III) < p->pars
                * 256.0f && dx * dx + dy * dy < r * r)
            {
                heros_tingere(rgb, p->alter[ZEPHYRUM], p->alter[I],
                    p->alter[II], lux);
                redde;
            }
        }
    }
    heros_tingere(rgb, p->color[ZEPHYRUM], p->color[I], p->color[II],
        lux);
}

/* formae hic scriptae: @genus index picturae */
interior vacuum
_pingere (
              constans vacuum* ctx,
                          i32  genus,
      constans IncolaTexellum* t,
                           i8* rgb)
{
    constans Pictura* p    = (constans Pictura*)ctx + genus;
                 i32  x    = (i32)(t->x + 4096 * (s32)p->modulus);
                 i32  y    = (i32)(t->y + 4096 * (s32)p->modulus);
                 f32  lux  = heros_granum(t->x, t->y, p->semen);
                 f32  m    = 0.0f;       /* quantum alterius coloris */

    commutatio (p->modus)
    {
        casus MODUS_SIMPLEX:
            lux = 1.0f;
            frange;
        casus MODUS_PILI:
            lux = 1.0f + (heros_pili(t->x, t->y, p->semen) - 1.0f)
                * 0.75f;
            frange;
        casus MODUS_LANA:
        {
            i32 c = x % VI;
            i32 o = (y + (c < III ? II - c : c - III)) % IV;

            lux *= (o == ZEPHYRUM ? 0.62f : o == I ? 1.20f : 1.0f)
                * (c == ZEPHYRUM ? 0.72f : 1.0f);
            frange;
        }
        casus MODUS_TESSELLATA:
            m = 0.5f * (f32)((x / p->modulus) % II) + 0.5f
                * (f32)((y / p->modulus) % II);
            frange;
        casus MODUS_STRIATA:
            m = (f32)((y / p->modulus) % II);
            frange;
        casus MODUS_MACULAE:
            _maculas_pingere(p, t, rgb, lux);
            redde;
        ordinarius:   /* MODUS_GRANUM */
            frange;
    }
    heros_tingere(rgb, p->color[ZEPHYRUM] + (p->alter[ZEPHYRUM]
        - p->color[ZEPHYRUM]) * m, p->color[I] + (p->alter[I]
            - p->color[I]) * m, p->color[II] + (p->alter[II]
                - p->color[II]) * m, lux);
}

interior f32
_lux (
    constans f32* c)
{
    redde 0.30f * c[ZEPHYRUM] + 0.59f * c[I] + 0.11f * c[II] + 1.0f;
}

/* quantum @c ab @e distet: color ipse, deinde lux si valde alia est */
interior f32
_differentia (
    constans f32* c,
    constans f32* e)
{
    f32 sc     = c[ZEPHYRUM] + c[I] + c[II] + 3.0f;
    f32 se     = e[ZEPHYRUM] + e[I] + e[II] + 3.0f;
    f32 ratio  = (f32)fabs(log((f64)(_lux(c) / _lux(e))));
    f32 d      = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        d += (f32)fabs((f64)(c[k] / sc - e[k] / se));
    }
    redde d + (ratio > 0.45f ? (ratio - 0.45f) * 0.4f : 0.0f);
}

/* pictor partis paratae, coloribus mutatis: umbrae manent */
interior vacuum
_tinctum_pingere (
              constans vacuum* ctx,
                          i32  genus,
      constans IncolaTexellum* t,
                           i8* rgb)
{
      constans Tinctor* q       = (constans Tinctor*)ctx;
     constans Tinctura* optima  = NIHIL;
                   f32  minima  = TINCTURAE_LIMES;
                   f32  c[III];
                   i32  k;
                   i32  j;

    q->genus->pictor(NIHIL, genus, t, rgb);
    per (k = ZEPHYRUM; k < III; k++)
    {
        c[k] = (f32)rgb[k];
    }
    per (j = ZEPHYRUM; j < II; j++)
    {
        constans Tincturae* s = j ? q->communes : q->propriae;

        per (k = ZEPHYRUM; k < s->numerus; k++)
        {
            f32 d = _differentia(c, s->t[k].ex);

            si (d < minima)
            {
                minima = d;
                optima = &s->t[k];
            }
        }
    }
    si (optima)
    {
        heros_tingere(rgb, optima->ad[ZEPHYRUM], optima->ad[I],
            optima->ad[II], _lux(c) / _lux(optima->ex));
    }
}


/* ==================================================
 * Lectio
 * ================================================== */

interior b32
_tincturam_legere (
                 Lector* l,
     constans StmlNodus* nodus,
              Tincturae* t)
{
    hic_manens constans character* constans LICITA[] = {
        "ex", "ad", NIHIL
    };

    si (!_licita(l, nodus, LICITA))
    {
        redde FALSUM;
    }
    si (t->numerus >= TINCTURAE_MAXIMAE)
    {
        redde _recusare(l, nodus->linea, "too many <tinctura>", NIHIL,
            "");
    }
    redde _color(l, nodus, "ex", VERUM, t->t[t->numerus].ex) && _color(
        l, nodus, "ad", VERUM, t->t[t->numerus].ad) && ++t->numerus;
}

interior b32
_corpus_legere (
                 Lector* l,
     constans StmlNodus* nodus)
{
    hic_manens constans character* constans MENSURAE[] = {
        "statura", "crura", "bracchia", "truncus", "umeri", "coxae",
        "ambitus", "membra", "caput", "manus", "pedes", "cauda",
        "caudae_ambitus", NIHIL
    };
    f32 v[XX];
    i32 k;

    si (!_licita(l, nodus, MENSURAE))
    {
        redde FALSUM;
    }
    memcpy(v, &l->proportiones, magnitudo(l->proportiones));
    per (k = ZEPHYRUM; MENSURAE[k]; k++)
    {
        si (!_numeri(l, nodus, MENSURAE[k], I, FALSUM,
            "needs 1 number (1 = the common body)", &v[k]))
        {
            redde FALSUM;
        }
        si (!(   v[k] >= HEROS_PROPORTIO_MINIMA
              && v[k] <= HEROS_PROPORTIO_MAXIMA))
        {
            redde _recusare_attributum(l, nodus, MENSURAE[k],
                "must be from 0.25 to 4");
        }
    }
    memcpy(&l->proportiones, v, magnitudo(l->proportiones));
    redde VERUM;
}

/* locus partis: prior expulsa, aut in fine. NIHIL: nimis multae */
interior ParsFigurae*
_locum_parare (
     Lector* l,
     chorda  locus)
{
    ParsFigurae* p;
            i32  k;

    per (k = ZEPHYRUM; k < l->partium && !chorda_aequalis(
        l->partes[k].locus, locus); k++)
    {
    }
    si (k >= PARTES_MAXIMAE)
    {
        redde NIHIL;
    }
    si (k == l->partium)
    {
        l->partium++;
    }
    p = &l->partes[k];
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->locus = locus;
    redde p;
}

interior b32
_partem_legere (
                 Lector* l,
     constans StmlNodus* nodus)
{
    hic_manens constans character* constans LICITA[] = {
        "genus", NIHIL
    };
        constans chorda* v = stml_attributum_capere(nodus, "genus");
    constans HerosGenus* genus = NIHIL;
     constans HerosPars* pars;
            ParsFigurae* p;
                    i32  k;

    si (!_licita(l, nodus, LICITA))
    {
        redde FALSUM;
    }
    si (!v)
    {
        redde _recusare_attributum(l, nodus, "genus", "is required");
    }
    pars = heros_partem_invenire((constans character*)v->datum,
        v->mensura, &genus);
    si (!pars)
    {
        redde _recusare(l, nodus->linea, "there is no part '", v, "'");
    }
    /* tunica vestis est: altera alteram expellit */
    p = _locum_parare(l, chorda_ex_literis(strcmp(pars->titulus,
        "tunica") ? pars->titulus : "vestis", l->piscina));
    si (!p)
    {
        redde _recusare(l, nodus->linea, "too many parts", NIHIL, "");
    }
    p->pars   = pars;
    p->genus  = genus;
    per (k = ZEPHYRUM; k < _liberorum(nodus); k++)
    {
        constans StmlNodus* n = _liber(nodus, k);

        si (n->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (!_est(n->titulus, "tinctura"))
        {
            redde _recusare(l, n->linea, "<", n->titulus,
                "> cannot stand in <pars>");
        }
        si (!_tincturam_legere(l, n, &p->tincturae))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_picturam_legere (
                 Lector* l,
     constans StmlNodus* nodus)
{
    hic_manens constans character* constans LICITA[] = {
        "titulus", "modus", "color", "alter", "magnitudo", "pars",
        "semen", NIHIL
    };
    hic_manens constans character* constans TITULI[MODI] = {
        "simplex", "granum", "pili", "lana", "tessellata", "striata",
        "maculae"
    };
    constans chorda* titulus = stml_attributum_capere(nodus, "titulus");
    constans chorda* modus = stml_attributum_capere(nodus, "modus");
            Pictura* p;
                f32  m      = 4.0f;
                f32  semen  = 7.0f;
                i32  k;

    si (!_licita(l, nodus, LICITA))
    {
        redde FALSUM;
    }
    si (!titulus || !titulus->mensura)
    {
        redde _recusare_attributum(l, nodus, "titulus", "is required");
    }
    per (k = ZEPHYRUM; k < l->picturarum && !chorda_aequalis(
        l->picturae[k].titulus, *titulus); k++)
    {
    }
    si (k >= PICTURAE_MAXIMAE)
    {
        redde _recusare(l, nodus->linea, "too many <pictura>", NIHIL,
            "");
    }
    p = &l->picturae[k];
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->titulus  = *titulus;
    p->modus    = (i32)MODUS_GRANUM;
    p->pars     = 0.5f;
    si (modus)
    {
        per (p->modus = ZEPHYRUM; p->modus < (i32)MODI && !_est(modus,
            TITULI[p->modus]); p->modus++)
        {
        }
        si (p->modus == (i32)MODI)
        {
            redde _recusare(l, nodus->linea, "unknown paint mode '",
                modus, "'");
        }
    }
    si (!_color(l, nodus, "color", VERUM, p->color))
    {
        redde FALSUM;
    }
    memcpy(p->alter, p->color, magnitudo(p->alter));
    si (   !_color(l, nodus, "alter", FALSUM, p->alter)
        || !_numeri(l, nodus, "magnitudo", I, FALSUM, "needs 1 number",
            &m) || !_numeri(l, nodus, "pars", I, FALSUM,
                "needs 1 number", &p->pars)
        || !_numeri(l, nodus, "semen", I, FALSUM, "needs 1 number",
            &semen))
    {
        redde FALSUM;
    }
    si (!(m >= 1.0f && m <= 64.0f))
    {
        redde _recusare_attributum(l, nodus, "magnitudo",
            "must be from 1 to 64");
    }
    si (!(semen >= 0.0f))
    {
        redde _recusare_attributum(l, nodus, "semen",
            "must not be negative");
    }
    p->modulus  = (i32)m;
    p->semen    = (i32)semen;
    si (k == l->picturarum)
    {
        l->picturarum++;
    }
    redde VERUM;
}

interior b32
_mores_legere (
                 Lector* l,
     constans StmlNodus* nodus)
{
    hic_manens constans character* constans LICITA[] = {
        "saltus", "pondus", "furtum", "agitatio", "inclinatio", "cauda",
        "cuspis", "vibratio", NIHIL
    };
    hic_manens constans f32 MAXIMA[] = {
        1.0f, 1.0f, 1.0f, 2.0f, 30.0f, 120.0f, 120.0f, 45.0f
    };
    f32* v[VIII];
    i32  k;

    v[ZEPHYRUM]  = &l->mores.saltus;
    v[I]         = &l->mores.pondus;
    v[II]        = &l->mores.furtum;
    v[III]       = &l->mores.agitatio;
    v[IV]        = &l->mores.inclinatio;
    v[V]         = &l->mores.cauda;
    v[VI]        = &l->mores.cuspis;
    v[VII]       = &l->mores.vibratio;
    si (!_licita(l, nodus, LICITA))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        /* gradus et in contrarium flecti possunt */
        f32 minimum = k >= IV && k < VII ? -MAXIMA[k] : 0.0f;

        si (!_numeri(l, nodus, LICITA[k], I, FALSUM, "needs 1 number",
            v[k]))
        {
            redde FALSUM;
        }
        si (!(*v[k] >= minimum && *v[k] <= MAXIMA[k]))
        {
            character causa[LXIV];

            sprintf(causa, "must be from %.0f to %.0f", (f64)minimum,
                (f64)MAXIMA[k]);
            redde _recusare_attributum(l, nodus, LICITA[k], causa);
        }
    }
    redde VERUM;
}

/* notae partes contiguas et tempora crescentia habere debent
 * (heros_mores.h) */
interior constans HerosNota*
_notas_legere (
                 Lector* l,
     constans StmlNodus* nodus,
                    f32  duratio)
{
    hic_manens constans character* constans NOTAE[] = {
        "tempus", "pars", "v", NIHIL
    };
    HerosNota* notae;
          i32  n = ZEPHYRUM;
          i32  k;

    notae = (HerosNota*)piscina_allocare_ordinatum(l->piscina,
        (memoriae_index)(NOTAE_MAXIMAE + I) * magnitudo(HerosNota), IV);
    si (!notae)
    {
        (vacuum)_recusare(l, ZEPHYRUM, "out of memory", NIHIL, "");
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < _liberorum(nodus); k++)
    {
        constans StmlNodus* x = _liber(nodus, k);
           constans chorda* pars;
                 HerosNota  nota;

        si (x->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (!_est(x->titulus, "nota"))
        {
            (vacuum)_recusare(l, x->linea, "unknown element <",
                x->titulus, ">");
            redde NIHIL;
        }
        pars = stml_attributum_capere(x, "pars");
        si (!_licita(l, x, NOTAE))
        {
            redde NIHIL;
        }
        si (n == NOTAE_MAXIMAE)
        {
            (vacuum)_recusare(l, x->linea,
                "too many notes in this move",
                NIHIL, "");
            redde NIHIL;
        }
        nota.pars = pars ? heros_mores_partem_invenire(
            (constans character*)pars->datum, pars->mensura)
            : (i32)PARTES;
        si (nota.pars == (i32)PARTES)
        {
            (vacuum)_recusare(l, x->linea, "there is no body part '",
                pars, "'");
            redde NIHIL;
        }
        si (   !_numeri(l, x, "tempus", I, VERUM, "needs 1 number",
                &nota.tempus)
            || !_numeri(l, x, "v", IV, VERUM, "needs 4 numbers",
                nota.v))
        {
            redde NIHIL;
        }
        si (!(nota.tempus >= 0.0f && nota.tempus <= duratio))
        {
            character causa[LXIV];

            sprintf(causa, "must be from 0 to %.2f", (f64)duratio);
            (vacuum)_recusare_attributum(l, x, "tempus", causa);
            redde NIHIL;
        }
        si (   n && notae[n - I].pars == nota.pars
            && !(nota.tempus > notae[n - I].tempus))
        {
            (vacuum)_recusare_attributum(l, x, "tempus",
                "must be later than the note before it");
            redde NIHIL;
        }
        si (!n || notae[n - I].pars != nota.pars)
        {
            i32 j;

            per (j = ZEPHYRUM; j < n; j++)
            {
                si (notae[j].pars == nota.pars)
                {
                    (vacuum)_recusare(l, x->linea, "the notes of '",
                        pars, "' must stand together");
            redde NIHIL;
                }
            }
        }
        notae[n++] = nota;
    }
    memset(&notae[n], ZEPHYRUM, magnitudo(HerosNota));
    notae[n].tempus  = -1.0f;
    notae[n].pars    = (i32)PARTES;
    redde notae;
}

interior b32
_gestum_legere (
                 Lector* l,
     constans StmlNodus* nodus)
{
    hic_manens constans character* constans LICITA[] = {
        "titulus", NIHIL
    };
       constans chorda* titulus = stml_attributum_capere(nodus,
           "titulus");
    constans HerosNota* notae;
             character* litterae;
                   f32  duratio;
                   i32  k;

    si (!_licita(l, nodus, LICITA))
    {
        redde FALSUM;
    }
    si (!titulus || !titulus->mensura)
    {
        redde _recusare_attributum(l, nodus, "titulus", "is required");
    }
    litterae  = chorda_ut_cstr(*titulus, l->piscina);
    duratio   = heros_motus_duratio(litterae);
    si (duratio < 0.0f)
    {
        redde _recusare(l, nodus->linea, "there is no move '", titulus,
            "'");
    }
    notae = _notas_legere(l, nodus, duratio);
    si (!notae)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < l->gestuum && strcmp(l->gestus[k].titulus,
        litterae) != ZEPHYRUM; k++)
    {
    }
    si (k == GESTUS_MAXIMI)
    {
        redde _recusare(l, nodus->linea, "too many moves", NIHIL, "");
    }
    l->gestus[k].titulus  = litterae;
    l->gestus[k].notae    = notae;
    l->gestuum            = k == l->gestuum ? k + I : l->gestuum;
    redde VERUM;
}

/* otium aut ex tabula (genus) aut hic scriptum: titulus, duratio
 * cum notis; eiusdem tituli prius vincitur */
interior b32
_otium_legere (
                 Lector* l,
     constans StmlNodus* nodus)
{
    hic_manens constans character* constans LICITA[] = {
        "titulus", "duratio", "genus", NIHIL
    };
      constans chorda* titulus = stml_attributum_capere(nodus,
          "titulus");
      constans chorda* genus = stml_attributum_capere(nodus, "genus");
           HerosOtium  otium;
                  i32  k;

    si (!_licita(l, nodus, LICITA))
    {
        redde FALSUM;
    }
    si (genus)
    {
        constans HerosOtium* commune = heros_otium_invenire(
            (constans character*)genus->datum, genus->mensura);

        si (!commune)
        {
            redde _recusare(l, nodus->linea, "there is no idle move '",
                genus, "'");
        }
        otium = *commune;
    }
    alioquin
    {
        si (!titulus || !titulus->mensura || titulus->mensura > XXXII)
        {
            redde _recusare_attributum(l, nodus, "titulus",
                "needs 1 to 32 letters");
        }
        otium.titulus = chorda_ut_cstr(*titulus, l->piscina);
        si (!_numeri(l, nodus, "duratio", I, VERUM, "needs 1 number",
            &otium.duratio))
        {
            redde FALSUM;
        }
        si (!(   otium.duratio >= HEROIS_OTII_BREVISSIMUM
              && otium.duratio <= HEROIS_OTII_LONGISSIMUM))
        {
            redde _recusare_attributum(l, nodus, "duratio",
                "must be from 1.5 to 12 seconds");
        }
        otium.notae = _notas_legere(l, nodus, otium.duratio);
        si (!otium.notae)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < l->otiorum && strcmp(l->otia[k].titulus,
        otium.titulus) != ZEPHYRUM; k++)
    {
    }
    si (k == OTIA_MAXIMA)
    {
        redde _recusare(l, nodus->linea, "too many idle moves", NIHIL,
            "");
    }
    l->otia[k] = otium;
    l->otiorum = k == l->otiorum ? k + I : l->otiorum;
    redde VERUM;
}

interior b32
_figuram_legere (
                 Lector* l,
                 chorda  textus,
                    i32  gradus)
{
    hic_manens constans character* constans LICITA[] = {
        "titulus", "ex", NIHIL
    };
    hic_manens constans character* constans LOCI[] = {
        "pars", NIHIL
    };
          StmlResultus  r;
    constans StmlNodus* radix;
       constans chorda* ex;
                   i32  k;

    r = stml_legere(textus, l->piscina, internamentum_creare(
        l->piscina));
    si (!r.successus || !r.elementum_radix)
    {
        redde _recusare(l, r.successus ? ZEPHYRUM : r.linea_erroris,
            "the file is not valid STML: ", r.successus ? NIHIL
                : &r.error, "");
    }
    radix = r.elementum_radix;
    si (!_est(radix->titulus, "figura"))
    {
        redde _recusare(l, radix->linea,
            "the root element must be <figura>, got <", radix->titulus,
            ">");
    }
    si (!_licita(l, radix, LICITA))
    {
        redde FALSUM;
    }
    ex = stml_attributum_capere(radix, "ex");
    si (ex)
    {
        chorda prior;

        memset(&prior, ZEPHYRUM, magnitudo(prior));
        si (gradus >= GRADUS_MAXIMI)
        {
            redde _recusare(l, radix->linea, "'", ex,
                "' starts from too many other characters, or from"
                " itself");
        }
        si (l->fons)
        {
            prior = l->fons(l->ctx, *ex, l->piscina);
        }
        si (!prior.mensura)
        {
            redde _recusare(l, radix->linea, "there is no character '",
                ex, "' to start from");
        }
        si (!_figuram_legere(l, prior, gradus + I))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < _liberorum(radix); k++)
    {
        constans StmlNodus* n = _liber(radix, k);
                       b32  bene;

        si (n->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (_est(n->titulus, "corpus"))
        {
            bene = _corpus_legere(l, n);
        }
        alioquin si (_est(n->titulus, "pars"))
        {
            bene = _partem_legere(l, n);
        }
        alioquin si (_est(n->titulus, "tinctura"))
        {
            bene = _tincturam_legere(l, n, &l->tincturae);
        }
        alioquin si (_est(n->titulus, "mores"))
        {
            bene = _mores_legere(l, n);
        }
        alioquin si (_est(n->titulus, "gestus"))
        {
            bene = _gestum_legere(l, n);
        }
        alioquin si (_est(n->titulus, "otium"))
        {
            bene = _otium_legere(l, n);
        }
        alioquin si (_est(n->titulus, "pictura"))
        {
            bene = _picturam_legere(l, n);
        }
        alioquin si (   _est(n->titulus, "sine")
                     || _est(n->titulus, "forma"))
        {
            constans chorda* locus = stml_attributum_capere(n, "pars");
                ParsFigurae* p;

            si (!_licita(l, n, LOCI))
            {
                redde FALSUM;
            }
            si (!locus || !locus->mensura)
            {
                redde _recusare_attributum(l, n, "pars", "is required");
            }
            p = _locum_parare(l, *locus);
            si (!p)
            {
                redde _recusare(l, n->linea, "too many parts", NIHIL,
                    "");
            }
            si (_est(n->titulus, "forma"))
            {
                p->forma = n;
            }
            bene = VERUM;
        }
        alioquin
        {
            redde _recusare(l, n->linea, "unknown element <",
                n->titulus, ">");
        }
        si (!bene)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Formae hic scriptae
 * ================================================== */

nomen structura {
    s32 articulus;
    i32 pictura;
    i32 latera;
    f32 signum;         /* -1: imago dextra */
} Situs;

interior b32
_articulum_invenire (
                 Lector* l,
     constans StmlNodus* nodus,
                    b32  dexter,
                    s32* articulus)
{
    constans chorda* v = stml_attributum_capere(nodus, "articulus");
                i32  k;

    si (!v)
    {
        redde _recusare_attributum(l, nodus, "articulus",
            "is required");
    }
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        constans character* t = heros_articuli_titulus(k);
                       i32  n = (i32)strlen(t);

        si (chorda_aequalis_literis(*v, t))
        {
            *articulus = (s32)k;
            si (!dexter)
            {
                redde VERUM;
            }
        }
        /* "crus_dex" post "crus_sin" */
        si (   dexter && n == v->mensura && n > IV
            && memcmp(t + n - IV, "_dex", IV)        == ZEPHYRUM
            && memcmp(v->datum + n - IV, "_sin", IV) == ZEPHYRUM
            && memcmp(t, v->datum, (memoriae_index)(n - IV))
                == ZEPHYRUM)
        {
            *articulus = (s32)k;
            redde VERUM;
        }
    }
    redde *articulus >= ZEPHYRUM ? VERUM : _recusare(l, nodus->linea,
        "there is no joint '", v, "'");
}

interior b32
_picturam_invenire (
                 Lector* l,
     constans StmlNodus* nodus,
     constans character* titulus,
                    i32* index)
{
    constans chorda* v = stml_attributum_capere(nodus, titulus);

    si (!v)
    {
        redde _recusare_attributum(l, nodus, titulus, "is required");
    }
    per (*index = ZEPHYRUM; *index < l->picturarum; (*index)++)
    {
        si (chorda_aequalis(l->picturae[*index].titulus, *v))
        {
            redde VERUM;
        }
    }
    redde _recusare(l, nodus->linea, "there is no <pictura> '", v, "'");
}

/* quae figura hic pingit; ordines in @v */
interior b32
_formam_struere (
                 Lector* l,
          IncolaFabrica* f,
     constans StmlNodus* n,
         constans Situs* s)
{
    hic_manens constans character* constans GLOBI[] = {
        "articulus", "pictura", "latera", "par", "locus", "radii", NIHIL
    };
    hic_manens constans character* constans TUBI[] = {
        "articulus", "pictura", "latera", "par", "via", NIHIL
    };
    hic_manens constans character* constans ANULI[] = {
        "articulus", "pictura", "latera", "par", "lineae", "x",
        "dentes", NIHIL
    };
    hic_manens constans character* constans CAPSAE[] = {
        "articulus", "pictura", "latera", "par", "locus", "dimidia",
        NIHIL
    };
    hic_manens constans character* constans PANNI[] = {
        "articulus", "pictura", "latera", "par", "lineae", "intus",
        "crassitudo", NIHIL
    };
    constans chorda* tabula;
                f32  v[INCOLA_ORDINES_MAXIMI * VI];
                f32  a[III];
                f32  b[III];
                i32  ordines;
                i32  k;

    si (_est(n->titulus, "globus"))
    {
        si (   !_licita(l, n, GLOBI) || !_numeri(l, n, "locus", III,
            VERUM, "needs 3 numbers (x y z)", a) || !_numeri(l, n,
                "radii", III, VERUM, "needs 3 numbers (x y z)", b))
        {
            redde FALSUM;
        }
        heros_globum(f, s->articulus, s->pictura, a[ZEPHYRUM]
            * s->signum, a[I], a[II], b[ZEPHYRUM], b[I], b[II],
            s->latera ? s->latera : XIV, NIHIL);
        redde VERUM;
    }
    si (_est(n->titulus, "capsa"))
    {
        si (   !_licita(l, n, CAPSAE) || !_numeri(l, n, "locus", III,
            VERUM, "needs 3 numbers (x y z)", a) || !_numeri(l, n,
                "dimidia", III, VERUM, "needs 3 numbers (x y z)", b))
        {
            redde FALSUM;
        }
        heros_capsam(f, s->articulus, s->pictura, a[ZEPHYRUM]
            * s->signum, a[I], a[II], b[ZEPHYRUM], b[I], b[II]);
        redde VERUM;
    }
    si (_est(n->titulus, "tubus"))
    {
        StereometriaVector via[INCOLA_ORDINES_MAXIMI];
                       f32 radii[INCOLA_ORDINES_MAXIMI];

        tabula = stml_attributum_capere(n, "via");
        si (!_licita(l, n, TUBI))
        {
            redde FALSUM;
        }
        ordines = tabula ? _tabula(tabula, IV, INCOLA_ORDINES_MAXIMI, v)
            : ZEPHYRUM;
        si (ordines < II)
        {
            redde _recusare_attributum(l, n, "via",
                "needs 2 to 16 points 'x y z radius', with commas"
                " between them");
        }
        per (k = ZEPHYRUM; k < ordines; k++)
        {
            via[k]    = stereometria_vector(v[k * IV] * s->signum, v[k
                * IV + I], v[k * IV + II]);
            radii[k]  = v[k * IV + III];
        }
        heros_tubum(f, s->articulus, s->pictura, via, radii, ordines,
            s->latera ? s->latera : VIII, NIHIL);
        redde VERUM;
    }
    si (_est(n->titulus, "anuli"))
    {
        HerosLinea lineae[INCOLA_ORDINES_MAXIMI];
               f32 x       = 0.0f;
               f32 dentes  = 0.0f;

        tabula = stml_attributum_capere(n, "lineae");
        si (   !_licita(l, n, ANULI) || !_numeri(l, n, "x", I, FALSUM,
            "needs 1 number", &x) || !_numeri(l, n, "dentes", I, FALSUM,
                "needs 1 number", &dentes))
        {
            redde FALSUM;
        }
        ordines = tabula ? _tabula(tabula, IV, INCOLA_ORDINES_MAXIMI, v)
            : ZEPHYRUM;
        si (ordines < II)
        {
            redde _recusare_attributum(l, n, "lineae",
                "needs 2 to 16 rings 'y rx rz z', with commas between"
                " them");
        }
        per (k = ZEPHYRUM; k < ordines; k++)
        {
            lineae[k].y         = v[k * IV];
            lineae[k].rx        = v[k * IV + I];
            lineae[k].radius_z  = v[k * IV + II];
            lineae[k].z         = v[k * IV + III];
        }
        heros_lineas(f, s->articulus, s->pictura, x * s->signum, lineae,
            ordines, s->latera ? s->latera : XVI, dentes, NIHIL);
        redde VERUM;
    }
    si (_est(n->titulus, "pannus"))
    {
        HerosPlaga plagae[INCOLA_ORDINES_MAXIMI];
               f32 crassitudo  = 0.03f;
               i32 intus       = HEROS_SINE_INTUS;

        tabula = stml_attributum_capere(n, "lineae");
        si (   !_licita(l, n, PANNI)
            || !_numeri(l, n, "crassitudo", I, FALSUM,
                "needs 1 number", &crassitudo)
            || (stml_attributum_capere(n, "intus")
                && !_picturam_invenire(l, n, "intus", &intus)))
        {
            redde FALSUM;
        }
        ordines = tabula ? _tabula(tabula, VI, INCOLA_ORDINES_MAXIMI, v)
            : ZEPHYRUM;
        si (ordines < II)
        {
            redde _recusare_attributum(l, n, "lineae",
                "needs 2 to 16 rows 'y rx rz z from to', with commas"
                " between them");
        }
        per (k = ZEPHYRUM; k < ordines; k++)
        {
            plagae[k].y         = v[k * VI];
            plagae[k].rx        = v[k * VI + I];
            plagae[k].radius_z  = v[k * VI + II];
            plagae[k].z         = v[k * VI + III];
            plagae[k].ab        = v[k * VI + IV];
            plagae[k].ad        = v[k * VI + V];
        }
        heros_pannum(f, s->articulus, s->pictura, intus, plagae,
            ordines, s->latera ? s->latera : XVI, crassitudo, s->signum
                < 0.0f);
        redde VERUM;
    }
    redde _recusare(l, n->linea, "unknown shape <", n->titulus, ">");
}

interior b32
_formas_struere (
                 Lector* l,
          IncolaFabrica* f,
     constans StmlNodus* forma)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < _liberorum(forma); k++)
    {
        constans StmlNodus* n = _liber(forma, k);
                     Situs  s;
                       f32  latera = 0.0f;
                       b32  par;

        si (n->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        par = _est(stml_attributum_capere(n, "par"), "verum");
        memset(&s, ZEPHYRUM, magnitudo(s));
        si (   !_picturam_invenire(l, n, "pictura", &s.pictura)
            || !_numeri(l, n, "latera", I, FALSUM, "needs 1 number",
                &latera))
        {
            redde FALSUM;
        }
        si (   latera < 0.0f || latera > 32.0f
            || (latera > 0.0f && latera < 3.0f))
        {
            redde _recusare_attributum(l, n, "latera",
                "must be from 3 to 32");
        }
        s.latera = (i32)latera;
        per (j = ZEPHYRUM; j < (par ? II : I); j++)
        {
            s.articulus  = -I;
            s.signum     = j ? -1.0f : 1.0f;
            si (   !_articulum_invenire(l, n, j != ZEPHYRUM,
                &s.articulus) || !_formam_struere(l, f, n, &s))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}


/* ==================================================
 * Vestiarium
 * ================================================== */

/* mensurae solae quaeruntur: color nullus */
interior vacuum
_non_pingere (
              constans vacuum* ctx,
                          i32  genus,
      constans IncolaTexellum* texellum,
                           i8* rgb)
{
    (vacuum)ctx;
    (vacuum)genus;
    (vacuum)texellum;
    rgb[ZEPHYRUM]  = ZEPHYRUM;
    rgb[I]         = ZEPHYRUM;
    rgb[II]        = ZEPHYRUM;
}

interior b32
_corporis_est (
    constans character* titulus,
                   b32  caput)
{
    redde caput ? strcmp(titulus, "caput") == ZEPHYRUM
        : strcmp(titulus, "truncus") == ZEPHYRUM
        || strcmp(titulus, "crura") == ZEPHYRUM;
}

interior constans ParsFigurae*
_in_loco (
       constans Lector* l,
    constans character* locus)
{
    i32 k;

    per (k = ZEPHYRUM; k < l->partium; k++)
    {
        si (chorda_aequalis_literis(l->partes[k].locus, locus))
        {
            redde &l->partes[k];
        }
    }
    redde NIHIL;
}

/* corpus figurae ipsum, aut generis @genus; aut pars @vestis sola */
interior b32
_ambitum_struere (
                 Lector* l,
    constans HerosGenus* genus,
     constans HerosPars* vestis,
           HerosAmbitus* ambitus,
            HerosVultus* vultus)
{
          Piscina* opus = piscina_generare_dynamicum("heros_ambitus",
              (memoriae_index)I << XX);
    IncolaFabrica* f = opus ? incola_fabrica_creare(opus,
        _non_pingere, NIHIL) : NIHIL;
              b32 bene = f != NIHIL;
              i32 k;

    per (k = ZEPHYRUM; bene && k < (i32)HEROIS_ARTICULI; k++)
    {
        (vacuum)incola_fabrica_articulus(f, heros_articuli_titulus(k),
            heros_articuli_parens(k), heros_articuli_locus(k),
            stereometria_quaternio_identitas());
    }
    si (bene && vestis)
    {
        vestis->struere(f);
    }
    per (k = ZEPHYRUM; bene && !vestis && genus && k < genus->partium;
        k++)
    {
        si (_corporis_est(genus->partes[k].titulus, vultus != NIHIL))
        {
            genus->partes[k].struere(f);
        }
    }
    per (k = ZEPHYRUM; bene && !vestis && !genus
        && k < (vultus ? I : II);
        k++)
    {
        constans ParsFigurae* p = _in_loco(l, vultus ? "caput"
            : k ? "crura" : "truncus");

        si (p && p->pars)
        {
            p->pars->struere(f);
        }
        si (p && p->forma)
        {
            bene = _formas_struere(l, f, p->forma);
        }
    }
    si (bene && vultus)
    {
        heros_vultum_metiri(vultus, incola_fabrica_finire(f, 1.0f));
    }
    si (bene && ambitus)
    {
        heros_ambitum_metiri(ambitus, incola_fabrica_finire(f, 1.0f),
            vestis != NIHIL);
    }
    si (opus)
    {
        piscina_destruere(opus);
    }
    redde bene;
}

interior constans HerosPars*
_partem_generis (
    constans HerosGenus* genus,
     constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < genus->partium; k++)
    {
        si (strcmp(genus->partes[k].titulus, titulus) == ZEPHYRUM)
        {
            redde &genus->partes[k];
        }
    }
    redde NIHIL;
}

interior b32
_eiusdem_generis (
         constans Lector* l,
     constans HerosGenus* genus)
{
    constans ParsFigurae* t = _in_loco(l, "truncus");
    constans ParsFigurae* c = _in_loco(l, "crura");

    redde t && t->genus == genus && c && c->genus == genus;
}

/* vestem @p ad corpus eius qui induit laxat aut stringit */
interior b32
_aptare (
                   Lector* l,
     constans ParsFigurae* p,
              HerosFigura* figura,
            IncolaFabrica* f)
{
    HerosAptatio* a;
    HerosAmbitus  vestis;
    HerosAmbitus  scissa;
    HerosAmbitus  nova;
             f32  latus = p->pars->latus_vestis;

    incola_fabrica_deformare(f, figura->corpus.commune ? NIHIL
        : heros_corpus_deformator, &figura->corpus);
    si (   heros_vestis_est(p->pars->titulus)
        && !_eiusdem_generis(l, p->genus))
    {
        a = (HerosAptatio*)piscina_allocare_ordinatum(l->piscina,
            magnitudo(HerosAptatio), VIII);
        si (!a || !_ambitum_struere(l, p->genus, NIHIL, &scissa, NIHIL)
            || !_ambitum_struere(l, NIHIL, NIHIL, &nova, NIHIL)
            || !_ambitum_struere(l, NIHIL, p->pars, &vestis, NIHIL))
        {
            redde _recusare(l, ZEPHYRUM, "out of memory", NIHIL, "");
        }
        heros_vestem_aptare(a, &vestis, &scissa, &nova,
            &figura->corpus);
        incola_fabrica_deformare(f, heros_aptatio_deformator, a);
        latus *= heros_aptatio_coxarum(a);
    }
    si (   heros_capitis_est(p->pars->titulus) && _in_loco(l, "caput")
        && _in_loco(l, "caput")->genus != p->genus)
    {
        HerosVultus scissus;
        HerosVultus novus;

        a = (HerosAptatio*)piscina_allocare_ordinatum(l->piscina,
            magnitudo(HerosAptatio), VIII);
        si (!a || !_ambitum_struere(l, p->genus, NIHIL, NIHIL, &scissus)
            || !_ambitum_struere(l, NIHIL, NIHIL, NIHIL, &novus))
        {
            redde _recusare(l, ZEPHYRUM, "out of memory", NIHIL, "");
        }
        heros_pilleum_aptare(a, &scissus, &novus, &figura->corpus);
        incola_fabrica_deformare(f, heros_aptatio_deformator, a);
    }
    si (latus > figura->latus_vestis)
    {
        figura->latus_vestis = latus;
    }
    redde VERUM;
}


/* ==================================================
 * Figura
 * ================================================== */

interior vacuum
_articulos_ponere (
    constans Lector* l,
      IncolaFabrica* f)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        StereometriaVector locus = heros_articuli_locus(k);

        per (j = ZEPHYRUM; j < l->partium; j++)
        {
            constans HerosPars* p = l->partes[j].pars;

            si (p && p->articulus == (s32)k)
            {
                locus = p->cardo;
            }
        }
        (vacuum)incola_fabrica_articulus(f, heros_articuli_titulus(k),
            heros_articuli_parens(k), locus,
            stereometria_quaternio_identitas());
    }
}

interior b32
_struere (
         Lector* l,
    HerosFigura* figura)
{
    IncolaFabrica* f = incola_fabrica_creare(l->piscina, _pingere,
        l->picturae);
    StereometriaVector nulla = stereometria_vector(0.0f, 0.0f, 0.0f);
                   i32 k;

    si (!f)
    {
        redde _recusare(l, ZEPHYRUM, "out of memory", NIHIL, "");
    }
    (vacuum)heros_corpus_computare(&figura->corpus, &l->proportiones);
    si (!figura->corpus.commune)
    {
        incola_fabrica_deformare(f, heros_corpus_deformator,
            &figura->corpus);
    }
    _articulos_ponere(l, f);
    per (k = ZEPHYRUM; k < l->partium; k++)
    {
        constans ParsFigurae* p     = &l->partes[k];
        constans   HerosPars* pars  = p->pars;

        si (   pars && strcmp(pars->titulus, "bracchia") == ZEPHYRUM
            && _in_loco(l, "manicae"))
        {
            /* manicae alienae: a bracchiis manus tantum */
            pars = _partem_generis(p->genus, "manus");
        }
        si (p->pars)
        {
            Tinctor* t = (Tinctor*)piscina_allocare_ordinatum(
                l->piscina, magnitudo(Tinctor), VIII);

            si (!t)
            {
                redde _recusare(l, ZEPHYRUM, "out of memory", NIHIL,
                    "");
            }
            t->genus     = p->genus;
            t->propriae  = &p->tincturae;
            t->communes  = &l->tincturae;
            incola_fabrica_pictorem_ponere(f, _tinctum_pingere, t);
            si (!_aptare(l, p, figura, f))
            {
                redde FALSUM;
            }
            pars->struere(f);
        }
        si (p->forma)
        {
            incola_fabrica_deformare(f, figura->corpus.commune ? NIHIL
                : heros_corpus_deformator, &figura->corpus);
            incola_fabrica_pictorem_ponere(f, _pingere, l->picturae);
            si (!_formas_struere(l, f, p->forma))
            {
                redde FALSUM;
            }
        }
    }
    si (l->gestuum)
    {
        HerosGestus* g = (HerosGestus*)piscina_allocare_ordinatum(
            l->piscina, (memoriae_index)l->gestuum * magnitudo(*g),
            VIII);

        si (!g)
        {
            redde _recusare(l, ZEPHYRUM, "out of memory", NIHIL, "");
        }
        memcpy(g, l->gestus, (memoriae_index)l->gestuum
            * magnitudo(*g));
        figura->gestus   = g;
        figura->gestuum  = l->gestuum;
    }
    figura->otia     = l->otia;
    figura->otiorum  = l->otiorum;
    figura->statua   = incola_fabrica_finire(f, figura->corpus.scala);
    si (!figura->statua)
    {
        redde _recusare(l, ZEPHYRUM,
            "the character has no shapes, or more than fit in one"
            " figure", NIHIL, "");
    }
    figura->statua->nodi[HEROIS_BACULUM].scala    = nulla;
    figura->statua->nodi[HEROIS_SCINTILLA].scala  = nulla;
    figura->statua->nodi[HEROIS_RUTABULUM].scala  = nulla;
    heros_cucullum_deicere(figura->statua);
    si (!heros_motus_otiosi_addere(figura->statua,
        figura->latus_vestis, &l->mores, l->gestus, l->gestuum,
        l->otia, l->otiorum, l->piscina))
    {
        figura->statua = NIHIL;
        redde _recusare(l, ZEPHYRUM, "the moves do not fit this body",
            NIHIL, "");
    }
    redde VERUM;
}


/* ==================================================
 * Exposita
 * ================================================== */

HerosFigura
heros_descriptionem_legere (
       chorda  textus,
    HerosFons  fons,
       vacuum* ctx,
      Piscina* piscina)
{
    HerosFigura  figura;
         Lector* l = (Lector*)piscina_allocare_ordinatum(piscina,
             magnitudo(Lector), VIII);

    memset(&figura, ZEPHYRUM, magnitudo(figura));
    si (!l)
    {
        figura.causa = chorda_ex_literis("out of memory", piscina);
        redde figura;
    }
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->piscina  = piscina;
    l->fons     = fons;
    l->ctx      = ctx;
    heros_proportiones_ordinariae(&l->proportiones);
    heros_mores_ordinarii(&l->mores);
    si (   !_figuram_legere(l, textus, ZEPHYRUM)
        || !_struere(l, &figura))
    {
        figura.causa = chorda_ex_literis(l->error, piscina);
        figura.linea = l->linea;
    }
    redde figura;
}

chorda
heros_fons_directorii (
      vacuum* ctx,
      chorda  titulus,
     Piscina* piscina)
{
    character via[CCLVI];
       chorda nulla;
          i32 n = (i32)strlen((constans character*)ctx);
          i32 k;

    memset(&nulla, ZEPHYRUM, magnitudo(nulla));
    /* titulus viam aliam dicere non potest */
    per (k = ZEPHYRUM; k < titulus.mensura; k++)
    {
        i8 c = titulus.datum[k];

        si (!(   (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')
              || c == '-' || c == '_'))
        {
            redde nulla;
        }
    }
    si (!titulus.mensura || n + titulus.mensura + VII > CCLVI)
    {
        redde nulla;
    }
    memcpy(via, ctx, (memoriae_index)n);
    via[n++] = '/';
    memcpy(via + n, titulus.datum, (memoriae_index)titulus.mensura);
    memcpy(via + n + titulus.mensura, ".stml", VI);
    redde filum_existit(via) ? filum_legere_totum(via, piscina) : nulla;
}
