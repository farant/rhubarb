/* probatio_statua_pictura.c - pictor statuae (statua_pictura.h)
 *
 * Statuae manu factae ex quadratis lateris II in plano z dato
 * (frons ad +z, oculum versus). quadratum: mensura exacta in schirmo
 * (camera + regula marginum) et margo communis sine foramine aut
 * duplici. profunditas: propius vincit. tergum: omittitur nisi
 * bilateralis. textura: quadrantes, ordo summus = t 0. excisio: alpha
 * infra limen non pingitur. lux: claritas faciei, fundus, emissiva.
 * margo: lapis numquam oram picturae tangit. prope: triangula planum
 * propinquum secantia et post oculum. vacua, determinatum.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "stereometria.h"
#include "statua.h"
#include "statua_glb.h"
#include "statua_pictura.h"
#include "sigillum.h"
#include "credo.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define VIA_LAPIDIS "probationes/fixa/statuae/lapis.glb"

/* pictura LXIV x LXIV, quadratum lateris II solum: sphaera radii
 * sqrt(2), ergo dimidium latus in schirmo = XXXII * cos(15) /
 * (sqrt(2) * 1.16) = 18.84 pixela -> centra pixelorum XIII..L tecta:
 * XXXVIII per latus */
#define LATUS            LXIV
#define QUADRATI_PRIMUS  XIII
#define QUADRATI_LATUS   XXXVIII

interior vacuum*
_locus (
    CredoContextus* c,
    memoriae_index  mensura)
{
    vacuum* p = piscina_allocare(c->piscina, mensura ? mensura : I);

    memset(p, ZEPHYRUM, mensura);
    redde p;
}

/* statua: nodus unus, rete unum, 'numerus' quadrata lateris II ad
 * z[k], quodque pars sua cum materia k (materiae ordinariae: albae,
 * opacae, sine textura). Vertices: (-1,-1) (1,-1) (1,1) (-1,1);
 * coordinatae (0,1) (1,1) (1,0) (0,0) - t 0 summum */
interior Statua*
_statuam_parare (
    CredoContextus* c,
               i32  numerus,
      constans f32* z)
{
    hic_manens constans f32 ANGULI[VIII] = {
        -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f
    };
    hic_manens constans f32 COORDINATAE[VIII] = {
        0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f
    };
    hic_manens constans i32  INDICES[VI] = { 0, 1, 2, 0, 2, 3 };
                     Statua* s = (Statua*)_locus(c, magnitudo(Statua));
                        i32  k;
                        i32  v;

    s->nodorum = I;
    s->nodi = (StatuaNodus*)_locus(c, magnitudo(StatuaNodus));
    s->nodi[ZEPHYRUM].parens = -I;
    s->nodi[ZEPHYRUM].rete = ZEPHYRUM;
    s->nodi[ZEPHYRUM].rotatio = stereometria_quaternio_identitas();
    s->nodi[ZEPHYRUM].scala = stereometria_vector(1.0f, 1.0f, 1.0f);
    s->retium = I;
    s->retia = (StatuaRete*)_locus(c, magnitudo(StatuaRete));
    s->retia[ZEPHYRUM].partium = numerus;
    s->partium = numerus;
    s->partes       = (StatuaPars*)_locus(c,
        numerus * magnitudo(StatuaPars));
    s->materiarum   = numerus;
    s->materiae     = (StatuaMateria*)_locus(c,
        numerus * magnitudo(StatuaMateria));
    s->verticum     = numerus * IV;
    s->positiones   = (f32*)_locus(c, numerus * XII * magnitudo(f32));
    s->normales     = (f32*)_locus(c, numerus * XII * magnitudo(f32));
    s->coordinatae  = (f32*)_locus(c, numerus * VIII * magnitudo(f32));
    s->indicum      = numerus * VI;
    s->indices      = (i32*)_locus(c, numerus * VI * magnitudo(i32));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        per (v = ZEPHYRUM; v < IV; v++)
        {
            s->positiones[(k * IV + v) * III] = ANGULI[v * II];
            s->positiones[(k * IV + v) * III + I] = ANGULI[v * II
                + I];
            s->positiones[(k * IV + v) * III + II]  = z[k];
            s->normales[(k * IV + v) * III + II]    = 1.0f;
            s->coordinatae[(k * IV + v) * II] =
                COORDINATAE[v * II];
            s->coordinatae[(k * IV + v) * II + I]   =
                COORDINATAE[v * II + I];
        }
        per (v = ZEPHYRUM; v < VI; v++)
        {
            s->indices[k * VI + v] = k * IV + INDICES[v];
        }
        s->partes[k].index_primus       = k * VI;
        s->partes[k].indicum            = VI;
        s->partes[k].materia            = (s32)k;
        s->materiae[k].textura          = -I;
        s->materiae[k].limen_alpha      = -1.0f;
        s->materiae[k].color[ZEPHYRUM]  = 1.0f;
        s->materiae[k].color[I]         = 1.0f;
        s->materiae[k].color[II]        = 1.0f;
        s->materiae[k].color[III]       = 1.0f;
    }
    redde s;
}

/* textura RGBA ex octetis in statuam addita; index eius */
interior s32
_texturam_addere (
    CredoContextus* c,
            Statua* s,
               i32  latitudo,
               i32  altitudo,
       constans i8* pixela)
{
    si (!s->texturae)
    {
        s->texturae = (Imago*)_locus(c, IV * magnitudo(Imago));
    }
    s->texturae[s->texturarum].latitudo = latitudo;
    s->texturae[s->texturarum].altitudo = altitudo;
    s->texturae[s->texturarum].pixela    = (i8*)_locus(c,
        (memoriae_index)latitudo * altitudo * IV);
    memcpy(s->texturae[s->texturarum].pixela, pixela,
        (memoriae_index)latitudo * altitudo * IV);
    redde (s32)s->texturarum++;
}

/* pictura LATUS x LATUS in positura quietis; visus datus */
interior StatuaPictura
_pingere (
    CredoContextus* c,
            Statua* s,
               f32  gyrus,
               f32  inclinatio,
               b32  illuminatum)
{
    StereometriaMatrix* m;
         StatuaPictura  p;
           StatuaVisus  visus;

    memset(&p, ZEPHYRUM, magnitudo(p));
    m = (StereometriaMatrix*)_locus(c,
        (s->nodorum + I) * magnitudo(StereometriaMatrix));
    statua_positura(s, -I, 0.0f, m);
    visus.gyrus        = gyrus;
    visus.inclinatio   = inclinatio;
    visus.illuminatum  = illuminatum;
    CREDO_VERUM (statua_pingere(s, m, &visus, LATUS, LATUS, &p,
        c->piscina));
    redde p;
}

interior i32
_tecta (
    constans StatuaPictura* p)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < p->latitudo * p->altitudo; k++)
    {
        n += p->tectum[k] ? I : ZEPHYRUM;
    }
    redde n;
}

interior constans i8*
_pixelum (
    constans StatuaPictura* p,
                       i32  x,
                       i32  y)
{
    redde p->rgba + ((memoriae_index)y * p->latitudo + x) * IV;
}

hic_manens constans f32 Z_UNUM[I]  = { 0.0f };
hic_manens constans f32 Z_DUO[II]  = { 0.0f, -0.5f };

interior vacuum
_sectio_quadratum (
    CredoContextus* c)
{
           Statua* s = _statuam_parare(c, I, Z_UNUM);
    StatuaPictura  p;
    StatuaPictura  a;
    StatuaPictura  b;
              i32  x;
              i32  y;
              b32  intra;

    s->materiae[ZEPHYRUM].color[I]   = 0.0f;
    s->materiae[ZEPHYRUM].color[II]  = 0.0f;
    CREDO_NECESSE (statua_finire(s, c->piscina));
    CREDO_F32_PROXIMUS (s->radius, 1.4142135f, 0.0001f);
    p = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (p.latitudo, LATUS);
    CREDO_AEQUALIS_I32 (_tecta(&p), QUADRATI_LATUS * QUADRATI_LATUS);
    /* quadratum plenum, axibus alineatum, in medio: tectum = rubrum
     * opacum, cetera = album opacum */
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            intra = x >= QUADRATI_PRIMUS
                && x < QUADRATI_PRIMUS + QUADRATI_LATUS
                && y >= QUADRATI_PRIMUS
                && y < QUADRATI_PRIMUS + QUADRATI_LATUS;
            si (   (p.tectum[y * LATUS + x] != ZEPHYRUM) != intra
                || _pixelum(&p, x, y)[ZEPHYRUM] != 255
                || _pixelum(&p, x, y)[I] != (intra ? ZEPHYRUM : 255)
                || _pixelum(&p, x, y)[II] != (intra ? ZEPHYRUM : 255)
                || _pixelum(&p, x, y)[III] != 255)
            {
                CREDO_AEQUALIS_I32 (x * 1000 + y, 0xFFFFFF);
                redde;
            }
        }
    }
    /* margo communis: triangulum quodque solum, deinde ambo -
     * summa exacta (nec foramen nec pixelum bis) */
    s->partes[ZEPHYRUM].indicum = III;
    a = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    s->partes[ZEPHYRUM].index_primus = III;
    b = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    CREDO_VERUM (_tecta(&a) > ZEPHYRUM && _tecta(&b) > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_tecta(&a) + _tecta(&b),
        QUADRATI_LATUS * QUADRATI_LATUS);
    per (x = ZEPHYRUM; x < LATUS * LATUS; x++)
    {
        si (a.tectum[x] && b.tectum[x])
        {
            CREDO_AEQUALIS_I32 (x, 0xFFFFFF);
            redde;
        }
    }
    /* gyrus XLV: quadratum angustius, eadem altitudine in medio */
    s->partes[ZEPHYRUM].index_primus = ZEPHYRUM;
    s->partes[ZEPHYRUM].indicum = VI;
    a = _pingere(c, s, 45.0f, 0.0f, FALSUM);
    CREDO_VERUM (_tecta(&a) < _tecta(&p) * III / IV);
    CREDO_VERUM (_tecta(&a) > _tecta(&p) / II);
}

interior vacuum
_sectio_profunditas (
    CredoContextus* c)
{
           Statua* s = _statuam_parare(c, II, Z_DUO);
    StatuaPictura  p;
              i32  medium = LATUS / II;

    /* pars 0 (z 0, propior) rubra; pars I (z -0.5, post) caerulea,
     * pingitur ULTIMA */
    s->materiae[ZEPHYRUM].color[I]   = 0.0f;
    s->materiae[ZEPHYRUM].color[II]  = 0.0f;
    s->materiae[I].color[ZEPHYRUM]   = 0.0f;
    s->materiae[I].color[I]          = 0.0f;
    CREDO_NECESSE (statua_finire(s, c->piscina));
    p = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_pixelum(&p, medium, medium)[ZEPHYRUM], 255);
    CREDO_AEQUALIS_I32 (_pixelum(&p, medium, medium)[II], ZEPHYRUM);
    /* a tergo (gyrus CLXXX): ambo terga, nihil pingitur */
    p = _pingere(c, s, 180.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_tecta(&p), ZEPHYRUM);
    /* bilaterales a tergo: nunc caerulea propior est */
    s->materiae[ZEPHYRUM].bilateralis = VERUM;
    s->materiae[I].bilateralis = VERUM;
    p = _pingere(c, s, 180.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_pixelum(&p, medium, medium)[ZEPHYRUM],
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_pixelum(&p, medium, medium)[II], 255);
}

