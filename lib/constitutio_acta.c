/* constitutio_acta.c - acta editionum: textus actorum, proiectio
 * historiae, suspensa; caput include/constitutio_acta.h
 *
 * Machina revocandi historia.c est; hic proiectio eius per codicem
 * (sigillare, codificare, decodificare). Checkpoint = operationes quae
 * stratum ex nihilo faciunt + suspensa + forma: sigillum
 * declarationum. Forma mutata = checkpoint inutilis, acta omnia
 * leguntur - ita valor non iam declaratus aut nunc declaratus recte
 * iudicatur.
 *
 * MEMORIA: historia omnia acta in piscinam suam legit cum revocat;
 * piscina eius ergo post vocationem quamque ad notam redit. Nomina
 * STML alibi internantur, ne cum nota abeant.
 */

#include "constitutio_acta.h"
#include "chorda_aedificator.h"
#include "historia.h"
#include "internamentum.h"
#include "sigillum.h"
#include "stml.h"

#include <stdio.h>
#include <string.h>

#define ACTI_VERSIO            I
#define INTERVALLUM_ORDINARIUM DXII
#define ACTA_PER_INTERN        CCLVI

nomen structura {
       i32 ordinale;
       i32 operatio;
    chorda causa;
    chorda actum;
} Suspensum;

structura ConstitutioActa {
                       Constitutio* tabula;
                               i32  stratum;
                           Volumen* volumen;
                constans character* spatium;
           ConstitutioActaOptiones  optiones;

                           Piscina* piscina_historiae;
                           Piscina* piscina_nominum;
               InternamentumChorda* nomina;
                          Historia* historia;

                           Piscina* scheda;        /* acta legenda */
               InternamentumChorda* scheda_nomina;
                               i32  scheda_usus;

                           Piscina* piscina_suspensorum;
                               Xar* suspensa;      /* Suspensum */
                          Sigillum  catena;        /* suspensorum */
                               i32  ordinale;
};


/* ==================================================
 * Textus: octeti in attributum et retro
 * ================================================== */

interior vacuum
_scribere (
     ChordaAedificator* a,
    constans character* s)
{
    (vacuum)chorda_aedificator_appendere_literis(a, s);
}

interior vacuum
_velare (
    ChordaAedificator* a,
               chorda  c)
{
    hic_manens constans character DIGITI[] = "0123456789ABCDEF";
                        character velatum[IV];
                              i32 i;
                               i8 o;

    si (c.mensura == ZEPHYRUM)
    {
        _scribere(a, "%_");
    }
    per (i = ZEPHYRUM; i < c.mensura; i++)
    {
        o = c.datum[i];
        si (   o < XXXII || o == '%' || o == '"' || o == '<' || o == '>'
            || o == '&')
        {
            velatum[ZEPHYRUM]  = '%';
            velatum[I]         = DIGITI[o >> IV];
            velatum[II]        = DIGITI[o & XV];
            velatum[III]       = '\0';
            _scribere(a, velatum);
        }
        alioquin
        {
            (vacuum)chorda_aedificator_appendere_character(a,
                (character)o);
        }
    }
}

interior s32
_digitus (
    i8 o)
{
    si (o >= '0' && o <= '9')
    {
        redde (s32)o - '0';
    }
    si (o >= 'A' && o <= 'F')
    {
        redde (s32)o - 'A' + X;
    }
    redde -I;
}

interior b32
_revelare (
     chorda  c,
    Piscina* piscina,
     chorda* exitus)
{
    i32 i;
    i32 n;
    s32 altus;
    s32 imus;

    exitus->datum    = NIHIL;
    exitus->mensura  = ZEPHYRUM;
    si (chorda_aequalis_literis(c, "%_"))
    {
        redde VERUM;
    }
    exitus->datum = (i8*)piscina_allocare(piscina,
        (memoriae_index)(c.mensura + I));
    n = ZEPHYRUM;
    per (i = ZEPHYRUM; i < c.mensura; i++)
    {
        si (c.datum[i] != '%')
        {
            exitus->datum[n++] = c.datum[i];
            perge;
        }
        si (i + II >= c.mensura)
        {
            redde FALSUM;
        }
        altus  = _digitus(c.datum[i + I]);
        imus   = _digitus(c.datum[i + II]);
        si (altus < ZEPHYRUM || imus < ZEPHYRUM)
        {
            redde FALSUM;
        }
        exitus->datum[n++]  = (i8)(altus * XVI + imus);
        i                   += II;
    }
    exitus->mensura = n;
    redde VERUM;
}

interior vacuum
_attributum_scribere (
     ChordaAedificator* a,
    constans character* titulus,
                chorda  valor)
{
    (vacuum)chorda_aedificator_appendere_character(a, ' ');
    _scribere(a, titulus);
    _scribere(a, "=\"");
    _velare(a, valor);
    (vacuum)chorda_aedificator_appendere_character(a, '"');
}


