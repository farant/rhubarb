/* artes_tabella.c - vide artes_tabella.h */

#include "artes_tabella.h"
#include "chorda.h"
#include "telum.h"
#include <stdio.h>
#include <string.h>

#define LATITUDO      320
#define LITTERA       6
#define ICO           11
#define CAPSA         21             /* ico cum margine */
#define RAMUS_PRIMUS  20             /* medium capsae */
#define RAMI_SPATIUM  46
#define ORDO_IMUS     106
#define ORDINIS_SPATIUM  32
#define GLANS_Y       137
#define LINEA_SERVATAE   15
#define ICONES_X      126            /* in servatis */
#define LIBRI_LINEA   10
#define LIBRI_LINEAE  (ARTES_CONCURSUUM / 2)

#define ALBUS     RGB(250, 250, 240)
#define CLARUS    RGB(200, 208, 212)
#define PALLIDUS  RGB(120, 130, 142)
#define AURUM     RGB(255, 210, 90)
#define RUBER     RGB(255, 130, 110)
#define VIRIDIS   RGB(130, 200, 90)
#define TITULORUM_X  44
#define TITULORUM_ALTITUDO  18
#define LIGNUM    RGB(120, 84, 56)
#define UMBRA     RGB(20, 24, 32)
#define CAPSA_NUDA   RGB(38, 46, 58)
#define CAPSA_CLAUSA RGB(26, 32, 42)
#define CAPSA_EMPTA  RGB(58, 92, 62)

hic_manens constans character* constans TITULI[ARTES_PAGINAE] = {
    "Acorn", "Bow", "Melee", "Builds", "Notes"
};

/* litterae: vide _color */
hic_manens constans character* constans ICONES[ARTES_NODI] = {
    /* Split */
    "...........""..b.....b.."".bbb...bbb."".ooo...ooo."
    "..o.....o..""...........""....bbb....""....ooo...."
    ".....o.....""...........""...........",
    /* Bounce */
    "...........""...........""........b..""...w...bbb."
    "..w.w..ooo.""..w.w...o..""..w..w.w..."".w...w.w..."
    ".w....w....""ggggggggggg""...........",
    /* Big */
    ".....b.....""...bbbbb...""..bbbbbbb.."".bbbbbbbbb."
    ".ooooooooo."".oyooooooo."".oyooooooo."".ooooooooo."
    "..ooooooo..""...ooooo...""....ooo....",
    /* Sprout */
    "...........""..gg...gg.."".gggg.gggg.""..ggg.ggg.."
    "....ggg....""...bbbbb...""...ooooo...""...odddo..."
    "...ooooo...""....ooo....""...........",
    /* Frost */
    ".....c.....""..c..w..c..""...c.w.c...""....cwc...."
    "cwwwwwwwwwc""....cwc....""...c.w.c...""..c..w..c.."
    ".....c.....""...........""...........",
    /* Fire */
    ".....r.....""....rr.....""....rrr....""..r.rrrr..."
    "..rrrorr.r."".rrroorrrr."".rroooorrr."".rooyyyorr."
    ".rooyyyoor.""..royyyor..""...rrrrr...",
    /* Electric */
    "......yy...""....yyy....""...yyy.....""..yyy......"
    ".yyyyyyy...""....yyy....""...yyy.....""..yyy......"
    "..yy.......""..y........""...........",
    /* Five */
    ".b...b...b.""bbb.bbb.bbb""ooo.ooo.ooo"".o...o...o."
    "...........""...b...b...""..bbb.bbb..""..ooo.ooo.."
    "...o...o...""...........""...........",
    /* Snowball */
    "...........""........bb."".......bbbb"".......oooo"
    "....b..oooo""...bbb..oo.""...ooo....."".b..o......"
    "bbb........"".o.........""ggggggggggg",
    /* Launch */
    "....ggg....""...ggggg...""...gdgdg...""...ggggg..."
    "...........""..w..w..w..""..w..w..w.."".....w....."
    "....www....""...wwwww...""...........",
    /* Busy sprout */
    "...........""..gg...gg.."".gggg.gggg.""....ggg...."
    "y..bbbbb..y"".y.ooooo.y.""yy.odddo.yy"".y.ooooo.y."
    "y...ooo...y""...........""...........",
    /* Deep freeze */
    "..ccccccc.."".cwccccccc."".cwcgggccc."".cwgggggcc."
    ".ccgdgdgcc."".ccgggggcc."".ccgggggcc."".ccccccccc."
    ".ccccccwcc.""..ccccccc..""...........",
    /* Wildfire */
    "...........""..r.....r..""..rr..r..r."".rrr.rr.rr."
    ".ror.rr.ror"".rorrrorror""roorroorroo""royorooroyo"
    "ryyoryyoryy""rrrrrrrrrrr""...........",
    /* Lightning rod */
    ".....d.....""y....d....y"".y...d...y.""yy...d...yy"
    ".y...d...y.""y....d....y"".....d....."".....d....."
    "....ddd....""...ddddd...""...........",
    /* Ring */
    ".....o....."".o...o...o.""..o.....o..""...www....."
    "...wwww...."".oowwwwwoo.""....wwww...""...www....."
    "..o.....o.."".o...o...o."".....o.....",
    /* Boomerang */
    "...wwww....""..ww..ww..."".ww....ww..""......w.ww."
    ".......wwww"".b......ww.""bbb......w.""ooo........"
    ".o.........""...........""...........",
    /* Giant */
    "....bbb....""..bbbbbbb.."".bbbbbbbbb.""bbbbbbbbbbb"
    "ooooooooooo""owoooooowoo""ooooooooooo""ooddddddooo"
    ".ooooooooo.""..ooooooo..""....ooo....",
    /* Garden */
    "...........""g.g.g.g.g.g"".g...g...g."".b...b...b."
    ".o...o...o.""...........""...g.g.g...""....g.g...."
    "....b.b....""....o.o....""...........",
    /* Ice trail */
    "........b..""....w..bbb.""..w....ooo.""w....w..o.."
    "...........""...........""cccccccccc.""cwwcccwwccc"
    "ccccccccccc"".ccccccccc.""...........",
    /* Fire trail */
    "........b.."".......bbb.""....w..ooo.""..w.....o.."
    "...........""r..r...r...""rr.rr.rr.r.""rorrorrorrr"
    "royoroyoryo""ryyryyyryyr"".rrrrrrrrr.",
    /* Storm */
    "...dddd....""..dddddd..."".ddddddddd.""ddddddddddd"
    ".ddddddddd.""...y....y..""..yy...yy..""..yyy..yyy."
    "...y....y..""..y....y...""..........."
};

