/* saltator_acta.c - vide saltator_acta.h */

#include "saltator_acta.h"
#include <stdio.h>
#include <string.h>

#define LINEA_MAXIMA    540
#define LINEAE_GRADUUM  XLVIII

interior s32
_centesimae (
    f32 x)
{
    f32 c = x * 100.0f;

    c = c > 100.0f ? 100.0f : c < -100.0f ? -100.0f : c;
    redde c >= 0.0f ? (s32)(c + 0.5f) : (s32)(c - 0.5f);
}

f32
saltator_acta_directio (
    f32 x)
{
    redde (f32)_centesimae(x) / 100.0f;
}

b32
saltator_acta_creare (
    SaltatorActa* acta,
         Piscina* piscina)
{
    memset(acta, ZEPHYRUM, magnitudo(*acta));
    acta->acta = (SaltatorActum*)piscina_allocare_ordinatum(piscina,
        SALTATOR_ACTA_MAXIMA * magnitudo(SaltatorActum), VIII);
    si (!acta->acta)
    {
        redde FALSUM;
    }
    acta->piscina    = piscina;
    acta->capacitas  = SALTATOR_ACTA_MAXIMA;
    redde VERUM;
}

b32
saltator_acta_addere (
                 SaltatorActa* acta,
    constans SaltatorVoluntas* voluntas)
{
    SaltatorActum* ultimum = acta->numerus > ZEPHYRUM
        ? &acta->acta[acta->numerus - I] : NIHIL;
              s32 centesimae = _centesimae(voluntas->x);

    si (   !ultimum || ultimum->editio
        || ultimum->centesimae != centesimae
        || ultimum->saltus     != (voluntas->saltus ? VERUM : FALSUM)
        || ultimum->deorsum    != (voluntas->deorsum ? VERUM : FALSUM))
    {
        si (acta->numerus >= acta->capacitas)
        {
            redde FALSUM;
        }
        ultimum              = &acta->acta[acta->numerus++];
        ultimum->gradus      = ZEPHYRUM;
        ultimum->editio      = NIHIL;
        ultimum->centesimae  = centesimae;
        ultimum->saltus      = voluntas->saltus ? VERUM : FALSUM;
        ultimum->deorsum     = voluntas->deorsum ? VERUM : FALSUM;
    }
    ultimum->gradus++;
    acta->gradus++;
    redde VERUM;
}

b32
saltator_acta_editionem_addere (
           SaltatorActa* acta,
     constans character* linea)
{
    SaltatorActum* a;

    si (acta->numerus >= acta->capacitas)
    {
        redde FALSUM;
    }
    a = &acta->acta[acta->numerus++];
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->editio = chorda_ut_cstr(chorda_ex_literis(linea, acta->piscina),
        acta->piscina);
    redde VERUM;
}

constans character*
saltator_acta_editio (
    SaltatorActa* acta)
{
    si (acta->lecta >= acta->numerus)
    {
        redde NIHIL;
    }
    si (!acta->acta[acta->lecta].editio)
    {
        redde NIHIL;
    }
    redde acta->acta[acta->lecta++].editio;
}

b32
saltator_acta_proxima (
        SaltatorActa* acta,
    SaltatorVoluntas* voluntas)
{
    constans SaltatorActum* a;

    memset(voluntas, ZEPHYRUM, magnitudo(*voluntas));
    dum (saltator_acta_editio(acta))
    {
        perge;
    }
    si (acta->lecta >= acta->numerus)
    {
        redde FALSUM;
    }
    a                  = &acta->acta[acta->lecta];
    voluntas->x        = (f32)a->centesimae / 100.0f;
    voluntas->saltus   = a->saltus;
    voluntas->deorsum  = a->deorsum;
    acta->peracta++;
    si (acta->peracta >= a->gradus)
    {
        acta->lecta++;
        acta->peracta = ZEPHYRUM;
    }
    redde VERUM;
}

/* linea una, NUL finita. FALSUM si prava; vacua aut commentum: gradus
 * ZEPHYRUM */
interior b32
_lineam_legere (
    constans character* linea,
         SaltatorActum* actum)
{
    character verba[II][XVI];
      integer gradus      = ZEPHYRUM;
      integer centesimae  = ZEPHYRUM;
      integer lecta;
      integer k;

    memset(actum, ZEPHYRUM, magnitudo(*actum));
    dum (*linea == ' ' || *linea == '\t')
    {
        linea++;
    }
    si (*linea == '\0' || *linea == '#')
    {
        redde VERUM;
    }
    lecta = sscanf(linea, "%d %d %15s %15s", &gradus, &centesimae,
        verba[ZEPHYRUM], verba[I]);
    si (   lecta < II || gradus < I || gradus > 1000000
        || centesimae < -100 || centesimae > 100)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < lecta - II; k++)
    {
        si (strcmp(verba[k], "saltus") == ZEPHYRUM)
        {
            actum->saltus = VERUM;
        }
        alioquin si (strcmp(verba[k], "deorsum") == ZEPHYRUM)
        {
            actum->deorsum = VERUM;
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    actum->gradus      = (i32)gradus;
    actum->centesimae  = (s32)centesimae;
    redde VERUM;
}

b32
saltator_acta_legere (
    SaltatorActa* acta,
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
            character linea[LINEA_MAXIMA];
        SaltatorActum actum;
                  i32 n = ZEPHYRUM;

        (*linea_prava)++;
        dum (k < textus.mensura && textus.datum[k] != '\n')
        {
            si (n < LINEA_MAXIMA - I && textus.datum[k] != '\r')
            {
                linea[n++] = (character)textus.datum[k];
            }
            k++;
        }
        k++;
        linea[n] = '\0';
        si (linea[ZEPHYRUM] == '!' && linea[I] == ' ')
        {
            si (!saltator_acta_editionem_addere(acta, linea + II))
            {
                redde FALSUM;
            }
            perge;
        }
        si (!_lineam_legere(linea, &actum))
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
saltator_acta_scribere (
    constans SaltatorActa* acta,
                  Piscina* piscina)
{
        chorda  exitus;
     character* textus;
memoriae_index  capacitas  = I;
           i32  mensura    = ZEPHYRUM;
           i32  k;

    exitus.datum    = NIHIL;
    exitus.mensura  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < acta->numerus; k++)
    {
        capacitas += acta->acta[k].editio
            ? strlen(acta->acta[k].editio) + IV : LINEAE_GRADUUM;
    }
    textus = (character*)piscina_allocare(piscina, capacitas);
    si (!textus)
    {
        redde exitus;
    }
    per (k = ZEPHYRUM; k < acta->numerus; k++)
    {
        constans SaltatorActum* a = &acta->acta[k];

        si (a->editio)
        {
            mensura += (i32)sprintf(textus + mensura, "! %s\n",
                a->editio);
            perge;
        }
        mensura += (i32)sprintf(textus + mensura, "%u %d%s%s\n",
            a->gradus, (integer)a->centesimae,
            a->saltus ? " saltus" : "", a->deorsum ? " deorsum" : "");
    }
    exitus.datum    = (i8*)textus;
    exitus.mensura  = mensura;
    redde exitus;
}