/* ==================================================
 * Operationes in textum et retro
 * ================================================== */

nomen structura {
    ConstitutioOperatioGenus  genus;
          constans character* elementum;
          constans character* titulus;    /* attributum tituli */
                         b32  habet_id;
                         b32  habet_campum;
                         b32  habet_valorem;
} FormaOperationis;

hic_manens constans FormaOperationis FORMAE[] = {
    { CONSTITUTIO_PONERE, "pone", "titulus", FALSUM, FALSUM, VERUM },
    { CONSTITUTIO_TOLLERE, "tolle", "titulus", FALSUM, FALSUM, FALSUM },
    { CONSTITUTIO_RECORDUM_ADDERE, "adde", "genus", VERUM, FALSUM,
      FALSUM },
    { CONSTITUTIO_RECORDUM_REMOVERE, "remove", "genus", VERUM, FALSUM,
      FALSUM },
    { CONSTITUTIO_RECORDUM_RESTITUERE, "restitue", "genus", VERUM,
      FALSUM, FALSUM },
    { CONSTITUTIO_CAMPUM_PONERE, "muta", "genus", VERUM, VERUM, VERUM },
    { CONSTITUTIO_CAMPUM_TOLLERE, "relinque", "genus", VERUM, VERUM,
      FALSUM },
    { CONSTITUTIO_ACTIVARE, "activa", "additamentum", FALSUM, FALSUM,
      FALSUM },
    { CONSTITUTIO_DEACTIVARE, "deactiva", "additamentum", FALSUM,
      FALSUM, FALSUM },
    { CONSTITUTIO_ORDINARE, "ordina", "additamenta", FALSUM, FALSUM,
      FALSUM }
};

#define FORMARUM ((i32)(magnitudo(FORMAE) / magnitudo(FORMAE[0])))

interior chorda
_valor_textus (
    constans ConstitutioValor* v,
                      Piscina* piscina)
{
    redde v->genus == CONSTITUTIO_NULLUM ? v->textus
        : constitutio_valorem_scribere(v, piscina);
}

interior vacuum
_operationem_scribere (
               ChordaAedificator* a,
    constans ConstitutioOperatio* op,
                         Piscina* piscina)
{
    constans FormaOperationis* f;
                       chorda  prius;
                       chorda  infra;
                    character  numerus[XXXII];
                          i32  i;

    f = &FORMAE[ZEPHYRUM];
    per (i = ZEPHYRUM; i < FORMARUM; i++)
    {
        si (FORMAE[i].genus == op->genus)
        {
            f = &FORMAE[i];
        }
    }
    (vacuum)chorda_aedificator_appendere_character(a, '<');
    _scribere(a, f->elementum);
    _attributum_scribere(a, f->titulus, op->titulus);
    si (f->habet_id)
    {
        _attributum_scribere(a, "id", op->id);
    }
    si (f->habet_campum)
    {
        _attributum_scribere(a, "campus", op->campus);
    }
    si (f->habet_valorem)
    {
        _attributum_scribere(a, "valor", _valor_textus(&op->valor,
            piscina));
    }
    si (op->habet_prius)
    {
        prius = _valor_textus(&op->prius, piscina);
        infra = _valor_textus(&op->infra, piscina);
        _attributum_scribere(a, "prius", prius);
        si (!chorda_aequalis(prius, infra))
        {
            _attributum_scribere(a, "infra", infra);
        }
    }
    si (op->versio > I)
    {
        sprintf(numerus, " v=\"%u\"", (insignatus integer)op->versio);
        _scribere(a, numerus);
    }
    _scribere(a, "/>");
}

/* FALSUM: textus corruptus. Attributum absens = vacuum */
interior b32
_attributum_legere (
             StmlNodus* n,
    constans character* titulus,
               Piscina* piscina,
                chorda* exitus,
                   b32* adest)
{
    chorda* v;

    v                = stml_attributum_capere(n, titulus);
    exitus->datum    = NIHIL;
    exitus->mensura  = ZEPHYRUM;
    *adest           = v != NIHIL;
    redde !v || _revelare(*v, piscina, exitus);
}