/* NIHIL: ut glandis */
hic_manens constans character* constans ICONES_ARCUS[ARTES_NODI] = {
    /* Pierce */
    "..........w""........ww."".d.....ow.."".dd...o...."
    "..d.o......""...od......""..o.dd....."".o...d....."
    "o..........""...........""...........",
    /* Twin */
    "....w.....w""...www...ww""....o.....o""....o.....o"
    "....o.....o""....o.....o""....o.....o""....o.....o"
    "...ooo...oo""....o.....o""...........",
    /* Quick draw */
    "...bbb.....""....wbb....""yy..w.bb...""....w..b..."
    ".yy.w..b...""oooooooooow"".yy.w..b...""....w..b..."
    "yy..w.bb...""....wbb....""...bbb.....",
    /* Ricochet */
    "ddddddddddd"".....w.....""....o.o....""...o...o..."
    "..o.....o.."".o.......o.""o.....w...o""......ww.oo"
    "......wwwo.""...........""...........",
    NIHIL,
    NIHIL,
    NIHIL,
    /* Skewer */
    "..........."".ggg...ggg.""ggggg.ggggg""gdgdg.gdgdg"
    "oooooooooow""gwwwg.gwwwg"".ggg...ggg.""..........."
    "...........""...........""...........",
    /* Fan */
    "w....w....w""ww..www..ww"".o...w...o.""..o..o..o.."
    "..o..o..o..""...o.o.o...""...o.o.o...""....ooo...."
    "....ooo...."".....o.....""...........",
    /* Triple shot */
    "..........."".......w...""oooooooww.."".......w..."
    "..........w""...ooooooow""..........w"".......w..."
    "oooooooww.."".......w...""...........",
    /* Splinter */
    "ddddddddddd""ddddddddddd""...o.w.o...""..o..w..o.."
    ".o..www..o.""ww...o...ww""w....o....w"".....o....."
    ".....o....."".....o.....""...........",
    /* Ice lane */
    "...........""........w..""ooooooooww.""........w.."
    "...........""..........."".cwcccwccc.""ccccccccccc"
    "ccwccccwccc"".ccccccccc.""...........",
    /* Fire lane */
    "...........""........w..""ooooooooww.""........w.."
    "..........."".r...r...r."".rr.rr..rr.""rrorrorrorr"
    "royoroyoroy""ryyoryyoryy"".rrrrrrrrr.",
    /* Live wire */
    "y....y....y"".y..y....y.""..y..y..y..""........w.."
    "ooooooooww.""........w..""..y..y..y.."".y..y....y."
    "y....y....y""...........""...........",
    /* Nail */
    ".........dd""..ggg....dd"".ggggg...dd"".gdgdg...dd"
    "ooooooooood"".gwwwg...dd""..ggg....dd"".........dd"
    ".........dd"".........dd""...........",
    /* Arrow rain */
    ".dddd.ddd..""ddddddddddd""..........."".o...o...o."
    ".o...o...o."".w...w...w.""...o...o...""...o...o..."
    "...w...w..."".o...o...o."".w...w...w.",
    /* Ballista */
    "...........""..........w""bbbbbbbbbww""bobbbbobbww"
    "bbbbbbbbbww""bbobbbbbbww""bbbbbbbbbww""bbbbobbbbww"
    "..........w""...........""...........",
    /* Seeker */
    ".......ggg.""......ggggg""......gdgdg"".......www."
    "........o.."".......o...""..oooo....."".o........."
    "o..........""o..........""...........",
    /* Blizzard */
    "...ccccc..."".cc..c..cc."".c.w.c.w.c.""c...wcw...c"
    "c..wwcww..c""ccccccccccc""c..wwcww..c""c...wcw...c"
    ".c.w.c.w.c."".cc..c..cc.""...ccccc...",
    /* Firework */
    ".....r....."".r...o...r.""..o..y..o..""...y...y..."
    "...........""roy..w..yor""...........""...y...y..."
    "..o..y..o.."".r...o...r."".....r.....",
    /* Thunderbolt */
    "......yyy.."".....yyy...""....yyy....""...yyyyy..."
    ".....yyy...""....yy.....""...yy....w.""...y....ww."
    "..y...oo...""....oo.....""..oo......."
};

