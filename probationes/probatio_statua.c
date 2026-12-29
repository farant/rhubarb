/* probatio_statua.c - statua et positura (statua.h)
 *
 * Statua manu facta: nodus parens (radix) et liber ad (0,1,0), cyclus
 * unus secundae unius in parente. quies: sine cyclo. linearis: claves
 * miscentur. gradatim: clavis prior tenetur. involutio: tempus per
 * durationem redit (negativum quoque), duratio 0 = clavis prima.
 * rotatio: slerp. sine canali: nodus quietem tenet. finire: ordo
 * parentes ante liberos; circulus, parens et indices extra fines,
 * claves decrescentes recusantur. sphaera: quietem tegit, non cyclos.
 * mixta: positurae duae per articulum miscentur (locus, rotatio per
 * sphaeram, scala); pondus 0 et I posituras simplices ipsas dant.
 * multae: claves multae et nodi plures quam turma una.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "stereometria.h"
#include "statua.h"
#include "credo.h"
#include <string.h>

#define EPSILON 0.0001f

#define CREDO_VECTOR(v, ex, ey, ez) \
    fac { \
        CREDO_F32_PROXIMUS ((v).x, (ex), EPSILON); \
        CREDO_F32_PROXIMUS ((v).y, (ey), EPSILON); \
        CREDO_F32_PROXIMUS ((v).z, (ez), EPSILON); \
    } dum (FALSUM)

interior vacuum*
_locus (
    CredoContextus* c,
    memoriae_index  mensura)
{
    vacuum* p = piscina_allocare(c->piscina, mensura);

    memset(p, ZEPHYRUM, mensura);
    redde p;
}

/* nodus 0 parens (radix), nodus 1 liber ad (0,1,0); sine retibus */
interior Statua*
_statuam_parare (
    CredoContextus* c)
{
    Statua* s = (Statua*)_locus(c, magnitudo(Statua));

    s->nodorum = II;
    s->nodi = (StatuaNodus*)_locus(c, II * magnitudo(StatuaNodus));
    s->nodi[ZEPHYRUM].parens = -I;
    s->nodi[ZEPHYRUM].rete = -I;
    s->nodi[ZEPHYRUM].translatio  = stereometria_vector(0.0f, 0.0f,
        0.0f);
    s->nodi[ZEPHYRUM].rotatio     = stereometria_quaternio_identitas();
    s->nodi[ZEPHYRUM].scala       = stereometria_vector(1.0f, 1.0f,
        1.0f);
    s->nodi[I]             = s->nodi[ZEPHYRUM];
    s->nodi[I].parens      = ZEPHYRUM;
    s->nodi[I].translatio  = stereometria_vector(0.0f, 1.0f, 0.0f);
    redde s;
}

/* cyclus unus cum canali uno in nodo dato */
interior StatuaCanalis*
_cyclum_addere (
      CredoContextus* c,
              Statua* s,
                 s32  nodus,
    StatuaProprietas  proprietas,
                 i32  clavium,
        constans f32* tempora,
        constans f32* valores)
{
    StatuaCanalis* k;
              i32  latus = proprietas == STATUA_ROTATIO ? IV : III;

    s->cyclorum  = I;
    s->cycli     = (StatuaCyclus*)_locus(c, magnitudo(StatuaCyclus));
    k            = (StatuaCanalis*)_locus(c, magnitudo(StatuaCanalis));
    s->cycli[ZEPHYRUM].titulus   = chorda_ex_literis("motus",
        c->piscina);
    s->cycli[ZEPHYRUM].duratio = tempora[clavium - I];
    s->cycli[ZEPHYRUM].canales = k;
    s->cycli[ZEPHYRUM].canalium = I;
    k->nodus = nodus;
    k->proprietas = proprietas;
    k->clavium = clavium;
    k->tempora = (f32*)_locus(c, clavium * magnitudo(f32));
    k->valores = (f32*)_locus(c, clavium * latus * magnitudo(f32));
    memcpy(k->tempora, tempora, clavium * magnitudo(f32));
    memcpy(k->valores, valores, clavium * latus * magnitudo(f32));
    redde k;
}

/* origo nodi in spatio statuae */
interior StereometriaVector
_origo (
    constans StereometriaMatrix* m,
                            i32  nodus)
{
    redde stereometria_punctum_transformare(m[nodus],
        stereometria_vector(0.0f, 0.0f, 0.0f), NIHIL);
}

