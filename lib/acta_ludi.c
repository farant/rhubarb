/* acta_ludi.c - vide acta_ludi.h */

#include "acta_ludi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUMERI_LITTERAE  XII

s32
acta_ludi_centesimae (
    f32 x)
{
    f32 c = x * 100.0f;

    c = c > 100.0f ? 100.0f : c < -100.0f ? -100.0f : c;
    redde c >= 0.0f ? (s32)(c + 0.5f) : (s32)(c - 0.5f);
}

b32
acta_ludi_creare (
                  ActaLudi* acta,
    constans ActaLudiForma* forma,
                       i32  capacitas,
                   Piscina* piscina)
{
    i32 k = ZEPHYRUM;

    memset(acta, ZEPHYRUM, magnitudo(*acta));
    dum (forma->actiones && forma->actiones[k])
    {
        k++;
    }
    si (   forma->axium > ACTA_LUDI_AXES || k > ACTA_LUDI_ACTIONES
        || capacitas == ZEPHYRUM)
    {
        redde FALSUM;
    }
    acta->acta = (ActumLudi*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)capacitas * magnitudo(ActumLudi), VIII);
    si (!acta->acta)
    {
        redde FALSUM;
    }
    acta->piscina    = piscina;
    acta->forma      = *forma;
    acta->capacitas  = capacitas;
    redde VERUM;
}

interior b32
_eadem (
               constans ActaLudi* acta,
       constans ActaLudiVoluntas* a,
       constans ActaLudiVoluntas* b)
{
    i32 k;

    per (k = ZEPHYRUM; k < acta->forma.axium; k++)
    {
        si (a->axes[k] != b->axes[k])
        {
            redde FALSUM;
        }
    }
    redde a->actiones == b->actiones;
}

b32
acta_ludi_addere (
                     ActaLudi* acta,
    constans ActaLudiVoluntas* voluntas)
{
    ActumLudi* ultimum = acta->numerus > ZEPHYRUM
        ? &acta->acta[acta->numerus - I] : NIHIL;

    si (   !ultimum || ultimum->iussum
        || ultimum->gradus >= ACTA_LUDI_GRADUS_MAXIMI
        || !_eadem(acta, &ultimum->voluntas, voluntas))
    {
        si (acta->numerus >= acta->capacitas)
        {
            redde FALSUM;
        }
        ultimum            = &acta->acta[acta->numerus++];
        ultimum->voluntas  = *voluntas;
        ultimum->gradus    = ZEPHYRUM;
        ultimum->iussum    = NIHIL;
    }
    ultimum->gradus++;
    acta->gradus++;
    redde VERUM;
}

b32
acta_ludi_iussum_addere (
              ActaLudi* acta,
    constans character* linea)
{
    ActumLudi* a;

    si (   acta->numerus >= acta->capacitas
        || strlen(linea) >= ACTA_LUDI_LINEA - II || strchr(linea, '\n'))
    {
        redde FALSUM;
    }
    a = &acta->acta[acta->numerus];
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->iussum = chorda_ut_cstr(chorda_ex_literis(linea, acta->piscina),
        acta->piscina);
    si (!a->iussum)
    {
        redde FALSUM;
    }
    acta->numerus++;
    redde VERUM;
}

constans character*
acta_ludi_iussum (
    ActaLudi* acta)
{
    si (   acta->lecta >= acta->numerus
        || !acta->acta[acta->lecta].iussum)
    {
        redde NIHIL;
    }
    redde acta->acta[acta->lecta++].iussum;
}

b32
acta_ludi_proxima (
            ActaLudi* acta,
    ActaLudiVoluntas* voluntas)
{
    constans ActumLudi* a;

    memset(voluntas, ZEPHYRUM, magnitudo(*voluntas));
    dum (acta_ludi_iussum(acta))
    {
        perge;
    }
    si (acta->lecta >= acta->numerus)
    {
        redde FALSUM;
    }
    a          = &acta->acta[acta->lecta];
    *voluntas  = a->voluntas;
    acta->peracta++;
    si (acta->peracta >= a->gradus)
    {
        acta->lecta++;
        acta->peracta = ZEPHYRUM;
    }
    redde VERUM;
}


/* ==================================================
 * Textus
 * ================================================== */

/* verbum proximum in loco secat; NIHIL in fine */
interior character*
_verbum (
    character** cursor)
{
    character* v = *cursor;

    v += strspn(v, " \t");
    si (*v == '\0')
    {
        *cursor = v;
        redde NIHIL;
    }
    *cursor = v + strcspn(v, " \t");
    si (**cursor != '\0')
    {
        **cursor = '\0';
        (*cursor)++;
    }
    redde v;
}

interior b32
_integrum (
     character* verbum,
        longus  minimum,
        longus  maximum,
        longus* valor)
{
    character* finis;

    si (!verbum)
    {
        redde FALSUM;
    }
    *valor = strtol(verbum, &finis, X);
    redde *finis == '\0' && *valor >= minimum && *valor <= maximum;
}