interior vacuum
_sectio_tergum (
    CredoContextus* c)
{
           Statua* s = _statuam_parare(c, I, Z_UNUM);
    StatuaPictura  p;
              i32  frontis;

    CREDO_NECESSE (statua_finire(s, c->piscina));
    p        = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    frontis  = _tecta(&p);
    p        = _pingere(c, s, 180.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_tecta(&p), ZEPHYRUM);
    s->materiae[ZEPHYRUM].bilateralis = VERUM;
    p = _pingere(c, s, 180.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_tecta(&p), frontis);
    /* nodus speculatus (scala x negativa): frons manet frons */
    s->materiae[ZEPHYRUM].bilateralis  = FALSUM;
    s->nodi[ZEPHYRUM].scala            = stereometria_vector(-1.0f,
        1.0f, 1.0f);
    p = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_tecta(&p), frontis);
    p = _pingere(c, s, 180.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_tecta(&p), ZEPHYRUM);
}

/* II x II: rubrum, viride / caeruleum, flavum */
hic_manens constans i8 TEXTURA_QUATTUOR[XVI] = {
    255, 0, 0, 255, 0, 255, 0, 255, 0, 0, 255, 255, 255, 255, 0, 255
};

/* II x I: rubrum opacum, rubrum perlucidum */
hic_manens constans i8 TEXTURA_EXCISA[VIII] = {
    255, 0, 0, 255, 255, 0, 0, 0
};

interior vacuum
_sectio_textura (
    CredoContextus* c)
{
           Statua* s = _statuam_parare(c, I, Z_UNUM);
    StatuaPictura  p;
              i32  sinister  = QUADRATI_PRIMUS + V;
              i32  dexter    = QUADRATI_PRIMUS + QUADRATI_LATUS - VI;

    s->materiae[ZEPHYRUM].textura = _texturam_addere(c, s, II, II,
        TEXTURA_QUATTUOR);
    CREDO_NECESSE (statua_finire(s, c->piscina));
    p = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    /* summum sinistrum rubrum, summum dextrum viride, imum sinistrum
     * caeruleum, imum dextrum flavum */
    CREDO_AEQUALIS_I32 (_pixelum(&p, sinister, sinister)[ZEPHYRUM],
        255);
    CREDO_AEQUALIS_I32 (_pixelum(&p, sinister, sinister)[I], ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_pixelum(&p, dexter, sinister)[ZEPHYRUM],
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_pixelum(&p, dexter, sinister)[I], 255);
    CREDO_AEQUALIS_I32 (_pixelum(&p, sinister, dexter)[II], 255);
    CREDO_AEQUALIS_I32 (_pixelum(&p, sinister, dexter)[ZEPHYRUM],
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_pixelum(&p, dexter, dexter)[ZEPHYRUM], 255);
    CREDO_AEQUALIS_I32 (_pixelum(&p, dexter, dexter)[I], 255);
    CREDO_AEQUALIS_I32 (_pixelum(&p, dexter, dexter)[II], ZEPHYRUM);
    /* factor coloris texturam multiplicat */
    s->materiae[ZEPHYRUM].color[ZEPHYRUM] = 0.5f;
    p = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_pixelum(&p, sinister, sinister)[ZEPHYRUM],
        128);
    /* inclinatus (perspectiva): quadrantes locum tenent */
    s->materiae[ZEPHYRUM].color[ZEPHYRUM] = 1.0f;
    p = _pingere(c, s, 20.0f, 30.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_pixelum(&p, LATUS / II - VI, LATUS / II - V)
        [ZEPHYRUM], 255);
    CREDO_AEQUALIS_I32 (_pixelum(&p, LATUS / II + VI, LATUS / II + V)
        [I], 255);
}

interior vacuum
_sectio_excisae (
    CredoContextus* c)
{
           Statua* s = _statuam_parare(c, I, Z_UNUM);
    StatuaPictura  p;

    s->materiae[ZEPHYRUM].textura = _texturam_addere(c, s, II, I,
        TEXTURA_EXCISA);
    CREDO_NECESSE (statua_finire(s, c->piscina));
    /* opaca: alpha texturae neglegitur, totum pingitur */
    p = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_tecta(&p), QUADRATI_LATUS * QUADRATI_LATUS);
    /* excisio: dimidium dextrum non pingitur */
    s->materiae[ZEPHYRUM].limen_alpha = 0.5f;
    p = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_tecta(&p),
        QUADRATI_LATUS * QUADRATI_LATUS / II);
    CREDO_VERUM (p.tectum[LATUS / II * LATUS + QUADRATI_PRIMUS + II]);
    CREDO_FALSUM (p.tectum[LATUS / II * LATUS + QUADRATI_PRIMUS
        + QUADRATI_LATUS - III]);
    CREDO_AEQUALIS_I32 (_pixelum(&p, QUADRATI_PRIMUS + QUADRATI_LATUS
        - III, LATUS / II)[I], 255);
    /* factor alpha materiae totum infra limen fert */
    s->materiae[ZEPHYRUM].color[III] = 0.25f;
    p = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_tecta(&p), ZEPHYRUM);
}

interior vacuum
_sectio_lux (
    CredoContextus* c)
{
           Statua* s = _statuam_parare(c, I, Z_UNUM);
    StatuaPictura  p;
              i32  medium = LATUS / II;
              i32  ad_lucem;
              i32  recta;

    CREDO_NECESSE (statua_finire(s, c->piscina));
    /* planum: album plenum */
    p = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_pixelum(&p, medium, medium)[ZEPHYRUM], 255);
    /* illuminatum, facies recta ad oculum: normalis (0,0,1), lux
     * (-0.5, 0.7, 0.5) / 0.995 -> cos 0.5025 -> 0.35 + 0.65 * 0.5025
     * = 0.6766 -> 173 */
    p      = _pingere(c, s, 0.0f, 0.0f, VERUM);
    recta  = (i32)_pixelum(&p, medium, medium)[ZEPHYRUM];
    CREDO_VERUM (recta >= 172 && recta <= 174);
    CREDO_AEQUALIS_I32 (_pixelum(&p, medium, medium)[I], recta);
    /* facies ad lucem versa (gyrus -XL: normalis ad sinistram)
     * clarior */
    p         = _pingere(c, s, -40.0f, 0.0f, VERUM);
    ad_lucem  = (i32)_pixelum(&p, medium, medium)[ZEPHYRUM];
    CREDO_VERUM (ad_lucem > recta + X);
    /* a luce aversa (gyrus LXXX): fundus solus, XXXV % = 89 */
    p = _pingere(c, s, 80.0f, 0.0f, VERUM);
    CREDO_VERUM (p.tectum[medium * LATUS + medium]);
    CREDO_VERUM (_pixelum(&p, medium, medium)[ZEPHYRUM] >= 88
        && _pixelum(&p, medium, medium)[ZEPHYRUM] <= 90);
    /* emissiva lucem neglegit */
    s->materiae[ZEPHYRUM].emissiva = VERUM;
    p = _pingere(c, s, 80.0f, 0.0f, VERUM);
    CREDO_AEQUALIS_I32 (_pixelum(&p, medium, medium)[ZEPHYRUM], 255);
    /* lux visui affixa: oculus INFRA (inclinatio negativa) faciem
     * sursum ad lucem superam vertit */
    s->materiae[ZEPHYRUM].emissiva = FALSUM;
    p = _pingere(c, s, 0.0f, -40.0f, VERUM);
    CREDO_VERUM ((i32)_pixelum(&p, medium, medium)[ZEPHYRUM]
        > recta + X);
}

interior vacuum
_sectio_margo (
    CredoContextus* c)
{
    hic_manens constans f32 GYRI[IV] = { 0.0f, 90.0f, 180.0f, 270.0f };
    hic_manens constans f32 INCLINATIONES[III] = {
        -85.0f, 15.0f, 85.0f
    };
    hic_manens constans i32  MENSURAE[IV] = { 360, 450, 450, 360 };
              StatuaFructus  f;
                     Statua* s;
         StereometriaMatrix* m;
              StatuaPictura  p;
                StatuaVisus  visus;
                     chorda  g;
                        i32  forma;
                        i32  gyrus;
                        i32  inclinatio;
                        i32  cyclus;
                        i32  x;
                        i32  y;
                        i32  in_ora;
                        i32  tecta;

    g = filum_legere_totum(VIA_LAPIDIS, c->piscina);
    f = statua_glb_legere(g, c->piscina);
    CREDO_NECESSE (f.successus);
    s = f.statua;
    m = (StereometriaMatrix*)_locus(c,
        s->nodorum * magnitudo(StereometriaMatrix));
    visus.illuminatum = VERUM;
    per (forma = ZEPHYRUM; forma < II; forma++)
    {
        per (gyrus = ZEPHYRUM; gyrus < IV; gyrus++)
        {
            per (inclinatio = ZEPHYRUM; inclinatio < III; inclinatio++)
            {
                /* quies: sphaera eam tegit, ora numquam tangitur */
                statua_positura(s, -I, 0.0f, m);
                visus.gyrus       = GYRI[gyrus];
                visus.inclinatio  = INCLINATIONES[inclinatio];
                CREDO_NECESSE (statua_pingere(s, m, &visus,
                    MENSURAE[forma * II], MENSURAE[forma * II + I],
                    &p, c->piscina));
                in_ora  = ZEPHYRUM;
                tecta   = ZEPHYRUM;
                per (y = ZEPHYRUM; y < p.altitudo; y++)
                {
                    per (x = ZEPHYRUM; x < p.latitudo; x++)
                    {
                        si (!p.tectum[y * p.latitudo + x])
                        {
                            perge;
                        }
                        tecta++;
                        si (   x == ZEPHYRUM || y == ZEPHYRUM
                            || x == p.latitudo - I
                            || y == p.altitudo - I)
                        {
                            in_ora++;
                        }
                    }
                }
                CREDO_AEQUALIS_I32 (in_ora, ZEPHYRUM);
                /* et statua magna in pictura: inter VIII % et LX % */
                CREDO_VERUM (tecta > p.latitudo * p.altitudo * II
                    / XXV);
                CREDO_VERUM (tecta < p.latitudo * p.altitudo * III / V);
                /* cyclus (saxum volans picturam relinquere potest):
                 * pingitur sine ruina, statua visibilis manet */
                cyclus = (gyrus + inclinatio) % II;
                statua_positura(s, (s32)cyclus,
                    0.3f * (f32)(gyrus + I), m);
                CREDO_NECESSE (statua_pingere(s, m, &visus,
                    MENSURAE[forma * II], MENSURAE[forma * II + I],
                    &p, c->piscina));
                tecta = ZEPHYRUM;
                per (y = ZEPHYRUM; y < p.altitudo * p.latitudo; y++)
                {
                    tecta += p.tectum[y] ? I : ZEPHYRUM;
                }
                CREDO_VERUM (tecta > p.latitudo * p.altitudo / XXV);
            }
        }
    }
}

interior vacuum
_prope_pingere (
     Statua* s,
    Piscina* piscina)
{
    StereometriaMatrix m[I];
         StatuaPictura p;
           StatuaVisus visus;
                   i32 gyrus;

    statua_positura(s, -I, 0.0f, m);
    visus.inclinatio   = 10.0f;
    visus.illuminatum  = VERUM;
    per (gyrus = ZEPHYRUM; gyrus < 360; gyrus += VII)
    {
        visus.gyrus = (f32)gyrus;
        (vacuum)statua_pingere(s, m, &visus, LATUS, LATUS, &p, piscina);
    }
}