hic_manens constans f32 TEMPORA_DUO[II]   = { 0.0f, 1.0f };
hic_manens constans f32 MOTUS_DUO[VI]     = {
    0.0f, 0.0f, 0.0f, 2.0f, 0.0f, 0.0f
};
hic_manens constans f32 TEMPORA_TRIA[III] = { 0.0f, 0.5f, 1.0f };
hic_manens constans f32 MOTUS_TRES[IX]    = {
    0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 2.0f, 0.0f, 0.0f
};

interior vacuum
_sectio_quies (
    CredoContextus* c)
{
                Statua* s = _statuam_parare(c);
    StereometriaMatrix  m[II];

    _cyclum_addere(c, s, ZEPHYRUM, STATUA_TRANSLATIO, II, TEMPORA_DUO,
        MOTUS_DUO);
    CREDO_NECESSE (statua_finire(s, c->piscina));
    statua_positura(s, -I, 0.5f, m);
    CREDO_VECTOR (_origo(m, ZEPHYRUM), 0.0f, 0.0f, 0.0f);
    CREDO_VECTOR (_origo(m, I), 0.0f, 1.0f, 0.0f);
    /* cyclus extra fines = quies */
    statua_positura(s, VII, 0.5f, m);
    CREDO_VECTOR (_origo(m, I), 0.0f, 1.0f, 0.0f);
}

interior vacuum
_sectio_linearis (
    CredoContextus* c)
{
                Statua* s = _statuam_parare(c);
    StereometriaMatrix  m[II];

    _cyclum_addere(c, s, ZEPHYRUM, STATUA_TRANSLATIO, II, TEMPORA_DUO,
        MOTUS_DUO);
    CREDO_NECESSE (statua_finire(s, c->piscina));
    statua_positura(s, ZEPHYRUM, 0.5f, m);
    CREDO_VECTOR (_origo(m, ZEPHYRUM), 1.0f, 0.0f, 0.0f);
    CREDO_VECTOR (_origo(m, I), 1.0f, 1.0f, 0.0f);
    statua_positura(s, ZEPHYRUM, 0.25f, m);
    CREDO_VECTOR (_origo(m, I), 0.5f, 1.0f, 0.0f);
    statua_positura(s, ZEPHYRUM, 0.0f, m);
    CREDO_VECTOR (_origo(m, I), 0.0f, 1.0f, 0.0f);
}

interior vacuum
_sectio_gradatim (
    CredoContextus* c)
{
                Statua* s = _statuam_parare(c);
    StereometriaMatrix  m[II];
         StatuaCanalis* k;

    k = _cyclum_addere(c, s, ZEPHYRUM, STATUA_TRANSLATIO, III,
        TEMPORA_TRIA, MOTUS_TRES);
    k->gradatim = VERUM;
    CREDO_NECESSE (statua_finire(s, c->piscina));
    statua_positura(s, ZEPHYRUM, 0.25f, m);
    CREDO_VECTOR (_origo(m, I), 0.0f, 1.0f, 0.0f);
    statua_positura(s, ZEPHYRUM, 0.49f, m);
    CREDO_VECTOR (_origo(m, I), 0.0f, 1.0f, 0.0f);
    statua_positura(s, ZEPHYRUM, 0.5f, m);
    CREDO_VECTOR (_origo(m, I), 1.0f, 1.0f, 0.0f);
    statua_positura(s, ZEPHYRUM, 0.75f, m);
    CREDO_VECTOR (_origo(m, I), 1.0f, 1.0f, 0.0f);
    /* idem linearis medium inter claves dat */
    k->gradatim = FALSUM;
    statua_positura(s, ZEPHYRUM, 0.75f, m);
    CREDO_VECTOR (_origo(m, I), 1.5f, 1.0f, 0.0f);
}