/* NIHIL: ut glandis */
hic_manens constans character* constans ICONES_ICTUS[ARTES_NODI] = {
    /* Long swing */
    "...........""......www..""........ww."".........ww"
    ".........ww""oooooooo.ww"".........ww"".........ww"
    "........ww.""......www..""...........",
    /* Wide swing */
    "..wwwwwww..""ww.......ww""w.........w""w.........w"
    "...........""....ooo....""...ooooo...""...ooooo..."
    "....ooo....""...........""...........",
    /* One more */
    "...........""ww.ww.ww...""ww.ww.ww...""ww.ww.ww..."
    "ww.ww.ww.y.""ww.ww.ww.y.""ww.ww.wyyyy""ww.ww.ww.y."
    "ww.ww.ww.y.""...........""...........",
    /* Uppercut */
    "....ggg....""...gdgdg...""...ggggg...""..........."
    ".....w.....""....www....""...wwwww...""....ooo...."
    "....ooo....""....ooo....""...........",
    NIHIL,
    NIHIL,
    NIHIL,
    /* Flying blade */
    "...........""......www..""........ww."".oo......ww"
    ".........ww""ooo......ww"".........ww"".oo......ww"
    "........ww.""......www..""...........",
    /* Full circle */
    "...wwwww...""..w.....w.."".w.......w.""w...ooo...w"
    "w..ooooo..w""w..ooooo..w""w..ooooo..w""w...ooo...w"
    ".w.......w.""..w.....w..""...wwwww...",
    /* Flurry */
    "w...w...w..""ww..ww..ww."".ww..ww..ww""..ww..ww..w"
    ".ww..ww..ww""ww..ww..ww.""w...w...w..""..........."
    ".yyyyyyyyy.""...........""...........",
    /* Big slam */
    "....ooo....""....ooo....""...ooooo...""....ooo...."
    ".....o.....""...........""..wwwwwww..""ww.......ww"
    "...........""ddddddddddd""dd..ddd..dd",
    /* Ice patch */
    "......ww...""oo.....ww..""ooo.....w..""oo.....ww.."
    "......ww...""..........."".cccccccc..""cwwccccwwcc"
    "cccccwwcccc"".ccccccccc.""...........",
    /* Fire line */
    "...........""...........""ww.......r.""..w....r.rr"
    "..w.r.rr.rr""..w.rrrrorr""ww.rrorrorr"".rroorooror"
    "rroyoroyoor""rryyryyryyr""...........",
    /* Lightning finish */
    "......yyy..""....yyy....""...yyyyy...""....yyy...."
    "...yy......""...y....ww.""ww.......w."".ww.....ww."
    "..wwwwwww..""...........""...........",
    /* Blade storm */
    "..ww....ww."".ww....ww..""ww....ww...""w.....w...."
    "...........""....ww...ww""...ww...ww.""..ww...ww.."
    "..w....w..."".......w...""...........",
    /* Whirlwind */
    ".wwwwwwwww.""ww.......ww""..wwwwww...""...w...ww.."
    "....wwww...""....w.w....""...www.....""....ww....."
    ".....w.....""....w......""...........",
    /* Endless combo */
    "...........""..........."".www...www.""ww.ww.ww.ww"
    "w...www...w""w....w....w""w...www...w""ww.ww.ww.ww"
    ".www...www.""...........""...........",
    /* Quake */
    "..w.....w..""...w...w...""....www....""..........."
    "ddddd.ddddd""dddd..ddddd""ddddd..dddd""dddd..ddddd"
    "ddd..dddddd""dddd..ddddd""...........",
    /* Frost ring */
    "...cwcwc...""..c.....c.."".w...c...w.""c..c.w.c..c"
    "w...www...w""c.cwwwwwc.c""w...www...w""c..c.w.c..c"
    ".w...c...w.""..c.....c..""...cwcwc...",
    /* Blazing dash */
    "...........""........ooo""........ooo""..w..wooooo"
    ".........o.""..w..woo.o.""...........""r..r..r...."
    "rr.rr.rr...""rorrorror..""oyooyooyor.",
    /* Thunder slam */
    ".y...o...y.""yy..ooo..yy"".yy.ooo.yy.""yy..ooo..yy"
    "y....o....y"".y.......y.""..wwwwwww..""ww..y.y..ww"
    "...yy.yy...""ddddddddddd""ddddddddddd"
};

