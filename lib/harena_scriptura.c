/* harena_scriptura.c - vide harena_scriptura.h */

#include "harena_scriptura.h"
#include "harena_tactus.h"
#include "commilito_sermones.h"
#include "personae_ludi.h"
#include "chorda.h"
#include "harena_merces_scriptura.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATITUDO         HARENA_SCRIPTURAE_LATITUDO
#define ALTITUDO         HARENA_SCRIPTURAE_ALTITUDO
#define SUMMI_FINIS      XL      /* textus medii summi bullis cedunt */
#define SUMMI_TACTUS     XIV
#define CHARTA_TACTUS_Y  XXIX    /* sub cordibus: pollex dexter imum
                                  * tenet */
#define LINEA            CLXX    /* vitae gigantis pixela */
#define LINEAE_PLURIUM   LXX      /* cuiusque, cum plures sunt */
#define LINEARUM_SPATIUM VIII
#define MONITI_GRADUS    240u
#define LINEA_SIGNI      LXXX     /* vitae signi pixela */
#define COMMILITONIS_GRADUS CDLXXX  /* quamdiu munus legatur */
/* loquens tot pixelis extra schirmum adhuc iuxta oram auditur */
#define EXTRA            70
/* in solo novo tenebrae recedunt */
#define ADVENTUS_GRADUS  XXX

vacuum
harena_scriptura_textum (
        HarenaScriptura* s,
                    i32  x,
                    i32  y,
                    i32  color,
     constans character* textus)
{
    chorda c = chorda_ex_literis(textus, s->piscina);

    tabula_pixelorum_pingere_chordam(s->tabula, x + I, y + I, c,
        RGB(X, XIV, XX));
    tabula_pixelorum_pingere_chordam(s->tabula, x, y, c, color);
}

vacuum
harena_scriptura_linea (
        HarenaScriptura* s,
                    i32  y,
                    b32  medium,
                    i32  color,
     constans character* textus)
{
    i32 longitudo;

    si (s->tactus)
    {
        textus = harena_tactus_textus(textus);
    }
    longitudo = (i32)strlen(textus) * VI;
    y = medium ? harena_scriptura_summum(s, y) : y;
    harena_scriptura_textum(s, medium ? (LATITUDO - longitudo) / II
        : VI, y, color, textus);
}

i32
harena_scriptura_summum (
    constans HarenaScriptura* s,
                         i32  y)
{
    redde s->tactus && y < SUMMI_FINIS ? y + SUMMI_TACTUS : y;
}

/* cor septem pixelorum */
interior vacuum
_cor_pingere (
    HarenaScriptura* s,
       i32  x,
       i32  y,
       i32  color)
{
    hic_manens constans character* constans FORMA[] = {
        ".##.##.", "#######", "#######", ".#####.", "..###..", "...#..."
    };
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < VI; j++)
    {
        per (k = ZEPHYRUM; k < VII; k++)
        {
            si (FORMA[j][k] != '#')
            {
                perge;
            }
            tabula_pixelorum_ponere_pixelum(s->tabula,
                x + k + I, y + j + I, RGB(X, XIV, XX));
        }
    }
    per (j = ZEPHYRUM; j < VI; j++)
    {
        per (k = ZEPHYRUM; k < VII; k++)
        {
            si (FORMA[j][k] == '#')
            {
                tabula_pixelorum_ponere_pixelum(s->tabula,
                    x + k, y + j, color);
            }
        }
    }
}

/* charta parva cubiculorum visorum, in angulo imo dextro */
interior vacuum
_chartam_pingere (
    HarenaScriptura* s,
    constans HarenaHypogeum* h,
    s32 castra)
{
                        i32 origo_x = s->tactus ? VI
                            : LATITUDO - XLVIII;
                        i32 origo_y = s->tactus ? CHARTA_TACTUS_Y
                            : ALTITUDO - XXXVI;
                        i32 x;
                        i32 y;
                        s32 k;

    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
         constans HypogeumCubiculum* c    = &h->solum.cubicula[k];
                                b32  hic  = k == h->cubiculum
                                    || k == h->cubiculum_socii;
                                i32 color;

        si (!harena_hypogeum_patet(h, k))
        {
            perge;
        }
        color = hic ? RGB(CCL, CCXL, CLXXX) : (h->visa[k]
            ? RGB(CXX, CXL, CLX) : RGB(LX, LXXII, LXXXVI));
        si (!hic && h->visa[k] && k == h->solum.demersum)
        {
            color = RGB(XC, CC, CCX);
        }
        si (!hic && k == h->solum.sacellum && !h->sacellum)
        {
            color = RGB(CCL, CCXX, CXL);
        }
        si (   !hic && ((k == h->solum.thesaurus && !h->thesaurus)
            || (k == h->solum.saltus && !h->merces)))
        {
            color = RGB(CC, CXL, LX);
        }
        si (!hic && k == castra)
        {
            color = RGB(CCXXX, CX, XC);
        }
        per (y = ZEPHYRUM; y < VIII; y++)
        {
            per (x = ZEPHYRUM; x < VIII; x++)
            {
                tabula_pixelorum_ponere_pixelum(s->tabula,
                    origo_x + (i32)c->quadrum_x * X + x,
                    origo_y + (i32)c->quadrum_z * X + y, color);
            }
        }
    }
    per (k = ZEPHYRUM; k < h->solum.ostiorum; k++)
    {
        constans HypogeumOstium* o = &h->solum.ostia[k];
                            i32  color = k == h->solum.porta
                                && !h->porta
                                ? RGB(CCXL, CXC, LXX)
                                : RGB(CXX, CXL, CLX);

        si (!h->visa[o->a] && !h->visa[o->b])
        {
            perge;
        }
        /* medium ostii in charta: X pixeli per quadrum */
        per (y = ZEPHYRUM; y < II; y++)
        {
            per (x = ZEPHYRUM; x < II; x++)
            {
                tabula_pixelorum_ponere_pixelum(s->tabula,
                    origo_x + (i32)o->x * X / XII - II + x,
                    origo_y + (i32)o->z * X / XII - II + y, color);
            }
        }
    }
}

interior vacuum
_clavem_pingere (
    HarenaScriptura* s,
       i32  x,
       i32  y)
{
    hic_manens constans character* constans FORMA[] = {
        ".###.......", "##.########", "##.########", ".###...##.#"
    };
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < IV; j++)
    {
        per (k = ZEPHYRUM; k < XI; k++)
        {
            si (FORMA[j][k] == '#')
            {
                tabula_pixelorum_ponere_pixelum(s->tabula,
                    x + k, y + j, RGB(CCLV, CCX, XC));
            }
        }
    }
}

interior vacuum
_lineam_pingere (
    HarenaScriptura* s,
                i32  x,
                i32  y,
                i32  latitudo,
                i32  altitudo,
                i32  color)
{
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < altitudo; j++)
    {
        per (k = ZEPHYRUM; k < latitudo; k++)
        {
            tabula_pixelorum_ponere_pixelum(s->tabula, x + k,
                y + j, color);
        }
    }
}

