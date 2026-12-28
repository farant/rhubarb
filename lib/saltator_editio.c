/* saltator_editio.c - vide saltator_editio.h */

#include "saltator_editio.h"
#include <stdio.h>
#include <string.h>

#define VERBA_MAXIMA  XVI
#define VERBI_MENSURA LXIV

/* sectio textus [ab, ad) */
nomen structura {
    i32 ab;
    i32 ad;
} Sectio;

nomen structura {
    character textus[VERBA_MAXIMA][VERBI_MENSURA];
          i32 numerus;
} Verba;

interior b32
_recusare (
        SaltatorEditio* e,
    constans character* quid,
    constans character* res)
{
    sprintf(e->causa, "%.100s%s%.60s%s", quid, res ? " '" : "",
        res ? res : "", res ? "'" : "");
    redde FALSUM;
}

interior b32
_est_spatium (
    character c)
{
    redde c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

interior b32
_incipit (
                chorda  t,
                   i32  k,
    constans character* fragmentum)
{
    i32 n = (i32)strlen(fragmentum);

    redde k + n <= t.mensura
        && memcmp(t.datum + k, fragmentum, n) == ZEPHYRUM;
}

/* textus novus, sectione per @novum substituta */
interior chorda
_substituere (
        SaltatorEditio* e,
                chorda  t,
                Sectio  s,
    constans character* novum)
{
       i32 n = (i32)strlen(novum);
    chorda exitus;

    exitus.mensura  = t.mensura - (s.ad - s.ab) + n;
    exitus.datum    = (i8*)piscina_allocare(e->opera,
        (memoriae_index)exitus.mensura + I);
    memcpy(exitus.datum, t.datum, s.ab);
    memcpy(exitus.datum + s.ab, novum, n);
    memcpy(exitus.datum + s.ab + n, t.datum + s.ad,
        t.mensura - s.ad);
    redde exitus;
}

/* attributum notae [nota.ab, nota.ad): @totum a spatio ante titulum
 * ad signum citationis ultimum, @valor inter signa */
interior b32
_attributum_quaerere (
                chorda  t,
                Sectio  nota,
    constans character* titulus,
                Sectio* totum,
                Sectio* valor)
{
    i32 longitudo  = (i32)strlen(titulus);
    i32 k          = nota.ab;

    /* titulum notae praeterire */
    dum (k < nota.ad && !_est_spatium((character)t.datum[k]))
    {
        k++;
    }
    dum (k < nota.ad)
    {
        i32 ab;
        i32 initium;
        i32 finis;

        totum->ab = k;
        dum (k < nota.ad && _est_spatium((character)t.datum[k]))
        {
            k++;
        }
        ab = k;
        dum (k < nota.ad && t.datum[k] != '=' && t.datum[k] != '>')
        {
            k++;
        }
        si (   k + I          >= nota.ad || t.datum[k] != '='
            || t.datum[k + I] != '"')
        {
            redde FALSUM;
        }
        initium  = k + II;
        finis    = initium;
        dum (finis < nota.ad && t.datum[finis] != '"')
        {
            finis++;
        }
        si (k - ab == longitudo && _incipit(t, ab, titulus))
        {
            valor->ab = initium;
            valor->ad = finis;
            totum->ad = finis + I;
            redde VERUM;
        }
        k = finis + I;
    }
    redde FALSUM;
}

/* nota <res .../> cuius id datum est, commentis praeteritis */
interior b32
_rem_quaerere (
                chorda  t,
    constans character* id,
                Sectio* nota)
{
    i32 k = ZEPHYRUM;

    dum (k < t.mensura)
    {
        Sectio totum;
        Sectio valor;
           b32 citatum = FALSUM;

        si (_incipit(t, k, "<!--"))
        {
            dum (k < t.mensura && !_incipit(t, k, "-->"))
            {
                k++;
            }
            perge;
        }
        si (   !_incipit(t, k, "<res") || k + IV >= t.mensura
            || !_est_spatium((character)t.datum[k + IV]))
        {
            k++;
            perge;
        }
        nota->ab = k;
        dum (k < t.mensura && (citatum || t.datum[k] != '>'))
        {
            citatum = t.datum[k] == '"' ? !citatum : citatum;
            k++;
        }
        nota->ad = k < t.mensura ? k + I : k;
        si (   _attributum_quaerere(t, *nota, "id", &totum, &valor)
            && valor.ad - valor.ab == (i32)strlen(id)
            && _incipit(t, valor.ab, id))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Iussa
 * ================================================== */

/* litterae tutae solae: nihil intra signa citationis notam frangat */
interior b32
_verbum_tutum (
    constans character* verbum)
{
    i32 k;

    per (k = ZEPHYRUM; verbum[k]; k++)
    {
        character c = verbum[k];

        si (!(   (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')
              || c == '_' || c == '.' || c == '-' || c == '='))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_attributum_ponere (
        SaltatorEditio* e,
                chorda* t,
    constans character* id,
    constans character* titulus,
    constans character* valor)
{
    character novum[VERBI_MENSURA * II + VIII];
       Sectio nota;
       Sectio totum;
       Sectio prior;

    si (!_rem_quaerere(*t, id, &nota))
    {
        redde _recusare(e, "no piece with id", id);
    }
    si (_attributum_quaerere(*t, nota, titulus, &totum, &prior))
    {
        *t = valor[ZEPHYRUM] ? _substituere(e, *t, prior, valor)
            : _substituere(e, *t, totum, "");
        redde VERUM;
    }
    si (valor[ZEPHYRUM] == '\0')
    {
        redde VERUM;
    }
    sprintf(novum, " %s=\"%s\"", titulus, valor);
    totum.ab = nota.ad - (_incipit(*t, nota.ad - II, "/>") ? II : I);
    dum (_est_spatium((character)t->datum[totum.ab - I]))
    {
        totum.ab--;
    }
    totum.ad  = totum.ab;
    *t        = _substituere(e, *t, totum, novum);
    redde VERUM;
}

/* verba ab @primo: ATTRIBUTUM=VALOR */
interior b32
_attributa_ponere (
    SaltatorEditio* e,
            chorda* t,
             Verba* v,
               i32  primus,
               i32  id)
{
    i32 k;

    per (k = primus; k < v->numerus; k++)
    {
        character* titulus  = v->textus[k];
        character* signum   = strchr(titulus, '=');

        si (!signum || signum == titulus || strchr(signum + I, '='))
        {
            redde _recusare(e, "expected attribute=value, not",
                titulus);
        }
        *signum = '\0';
        si (strcmp(titulus, "id") == ZEPHYRUM)
        {
            redde _recusare(e, "an id cannot be changed", NIHIL);
        }
        si (!_attributum_ponere(e, t, v->textus[id], titulus, signum
            + I))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_addere (
    SaltatorEditio* e,
            chorda* t,
             Verba* v)
{
             character  novum[VERBI_MENSURA * V + C];
                Sectio  s;
                Sectio  altera;
    constans character* finis_lineae  = "\n";
                   i32  k             = t->mensura;

    si (v->numerus < V)
    {
        redde _recusare(e, "usage: adde GENUS ID X Y [attribute=value]",
            NIHIL);
    }
    si (_rem_quaerere(*t, v->textus[II], &altera))
    {
        redde _recusare(e, "id already used", v->textus[II]);
    }
    dum (k > ZEPHYRUM && !_incipit(*t, k, "</campus"))
    {
        k--;
    }
    si (k == ZEPHYRUM)
    {
        redde _recusare(e, "the level file has no </campus>", NIHIL);
    }
    dum (   k > ZEPHYRUM && (t->datum[k - I] == ' '
        || t->datum[k - I] == '\t'))
    {
        k--;
    }
    si (k > I && t->datum[k - II] == '\r')
    {
        finis_lineae = "\r\n";
    }
    s.ab = k;
    s.ad = k;
    sprintf(novum,
        "%s  <res id=\"%s\" genus=\"%s\" x=\"%s\" y=\"%s\"/>%s",
        t->datum[k - I] == '\n' ? "" : finis_lineae, v->textus[II],
        v->textus[I], v->textus[III], v->textus[IV], finis_lineae);
    *t = _substituere(e, *t, s, novum);
    redde _attributa_ponere(e, t, v, V, II);
}

interior b32
_tollere (
        SaltatorEditio* e,
                chorda* t,
    constans character* id)
{
    Sectio s;
       i32 ab;
       i32 ad;

    si (!_rem_quaerere(*t, id, &s))
    {
        redde _recusare(e, "no piece with id", id);
    }
    si (!_incipit(*t, s.ad - II, "/>"))
    {
        redde _recusare(e, "written with a separate end tag, edit the"
            " file by hand", id);
    }
    /* linea tota si nihil aliud in ea */
    ab = s.ab;
    ad = s.ad;
    dum (   ab > ZEPHYRUM && (t->datum[ab - I] == ' '
        || t->datum[ab - I] == '\t'))
    {
        ab--;
    }
    dum (   ad < t->mensura && t->datum[ad] != '\n'
         && _est_spatium((character)t->datum[ad]))
    {
        ad++;
    }
    si (   (ab == ZEPHYRUM || t->datum[ab - I] == '\n')
        && ad < t->mensura && t->datum[ad] == '\n')
    {
        s.ab = ab;
        s.ad = ad + I;
    }
    *t = _substituere(e, *t, s, "");
    redde VERUM;
}

interior b32
_iussum_facere (
    SaltatorEditio* e,
            chorda* t,
             Verba* v)
{
    constans character* verbum = v->textus[ZEPHYRUM];
                   i32  k;

    per (k = ZEPHYRUM; k < v->numerus; k++)
    {
        si (!_verbum_tutum(v->textus[k]))
        {
            redde _recusare(e, "only a-z 0-9 _ . - are allowed, not",
                v->textus[k]);
        }
    }
    si (strcmp(verbum, "adde") == ZEPHYRUM)
    {
        redde _addere(e, t, v);
    }
    si (strcmp(verbum, "move") == ZEPHYRUM)
    {
        si (v->numerus != IV)
        {
            redde _recusare(e, "usage: move ID X Y", NIHIL);
        }
        redde _attributum_ponere(e, t, v->textus[I], "x",
                v->textus[II])
            && _attributum_ponere(e, t, v->textus[I], "y",
                v->textus[III]);
    }
    si (strcmp(verbum, "muta") == ZEPHYRUM)
    {
        si (v->numerus < III)
        {
            redde _recusare(e, "usage: muta ID attribute=value...",
                NIHIL);
        }
        redde _attributa_ponere(e, t, v, II, I);
    }
    si (strcmp(verbum, "tolle") == ZEPHYRUM)
    {
        si (v->numerus != II)
        {
            redde _recusare(e, "usage: tolle ID", NIHIL);
        }
        redde _tollere(e, t, v->textus[I]);
    }
    redde _recusare(e, "unknown edit", verbum);
}

/* verba usque ad ';' aut finem. FALSUM si nimis multa aut longa */
interior b32
_verba_legere (
     constans character** linea,
                  Verba*  v)
{
    constans character* c = *linea;

    v->numerus = ZEPHYRUM;
    per (;;)
    {
        i32 n = ZEPHYRUM;

        dum (_est_spatium(*c))
        {
            c++;
        }
        si (*c == '\0' || *c == ';')
        {
            frange;
        }
        si (v->numerus >= VERBA_MAXIMA)
        {
            redde FALSUM;
        }
        dum (*c && *c != ';' && !_est_spatium(*c))
        {
            si (n + I >= VERBI_MENSURA)
            {
                redde FALSUM;
            }
            v->textus[v->numerus][n++] = *c++;
        }
        v->textus[v->numerus++][n] = '\0';
    }
    *linea = *c == ';' ? c + I : c;
    redde VERUM;
}

/* textum iudicare et in locum alterum legere */
interior b32
_campum_ponere (
    SaltatorEditio* e,
            chorda  t)
{
    SaltatorCampus* novus = &e->campi[I - e->activus];

    si (!saltator_campus_legere(t, e->opera, novus))
    {
        strcpy(e->causa, novus->causa);
        redde FALSUM;
    }
    e->activus = I - e->activus;
    redde VERUM;
}

b32
saltator_editio_initiare (
    SaltatorEditio* e,
            chorda  textus,
           Piscina* piscina)
{
    memset(e, ZEPHYRUM, magnitudo(*e));
    e->piscina  = piscina;
    e->opera    = piscina_generare_dynamicum("saltator_editio",
        M * CXXVIII);
    e->textus[ZEPHYRUM]  = textus;
    e->numerus           = I;
    redde _campum_ponere(e, textus);
}

vacuum
saltator_editio_finire (
    SaltatorEditio* e)
{
    si (e->opera)
    {
        piscina_destruere(e->opera);
        e->opera = NIHIL;
    }
}

b32
saltator_editio_est_iussum (
    constans character* linea)
{
    hic_manens constans character* constans IUSSA[] = {
        "adde", "move", "muta", "tolle", "revoca", "restitue"
    };
    i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        i32 n = (i32)strlen(IUSSA[k]);

        si (   strncmp(linea, IUSSA[k], n) == ZEPHYRUM
            && (linea[n] == '\0' || _est_spatium(linea[n])))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* retro aut iterum: textus iam semel probatus */
interior b32
_transire (
    SaltatorEditio* e,
               i32  index)
{
    si (!_campum_ponere(e, e->textus[index]))
    {
        redde FALSUM;
    }
    e->nunc = index;
    redde VERUM;
}

interior b32
_facere (
        SaltatorEditio* e,
    constans character* linea)
{
    constans character* reliqua  = linea;
                chorda  t        = e->textus[e->nunc];
                 Verba  v;
                   i32  facta   = ZEPHYRUM;

    dum (*reliqua)
    {
        si (!_verba_legere(&reliqua, &v))
        {
            redde _recusare(e, "too many words or a word too long",
                NIHIL);
        }
        si (v.numerus == ZEPHYRUM)
        {
            perge;
        }
        si (   strcmp(v.textus[ZEPHYRUM], "revoca")   == ZEPHYRUM
            || strcmp(v.textus[ZEPHYRUM], "restitue") == ZEPHYRUM)
        {
            b32 retro = v.textus[ZEPHYRUM][II] == 'v';

            si (facta > ZEPHYRUM || v.numerus > I || *reliqua)
            {
                redde _recusare(e, "must stand alone",
                    v.textus[ZEPHYRUM]);
            }
            si (retro ? e->nunc == ZEPHYRUM
                : e->nunc + I >= e->numerus)
            {
                redde _recusare(e, retro ? "nothing to undo"
                    : "nothing to redo", NIHIL);
            }
            redde _transire(e, retro ? e->nunc - I : e->nunc + I);
        }
        si (!_iussum_facere(e, &t, &v))
        {
            redde FALSUM;
        }
        facta++;
    }
    si (facta == ZEPHYRUM)
    {
        redde _recusare(e, "no edit given", NIHIL);
    }
    si (e->nunc + I >= SALTATOR_EDITIONES_MAXIMAE)
    {
        redde _recusare(e, "too many edits: save and start again",
            NIHIL);
    }
    si (!_campum_ponere(e, t))
    {
        redde FALSUM;
    }
    e->nunc++;
    e->numerus          = e->nunc + I;
    e->textus[e->nunc]  = chorda_transcribere(t, e->piscina);
    e->lineae[e->nunc]  = chorda_ex_literis(linea, e->piscina);
    redde VERUM;
}

b32
saltator_editio_facere (
        SaltatorEditio* e,
    constans character* linea)
{
    b32 bene;

    e->causa[ZEPHYRUM] = '\0';
    si (strlen(linea) >= SALTATOR_EDITIO_LINEA)
    {
        redde _recusare(e, "the line is too long", NIHIL);
    }
    bene = _facere(e, linea);
    piscina_vacare(e->opera);
    redde bene;
}

vacuum
saltator_editio_ad_initium (
    SaltatorEditio* e)
{
    si (e->nunc > ZEPHYRUM)
    {
        (vacuum)_transire(e, ZEPHYRUM);
        piscina_vacare(e->opera);
    }
    e->numerus = I;
}

constans SaltatorCampus*
saltator_editio_campus (
    constans SaltatorEditio* e)
{
    redde &e->campi[e->activus];
}

chorda
saltator_editio_textus (
    constans SaltatorEditio* e)
{
    redde e->textus[e->nunc];
}
