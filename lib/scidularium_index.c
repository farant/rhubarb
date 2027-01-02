/* scidularium_index.c - vide scidularium_index.h */

#include "scidularium_index.h"
#include "chorda.h"
#include "filum.h"
#include "internamentum.h"
#include "scidularium_liber.h"
#include "stml.h"
#include <stdio.h>
#include <string.h>

hic_manens constans character* constans LICITA_RADICIS[] = {
    "lingua", "titulus", "fons", "fons_plenus", "picturae", "folia",
    "corium", "charta", NIHIL
};
hic_manens constans character* constans LICITA_PAGINAE[] = {
    "thema", NIHIL
};
hic_manens constans character* constans LICITA_SCIDULAE[] = {
    "id", "scriptura", "forma", "lectio", "sensus", "status", "lamina",
    "umbra", NIHIL
};
hic_manens constans character* constans LICITA_PICTURAE[] = {
    "via", NIHIL
};
hic_manens constans character* constans LICITA_DICTI[] = {
    "scriptura", "sensus", "quis", NIHIL
};
/* ordine ScidulaStatus */
hic_manens constans character* constans STATUS[] = {
    "ignota", "visa", "inventa"
};

interior b32
_tres_numeros (
             character* causa,
    constans StmlNodus* nodus,
    constans character* titulus,
                   f32* numeri)
{
    character alveus[LXIV];
       duplex valores[III];
          i32 k;

    si (   !stml_stricte_textus_integer(nodus, titulus, alveus,
            magnitudo(alveus))
        || sscanf(alveus, "%lf %lf %lf", &valores[ZEPHYRUM],
            &valores[I], &valores[II]) != III)
    {
        redde stml_stricte_recusare(causa, nodus,
            "three numbers are needed in", titulus);
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        si (!(valores[k] >= 0.0 && valores[k] <= 1.0))
        {
            redde stml_stricte_recusare(causa, nodus,
                "numbers from 0 to 1 are needed in", titulus);
        }
        numeri[k] = (f32)valores[k];
    }
    redde VERUM;
}

/* textus necessarius et integer */
interior b32
_textus (
             character* causa,
    constans StmlNodus* nodus,
    constans character* titulus,
             character* alveus,
                   i32  capacitas)
{
    si (!stml_stricte_textus_integer(nodus, titulus, alveus, capacitas))
    {
        redde stml_stricte_recusare(causa, nodus,
            "missing or too long:", titulus);
    }
    redde VERUM;
}

/* textus qui abesse licet, sed non truncari */
interior b32
_textus_liber (
             character* causa,
    constans StmlNodus* nodus,
    constans character* titulus,
             character* alveus,
                   i32  capacitas)
{
    redde !stml_attributum_habet(nodus, titulus)
        || _textus(causa, nodus, titulus, alveus, capacitas);
}

/* via picturae: relativa, numquam ex directorio exiens */
interior b32
_viam_legere (
             character* causa,
    constans StmlNodus* nodus,
    constans character* titulus,
             character* via)
{
    si (!_textus(causa, nodus, titulus, via, SCIDULARII_VIA))
    {
        redde FALSUM;
    }
    si (   via[ZEPHYRUM] == '/' || strstr(via, "..")
        || strchr(via, '\\')
        || strchr(via, ':'))
    {
        redde stml_stricte_recusare(causa, nodus,
            "a path inside the picture folder is needed, not", via);
    }
    redde VERUM;
}

interior b32
_liberum_legere (
             character* causa,
    constans StmlNodus* nodus,
               Scidula* s)
{
    si (stml_stricte_elementum_est(nodus, "pictura"))
    {
        si (s->picturarum >= SCIDULARII_PICTURAE)
        {
            redde stml_stricte_recusare(causa, nodus,
                "too many pictures for", s->id);
        }
        redde stml_stricte_attributa_licita(causa, nodus,
                LICITA_PICTURAE)
            && _viam_legere(causa, nodus, "via",
                s->picturae[s->picturarum++]);
    }
    si (stml_stricte_elementum_est(nodus, "dictum"))
    {
        redde stml_stricte_attributa_licita(causa, nodus, LICITA_DICTI)
            && _textus(causa, nodus, "scriptura", s->dictum,
                magnitudo(s->dictum))
            && _textus(causa, nodus, "sensus", s->dicti_sensus,
                magnitudo(s->dicti_sensus))
            && _textus(causa, nodus, "quis", s->dicti_quis,
                magnitudo(s->dicti_quis));
    }
    redde stml_stricte_recusare(causa, nodus,
        "only <pictura> and <dictum> belong in a card", NIHIL);
}