/* quod modo amisit paulisper pallet; notae ubi gradus novus incipit.
 * @visa ordinem servat */
interior vacuum
_vitam_gigantis_pingere (
        HarenaScriptura* s,
         constans Gigas* g,
         constans Pugna* p,
    constans GigasMores* mores,
                    s32* visa,
                    i32  x,
                    i32  y,
                    i32  linea)
{
    i32 color = gigas_apertus(g) ? RGB(CCLV, CCXX, C)
        : RGB(CCX, LXX, LX);
    i32 k;

    si (g->actus == GIGAS_DORMIT)
    {
        *visa = g->vita;             /* cum evigilat, inde sequitur */
    }
    si (*visa > g->vita && p->passus % II)
    {
        *visa -= (*visa - g->vita) / XX + I;
    }
    *visa = *visa < g->vita ? g->vita : *visa;
    si (s->tacet || s->pausa || g->actus == GIGAS_DORMIT)
    {
        redde;
    }
    _lineam_pingere(s, x - I, y - I, linea + II, VII,
        RGB(X, XIV, XX));
    _lineam_pingere(s, x, y, linea, V, RGB(LX, LXV,
        LXXV));
    _lineam_pingere(s, x, y, (i32)((f32)*visa
        / (f32)g->vita_summa * (f32)linea), V, RGB(CCXL,
        CCXXX, CC));
    _lineam_pingere(s, x, y, (i32)((f32)g->vita
        / (f32)g->vita_summa * (f32)linea), V, color);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 pars = k ? mores->gradus_iii
            : mores->gradus_ii;

        _lineam_pingere(s, x + (i32)(pars * (f32)linea),
            y, I, V, RGB(X, XIV, XX));
    }
}

vacuum
harena_scriptura_gigantes (
         HarenaScriptura* s,
          constans Gigas* g,
                     i32  numerus,
          constans Pugna* p,
     constans GigasMores* mores)
{
    hic_manens constans character* constans TITULI[II][II] = {
        { "Mossy Golem", "Mossy Golem is worn out: strike!" },
        { "Troll", "The troll is worn out: strike!" }
    };
    constans character* titulus;
    b32 apertus   = FALSUM;
    b32 vigilat   = FALSUM;
    i32 y         = ALTITUDO - XII;
    i32 linea     = numerus > I ? LINEAE_PLURIUM : LINEA;
    i32 latitudo  = numerus * linea + (numerus - I) * LINEARUM_SPATIUM;
    i32 k;

    si (numerus > GIGANTES_MAXIMI || numerus == ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   g[k].actus == GIGAS_MORITUR
            && p->exitus  != PUGNA_PUGNATUR && numerus == I)
        {
            redde;
        }
        apertus = apertus || gigas_apertus(&g[k]);
        vigilat = vigilat || g[k].actus != GIGAS_DORMIT;
        _vitam_gigantis_pingere(s, &g[k], p, mores, &s->vitae_visae[k],
            (LATITUDO - latitudo) / II + k * (linea + LINEARUM_SPATIUM),
            y, linea);
    }
    si (s->tacet || s->pausa || !vigilat)
    {
        redde;
    }
    titulus = TITULI[g->genus == GIGAS_TRUX ? I : ZEPHYRUM][apertus
        ? I : ZEPHYRUM];
    si (numerus > I)
    {
        titulus = apertus ? "One is worn out: strike!"
            : (numerus > II ? "Three Trolls" : "Two Trolls");
    }
    harena_scriptura_linea(s, y - XI, VERUM, apertus
        ? RGB(CCLV, CCXX, CXX) : RGB(CCL, CCL, CCXL), titulus);
}

vacuum
harena_scriptura_gigas (
        HarenaScriptura* s,
         constans Gigas* g,
         constans Pugna* p,
    constans GigasMores* mores)
{
    harena_scriptura_gigantes(s, g, I, p, mores);
}

vacuum
harena_scriptura_saltus (
          HarenaScriptura* s,
    constans HarenaSaltus* saltus,
           constans Pugna* p,
                      i32  adventus)
{
                      i32 color  = RGB(CCLV, CCXX, CXX);
                character textus[C];

    sprintf(textus, "Floor %d", saltus->profunditas);
    tabula_pixelorum_pingere_chordam(s->tabula,
        LATITUDO - VI - (i32)strlen(textus) * VI, VI,
        chorda_ex_literis(textus, s->piscina), RGB(CCL, CCL,
        CCXL));
    si (   s->tacet || s->pausa
        || p->exitus != PUGNA_PUGNATUR)
    {
        redde;
    }
    si (saltus->levatio > 0.0f)
    {
        harena_scriptura_linea(s, L, VERUM, color, "Helping up...");
    }
    alioquin si (   p->athletarum > I
                 && (p->athletae[ZEPHYRUM].actus == PUGNA_IACET
                 || p->athletae[I].actus == PUGNA_IACET))
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCXL, C, C),
            "Stand beside your friend to help them up");
    }
    alioquin si (adventus < MONITI_GRADUS)
    {
        harena_scriptura_linea(s, CXXXIX, VERUM, color,
            "Run and jump to the stairs on the far right");
        harena_scriptura_linea(s, CL, VERUM, color,
            "A fall costs a heart. Lanterns bring you back.");
        harena_scriptura_linea(s, CLXI, VERUM, color,
            "Dash in the air to reach further: K or gamepad B");
    }
}

vacuum
harena_scriptura_carrus (
               HarenaScriptura* s,
         constans HarenaCarrus* carrus,
                constans Pugna* p,
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium,
                           i32  adventus)
{
                       i32  color = RGB(CCLV, CCXX, CXX);
                 character  textus[C];
                       f32  x       = carrus->corpora[ZEPHYRUM].x;
    constans HarenaSemitae* semitae = harena_carrus_semitae(
        &carrus->campus, x);
    constans HarenaSemitarumPars* pars = semitae
        ? harena_semitarum_pars(semitae, x) : NIHIL;

    sprintf(textus, "Floor %d", carrus->profunditas);
    tabula_pixelorum_pingere_chordam(s->tabula,
        LATITUDO - VI - (i32)strlen(textus) * VI, VI,
        chorda_ex_literis(textus, s->piscina), RGB(CCL, CCL, CCXL));
    si (merces && mercium)
    {
        harena_merces_scribere(merces, mercium, p, s->tabula,
            s->piscina, FALSUM);
    }
    si (s->tacet || s->pausa || p->exitus != PUGNA_PUGNATUR)
    {
        redde;
    }
    si (   p->athletarum > I && (p->athletae[ZEPHYRUM].actus
        == PUGNA_IACET || p->athletae[I].actus == PUGNA_IACET))
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCXL, C, C),
            "Your friend comes back at the next lantern");
    }
    alioquin si (semitae && x < semitae->ordines[ZEPHYRUM].x)
    {
        harena_scriptura_linea(s, CL, VERUM, color,
            "Left and right change rails");
        harena_scriptura_linea(s, CLXI, VERUM, color,
            "Jump the rocks, hold down to duck, dodge the wagons");
    }
    alioquin si (   pars && pars->genus == HARENA_SEMITAE_FRACTAE
                 && x < pars->x_agendi)
    {
        harena_scriptura_linea(s, CLXI, VERUM, color,
            "Broken tracks ahead: stay on the ones that go on");
    }
    alioquin si (   pars && pars->genus == HARENA_SEMITAE_DIVISAE
                 && x < pars->x_agendi)
    {
        harena_scriptura_linea(s, CLXI, VERUM, color,
            "Pick your way: more acorns, more trouble");
    }
    alioquin si (adventus < MONITI_GRADUS && !semitae)
    {
        harena_scriptura_linea(s, CL, VERUM, color,
            "Jump the gaps and the rocks");
        harena_scriptura_linea(s, CLXI, VERUM, color,
            "The longer you hold, the higher you jump");
    }
}

