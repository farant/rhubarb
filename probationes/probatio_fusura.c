/* probatio_fusura.c - plagulae fontium et lineamenta eorum
 *
 * Valores exspectati ex fonttools (2026-12-30) in fixis eisdem lecti,
 * non ex codice nostro. Deinde plagulae CORRUPTAE: octeti mutati aut
 * plagula praecisa numquam extra memoriam legunt (sub ASan significat)
 * neque sine fine currunt.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "fusura.h"
#include "lineamenta.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define DIRECTORIUM "probationes/fixa/fusura/"
#define MUTATIONES  300u

nomen structura {
    constans character* via;
                   i32  genus;
                   i32  unitates;
                   i32  glyphae;
                   s32  runa;         /* runa una et mensurae eius */
                   i32  glypha;
                   s32  progressus;
                   s32  margo;
} CasusFontis;

hic_manens constans CasusFontis FONTES[] = {
    { "cardo.ttf", FUSURA_LINEAMENTA_GLYF, 2048u, 145u,
        0x1FC6, 135u, 1071, 55 },
    { "hebraica.ttf", FUSURA_LINEAMENTA_GLYF, 1000u, 14u,
        0x05D0, 2u, 589, 52 },
    { "phoenicia.ttf", FUSURA_LINEAMENTA_GLYF, 1000u, 13u,
        0x10900, 2u, 820, 39 },
    { "iaponica.otf", FUSURA_LINEAMENTA_CFF, 1000u, 45u,
        0x795E, 39u, 1000, 19 },
    { "sinica-simplex.otf", FUSURA_LINEAMENTA_CFF, 1000u, 18u,
        0x76F4, 13u, 1000, 46 },
    { "sinica-vetus.otf", FUSURA_LINEAMENTA_CFF, 1000u, 18u,
        0x9AA8, 15u, 1000, 79 },
    { "coreana.otf", FUSURA_LINEAMENTA_CFF, 1000u, 26u,
        0xD55C, 24u, 920, 52 }
};

#define FONTES_NUMERUS (magnitudo(FONTES) / magnitudo(FONTES[0]))

interior chorda
_legere (
    constans character* titulus,
               Piscina* piscina)
{
    character via[CC];

    sprintf(via, "%s%s", DIRECTORIUM, titulus);
    redde filum_legere_totum(via, piscina);
}

interior vacuum
_probare_mensuras (
    CredoContextus* c)
{
           Piscina* piscina = c->piscina;
    memoriae_index  k;

    per (k = ZEPHYRUM; k < FONTES_NUMERUS; k++)
    {
        constans CasusFontis* e       = &FONTES[k];
                      chorda  octeti  = _legere(e->via, piscina);
                      Fusura  f;
                         i32  glypha;

        imprimere("  %s\n", e->via);
        CREDO_VERUM(fusura_aperire(&f, octeti.datum, octeti.mensura,
            ZEPHYRUM) == FUSURA_BONA);
        CREDO_AEQUALIS_I32((i32)f.genus, e->genus);
        CREDO_AEQUALIS_I32(f.unitates, e->unitates);
        CREDO_AEQUALIS_I32(f.glyphae, e->glyphae);
        glypha = fusura_glypha(&f, e->runa);
        CREDO_AEQUALIS_I32(glypha, e->glypha);
        CREDO_AEQUALIS_S32(fusura_progressus(&f, glypha),
            e->progressus);
        CREDO_AEQUALIS_S32(fusura_margo(&f, glypha), e->margo);
        /* absens, invalida, extra Unicode: glypha ZEPHYRUM */
        CREDO_AEQUALIS_I32(fusura_glypha(&f, 0x2603), ZEPHYRUM);
        CREDO_AEQUALIS_I32(fusura_glypha(&f, -I), ZEPHYRUM);
        CREDO_AEQUALIS_I32(fusura_glypha(&f, 0x110000), ZEPHYRUM);
    }
}