interior vacuum
_sectio_prope (
    CredoContextus* c)
{
           Statua* s = _statuam_parare(c, II, Z_DUO);
    StatuaPictura  p;
              i32  k;

    s->materiae[ZEPHYRUM].bilateralis  = VERUM;
    s->materiae[I].bilateralis         = VERUM;
    CREDO_NECESSE (statua_finire(s, c->piscina));
    /* sphaera mendax parva: geometria (latus II) oculum circumdat,
     * triangula planum propinquum secant et post oculum iacent */
    s->radius = 0.05f;
    CREDO_NON_RUIT (_prope_pingere(s, c->piscina));
    p = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    /* quadratum immane picturam totam tegit */
    CREDO_AEQUALIS_I32 (_tecta(&p), LATUS * LATUS);
    /* a latere (gyrus XC): planum per oculum transit - nihil ruit */
    p = _pingere(c, s, 90.0f, 0.0f, FALSUM);
    CREDO_VERUM (_tecta(&p) <= LATUS * LATUS);
    /* triangulum degeneratum (tres vertices in linea): nihil */
    s = _statuam_parare(c, I, Z_UNUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s->positiones[k * III + I] = 0.0f;
    }
    CREDO_NECESSE (statua_finire(s, c->piscina));
    p = _pingere(c, s, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32 (_tecta(&p), ZEPHYRUM);
}

interior vacuum
_sectio_vacua (
    CredoContextus* c)
{
                Statua* s = _statuam_parare(c, I, Z_UNUM);
    StereometriaMatrix  m[I];
         StatuaPictura  p;

    CREDO_NECESSE (statua_finire(s, c->piscina));
    statua_positura(s, -I, 0.0f, m);
    CREDO_VERUM (statua_pingere(s, m, NIHIL, ZEPHYRUM, ZEPHYRUM, &p,
        c->piscina));
    CREDO_AEQUALIS_I32 (p.latitudo, ZEPHYRUM);
    CREDO_VERUM (statua_pingere(s, m, NIHIL, X, ZEPHYRUM, &p,
        c->piscina));
    CREDO_VERUM (statua_pingere(s, m, NIHIL, I, I, &p, c->piscina));
    CREDO_AEQUALIS_I32 (p.latitudo, I);
    CREDO_VERUM (p.rgba != NIHIL && p.tectum != NIHIL);
    CREDO_VERUM (statua_pingere(s, m, NIHIL, I, 100, &p, c->piscina));
    CREDO_VERUM (statua_pingere(s, m, NIHIL, 100, I, &p, c->piscina));
    /* argumenta nulla */
    CREDO_FALSUM (statua_pingere(NIHIL, m, NIHIL, X, X, &p,
        c->piscina));
    CREDO_FALSUM (statua_pingere(s, m, NIHIL, X, X, NIHIL,
        c->piscina));
    CREDO_FALSUM (statua_pingere(s, NIHIL, NIHIL, X, X, &p,
        c->piscina));
}

interior vacuum
_sectio_determinatum (
    CredoContextus* c)
{
         StatuaFructus  f;
                Statua* s;
    StereometriaMatrix* m;
         StatuaPictura  a;
         StatuaPictura  b;
                chorda  g = filum_legere_totum(VIA_LAPIDIS, c->piscina);

    f = statua_glb_legere(g, c->piscina);
    CREDO_NECESSE (f.successus);
    s = f.statua;
    m = (StereometriaMatrix*)_locus(c,
        s->nodorum * magnitudo(StereometriaMatrix));
    statua_positura(s, ZEPHYRUM, 0.35f, m);
    CREDO_NECESSE (statua_pingere(s, m, NIHIL, 360, 450, &a,
        c->piscina));
    CREDO_NECESSE (statua_pingere(s, m, NIHIL, 360, 450, &b,
        c->piscina));
    CREDO_VERUM (memcmp(a.rgba, b.rgba, 360 * 450 * IV) == ZEPHYRUM);
    CREDO_VERUM (memcmp(a.tectum, b.tectum, 360 * 450) == ZEPHYRUM);
    /* positura alia picturam mutat (cyclus vere movet) */
    statua_positura(s, ZEPHYRUM, 0.7f, m);
    CREDO_NECESSE (statua_pingere(s, m, NIHIL, 360, 450, &b,
        c->piscina));
    CREDO_VERUM (memcmp(a.rgba, b.rgba, 360 * 450 * IV) != ZEPHYRUM);
}

/* digesta (SHA-256 RGBA) lapidis: cyclus 0 ad 0.35 s, visus
 * ordinarius, 360 x 450 - fixa 2026-11-09 postquam Franus picturas
 * vidit et probavit (statuae-plan T4 / T6). Mutatio pictoris quae
 * haec movet oculo iudicanda est, deinde refigenda */
#define DIGESTUM_ILLUMINATI \
    "67937aab0f600d0f10f552c9a59dbd473be27a147e0c2b0aab5ca08cc4e13d6a"
#define DIGESTUM_PLANI \
    "b51d57ceef053ec7a3c924a9b305edf12da859ad27fe1087d5ea8c316e08046a"

interior vacuum
_sectio_fixa (
    CredoContextus* c)
{
    hic_manens constans character* constans SPERATA[II] = {
        DIGESTUM_PLANI, DIGESTUM_ILLUMINATI
    };
         StatuaFructus  f;
                Statua* s;
    StereometriaMatrix* m;
         StatuaPictura  p;
           StatuaVisus  visus;
              Sigillum  sigillum;
             character  hex[SIGILLUM_HEX_MENSURA];
                chorda  g;
                   i32  k;

    g = filum_legere_totum(VIA_LAPIDIS, c->piscina);
    f = statua_glb_legere(g, c->piscina);
    CREDO_NECESSE (f.successus);
    s = f.statua;
    m = (StereometriaMatrix*)_locus(c,
        s->nodorum * magnitudo(StereometriaMatrix));
    statua_positura(s, ZEPHYRUM, 0.35f, m);
    visus.gyrus       = STATUA_GYRUS_ORDINARIUS;
    visus.inclinatio  = STATUA_INCLINATIO_ORDINARIA;
    per (k = ZEPHYRUM; k < II; k++)
    {
        visus.illuminatum = (b32)k;
        CREDO_NECESSE (statua_pingere(s, m, &visus, 360, 450, &p,
            c->piscina));
        sigillum = sigillum_computare(p.rgba, 360 * 450 * IV);
        sigillum_hex(&sigillum, hex);
        si (strcmp(hex, SPERATA[k]) != ZEPHYRUM)
        {
            printf("  digestum %s: %s\n", k ? "illuminati" : "plani",
                hex);
        }
        CREDO_VERUM (strcmp(hex, SPERATA[k]) == ZEPHYRUM);
    }
}


/* ==================================================
 * Scaena (mundus-plan T3): statuae locatae, visus parallelus
 * ================================================== */

#define SCAENAE_LATUS   LXIV

/* scaena in positura quietis; matrices cuiusque statuae hic fiunt */
interior StatuaScaenaPictura
_scaenam_pingere (
           CredoContextus* c,
                   Statua* constans* statuae,
    constans StereometriaMatrix* locationes,
                      i32  numerus,
                      f32  gyrus,
                      f32  inclinatio,
                      s32  origo_x,
                      s32  origo_y)
{
           StatuaLocata* l;
    StatuaScaenaPictura  p;
      StatuaScaenaVisus  visus;
     StereometriaMatrix* m;
                    i32  k;

    memset(&p, ZEPHYRUM, magnitudo(p));
    l = (StatuaLocata*)_locus(c, (numerus
        + I) * magnitudo(StatuaLocata));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        m = (StereometriaMatrix*)_locus(c,
            (statuae[k]->nodorum + I) * magnitudo(StereometriaMatrix));
        statua_positura(statuae[k], -I, 0.0f, m);
        l[k].statua    = statuae[k];
        l[k].matrices  = m;
        l[k].sphaerae  = NIHIL;
        l[k].locatio   = locationes ? locationes[k]
            : stereometria_identitas();
    }
    visus.gyrus                = gyrus;
    visus.inclinatio           = inclinatio;
    visus.pixela_per_unitatem  = 10.0f;
    visus.origo_x              = origo_x;
    visus.origo_y              = origo_y;
    visus.illuminatum          = FALSUM;
    CREDO_VERUM (statua_scaenam_pingere(l, numerus, &visus,
        SCAENAE_LATUS, SCAENAE_LATUS, &p, c->piscina));
    redde p;
}

interior memoriae_index
_scaenae_locus (
    i32 x,
    i32 y)
{
    redde (memoriae_index)y * SCAENAE_LATUS + x;
}

/* quadratum cum textura II x II (ruber, viridis / caeruleus, flavus) */
interior Statua*
_statuam_cum_textura (
    CredoContextus* c)
{
    hic_manens constans i8 QUADRANTES[XVI] = {
        255, 0, 0, 255, 0, 255, 0, 255, 0, 0, 255, 255, 255, 255, 0, 255
    };
    Statua* s = _statuam_parare(c, I, Z_UNUM);

    s->materiae[ZEPHYRUM].textura = _texturam_addere(c, s, II, II,
        QUADRANTES);
    CREDO_VERUM (statua_finire(s, c->piscina));
    redde s;
}