i32
harena_scripturae_vis_carri (
    constans HarenaCarrus* carrus,
                      i32  adventus)
{
    i32 vis;

    si (carrus->finis > ZEPHYRUM)
    {
        vis = carrus->finis * CCLV / (HARENA_CARRUS_FINIS + I);
        redde vis > CCLV ? CCLV : vis;
    }
    redde adventus < ADVENTUS_GRADUS
        ? CCLV - adventus * CCLV / ADVENTUS_GRADUS : ZEPHYRUM;
}

i32
harena_scripturae_vis_circi (
    constans HarenaCircus* circus,
                      i32  adventus)
{
    i32 vis;

    si (circus->finis + XL > HARENA_CIRCI_FINIS)
    {
        vis = (circus->finis + XL - HARENA_CIRCI_FINIS) * CCLV / XL;
        redde vis > CCLV ? CCLV : vis;
    }
    redde adventus < ADVENTUS_GRADUS
        ? CCLV - adventus * CCLV / ADVENTUS_GRADUS : ZEPHYRUM;
}

i32
harena_scripturae_vis_furti (
    constans HarenaFurtum* furtum,
                      i32  adventus)
{
    i32 vis;

    si (furtum->finis + XL > FURTI_FINIS)
    {
        vis = (furtum->finis + XL - FURTI_FINIS) * CCLV / XL;
        redde vis > CCLV ? CCLV : vis;
    }
    redde adventus < ADVENTUS_GRADUS
        ? CCLV - adventus * CCLV / ADVENTUS_GRADUS : ZEPHYRUM;
}

/* textus magnus in medio, cum umbra */
interior vacuum
_magnum_pingere (
        HarenaScriptura* s,
                    i32  x,
                    i32  y,
                    i32  scala,
                    i32  color,
     constans character* textus)
{
    chorda c = chorda_ex_literis(textus, s->piscina);

    tabula_pixelorum_pingere_chordam_scalatam(s->tabula, x + II, y + II,
        c, RGB(X, XIV, XX), scala);
    tabula_pixelorum_pingere_chordam_scalatam(s->tabula, x, y, c, color,
        scala);
}

interior vacuum
_punctum_chartae (
              HarenaScriptura* s,
        constans HarenaCircus* circus,
                          f32  x,
                          f32  z,
                          i32  radius,
                          i32  color)
{
    f32 u;
    f32 v;
    i32 j;
    i32 k;

    harena_circi_chartam_legere(&circus->campus, x, z, &u, &v);
    per (j = ZEPHYRUM; j < radius; j++)
    {
        per (k = ZEPHYRUM; k < radius; k++)
        {
            tabula_pixelorum_ponere_pixelum(s->tabula, (s->tactus
                ? VI : LATITUDO - LX) + (i32)(u * 50.0f) + k,
                (s->tactus ? CHARTA_TACTUS_Y : ALTITUDO - LX)
                + (i32)(v * 50.0f) + j, color);
        }
    }
}

vacuum
harena_scriptura_circus (
               HarenaScriptura* s,
         constans HarenaCircus* circus,
                constans Pugna* p,
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium,
                           i32  adventus)
{
    hic_manens constans character* constans ORDINES[HARENA_CIRCI_CURRUS]
        = { "1st", "2nd", "3rd", "4th", "5th", "6th" };
      constans HarenaCircusCurrus* q      = &circus->currus[ZEPHYRUM];
              constans Curriculum* via    = &circus->campus.via;
                              i32  aurum  = RGB(CCLV, CCXX, CXX);
                              i32  albus  = RGB(CCL, CCL, CCXL);
                              i32  color = q->ordo == ZEPHYRUM ? aurum
                                  : albus;
                             i32 k;
                             i32 n;
                       character textus[C];

    sprintf(textus, "Floor %d", circus->profunditas);
    tabula_pixelorum_pingere_chordam(s->tabula,
        LATITUDO - VI - (i32)strlen(textus) * VI, VI,
        chorda_ex_literis(textus, s->piscina), albus);
    sprintf(textus, "Lap %u/%u", q->gyrus, HARENA_CIRCI_GYRI);
    tabula_pixelorum_pingere_chordam(s->tabula,
        LATITUDO - VI - (i32)strlen(textus) * VI, XVI,
        chorda_ex_literis(textus, s->piscina), albus);
    si (merces && mercium)
    {
        harena_merces_scribere(merces, mercium, p, s->tabula,
            s->piscina, FALSUM);
    }
    si (s->tacet)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < via->numerus; k += II)
    {
        _punctum_chartae(s, circus, via->exempla[k].x,
            via->exempla[k].z, I, RGB(CLX, CLXX, CLXXXV));
    }
    per (k = HARENA_CIRCI_CURRUS; k > ZEPHYRUM; k--)
    {
        _punctum_chartae(s, circus, circus->currus[k
            - I].corpus.locus.x,
            circus->currus[k - I].corpus.locus.z, k <= p->athletarum
            ? III : II, k == I ? RGB(CCLV, XC, LXX)
            : k <= p->athletarum ? RGB(XC, CLXX, CCLV) : aurum);
    }
    si (s->pausa)
    {
        redde;
    }
    si (circus->passus < HARENA_CIRCI_PRAELUDIUM)
    {
        n = HARENA_CIRCI_PRAELUDIUM - circus->passus;
        si (n <= HARENA_CIRCI_NUMERUS)
        {
            sprintf(textus, "%u", (n - I) / (HARENA_CIRCI_NUMERUS / III)
                + I);
            _magnum_pingere(s, LATITUDO / II - XII, L, IV, aurum,
                textus);
        }
    }
    alioquin si (circus->passus < HARENA_CIRCI_PRAELUDIUM + XLV)
    {
        _magnum_pingere(s, LATITUDO / II - XXXVI, L, IV,
            RGB(CXX, CCXL, CXX), "GO!");
    }
    si (p->athletarum > I)
    {
        /* fenestra divisa: quisque in dimidio suo legit */
        per (k = ZEPHYRUM; k < II; k++)
        {
            sprintf(textus, "%s%s", ORDINES[circus->currus[k].ordo],
                circus->currus[k].meta > ZEPHYRUM ? " place!" : "");
            _magnum_pingere(s, VI, k ? ALTITUDO - XXXVI
                : ALTITUDO / II - XXX, III, circus->currus[k].ordo
                == ZEPHYRUM ? aurum : albus, textus);
        }
    }
    alioquin si (q->meta > ZEPHYRUM)
    {
        sprintf(textus, "%s place!", ORDINES[q->ordo]);
        _magnum_pingere(s, (LATITUDO - (i32)strlen(textus) * XVIII)
            / II,
            XL, III, color, textus);
        sprintf(textus, "%u acorns", harena_circi_praemium(q->ordo));
        harena_scriptura_linea(s, LXXV, VERUM, aurum, textus);
    }
    alioquin
    {
        /* imum sinistrum baculus tenet */
        _magnum_pingere(s, VI, s->tactus ? LXXXV
            : ALTITUDO - XXXVI, III, color,
            ORDINES[q->ordo]);
    }
    si (adventus < HARENA_CIRCI_PRAELUDIUM + CL)
    {
        harena_scriptura_linea(s, CXXX, VERUM, aurum,
            "A or Space drives   X or J brakes");
        harena_scriptura_linea(s, CXLI, VERUM, aurum,
            "Hold B, K or a trigger in a turn: drift, let go: boost");
    }
}