interior b32
_scidulam_legere (
    character* causa,
    StmlNodus* nodus,
      Scidula* s)
{
    character status[XVI];
    character lamina[XVI];
          i32 k;
          i32 n = stml_numerus_liberorum(nodus);

    si (   !stml_stricte_attributa_licita(causa, nodus, LICITA_SCIDULAE)
        || !_textus(causa, nodus, "id", s->id, magnitudo(s->id))
        || !_textus(causa, nodus, "status", status, magnitudo(status)))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < III && strcmp(status, STATUS[k])
        != ZEPHYRUM; k++)
    {
    }
    si (k == III)
    {
        redde stml_stricte_recusare(causa, nodus,
            "status is inventa, visa or ignota, not", status);
    }
    s->status = (ScidulaStatus)k;
    si (stml_stricte_textus(nodus, "lamina", lamina, magnitudo(lamina)))
    {
        s->lamina = strcmp(lamina, "verum") == ZEPHYRUM;
        si (!s->lamina && strcmp(lamina, "falsum") != ZEPHYRUM)
        {
            redde stml_stricte_recusare(causa, nodus,
                "lamina is verum or falsum, not", lamina);
        }
    }
    si (   !_textus_liber(causa, nodus, "scriptura", s->scriptura,
            magnitudo(s->scriptura))
        || !_textus_liber(causa, nodus, "forma", s->forma,
            magnitudo(s->forma))
        || !_textus_liber(causa, nodus, "lectio", s->lectio,
            magnitudo(s->lectio))
        || !_textus_liber(causa, nodus, "sensus", s->sensus,
            magnitudo(s->sensus))
        || (stml_attributum_habet(nodus, "umbra")
            && !_viam_legere(causa, nodus, "umbra", s->umbra)))
    {
        redde FALSUM;
    }
    si (   s->status == SCIDULA_INVENTA && (!s->scriptura[ZEPHYRUM]
        || !s->sensus[ZEPHYRUM]))
    {
        redde stml_stricte_recusare(causa, nodus,
            "a found card needs scriptura and sensus:", s->id);
    }
    si (s->status == SCIDULA_VISA && !s->umbra[ZEPHYRUM])
    {
        redde stml_stricte_recusare(causa, nodus,
            "a seen thing needs its outline (umbra):", s->id);
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        StmlNodus* l = stml_liberum_ad_indicem(nodus, k);

        si (   l && l->genus == STML_NODUS_ELEMENTUM
            && !_liberum_legere(causa, l, s))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_paginam_legere (
    ScidulariumIndex* index,
           StmlNodus* nodus)
{
    i32 p        = index->paginarum;
    i32 loculus  = ZEPHYRUM;
    i32 n        = stml_numerus_liberorum(nodus);
    i32 k;

    si (   !stml_stricte_elementum_est(nodus, "pagina")
        || p >= index->foliorum * II)
    {
        redde stml_stricte_recusare(index->causa, nodus,
            "only <pagina> belongs here, two for each sheet (folia)",
            NIHIL);
    }
    si (   !stml_stricte_attributa_licita(index->causa, nodus,
            LICITA_PAGINAE)
        || !_textus(index->causa, nodus, "thema", index->themata[p],
            magnitudo(index->themata[p])))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        StmlNodus* l = stml_liberum_ad_indicem(nodus, k);

        si (!l || l->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (   !stml_stricte_elementum_est(l, "scidula")
            || loculus >= SCIDULARII_LOCULI)
        {
            redde stml_stricte_recusare(index->causa, l,
                "a page holds at most four <scidula>", NIHIL);
        }
        si (!_scidulam_legere(index->causa, l,
            &index->loculi[p][loculus++]))
        {
            redde FALSUM;
        }
    }
    index->paginarum++;
    redde VERUM;
}

b32
scidularium_indicem_ex_textu (
    ScidulariumIndex* index,
              chorda  textus,
             Piscina* piscina)
{
    StmlResultus r;
             f32 folia = 0.0f;
             i32 n;
             i32 k;

    memset(index, ZEPHYRUM, magnitudo(*index));
    r = stml_legere(textus, piscina, internamentum_creare(piscina));
    si (!r.successus || !r.elementum_radix)
    {
        sprintf(index->causa, "line %u: this is not valid STML",
            r.linea_erroris);
        redde FALSUM;
    }
    si (!stml_stricte_elementum_est(r.elementum_radix, "scidularium"))
    {
        redde stml_stricte_recusare(index->causa, r.elementum_radix,
            "the file must start with <scidularium>", NIHIL);
    }
    si (   !stml_stricte_attributa_licita(index->causa,
            r.elementum_radix, LICITA_RADICIS)
        || !_textus(index->causa, r.elementum_radix, "lingua",
            index->lingua, magnitudo(index->lingua))
        || !_textus(index->causa, r.elementum_radix, "titulus",
            index->titulus, magnitudo(index->titulus))
        || !_textus(index->causa, r.elementum_radix, "fons",
            index->fons, magnitudo(index->fons))
        || (   stml_attributum_habet(r.elementum_radix, "fons_plenus")
            && !_viam_legere(index->causa, r.elementum_radix,
                "fons_plenus", index->fons_plenus))
        || (   stml_attributum_habet(r.elementum_radix, "picturae")
            && !_viam_legere(index->causa, r.elementum_radix,
                "picturae", index->picturae))
        || !_tres_numeros(index->causa, r.elementum_radix, "corium",
            index->corium)
        || !_tres_numeros(index->causa, r.elementum_radix, "charta",
            index->charta)
        || !stml_stricte_numerus(index->causa, r.elementum_radix,
            "folia", 0.0f, 1.0f, (f32)LIBRI_FOLIA_MAXIMA, &folia))
    {
        redde FALSUM;
    }
    index->foliorum = (i32)folia;
    si (index->foliorum == ZEPHYRUM)
    {
        redde stml_stricte_recusare(index->causa, r.elementum_radix,
            "the number of sheets (folia) is missing", NIHIL);
    }
    n = stml_numerus_liberorum(r.elementum_radix);
    per (k = ZEPHYRUM; k < n; k++)
    {
        StmlNodus* l = stml_liberum_ad_indicem(r.elementum_radix, k);

        si (   l && l->genus == STML_NODUS_ELEMENTUM
            && !_paginam_legere(index, l))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
scidularium_indicem_legere (
      ScidulariumIndex* index,
    constans character* via,
               Piscina* piscina)
{
    chorda textus = filum_legere_totum(via, piscina);

    si (textus.mensura == ZEPHYRUM)
    {
        memset(index, ZEPHYRUM, magnitudo(*index));
        strcpy(index->causa, "the file is missing or empty");
        redde FALSUM;
    }
    redde scidularium_indicem_ex_textu(index, textus, piscina);
}

constans Scidula*
scidularium_scidula (
    constans ScidulariumIndex* index,
                          i32  locus)
{
    redde locus < index->paginarum * SCIDULARII_LOCULI
        ? &index->loculi[locus / SCIDULARII_LOCULI]
            [locus % SCIDULARII_LOCULI] : NIHIL;
}

b32
scidularium_viam_picturae (
    constans ScidulariumIndex* index,
             constans Scidula* scidula,
                          i32  numerus,
                    character* via)
{
    i32 n = (i32)strlen(index->picturae);
    i32 k;

    via[ZEPHYRUM] = '\0';
    si (   n == ZEPHYRUM || scidula->sensus[ZEPHYRUM] == '\0'
        || n + strlen(scidula->sensus) + XVI > SCIDULARII_VIA)
    {
        redde FALSUM;
    }
    strcpy(via, index->picturae);
    per (k = ZEPHYRUM; scidula->sensus[k] != '\0'; k++)
    {
        character c = scidula->sensus[k];

        via[n++] = c == ' ' ? '-' : c >= 'A' && c <= 'Z'
            ? (character)(c - 'A' + 'a') : c;
    }
    sprintf(via + n, "-%u.png", numerus);
    redde VERUM;
}