interior vacuum
_sectio_scaena_proicere (
    CredoContextus* c)
{
    StatuaScaenaVisus visus;
                  f32 x            = 0.0f;
                  f32 y            = 0.0f;
                  f32 profunditas  = 0.0f;

    (vacuum)c;
    memset(&visus, ZEPHYRUM, magnitudo(visus));
    visus.pixela_per_unitatem = 10.0f;
    /* origo picturae proiectionem non movet: pixela MUNDI */
    visus.origo_x = 77;
    visus.origo_y = -5;
    statua_scaena_proicere(&visus, stereometria_vector(1.0f, 2.0f,
        3.0f),
        &x, &y, &profunditas);
    CREDO_F32_PROXIMUS (x, 10.0f, 0.0001f);
    CREDO_F32_PROXIMUS (y, -20.0f, 0.0001f);
    CREDO_F32_PROXIMUS (profunditas, -3.0f, 0.0001f);
    /* gyrus XC: +x mundi ab oculo recedit (frons statuae ad dextram
     * vertitur, ut in statua_pingere) */
    visus.gyrus = 90.0f;
    statua_scaena_proicere(&visus, stereometria_vector(0.0f, 0.0f,
        1.0f),
        &x, &y, &profunditas);
    CREDO_F32_PROXIMUS (x, 10.0f, 0.0001f);
    CREDO_F32_PROXIMUS (profunditas, 0.0f, 0.0001f);
    /* inclinatio XC: oculus desuper, +y mundi ad oculum */
    visus.gyrus       = 0.0f;
    visus.inclinatio  = 90.0f;
    statua_scaena_proicere(&visus, stereometria_vector(0.0f, 1.0f,
        0.0f),
        &x, &y, &profunditas);
    CREDO_F32_PROXIMUS (y, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (profunditas, -1.0f, 0.0001f);
}

/* origines pixelis integris diversae: pixela communia eadem octetim
 * (rgba, tectum, profunditas) */
interior vacuum
_sectio_scaena_lapsus (
    CredoContextus* c)
{
                 Statua* s = _statuam_cum_textura(c);
    StatuaScaenaPictura  a;
    StatuaScaenaPictura  b;
                    i32  x;
                    i32  y;
                    i32  communia  = ZEPHYRUM;
                    i32  tecta     = ZEPHYRUM;
                    i32  diversa   = ZEPHYRUM;

    a = _scaenam_pingere(c, &s, NIHIL, I, 45.0f, 35.0f, -XXXII, -XXXII);
    b = _scaenam_pingere(c, &s, NIHIL, I, 45.0f, 35.0f, -XXIX, -XXXVII);
    /* pixelum mundi (wx, wy): in a ad (wx + 32, wy + 32), in b ad
     * (wx + 29, wy + 37) -> b(x, y) = a(x + 3, y - 5) */
    per (y = V; y < SCAENAE_LATUS; y++)
    {
        per (x = ZEPHYRUM; x + III < SCAENAE_LATUS; x++)
        {
            communia++;
            tecta += b.tectum[_scaenae_locus(x, y)] ? I : ZEPHYRUM;
            si (   memcmp(b.rgba + _scaenae_locus(x, y) * IV,
                       a.rgba + _scaenae_locus(x + III, y - V) * IV, IV)
                || b.tectum[_scaenae_locus(x, y)]
                   != a.tectum[_scaenae_locus(x + III, y - V)]
                || memcmp(&b.profunditas[_scaenae_locus(x, y)],
                       &a.profunditas[_scaenae_locus(x + III, y - V)],
                       magnitudo(f32)))
            {
                diversa++;
            }
        }
    }
    CREDO_AEQUALIS_I32 (diversa, ZEPHYRUM);
    /* probatio non vacua: statua partem picturae tegit, non totam */
    CREDO_VERUM (tecta > C);
    CREDO_VERUM (tecta < communia);
}

/* duae statuae: propior tegit, tectum nominat; ordo pingendi nihil
 * mutat praeter numeros tecti */
interior vacuum
_sectio_scaena_tectum (
    CredoContextus* c)
{
                 Statua* statuae[II];
                 Statua* inversae[II];
     StereometriaMatrix  locationes[II];
     StereometriaMatrix  locationes_inversae[II];
    StatuaScaenaPictura  p;
    StatuaScaenaPictura  q;
                    i32  k;

    statuae[ZEPHYRUM]  = _statuam_parare(c, I, Z_UNUM);
    statuae[I]         = _statuam_parare(c, I, Z_UNUM);
    /* altera rubra, unitate dextrorsum et unitate remotior */
    statuae[I]->materiae[ZEPHYRUM].color[I]   = 0.0f;
    statuae[I]->materiae[ZEPHYRUM].color[II]  = 0.0f;
    CREDO_NECESSE (statua_finire(statuae[ZEPHYRUM], c->piscina));
    CREDO_NECESSE (statua_finire(statuae[I], c->piscina));
    locationes[ZEPHYRUM]  = stereometria_identitas();
    locationes[I]         = stereometria_translatio(
        stereometria_vector(1.0f, 0.0f, -1.0f));
    p = _scaenam_pingere(c, statuae, locationes, II, 0.0f, 0.0f, -XXXII,
        -XXXII);
    /* prima x in [-10, 10), altera in [0, 20); y ambae [-10, 10) */
    CREDO_AEQUALIS_I32 (p.tectum[_scaenae_locus(XXXII - V, XXXII)], I);
    CREDO_AEQUALIS_I32 (p.tectum[_scaenae_locus(XXXII + V, XXXII)], I);
    CREDO_AEQUALIS_I32 (p.tectum[_scaenae_locus(XXXII + XV, XXXII)],
        II);
    CREDO_AEQUALIS_I32 (p.tectum[_scaenae_locus(XXXII + XXV, XXXII)],
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (p.tectum[_scaenae_locus(XXXII - XV, XXXII)],
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (p.rgba[_scaenae_locus(XXXII + V, XXXII) * IV
        + I],
        255);
    CREDO_AEQUALIS_I32 (p.rgba[_scaenae_locus(XXXII + XV, XXXII) * IV
        + I],
        ZEPHYRUM);
    CREDO_F32_PROXIMUS (p.profunditas[_scaenae_locus(XXXII + V, XXXII)],
        0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (p.profunditas[_scaenae_locus(XXXII + XV,
        XXXII)],
        1.0f, 0.0001f);
    /* vacuum: album, profunditas maxima */
    CREDO_AEQUALIS_I32 (p.rgba[ZEPHYRUM], 255);
    CREDO_VERUM (p.profunditas[ZEPHYRUM] > 1.0e20f);
    /* ordo inversus */
    inversae[ZEPHYRUM]             = statuae[I];
    inversae[I]                    = statuae[ZEPHYRUM];
    locationes_inversae[ZEPHYRUM]  = locationes[I];
    locationes_inversae[I]         = locationes[ZEPHYRUM];
    q = _scaenam_pingere(c, inversae, locationes_inversae, II, 0.0f,
        0.0f,
        -XXXII, -XXXII);
    CREDO_VERUM (memcmp(p.rgba, q.rgba,
        SCAENAE_LATUS * SCAENAE_LATUS * IV) == ZEPHYRUM);
    CREDO_VERUM (memcmp(p.profunditas, q.profunditas,
        SCAENAE_LATUS * SCAENAE_LATUS * magnitudo(f32)) == ZEPHYRUM);
    per (k = ZEPHYRUM; k < SCAENAE_LATUS * SCAENAE_LATUS; k++)
    {
        si (   (p.tectum[k] == ZEPHYRUM) != (q.tectum[k] == ZEPHYRUM)
            || (p.tectum[k] && p.tectum[k] + q.tectum[k] != III))
        {
            frange;
        }
    }
    CREDO_AEQUALIS_I32 (k, SCAENAE_LATUS * SCAENAE_LATUS);
}

/* locatio: translatio unitatis = X pixela exacte */
interior vacuum
_sectio_scaena_locatio (
    CredoContextus* c)
{
                 Statua* s = _statuam_cum_textura(c);
     StereometriaMatrix  locatio;
    StatuaScaenaPictura  a;
    StatuaScaenaPictura  b;
                    i32  x;
                    i32  y;
                    i32  diversa = ZEPHYRUM;

    locatio = stereometria_translatio(stereometria_vector(1.0f, -0.5f,
        0.0f));
    a = _scaenam_pingere(c, &s, NIHIL, I, 0.0f, 0.0f, -XXXII, -XXXII);
    b = _scaenam_pingere(c, &s, &locatio, I, 0.0f, 0.0f, -XXXII,
        -XXXII);
    /* +x mundi: X pixela dextrorsum; -0.5 y mundi: V pixela deorsum */
    per (y = V; y < SCAENAE_LATUS; y++)
    {
        per (x = X; x < SCAENAE_LATUS; x++)
        {
            si (   memcmp(b.rgba + _scaenae_locus(x, y) * IV,
                       a.rgba + _scaenae_locus(x - X, y - V) * IV, IV)
                || b.tectum[_scaenae_locus(x, y)]
                   != a.tectum[_scaenae_locus(x - X, y - V)])
            {
                diversa++;
            }
        }
    }
    CREDO_AEQUALIS_I32 (diversa, ZEPHYRUM);
    /* quadratum [-10, 10) pixela: XX x XX tecta, textura: quadrans
     * summus sinister ruber */
    y = ZEPHYRUM;
    per (x = ZEPHYRUM; x < SCAENAE_LATUS * SCAENAE_LATUS; x++)
    {
        y += a.tectum[x] ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32 (y, XX * XX);
    CREDO_AEQUALIS_I32 (a.rgba[_scaenae_locus(XXVII, XXVII) * IV], 255);
    CREDO_AEQUALIS_I32 (a.rgba[_scaenae_locus(XXVII, XXVII) * IV + I],
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (a.rgba[_scaenae_locus(XXXVII, XXXVII) * IV + I],
        255);
    CREDO_AEQUALIS_I32 (a.rgba[_scaenae_locus(XXXVII, XXXVII) * IV],
        255);
}

/* tergum: a tergo visum non pingitur nisi bilateralis */
interior vacuum
_sectio_scaena_tergum (
    CredoContextus* c)
{
                 Statua* s = _statuam_parare(c, I, Z_UNUM);
    StatuaScaenaPictura  p;
                    i32  k;
                    i32  tecta = ZEPHYRUM;

    CREDO_NECESSE (statua_finire(s, c->piscina));
    p = _scaenam_pingere(c, &s, NIHIL, I, 180.0f, 0.0f, -XXXII, -XXXII);
    per (k = ZEPHYRUM; k < SCAENAE_LATUS * SCAENAE_LATUS; k++)
    {
        tecta += p.tectum[k] ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32 (tecta, ZEPHYRUM);
    s->materiae[ZEPHYRUM].bilateralis = VERUM;
    p = _scaenam_pingere(c, &s, NIHIL, I, 180.0f, 0.0f, -XXXII, -XXXII);
    per (k = ZEPHYRUM; k < SCAENAE_LATUS * SCAENAE_LATUS; k++)
    {
        tecta += p.tectum[k] ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32 (tecta, XX * XX);
}

interior vacuum
_sectio_scaena_vacua (
    CredoContextus* c)
{
                 Statua* s = _statuam_parare(c, I, Z_UNUM);
     StereometriaMatrix  m[II];
           StatuaLocata  l[II];
      StatuaScaenaVisus  visus;
    StatuaScaenaPictura  p;
                    i32  k;

    CREDO_NECESSE (statua_finire(s, c->piscina));
    statua_positura(s, -I, 0.0f, m);
    memset(l, ZEPHYRUM, magnitudo(l));
    l[ZEPHYRUM].statua    = s;
    l[ZEPHYRUM].matrices  = m;
    l[ZEPHYRUM].sphaerae  = NIHIL;
    l[ZEPHYRUM].locatio   = stereometria_identitas();
    memset(&visus, ZEPHYRUM, magnitudo(visus));
    visus.pixela_per_unitatem = 10.0f;
    CREDO_VERUM (statua_scaenam_pingere(l, I, &visus, ZEPHYRUM,
        ZEPHYRUM,
        &p, c->piscina));
    CREDO_VERUM (statua_scaenam_pingere(l, I, &visus, I, I, &p,
        c->piscina));
    CREDO_AEQUALIS_I32 (p.tectum[ZEPHYRUM], I);
    /* nulla statua: pictura alba */
    CREDO_VERUM (statua_scaenam_pingere(NIHIL, ZEPHYRUM, &visus, VIII,
        VIII, &p, c->piscina));
    per (k = ZEPHYRUM; k < LXIV; k++)
    {
        si (p.tectum[k] || p.rgba[k * IV] != 255)
        {
            frange;
        }
    }
    CREDO_AEQUALIS_I32 (k, LXIV);
    /* recusationes */
    CREDO_FALSUM (statua_scaenam_pingere(l, STATUA_LOCATAE_MAXIMAE + I,
        &visus, VIII, VIII, &p, c->piscina));
    CREDO_FALSUM (statua_scaenam_pingere(l, I, NIHIL, VIII, VIII, &p,
        c->piscina));
    CREDO_FALSUM (statua_scaenam_pingere(NIHIL, I, &visus, VIII, VIII,
        &p, c->piscina));
    visus.pixela_per_unitatem = 0.0f;
    CREDO_FALSUM (statua_scaenam_pingere(l, I, &visus, VIII, VIII, &p,
        c->piscina));
    visus.pixela_per_unitatem  = 10.0f;
    l[ZEPHYRUM].statua         = NIHIL;
    CREDO_FALSUM (statua_scaenam_pingere(l, I, &visus, VIII, VIII, &p,
        c->piscina));
}

/* lapis in quiete, XLV / XXXV, XL pixela per unitatem, CXXVIII
 * quadrata in pedibus eius posita: digestum fixum + determinatum */
#define DIGESTUM_SCAENAE \
    "0d3985455f6af5d0b52063d425d1bc170e5b541e242fb7487a12dc075a4a7ce8"

interior vacuum
_sectio_scaena_fixa (
    CredoContextus* c)
{
          StatuaFructus  f;
                 Statua* s;
     StereometriaMatrix* m;
           StatuaLocata  l;
      StatuaScaenaVisus  visus;
    StatuaScaenaPictura  p;
    StatuaScaenaPictura  q;
               Sigillum  sigillum;
              character  hex[SIGILLUM_HEX_MENSURA];
                    f32  x            = 0.0f;
                    f32  y            = 0.0f;
                    f32  profunditas  = 0.0f;
                    i32  k;
                    i32  tecta = ZEPHYRUM;

    f = statua_glb_legere(filum_legere_totum(VIA_LAPIDIS, c->piscina),
        c->piscina);
    CREDO_NECESSE (f.successus);
    s = f.statua;
    m = (StereometriaMatrix*)_locus(c,
        (s->nodorum + I) * magnitudo(StereometriaMatrix));
    statua_positura(s, -I, 0.0f, m);
    l.statua    = s;
    l.matrices  = m;
    l.sphaerae  = NIHIL;
    l.locatio   = stereometria_identitas();
    memset(&visus, ZEPHYRUM, magnitudo(visus));
    visus.gyrus                = 45.0f;
    visus.inclinatio           = 35.0f;
    visus.pixela_per_unitatem  = 40.0f;
    visus.illuminatum          = VERUM;
    statua_scaena_proicere(&visus, s->centrum, &x, &y, &profunditas);
    visus.origo_x = (s32)x - LXIV;
    visus.origo_y = (s32)y - LXIV;
    CREDO_NECESSE (statua_scaenam_pingere(&l, I, &visus, CXXVIII,
        CXXVIII,
        &p, c->piscina));
    CREDO_NECESSE (statua_scaenam_pingere(&l, I, &visus, CXXVIII,
        CXXVIII,
        &q, c->piscina));
    CREDO_VERUM (memcmp(p.rgba, q.rgba, CXXVIII * CXXVIII * IV)
        == ZEPHYRUM);
    per (k = ZEPHYRUM; k < CXXVIII * CXXVIII; k++)
    {
        tecta += p.tectum[k] ? I : ZEPHYRUM;
    }
    CREDO_VERUM (tecta > M);
    sigillum = sigillum_computare(p.rgba, CXXVIII * CXXVIII * IV);
    sigillum_hex(&sigillum, hex);
    si (strcmp(hex, DIGESTUM_SCAENAE) != ZEPHYRUM)
    {
        printf("  digestum scaenae: %s (tecta %u)\n", hex, tecta);
    }
    CREDO_VERUM (strcmp(hex, DIGESTUM_SCAENAE) == ZEPHYRUM);
}


/* ==================================================
 * Scaena perspectiva: oculus liber
 * ================================================== */

interior StatuaOculus
_oculus (
    f32 x,
    f32 y,
    f32 z,
    f32 gyrus,
    f32 inclinatio)
{
    StatuaOculus o;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.locus       = stereometria_vector(x, y, z);
    o.gyrus       = gyrus;
    o.inclinatio  = inclinatio;
    o.campus      = 90.0f;
    o.prope       = 0.1f;
    redde o;
}

/* vector spatii oculi in directionem mundi (rotatio inversa) */
interior StereometriaVector
_ex_oculo (
    constans StatuaOculus* o,
                      f32  x,
                      f32  y,
                      f32  z)
{
    redde stereometria_punctum_transformare(stereometria_multiplicare(
        stereometria_rotatio_y(-o->gyrus * STEREOMETRIA_PI / 180.0f),
        stereometria_rotatio_x(-o->inclinatio * STEREOMETRIA_PI
            / 180.0f)), stereometria_vector(x, y, z), NIHIL);
}

interior StatuaScaenaPictura
_oculo_pingere_modo (
                 CredoContextus* c,
                         Statua* constans* statuae,
    constans StereometriaMatrix* locationes,
                            i32  numerus,
          constans StatuaOculus* oculus,
                            i32  latitudo,
                            i32  altitudo,
                            b32  sphaeris)
{
           StatuaLocata* l;
    StatuaScaenaPictura  p;
     StereometriaMatrix* m;
                    i32  k;

    memset(&p, ZEPHYRUM, magnitudo(p));
    l = (StatuaLocata*)_locus(c, (numerus
        + I) * magnitudo(StatuaLocata));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        m = (StereometriaMatrix*)_locus(c,
            (statuae[k]->nodorum + I) * magnitudo(StereometriaMatrix));
        statua_positura(statuae[k], -I, 0.0f, m);
        l[k].statua    = statuae[k];
        l[k].matrices  = m;
        l[k].sphaerae  = sphaeris
            ? statua_sphaerae_partium(statuae[k], c->piscina) : NIHIL;
        l[k].locatio   = locationes ? locationes[k]
            : stereometria_identitas();
    }
    CREDO_VERUM (statua_scaenam_pingere_oculo(l, numerus, oculus,
        latitudo, altitudo, &p, c->piscina));
    redde p;
}

interior StatuaScaenaPictura
_oculo_pingere (
                 CredoContextus* c,
                         Statua* constans* statuae,
    constans StereometriaMatrix* locationes,
                            i32  numerus,
          constans StatuaOculus* oculus,
                            i32  latitudo,
                            i32  altitudo)
{
    redde _oculo_pingere_modo(c, statuae, locationes, numerus, oculus,
        latitudo, altitudo, FALSUM);
}

interior StereometriaMatrix
_scala (
    StereometriaVector scala)
{
    redde stereometria_ex_trs(stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_quaternio_identitas(), scala);
}

interior StereometriaMatrix
_rotatio_z (
    f32 angulus)
{
    StereometriaQuaternio q;

    q.x = 0.0f;
    q.y = 0.0f;
    q.z = (f32)sin((f64)angulus * 0.5);
    q.w = (f32)cos((f64)angulus * 0.5);
    redde stereometria_ex_trs(stereometria_vector(0.0f, 0.0f, 0.0f), q,
        stereometria_vector(1.0f, 1.0f, 1.0f));
}

/* picturae duae in omni pixelo conveniunt */
interior b32
_picturae_eaedem (
    constans StatuaScaenaPictura* a,
    constans StatuaScaenaPictura* b)
{
    memoriae_index pixela = (memoriae_index)a->latitudo * a->altitudo;

    redde a->latitudo == b->latitudo && a->altitudo == b->altitudo
        && memcmp(a->rgba, b->rgba, pixela * IV) == ZEPHYRUM
        && memcmp(a->tectum, b->tectum, pixela) == ZEPHYRUM
        && memcmp(a->profunditas, b->profunditas,
               pixela * magnitudo(f32)) == ZEPHYRUM;
}

/* pixela tecta in rectangulo [x0, x1) x [y0, y1); *extra = tecta
 * extra id */
interior i32
_tecta_in (
    constans StatuaScaenaPictura* p,
                             i32  x0,
                             i32  y0,
                             i32  x1,
                             i32  y1,
                             i32* extra)
{
    i32 intra = ZEPHYRUM;
    i32 x;
    i32 y;

    *extra = ZEPHYRUM;
    per (y = ZEPHYRUM; y < p->altitudo; y++)
    {
        per (x = ZEPHYRUM; x < p->latitudo; x++)
        {
            si (!p->tectum[(memoriae_index)y * p->latitudo + x])
            {
                perge;
            }
            si (x >= x0 && x < x1 && y >= y0 && y < y1)
            {
                intra++;
            }
            alioquin
            {
                (*extra)++;
            }
        }
    }
    redde intra;
}

/* quadratum lateris II, oculus V ante, campus XC: dimidium latus =
 * XXXII / V = 6.4 pixela -> centra XXVI..XXXVII tecta, XII per latus.
 * Pictura latior: campus verticalis idem, mensura eadem */
interior vacuum
_sectio_oculus_quadratum (
    CredoContextus* c)
{
                 Statua* s = _statuam_parare(c, I, Z_UNUM);
           StatuaOculus  o = _oculus(0.0f, 0.0f, 5.0f, 0.0f, 0.0f);
    StatuaScaenaPictura  p;
    StatuaScaenaPictura  q;
                    i32  extra;

    CREDO_NECESSE (statua_finire(s, c->piscina));
    p = _oculo_pingere(c, &s, NIHIL, I, &o, LXIV, LXIV);
    CREDO_AEQUALIS_I32 (_tecta_in(&p, XXVI, XXVI, XXXVIII, XXXVIII,
        &extra), XII * XII);
    CREDO_AEQUALIS_I32 (extra, ZEPHYRUM);
    CREDO_F32_PROXIMUS (p.profunditas[XXXII * LXIV + XXXII], 5.0f,
        0.001f);
    CREDO_F32_PROXIMUS (p.profunditas[XXVI * LXIV + XXXVII], 5.0f,
        0.001f);
    CREDO_VERUM (p.profunditas[ZEPHYRUM] > 1.0e20f);
    CREDO_AEQUALIS_I32 (p.rgba[ZEPHYRUM], 255);
    /* determinatum */
    q = _oculo_pingere(c, &s, NIHIL, I, &o, LXIV, LXIV);
    CREDO_VERUM (memcmp(p.rgba, q.rgba, LXIV * LXIV * IV) == ZEPHYRUM);
    CREDO_VERUM (memcmp(p.profunditas, q.profunditas,
        LXIV * LXIV * magnitudo(f32)) == ZEPHYRUM);
    /* pictura CXXVIII x LXIV */
    q = _oculo_pingere(c, &s, NIHIL, I, &o, CXXVIII, LXIV);
    CREDO_AEQUALIS_I32 (_tecta_in(&q, LVIII, XXVI, LXX, XXXVIII,
        &extra), XII * XII);
    CREDO_AEQUALIS_I32 (extra, ZEPHYRUM);
    /* campus angustior: maius. tan(22.5) = 0.4142: dimidium latus
     * 15.45 -> centra XVII..XLVI, XXX per latus */
    o.campus  = 45.0f;
    q         = _oculo_pingere(c, &s, NIHIL, I, &o, LXIV, LXIV);
    CREDO_AEQUALIS_I32 (_tecta_in(&q, XVII, XVII, XLVII, XLVII,
        &extra), XXX * XXX);
    CREDO_AEQUALIS_I32 (extra, ZEPHYRUM);
}

/* gyrus et inclinatio: punctum in axe visus in medium cadit; +x
 * oculi dextrorsum, +y sursum; pictura cum proiectione convenit */
interior vacuum
_sectio_oculus_directio (
    CredoContextus* c)
{
                 Statua* s = _statuam_parare(c, I, Z_UNUM);
           StatuaOculus  o = _oculus(3.0f, 2.0f, 7.0f, 40.0f, 25.0f);
     StereometriaVector  ante;
     StereometriaMatrix  locatio;
    StatuaScaenaPictura  p;
                    f32  x = 0.0f;
                    f32  y = 0.0f;
                    f32  d = 0.0f;

    s->materiae[ZEPHYRUM].bilateralis = VERUM;
    CREDO_NECESSE (statua_finire(s, c->piscina));
    ante = stereometria_addere(o.locus, _ex_oculo(&o, 0.0f, 0.0f,
        -4.0f));
    CREDO_VERUM (statua_oculus_proicere(&o, LXIV, LXIV, ante, &x, &y,
        &d));
    CREDO_F32_PROXIMUS (x, 32.0f, 0.001f);
    CREDO_F32_PROXIMUS (y, 32.0f, 0.001f);
    CREDO_F32_PROXIMUS (d, 4.0f, 0.001f);
    CREDO_VERUM (statua_oculus_proicere(&o, LXIV, LXIV,
        stereometria_addere(o.locus, _ex_oculo(&o, 1.0f, 0.0f, -4.0f)),
        &x, &y, &d));
    CREDO_F32_PROXIMUS (x, 40.0f, 0.001f);
    CREDO_F32_PROXIMUS (y, 32.0f, 0.001f);
    CREDO_VERUM (statua_oculus_proicere(&o, LXIV, LXIV,
        stereometria_addere(o.locus, _ex_oculo(&o, 0.0f, 1.0f, -4.0f)),
        &x, &y, &d));
    CREDO_F32_PROXIMUS (x, 32.0f, 0.001f);
    CREDO_F32_PROXIMUS (y, 24.0f, 0.001f);
    /* gyrus 0, inclinatio 0: ad -z; inclinatio positiva deorsum */
    ante = _ex_oculo(&o, 0.0f, 0.0f, -1.0f);
    CREDO_VERUM (ante.y < -0.4f && ante.y > -0.45f);
    /* quadratum in eo puncto: medium picturae tegit, distantia IV
     * (centrum pixeli dimidio pixelo a medio abest, planum obliquum) */
    locatio = stereometria_translatio(stereometria_addere(o.locus,
        _ex_oculo(&o, 0.0f, 0.0f, -4.0f)));
    p = _oculo_pingere(c, &s, &locatio, I, &o, LXIV, LXIV);
    CREDO_AEQUALIS_I32 (p.tectum[XXXII * LXIV + XXXII], I);
    CREDO_F32_PROXIMUS (p.profunditas[XXXII * LXIV + XXXII], 4.0f,
        0.15f);
    CREDO_AEQUALIS_I32 (p.tectum[ZEPHYRUM], ZEPHYRUM);
}

/* duae statuae: index in tecto, propior vincit, ordo nihil mutat */
interior vacuum
_sectio_oculus_tectum (
    CredoContextus* c)
{
                 Statua* statuae[II];
                 Statua* inversae[II];
     StereometriaMatrix  locationes[II];
     StereometriaMatrix  locationes_inversae[II];
           StatuaOculus  o = _oculus(0.0f, 0.0f, 5.0f, 0.0f, 0.0f);
    StatuaScaenaPictura  p;
    StatuaScaenaPictura  q;

    statuae[ZEPHYRUM] = _statuam_parare(c, I, Z_UNUM);
    statuae[I] = _statuam_parare(c, I, Z_UNUM);
    statuae[I]->materiae[ZEPHYRUM].color[I] = 0.0f;
    statuae[I]->materiae[ZEPHYRUM].color[II] = 0.0f;
    CREDO_NECESSE (statua_finire(statuae[ZEPHYRUM], c->piscina));
    CREDO_NECESSE (statua_finire(statuae[I], c->piscina));
    locationes[ZEPHYRUM]  = stereometria_identitas();
    locationes[I]         = stereometria_translatio(
        stereometria_vector(1.0f, 0.0f, -1.0f));
    /* prima x in [25.6, 38.4); altera (distantia VI) in [32, 42.67) */
    p = _oculo_pingere(c, statuae, locationes, II, &o, LXIV, LXIV);
    CREDO_AEQUALIS_I32 (p.tectum[XXXII * LXIV + XXX], I);
    CREDO_AEQUALIS_I32 (p.tectum[XXXII * LXIV + XXXV], I);
    CREDO_AEQUALIS_I32 (p.tectum[XXXII * LXIV + XL], II);
    CREDO_AEQUALIS_I32 (p.tectum[XXXII * LXIV + XLV], ZEPHYRUM);
    CREDO_AEQUALIS_I32 (p.rgba[(XXXII * LXIV + XXXV) * IV + I], 255);
    CREDO_AEQUALIS_I32 (p.rgba[(XXXII * LXIV + XL) * IV + I],
        ZEPHYRUM);
    CREDO_F32_PROXIMUS (p.profunditas[XXXII * LXIV + XXXV], 5.0f,
        0.001f);
    CREDO_F32_PROXIMUS (p.profunditas[XXXII * LXIV + XL], 6.0f,
        0.001f);
    inversae[ZEPHYRUM]             = statuae[I];
    inversae[I]                    = statuae[ZEPHYRUM];
    locationes_inversae[ZEPHYRUM]  = locationes[I];
    locationes_inversae[I]         = locationes[ZEPHYRUM];
    q = _oculo_pingere(c, inversae, locationes_inversae, II, &o, LXIV,
        LXIV);
    CREDO_VERUM (memcmp(p.rgba, q.rgba, LXIV * LXIV * IV) == ZEPHYRUM);
    CREDO_VERUM (memcmp(p.profunditas, q.profunditas,
        LXIV * LXIV * magnitudo(f32)) == ZEPHYRUM);
    CREDO_AEQUALIS_I32 (q.tectum[XXXII * LXIV + XL], I);
    CREDO_AEQUALIS_I32 (q.tectum[XXXII * LXIV + XXXV], II);
}

/* post oculum nihil; quadratum quod planum propinquum secat ex parte
 * pingitur, in latere uno picturae */
interior vacuum
_sectio_oculus_prope (
    CredoContextus* c)
{
                 Statua* s = _statuam_parare(c, I, Z_UNUM);
           StatuaOculus  o = _oculus(0.0f, 0.0f, -5.0f, 0.0f, 0.0f);
    StatuaScaenaPictura  p;
                    i32  extra;
                    i32  sinistra;
                    f32  x = -1.0f;
                    f32  y = -1.0f;
                    f32  d = -1.0f;

    s->materiae[ZEPHYRUM].bilateralis = VERUM;
    CREDO_NECESSE (statua_finire(s, c->piscina));
    p = _oculo_pingere(c, &s, NIHIL, I, &o, LXIV, LXIV);
    CREDO_AEQUALIS_I32 (_tecta_in(&p, ZEPHYRUM, ZEPHYRUM, LXIV, LXIV,
        &extra), ZEPHYRUM);
    CREDO_FALSUM (statua_oculus_proicere(&o, LXIV, LXIV,
        stereometria_vector(0.0f, 0.0f, 0.0f), &x, &y, &d));
    CREDO_F32_PROXIMUS (x, -1.0f, 0.0f);
    CREDO_F32_PROXIMUS (d, -1.0f, 0.0f);
    /* oculus iuxta planum quadrati, secundum id spectans */
    o         = _oculus(0.0f, 0.0f, 0.3f, 90.0f, 0.0f);
    p         = _oculo_pingere(c, &s, NIHIL, I, &o, LXIV, LXIV);
    sinistra  = _tecta_in(&p, ZEPHYRUM, ZEPHYRUM, XXXII, LXIV, &extra);
    CREDO_VERUM (sinistra + extra > C);
    CREDO_VERUM (sinistra == ZEPHYRUM || extra == ZEPHYRUM);
}

/* lux mundi: facies eandem claritatem tenet dum oculus vertitur; lux
 * visui affixa (vector nullus) cum oculo mutatur */
interior vacuum
_sectio_oculus_lux (
    CredoContextus* c)
{
                 Statua* s = _statuam_parare(c, I, Z_UNUM);
           StatuaOculus  a = _oculus(0.0f, 0.0f, 5.0f, 0.0f, 0.0f);
           StatuaOculus  b = _oculus(0.0f, 0.0f, 0.0f, 40.0f, 0.0f);
    StatuaScaenaPictura  p;
    StatuaScaenaPictura  q;
         memoriae_index  medium = (XXXII * LXIV + XXXII) * IV;

    CREDO_NECESSE (statua_finire(s, c->piscina));
    b.locus        = _ex_oculo(&b, 0.0f, 0.0f, 5.0f);
    a.illuminatum  = VERUM;
    b.illuminatum  = VERUM;
    /* lux a fronte: claritas plena utrimque */
    a.lux  = stereometria_vector(0.0f, 0.0f, 2.0f);
    b.lux  = a.lux;
    p      = _oculo_pingere(c, &s, NIHIL, I, &a, LXIV, LXIV);
    q      = _oculo_pingere(c, &s, NIHIL, I, &b, LXIV, LXIV);
    CREDO_AEQUALIS_I32 (p.rgba[medium], 255);
    CREDO_AEQUALIS_I32 (q.rgba[medium], 255);
    /* lux a latere: fundus solus (0.35 * 255 = 89.25) */
    a.lux  = stereometria_vector(1.0f, 0.0f, 0.0f);
    b.lux  = a.lux;
    p      = _oculo_pingere(c, &s, NIHIL, I, &a, LXIV, LXIV);
    q      = _oculo_pingere(c, &s, NIHIL, I, &b, LXIV, LXIV);
    CREDO_AEQUALIS_I32 (p.rgba[medium], 89);
    CREDO_AEQUALIS_I32 (q.rgba[medium], 89);
    /* visui affixa: oculo verso claritas alia */
    a.lux  = stereometria_vector(0.0f, 0.0f, 0.0f);
    b.lux  = a.lux;
    p      = _oculo_pingere(c, &s, NIHIL, I, &a, LXIV, LXIV);
    q      = _oculo_pingere(c, &s, NIHIL, I, &b, LXIV, LXIV);
    CREDO_VERUM (q.tectum[medium / IV] == I);
    CREDO_VERUM (p.rgba[medium] != q.rgba[medium]);
    /* non illuminatum: color ut pictus */
    a.illuminatum  = FALSUM;
    p              = _oculo_pingere(c, &s, NIHIL, I, &a, LXIV, LXIV);
    CREDO_AEQUALIS_I32 (p.rgba[medium], 255);
}

interior vacuum
_sectio_oculus_vacua (
    CredoContextus* c)
{
                 Statua* s = _statuam_parare(c, I, Z_UNUM);
           StatuaLocata  l;
           StatuaOculus  o = _oculus(0.0f, 0.0f, 5.0f, 0.0f, 0.0f);
           StatuaOculus  malus;
    StatuaScaenaPictura  p;
     StereometriaMatrix  m[II];
                    f32  nullum = 0.0f;

    CREDO_NECESSE (statua_finire(s, c->piscina));
    statua_positura(s, -I, 0.0f, m);
    l.statua    = s;
    l.matrices  = m;
    l.sphaerae  = NIHIL;
    l.locatio   = stereometria_identitas();
    CREDO_FALSUM (statua_scaenam_pingere_oculo(&l, I, NIHIL, VIII, VIII,
        &p, c->piscina));
    CREDO_FALSUM (statua_scaenam_pingere_oculo(&l, I, &o, VIII, VIII,
        NIHIL, c->piscina));
    CREDO_FALSUM (statua_scaenam_pingere_oculo(&l, I, &o, VIII, VIII,
        &p, NIHIL));
    CREDO_FALSUM (statua_scaenam_pingere_oculo(NIHIL, I, &o, VIII, VIII,
        &p, c->piscina));
    malus        = o;
    malus.prope  = 0.0f;
    CREDO_FALSUM (statua_scaenam_pingere_oculo(&l, I, &malus, VIII,
        VIII, &p, c->piscina));
    malus         = o;
    malus.campus  = 0.5f;
    CREDO_FALSUM (statua_scaenam_pingere_oculo(&l, I, &malus, VIII,
        VIII, &p, c->piscina));
    malus.campus  = 171.0f;
    CREDO_FALSUM (statua_scaenam_pingere_oculo(&l, I, &malus, VIII,
        VIII, &p, c->piscina));
    malus          = o;
    malus.locus.x  = nullum / nullum;
    CREDO_FALSUM (statua_scaenam_pingere_oculo(&l, I, &malus, VIII,
        VIII, &p, c->piscina));
    malus        = o;
    malus.gyrus  = 1.0f / nullum;
    CREDO_FALSUM (statua_scaenam_pingere_oculo(&l, I, &malus, VIII,
        VIII, &p, c->piscina));
    l.matrices = NIHIL;
    CREDO_FALSUM (statua_scaenam_pingere_oculo(&l, I, &o, VIII, VIII,
        &p, c->piscina));
    l.matrices = m;
    l.sphaerae = NIHIL;
    /* pictura vacua; scaena vacua alba */
    CREDO_VERUM (statua_scaenam_pingere_oculo(&l, I, &o, ZEPHYRUM,
        VIII, &p, c->piscina));
    CREDO_VERUM (p.rgba == NIHIL);
    CREDO_VERUM (statua_scaenam_pingere_oculo(NIHIL, ZEPHYRUM, &o, VIII,
        VIII, &p, c->piscina));
    CREDO_AEQUALIS_I32 (p.rgba[ZEPHYRUM], 255);
    CREDO_AEQUALIS_I32 (p.tectum[XXXVI], ZEPHYRUM);
}

/* axis visus et lux mundi */
interior vacuum
_sectio_oculus_axis (
    CredoContextus* c)
{
    hic_manens constans f32 ANGULI[IV][II] = {
        { 0.0f, 0.0f }, { 40.0f, 25.0f }, { -130.0f, -60.0f },
        { 200.0f, 80.0f }
    };
                 Statua* s = _statuam_parare(c, I, Z_UNUM);
           StatuaOculus  o;
     StereometriaVector  axis;
     StereometriaMatrix  locatio;
    StatuaScaenaPictura  p;
    StatuaScaenaPictura  q;
    StatuaScaenaPictura  r;
                    f32  x = 0.0f;
                    f32  y = 0.0f;
                    f32  d = 0.0f;
                    i32  k;
                    i32  differentia;
                    i32  maxima_q = ZEPHYRUM;
                    i32  maxima_r = ZEPHYRUM;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        o     = _oculus(3.0f, 2.0f, 7.0f, ANGULI[k][ZEPHYRUM],
            ANGULI[k][I]);
        axis  = statua_oculi_axis(o.gyrus, o.inclinatio);
        CREDO_F32_PROXIMUS (stereometria_longitudo(axis), 1.0f,
            0.0001f);
        CREDO_VERUM (statua_oculus_proicere(&o, LXIV, LXIV,
            stereometria_addere(o.locus, stereometria_scalare(axis,
                4.0f)), &x, &y, &d));
        CREDO_F32_PROXIMUS (x, 32.0f, 0.001f);
        CREDO_F32_PROXIMUS (y, 32.0f, 0.001f);
        CREDO_F32_PROXIMUS (d, 4.0f, 0.001f);
    }
    /* gyrus 0: ad -z; gyrus XC: ad +x; inclinatio XXX: deorsum */
    axis = statua_oculi_axis(0.0f, 0.0f);
    CREDO_F32_PROXIMUS (axis.z, -1.0f, 0.0001f);
    axis = statua_oculi_axis(90.0f, 0.0f);
    CREDO_F32_PROXIMUS (axis.x, 1.0f, 0.0001f);
    axis = statua_oculi_axis(0.0f, 30.0f);
    CREDO_F32_PROXIMUS (axis.y, -0.5f, 0.0001f);
    /* lux mundi visus (XLV, XXXV) oculo eodem data: ut lux visui
     * affixa (octetus unus rotundatione differre potest); lux visus
     * alterius: aliter */
    s->materiae[ZEPHYRUM].bilateralis = VERUM;
    CREDO_NECESSE (statua_finire(s, c->piscina));
    o              = _oculus(3.0f, 2.0f, 7.0f, 45.0f, 35.0f);
    o.illuminatum  = VERUM;
    locatio        = stereometria_multiplicare(
        stereometria_translatio(stereometria_addere(o.locus,
            stereometria_scalare(statua_oculi_axis(45.0f, 35.0f),
                4.0f))),
        stereometria_rotatio_y(0.5f));
    p      = _oculo_pingere(c, &s, &locatio, I, &o, LXIV, LXIV);
    o.lux  = statua_lux_mundi(45.0f, 35.0f);
    q      = _oculo_pingere(c, &s, &locatio, I, &o, LXIV, LXIV);
    o.lux  = statua_lux_mundi(0.0f, 0.0f);
    r      = _oculo_pingere(c, &s, &locatio, I, &o, LXIV, LXIV);
    CREDO_VERUM (p.tectum[XXXII * LXIV + XXXII]);
    per (k = ZEPHYRUM; k < LXIV * LXIV * IV; k++)
    {
        differentia = (i32)(p.rgba[k] > q.rgba[k]
            ? p.rgba[k] - q.rgba[k] : q.rgba[k] - p.rgba[k]);
        si (differentia > maxima_q)
        {
            maxima_q = differentia;
        }
        differentia = (i32)(p.rgba[k] > r.rgba[k]
            ? p.rgba[k] - r.rgba[k] : r.rgba[k] - p.rgba[k]);
        si (differentia > maxima_r)
        {
            maxima_r = differentia;
        }
    }
    CREDO_MINOR_AUT_AEQUALIS_I32 (maxima_q, I);
    CREDO_MAIOR_I32 (maxima_r, V);
}

/* sphaerae partium, et partes extra visum praeteritae: pictura eadem
 * manet */
interior vacuum
_sectio_oculus_sphaerae (
    CredoContextus* c)
{
    hic_manens constans f32  Z_DUO[II] = { 0.0f, -3.0f };
    hic_manens constans f32  Z_LONGE[II] = { 0.0f, -50.0f };
                     Statua* s = _statuam_parare(c, II, Z_DUO);
                     Statua* unum = _statuam_parare(c, I, Z_UNUM);
                     Statua* bina = _statuam_parare(c, II, Z_LONGE);
                     Statua* novem[IX];
              StatuaSphaera* sphaerae;
         StereometriaMatrix  locationes[IX];
         StereometriaMatrix  locatio;
               StatuaOculus  o;
        StatuaScaenaPictura  p;
        StatuaScaenaPictura  q;
                        f32  angulus;
                        i32  extra;
                        i32  praeteritae  = ZEPHYRUM;
                        i32  pictae       = ZEPHYRUM;
                        i32  k;

    CREDO_NECESSE (statua_finire(s, c->piscina));
    unum->materiae[ZEPHYRUM].bilateralis = VERUM;
    CREDO_NECESSE (statua_finire(unum, c->piscina));
    CREDO_VERUM (statua_sphaerae_partium(NIHIL, c->piscina) == NIHIL);
    CREDO_VERUM (statua_sphaerae_partium(s, NIHIL) == NIHIL);
    sphaerae = statua_sphaerae_partium(s, c->piscina);
    CREDO_NECESSE (sphaerae != NIHIL);
    CREDO_F32_PROXIMUS (sphaerae[ZEPHYRUM].z, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (sphaerae[ZEPHYRUM].radius, 1.41421f, 0.0001f);
    CREDO_F32_PROXIMUS (sphaerae[I].x, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (sphaerae[I].y, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (sphaerae[I].z, -3.0f, 0.0001f);
    CREDO_F32_PROXIMUS (sphaerae[I].radius, 1.41421f, 0.0001f);

    /* oculus in origine ad -z, campus XC, pictura quadrata: latus
     * dextrum x = -z. Quadratum ad z = -X: sphaera (radius 1.416)
     * latus tangit cum (x - X) / sqrt(2) = 1.416, id est x = 12.002 */
    o = _oculus(0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    locatio = stereometria_translatio(stereometria_vector(0.0f, 0.0f,
        -10.0f));
    p = _oculo_pingere_modo(c, &unum, &locatio, I, &o, LXIV, LXIV,
        VERUM);
    CREDO_AEQUALIS_I32 (p.partes_pictae, I);
    CREDO_AEQUALIS_I32 (p.partes_praeteritae, ZEPHYRUM);
    CREDO_VERUM (_tecta_in(&p, ZEPHYRUM, ZEPHYRUM, LXIV, LXIV, &extra)
        > ZEPHYRUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        /* dextrum, sinistrum, summum, imum: ultra latus praeterita,
         * citra tractata */
        f32 signum = (k % II) ? -1.0f : 1.0f;

        locatio = stereometria_translatio(k < II
            ? stereometria_vector(signum * 12.1f, 0.0f, -10.0f)
            : stereometria_vector(0.0f, signum * 12.1f, -10.0f));
        p = _oculo_pingere_modo(c, &unum, &locatio, I, &o, LXIV, LXIV,
            VERUM);
        CREDO_AEQUALIS_I32 (p.partes_praeteritae, I);
        CREDO_AEQUALIS_I32 (p.partes_pictae, ZEPHYRUM);
        locatio = stereometria_translatio(k < II
            ? stereometria_vector(signum * 11.9f, 0.0f, -10.0f)
            : stereometria_vector(0.0f, signum * 11.9f, -10.0f));
        p = _oculo_pingere_modo(c, &unum, &locatio, I, &o, LXIV, LXIV,
            VERUM);
        CREDO_AEQUALIS_I32 (p.partes_praeteritae, ZEPHYRUM);
        CREDO_AEQUALIS_I32 (p.partes_pictae, I);
    }
    /* post oculum: sphaera tota citra planum propinquum (0.1)
     * praeterita; quae id attingit tractata */
    locatio = stereometria_translatio(stereometria_vector(0.0f, 0.0f,
        1.5f));
    p = _oculo_pingere_modo(c, &unum, &locatio, I, &o, LXIV, LXIV,
        VERUM);
    CREDO_AEQUALIS_I32 (p.partes_praeteritae, I);
    locatio = stereometria_translatio(stereometria_vector(0.0f, 0.0f,
        1.2f));
    p = _oculo_pingere_modo(c, &unum, &locatio, I, &o, LXIV, LXIV,
        VERUM);
    CREDO_AEQUALIS_I32 (p.partes_praeteritae, ZEPHYRUM);
    /* sine sphaeris nihil praeteritur */
    p = _oculo_pingere(c, &unum, &locatio, I, &o, LXIV, LXIV);
    CREDO_AEQUALIS_I32 (p.partes_praeteritae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (p.partes_pictae, I);

    /* scala aequalis IV: quadratum in plano y z, centrum post oculum
     * (z = III), margo ad z = -I ante oculum pertinet. Sphaera sine
     * scala (radius 1.4) praeteriretur */
    o = _oculus(0.3f, 0.0f, 0.0f, 0.0f, 0.0f);
    locatio = stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(0.0f, 0.0f, 3.0f)),
        stereometria_multiplicare(
            stereometria_rotatio_y(STEREOMETRIA_PI * 0.5f),
            _scala(stereometria_vector(4.0f, 4.0f,
                4.0f))));
    p = _oculo_pingere(c, &unum, &locatio, I, &o, LXIV, LXIV);
    q = _oculo_pingere_modo(c, &unum, &locatio, I, &o, LXIV, LXIV,
        VERUM);
    CREDO_VERUM (_tecta_in(&p, ZEPHYRUM, ZEPHYRUM, LXIV, LXIV, &extra)
        > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (q.partes_pictae, I);
    CREDO_VERUM (_picturae_eaedem(&p, &q));
    /* axes non recti (scala IV secundum x post rotationem XLV):
     * rhombus cuius apex 5.66 a centro abest; centrum V post oculum,
     * apex ante. Axis longissimus solus (2.9 * 1.4 = 4.1) eum
     * praeteriret */
    locatio = stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(0.0f, 0.0f, 5.0f)),
        stereometria_multiplicare(
            stereometria_rotatio_y(STEREOMETRIA_PI * 0.5f),
            stereometria_multiplicare(
                _scala(stereometria_vector(4.0f, 1.0f,
                    1.0f)),
                _rotatio_z(STEREOMETRIA_PI * 0.25f))));
    p = _oculo_pingere(c, &unum, &locatio, I, &o, LXIV, LXIV);
    q = _oculo_pingere_modo(c, &unum, &locatio, I, &o, LXIV, LXIV,
        VERUM);
    CREDO_VERUM (_tecta_in(&p, ZEPHYRUM, ZEPHYRUM, LXIV, LXIV, &extra)
        > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (q.partes_pictae, I);
    CREDO_VERUM (_picturae_eaedem(&p, &q));

    /* retia duo: pars altera (z = -L) sphaeram SUAM habet, non
     * primam retis sui. Oculus ad z = -XX: pars prima post eum */
    bina->nodorum = II;
    bina->nodi = (StatuaNodus*)_locus(c, II * magnitudo(StatuaNodus));
    bina->retium = II;
    bina->retia = (StatuaRete*)_locus(c, II * magnitudo(StatuaRete));
    per (k = ZEPHYRUM; k < II; k++)
    {
        bina->nodi[k].parens   = -I;
        bina->nodi[k].rete     = (s32)k;
        bina->nodi[k].rotatio  = stereometria_quaternio_identitas();
        bina->nodi[k].scala       = stereometria_vector(1.0f, 1.0f,
            1.0f);
        bina->retia[k].pars_prima  = k;
        bina->retia[k].partium     = I;
    }
    CREDO_NECESSE (statua_finire(bina, c->piscina));
    o = _oculus(0.0f, 0.0f, -20.0f, 0.0f, 0.0f);
    p = _oculo_pingere(c, &bina, NIHIL, I, &o, LXIV, LXIV);
    q = _oculo_pingere_modo(c, &bina, NIHIL, I, &o, LXIV, LXIV, VERUM);
    CREDO_VERUM (_tecta_in(&q, ZEPHYRUM, ZEPHYRUM, LXIV, LXIV, &extra)
        > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (q.partes_pictae, I);
    CREDO_AEQUALIS_I32 (q.partes_praeteritae, I);
    CREDO_VERUM (_picturae_eaedem(&p, &q));

    /* novem quadrata in craticula, oculus circum: cum sphaeris et
     * sine eis pictura eadem; numeri conveniunt */
    per (k = ZEPHYRUM; k < IX; k++)
    {
        novem[k]       = unum;
        locationes[k]  = stereometria_multiplicare(
            stereometria_translatio(stereometria_vector(
                (f32)(k % III) * 4.0f - 4.0f, (f32)(k % II),
                (f32)(k / III) * 4.0f - 4.0f)),
            stereometria_rotatio_y((f32)k * 0.7f));
    }
    per (k = ZEPHYRUM; k < XXIV; k++)
    {
        angulus = (f32)k * STEREOMETRIA_PI / 12.0f;
        o = _oculus(7.0f * (f32)cos((f64)angulus), 1.0f + (f32)(k % IV),
            7.0f * (f32)sin((f64)angulus), (f32)k * 47.0f + 17.0f,
            (f32)(k % V) * 10.0f - 10.0f);
        o.campus = 60.0f;
        p = _oculo_pingere(c, novem, locationes, IX, &o, XLVIII,
            XXXII);
        q = _oculo_pingere_modo(c, novem, locationes, IX, &o, XLVIII,
            XXXII, VERUM);
        CREDO_VERUM (_picturae_eaedem(&p, &q));
        CREDO_AEQUALIS_I32 (p.partes_pictae, IX);
        CREDO_AEQUALIS_I32 (q.partes_pictae + q.partes_praeteritae,
            IX);
        praeteritae  += q.partes_praeteritae;
        pictae       += q.partes_pictae;
    }
    CREDO_MAIOR_I32 (praeteritae, L);
    CREDO_MAIOR_I32 (pictae, XX);
}

/* tria quae pictor externus (machina graphica) ab oculo petit */
interior vacuum
_sectio_oculus_extra (
    CredoContextus* c)
{
          StatuaOculus o = _oculus(3.0f, 2.0f, 7.0f, 40.0f, 25.0f);
    StereometriaMatrix m;
    StereometriaVector v;
    StereometriaVector axis;
         StatuaSphaera sphaera;

    (vacuum)c;
    CREDO_GRADUS ("matrix: punctum ante oculum in axe -z spatii oculi");
    axis  = statua_oculi_axis(o.gyrus, o.inclinatio);
    m     = statua_oculi_matrix(&o);
    v     = stereometria_punctum_transformare(m,
        stereometria_addere(o.locus, stereometria_scalare(axis, 5.0f)),
        NIHIL);
    CREDO_F32_PROXIMUS (v.x, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (v.y, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (v.z, -5.0f, 0.0001f);
    v = stereometria_punctum_transformare(statua_oculi_matrix(NIHIL),
        stereometria_vector(1.0f, 2.0f, 3.0f), NIHIL);
    CREDO_F32_PROXIMUS (v.y, 2.0f, 0.0001f);

    CREDO_GRADUS ("lux: nulla = visui affixa; mundi = in oculum versa");
    o.lux  = stereometria_vector(0.0f, 0.0f, 0.0f);
    v      = statua_oculi_lux(&o);
    CREDO_F32_PROXIMUS (stereometria_longitudo(v), 1.0f, 0.0001f);
    CREDO_VERUM (v.x < 0.0f && v.y > 0.0f && v.z > 0.0f);
    axis   = v;
    o.lux  = statua_lux_mundi(o.gyrus, o.inclinatio);
    v      = statua_oculi_lux(&o);
    CREDO_F32_PROXIMUS (v.x, axis.x, 0.0001f);
    CREDO_F32_PROXIMUS (v.y, axis.y, 0.0001f);
    CREDO_F32_PROXIMUS (v.z, axis.z, 0.0001f);
    /* lux mundi recta sursum, oculus XC deorsum spectans: lux in
     * oculum venit (+z spatii oculi) */
    o      = _oculus(0.0f, 0.0f, 0.0f, 0.0f, 90.0f);
    o.lux  = stereometria_vector(0.0f, 3.0f, 0.0f);
    v      = statua_oculi_lux(&o);
    CREDO_F32_PROXIMUS (v.z, 1.0f, 0.0001f);

    CREDO_GRADUS ("sphaera: ante oculum intra, alibi extra");
    o               = _oculus(0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    m               = statua_oculi_matrix(&o);
    sphaera.x       = 0.0f;
    sphaera.y       = 0.0f;
    sphaera.z       = -10.0f;
    sphaera.radius  = 1.0f;
    CREDO_FALSUM (statua_sphaera_extra_visum(&o, C, C, m, &sphaera));
    sphaera.z = 10.0f;      /* post oculum */
    CREDO_VERUM (statua_sphaera_extra_visum(&o, C, C, m, &sphaera));
    sphaera.z = -10.0f;
    sphaera.x = 40.0f;      /* longe dextrorsum */
    CREDO_VERUM (statua_sphaera_extra_visum(&o, C, C, m, &sphaera));
    sphaera.x = -40.0f;
    CREDO_VERUM (statua_sphaera_extra_visum(&o, C, C, m, &sphaera));
    sphaera.x = 0.0f;
    sphaera.y = 40.0f;
    CREDO_VERUM (statua_sphaera_extra_visum(&o, C, C, m, &sphaera));
    /* centrum extra, sed radius visum attingit: non praeteritur */
    sphaera.y       = 0.0f;
    sphaera.x       = 40.0f;
    sphaera.radius  = 38.0f;
    CREDO_FALSUM (statua_sphaera_extra_visum(&o, C, C, m, &sphaera));
    /* matrix sphaeram ante oculum fert */
    sphaera.radius  = 1.0f;
    CREDO_FALSUM (statua_sphaera_extra_visum(&o, C, C,
        stereometria_translatio(stereometria_vector(-40.0f, 0.0f,
            0.0f)), &sphaera));
    /* pictura lata: latus dextrum latius patet */
    sphaera.x = 12.0f;
    CREDO_VERUM (statua_sphaera_extra_visum(&o, C, C, m, &sphaera));
    CREDO_FALSUM (statua_sphaera_extra_visum(&o, CCC, C, m, &sphaera));
    CREDO_FALSUM (statua_sphaera_extra_visum(NIHIL, C, C, m,
        &sphaera));
    CREDO_FALSUM (statua_sphaera_extra_visum(&o, ZEPHYRUM, C, m,
        &sphaera));

    CREDO_GRADUS ("amplificatio: axes obliqui non minuuntur");
    m = stereometria_identitas();
    CREDO_VERUM (statua_amplificatio(m) >= 1.0f);
    CREDO_F32_PROXIMUS (statua_amplificatio(m), 1.0f, 0.002f);
    m.e[IV] = 1.0f;         /* (1,1,0) in (2,1,0): vis vera 1.618 */
    CREDO_VERUM (statua_amplificatio(m) >= 1.618f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "quadratum", _sectio_quadratum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "profunditas", _sectio_profunditas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tergum", _sectio_tergum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "textura", _sectio_textura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "excisio", _sectio_excisae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lux", _sectio_lux, NIHIL, NIHIL, NIHIL, NIHIL },
    { "margo", _sectio_margo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "prope", _sectio_prope, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vacua", _sectio_vacua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "determinatum", _sectio_determinatum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "fixa", _sectio_fixa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scaena_proicere", _sectio_scaena_proicere, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "scaena_lapsus", _sectio_scaena_lapsus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "scaena_tectum", _sectio_scaena_tectum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "scaena_locatio", _sectio_scaena_locatio, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "scaena_tergum", _sectio_scaena_tergum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "scaena_vacua", _sectio_scaena_vacua, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "scaena_fixa", _sectio_scaena_fixa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oculus_quadratum", _sectio_oculus_quadratum, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "oculus_directio", _sectio_oculus_directio, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "oculus_tectum", _sectio_oculus_tectum, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "oculus_prope", _sectio_oculus_prope, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "oculus_lux", _sectio_oculus_lux, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oculus_vacua", _sectio_oculus_vacua, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "oculus_axis", _sectio_oculus_axis, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "oculus_sphaerae", _sectio_oculus_sphaerae, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "oculus_extra", _sectio_oculus_extra, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua_pictura", SECTIONES);
}