i32
harena_scripturae_vis_belli (
    constans HarenaBellum* bellum,
                      i32  adventus)
{
    i32 vis;

    si (bellum->finis > ZEPHYRUM)
    {
        vis = bellum->finis * CCLV / (HARENA_BELLI_FINIS + I);
        redde vis > CCLV ? CCLV : vis;
    }
    redde adventus < ADVENTUS_GRADUS
        ? CCLV - adventus * CCLV / ADVENTUS_GRADUS : ZEPHYRUM;
}

/* linea plena usque ad partem 0 .. 1, in medio */
interior vacuum
_partem_pingere (
    HarenaScriptura* s,
                i32  y,
                f32  pars,
                i32  color)
{
    i32 plena  = (i32)((f32)LINEA_SIGNI * (pars < 0.0f ? 0.0f : pars
        > 1.0f ? 1.0f : pars) + 0.5f);
    i32 x0     = (LATITUDO - LINEA_SIGNI) / II;
    i32 x;
    i32 j;

    y = harena_scriptura_summum(s, y);
    per (j = ZEPHYRUM; j < V; j++)
    {
        per (x = ZEPHYRUM; x < LINEA_SIGNI + II; x++)
        {
            b32 margo = j == ZEPHYRUM || j == IV || x == ZEPHYRUM
                || x == LINEA_SIGNI + I;

            tabula_pixelorum_ponere_pixelum(s->tabula, x0 + x - I,
                y + j, margo || x > plena ? RGBA(X, XIV, XX, CC)
                : color);
        }
    }
}

/* VERUM: aliquid de commilitone in linea media scriptum est */
interior b32
_commilitonem_scribere (
               HarenaScriptura* s,
         constans HarenaBellum* b,
                constans Pugna* p)
{
      constans Commilito* c       = &b->commilito;
      constans character* titulus = persona_ludi(c->persona)
          ? persona_ludi(c->persona)->monstrandus : "";
               character textus[C];

    si (p->athletae[ZEPHYRUM].actus == PUGNA_IACET)
    {
        sprintf(textus, "%s is coming to help you up", titulus);
        harena_scriptura_linea(s, L, VERUM, RGB(CCXL, C, C), textus);
        redde VERUM;
    }
    si (p->athletae[I].actus == PUGNA_IACET)
    {
        f32 restat = COMMILITO_SURGIT - c->iacet;

        sprintf(textus, "%s is down for %d s. Stand close to help",
            titulus, (integer)ceil((f64)(restat > 0.0f ? restat
            : 0.0f)));
        harena_scriptura_linea(s, L, VERUM, RGB(CXXX, CXC, CCLV),
            textus);
        redde VERUM;
    }
    redde FALSUM;
}

/* duces: quot victi, et vita eorum qui prope sunt */
interior vacuum
_duces_scribere (
          HarenaScriptura* s,
    constans HarenaBellum* b,
           constans Pugna* p,
                      i32  adventus)
{
    character textus[C];
          b32 apertus  = FALSUM;
          i32 visi     = ZEPHYRUM;
          i32 x;
          i32 k;

    /* supra lineas praemiorum, quae ab XXII incipiunt */
    si (b->patet)
    {
        si (b->patet_tempus < 5.0f)
        {
            harena_scriptura_linea(s, VI, VERUM, RGB(CCLV, CCXX,
                CXX), "The barrier is down. Get to the stairs!");
        }
    }
    alioquin
    {
        sprintf(textus, "Bosses beaten  %u of %u", b->victi,
            HARENA_BELLI_VINCENDI);
        harena_scriptura_linea(s, VI, VERUM, RGB(CCLV, CCXX, CXX),
            adventus < COMMILITONIS_GRADUS
            ? "Beat 10 bosses to drop the barrier" : textus);
        si (adventus >= COMMILITONIS_GRADUS)
        {
            _partem_pingere(s, XVI, (f32)b->victi
                / (f32)HARENA_BELLI_VINCENDI, RGB(CCLV, CLXXX, LXXX));
        }
    }
    per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
    {
        visi += harena_bellum_dux_auditur(b, k) ? I : ZEPHYRUM;
    }
    x = (LATITUDO + LINEARUM_SPATIUM - visi * (LINEAE_PLURIUM
        + LINEARUM_SPATIUM)) / II;
    per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
    {
        si (!harena_bellum_dux_auditur(b, k))
        {
            s->vitae_visae[k] = b->duces[k].vita;
            perge;
        }
        apertus = apertus || gigas_apertus(&b->duces[k]);
        _vitam_gigantis_pingere(s, &b->duces[k], p,
            harena_bellum_ducis_mores(b, k), &s->vitae_visae[k], x,
            ALTITUDO - XII, LINEAE_PLURIUM);
        x += LINEAE_PLURIUM + LINEARUM_SPATIUM;
    }
    si (apertus)
    {
        harena_scriptura_linea(s, ALTITUDO - XXIII, VERUM, RGB(CCLV,
            CCXX, CXX), "Worn out: strike!");
    }
}

vacuum
harena_scriptura_scaenam (
             HarenaScriptura* s,
     constans ScaenaSermonis* scaena,
    ScaenaSermonisFenestella* fenestella)
{
    constans ScaenaSermonisPars* p = scaena_sermonis_pars(scaena);

    memset(fenestella, ZEPHYRUM, magnitudo(*fenestella));
    si (p && !s->pausa && !s->tacet)
    {
        scaena_sermonis_pingere(scaena, s->tabula, s->piscina,
            commilito_color(p->quis), s->tactus ? ""
            : "J or A next  K or B skip", fenestella);
    }
}