hic_manens constans character* constans* constans
    ICONES_PROPRIAE[] = { NIHIL, ICONES_ARCUS, ICONES_ICTUS };

interior i32
_color (
    character littera)
{
    commutatio (littera)
    {
        casus 'w':
            redde RGB(245, 248, 250);
        casus 'b':
            redde RGB(140, 90, 52);
        casus 'o':
            redde RGB(240, 160, 66);
        casus 'y':
            redde RGB(255, 224, 90);
        casus 'r':
            redde RGB(222, 70, 44);
        casus 'c':
            redde RGB(120, 214, 240);
        casus 'g':
            redde RGB(112, 190, 82);
        casus 'd':
            redde RGB(96, 104, 124);
        ordinarius:
            redde ZEPHYRUM;
    }
}


/* ==================================================
 * Status
 * ================================================== */

vacuum
artes_tabella_aperire (
    ArtesTabella* t,
             i32  lusor)
{
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->lusor = lusor % ARTES_LUSORES;
    t->nodus = III;
}

i32
artes_tabella_arbor (
    constans ArtesTabella* t)
{
    redde t->pagina <= ARTES_PAGINA_ICTUS
        ? t->lusor + (i32)t->pagina * ARTES_LUSORES : ARTES_ARBORES;
}

interior b32
_in_arbore (
    ArtesTabella* t,
           Artes* artes,
      ArtesActio  actio)
{
    i32 ramus = t->nodus % IACTUS_RAMI;

    commutatio (actio)
    {
        casus ARTES_ACTIO_SURSUM:
            t->nodus += t->nodus + IACTUS_RAMI < ARTES_NODI
                ? IACTUS_RAMI : ZEPHYRUM;
            redde FALSUM;
        casus ARTES_ACTIO_DEORSUM:
            t->nodus -= t->nodus >= IACTUS_RAMI ? IACTUS_RAMI
                : ZEPHYRUM;
            redde FALSUM;
        casus ARTES_ACTIO_SINISTRORSUM:
            t->nodus = ramus ? t->nodus - I
                : t->nodus + IACTUS_RAMI - I;
            redde FALSUM;
        casus ARTES_ACTIO_DEXTRORSUM:
            t->nodus = ramus + I < IACTUS_RAMI ? t->nodus + I
                : t->nodus - ramus;
            redde FALSUM;
        casus ARTES_ACTIO_ELIGERE:
            t->exitus   = artes_mutare(artes, artes_tabella_arbor(t),
                t->nodus);
            t->recusat  = t->exitus == ARTES_PAUPER
                || t->exitus == ARTES_CLAUSA;
            redde !t->recusat;
        casus ARTES_ACTIO_ALTERA:
            artes_reddere_omnes(artes, artes_tabella_arbor(t));
            redde VERUM;
        ordinarius:
            redde FALSUM;
    }
}