interior vacuum
_sectio_involutio (
    CredoContextus* c)
{
                Statua* s = _statuam_parare(c);
    StereometriaMatrix  m[II];

    _cyclum_addere(c, s, ZEPHYRUM, STATUA_TRANSLATIO, II, TEMPORA_DUO,
        MOTUS_DUO);
    CREDO_NECESSE (statua_finire(s, c->piscina));
    statua_positura(s, ZEPHYRUM, 1.25f, m);
    CREDO_VECTOR (_origo(m, I), 0.5f, 1.0f, 0.0f);
    statua_positura(s, ZEPHYRUM, 7.25f, m);
    CREDO_VECTOR (_origo(m, I), 0.5f, 1.0f, 0.0f);
    statua_positura(s, ZEPHYRUM, -0.25f, m);
    CREDO_VECTOR (_origo(m, I), 1.5f, 1.0f, 0.0f);
    /* tempus = duratio ad initium redit (cyclus) */
    statua_positura(s, ZEPHYRUM, 1.0f, m);
    CREDO_VECTOR (_origo(m, I), 0.0f, 1.0f, 0.0f);
    /* duratio 0: clavis prima, tempore quovis */
    s->cycli[ZEPHYRUM].duratio = 0.0f;
    statua_positura(s, ZEPHYRUM, 3.7f, m);
    CREDO_VECTOR (_origo(m, I), 0.0f, 1.0f, 0.0f);
}

interior vacuum
_sectio_rotatio (
    CredoContextus* c)
{
                Statua* s = _statuam_parare(c);
    StereometriaMatrix  m[II];
    StereometriaVector  v;
                   f32  valores[VIII];

    /* identitas -> XC gradus circa y */
    memset(valores, ZEPHYRUM, magnitudo(valores));
    valores[III]  = 1.0f;
    valores[V]    = 0.70710678f;
    valores[VII]  = 0.70710678f;
    _cyclum_addere(c, s, ZEPHYRUM, STATUA_ROTATIO, II, TEMPORA_DUO,
        valores);
    CREDO_NECESSE (statua_finire(s, c->piscina));
    statua_positura(s, ZEPHYRUM, 0.5f, m);
    /* XLV gradus: axis x liberi ad (cos, 0, -sin) */
    v = stereometria_directionem_transformare(m[I],
        stereometria_vector(1.0f, 0.0f, 0.0f));
    CREDO_VECTOR (v, 0.70710678f, 0.0f, -0.70710678f);
    /* liber in axe rotationis sedet: origo manet */
    CREDO_VECTOR (_origo(m, I), 0.0f, 1.0f, 0.0f);
}

interior vacuum
_sectio_sine_canali (
    CredoContextus* c)
{
                Statua* s = _statuam_parare(c);
    StereometriaMatrix  m[II];
    StereometriaVector  v;

    /* canalis in LIBERO; parens quietem tenet */
    s->nodi[ZEPHYRUM].translatio = stereometria_vector(5.0f, 0.0f,
        0.0f);
    s->nodi[ZEPHYRUM].scala = stereometria_vector(2.0f, 2.0f, 2.0f);
    _cyclum_addere(c, s, I, STATUA_TRANSLATIO, II, TEMPORA_DUO,
        MOTUS_DUO);
    CREDO_NECESSE (statua_finire(s, c->piscina));
    statua_positura(s, ZEPHYRUM, 0.5f, m);
    CREDO_VECTOR (_origo(m, ZEPHYRUM), 5.0f, 0.0f, 0.0f);
    /* liber: translatio (1,0,0) canalis, scala parentis II */
    CREDO_VECTOR (_origo(m, I), 7.0f, 0.0f, 0.0f);
    /* scala et rotatio liberi (sine canali) quietem tenent */
    v = stereometria_directionem_transformare(m[I],
        stereometria_vector(0.0f, 1.0f, 0.0f));
    CREDO_VECTOR (v, 0.0f, 2.0f, 0.0f);
}