vacuum
harena_scriptura_bellum (
               HarenaScriptura* s,
         constans HarenaBellum* bellum,
                constans Pugna* p,
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium,
                           i32  adventus)
{
    constans Propositum* signum  = &bellum->signum;
                    i32  color   = RGB(CCLV, CCXX, CXX);
              character  textus[C];

    sprintf(textus, "Floor %d", bellum->profunditas);
    tabula_pixelorum_pingere_chordam(s->tabula,
        LATITUDO - VI - (i32)strlen(textus) * VI, VI,
        chorda_ex_literis(textus, s->piscina), RGB(CCL, CCL, CCXL));
    si (merces && mercium)
    {
        harena_merces_scribere(merces, mercium, p, s->tabula,
            s->piscina, FALSUM);
    }
    si (s->tacet || s->pausa || p->exitus != PUGNA_PUGNATUR)
    {
        redde;
    }
    si (bellum->altum)
    {
        _duces_scribere(s, bellum, p, adventus);
    }
    alioquin si (signum->phasis == PROPOSITUM_DEFENDITUR)
    {
        sprintf(textus, signum->desertum
            ? "Go back to the crystal!  %d" : "Defend the crystal  %d",
            (integer)ceil((f64)propositum_restat(signum)));
        harena_scriptura_linea(s, XXII, VERUM, signum->desertum
            ? RGB(CCXL, C, C) : color, textus);
        _partem_pingere(s, XXXIV, (f32)signum->vita
            / (f32)signum->vita_plena, signum->vita * III
            < signum->vita_plena ? RGB(CCXL, C, C)
            : RGB(CXXIV, CCLV, CCXIV));
    }
    alioquin si (signum->phasis == PROPOSITUM_CECIDIT)
    {
        harena_scriptura_linea(s, XXII, VERUM, RGB(CCXL, C, C),
            "The crystal broke. Try again.");
    }
    alioquin si (   signum->phasis == PROPOSITUM_PERACTUM
                 && bellum->patet_tempus < 5.0f)
    {
        harena_scriptura_linea(s, XXII, VERUM, color,
            "The barrier is down. Get to the stairs!");
    }
    si (bellum->levatio > 0.0f)
    {
        harena_scriptura_linea(s, L, VERUM, color, "Helping up...");
    }
    alioquin si (   bellum->commilito.adest
                 && _commilitonem_scribere(s, bellum, p))
    {
        redde;
    }
    alioquin si (   p->athletarum > I
                 && (p->athletae[ZEPHYRUM].actus == PUGNA_IACET
                 || p->athletae[I].actus == PUGNA_IACET))
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCXL, C, C),
            "Stand beside your friend to help them up");
    }
    alioquin si (!bellum->altum && adventus < MONITI_GRADUS * II)
    {
        harena_scriptura_linea(s, CL, VERUM, color,
            "Cross the battlefield to the crystal");
        harena_scriptura_linea(s, CLXI, VERUM, color,
            "Walk up to a dark tower to wake it");
    }
}

vacuum
harena_scriptura_vorago (
               HarenaScriptura* s,
         constans HarenaVorago* vorago,
                constans Pugna* p,
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium,
                           i32  adventus)
{
          i32 color = RGB(CCLV, CCXX, CXX);
    character textus[C];

    sprintf(textus, "Floor %d", vorago->profunditas);
    tabula_pixelorum_pingere_chordam(s->tabula,
        LATITUDO - VI - (i32)strlen(textus) * VI, VI,
        chorda_ex_literis(textus, s->piscina), RGB(CCL, CCL, CCXL));
    si (merces && mercium)
    {
        harena_merces_scribere(merces, mercium, p, s->tabula,
            s->piscina, FALSUM);
    }
    si (s->tacet || s->pausa)
    {
        redde;
    }
    si (   vorago->phasis == HARENA_VORAGO_MENSA
        && adventus < MONITI_GRADUS)
    {
        harena_scriptura_linea(s, CL, VERUM, color,
            "You are the hole");
        harena_scriptura_linea(s, CLXI, VERUM, color,
            "Swallow small things first to grow");
    }
    si (   vorago->phasis == HARENA_VORAGO_MENSA
        && vorago->apertio > ZEPHYRUM && adventus >= MONITI_GRADUS
        && vorago->apertio < MONITI_GRADUS)
    {
        harena_scriptura_linea(s, CLXI, VERUM, color,
            "Now the whole castle");
    }
    si (   vorago->phasis == HARENA_VORAGO_CAMERA
        && vorago->gradus < MONITI_GRADUS / II)
    {
        harena_scriptura_linea(s, CLXI, VERUM, color,
            "Now the whole room");
    }
    si (   vorago->phasis == HARENA_VORAGO_AULA
        && !vorago->aula.gigas_cadit
        && vorago->gradus < MONITI_GRADUS)
    {
        harena_scriptura_linea(s, CL, VERUM, color,
            vorago->genus == HARENA_CAMERA_OFFICINAE
            ? "Two trolls guard the hall"
            : "A stone golem guards the hall");
        harena_scriptura_linea(s, CLXI, VERUM, color,
            vorago->genus == HARENA_CAMERA_OFFICINAE
            ? "Grow until they fit in"
            : "Swallow the boulders it throws");
    }
    si (   vorago->phasis == HARENA_VORAGO_AULA
        && vorago->aula.gigas_devoratus)
    {
        harena_scriptura_linea(s, CLXI, VERUM, color,
            "Pull down the rubble above the stairs");
    }
}

/* pixelum si in tabula est */
interior vacuum
_punctum (
    TabulaPixelorum* t,
                s32  x,
                s32  y,
                i32  color)
{
    si (   x >= (s32)ZEPHYRUM && y >= (s32)ZEPHYRUM
        && x < (s32)LATITUDO && y < (s32)ALTITUDO)
    {
        tabula_pixelorum_ponere_pixelum(t, (i32)x, (i32)y, color);
    }
}

/* rectangulum angulis recisis; @angulus pixela in quoque angulo */
interior vacuum
_bullam_implere (
    TabulaPixelorum* t,
                s32  x,
                s32  y,
                s32  lata,
                s32  alta,
                s32  angulus,
                i32  color)
{
    s32 i;
    s32 j;

    per (j = ZEPHYRUM; j < alta; j++)
    {
        s32 ora    = j < alta - 1 - j ? j : alta - 1 - j;
        s32 minus  = ora < angulus ? angulus - ora : 0;

        per (i = minus; i < lata - minus; i++)
        {
            _punctum(t, x + i, y + j, color);
        }
    }
}