interior b32
_in_servatis (
    ArtesTabella* t,
           Artes* artes,
      ArtesActio  actio)
{
    commutatio (actio)
    {
        casus ARTES_ACTIO_SURSUM:
            t->sedes = (t->sedes + ARTES_SERVATAE - I) % ARTES_SERVATAE;
            redde FALSUM;
        casus ARTES_ACTIO_DEORSUM:
            t->sedes = (t->sedes + I) % ARTES_SERVATAE;
            redde FALSUM;
        casus ARTES_ACTIO_SINISTRORSUM:
            si (artes_servata_plena(&artes->servatae[t->sedes]))
            {
                artes_titulum_mutare(artes, t->sedes, I, ZEPHYRUM);
                redde VERUM;
            }
            redde FALSUM;
        casus ARTES_ACTIO_DEXTRORSUM:
            si (artes_servata_plena(&artes->servatae[t->sedes]))
            {
                artes_titulum_mutare(artes, t->sedes, ZEPHYRUM, I);
                redde VERUM;
            }
            redde FALSUM;
        casus ARTES_ACTIO_ELIGERE:
            redde artes_revocare(artes, t->lusor, t->sedes);
        casus ARTES_ACTIO_ALTERA:
            artes_servare(artes, t->lusor, t->sedes);
            t->servavit = VERUM;
            redde VERUM;
        ordinarius:
            redde FALSUM;
    }
}

b32
artes_tabella_agere (
    ArtesTabella* t,
           Artes* artes,
      ArtesActio  actio)
{
    t->recusat   = FALSUM;
    t->servavit  = FALSUM;
    si (actio >= ARTES_ACTIO_PAGINA)
    {
        t->reddenda = ZEPHYRUM;     /* arboris alterius est */
    }
    si (actio == ARTES_ACTIO_PAGINA)
    {
        t->pagina = (ArtesPagina)(((i32)t->pagina + I) % ARTES_PAGINAE);
        redde FALSUM;
    }
    si (actio == ARTES_ACTIO_PAGINA_PRIOR)
    {
        t->pagina = (ArtesPagina)(((i32)t->pagina + ARTES_PAGINAE - I)
            % ARTES_PAGINAE);
        redde FALSUM;
    }
    si (actio >= ARTES_ACTIO_PAGINA_I)
    {
        t->pagina = (ArtesPagina)(((i32)actio
            - (i32)ARTES_ACTIO_PAGINA_I) % ARTES_PAGINAE);
        redde FALSUM;
    }
    si (t->pagina <= ARTES_PAGINA_ICTUS)
    {
        redde _in_arbore(t, artes, actio);
    }
    redde t->pagina == ARTES_PAGINA_SERVATAE
        && _in_servatis(t, artes, actio);
}


/* ==================================================
 * Pictura
 * ================================================== */

nomen structura {
    TabulaPixelorum* tabula;
            Piscina* piscina;
    constans character* (*vertere)(constans character* textus);
} Penicillus;

interior vacuum
_textum (
              Penicillus* p,
                     i32  x,
                     i32  y,
                     i32  color,
     constans character* textus)
{
    chorda t;

    si (p->vertere)
    {
        textus = p->vertere(textus);
    }
    t = chorda_ex_literis(textus, p->piscina);
    tabula_pixelorum_pingere_chordam(p->tabula, x + I, y + I, t, UMBRA);
    tabula_pixelorum_pingere_chordam(p->tabula, x, y, t, color);
}

interior vacuum
_medium (
              Penicillus* p,
                     i32  x,
                     i32  y,
                     i32  color,
      constans character* textus)
{
    si (p->vertere)
    {
        textus = p->vertere(textus);
    }
    _textum(p, x - (i32)strlen(textus) * LITTERA / II, y, color,
        textus);
}

interior vacuum
_campum (
    Penicillus* p,
           i32  x,
           i32  y,
           i32  latitudo,
           i32  altitudo,
           i32  color)
{
    i32 i;
    i32 j;

    per (j = ZEPHYRUM; j < altitudo; j++)
    {
        per (i = ZEPHYRUM; i < latitudo; i++)
        {
            tabula_pixelorum_ponere_pixelum(p->tabula, x + i, y + j,
                color);
        }
    }
}

/* medium capsae */
interior vacuum
_nodi_locus (
    i32  nodus,
    i32* x,
    i32* y)
{
    *x = RAMUS_PRIMUS + nodus % IACTUS_RAMI * RAMI_SPATIUM;
    *y = ORDO_IMUS - nodus / IACTUS_RAMI * ORDINIS_SPATIUM;
}

interior vacuum
_iconem (
    Penicillus* p,
           i32  genus,           /* 0 glandis, I arcus, II ictuum */
           i32  nodus,
           i32  x,
           i32  y,
           b32  obscura)
{
    constans character* ico = ICONES_PROPRIAE[genus]
        && ICONES_PROPRIAE[genus][nodus] ? ICONES_PROPRIAE[genus][nodus]
        : ICONES[nodus];
    i32 k;

    per (k = ZEPHYRUM; k < ICO * ICO; k++)
    {
        i32 color = _color(ico[k]);

        si (color)
        {
            tabula_pixelorum_ponere_pixelum(p->tabula, x + k % ICO,
                y + k / ICO, obscura ? CAPSA_NUDA + RGBA(XX, XX, XX,
                    ZEPHYRUM) : color);
        }
    }
}