/* causa NIHIL si sana */
interior constans character*
_operationem_legere (
              StmlNodus* n,
                Piscina* piscina,
    ConstitutioOperatio* op)
{
    constans FormaOperationis* f;
                       chorda  valor;
                       chorda  versio;
                          i32  i;
                          b32  adest;
                          b32  sanum;

    memset(op, ZEPHYRUM, magnitudo(ConstitutioOperatio));
    f = NIHIL;
    per (i = ZEPHYRUM; i < FORMARUM; i++)
    {
        si (chorda_aequalis_literis(*n->titulus, FORMAE[i].elementum))
        {
            f = &FORMAE[i];
        }
    }
    si (!f)
    {
        redde "operatio ignota";
    }
    op->genus  = f->genus;
    sanum = _attributum_legere(n, f->titulus, piscina, &op->titulus,
            &adest)
        && adest
        && _attributum_legere(n, "id", piscina, &op->id, &adest)
        && adest == f->habet_id
        && _attributum_legere(n, "campus", piscina, &op->campus, &adest)
        && adest == f->habet_campum
        && _attributum_legere(n, "valor", piscina, &valor, &adest)
        && adest == f->habet_valorem;
    si (!sanum)
    {
        redde "operatio corrupta";
    }
    op->valor = constitutio_valor_crudus(valor);
    si (   !_attributum_legere(n, "prius", piscina, &valor, &adest)
        || !_attributum_legere(n, "v", piscina, &versio, &sanum)
        || (sanum && !chorda_ut_i32(versio, &op->versio)))
    {
        redde "operatio corrupta";
    }
    si (!sanum)
    {
        op->versio = I;
    }
    op->habet_prius  = adest;
    op->prius        = constitutio_valor_crudus(valor);
    si (!_attributum_legere(n, "infra", piscina, &valor, &adest))
    {
        redde "operatio corrupta";
    }
    op->infra = adest ? constitutio_valor_crudus(valor) : op->prius;
    redde NIHIL;
}

interior chorda
_tempus_scribere (
        s64  tempus,
    Piscina* piscina)
{
    redde chorda_ex_f64((f64)tempus, ZEPHYRUM, piscina);
}


/* ==================================================
 * Actum
 * ================================================== */

nomen structura {
                chorda  auctor;
                chorda  additamentum;
                   s64  tempus;
                   Xar* elementa;        /* StmlNodus* operationum */
    constans character* causa;   /* NIHIL si legitur */
} ActumLectum;

interior ConstitutioRenovatio
_renovatio (
    constans ConstitutioActa* acta,
                         i32  versio)
{
    i32 i;

    per (i = ZEPHYRUM; i < acta->optiones.renovationum; i++)
    {
        si (acta->optiones.renovationes[i].versio == versio)
        {
            redde acta->optiones.renovationes[i].renovatio;
        }
    }
    redde NIHIL;
}

interior vacuum
_actum_legere (
    constans ConstitutioActa* acta,
                      chorda  textus,
                     Piscina* piscina,
         InternamentumChorda* nomina,
                 ActumLectum* l)
{
            StmlResultus  r;
               StmlNodus* n;
    ConstitutioRenovatio  renovatio;
                  chorda  tempus;
                     f64  t;
                     i32  versio;
                     i32  i;
                     i32  vicis;
                     b32  adest;

    memset(l, ZEPHYRUM, magnitudo(ActumLectum));
    l->elementa = xar_creare(piscina, (i32)magnitudo(StmlNodus*));
    per (vicis = ZEPHYRUM; ; vicis++)
    {
        r = stml_legere(textus, piscina, nomina);
        si (!r.successus || !r.elementum_radix)
        {
            l->causa = "actum corruptum";
            redde;
        }
        n       = r.elementum_radix;
        versio  = ZEPHYRUM;
        si (   stml_attributum_capere(n, "versio")
            && !chorda_ut_i32(*stml_attributum_capere(n, "versio"),
                &versio))
        {
            l->causa = "actum corruptum";
            redde;
        }
        si (versio == ACTI_VERSIO)
        {
            frange;
        }
        renovatio = versio < ACTI_VERSIO ? _renovatio(acta, versio)
            : NIHIL;
        si (   !renovatio || vicis > LXIV
            || !renovatio(textus, piscina, &textus))
        {
            l->causa = "versio acti ignota";
            redde;
        }
    }
    si (   !chorda_aequalis_literis(*n->titulus, "actum")
        || !_attributum_legere(n, "auctor", piscina, &l->auctor,
            &adest)
        || !_attributum_legere(n, "additamentum", piscina,
            &l->additamentum, &adest)
        || !_attributum_legere(n, "tempus", piscina, &tempus, &adest)
        || !chorda_ut_f64(tempus, &t))
    {
        l->causa = "actum corruptum";
        redde;
    }
    l->tempus = (s64)t;
    per (i = ZEPHYRUM; i < stml_numerus_liberorum(n); i++)
    {
        StmlNodus* e;

        e = stml_liberum_ad_indicem(n, i);
        si (e && e->genus == STML_NODUS_ELEMENTUM)
        {
            *(StmlNodus**)xar_addere(l->elementa) = e;
        }
    }
}

interior vacuum
_suspendere (
       ConstitutioActa* acta,
                   i32  operatio,
    constans character* causa,
                chorda  actum)
{
    SigillumContextus  sc;
            Suspensum* s;

    s = (Suspensum*)xar_addere(acta->suspensa);
    s->ordinale = acta->ordinale;
    s->operatio = operatio;
    s->causa = chorda_ex_literis(causa, acta->piscina_suspensorum);
    s->actum = chorda_transcribere(actum, acta->piscina_suspensorum);
    sigillum_incipere(&sc);
    sigillum_addere(&sc, acta->catena.octeti,
        magnitudo(acta->catena.octeti));
    sigillum_addere(&sc, s->causa.datum,
        (memoriae_index)s->causa.mensura);
    sigillum_addere(&sc, s->actum.datum,
        (memoriae_index)s->actum.mensura);
    acta->catena = sigillum_finire(&sc);
}