interior vacuum
_sectio_finire (
    CredoContextus* c)
{
                Statua* s;
    StereometriaMatrix  m[II];
         StatuaCanalis* k;

    /* liber ANTE parentem datus: ordo parentem primum ponit */
    s                         = _statuam_parare(c);
    s->nodi[ZEPHYRUM].parens  = I;
    s->nodi[ZEPHYRUM].translatio  = stereometria_vector(0.0f, 1.0f,
        0.0f);
    s->nodi[I].parens      = -I;
    s->nodi[I].translatio  = stereometria_vector(3.0f, 0.0f, 0.0f);
    CREDO_NECESSE (statua_finire(s, c->piscina));
    CREDO_AEQUALIS_I32 (s->ordo[ZEPHYRUM], I);
    CREDO_AEQUALIS_I32 (s->ordo[I], ZEPHYRUM);
    statua_positura(s, -I, 0.0f, m);
    CREDO_VECTOR (_origo(m, ZEPHYRUM), 3.0f, 1.0f, 0.0f);
    /* statua sine verticibus: sphaera nulla */
    CREDO_F32_PROXIMUS (s->radius, 0.0f, EPSILON);

    /* tabulae materiae (index PLUS I): intra texturas valent, extra
     * recusantur */
    {
        StatuaMateria materia;
                Imago imago;
                   i8 pixela[IV] = { 0, 0, 0, 0 };

        memset(&materia, ZEPHYRUM, magnitudo(materia));
        materia.textura           = -I;
        imago.latitudo            = I;
        imago.altitudo            = I;
        imago.pixela              = pixela;
        s                         = _statuam_parare(c);
        s->materiae               = &materia;
        s->materiarum             = I;
        s->texturae               = &imago;
        s->texturarum             = I;
        materia.tabula_normalium  = I;
        materia.tabula_physica    = I;
        CREDO_VERUM (statua_finire(s, c->piscina));
        materia.tabula_normalium  = II;
        CREDO_FALSUM (statua_finire(s, c->piscina));
        materia.tabula_normalium  = ZEPHYRUM;
        materia.tabula_physica    = II;
        CREDO_FALSUM (statua_finire(s, c->piscina));
        /* tegula materiae proiectae: non negativa */
        materia.tabula_physica  = I;
        materia.proiecta        = 2.0f;
        CREDO_VERUM (statua_finire(s, c->piscina));
        materia.proiecta          = -1.0f;
        CREDO_FALSUM (statua_finire(s, c->piscina));
        /* mixtio mensurarum: nulla aut maior uno */
        materia.proiecta  = 2.0f;
        materia.mixtio    = 4.0f;
        CREDO_VERUM (statua_finire(s, c->piscina));
        materia.mixtio = 0.5f;
        CREDO_FALSUM (statua_finire(s, c->piscina));
        materia.mixtio = -1.0f;
        CREDO_FALSUM (statua_finire(s, c->piscina));
        /* tempestas: 0 .. 1 */
        materia.mixtio     = 0.0f;
        materia.tempestas  = 0.5f;
        CREDO_VERUM (statua_finire(s, c->piscina));
        materia.tempestas = 1.5f;
        CREDO_FALSUM (statua_finire(s, c->piscina));
        materia.tempestas = -0.5f;
        CREDO_FALSUM (statua_finire(s, c->piscina));
    }

    /* circulus parentum */
    s                         = _statuam_parare(c);
    s->nodi[ZEPHYRUM].parens  = I;
    CREDO_FALSUM (statua_finire(s, c->piscina));
    /* nodus parens sui */
    s                  = _statuam_parare(c);
    s->nodi[I].parens  = I;
    CREDO_FALSUM (statua_finire(s, c->piscina));
    /* parens extra fines */
    s                  = _statuam_parare(c);
    s->nodi[I].parens  = II;
    CREDO_FALSUM (statua_finire(s, c->piscina));
    s                  = _statuam_parare(c);
    s->nodi[I].parens  = -II;
    CREDO_FALSUM (statua_finire(s, c->piscina));
    /* rete extra fines */
    s                = _statuam_parare(c);
    s->nodi[I].rete  = ZEPHYRUM;
    CREDO_FALSUM (statua_finire(s, c->piscina));
    /* canalis: nodus extra fines */
    s = _statuam_parare(c);
    k = _cyclum_addere(c, s, ZEPHYRUM, STATUA_TRANSLATIO, II,
        TEMPORA_DUO, MOTUS_DUO);
    k->nodus = II;
    CREDO_FALSUM (statua_finire(s, c->piscina));
    /* canalis sine clavibus */
    s = _statuam_parare(c);
    k = _cyclum_addere(c, s, ZEPHYRUM, STATUA_TRANSLATIO, II,
        TEMPORA_DUO, MOTUS_DUO);
    k->clavium = ZEPHYRUM;
    CREDO_FALSUM (statua_finire(s, c->piscina));
    /* claves decrescentes */
    s = _statuam_parare(c);
    k = _cyclum_addere(c, s, ZEPHYRUM, STATUA_TRANSLATIO, II,
        TEMPORA_DUO, MOTUS_DUO);
    k->tempora[ZEPHYRUM] = 2.0f;
    CREDO_FALSUM (statua_finire(s, c->piscina));
}