/* truncus e glande in ramos; emptus viret */
interior vacuum
_ramos (
                 Penicillus* p,
    constans ArtesTabella* t,
           constans Artes* artes)
{
    i32 nodus;

    per (nodus = ZEPHYRUM; nodus < ARTES_NODI; nodus++)
    {
        b32 habet = artes_habet(artes, artes_tabella_arbor(t), nodus);
        i32 color = habet ? VIRIDIS : LIGNUM;
        i32 x;
        i32 y;

        _nodi_locus(nodus, &x, &y);
        si (nodus >= IACTUS_RAMI)
        {
            _campum(p, x - I, y + CAPSA / II, III, ORDINIS_SPATIUM
                - CAPSA, color);
            perge;
        }
        _campum(p, x - I, y + CAPSA / II, III, GLANS_Y - VI - y - CAPSA
            / II, color);
    }
    _campum(p, RAMUS_PRIMUS - I, GLANS_Y - VII, (IACTUS_RAMI - I)
        * RAMI_SPATIUM + III, III, LIGNUM);
}

interior vacuum
_capsam (
                 Penicillus* p,
    constans ArtesTabella* t,
           constans Artes* artes,
                      i32  nodus)
{
    ArtesExitus quid    = artes_iudicare(artes,
        artes_tabella_arbor(t), nodus);
            i32 semi    = CAPSA / II;
            b32 electa  = nodus == t->nodus;
            i32 margo = quid == ARTES_ABLATA ? VIRIDIS : quid
                == ARTES_ADDITA ? CLARUS : CAPSA_NUDA;
            i32 x;
            i32 y;
            s32 k;

    _nodi_locus(nodus, &x, &y);
    si (electa)
    {
        _campum(p, x - semi - II, y - semi - II, CAPSA + IV, CAPSA + IV,
            AURUM);
    }
    _campum(p, x - semi, y - semi, CAPSA, CAPSA, margo);
    _campum(p, x - semi + I, y - semi + I, CAPSA - II, CAPSA - II,
        quid == ARTES_ABLATA ? CAPSA_EMPTA : quid == ARTES_CLAUSA
        ? CAPSA_CLAUSA : CAPSA_NUDA);
    _iconem(p, (i32)t->pagina, nodus, x - ICO / II, y
        - ICO / II - I,
        quid == ARTES_CLAUSA);
    /* pretium: puncta sub icone */
    per (k = ZEPHYRUM; k < artes_pretium(nodus); k++)
    {
        _campum(p, x - (i32)artes_pretium(nodus) * II + I
            + (i32)k * IV, y + semi - III, II, II, quid == ARTES_ABLATA
            ? AURUM : PALLIDUS);
    }
}

interior vacuum
_arborem (
                 Penicillus* p,
    constans ArtesTabella* t,
           constans Artes* artes)
{
    constans character* quid;
             character  textus[LXIV];
             character  descriptio[C];
             character* finis;
                   i32  k;

    _ramos(p, t, artes);
    per (k = ZEPHYRUM; k < ARTES_NODI; k++)
    {
        _capsam(p, t, artes, k);
    }
    sprintf(textus, "Level %d: %d of %d points left for all trees",
        artes->merita + I, artes_residua(artes, t->lusor),
        artes_puncta(artes));
    _medium(p, LATITUDO / II, XLIX - XXXVI + VI, AURUM, textus);
    /* "Split: three acorns at once": titulus et quid faciat */
    sprintf(descriptio, "%.90s", t->pagina == ARTES_PAGINA_ICTUS
        ? ictus_modi_descriptio((IctusModus)t->nodus)
        : telum_modi_descriptio(t->pagina == ARTES_PAGINA_ARCUS
        ? TELUM_ARCUS : TELUM_GLANS, t->nodus));
    finis = strchr(descriptio, ':');
    si (finis)
    {
        *finis = '\0';
        _medium(p, LATITUDO / II, GLANS_Y + III, ALBUS, descriptio);
        _medium(p, LATITUDO / II, GLANS_Y + XIII, CLARUS, finis + II);
    }
    quid = "Jump: take it";
    commutatio (artes_iudicare(artes, artes_tabella_arbor(t), t->nodus))
    {
        casus ARTES_ABLATA:
            quid = "Jump: give it back";
            frange;
        casus ARTES_PAUPER:
            quid = "Too few points: level up, or give one back";
            frange;
        casus ARTES_CLAUSA:
            quid = "Take the one below it first";
            frange;
        ordinarius:
            frange;
    }
    _medium(p, LATITUDO / II, GLANS_Y + XXIII, t->recusat ? RUBER
        : PALLIDUS, quid);
    /* arbores tunc vacuae sunt */
    si (artes->redditae & ((i32)I << t->lusor))
    {
        _medium(p, LATITUDO / II, GLANS_Y + XXXIII, AURUM,
            "Trees share points now, so all yours came back");
    }
    si (artes->nodi[artes_tabella_arbor(t)] == ZEPHYRUM)
    {
        redde;
    }
    si (t->reddenda)
    {
        _campum(p, LX, GLANS_Y + XXXII, CC, X, CAPSA_NUDA);
        _campum(p, LX, GLANS_Y + XXXII, CC * t->reddenda
            / (ARTES_REDDENDI_MORA + I), X, LIGNUM);
    }
    _medium(p, LATITUDO / II, GLANS_Y + XXXIII, t->reddenda ? ALBUS
        : PALLIDUS, "Hold F or Y: give back all on this page");
}