/* scheda legendi: nomina plura acta vivunt, deinde omnia simul abeunt
 * (tabula nominum in actu quoque creata cara esset) */
interior vacuum
_schedam_parare (
    ConstitutioActa* acta)
{
    si (   acta->scheda_nomina == NIHIL
        || acta->scheda_usus   >= ACTA_PER_INTERN)
    {
        piscina_vacare(acta->scheda);
        acta->scheda_nomina  = internamentum_creare(acta->scheda);
        acta->scheda_usus    = ZEPHYRUM;
    }
    acta->scheda_usus++;
}


/* ==================================================
 * Hami historiae
 * ================================================== */

interior vacuum
_suspensa_vacare (
    ConstitutioActa* acta)
{
    piscina_vacare(acta->piscina_suspensorum);
    acta->suspensa = xar_creare(acta->piscina_suspensorum,
        (i32)magnitudo(Suspensum));
    memset(&acta->catena, ZEPHYRUM, magnitudo(acta->catena));
    acta->ordinale = ZEPHYRUM;
}

interior vacuum
_vacare (
    vacuum* ctx)
{
    ConstitutioActa* acta;

    acta = (ConstitutioActa*)ctx;
    _suspensa_vacare(acta);
    constitutio_proiectionem_vacare(acta->tabula, acta->stratum);
}

interior vacuum
_applicare (
    vacuum* ctx,
    chorda  textus)
{
    ConstitutioOperatio  op;
        ConstitutioActa* acta;
       ConstitutioCausa  causa;
            ActumLectum  l;
     constans character* vitium;
                    i32  i;

    acta = (ConstitutioActa*)ctx;
    acta->ordinale++;
    _schedam_parare(acta);
    _actum_legere(acta, textus, acta->scheda, acta->scheda_nomina, &l);
    si (l.causa)
    {
        _suspendere(acta, ZEPHYRUM, l.causa, textus);
        redde;
    }
    si (   l.additamentum.mensura > ZEPHYRUM
        && !constitutio_adest_additamentum(acta->tabula,
            l.additamentum))
    {
        (vacuum)constitutio_recusare(&causa, "additamentum non adest: "
            "%", l.additamentum, l.additamentum, l.additamentum);
        _suspendere(acta, ZEPHYRUM, causa.textus, textus);
        redde;
    }
    /* operatio ignota sensum ceterarum mutare potest: actum totum */
    per (i = ZEPHYRUM; i < xar_numerus(l.elementa); i++)
    {
        vitium = _operationem_legere(*(StmlNodus**)xar_obtinere(
            l.elementa, i), acta->scheda, &op);
        si (vitium)
        {
            _suspendere(acta, ZEPHYRUM, vitium, textus);
            redde;
        }
    }
    per (i = ZEPHYRUM; i < xar_numerus(l.elementa); i++)
    {
        (vacuum)_operationem_legere(*(StmlNodus**)xar_obtinere(
            l.elementa, i), acta->scheda, &op);
        si (!constitutio_proicere(acta->tabula, acta->stratum, &op,
                &causa))
        {
            _suspendere(acta, i + I, causa.textus, textus);
        }
    }
}

interior vacuum
_sigillare (
      vacuum* ctx,
    Sigillum* exitus)
{
    SigillumContextus  sc;
      ConstitutioActa* acta;
             Sigillum  s;

    acta  = (ConstitutioActa*)ctx;
    s     = constitutio_sigillum_strati(acta->tabula, acta->stratum);
    sigillum_incipere(&sc);
    sigillum_addere(&sc, s.octeti, magnitudo(s.octeti));
    sigillum_addere(&sc, acta->catena.octeti,
        magnitudo(acta->catena.octeti));
    *exitus = sigillum_finire(&sc);
}

/* forma: declarationes et renovationes quibus acta lecta sunt */
interior vacuum
_formam_scribere (
    constans ConstitutioActa* acta,
                   character  exitus[SIGILLUM_HEX_MENSURA + XVI])
{
     Sigillum s;
    character hex[SIGILLUM_HEX_MENSURA];

    s = constitutio_sigillum_declarationum(acta->tabula);
    sigillum_hex(&s, hex);
    sprintf(exitus, "%s-%u", hex,
        (insignatus integer)acta->optiones.renovationum);
}