/* cauda: sermonis cuspis, cogitantis bullulae duae */
interior vacuum
_caudam_pingere (
    TabulaPixelorum* t,
                s32  x,
                s32  y,
                b32  cogitat,
                i32  color,
                i32  ora)
{
    s32 j;
    s32 i;

    si (cogitat)
    {
        _bullam_implere(t, x - 3, y, 6, 5, 1, ora);
        _bullam_implere(t, x - 2, y + 1, 4, 3, 1, color);
        _bullam_implere(t, x - 1, y + 5, 3, 3, 1, ora);
        _punctum(t, x, y + 6, color);
        redde;
    }
    per (j = -1; j < 5; j++)
    {
        s32 dimidium = j < 0 ? 4 : 4 - j;

        per (i = -dimidium; i <= dimidium; i++)
        {
            _punctum(t, x + i, y + j, i == -dimidium || i == dimidium
                ? ora : color);
        }
    }
}

vacuum
harena_scriptura_vocem (
       HarenaScriptura* s,
    constans HarenaVox* vox,
                   s32  x,
                   s32  y)
{
    constans character* linea = vox->textus;
                   i32  color  = vox->cogitat ? RGB(CCXIV, CCXXXII, CCL)
                       : RGB(CCL, CCXLVI, CCXXXII);
                   i32 ora         = RGB(XXX, XXVI, XL);
                   s32 longissima  = ZEPHYRUM;
                   s32 linearum    = I;
                   s32 longitudo   = ZEPHYRUM;
                   s32 angulus     = vox->cogitat ? 4 : 2;
                   s32 lata;
                   s32 alta;
                   s32 laeva;
                   s32 summa;
                   s32 cauda;
                   s32 margo;
                   i32 k;

    si (   x < -EXTRA || x > (s32)LATITUDO + EXTRA || y < -EXTRA
        || y > (s32)ALTITUDO + EXTRA)
    {
        redde;
    }
    per (k = ZEPHYRUM; vox->textus[k]; k++)
    {
        si (vox->textus[k] == '|')
        {
            linearum++;
            longitudo = ZEPHYRUM;
            perge;
        }
        longitudo++;
        longissima = longitudo > longissima ? longitudo : longissima;
    }
    lata = longissima * 6 + 9;
    alta = linearum * 9 + 6;
    si (vox->gradus < V)               /* exsilit */
    {
        lata      = lata * (s32)(vox->gradus + I) / 6;
        alta      = alta * (s32)(vox->gradus + I) / 6;
        lata      = lata < 9 ? 9 : lata;
        alta      = alta < 7 ? 7 : alta;
        linearum  = ZEPHYRUM;
    }
    cauda = vox->cogitat ? 8 : 5;
    summa = y - alta - cauda;
    summa  = summa < 18 ? 18 : summa > (s32)ALTITUDO - alta - cauda - 3
        ? (s32)ALTITUDO - alta - cauda - 3 : summa;
    /* ne numerum glandium tegat */
    margo = summa < 50 && summa + alta > 36 ? 32 : 3;
    laeva = x - lata / 2;
    laeva  = laeva > (s32)LATITUDO - lata - margo
        ? (s32)LATITUDO - lata - margo : laeva;
    laeva  = laeva < 3 ? 3 : laeva;
    x      = x < laeva + 8 ? laeva + 8 : x > laeva + lata - 9
        ? laeva + lata - 9 : x;
    x      = lata < 17 ? laeva + lata / 2 : x;
    _bullam_implere(s->tabula, laeva - 1, summa - 1, lata + 2, alta + 2,
        angulus, ora);
    _bullam_implere(s->tabula, laeva, summa, lata, alta, angulus,
        color);
    _caudam_pingere(s->tabula, x, summa + alta, vox->cogitat, color,
        ora);
    per (k = ZEPHYRUM; k < (i32)linearum; k++)
    {
        character textus[XXXII];
              i32 j = ZEPHYRUM;

        dum (*linea && *linea != '|' && j + I < XXXII)
        {
            textus[j++] = *linea++;
        }
        textus[j]  = '\0';
        linea      += *linea == '|';
        tabula_pixelorum_pingere_chordam(s->tabula, (i32)(laeva
            + (lata - (s32)j * 6 + 1) / 2), (i32)(summa + 4)
            + k * IX, chorda_ex_literis(textus, s->piscina), ora);
    }
}

i32
harena_scripturae_vis_voraginis (
    constans HarenaVorago* vorago,
                      i32  adventus)
{
    i32 vis;

    si (vorago->phasis == HARENA_VORAGO_FINIS)
    {
        /* foramen prius clauditur, deinde tenebrae */
        vis = vorago->gradus * II > HARENA_VORAGO_FINIS_GRADUS
            ? (vorago->gradus * II - HARENA_VORAGO_FINIS_GRADUS) * CCLV
            / HARENA_VORAGO_FINIS_GRADUS : ZEPHYRUM;
        redde vis > CCLV ? CCLV : vis;
    }
    si (vorago->phasis == HARENA_VORAGO_SCALAE)
    {
        vis = vorago->descendit * CCLV / HARENA_SCALARUM_GRADUS;
        si (vis > ZEPHYRUM)
        {
            redde vis > CCLV ? CCLV : vis;
        }
        adventus = vorago->gradus;
    }
    redde adventus < ADVENTUS_GRADUS
        ? CCLV - adventus * CCLV / ADVENTUS_GRADUS : ZEPHYRUM;
}

interior constans character*
_casus_nuntius (
    constans Gigantes* g)
{
    si (g->singuli[ZEPHYRUM].genus != GIGAS_TRUX)
    {
        redde "The golem falls! The hoist is free.";
    }
    redde g->numerus > I ? "The last troll falls! The hoist is free."
        : "The troll falls! The hoist is free.";
}