/* cubus lateris I circa originem: VIII vertices, XII trianguli */
hic_manens constans i32 CUBI_INDICES[XXXVI] = {
    0, 1, 2, 1, 3, 2, 4, 6, 5, 5, 6, 7, 0, 4, 1, 1, 4, 5,
    2, 3, 6, 3, 7, 6, 0, 2, 4, 2, 6, 4, 1, 5, 3, 3, 5, 7
};

interior vacuum
_cubum_addere (
    CredoContextus* c,
            Statua* s,
               s32  nodus)
{
    i32 v;

    s->verticum     = VIII;
    s->positiones   = (f32*)_locus(c, XXIV * magnitudo(f32));
    s->normales     = (f32*)_locus(c, XXIV * magnitudo(f32));
    s->coordinatae  = (f32*)_locus(c, XVI * magnitudo(f32));
    per (v = ZEPHYRUM; v < VIII; v++)
    {
        s->positiones[v * III]       = (v & I) ? 0.5f : -0.5f;
        s->positiones[v * III + I]   = (v & II) ? 0.5f : -0.5f;
        s->positiones[v * III + II]  = (v & IV) ? 0.5f : -0.5f;
        s->normales[v * III + I]     = 1.0f;
    }
    s->indicum = XXXVI;
    s->indices = (i32*)_locus(c, XXXVI * magnitudo(i32));
    memcpy(s->indices, CUBI_INDICES, XXXVI * magnitudo(i32));
    s->partium = I;
    s->partes = (StatuaPars*)_locus(c, magnitudo(StatuaPars));
    s->partes[ZEPHYRUM].indicum = XXXVI;
    s->partes[ZEPHYRUM].materia = -I;
    s->retium = I;
    s->retia = (StatuaRete*)_locus(c, magnitudo(StatuaRete));
    s->retia[ZEPHYRUM].partium = I;
    s->nodi[nodus].rete = ZEPHYRUM;
}

interior vacuum
_sectio_sphaera (
    CredoContextus* c)
{
                Statua* s = _statuam_parare(c);
    StereometriaMatrix  m[II];
    StereometriaVector  p;
                   i32  v;
                   f32  maxima = 0.0f;
                   f32  d;

    _cubum_addere(c, s, I);
    _cyclum_addere(c, s, ZEPHYRUM, STATUA_TRANSLATIO, II, TEMPORA_DUO,
        MOTUS_DUO);
    CREDO_NECESSE (statua_finire(s, c->piscina));
    /* sphaera QUIETIS: liber ad (0,1,0), cubus +-0.5 -> centrum
     * (0,1,0), radius sqrt(0.75). Cyclus (liber ad (2,1,0) it) eam
     * NON auget */
    CREDO_VECTOR (s->centrum, 0.0f, 1.0f, 0.0f);
    CREDO_F32_PROXIMUS (s->radius, 0.8660254f, 0.001f);
    statua_positura(s, -I, 0.0f, m);
    per (v = ZEPHYRUM; v < VIII; v++)
    {
        p = stereometria_punctum_transformare(m[I],
            stereometria_vector(s->positiones[v * III],
                s->positiones[v * III + I],
                s->positiones[v * III + II]), NIHIL);
        d = stereometria_longitudo(stereometria_subtrahere(p,
            s->centrum));
        si (d > maxima)
        {
            maxima = d;
        }
    }
    CREDO_VERUM (maxima <= s->radius + EPSILON);
    /* in cyclo cubus sphaeram relinquit */
    statua_positura(s, ZEPHYRUM, 0.9f, m);
    p = stereometria_punctum_transformare(m[I],
        stereometria_vector(0.0f, 0.0f, 0.0f), NIHIL);
    CREDO_VERUM (stereometria_longitudo(stereometria_subtrahere(p,
        s->centrum)) > s->radius);

    /* index verticis extra fines recusatur */
    s = _statuam_parare(c);
    _cubum_addere(c, s, I);
    s->indices[V] = VIII;
    CREDO_FALSUM (statua_finire(s, c->piscina));
    /* indicum non multiplum III */
    s = _statuam_parare(c);
    _cubum_addere(c, s, I);
    s->partes[ZEPHYRUM].indicum = XXXV;
    CREDO_FALSUM (statua_finire(s, c->piscina));
    /* pars ultra indices */
    s = _statuam_parare(c);
    _cubum_addere(c, s, I);
    s->partes[ZEPHYRUM].index_primus = III;
    CREDO_FALSUM (statua_finire(s, c->piscina));
    /* materia extra fines */
    s = _statuam_parare(c);
    _cubum_addere(c, s, I);
    s->partes[ZEPHYRUM].materia = ZEPHYRUM;
    CREDO_FALSUM (statua_finire(s, c->piscina));
    /* rete ultra partes */
    s = _statuam_parare(c);
    _cubum_addere(c, s, I);
    s->retia[ZEPHYRUM].partium = II;
    CREDO_FALSUM (statua_finire(s, c->piscina));
}