interior chorda
_codificare (
     vacuum* ctx,
    Piscina* piscina)
{
    ChordaAedificator* a;
      ConstitutioActa* acta;
            Suspensum* s;
                  Xar* l;
            character  forma[SIGILLUM_HEX_MENSURA + XVI];
            character  numeri[LXIV];
                  i32  i;

    acta = (ConstitutioActa*)ctx;
    _formam_scribere(acta, forma);
    a = chorda_aedificator_creare(piscina, IV * M);
    _scribere(a, "<status forma=\"");
    _scribere(a, forma);
    sprintf(numeri, "\" acta=\"%u\">",
        (insignatus integer)acta->ordinale);
    _scribere(a, numeri);
    l = constitutio_stratum_enumerare(acta->tabula, acta->stratum,
        piscina);
    per (i = ZEPHYRUM; i < xar_numerus(l); i++)
    {
        _operationem_scribere(a, (ConstitutioOperatio*)xar_obtinere(l,
            i), piscina);
    }
    per (i = ZEPHYRUM; i < xar_numerus(acta->suspensa); i++)
    {
        s = (Suspensum*)xar_obtinere(acta->suspensa, i);
        sprintf(numeri, "<suspensum ordinale=\"%u\" operatio=\"%u\"",
            (insignatus integer)s->ordinale,
            (insignatus integer)s->operatio);
        _scribere(a, numeri);
        _attributum_scribere(a, "causa", s->causa);
        _attributum_scribere(a, "actum", s->actum);
        _scribere(a, "/>");
    }
    _scribere(a, "</status>");
    redde chorda_aedificator_finire(a);
}

interior b32
_suspensum_legere (
    ConstitutioActa* acta,
          StmlNodus* n,
            Piscina* piscina)
{
    chorda causa;
    chorda actum;
       i32 ordinale;
       i32 operatio;
       b32 adest;

    si (   !stml_attributum_capere(n, "ordinale")
        || !stml_attributum_capere(n, "operatio")
        || !chorda_ut_i32(*stml_attributum_capere(n, "ordinale"),
            &ordinale)
        || !chorda_ut_i32(*stml_attributum_capere(n, "operatio"),
            &operatio)
        || !_attributum_legere(n, "causa", piscina, &causa, &adest)
        || !_attributum_legere(n, "actum", piscina, &actum, &adest))
    {
        redde FALSUM;
    }
    acta->ordinale = ordinale;
    _suspendere(acta, operatio, chorda_ut_cstr(causa, piscina), actum);
    redde VERUM;
}

interior b32
_statum_legere (
    ConstitutioActa* acta,
             chorda  codex,
            Piscina* piscina)
{
    ConstitutioOperatio  op;
           StmlResultus  r;
              StmlNodus* n;
                 chorda* forma;
                 chorda* actorum;
              character  exspectata[SIGILLUM_HEX_MENSURA + XVI];
                    i32  numerus;
                    i32  i;
                    b32  sanum;

    r = stml_legere(codex, piscina, internamentum_creare(piscina));
    si (!r.successus || !r.elementum_radix)
    {
        redde FALSUM;
    }
    forma    = stml_attributum_capere(r.elementum_radix, "forma");
    actorum  = stml_attributum_capere(r.elementum_radix, "acta");
    _formam_scribere(acta, exspectata);
    si (   !forma || !chorda_aequalis_literis(*forma, exspectata)
        || !actorum || !chorda_ut_i32(*actorum, &numerus))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < xar_numerus(r.elementum_radix->liberi); i++)
    {
        n = *(StmlNodus**)xar_obtinere(r.elementum_radix->liberi, i);
        si (n->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (chorda_aequalis_literis(*n->titulus, "suspensum"))
        {
            sanum = _suspensum_legere(acta, n, piscina);
        }
        alioquin
        {
            sanum = _operationem_legere(n, piscina, &op) == NIHIL
                && constitutio_proicere(acta->tabula, acta->stratum,
                    &op, NIHIL);
        }
        si (!sanum)
        {
            redde FALSUM;
        }
    }
    acta->ordinale = numerus;
    redde VERUM;
}

interior b32
_decodificare (
    vacuum* ctx,
    chorda  codex)
{
    ConstitutioActa* acta;
            Piscina* piscina;
                b32  sanum;

    acta     = (ConstitutioActa*)ctx;
    piscina  = piscina_generare_dynamicum("constitutio_status",
        LXIV * M);
    _vacare(ctx);
    sanum = _statum_legere(acta, codex, piscina);
    piscina_destruere(piscina);
    redde sanum;
}


/* ==================================================
 * Scriptor
 * ================================================== */

interior chorda
_gregem_scribere (
    constans ConstitutioGrex* grex,
                     Piscina* piscina)
{
     constans ConstitutioAuctor* auctor;
              ChordaAedificator* a;
                            i32  i;

    auctor  = constitutio_grex_auctor(grex);
    a       = chorda_aedificator_creare(piscina, CCLVI);
    _scribere(a, "<actum versio=\"1\"");
    _attributum_scribere(a, "tempus", _tempus_scribere(auctor->tempus,
        piscina));
    _attributum_scribere(a, "auctor", auctor->auctor);
    si (auctor->additamentum.mensura > ZEPHYRUM)
    {
        _attributum_scribere(a, "additamentum", auctor->additamentum);
    }
    (vacuum)chorda_aedificator_appendere_character(a, '>');
    per (i = ZEPHYRUM; i < constitutio_grex_numerus(grex); i++)
    {
        _operationem_scribere(a, constitutio_grex_operatio(grex, i),
            piscina);
    }
    _scribere(a, "</actum>");
    redde chorda_aedificator_finire(a);
}