vacuum
harena_scriptura_hypogeum (
            HarenaScriptura* s,
    constans HarenaHypogeum* h,
             constans Pugna* p,
        constans GigasMores* gigantis,
    constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium)
{
                        i32 albus  = RGB(CCL, CCL, CCXL);
                  character textus[C];

    sprintf(textus, "Floor %d", h->solum.profunditas);
    tabula_pixelorum_pingere_chordam(s->tabula,
        LATITUDO - VI - (i32)strlen(textus) * VI, VI,
        chorda_ex_literis(textus, s->piscina), albus);
    si (h->clavis && !h->porta)
    {
        _clavem_pingere(s, LATITUDO - XVII, XVIII);
    }
    si (h->amuleta > ZEPHYRUM)
    {
        sprintf(textus, h->amuleta > I ? "%d charms" : "%d charm",
            h->amuleta);
        tabula_pixelorum_pingere_chordam(s->tabula,
            LATITUDO - VI - (i32)strlen(textus) * VI, XXVIII,
            chorda_ex_literis(textus, s->piscina),
            RGB(CXC, CCXL, CC));
    }
    si (merces)
    {
        harena_merces_scribere(merces, mercium, p, s->tabula,
            s->piscina, !s->tacet && !s->pausa
                && p->exitus == PUGNA_PUGNATUR);
        si (s->pausa && !s->tacet)
        {
            harena_merces_res_scribere(merces, s->tabula, s->piscina,
                CXXVI);
        }
    }
    si (!s->tacet)
    {
        _chartam_pingere(s, h, merces ? merces->cubiculum
            : HYPOGEUM_ABEST);
    }
    si (   s->tacet || s->pausa
        || p->exitus != PUGNA_PUGNATUR)
    {
        redde;
    }
    si (h->gigantes.numerus > ZEPHYRUM && !h->gigas_victus)
    {
        constans GigasMores* custodis =
            harena_hypogeum_custodis_mores(h);

        harena_scriptura_gigantes(s, h->gigantes.singuli,
            h->gigantes.numerus, p, custodis ? custodis : gigantis);
    }
    si (h->levatio > 0.0f)
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCLV, CCXX, CXX),
            "Helping up...");
    }
    alioquin si (   p->athletarum > I
                 && (p->athletae[ZEPHYRUM].actus
                     == PUGNA_IACET
                 || p->athletae[I].actus == PUGNA_IACET))
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCXL, C, C),
            "Stand beside your friend to help them up");
    }
    alioquin si (h->obstat)
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCLV, CCXX, CXX),
            "The gate is locked. Find the key.");
    }
    alioquin si (h->nuntii_tempus > 0.0f)
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CXC, CCXL, CC),
            h->nuntius == HARENA_NUNTIUS_SACELLUM
                ? "The shrine heals you"
            : (h->nuntius == HARENA_NUNTIUS_ARCA
                ? "One more heart for the rest of the run"
            : (h->nuntius == HARENA_NUNTIUS_AMULETUM
                ? "A charm! It saves you once when you fall in battle"
            : (h->nuntius == HARENA_NUNTIUS_GIGAS
                ? _casus_nuntius(&h->gigantes)
                : "The charm saves you"))));
    }
    alioquin si (h->ad_gigantem)
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCLV, CCXX, CXX),
            h->gigantes.singuli[ZEPHYRUM].genus != GIGAS_TRUX
                ? "The golem guards the hoist. Beat it first."
            : (h->gigantes.numerus > I
                ? "The trolls guard the hoist. Beat them first."
                : "The troll guards the hoist. Beat it first."));
    }
    alioquin si (h->custodes)
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCLV, CCXX, CXX),
            "The chest is guarded. Clear the room first.");
    }
    alioquin si (h->ad_sacellum)
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCLV, CCXX, CXX),
            "This shrine heals you once. Come back when hurt.");
    }
    alioquin si (h->trochlea && h->trochleae_tempus < 3.0f)
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCLV, CCXX, CXX),
            "The hoist lifts the rubble off the stairs");
    }
    alioquin si (h->ruderibus)
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCLV, CCXX, CXX),
            "Rubble blocks the stairs. Find the hoist.");
    }
}

vacuum
harena_scriptura_vita (
    HarenaScriptura* s,
                i32  lusor,
                s32  vita,
                s32  plena,
                i32  y)
{
    s32 summa = vita > plena ? vita : plena;
    s32 k;

    per (k = ZEPHYRUM; k < summa && k < XX; k++)
    {
        _cor_pingere(s, VI + (i32)k * IX, y, k >= vita
            ? RGB(LXX, LXXV, LXXXV) : (lusor ? RGB(LXXX, CLX, CCXL)
            : RGB(CCXXX, LX, LXX)));
    }
}

vacuum
harena_scriptura_tenebrae (
    HarenaScriptura* s,
                i32  vis)
{
    i32 x;
    i32 y;

    si (vis == ZEPHYRUM)
    {
        redde;
    }
    per (y = ZEPHYRUM; y < ALTITUDO; y++)
    {
        per (x = ZEPHYRUM; x < LATITUDO; x++)
        {
            tabula_pixelorum_ponere_pixelum(s->tabula, x, y,
                RGBA(VI, X, XIV, vis > CCLV ? CCLV : vis));
        }
    }
}

i32
harena_scripturae_vis (
    constans HarenaHypogeum* h,
      constans HarenaSaltus* saltus,
                        i32  adventus)
{
    i32 vis;

    si (saltus && saltus->finis > ZEPHYRUM)
    {
        vis = saltus->finis * CCLV / (HARENA_SALTUS_FINIS + I);
        redde vis > CCLV ? CCLV : vis;
    }
    si (!saltus && h->transitus > ZEPHYRUM)
    {
        redde CCLV - h->transitus * CCLV / HARENA_HYPOGEUM_TRANSITUS;
    }
    redde adventus < ADVENTUS_GRADUS
        ? CCLV - adventus * CCLV / ADVENTUS_GRADUS : ZEPHYRUM;
}


/* ==================================================
 * Turba
 * ================================================== */

#define CHARTAE_LATITUDO  100
#define CHARTAE_ALTITUDO  74
#define CHARTAE_INTER     5
#define CHARTAE_SUMMUM    56
#define CHARTAE_LITTERAE  15u     /* per lineam */

i32
harena_scripturae_vis_turbae (
    constans HarenaTurba* turba,
                     i32  adventus)
{
    i32 vis;

    si (turba->finis > ZEPHYRUM)
    {
        vis = turba->finis * CCLV / (HARENA_TURBAE_FINIS + I);
        redde vis > CCLV ? CCLV : vis;
    }
    redde adventus < ADVENTUS_GRADUS
        ? CCLV - adventus * CCLV / ADVENTUS_GRADUS : ZEPHYRUM;
}

/* textus in lineas ad verba fractus */
interior vacuum
_textum_plicare (
        HarenaScriptura* s,
                    i32  x,
                    i32  y,
                    i32  color,
     constans character* textus)
{
    i32 longitudo  = (i32)strlen(textus);
    i32 initium    = ZEPHYRUM;

    dum (initium < longitudo)
    {
        character linea[CHARTAE_LITTERAE + I];
              i32 finis = initium + CHARTAE_LITTERAE;

        si (finis >= longitudo)
        {
            finis = longitudo;
        }
        alioquin
        {
            dum (finis > initium && textus[finis] != ' ')
            {
                finis--;
            }
            si (finis == initium)
            {
                finis = initium + CHARTAE_LITTERAE;
            }
        }
        memcpy(linea, textus + initium, finis - initium);
        linea[finis - initium] = '\0';
        tabula_pixelorum_pingere_chordam(s->tabula, x, y,
            chorda_ex_literis(linea, s->piscina), color);
        initium  = finis;
        y        += IX;
        dum (initium < longitudo && textus[initium] == ' ')
        {
            initium++;
        }
    }
}