/* cyclum alterum post priores adiungere (canalis unus in nodo 0) */
interior vacuum
_cyclum_adiungere (
      CredoContextus* c,
              Statua* s,
    StatuaProprietas  proprietas,
                 i32  clavium,
        constans f32* tempora,
        constans f32* valores)
{
    StatuaCyclus* priores = s->cycli;
             i32  numerus = s->cyclorum;
    StatuaCyclus* omnes;

    _cyclum_addere(c, s, ZEPHYRUM, proprietas, clavium, tempora,
        valores);
    omnes = (StatuaCyclus*)_locus(c,
        (numerus + I) * magnitudo(StatuaCyclus));
    si (numerus > ZEPHYRUM)
    {
        memcpy(omnes, priores, numerus * magnitudo(StatuaCyclus));
    }
    omnes[numerus]  = s->cycli[ZEPHYRUM];
    s->cycli        = omnes;
    s->cyclorum     = numerus + I;
}

hic_manens constans f32 MOTUS_Z[VI]     = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 4.0f
};
/* XC gradus circa y, constans */
hic_manens constans f32 VERSIO_Y[VIII]  = {
    0.0f, 0.70710678f, 0.0f, 0.70710678f,
    0.0f, 0.70710678f, 0.0f, 0.70710678f
};
hic_manens constans f32 SCALA_TRIA[VI]  = {
    3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f
};

/* cycli: 0 motus x (0 -> 2), 1 motus z (0 -> 4), 2 versio XC circa
 * y, 3 scala III */
interior Statua*
_statuam_mixtam (
    CredoContextus* c)
{
    Statua* s = _statuam_parare(c);

    _cyclum_adiungere(c, s, STATUA_TRANSLATIO, II, TEMPORA_DUO,
        MOTUS_DUO);
    _cyclum_adiungere(c, s, STATUA_TRANSLATIO, II, TEMPORA_DUO,
        MOTUS_Z);
    _cyclum_adiungere(c, s, STATUA_ROTATIO, II, TEMPORA_DUO, VERSIO_Y);
    _cyclum_adiungere(c, s, STATUA_SCALA, II, TEMPORA_DUO, SCALA_TRIA);
    redde s;
}