interior vacuum
_probare_lineamenta (
    CredoContextus* c)
{
           Piscina* piscina = c->piscina;
    memoriae_index  k;
        Lineamenta  l;

    lineamenta_initiare(&l, piscina);
    per (k = ZEPHYRUM; k < FONTES_NUMERUS; k++)
    {
        chorda octeti = _legere(FONTES[k].via, piscina);
        Fusura f;
           i32 g;
           i32 fractae = ZEPHYRUM;

        si (fusura_aperire(&f, octeti.datum, octeti.mensura, ZEPHYRUM)
            != FUSURA_BONA)
        {
            CREDO_CULPA("fons non apertus");
            perge;
        }
        per (g = ZEPHYRUM; g < f.glyphae; g++)
        {
            si (!lineamenta_glyphae(&l, &f, g))
            {
                fractae++;
            }
        }
        CREDO_AEQUALIS_I32(fractae, ZEPHYRUM);
        CREDO_VERUM(lineamenta_glyphae(&l, &f, FONTES[k].glypha));
        CREDO_MAIOR_I32(l.iussa_numerus, III);
        CREDO_AEQUALIS_I32((i32)l.iussa[ZEPHYRUM], LINEAMENTA_MOTUS);
        CREDO_FALSUM(lineamenta_glyphae(&l, &f, f.glyphae));
        CREDO_AEQUALIS_I32(l.iussa_numerus, ZEPHYRUM);
    }
}

interior i32
_sors (
    i32* semen)
{
    *semen = *semen * 1664525u + 1013904223u;
    redde *semen >> VIII;
}

/* Fons corruptus aut recusatur aut totus percurritur */
interior vacuum
_percurrere (
    constans i8* octeti,
            i32  mensura,
     Lineamenta* l)
{
    Fusura f;
       i32 g;
       s32 r;

    si (fusura_aperire(&f, octeti, mensura, ZEPHYRUM) != FUSURA_BONA)
    {
        redde;
    }
    per (g = ZEPHYRUM; g < f.glyphae && g < CCLVI; g++)
    {
        (vacuum)lineamenta_glyphae(l, &f, g);
        (vacuum)fusura_progressus(&f, g);
        (vacuum)fusura_margo(&f, g);
    }
    per (r = ZEPHYRUM; r < 0x11000; r += XVII)
    {
        (vacuum)fusura_glypha(&f, r);
    }
}

interior vacuum
_probare_corruptas (
    CredoContextus* c)
{
           Piscina* piscina = c->piscina;
    memoriae_index  k;
               i32  semen = 20261230u;
        Lineamenta  l;

    lineamenta_initiare(&l, piscina);
    CREDO_VERUM(fusura_aperire((Fusura*)piscina_allocare(piscina,
        magnitudo(Fusura)), NIHIL, ZEPHYRUM, ZEPHYRUM) != FUSURA_BONA);
    per (k = ZEPHYRUM; k < FONTES_NUMERUS; k++)
    {
        chorda  octeti = _legere(FONTES[k].via, piscina);
            i8* copia  = (i8*)piscina_allocare(piscina,
                (memoriae_index)octeti.mensura + I);
           i32 m;

        per (m = ZEPHYRUM; m < MUTATIONES; m++)
        {
            i32 vices = I + _sors(&semen) % VIII;
            i32 finis = octeti.mensura;

            memcpy(copia, octeti.datum,
                (memoriae_index)octeti.mensura);
            dum (vices > ZEPHYRUM)
            {
                /* dimidium mutationum in capite: ibi indices sunt */
                i32 ambitus = (vices & I) ? 1024u : octeti.mensura;

                copia[_sors(&semen) % ambitus] = (i8)(_sors(&semen)
                    & 0xFFu);
                vices--;
            }
            si (m % V == ZEPHYRUM)
            {
                finis = _sors(&semen) % octeti.mensura;
            }
            _percurrere(copia, finis, &l);
        }
    }
    CREDO_VERUM(VERUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "mensurae", _probare_mensuras, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "lineamenta", _probare_lineamenta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "plagulae corruptae", _probare_corruptas, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("fusura", SECTIONES);
}