/* arbor servata: 0 glandis, I arcus, II ictuum */
interior i32
_servatae_nodi (
    constans ArtesServata* s,
                      i32  genus)
{
    redde genus == ZEPHYRUM ? s->nodi : (genus == I ? s->arci
        : s->ictus);
}

interior b32
_gestatur (
    constans ArtesServata* s,
           constans Artes* artes,
                      i32  lusor)
{
    redde s->nodi == artes->nodi[lusor]
        && s->arci == artes->nodi[ARTES_ARCUS(lusor)]
        && s->ictus == artes->nodi[ARTES_ICTUS(lusor)];
}

interior b32
_nimis_cara (
    constans ArtesServata* s,
           constans Artes* artes)
{
    redde artes_sumptus(s->nodi) + artes_sumptus(s->arci)
        + artes_sumptus(s->ictus) > artes_puncta(artes);
}

interior vacuum
_servatas (
                 Penicillus* p,
    constans ArtesTabella* t,
           constans Artes* artes)
{
    i32 k;

    per (k = ZEPHYRUM; k < ARTES_SERVATAE; k++)
    {
                 character  titulus[ARTES_TITULUS_MAXIMUS];
     constans ArtesServata* s      = &artes->servatae[k];
                       b32  plena  = artes_servata_plena(s);
                       i32  y      = XXIV + k * LINEA_SERVATAE;
                       i32  x      = ICONES_X;
                       i32  quot   = ZEPHYRUM;
                       i32  spatium;
                       i32  j;

        si (k == t->sedes)
        {
            _campum(p, VIII, y - III, LATITUDO - XVI, LINEA_SERVATAE,
                AURUM);
            _campum(p, IX, y - II, LATITUDO - XVIII, LINEA_SERVATAE
                - II, CAPSA_NUDA);
        }
        artes_titulus(artes, k, titulus);
        _textum(p, XIV, y + I, !plena ? PALLIDUS
            : _gestatur(s, artes, t->lusor) ? VIRIDIS : ALBUS,
            plena ? titulus : "(empty)");
        /* glandis, arcus, ictuum; multae densius stant */
        per (j = ZEPHYRUM; j < III * ARTES_NODI; j++)
        {
            quot += _servatae_nodi(s, j / ARTES_NODI)
                & IACTUS_VEXILLUM(j % ARTES_NODI) ? I : ZEPHYRUM;
        }
        spatium = quot * (ICO + II) > LATITUDO - XXIV - ICONES_X
            ? (LATITUDO - XXIV - ICONES_X) / quot : ICO + II;
        per (j = ZEPHYRUM; j < III * ARTES_NODI; j++)
        {
            si (   j && j % ARTES_NODI == ZEPHYRUM
                && _servatae_nodi(s, j / ARTES_NODI - I))
            {
                x += VI;
            }
            si (_servatae_nodi(s, j / ARTES_NODI)
                & IACTUS_VEXILLUM(j % ARTES_NODI))
            {
                _iconem(p, j / ARTES_NODI, j % ARTES_NODI, x, y - I,
                    FALSUM);
                x += spatium;
            }
        }
    }
    _medium(p, LATITUDO / II, CXLVIII, t->servavit ? AURUM : CLARUS,
        t->servavit ? "Saved!"
        : _nimis_cara(&artes->servatae[t->sedes], artes)
        ? "Jump: take what your points allow   F, Y: save here"
        : "Jump: use this build   F or Y: save yours here");
    _medium(p, LATITUDO / II, CLVIII, PALLIDUS,
        "Left Right: change its name");
}