interior vacuum
_sectio_mixta (
    CredoContextus* c)
{
                Statua* s = _statuam_mixtam(c);
    StereometriaMatrix  m[II];
    StereometriaMatrix  simplex[II];
    StereometriaVector  v;
         volatilis f32  nihilum = 0.0f;
                   f32  malum;

    CREDO_NECESSE (statua_finire(s, c->piscina));
    CREDO_AEQUALIS_S32 ((s32)s->cyclorum, IV);
    /* rotatio quietis liberi non normalis: mixtio eam normalem
     * redderet, positura simplex non - fines 0 et I nihil miscent */
    s->nodi[I].rotatio.y = 1.0f;
    /* pondus 0: positura prima ipsa, octetum pro octeto */
    statua_positura(s, ZEPHYRUM, 0.5f, simplex);
    memset(m, 0x55, magnitudo(m));
    statua_positura_mixta(s, ZEPHYRUM, 0.5f, II, 0.25f, 0.0f, m);
    CREDO_VERUM (memcmp(m, simplex, magnitudo(m)) == ZEPHYRUM);
    /* (0,1,0,1) ut est: axis x ad (-1,0,-2); normalis (0,0,-1) esset */
    v = stereometria_directionem_transformare(m[I],
        stereometria_vector(1.0f, 0.0f, 0.0f));
    CREDO_VECTOR (v, -1.0f, 0.0f, -2.0f);
    /* pondus I: altera ipsa */
    statua_positura(s, II, 0.25f, simplex);
    memset(m, 0x55, magnitudo(m));
    statua_positura_mixta(s, ZEPHYRUM, 0.5f, II, 0.25f, 1.0f, m);
    CREDO_VERUM (memcmp(m, simplex, magnitudo(m)) == ZEPHYRUM);
    /* extra fines cogitur; non numerus = 0 */
    statua_positura_mixta(s, ZEPHYRUM, 0.5f, II, 0.25f, 7.0f, m);
    CREDO_VERUM (memcmp(m, simplex, magnitudo(m)) == ZEPHYRUM);
    statua_positura(s, ZEPHYRUM, 0.5f, simplex);
    statua_positura_mixta(s, ZEPHYRUM, 0.5f, II, 0.25f, -3.0f, m);
    CREDO_VERUM (memcmp(m, simplex, magnitudo(m)) == ZEPHYRUM);
    malum = nihilum / nihilum;
    statua_positura_mixta(s, ZEPHYRUM, 0.5f, II, 0.25f, malum, m);
    CREDO_VERUM (memcmp(m, simplex, magnitudo(m)) == ZEPHYRUM);
    /* intra fines miscetur: rotatio liberi normalis fit */
    statua_positura_mixta(s, ZEPHYRUM, 0.5f, II, 0.25f, 0.5f, m);
    CREDO_VERUM (memcmp(m, simplex, magnitudo(m)) != ZEPHYRUM);
    s->nodi[I].rotatio.y = 0.0f;
    /* locus: (1,0,0) et (0,0,2) in medio; liber cum parente */
    statua_positura_mixta(s, ZEPHYRUM, 0.5f, I, 0.5f, 0.5f, m);
    CREDO_VECTOR (_origo(m, ZEPHYRUM), 0.5f, 0.0f, 1.0f);
    CREDO_VECTOR (_origo(m, I), 0.5f, 1.0f, 1.0f);
    statua_positura_mixta(s, ZEPHYRUM, 0.5f, I, 0.5f, 0.25f, m);
    CREDO_VECTOR (_origo(m, ZEPHYRUM), 0.75f, 0.0f, 0.5f);
    /* tempus utrumque per durationem suam involvitur */
    statua_positura_mixta(s, ZEPHYRUM, 1.5f, I, -0.5f, 0.5f, m);
    CREDO_VECTOR (_origo(m, ZEPHYRUM), 0.5f, 0.0f, 1.0f);
    /* cyclus -1 (aut extra fines) = quies */
    statua_positura_mixta(s, -I, 0.0f, ZEPHYRUM, 0.5f, 0.5f, m);
    CREDO_VECTOR (_origo(m, ZEPHYRUM), 0.5f, 0.0f, 0.0f);
    statua_positura_mixta(s, I, 0.5f, IX, 0.0f, 0.5f, m);
    CREDO_VECTOR (_origo(m, ZEPHYRUM), 0.0f, 0.0f, 1.0f);
    /* rotatio per sphaeram: tertia pars XC graduum = XXX */
    statua_positura_mixta(s, -I, 0.0f, II, 0.0f, 1.0f / 3.0f, m);
    v = stereometria_directionem_transformare(m[I],
        stereometria_vector(1.0f, 0.0f, 0.0f));
    CREDO_VECTOR (v, 0.8660254f, 0.0f, -0.5f);
    CREDO_VECTOR (_origo(m, I), 0.0f, 1.0f, 0.0f);
    /* scala: I et III in medio II (liber ad altitudinem II) */
    statua_positura_mixta(s, -I, 0.0f, III, 0.0f, 0.5f, m);
    CREDO_VECTOR (_origo(m, I), 0.0f, 2.0f, 0.0f);
    statua_positura_mixta(s, III, 0.0f, -I, 0.0f, 0.25f, m);
    CREDO_VECTOR (_origo(m, I), 0.0f, 2.5f, 0.0f);
    /* argumenta NIHIL: nihil scribitur, nihil ruit */
    memset(m, 0x55, magnitudo(m));
    memset(simplex, 0x55, magnitudo(simplex));
    statua_positura_mixta(NIHIL, ZEPHYRUM, 0.5f, I, 0.5f, 0.5f, m);
    statua_positura_mixta(s, ZEPHYRUM, 0.5f, I, 0.5f, 0.5f, NIHIL);
    CREDO_VERUM (memcmp(m, simplex, magnitudo(m)) == ZEPHYRUM);
}