interior vacuum
_auctum_pingere (
         HarenaScriptura* s,
    constans TurbaAuctus* a,
                     i32  gradus,
                     i32  x,
                     b32  electa)
{
    hic_manens constans i32 COLORES[TURBA_AUCTUS_NODORUM + I] = {
        RGB(CCXL, CLXX, C), RGB(CL, CCXX, CXX), RGB(CXX, CXC, CCLV),
        RGB(CCXX, CLX, CCLV)
    };
    i32 genus   = a->genus < TURBA_AUCTUS_NODORUM ? (i32)a->genus
        : (i32)TURBA_AUCTUS_NODORUM;
          i32 summum  = CHARTAE_SUMMUM - (electa ? IV : ZEPHYRUM);
    character textus[C];
          i32 j;
          i32 k;

    per (j = ZEPHYRUM; j < CHARTAE_ALTITUDO; j++)
    {
        per (k = ZEPHYRUM; k < CHARTAE_LATITUDO; k++)
        {
            i32 crassum = electa ? II : I;
            b32 margo   = j < crassum || k < crassum
                || j >= CHARTAE_ALTITUDO - crassum
                || k >= CHARTAE_LATITUDO - crassum;

            tabula_pixelorum_ponere_pixelum(s->tabula, x + k, summum
                + j, margo ? (electa ? RGB(CCLV, CCXX, CXX)
                : RGB(XC, C, CXX)) : RGBA(XVI, XXII, XXXIV, CCXXX));
        }
    }
    tabula_pixelorum_pingere_chordam(s->tabula, x + V, summum + V,
        chorda_ex_literis(turba_auctus_origo(a), s->piscina),
        COLORES[genus]);
    si (a->genus > TURBA_AUCTUS_NODORUM - I && gradus > ZEPHYRUM)
    {
        sprintf(textus, "%s %u", turba_auctus_titulus(a), gradus + I);
    }
    alioquin
    {
        sprintf(textus, "%s", turba_auctus_titulus(a));
    }
    tabula_pixelorum_pingere_chordam(s->tabula, x + V, summum + XV,
        chorda_ex_literis(textus, s->piscina), RGB(CCLV, CCLV, CCL));
    _textum_plicare(s, x + V, summum + XXVIII, RGB(CXC, CC, CCX),
        turba_auctus_descriptio(a));
}

/* margo sinister chartae @k */
interior i32
_chartae_x (
    constans HarenaTurba* t,
                     i32  k)
{
    i32 lata = t->oblatorum * (CHARTAE_LATITUDO + CHARTAE_INTER)
        - CHARTAE_INTER;

    redde (LATITUDO - lata) / II
        + k * (CHARTAE_LATITUDO + CHARTAE_INTER);
}

i32
harena_scriptura_charta (
    constans HarenaTurba* turba,
                     s32  x,
                     s32  y)
{
    i32 k;

    per (k = ZEPHYRUM; k < turba->oblatorum; k++)
    {
        s32 x0 = (s32)_chartae_x(turba, k);

        si (   x >= x0 && x < x0 + CHARTAE_LATITUDO
            && y >= CHARTAE_SUMMUM - IV
            && y < CHARTAE_SUMMUM + CHARTAE_ALTITUDO)
        {
            redde k;
        }
    }
    redde turba->oblatorum;
}

interior vacuum
_auctus_pingere (
         HarenaScriptura* s,
    constans HarenaTurba* t)
{
    i32 k;

    harena_scriptura_linea(s, s->tactus ? XLVII : XL, VERUM,
        RGB(CCLV, CCXX, CXX),
        "Choose one for this floor");
    per (k = ZEPHYRUM; k < t->oblatorum; k++)
    {
        _auctum_pingere(s, &t->oblati[k],
            t->aucta.gradus[t->oblati[k].genus], _chartae_x(t, k),
            !s->tactus && k == t->electus);
    }
    harena_scriptura_linea(s, CXXXVI, VERUM, RGB(CCL, CCL, CCXL),
        "Left or right, then A or Space");
}

vacuum
harena_scriptura_turba (
               HarenaScriptura* s,
          constans HarenaTurba* turba,
                constans Pugna* p,
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium,
                           i32  adventus)
{
          i32 aurum = RGB(CCLV, CCXX, CXX);
          i32 albus = RGB(CCL, CCL, CCXL);
    character textus[C];

    sprintf(textus, "Floor %d", turba->profunditas);
    tabula_pixelorum_pingere_chordam(s->tabula,
        LATITUDO - VI - (i32)strlen(textus) * VI, VI,
        chorda_ex_literis(textus, s->piscina), albus);
    si (merces && mercium)
    {
        harena_merces_scribere(merces, mercium, p, s->tabula,
            s->piscina, FALSUM);
    }
    sprintf(textus, "%u beaten", turba->victi);
    /* linea vitae gigantis imum schirmi tenet */
    tabula_pixelorum_pingere_chordam(s->tabula, VI, ALTITUDO
        - (turba->phasis == HARENA_TURBA_GIGAS ? XXVIII : XIV),
        chorda_ex_literis(textus, s->piscina), albus);
    si (s->tacet || s->pausa)
    {
        redde;
    }
    si (turba->phasis == HARENA_TURBA_DURAT)
    {
        s32 restat = (s32)ceil((f64)(turba->secundae - turba->tempus));

        sprintf(textus, "%d:%02d", restat / LX, restat % LX);
        _magnum_pingere(s, (LATITUDO - (i32)strlen(textus) * XII) / II,
            harena_scriptura_summum(s, V), II,
            restat <= X ? RGB(CCXL, C, C) : albus, textus);
    }
    alioquin si (turba->phasis == HARENA_TURBA_GIGAS)
    {
        harena_scriptura_linea(s, IX, VERUM, RGB(CCXL, C, C),
            "Beat the giant!");
        si (turba->gigas.adest)
        {
            harena_scriptura_gigantes(s, &turba->gigas, I, p,
                &turba->gigantis);
        }
    }
    alioquin
    {
        harena_scriptura_linea(s, IX, VERUM, aurum,
            "You held out! Take the stairs");
    }
    si (turba->phasis != HARENA_TURBA_SCALA)
    {
        _partem_pingere(s, XXIV, (f32)turba->lucis / (f32)turba->opus,
            RGB(CXC, LXXXIV, CCLV));
    }
    si (turba->eligit)
    {
        _auctus_pingere(s, turba);
        redde;
    }
    si (p->exitus != PUGNA_PUGNATUR)
    {
        redde;
    }
    si (turba->levatio > 0.0f)
    {
        harena_scriptura_linea(s, L, VERUM, aurum, "Helping up...");
    }
    alioquin si (   p->athletarum > I
                 && (p->athletae[ZEPHYRUM].actus == PUGNA_IACET
                 || p->athletae[I].actus == PUGNA_IACET))
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCXL, C, C),
            "Stand beside your friend to help them up");
    }
    alioquin si (adventus < MONITI_GRADUS * II)
    {
        harena_scriptura_linea(s, CXXXIX, VERUM, aurum,
            "They come from every side. Hold out!");
        harena_scriptura_linea(s, CL, VERUM, aurum,
            "Collect the lights for new powers");
    }
}
