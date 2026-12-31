/* mores_ludi.c - vide mores_ludi.h */

#include "mores_ludi.h"
#include "filum.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

hic_manens constans ConstitutioMos COMMUNES[] = {
    { "communes.sonus", CONSTITUTIO_NUMERUS,
      offsetof(MoresLudiCommunes, sonus), "0", "10", "1", "Sound" },
    { "communes.musica", CONSTITUTIO_NUMERUS,
      offsetof(MoresLudiCommunes, musica), "0", "10", "1", "Music" },
    { "communes.plena_visio", CONSTITUTIO_VERITAS,
      offsetof(MoresLudiCommunes, plena_visio), NIHIL, NIHIL, NIHIL,
      "Full screen" }
};

/* directorium plagulae creare, plagulam aperire. Fractura ludum non
 * sistit */
interior vacuum
_acta_aperire (
             MoresLudi* m,
    constans character* via)
{
             character  sedes[M];
    constans character* finis = strrchr(via, '/');

    strcpy(m->causa.textus, "the settings file cannot be opened");
    si (finis && finis != via && (memoriae_index)(finis - via) < M)
    {
        memcpy(sedes, via, (memoriae_index)(finis - via));
        sedes[finis - via] = '\0';
        si (!filum_directorium_creare_cum_parentibus(sedes))
        {
            redde;
        }
    }
    m->volumen = volumen_aperire_aut_creare(m->piscina, via);
    si (m->volumen)
    {
        m->acta = constitutio_acta_aperire(m->tabula, CONSTITUTIO_MANUS,
            m->volumen, NIHIL, m->piscina, &m->causa);
    }
    si (m->acta)
    {
        m->causa.textus[ZEPHYRUM] = '\0';
    }
}

b32
mores_ludi_aperire (
                  MoresLudi* m,
         constans character* via,
    constans ConstitutioMos* mei,
                        i32  numerus,
                     vacuum* sedes,
                    Piscina* piscina)
{
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->communes.sonus   = VIII;
    m->communes.musica  = V;
    m->piscina          = piscina;
    m->mutationis           = piscina_generare_dynamicum("mores_ludi",
        IV * M);
    m->tabula           = constitutio_creare(piscina);
    si (   !m->mutationis || !m->tabula
        || !constitutio_mores_instituere(m->tabula, "communes", I,
            COMMUNES, (i32)(magnitudo(COMMUNES)
            / magnitudo(COMMUNES[ZEPHYRUM])), &m->communes, &m->causa)
        || (numerus > ZEPHYRUM && !constitutio_mores_instituere(
            m->tabula, "ludus", I, mei, numerus, sedes, &m->causa)))
    {
        redde FALSUM;
    }
    si (via && via[ZEPHYRUM])
    {
        _acta_aperire(m, via);
    }
    constitutio_ligata_scribere(m->tabula, FALSUM);
    redde constitutio_tabella_initiare(&m->tabella, m->tabula,
        "communes ludus");
}

/* quod lusor legit */
interior vacuum
_valorem_scribere (
    constans ConstitutioDescriptio* d,
         constans ConstitutioValor* v,
                         character  textus[INDEX_LUDI_TEXTUS])
{
    si (d->forma.genus == CONSTITUTIO_VERITAS)
    {
        strcpy(textus, v->numerus ? "on" : "off");
        redde;
    }
    si (d->forma.genus == CONSTITUTIO_FRACTUS)
    {
        sprintf(textus, "%.2f", (f64)v->fractus);
        redde;
    }
    /* sonus 0 "off" legitur, ut veritas */
    si (   v->numerus               == 0 && d->forma.habet_minimum
        && d->forma.minimum.numerus == 0)
    {
        strcpy(textus, "off");
        redde;
    }
    sprintf(textus, "%d", (integer)v->numerus);
}

vacuum
mores_ludi_lineas_addere (
    MoresLudi* m,
    IndexLudi* p,
          i32  primum)
{
    i32 k;

    per (k = ZEPHYRUM; k < m->tabella.numerus; k++)
    {
        ConstitutioDescriptio d;
             ConstitutioValor v = constitutio_valor_ansae(m->tabula,
                 m->tabella.ansae[k]);
                    character textus[INDEX_LUDI_TEXTUS];
                    character valor[INDEX_LUDI_TEXTUS];

        si (!constitutio_describere(m->tabula, m->tabella.ansae[k], &d))
        {
            perge;
        }
        sprintf(textus, "%.*s", (integer)(d.descriptio.mensura
            < INDEX_LUDI_TEXTUS ? d.descriptio.mensura
            : INDEX_LUDI_TEXTUS - I),
            (constans character*)d.descriptio.datum);
        _valorem_scribere(&d, &v, valor);
        (vacuum)index_ludi_valorem(p, primum + k, textus, valor);
    }
}

b32
mores_ludi_mutare (
       MoresLudi* m,
    IndexEventus  e,
             i32  primum,
             s64  tempus)
{
    b32 mutatus;

    si (   e.iussum < primum || e.iussum - primum >= m->tabella.numerus
        || e.directio == 0)
    {
        redde FALSUM;
    }
    piscina_vacare(m->mutationis);
    m->tabella.electa  = e.iussum - primum;
    mutatus            = constitutio_tabella_mutare(&m->tabella,
        e.directio, tempus, m->mutationis);
    constitutio_ligata_scribere(m->tabula, FALSUM);
    redde mutatus;
}

f32
mores_ludi_lucrum (
    i32 gradus)
{
    f32 x = (f32)gradus / (f32)MORES_LUDI_PLENUM;

    /* auris: gradus medius dimidium sonare debet */
    redde x < 1.0f ? x * x : 1.0f;
}

vacuum
mores_ludi_claudere (
    MoresLudi* m)
{
    si (m->acta)
    {
        constitutio_acta_claudere(m->acta);
    }
    si (m->volumen)
    {
        volumen_claudere(m->volumen);
    }
    si (m->tabula)
    {
        constitutio_destruere(m->tabula);
    }
    si (m->mutationis)
    {
        piscina_destruere(m->mutationis);
    }
    memset(m, ZEPHYRUM, magnitudo(*m));
}