#define MULTAE_CLAVES  IX
#define MULTI_NODI     CL

/* claves multae (spatium bisecatur) et nodi plures quam turma una
 * (statua.c): catena ubi parens indicem MAIOREM habet quam liber, ut
 * ordo, non index, componat. Canalis unus in nodo quoque */
interior vacuum
_sectio_multae (
    CredoContextus* c)
{
                Statua* s = _statuam_parare(c);
    StereometriaMatrix* m;
         StatuaCanalis* k;
           StatuaNodus* nodi;
                   f32  tempora[MULTAE_CLAVES];
                   f32  valores[MULTAE_CLAVES * III];
                   f32  exspectata;
                   i32  j;
                   i32  n;

    per (j = ZEPHYRUM; j < MULTAE_CLAVES; j++)
    {
        tempora[j]             = (f32)j;
        valores[j * III]       = (f32)(j * j);
        valores[j * III + I]   = 0.0f;
        valores[j * III + II]  = 0.0f;
    }
    /* claves duae eodem tempore: posterior valet */
    tempora[IV] = 3.0f;

    nodi = (StatuaNodus*)_locus(c, MULTI_NODI * magnitudo(StatuaNodus));
    per (n = ZEPHYRUM; n < MULTI_NODI; n++)
    {
        nodi[n]         = s->nodi[ZEPHYRUM];
        nodi[n].parens  = n + I < MULTI_NODI ? (s32)(n + I) : -I;
    }
    s->nodi     = nodi;
    s->nodorum  = MULTI_NODI;
    k = _cyclum_addere(c, s, ZEPHYRUM, STATUA_TRANSLATIO, MULTAE_CLAVES,
        tempora, valores);
    s->cycli[ZEPHYRUM].canales   = (StatuaCanalis*)_locus(c,
        MULTI_NODI * magnitudo(StatuaCanalis));
    s->cycli[ZEPHYRUM].canalium  = MULTI_NODI;
    per (n = ZEPHYRUM; n < MULTI_NODI; n++)
    {
        s->cycli[ZEPHYRUM].canales[n]        = *k;
        s->cycli[ZEPHYRUM].canales[n].nodus  = (s32)n;
    }
    CREDO_NECESSE (statua_finire(s, c->piscina));
    m = (StereometriaMatrix*)_locus(c,
        MULTI_NODI * magnitudo(StereometriaMatrix));

    /* quarta pars cuiusque spatii et clavis ipsa */
    per (j = ZEPHYRUM; j + I < MULTAE_CLAVES; j++)
    {
        si (tempora[j + I] > tempora[j])
        {
            exspectata = valores[j * III]
                + (valores[(j + I) * III] - valores[j * III])
                * 0.25f / (tempora[j + I] - tempora[j]);
            statua_positura(s, ZEPHYRUM, tempora[j] + 0.25f, m);
            CREDO_F32_PROXIMUS (_origo(m, MULTI_NODI - I).x, exspectata,
                EPSILON);
            CREDO_F32_PROXIMUS (_origo(m, LXIV).x,
                exspectata * (f32)(MULTI_NODI - LXIV), 0.01f);
            CREDO_F32_PROXIMUS (_origo(m, ZEPHYRUM).x,
                exspectata * (f32)MULTI_NODI, 0.01f);
        }
    }
    statua_positura(s, ZEPHYRUM, 3.0f, m);
    CREDO_F32_PROXIMUS (_origo(m, MULTI_NODI - I).x, 16.0f, EPSILON);
    statua_positura(s, ZEPHYRUM, 6.0f, m);
    CREDO_F32_PROXIMUS (_origo(m, MULTI_NODI - I).x, 36.0f, EPSILON);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "quies", _sectio_quies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "linearis", _sectio_linearis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gradatim", _sectio_gradatim, NIHIL, NIHIL, NIHIL, NIHIL },
    { "involutio", _sectio_involutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rotatio", _sectio_rotatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sine_canali", _sectio_sine_canali, NIHIL, NIHIL, NIHIL, NIHIL },
    { "finire", _sectio_finire, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sphaera", _sectio_sphaera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mixta", _sectio_mixta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "multae", _sectio_multae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua", SECTIONES);
}