/* ramus, actum et checkpoint aut omnia aut nihil. Vocans transactionem
 * suam tenere potest: tum ipse committit */
interior b32
_gregem_condere (
                      vacuum* ctx,
    constans ConstitutioGrex* grex,
            ConstitutioCausa* causa)
{
    ConstitutioActa* acta;
     PiscinaNotatio  nota;
             chorda  textus;
                b32  propria;
                b32  factum;

    acta     = (ConstitutioActa*)ctx;
    nota     = piscina_notare(acta->piscina_historiae);
    textus   = _gregem_scribere(grex, acta->piscina_historiae);
    propria  = !volumen_in_transactione(acta->volumen);
    factum   = !propria || volumen_transactionem_incipere(
        acta->volumen);
    si (factum)
    {
        factum = historia_actum(acta->historia, textus) > ZEPHYRUM;
        si (propria)
        {
            si (!factum)
            {
                (vacuum)volumen_transactionem_revolvere(acta->volumen);
            }
            alioquin si (!volumen_transactionem_committere(
                         acta->volumen))
            {
                /* in memoria iam est, in volumine non: ex actis */
                (vacuum)volumen_transactionem_revolvere(acta->volumen);
                (vacuum)constitutio_acta_renovare(acta);
                (vacuum)constitutio_recusare(causa,
                    "volumen scribi non potest", textus, textus,
                    textus);
                redde FALSUM;
            }
        }
    }
    piscina_reficere(acta->piscina_historiae, nota);
    redde factum || constitutio_recusare(causa,
        "volumen scribi non potest", textus, textus, textus);
}


/* ==================================================
 * Vita
 * ================================================== */

/* historia ex volumine (denuo): cursor servatus redit */
interior b32
_historiam_aperire (
    ConstitutioActa* acta)
{
    HistoriaProiectio p;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.vacare        = _vacare;
    p.applicare     = _applicare;
    p.ctx           = acta;
    p.sigillare     = _sigillare;
    p.codificare    = _codificare;
    p.decodificare  = _decodificare;
    piscina_vacare(acta->piscina_historiae);
    constitutio_fasciculum_incipere(acta->tabula);
    acta->historia = historia_aperire(acta->piscina_historiae,
        acta->nomina, acta->volumen, acta->spatium, "editio",
        "constitutio:checkpoint", acta->optiones.intervallum, p);
    constitutio_fasciculum_finire(acta->tabula);
    redde acta->historia != NIHIL;
}

ConstitutioActa*
constitutio_acta_aperire (
                           Constitutio* tabula,
                                   i32  stratum,
                               Volumen* volumen,
      constans ConstitutioActaOptiones* optiones,
                               Piscina* piscina,
                      ConstitutioCausa* causa)
{
    ConstitutioActa* acta;
             chorda  nihil;

    nihil.datum    = NIHIL;
    nihil.mensura  = ZEPHYRUM;
    si (   !tabula || !volumen || !piscina
        || (stratum != CONSTITUTIO_MANUS
         && stratum != CONSTITUTIO_PROGRESSUS))
    {
        (vacuum)constitutio_recusare(causa, "argumenta mala", nihil,
            nihil, nihil);
        redde NIHIL;
    }
    acta = (ConstitutioActa*)piscina_allocare(piscina,
        magnitudo(ConstitutioActa));
    memset(acta, ZEPHYRUM, magnitudo(ConstitutioActa));
    acta->tabula   = tabula;
    acta->stratum  = stratum;
    acta->volumen  = volumen;
    acta->spatium  = stratum == CONSTITUTIO_MANUS ? "constitutio-manus"
                   : "constitutio-progressus";
    si (optiones)
    {
        acta->optiones = *optiones;
    }
    si (acta->optiones.intervallum == ZEPHYRUM)
    {
        acta->optiones.intervallum = INTERVALLUM_ORDINARIUM;
    }
    si (   xar_numerus(constitutio_stratum_enumerare(tabula, stratum,
            piscina)) > ZEPHYRUM
        || !constitutio_scriptorem_ponere(tabula, stratum,
            _gregem_condere, acta))
    {
        (vacuum)constitutio_recusare(causa,
            "stratum iam editiones aut acta fert", nihil, nihil,
            nihil);
        redde NIHIL;
    }
    acta->piscina_historiae = piscina_generare_dynamicum(
        "constitutio_historia", LXIV * M);
    acta->piscina_nominum = piscina_generare_dynamicum(
        "constitutio_nomina", XVI * M);
    acta->scheda = piscina_generare_dynamicum("constitutio_acta",
        LXIV * M);
    acta->piscina_suspensorum = piscina_generare_dynamicum(
        "constitutio_suspensa", IV * M);
    acta->nomina = internamentum_creare(acta->piscina_nominum);
    _suspensa_vacare(acta);
    si (!_historiam_aperire(acta))
    {
        constitutio_acta_claudere(acta);
        (vacuum)constitutio_recusare(causa, "acta aperiri non possunt",
            nihil, nihil, nihil);
        redde NIHIL;
    }
    redde acta;
}

