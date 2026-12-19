/* umbrator_fontes.c - vide umbrator_fontes.h */

#include "umbrator_fontes.h"
#include "umbrator_arbor.h"
#include "umbrator_registrum.h"
#include "umbrator_registrum_coctum.h"
#include "materia_nodus.h"
#include "materia_token.h"
#include "chorda.h"
#include "filum.h"
#include "xar.h"
#include <string.h>

/* copia cum octeto nullo terminante */
interior character*
_literae (
               Piscina* piscina,
    constans character* a,
                   i32  a_mensura,
    constans character* b,
                   i32  b_mensura)
{
    character* p = (character*)piscina_allocare(piscina,
        (memoriae_index)a_mensura + (memoriae_index)b_mensura + I);

    si (p == NIHIL)
    {
        redde NIHIL;
    }
    memcpy(p, a, (size_t)a_mensura);
    memcpy(p + a_mensura, b, (size_t)b_mensura);
    p[a_mensura + b_mensura] = '\0';
    redde p;
}

interior b32
_adest (
    constans UmbratorFontes* f,
         constans character* via)
{
    i32 k;

    per (k = ZEPHYRUM; k < f->numerus; k++)
    {
        si (strcmp(f->fontes[k].via, via) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* plagulam legit et addit, deinde inclusas eius; FALSUM = tabula
 * plena aut memoria; plagula absens solum 'lecta' FALSUM ponit */
interior b32
_addere (
               Piscina* piscina,
        UmbratorFontes* f,
    constans character* directorium,
                   i32  directorii_mensura,
    constans character* via,
                   b32* lecta)
{
    constans character* plena;
       UmbratorParsura  parsura;
          MateriaNodus* radix;
                chorda  textus;
                   i32  m;
                   i32  k;

    *lecta = FALSUM;
    plena = _literae(piscina, directorium, directorii_mensura, via,
        (i32)strlen(via));
    si (plena == NIHIL)
    {
        redde FALSUM;
    }
    si (!filum_existit(plena))
    {
        redde VERUM;
    }
    si (f->numerus >= (i32)UMBRATOR_FONTES_MAXIMI)
    {
        redde FALSUM;
    }
    textus                     = filum_legere_totum(plena, piscina);
    f->fontes[f->numerus].via  = via;
    f->fontes[f->numerus].textus  = textus.mensura > ZEPHYRUM
        ? (constans character*)textus.datum : "";
    f->fontes[f->numerus].mensura = (s32)textus.mensura;
    f->numerus++;
    *lecta = VERUM;

    radix = umbrator_arbor_parsare(piscina,
        f->fontes[f->numerus - I].textus, (s32)textus.mensura,
        &parsura);
    si (radix == NIHIL)
    {
        redde FALSUM;
    }
    m = radix->loci[UMBRATOR_DOCUMENTUM_LIBERI].datum.lista.mensura;
    per (k = ZEPHYRUM; k < m; k++)
    {
        constans MateriaValor* v = (constans MateriaValor*)xar_obtinere(
            radix->loci[UMBRATOR_DOCUMENTUM_LIBERI].datum.lista.xar, k);
        constans MateriaToken* t;
           constans character* inclusa;
                          b32  ignorata;

        si (   v                     == NIHIL
            || v->genus              != MATERIA_VALOR_NODUS
            || v->datum.nodus->genus != (s32)UMBRATOR_GENUS_INCLUSIO
            || v->datum.nodus->loci[UMBRATOR_INCLUSIO_TOK_VIA].genus
                != MATERIA_VALOR_TOKEN)
        {
            perge;
        }
        t = v->datum.nodus->loci[UMBRATOR_INCLUSIO_TOK_VIA].datum.token;
        si (t == NIHIL || t->valor.mensura < II)
        {
            perge;
        }
        /* chorda inter signa citationis */
        inclusa = _literae(piscina,
            (constans character*)t->valor.datum + I,
            (i32)t->valor.mensura - II, "", ZEPHYRUM);
        si (inclusa == NIHIL)
        {
            redde FALSUM;
        }
        si (_adest(f, inclusa))
        {
            perge;
        }
        si (!_addere(piscina, f, directorium, directorii_mensura,
                inclusa, &ignorata))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
umbrator_fontes_legere (
               Piscina* piscina,
    constans character* via_radicis,
        UmbratorFontes* fontes)
{
    constans character* titulus;
                   i32  directorium;
                   b32  lecta;
                   i32  k;

    si (piscina == NIHIL || via_radicis == NIHIL || fontes == NIHIL)
    {
        redde FALSUM;
    }
    memset(fontes, ZEPHYRUM, magnitudo(*fontes));
    /* directorium = omnia usque ad '/' aut '\\' ultimum inclusive */
    directorium = ZEPHYRUM;
    per (k = ZEPHYRUM; via_radicis[k] != '\0'; k++)
    {
        si (via_radicis[k] == '/' || via_radicis[k] == '\\')
        {
            directorium = k + I;
        }
    }
    /* copia: via vocantis post reditum perire potest */
    titulus = _literae(piscina, via_radicis + directorium,
        (i32)strlen(via_radicis + directorium), "", ZEPHYRUM);
    si (titulus == NIHIL)
    {
        redde FALSUM;
    }
    fontes->radix = titulus;
    si (!_addere(piscina, fontes, via_radicis, directorium, titulus,
            &lecta))
    {
        redde FALSUM;
    }
    redde lecta;
}
