/* umbrator_c.c - vide umbrator_c.h */

#include "umbrator_c.h"
#include "umbrator_typi.h"
#include "chorda_aedificator.h"
#include "xar.h"
#include <string.h>

#define LINEA_TEXTUS LX     /* octeti textus HLSL per lineam C */

nomen structura {
    ChordaAedificator* a;
                  b32  defecit;
} Scriptor;

interior vacuum
_lit (
              Scriptor* s,
    constans character* textus)
{
    si (!chorda_aedificator_appendere_literis(s->a, textus))
    {
        s->defecit = VERUM;
    }
}

interior vacuum
_car (
     Scriptor* s,
    character  c)
{
    si (!chorda_aedificator_appendere_character(s->a, c))
    {
        s->defecit = VERUM;
    }
}

interior vacuum
_num (
    Scriptor* s,
         i32  n)
{
    si (!chorda_aedificator_appendere_i32(s->a, n))
    {
        s->defecit = VERUM;
    }
}

interior b32
_minuscula_aut_numerus (
    character c)
{
    redde (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
}

interior character
_maiuscula (
    character c)
{
    redde c >= 'a' && c <= 'z' ? (character)(c - 'a' + 'A') : c;
}

/* titulus in litteris maiusculis (nomina macro) */
interior vacuum
_titulus_maior (
              Scriptor* s,
    constans character* titulus)
{
    constans character* p;

    per (p = titulus; *p != '\0'; p++)
    {
        _car(s, _maiuscula(*p));
    }
}

/* nomen structurae trunci: Umbrator + Plagula + Titulus */
interior vacuum
_nomen_trunci (
                         Scriptor* s,
        constans UmbratorIudicium* x,
         constans UmbratorTruncus* e)
{
    UmbratorPlagula* p = (UmbratorPlagula*)xar_obtinere_s(x->plagulae,
        e->plagula);
                i32 initium  = ZEPHYRUM;
                b32 prima    = VERUM;
                i32 k;

    _lit(s, "Umbrator");
    si (p != NIHIL)
    {
        per (k = ZEPHYRUM; k < (i32)p->via.mensura; k++)
        {
            si (p->via.datum[k] == '/' || p->via.datum[k] == '\\')
            {
                initium = k + I;
            }
        }
        per (k = initium;
             k < (i32)p->via.mensura && p->via.datum[k] != '.'; k++)
        {
            character c = (character)p->via.datum[k];

            si (   (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
                || (c >= '0' && c <= '9'))
            {
                _car(s, prima ? _maiuscula(c) : c);
                prima = FALSUM;
            }
        }
    }
    per (k = ZEPHYRUM; k < (i32)e->titulus.mensura; k++)
    {
        _car(s, (character)e->titulus.datum[k]);
    }
}

constans UmbratorFunctio*
umbrator_c_introitus (
    constans UmbratorIudicium* iudicium,
           constans character* titulus,
                          i32  gradus)
{
    i32 m;
    i32 k;

    si (iudicium == NIHIL || titulus == NIHIL)
    {
        redde NIHIL;
    }
    m = xar_numerus(iudicium->functiones);
    per (k = ZEPHYRUM; k < m; k++)
    {
        constans UmbratorFunctio* f = (constans UmbratorFunctio*)
            xar_obtinere(iudicium->functiones, k);

        si (   f->gradus == gradus
            && chorda_aequalis_literis(f->titulus, titulus))
        {
            redde f;
        }
    }
    redde NIHIL;
}

interior b32
_opus_validum (
    constans UmbratorOpus* o)
{
    constans character* p;

    si (   o->titulus       == NIHIL || o->titulus[0] == '\0'
        || o->iudicium      == NIHIL || !o->iudicium->sanum
        || o->hlsl.mensura  == ZEPHYRUM
        || o->metal.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (p = o->titulus; *p != '\0'; p++)
    {
        si (!_minuscula_aut_numerus(*p))
        {
            redde FALSUM;
        }
    }
    redde umbrator_c_introitus(o->iudicium, o->vertex,
            (i32)UMBRATOR_GRADUS_VERTEX) != NIHIL
        && umbrator_c_introitus(o->iudicium, o->pixelum,
            (i32)UMBRATOR_GRADUS_PIXELUM) != NIHIL;
}

interior b32
_opera_valida (
    constans UmbratorOpus* opera,
                      i32  numerus)
{
    i32 k;
    i32 j;

    si (opera == NIHIL || numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (!_opus_validum(&opera[k]))
        {
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < k; j++)
        {
            si (strcmp(opera[j].titulus, opera[k].titulus) == ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* truncus (plagula, titulus) iam in opere priore scriptus? */
interior b32
_truncus_prior (
       constans UmbratorOpus* opera,
                         i32  hoc_opus,
    constans UmbratorTruncus* e)
{
    UmbratorPlagula* p = (UmbratorPlagula*)xar_obtinere_s(
        opera[hoc_opus].iudicium->plagulae, e->plagula);
                i32 k;
                i32 j;

    per (k = ZEPHYRUM; k < hoc_opus; k++)
    {
        constans UmbratorIudicium* x = opera[k].iudicium;
                              i32  m = xar_numerus(x->trunci);

        per (j = ZEPHYRUM; j < m; j++)
        {
            UmbratorTruncus* alter = (UmbratorTruncus*)xar_obtinere(
                x->trunci, j);
            UmbratorPlagula* q = (UmbratorPlagula*)xar_obtinere_s(
                x->plagulae, alter->plagula);

            si (   p != NIHIL && q != NIHIL
                && chorda_aequalis(p->via, q->via)
                && chorda_aequalis(e->titulus, alter->titulus))
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

interior vacuum
_praefatio (
              Scriptor* s,
    constans character* titulus_plagulae,
 constans UmbratorOpus* opera,
                   i32  numerus)
{
    i32 k;

    _lit(s, "/* ");
    _lit(s, titulus_plagulae);
    _lit(s, " - GENERATUM, NE MANU EDITES\n *\n"
        " * Ab bin/umbrator ex fontibus linguae umbratorum:\n"
        " *");
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        _lit(s, " ");
        _lit(s, opera[k].titulus);
    }
    _lit(s, ".\n */\n\n");
}

chorda
umbrator_c_caput_scribere (
                  Piscina* piscina,
    constans UmbratorOpus* opera,
                      i32  numerus,
       constans character* titulus_plagulae)
{
              Scriptor  s;
                chorda  nulla;
    constans character* p;
                   i32  k;
                   i32  j;
                   i32  i;

    nulla.datum    = NIHIL;
    nulla.mensura  = ZEPHYRUM;
    si (   piscina == NIHIL || titulus_plagulae == NIHIL
        || !_opera_valida(opera, numerus))
    {
        redde nulla;
    }
    s.defecit  = FALSUM;
    s.a        = chorda_aedificator_creare(piscina, 4096);
    si (s.a == NIHIL)
    {
        redde nulla;
    }
    _praefatio(&s, titulus_plagulae, opera, numerus);
    _lit(&s, "#ifndef ");
    per (p = titulus_plagulae; *p != '\0'; p++)
    {
        _car(&s, _minuscula_aut_numerus(*p) || (*p >= 'A' && *p <= 'Z')
            ? _maiuscula(*p) : '_');
    }
    _lit(&s, "\n#define ");
    per (p = titulus_plagulae; *p != '\0'; p++)
    {
        _car(&s, _minuscula_aut_numerus(*p) || (*p >= 'A' && *p <= 'Z')
            ? _maiuscula(*p) : '_');
    }
    _lit(&s, "\n\n#include \"latina.h\"\n");

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans UmbratorIudicium* x = opera[k].iudicium;
         constans UmbratorFunctio* v = umbrator_c_introitus(x,
             opera[k].vertex, (i32)UMBRATOR_GRADUS_VERTEX);
         constans UmbratorFunctio* q = umbrator_c_introitus(x,
             opera[k].pixelum, (i32)UMBRATOR_GRADUS_PIXELUM);
                              i32 m = xar_numerus(x->trunci);

        _lit(&s, "\n/* ---- ");
        _lit(&s, opera[k].titulus);
        _lit(&s, " ---- */\n");
        per (j = ZEPHYRUM; j < m; j++)
        {
            UmbratorTruncus* e = (UmbratorTruncus*)xar_obtinere(
                x->trunci, j);
                        i32 membra = xar_numerus(e->membra);

            si (_truncus_prior(opera, k, e))
            {
                _lit(&s, "\n/* sedes ");
                _lit(&s, umbrator_sedes_titulus(e->sedes));
                _lit(&s, " (b");
                _num(&s, e->sedes);
                _lit(&s, "): ");
                _nomen_trunci(&s, x, e);
                _lit(&s, " (supra) */\n");
                perge;
            }
            _lit(&s, "\n/* sedes ");
            _lit(&s, umbrator_sedes_titulus(e->sedes));
            _lit(&s, " (b");
            _num(&s, e->sedes);
            _lit(&s, ") */\nnomen structura {\n");
            per (i = ZEPHYRUM; i < membra; i++)
            {
                UmbratorMembrum* pars = (UmbratorMembrum*)xar_obtinere(
                    e->membra, i);
                            i32 n;

                _lit(&s, "    f32 ");
                per (n = ZEPHYRUM; n < (i32)pars->titulus.mensura; n++)
                {
                    _car(&s, (character)pars->titulus.datum[n]);
                }
                si (pars->series > ZEPHYRUM)
                {
                    _lit(&s, "[");
                    _num(&s, pars->series);
                    _lit(&s, "]");
                }
                _lit(&s, pars->typus == (i32)UMBRATOR_TYPUS_M4
                    ? "[XVI];\n" : "[IV];\n");
            }
            _lit(&s, "} ");
            _nomen_trunci(&s, x, e);
            _lit(&s, ";\n");
        }
        _lit(&s, "\n#define UMBRATOR_");
        _titulus_maior(&s, opera[k].titulus);
        _lit(&s, "_VERTEX \"");
        _lit(&s, opera[k].vertex);
        _lit(&s, "\"\n#define UMBRATOR_");
        _titulus_maior(&s, opera[k].titulus);
        _lit(&s, "_PIXELUM \"");
        _lit(&s, opera[k].pixelum);
        _lit(&s, "\"\n/* larvae: bitus k = sedes k, textura indicis k, "
            "captor indicis k */\n#define UMBRATOR_");
        _titulus_maior(&s, opera[k].titulus);
        _lit(&s, "_TRUNCI ");
        _num(&s, v->trunci | q->trunci);
        _lit(&s, "\n#define UMBRATOR_");
        _titulus_maior(&s, opera[k].titulus);
        _lit(&s, "_TEXTURAE ");
        _num(&s, v->texturae | q->texturae);
        _lit(&s, "\n#define UMBRATOR_");
        _titulus_maior(&s, opera[k].titulus);
        _lit(&s, "_CAPTORES ");
        _num(&s, v->captores | q->captores);
        _lit(&s, "\nexternus constans character* constans UMBRATOR_");
        _titulus_maior(&s, opera[k].titulus);
        _lit(&s, "_HLSL;\n");
        _lit(&s, "externus constans character* constans UMBRATOR_");
        _titulus_maior(&s, opera[k].titulus);
        _lit(&s, "_METAL;\n");
    }
    _lit(&s, "\n#endif\n");
    si (s.defecit)
    {
        redde nulla;
    }
    redde chorda_aedificator_finire(s.a);
}

/* textus ut litterae C, in partes LINEA_TEXTUS octetorum */
interior vacuum
_textum_scribere (
    Scriptor* s,
      chorda  textus)
{
    i32 in_linea  = ZEPHYRUM;
    b32 aperta    = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < (i32)textus.mensura; k++)
    {
        character c = (character)textus.datum[k];

        si (!aperta)
        {
            _lit(s, "    \"");
            aperta    = VERUM;
            in_linea  = ZEPHYRUM;
        }
        si (c == '\n')
        {
            _lit(s, "\\n\"\n");
            aperta = FALSUM;
            perge;
        }
        si (c == '"' || c == '\\')
        {
            _car(s, '\\');
            in_linea++;
        }
        si (c != '\r')
        {
            _car(s, c);
            in_linea++;
        }
        si (in_linea >= (i32)LINEA_TEXTUS)
        {
            _lit(s, "\"\n");
            aperta = FALSUM;
        }
    }
    si (aperta)
    {
        _lit(s, "\"\n");
    }
}

chorda
umbrator_c_corpus_scribere (
                  Piscina* piscina,
    constans UmbratorOpus* opera,
                      i32  numerus,
       constans character* titulus_plagulae,
       constans character* titulus_capitis)
{
    Scriptor s;
      chorda nulla;
         i32 k;

    nulla.datum    = NIHIL;
    nulla.mensura  = ZEPHYRUM;
    si (   piscina         == NIHIL || titulus_plagulae == NIHIL
        || titulus_capitis == NIHIL || !_opera_valida(opera, numerus))
    {
        redde nulla;
    }
    s.defecit  = FALSUM;
    s.a        = chorda_aedificator_creare(piscina, 8192);
    si (s.a == NIHIL)
    {
        redde nulla;
    }
    _praefatio(&s, titulus_plagulae, opera, numerus);
    _lit(&s, "#include \"");
    _lit(&s, titulus_capitis);
    _lit(&s, "\"\n");
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        _lit(&s, "\nconstans character* constans UMBRATOR_");
        _titulus_maior(&s, opera[k].titulus);
        _lit(&s, "_HLSL =\n");
        _textum_scribere(&s, opera[k].hlsl);
        _lit(&s, "    ;\n");
        _lit(&s, "\nconstans character* constans UMBRATOR_");
        _titulus_maior(&s, opera[k].titulus);
        _lit(&s, "_METAL =\n");
        _textum_scribere(&s, opera[k].metal);
        _lit(&s, "    ;\n");
    }
    si (s.defecit)
    {
        redde nulla;
    }
    redde chorda_aedificator_finire(s.a);
}