vacuum
constitutio_acta_claudere (
    ConstitutioActa* acta)
{
    si (!acta || !acta->scheda)
    {
        redde;
    }
    (vacuum)constitutio_scriptorem_ponere(acta->tabula, acta->stratum,
        NIHIL, NIHIL);
    constitutio_proiectionem_vacare(acta->tabula, acta->stratum);
    piscina_destruere(acta->piscina_historiae);
    piscina_destruere(acta->piscina_nominum);
    piscina_destruere(acta->piscina_suspensorum);
    piscina_destruere(acta->scheda);
    acta->scheda    = NIHIL;
    acta->historia  = NIHIL;
}


/* ==================================================
 * Revocare, reficere, probare
 * ================================================== */

interior b32
_movere (
    ConstitutioActa* acta,
                b32  retro)
{
    PiscinaNotatio nota;
               b32 factum;

    nota = piscina_notare(acta->piscina_historiae);
    constitutio_fasciculum_incipere(acta->tabula);
    factum = retro ? historia_revocare(acta->historia)
        : historia_reficere(acta->historia);
    constitutio_fasciculum_finire(acta->tabula);
    piscina_reficere(acta->piscina_historiae, nota);
    redde factum;
}

b32
constitutio_acta_revocare (
    ConstitutioActa* acta)
{
    redde _movere(acta, VERUM);
}

b32
constitutio_acta_reficere (
    ConstitutioActa* acta)
{
    redde _movere(acta, FALSUM);
}

b32
constitutio_acta_renovare (
    ConstitutioActa* acta)
{
    redde _historiam_aperire(acta);
}

b32
constitutio_acta_probare (
     ConstitutioActa* acta,
    ConstitutioCausa* causa)
{
    PiscinaNotatio  nota;
           Piscina* piscina;
            chorda  ante;
            chorda  post;
               b32  sanum;

    si (!constitutio_probare(acta->tabula, causa))
    {
        redde FALSUM;
    }
    piscina = piscina_generare_dynamicum("constitutio_probare",
        LXIV * M);
    ante = constitutio_tabulam_scribere(acta->tabula, piscina);
    nota = piscina_notare(acta->piscina_historiae);
    constitutio_fasciculum_incipere(acta->tabula);
    sanum = historia_verificare(acta->historia);
    constitutio_fasciculum_finire(acta->tabula);
    piscina_reficere(acta->piscina_historiae, nota);
    post   = constitutio_tabulam_scribere(acta->tabula, piscina);
    sanum  = sanum && chorda_aequalis(ante, post);
    piscina_destruere(piscina);
    redde sanum || constitutio_recusare(causa,
        "tabula et acta discrepant", ante, ante, ante);
}


/* ==================================================
 * Lectio
 * ================================================== */

i32
constitutio_acta_numerus (
    constans ConstitutioActa* acta)
{
    redde historia_numerus_vivorum(acta->historia);
}

b32
constitutio_acta_refici_possunt (
    constans ConstitutioActa* acta)
{
    redde historia_cursor(acta->historia)
        < historia_finis(acta->historia);
}

Xar*
constitutio_acta_suspensa (
    constans ConstitutioActa* acta,
                     Piscina* piscina)
{
    ConstitutioSuspensum* s;
               Suspensum* fons;
                     Xar* l;
                     i32  i;

    l = xar_creare(piscina, (i32)magnitudo(ConstitutioSuspensum));
    per (i = ZEPHYRUM; i < xar_numerus(acta->suspensa); i++)
    {
        fons         = (Suspensum*)xar_obtinere(acta->suspensa, i);
        s            = (ConstitutioSuspensum*)xar_addere(l);
        s->ordinale  = fons->ordinale;
        s->operatio  = fons->operatio;
        s->causa     = chorda_transcribere(fons->causa, piscina);
        s->actum     = chorda_transcribere(fons->actum, piscina);
    }
    redde l;
}

/* actorum status ut historia.c eos iudicat: ramus "ab" acta post se
 * relinquit; post cursorem revocata */