/* linea una, NUL finita; vacua aut commentum: gradus ZEPHYRUM */
interior b32
_lineam_legere (
    constans ActaLudiForma* forma,
                 character* linea,
                 ActumLudi* actum)
{
    character* verbum;
       longus  valor;
          i32  k;

    memset(actum, ZEPHYRUM, magnitudo(*actum));
    verbum = _verbum(&linea);
    si (!verbum || *verbum == '#')
    {
        redde VERUM;
    }
    si (!_integrum(verbum, I, (longus)ACTA_LUDI_GRADUS_MAXIMI, &valor))
    {
        redde FALSUM;
    }
    actum->gradus = (i32)valor;
    per (k = ZEPHYRUM; k < forma->axium; k++)
    {
        si (!_integrum(_verbum(&linea), -100, 100, &valor))
        {
            redde FALSUM;
        }
        actum->voluntas.axes[k] = (s32)valor;
    }
    dum ((verbum = _verbum(&linea)) != NIHIL)
    {
        per (k = ZEPHYRUM; forma->actiones && forma->actiones[k]; k++)
        {
            si (strcmp(verbum, forma->actiones[k]) == ZEPHYRUM)
            {
                frange;
            }
        }
        si (!forma->actiones || !forma->actiones[k])
        {
            redde FALSUM;
        }
        actum->voluntas.actiones |= (i32)I << k;
    }
    redde VERUM;
}

b32
acta_ludi_legere (
    ActaLudi* acta,
      chorda  textus,
         i32* linea_prava)
{
    i32 k = ZEPHYRUM;

    acta->numerus  = ZEPHYRUM;
    acta->gradus   = ZEPHYRUM;
    acta->lecta    = ZEPHYRUM;
    acta->peracta  = ZEPHYRUM;
    *linea_prava   = ZEPHYRUM;
    dum (k < textus.mensura)
    {
        character linea[ACTA_LUDI_LINEA];
        ActumLudi actum;
              i32 n = ZEPHYRUM;

        (*linea_prava)++;
        dum (k < textus.mensura && textus.datum[k] != '\n')
        {
            si (n >= ACTA_LUDI_LINEA - I)
            {
                redde FALSUM;
            }
            si (textus.datum[k] != '\r')
            {
                linea[n++] = (character)textus.datum[k];
            }
            k++;
        }
        k++;
        linea[n] = '\0';
        si (linea[ZEPHYRUM] == '!' && linea[I] == ' ')
        {
            si (!acta_ludi_iussum_addere(acta, linea + II))
            {
                redde FALSUM;
            }
            perge;
        }
        si (!_lineam_legere(&acta->forma, linea, &actum))
        {
            redde FALSUM;
        }
        si (actum.gradus > ZEPHYRUM)
        {
            si (acta->numerus >= acta->capacitas)
            {
                redde FALSUM;
            }
            acta->acta[acta->numerus++]  = actum;
            acta->gradus                 += actum.gradus;
        }
    }
    redde VERUM;
}

chorda
acta_ludi_scribere (
    constans ActaLudi* acta,
              Piscina* piscina)
{
            chorda  exitus;
         character* textus;
    memoriae_index  linea      = (memoriae_index)NUMERI_LITTERAE
        * (acta->forma.axium + II);
    memoriae_index capacitas  = I;
               i32 mensura    = ZEPHYRUM;
               i32 k;
               i32 j;

    exitus.datum    = NIHIL;
    exitus.mensura  = ZEPHYRUM;
    per (k = ZEPHYRUM; acta->forma.actiones && acta->forma.actiones[k];
        k++)
    {
        linea += strlen(acta->forma.actiones[k]) + I;
    }
    per (k = ZEPHYRUM; k < acta->numerus; k++)
    {
        capacitas += acta->acta[k].iussum
            ? strlen(acta->acta[k].iussum) + IV : linea;
    }
    textus = (character*)piscina_allocare(piscina, capacitas);
    si (!textus)
    {
        redde exitus;
    }
    per (k = ZEPHYRUM; k < acta->numerus; k++)
    {
        constans ActumLudi* a = &acta->acta[k];

        si (a->iussum)
        {
            mensura += (i32)sprintf(textus + mensura, "! %s\n",
                a->iussum);
            perge;
        }
        mensura += (i32)sprintf(textus + mensura, "%u", a->gradus);
        per (j = ZEPHYRUM; j < acta->forma.axium; j++)
        {
            mensura += (i32)sprintf(textus + mensura, " %d",
                (integer)a->voluntas.axes[j]);
        }
        per (j = ZEPHYRUM; acta->forma.actiones
            && acta->forma.actiones[j]; j++)
        {
            si (a->voluntas.actiones & ((i32)I << j))
            {
                mensura += (i32)sprintf(textus + mensura, " %s",
                    acta->forma.actiones[j]);
            }
        }
        textus[mensura++] = '\n';
    }
    exitus.datum    = (i8*)textus;
    exitus.mensura  = mensura;
    redde exitus;
}