interior vacuum
_librum (
              Penicillus* p,
        constans Artes* artes)
{
    character textus[LXIV];
          i32 summa = ZEPHYRUM;
          i32 k;

    per (k = ZEPHYRUM; k < ARTES_CONCURSUUM; k++)
    {
        b32 habet  = artes_inventum(artes, (ArtesConcursus)k);
        i32 y      = XXIV + k * LIBRI_LINEA;

        summa += habet ? I : ZEPHYRUM;
        si (!habet)
        {
            _textum(p, X, y, PALLIDUS, "???");
            _textum(p, X + XVI * LITTERA, y, PALLIDUS,
                artes_concursus_indicium((ArtesConcursus)k));
            perge;
        }
        _textum(p, X, y, AURUM, artes_concursus_titulus(
            (ArtesConcursus)k));
        _textum(p, X + XVI * LITTERA, y, ALBUS,
            artes_concursus_descriptio((ArtesConcursus)k));
    }
    sprintf(textus, "%u of %u found", summa, (i32)ARTES_CONCURSUUM);
    _medium(p, LATITUDO / II, CLXVI, AURUM, textus);
}

vacuum
artes_tabella_pingere (
    constans ArtesTabella* t,
           constans Artes* artes,
          TabulaPixelorum* tabula,
                  Piscina* piscina)
{
    Penicillus p;
     character textus[XVI];
           i32 x = TITULORUM_X;
           i32 k;

    p.tabula   = tabula;
    p.piscina  = piscina;
    p.vertere  = t->vertere;
    sprintf(textus, "P%u", t->lusor + I);
    _textum(&p, X, VI, CLARUS, textus);
    _textum(&p, x - III * LITTERA, VI, PALLIDUS, "LB");
    per (k = ZEPHYRUM; k < ARTES_PAGINAE; k++)
    {
        _textum(&p, x, VI, k == (i32)t->pagina ? AURUM : PALLIDUS,
            TITULI[k]);
        x += ((i32)strlen(TITULI[k]) + II) * LITTERA;
    }
    _textum(&p, x - LITTERA, VI, PALLIDUS, "RB");
    _textum(&p, LATITUDO - X - VIII * LITTERA, VI, PALLIDUS,
        "B: close");
    commutatio (t->pagina)
    {
        casus ARTES_PAGINA_ARBOR:
        casus ARTES_PAGINA_ARCUS:
        casus ARTES_PAGINA_ICTUS:
            _arborem(&p, t, artes);
            frange;
        casus ARTES_PAGINA_SERVATAE:
            _servatas(&p, t, artes);
            frange;
        ordinarius:
            _librum(&p, artes);
            frange;
    }
}

b32
artes_tabella_tangere (
    ArtesTabella* t,
             s32  x,
             s32  y)
{
    s32 initium = TITULORUM_X;
    i32 k;

    t->recusat   = FALSUM;
    t->servavit  = FALSUM;
    si (y < TITULORUM_ALTITUDO)
    {
        per (k = ZEPHYRUM; k < ARTES_PAGINAE; k++)
        {
            s32 latitudo = ((s32)strlen(TITULI[k]) + II) * LITTERA;

            /* dimidium spatii utrimque titulo datur */
            si (x >= initium - LITTERA && x < initium + latitudo
                - LITTERA)
            {
                t->pagina    = (ArtesPagina)k;
                t->reddenda  = ZEPHYRUM;
                redde VERUM;
            }
            initium += latitudo;
        }
        redde FALSUM;
    }
    si (t->pagina == ARTES_PAGINA_SERVATAE)
    {
        s32 sedes = (y - (XXIV - III)) / LINEA_SERVATAE;

        si (y < XXIV - III || sedes >= (s32)ARTES_SERVATAE)
        {
            redde FALSUM;
        }
        t->sedes = (i32)sedes;
        redde VERUM;
    }
    si (t->pagina > ARTES_PAGINA_ICTUS)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < ARTES_NODI; k++)
    {
        i32 nx;
        i32 ny;
        s32 dx;
        s32 dy;

        _nodi_locus(k, &nx, &ny);
        dx  = x - (s32)nx;
        dy  = y - (s32)ny;
        /* digitus crassus: capsa et dimidium spatii */
        si (   dx > -(RAMI_SPATIUM / 2) && dx < RAMI_SPATIUM / 2
            && dy > -(ORDINIS_SPATIUM / 2) && dy < ORDINIS_SPATIUM / 2)
        {
            t->nodus = k;
            redde VERUM;
        }
    }
    redde FALSUM;
}