Xar*
constitutio_acta_enumerare (
    ConstitutioActa* acta,
            Piscina* piscina)
{
    ConstitutioActumNotum* n;
      InternamentumChorda* nomina;
             VolumenActum* a;
             StmlResultus  r;
              ActumLectum  lectum;
                      Xar* omnia;
                      Xar* l;
       constans character* genera[III];
                   chorda  replica;
                      s32  ab;
                      i32  i;
                      i32  k;

    genera[ZEPHYRUM]  = acta->historia->genus;
    genera[I]         = acta->historia->genus_rami;
    genera[II]        = NIHIL;
    replica           = volumen_replica(acta->volumen);
    omnia = replica.mensura == ZEPHYRUM
        ? volumen_acta_generum_legere(acta->volumen, ZEPHYRUM, genera,
            piscina)
        : volumen_acta_generum_replicae_legere(acta->volumen, replica,
            ZEPHYRUM, genera, piscina);
    nomina = internamentum_creare(piscina);
    l = xar_creare(piscina, (i32)magnitudo(ConstitutioActumNotum));
    per (i = ZEPHYRUM; omnia && i < xar_numerus(omnia); i++)
    {
        a = (VolumenActum*)xar_obtinere(omnia, i);
        si (chorda_aequalis_literis(a->genus, genera[I]))
        {
            r = stml_legere(a->datum, piscina, nomina);
            si (   !r.successus || !r.elementum_radix
                || !stml_attributum_capere(r.elementum_radix, "ab")
                || !chorda_ut_s32(*stml_attributum_capere(
                    r.elementum_radix, "ab"), &ab))
            {
                ab = ZEPHYRUM;
            }
            per (k = xar_numerus(l); k > ZEPHYRUM; k--)
            {
                n = (ConstitutioActumNotum*)xar_obtinere(l, k - I);
                si (n->seq <= (s64)ab)
                {
                    frange;
                }
                n->status = CONSTITUTIO_ACTUM_RELICTUM;
            }
            perge;
        }
        _actum_legere(acta, a->datum, piscina, nomina, &lectum);
        n       = (ConstitutioActumNotum*)xar_addere(l);
        n->seq  = a->seq;
        n->status = a->seq > historia_cursor(acta->historia)
            ? CONSTITUTIO_ACTUM_REVOCATUM : CONSTITUTIO_ACTUM_VIVUM;
        n->auctor        = lectum.auctor;
        n->additamentum  = lectum.additamentum;
        n->tempus        = lectum.tempus;
        n->textus        = a->datum;
    }
    redde l;
}

/* de loco quaesito loquitur? */
interior b32
_locum_tangit (
        constans ConstitutioActa* acta,
    constans ConstitutioOperatio* op,
                             i32  ansa,
                         Piscina* piscina)
{
    i32 recordum;
    i32 campus;

    si (   op->genus == CONSTITUTIO_PONERE
        || op->genus == CONSTITUTIO_TOLLERE)
    {
        redde constitutio_ansa(acta->tabula, chorda_ut_cstr(
            op->titulus, piscina), CONSTITUTIO_NULLUM, NIHIL) == ansa;
    }
    si (op->id.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    recordum = constitutio_recordum(acta->tabula, op->id);
    si (recordum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (op->campus.mensura > ZEPHYRUM)
    {
        campus = constitutio_campus(acta->tabula,
            constitutio_recordi_genus(acta->tabula, recordum),
            chorda_ut_cstr(op->campus, piscina), CONSTITUTIO_NULLUM,
            NIHIL);
        redde campus != ZEPHYRUM && constitutio_campi_ansa(
            acta->tabula, recordum, campus) == ansa;
    }
    redde constitutio_ansae_recordum(acta->tabula, ansa) == recordum;
}

Xar*
constitutio_acta_loci (
    ConstitutioActa* acta,
                i32  ansa,
            Piscina* piscina)
{
     ConstitutioMutatioNota* m;
      ConstitutioActumNotum* n;
        InternamentumChorda* nomina;
        ConstitutioOperatio  op;
                ActumLectum  lectum;
                        Xar* omnia;
                        Xar* l;
                        i32  i;
                        i32  k;

    l       = xar_creare(piscina, (i32)magnitudo(
        ConstitutioMutatioNota));
    omnia   = constitutio_acta_enumerare(acta, piscina);
    nomina  = internamentum_creare(piscina);
    per (i = ZEPHYRUM; ansa != ZEPHYRUM && i < xar_numerus(omnia); i++)
    {
        n = (ConstitutioActumNotum*)xar_obtinere(omnia, i);
        _actum_legere(acta, n->textus, piscina, nomina, &lectum);
        per (k = ZEPHYRUM; k < xar_numerus(lectum.elementa); k++)
        {
            si (   _operationem_legere(*(StmlNodus**)xar_obtinere(
                    lectum.elementa, k), piscina, &op)
                || !_locum_tangit(acta, &op, ansa, piscina))
            {
                perge;
            }
            m         = (ConstitutioMutatioNota*)xar_addere(l);
            m->actum  = *n;
            m->genus  = op.genus;
            m->valor  = op.valor.textus;
            m->prius  = op.prius.textus;
        }
    }
    redde l;
}
