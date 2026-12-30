/* harena_hypogeum.c - vide harena_hypogeum.h */

#include "harena_hypogeum.h"
#include "explosio.h"
#include "hypogeum_castra.h"
#include "pugna_automaton.h"
#include <math.h>
#include <string.h>

#define MEDIUM_X \
    ((f32)(HYPOGEUM_COLUMNAE * HYPOGEUM_LATUS) * 0.5f)
#define MEDIUM_Z       ((f32)(HYPOGEUM_ORDINES * HYPOGEUM_LATUS) * 0.5f)
#define SINE_UNDIS     1000000.0f
#define AUTOMATI_RADIUS 0.35f          /* corpus lusoris */
#define ADESSE_MAXIMAE XLVIII /* ceterae sedes partiendis */
#define INTRARE        1.0f            /* a latere: intravit */
#define TACTUS_CLAVIS  1.0f
#define TACTUS_PORTAE  2.0f
#define TACTUS_SCALAE  1.2f
#define SCALAE_LATUS   2.4f
#define SCALAE_ANTE    2.6f            /* lusor iuxta scalam oritur */
#define TROCHLEAE_LATUS 1.6f
#define TACTUS_TROCHLEAE 1.9f
#define RUDERUM_LATUS  2.0f
#define TACTUS_RUDERUM 2.3f
#define TACTUS_IACENTIS 1.8f
#define TUTUM_SURGENTIS 1.0f          /* secundae sine damno */
#define VITA_LEVATI    II
#define DUCTUS_ANTE    1.3f            /* citra ostium et ultra */
#define DUCTUS_LATUS   0.8f /* tam prope axem ostii transit */
#define CAPSAE_PROPE   LXIV            /* circa corpus unum */
#define MURI_SUMMUM    6.0f
/* corpora sistunt altius quam pinguntur: caligae et pinnae supra murum
 * pictum tollerent, unde lusor extra solum caderet */
#define MURI_VERI      80.0f
#define MURI_IMUM      -20.0f
#define EXCELSUM       5.5f            /* hinc murus, non suggestus */
#define SOLI_IMUM      (-2.0f)
#define ASCENDI_POTEST 2.5f            /* altior: non solum */
#define NUSQUAM        (-6.0f)         /* solum in hiatu */
#define LAPSUS         (-4.0f)
/* natans: pars celeritatis soli (3.5 in mundo ambulatoris), ascensus in
 * oram et emersio (unitates per gradum), ora quam manus tangit */
#define NATANDI_PARS   0.55f
#define ASCENSUS_ORAE  0.13f
#define ORA_ANTE       0.15f
#define ORA_ALTISSIMA  0.1f
#define TUTUM_NATANTIS 1.0f            /* et post exitum ex aqua */
#define ORA_LIMEN      (-0.01f)        /* infra: natat aut ascendit */
#define TUTUM_LATUS    0.45f           /* circa locum tutum */
#define CREATURAE_LATUS 0.3f
#define TUTUM_LAPSI    1.0f
#define VITA_SERVATI   III
#define TACTUS_ARAE    1.9f
#define TACTUS_MERCEDIS 1.0f
#define DOLII_LATUS    HARENA_DOLII_DIMIDIUM
#define DOLII_SUMMUM   1.0f
#define DOLII_IUXTA    1.3f            /* qui tangit, undique ferit */
#define GIGANTIS_MARGO 2.4f            /* a muris aulae */
#define DOLII_CATENA   XII             /* gradus inter vicina */
#define DOLII_IMPULSUS 12.0f
#define SPATIA         XXXII           /* murorum continuorum */
#define CELLAE_X       48
#define CELLAE_Z       36
#define CELLAE         HARENA_HYPOGEUM_CELLAE
#define CELLAE_MARGO   0.42f


/* ==================================================
 * Locus
 * ================================================== */

/* themata per sola quae DESUPER videntur vertuntur: e ternis solis
 * secundum a latere luditur (harena_descensus) et numerum non mutat.
 * Ergo I cella, III cisterna, IV caverna, VI cella ... */
i32
harena_hypogeum_pallium (
    constans HarenaHypogeum* h)
{
    i32 index = h->solum.profunditas > ZEPHYRUM
        ? (i32)(h->solum.profunditas - I) : ZEPHYRUM;

    redde (index / III * II + (index % III ? I : ZEPHYRUM))
        % HARENA_HYPOGEUM_PALLIA;
}

b32
harena_hypogeum_aquosum (
    constans HarenaHypogeum* h)
{
    redde harena_hypogeum_pallium(h) % HARENA_HYPOGEUM_THEMATA
        == HARENA_HYPOGEUM_CISTERNA;
}

s32
harena_hypogeum_cubiculum (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z,
                        f32  margo)
{
    s32 k;

    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
        f32 medium_x;
        f32 medium_z;
        f32 l = HARENA_HYPOGEUM_LATUS * 0.5f - margo;

        harena_hypogeum_medium(h, k, &medium_x, &medium_z);
        si (   x >= medium_x - l && x <= medium_x + l
            && z >= medium_z - l && z <= medium_z + l)
        {
            redde k;
        }
    }
    redde HARENA_HYPOGEUM_NULLUM;
}

vacuum
harena_hypogeum_medium (
    constans HarenaHypogeum* h,
                        s32  cubiculum,
                        f32* x,
                        f32* z)
{
    s32 soli_x;
    s32 soli_z;

    hypogeum_medium(&h->solum, cubiculum, &soli_x, &soli_z);
    *x = (f32)soli_x - MEDIUM_X;
    *z = (f32)soli_z - MEDIUM_Z;
}

interior s32
_ad_quadrum (
    constans Hypogeum* solum,
                  s32  x,
                  s32  z)
{
    s32 k;

    per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
    {
        si (   solum->cubicula[k].quadrum_x == x
            && solum->cubicula[k].quadrum_z == z)
        {
            redde k;
        }
    }
    redde HARENA_HYPOGEUM_NULLUM;
}

/* index ostii inter cubicula; NULLUM licet */
interior s32
_ostium (
    constans Hypogeum* solum,
                  s32  a,
                  s32  b)
{
    s32 k;

    per (k = ZEPHYRUM; k < solum->ostiorum; k++)
    {
        constans HypogeumOstium* o = &solum->ostia[k];

        si ((o->a == a && o->b == b) || (o->a == b && o->b == a))
        {
            redde k;
        }
    }
    redde HARENA_HYPOGEUM_NULLUM;
}

/* primum latera inter columnas (secundum z), deinde inter ordines */
HarenaMurus
harena_hypogeum_murus (
    constans HarenaHypogeum* h,
                        i32  index)
{
    HarenaMurus m;
            s32 verticalia = (HYPOGEUM_COLUMNAE + I) * HYPOGEUM_ORDINES;
            s32 i = (s32)index;
            s32 x;
            s32 z;
            s32 ostium;

    memset(&m, ZEPHYRUM, magnitudo(m));
    si (i < verticalia)
    {
        x             = i % (HYPOGEUM_COLUMNAE + I);
        z             = i / (HYPOGEUM_COLUMNAE + I);
        m.secundum_x  = FALSUM;
        m.x           = (f32)(x * HYPOGEUM_LATUS) - MEDIUM_X;
        m.z           = (f32)(z * HYPOGEUM_LATUS + VI) - MEDIUM_Z;
        m.a           = _ad_quadrum(&h->solum, x - I, z);
    }
    alioquin
    {
        x             = (i - verticalia) % HYPOGEUM_COLUMNAE;
        z             = (i - verticalia) / HYPOGEUM_COLUMNAE;
        m.secundum_x  = VERUM;
        m.x           = (f32)(x * HYPOGEUM_LATUS + VI) - MEDIUM_X;
        m.z           = (f32)(z * HYPOGEUM_LATUS) - MEDIUM_Z;
        m.a           = _ad_quadrum(&h->solum, x, z - I);
    }
    m.b      = _ad_quadrum(&h->solum, x, z);
    m.adest  = m.a != HARENA_HYPOGEUM_NULLUM
        || m.b != HARENA_HYPOGEUM_NULLUM;
    ostium = _ostium(&h->solum, m.a, m.b);
    si (   m.a    != HARENA_HYPOGEUM_NULLUM
        && m.b    != HARENA_HYPOGEUM_NULLUM
        && ostium != HARENA_HYPOGEUM_NULLUM)
    {
        m.ostium  = VERUM;
        m.porta   = ostium == h->solum.porta;
        m.amplum  = h->solum.ostia[ostium].amplum;
    }
    redde m;
}

b32
harena_hypogeum_iuncta (
    constans HarenaHypogeum* h,
                        s32  a,
                        s32  b)
{
    s32 ostium = _ostium(&h->solum, a, b);

    redde ostium != HARENA_HYPOGEUM_NULLUM
        && (ostium != h->solum.porta || h->porta);
}

b32
harena_hypogeum_patet (
    constans HarenaHypogeum* h,
                        s32  cubiculum)
{
    s32 k;

    si (cubiculum == HARENA_HYPOGEUM_NULLUM)
    {
        redde FALSUM;
    }
    si (h->visa[cubiculum])
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
        si (h->visa[k] && harena_hypogeum_iuncta(h, k, cubiculum))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Solum in pugnam
 * ================================================== */

interior s32
_auctus (
    s32 numerus,
    s32 additi,
    s32 finis)
{
    si (numerus == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    redde numerus + additi > finis ? finis : numerus + additi;
}

interior vacuum
_portionem_augere (
    HypogeumPortio* p,
               s32  fungi,
               s32  limi)
{
    p->fungi  = _auctus(p->fungi, fungi, HYPOGEUM_FUNGI_MAXIMI);
    p->limi   = _auctus(p->limi, limi, HYPOGEUM_LIMI_MAXIMI);
}

HypogeumMores
harena_hypogeum_mores_profundi (
    constans HypogeumMores* mores,
                       s32  profunditas)
{
    HypogeumMores m      = *mores;
              s32 limi   = profunditas / II;
              s32 fungi  = (profunditas - I) / II;
              s32 k;

    _portionem_augere(&m.vestibulum, fungi, limi);
    _portionem_augere(&m.clavis, fungi, limi);
    _portionem_augere(&m.demersum, fungi, limi);
    _portionem_augere(&m.trochlea, fungi, limi);
    _portionem_augere(&m.thesaurus, fungi, limi);
    _portionem_augere(&m.arena, fungi, limi);
    _portionem_augere(&m.pontes, fungi, limi);
    /* aula quadra IV habet: limi, qui partiuntur, tardius crescunt */
    _portionem_augere(&m.aula, fungi, limi / II);
    per (k = ZEPHYRUM; k < HYPOGEUM_COMMUNIA_MAXIMA; k++)
    {
        _portionem_augere(&m.communia[k], fungi, limi);
    }
    m.fungi_soli = _auctus(m.fungi_soli, fungi, HYPOGEUM_FUNGI_MAXIMI);
    redde m;
}

interior i32
_capsam_addere (
    HarenaHypogeum* h,
               f32  x,
               f32  z,
               f32  latitudo,
               f32  profunditas,
               f32  imum,
               f32  summum)
{
    si (h->capsarum < HARENA_HYPOGEUM_CAPSAE)
    {
        h->capsae[h->capsarum] = collisio_capsa(h->capsarum,
            COLLISIO_SOLIDA, x, (imum + summum) * 0.5f, z, latitudo,
            summum - imum, profunditas);
        h->capsarum++;
    }
    redde h->capsarum - I;
}

interior i32
_murum_addere (
    HarenaHypogeum* h,
               f32  x,
               f32  z,
               f32  latitudo,
               f32  profunditas)
{
    redde _capsam_addere(h, x, z, latitudo, profunditas, 0.0f,
        MURI_VERI);
}

/* murus infra solum quoque stat: in hiatum lapsus sub eo non transit */
interior vacuum
_muros_fundare (
    HarenaHypogeum* h)
{
    i32 k;

    per (k = ZEPHYRUM; k < h->capsarum; k++)
    {
        CollisioCapsa* c = &h->capsae[k];

        si (   c->maximum[COLLISIO_Y] >= MURI_VERI
            && c->minimum[COLLISIO_Y] < 0.01f)
        {
            c->minimum[COLLISIO_Y] = MURI_IMUM;
        }
    }
}

/* res mercatoris corpora sistunt; merces ipsae non */
interior vacuum
_castra_addere (
    HarenaHypogeum* h)
{
    s32 cubiculum = hypogeum_castra_cubiculum(&h->solum);
    f32 x;
    f32 z;
    i32 k;

    si (cubiculum == HYPOGEUM_ABEST)
    {
        redde;
    }
    harena_hypogeum_medium(h, cubiculum, &x, &z);
    per (k = ZEPHYRUM; k < HYPOGEUM_CASTRA_RES; k++)
    {
        HypogeumCastraLocus l = hypogeum_castra_locus(
            (HypogeumCastraRes)k);

        (vacuum)_capsam_addere(h, x + l.x, z + l.z, l.latus, l.latus,
            0.0f, MURI_SUMMUM);
    }
}

interior f32
_cogere (
    f32 v,
    f32 minimum,
    f32 maximum)
{
    redde v < minimum ? minimum : (v > maximum ? maximum : v);
}

/* altitudo soli quod ascendi potest; NUSQUAM: hiatus */
interior f32
_altitudo (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z)
{
    f32 y = NUSQUAM;
    i32 k;

    per (k = ZEPHYRUM; k < h->capsarum; k++)
    {
        constans CollisioCapsa* c = &h->capsae[k];

        si (   c->maximum[COLLISIO_Y] > y
            && c->maximum[COLLISIO_Y] < ASCENDI_POTEST
            && x >= c->minimum[COLLISIO_X]
            && x <= c->maximum[COLLISIO_X]
            && z >= c->minimum[COLLISIO_Z]
            && z <= c->maximum[COLLISIO_Z])
        {
            y = c->maximum[COLLISIO_Y];
        }
    }
    redde y;
}

/* anguli IV circa locum in solo aeque alto */
interior b32
_sustinetur (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  y,
                        f32  z,
                        f32  latus)
{
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 d = _altitudo(h, x + (k % II ? latus : -latus),
            z + (k / II ? latus : -latus)) - y;

        si (d > 0.05f || d < -0.05f)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* creatura hiatum non intrat */
interior b32
_extra_hiatum (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z)
{
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        si (_altitudo(h, x + (k % II ? CREATURAE_LATUS
            : -CREATURAE_LATUS), z + (k / II ? CREATURAE_LATUS
            : -CREATURAE_LATUS)) <= NUSQUAM)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* solae capsae circa viam corporis. Redde: aliquid sub pedibus est;
 * *sistitur (aut NIHIL): aliquid a latere obstat */
interior b32
_corpus_movere (
    constans HarenaHypogeum* h,
                        b32* sistitur,
                        f32* x,
                        f32* y,
                        f32* z,
                        f32  radius,
                        f32  altitudo,
                        f32  motus_x,
                        f32  motus_y,
                        f32  motus_z)
{
              CollisioCapsa prope[CAPSAE_PROPE];
             CollisioCorpus corpus;
           CollisioEffectus effectus;
                        f32 motus[COLLISIO_AXES];
                        i32 numerus  = ZEPHYRUM;
                        i32 axis;
                        i32 k;

    corpus.minimum[COLLISIO_X]  = *x - radius;
    corpus.minimum[COLLISIO_Y]  = *y;
    corpus.minimum[COLLISIO_Z]  = *z - radius;
    corpus.mensura[COLLISIO_X]  = radius * 2.0f;
    corpus.mensura[COLLISIO_Y]  = altitudo;
    corpus.mensura[COLLISIO_Z]  = radius * 2.0f;
    corpus.compressum           = FALSUM;
    motus[COLLISIO_X]           = motus_x;
    motus[COLLISIO_Y]           = motus_y;
    motus[COLLISIO_Z]           = motus_z;
    per (k = ZEPHYRUM; k < h->capsarum && numerus < CAPSAE_PROPE; k++)
    {
        constans CollisioCapsa* c       = &h->capsae[k];
                           b32  tangit  = VERUM;

        per (axis = ZEPHYRUM; axis < COLLISIO_AXES; axis++)
        {
            f32 m = motus[axis];
            f32 a = corpus.minimum[axis] + (m < 0.0f ? m : 0.0f);
            f32 b  = corpus.minimum[axis] + corpus.mensura[axis]
                + (m > 0.0f ? m : 0.0f);

            tangit = tangit && b + 0.1f > c->minimum[axis]
                && a - 0.1f < c->maximum[axis];
        }
        si (tangit)
        {
            prope[numerus++] = *c;
        }
    }
    collisio_movere(&corpus, prope, numerus, motus, FALSUM, &effectus);
    *x = corpus.minimum[COLLISIO_X] + radius;
    *y = corpus.minimum[COLLISIO_Y];
    *z = corpus.minimum[COLLISIO_Z] + radius;
    si (sistitur)
    {
        *sistitur = effectus.retro[COLLISIO_X] != COLLISIO_NULLA
            || effectus.ante[COLLISIO_X] != COLLISIO_NULLA
            || effectus.retro[COLLISIO_Z] != COLLISIO_NULLA
            || effectus.ante[COLLISIO_Z] != COLLISIO_NULLA;
    }
    redde effectus.retro[COLLISIO_Y] != COLLISIO_NULLA;
}

/* estne in directione motus ora humilis, in quam natans ascendat? */
interior b32
_ora_adest (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z,
                        f32  radius,
                        f32  motus_x,
                        f32  motus_z)
{
    f32 ante  = radius + ORA_ANTE;
    f32 a_x   = motus_x > 0.0f ? ante : (motus_x < 0.0f ? -ante : 0.0f);
    f32 a_z   = motus_z > 0.0f ? ante : (motus_z < 0.0f ? -ante : 0.0f);
    s32 k;

    /* medium et latera corporis: angulus orae quoque tenetur */
    per (k = -I; k <= I; k++)
    {
        f32 secus  = (f32)k * radius * 0.95f;
        f32 y_x    = _altitudo(h, x + a_x, z + secus);
        f32 y_z    = _altitudo(h, x + secus, z + a_z);

        si (   (y_x > HARENA_HYPOGEUM_AQUA && y_x < ORA_ALTISSIMA)
            || (y_z > HARENA_HYPOGEUM_AQUA && y_z < ORA_ALTISSIMA))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* athleta in cisterna: aqua pedes in HARENA_HYPOGEUM_NATANS sustinet */
interior b32
_in_cisterna_movere (
    constans HarenaHypogeum* h,
                        f32* x,
                        f32* y,
                        f32* z,
                        f32  radius,
                        f32  altitudo,
                        f32  motus_x,
                        f32  motus_y,
                        f32  motus_z)
{
    b32 natat    = *y < ORA_LIMEN;
    b32 tenetur  = FALSUM;
    b32 sistitur;
    b32 solum;
    f32 infra      = HARENA_HYPOGEUM_NATANS - *y;

    si (motus_y <= infra)
    {
        /* qui altius mersus est lente emergit */
        motus_y = infra > ASCENSUS_ORAE ? ASCENSUS_ORAE : infra;
        tenetur = VERUM;
    }
    solum = _corpus_movere(h, &sistitur, x, y, z, radius, altitudo,
        motus_x, motus_y, motus_z);
    si (   natat && sistitur && motus_y <= ASCENSUS_ORAE
        && _ora_adest(h, *x, *z, radius, motus_x, motus_z))
    {
        (vacuum)_corpus_movere(h, NIHIL, x, y, z, radius, altitudo,
            0.0f, ASCENSUS_ORAE - (motus_y < 0.0f ? motus_y : 0.0f),
            0.0f);
        tenetur = VERUM;
    }
    redde solum || tenetur;
}

/* PugnaTerra.movere */
interior b32
_terra_movere (
    vacuum* contextus,
       b32  athleta,
       f32* x,
       f32* y,
       f32* z,
       f32  radius,
       f32  altitudo,
       f32  motus_x,
       f32  motus_y,
       f32  motus_z)
{
    constans HarenaHypogeum* h = (constans HarenaHypogeum*)contextus;
                        f32  ante_x = *x;
                        f32  ante_z = *z;
                        b32  solum;

    si (athleta && harena_hypogeum_aquosum(h))
    {
        redde _in_cisterna_movere(h, x, y, z, radius, altitudo, motus_x,
            motus_y, motus_z);
    }
    solum = _corpus_movere(h, NIHIL, x, y, z, radius, altitudo, motus_x,
        motus_y, motus_z);
    si (!athleta && !_extra_hiatum(h, *x, *z))
    {
        /* secus oram labitur, si potest */
        si (_extra_hiatum(h, *x, ante_z))
        {
            *z = ante_z;
        }
        alioquin
        {
            *z = _extra_hiatum(h, ante_x, *z) ? *z : ante_z;
            *x = ante_x;
        }
    }
    redde solum;
}

interior b32
_terra_solum (
    vacuum* contextus,
       f32  x,
       f32  z,
       f32* y)
{
    *y = _altitudo((constans HarenaHypogeum*)contextus, x, z);
    redde VERUM;
}

/* h copiari potest: index ad se ipsum quoque gradu ponitur */
interior vacuum
_terram_iungere (
    HarenaHypogeum* h,
             Pugna* p)
{
    h->terra.contextus  = h;
    h->terra.movere     = _terra_movere;
    h->terra.solum      = _terra_solum;
    p->terra            = &h->terra;
}

interior b32
_locus_liber (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z)
{
    i32 k;

    per (k = ZEPHYRUM; k < h->capsarum; k++)
    {
        constans CollisioCapsa* c = &h->capsae[k];

        si (   c->maximum[COLLISIO_Y] > 0.01f
            && x + CELLAE_MARGO > c->minimum[COLLISIO_X]
            && x - CELLAE_MARGO < c->maximum[COLLISIO_X]
            && z + CELLAE_MARGO > c->minimum[COLLISIO_Z]
            && z - CELLAE_MARGO < c->maximum[COLLISIO_Z])
        {
            redde FALSUM;
        }
    }
    redde _sustinetur(h, x, 0.0f, z, CELLAE_MARGO);
}

/* post omnem mutationem capsarum */
interior vacuum
_cellas_computare (
    HarenaHypogeum* h)
{
    s32 k;

    per (k = ZEPHYRUM; k < CELLAE; k++)
    {
        h->cellae[k] = (i8)_locus_liber(h, (f32)(k % CELLAE_X) + 0.5f
            - MEDIUM_X, (f32)(k / CELLAE_X) + 0.5f - MEDIUM_Z);
    }
}

/* infra solum: index ceterarum manet */
interior vacuum
_capsam_tollere (
    HarenaHypogeum* h,
               i32  index)
{
    CollisioCapsa* c = &h->capsae[index];

    c->minimum[COLLISIO_Y] = -20.0f;
    c->maximum[COLLISIO_Y] = -18.0f;
    si (h->corpora_doliorum)
    {
        harena_dolia_capsam_tollere(h->corpora_doliorum, index);
    }
    _cellas_computare(h);
}

i32
harena_hypogeum_rem_addere (
    HarenaHypogeum* h,
               f32  x,
               f32  z,
               f32  latitudo,
               f32  profunditas,
               f32  summum,
               b32  fixa)
{
    i32 index;

    si (h->capsarum >= HARENA_HYPOGEUM_CAPSAE)
    {
        redde HARENA_HYPOGEUM_CAPSAE;
    }
    index = _capsam_addere(h, x, z, latitudo, profunditas, SOLI_IMUM,
        summum);
    si (fixa)
    {
        _cellas_computare(h);
    }
    redde index;
}

vacuum
harena_hypogeum_rem_movere (
    HarenaHypogeum* h,
               i32  index,
               f32  summum)
{
    si (index < h->capsarum)
    {
        h->capsae[index].maximum[COLLISIO_Y] = summum;
    }
}

/* murus continuus: pars lineae unius craticulae */
nomen structura {
    b32 secundum_x;
    f32 linea;
    f32 a;
    f32 b;
} Spatium;

/* partes lineae eiusdem quae se tangunt in unam veniunt: pugna paucas
 * capsas tenet. Latera ordine ascendenti veniunt */
interior i32
_spatium_addere (
                 Spatium* spatia,
                     i32  numerus,
    constans HarenaMurus* m,
                     f32  ab_medio,
                     f32  longitudo)
{
    Spatium n;
        i32 k;

    n.secundum_x  = m->secundum_x;
    n.linea       = m->secundum_x ? m->z : m->x;
    n.a           = (m->secundum_x ? m->x : m->z) + ab_medio
        - longitudo * 0.5f;
    n.b           = n.a + longitudo;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        Spatium* s = &spatia[k];

        si (   s->secundum_x == n.secundum_x
            && s->linea > n.linea - 0.5f && s->linea < n.linea + 0.5f
            && s->b          >= n.a && s->a <= n.a)
        {
            s->b = n.b > s->b ? n.b : s->b;
            redde numerus;
        }
    }
    si (numerus < SPATIA)
    {
        spatia[numerus++] = n;
    }
    redde numerus;
}

interior vacuum
_partes_ponere (
    HarenaHypogeum* h,
               s32  cubiculum)
{
    HypogeumPars partes[HYPOGEUM_PARTES_MAXIMAE];
             f32 quarta   = 1.0f / (f32)HYPOGEUM_QUARTAE;
             s32 numerus  = hypogeum_partes(&h->solum, cubiculum,
                 partes);
             f32 x;
             f32 z;
             s32 k;

    harena_hypogeum_medium(h, cubiculum, &x, &z);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans HypogeumPars* p = &partes[k];

        si (p->genus != HYPOGEUM_PARS_MERCES)
        {
            i32 capsa = _capsam_addere(h, x + (f32)p->x * quarta,
                z + (f32)p->z * quarta, (f32)p->latitudo * quarta,
                (f32)p->profunditas * quarta, (f32)p->imum * quarta,
                (f32)p->summum * quarta >= EXCELSUM ? MURI_VERI
                : (f32)p->summum * quarta);

            si (   p->genus == HYPOGEUM_PARS_DOLIUM
                && h->doliorum < HARENA_HYPOGEUM_DOLIA)
            {
                HarenaDolium* d = &h->dolia[h->doliorum++];

                d->x          = x + (f32)p->x * quarta;
                d->z          = z + (f32)p->z * quarta;
                d->cubiculum  = cubiculum;
                d->status     = HARENA_DOLIUM_STAT;
                d->mora       = ZEPHYRUM;
                d->capsa      = capsa;
            }
        }
    }
}

/* corpora quae solum non capiunt abeunt: dolia tum non accenduntur */
interior b32
_dolia_struere (
    HarenaHypogeum* h)
{
    si (   h->corpora_doliorum
        && !harena_dolia_struere(h->corpora_doliorum,
        h->capsae, h->capsarum, h->dolia, h->doliorum))
    {
        h->corpora_doliorum = NIHIL;
    }
    redde h->corpora_doliorum != NIHIL;
}

/* muri inter cubicula, quadra vacua plena, res in mediis */
interior vacuum
_capsas_ponere (
    HarenaHypogeum* h,
             Pugna* p)
{
    Spatium spatia[SPATIA];
        i32 numerus  = ZEPHYRUM;
        f32 totum    = HARENA_HYPOGEUM_LATUS + HARENA_HYPOGEUM_MURUS;
        f32 pars     = (totum - HARENA_HYPOGEUM_OSTIUM) * 0.5f;
        f32 locus    = (HARENA_HYPOGEUM_OSTIUM + pars) * 0.5f;
        f32 x;
        f32 z;
        i32 k;

    h->capsarum = ZEPHYRUM;
    h->doliorum = ZEPHYRUM;
    per (k = I; k < p->capsarum; k++)
    {
        /* muri extremi conclavis; solum per cubicula ponitur */
        h->capsae[h->capsarum]                      = p->capsae[k];
        h->capsae[h->capsarum].maximum[COLLISIO_Y]  = MURI_VERI;
        h->capsarum++;
    }
    per (k = ZEPHYRUM; k < (i32)h->solum.cubiculorum; k++)
    {
        _partes_ponere(h, (s32)k);
    }
    per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_MURI; k++)
    {
        HarenaMurus m = harena_hypogeum_murus(h, k);

        si (   m.a == HARENA_HYPOGEUM_NULLUM
            || m.b == HARENA_HYPOGEUM_NULLUM || m.amplum)
        {
            perge;
        }
        si (!m.ostium)
        {
            numerus = _spatium_addere(spatia, numerus, &m, 0.0f, totum);
            perge;
        }
        numerus = _spatium_addere(spatia, numerus, &m, -locus, pars);
        numerus = _spatium_addere(spatia, numerus, &m, locus, pars);
        si (m.porta && !h->porta)
        {
            h->portae_capsa = _murum_addere(h, m.x, m.z, m.secundum_x
                ? HARENA_HYPOGEUM_OSTIUM : HARENA_HYPOGEUM_MURUS,
                m.secundum_x ? HARENA_HYPOGEUM_MURUS
                : HARENA_HYPOGEUM_OSTIUM);
        }
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Spatium* s          = &spatia[k];
                     f32  medium     = (s->a + s->b) * 0.5f;
                     f32  longitudo  = s->b - s->a;

        (vacuum)_murum_addere(h,
            s->secundum_x ? medium : s->linea,
            s->secundum_x ? s->linea : medium,
            s->secundum_x ? longitudo : HARENA_HYPOGEUM_MURUS,
            s->secundum_x ? HARENA_HYPOGEUM_MURUS : longitudo);
    }
    per (k = ZEPHYRUM; k < HYPOGEUM_QUADRA; k++)
    {
        s32 quadrum_x = (s32)k % HYPOGEUM_COLUMNAE;
        s32 quadrum_z = (s32)k / HYPOGEUM_COLUMNAE;

        si (_ad_quadrum(&h->solum, quadrum_x, quadrum_z)
            == HARENA_HYPOGEUM_NULLUM)
        {
            (vacuum)_murum_addere(h,
                (f32)(quadrum_x * HYPOGEUM_LATUS + VI) - MEDIUM_X,
                (f32)(quadrum_z * HYPOGEUM_LATUS + VI) - MEDIUM_Z,
                totum, totum);
        }
    }
    harena_hypogeum_medium(h, h->solum.scala, &x, &z);
    (vacuum)_murum_addere(h, x, z, SCALAE_LATUS, SCALAE_LATUS);
    si (!h->trochlea)
    {
        harena_hypogeum_medium(h, h->solum.demersum, &x, &z);
        h->ruderum_capsa = _murum_addere(h, x, z, RUDERUM_LATUS,
            RUDERUM_LATUS);
    }
    harena_hypogeum_medium(h, h->solum.trochlea, &x, &z);
    (vacuum)_murum_addere(h, x, z, TROCHLEAE_LATUS,
        TROCHLEAE_LATUS);
    _castra_addere(h);
    _muros_fundare(h);
    _cellas_computare(h);
    (vacuum)_dolia_struere(h);
}

interior b32
_incolas_ponere (
            HarenaHypogeum* h,
    constans HypogeumMores* incolarum)
{
    s32 k = h->solum.profunditas;

    memset(h->status, ZEPHYRUM, magnitudo(h->status));
    /* cubicula angusta tot fortasse non capiunt: tum pauciores */
    per (; k >= I; k--)
    {
        HypogeumMores m = harena_hypogeum_mores_profundi(incolarum, k);

        si (hypogeum_incolas_distribuere(&h->solum, &m, h->descensus,
            &h->incolae, NIHIL))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

s32
harena_hypogeum_vita (
    constans HarenaHypogeum* h,
        constans PugnaMores* mores)
{
    redde mores->vita + h->vita_addita;
}

interior PugnaMores
_mores_aucti (
    constans HarenaHypogeum* h,
        constans PugnaMores* mores)
{
    PugnaMores m = *mores;

    m.vita = harena_hypogeum_vita(h, mores);
    redde m;
}

interior vacuum
_tutum_ponere (
    HarenaHypogeum* h,
    constans Pugna* p,
               i32  athleta)
{
    h->tutus[athleta][COLLISIO_X] = p->athletae[athleta].x;
    h->tutus[athleta][COLLISIO_Y] = p->athletae[athleta].y;
    h->tutus[athleta][COLLISIO_Z] = p->athletae[athleta].z;
}

/* pugna nova in solo h, lusores iuxta scalam */
interior b32
_solum_incipere (
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum,
                       i32  athletarum)
{
    PugnaMores aucti = _mores_aucti(h, mores);
           f32 x;
           f32 z;
           i32 k;

    si (!_incolas_ponere(h, incolarum))
    {
        redde FALSUM;
    }
    pugna_incipere(pugna, &aucti, MEDIUM_X * 2.0f
        - HARENA_HYPOGEUM_MURUS, MEDIUM_Z * 2.0f
        - HARENA_HYPOGEUM_MURUS, athletarum, h->semen * M
        + (i64)h->solum.profunditas * C + (i64)h->descensus);
    pugna->undae_mora = SINE_UNDIS;
    _capsas_ponere(h, pugna);
    _terram_iungere(h, pugna);
    harena_hypogeum_medium(h, h->solum.scala, &x, &z);
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        pugna->athletae[k].x += x;
        pugna->athletae[k].z += z + SCALAE_ANTE;
        _tutum_ponere(h, pugna, k);
    }
    h->cubiculum             = h->solum.scala;
    h->cubiculum_socii       = pugna->athletarum > I ? h->solum.scala
        : HARENA_HYPOGEUM_NULLUM;
    h->levatio               = 0.0f;
    h->visa[h->solum.scala]  = VERUM;
    h->transitus             = ZEPHYRUM;
    h->obstat                = FALSUM;
    h->ruderibus             = FALSUM;
    /* pugna nova est: gigas cum ea abiit, integer redit */
    memset(&h->gigantes, ZEPHYRUM, magnitudo(h->gigantes));
    h->gigas_victus  = FALSUM;
    h->ad_gigantem   = FALSUM;
    redde VERUM;
}

/* profunditas nova: solum viaticum manet, corda viatici vocans
 * ponit */
interior b32
_solum_novum (
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum,
                       i64  semen,
   constans HarenaViaticum* viaticum)
{
                    i32  alia_per    = h->alia_per;
                    s32  alia_prima  = h->alia_prima;
    constans GigasMores* gigantis    = h->gigantis;
    constans GigasMores* truces      = h->truces;
            HarenaDolia* corpora     = h->corpora_doliorum;
                    s32  castra      = h->castra;

    memset(h, ZEPHYRUM, magnitudo(*h));
    h->semen             = semen;
    h->alia_per          = alia_per;
    h->alia_prima        = alia_prima;
    h->castra            = castra;
    h->gigantis          = gigantis;
    h->truces            = truces;
    h->corpora_doliorum  = corpora;
    h->vita_addita       = viaticum->vita_addita;
    h->amuleta           = viaticum->amuleta;
    si (!hypogeum_struere((s64)semen, ZEPHYRUM, ZEPHYRUM,
        viaticum->profunditas, &h->solum, NIHIL))
    {
        redde FALSUM;
    }
    (vacuum)hypogeum_castra_ponere(&h->solum, castra);
    redde _solum_incipere(h, pugna, mores, incolarum,
        viaticum->athletarum);
}

b32
harena_hypogeum_incipere (
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum,
                       i32  athletarum,
                       i64  semen)
{
    HarenaViaticum v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.profunditas        = I;
    v.athletarum         = athletarum;
    h->alia_per          = ZEPHYRUM;
    h->alia_prima        = ZEPHYRUM;
    h->castra            = ZEPHYRUM;
    h->gigantis          = NIHIL;
    h->truces            = NIHIL;
    h->corpora_doliorum  = NIHIL;
    redde _solum_novum(h, pugna, mores, incolarum, semen, &v);
}

b32
harena_hypogeum_castra_sinere (
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum,
                       s32  centesimae)
{
    HarenaViaticum v;

    harena_hypogeum_viaticum(h, pugna, &v);
    h->castra = centesimae;
    redde harena_hypogeum_ex_viatico(h, pugna, mores, incolarum, &v);
}

b32
harena_hypogeum_resurgere (
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum)
{
    h->descensus++;
    redde _solum_incipere(h, pugna, mores, incolarum,
        pugna->athletarum);
}


/* ==================================================
 * Incolae
 * ================================================== */

interior vacuum
_sopire (
    PugnaCreatura* c)
{
    c->dormit   = VERUM;
    c->ducitur  = FALSUM;
    c->motus    = PUGNA_QUIESCIT;
    c->vx       = 0.0f;
    c->vz       = 0.0f;
}

interior vacuum
_excitare (
    PugnaCreatura* c)
{
    c->dormit = FALSUM;
    c->tempus = 0.0f;
    c->motus   = c->genus == PUGNA_SPORA ? PUGNA_AMBULAT
        : PUGNA_QUIESCIT;
}

/* creatura in cubiculo @hic, lusor in vicino @illic: per ostium
 * ducitur, ne ad murum haereat */
interior vacuum
_ducere (
    constans HarenaHypogeum* h,
              PugnaCreatura* c,
                        s32  hic,
                        s32  illic)
{
    s32 ostium = _ostium(&h->solum, hic, illic);
    f32 x;
    f32 z;
    f32 ostii_x;
    f32 ostii_z;
    f32 ante;
    f32 latus;
    b32 secundum_x;

    c->ducitur = FALSUM;
    si (   hic == illic || ostium == HARENA_HYPOGEUM_NULLUM
        || h->solum.ostia[ostium].amplum
        || !harena_hypogeum_iuncta(h, hic, illic))
    {
        redde;
    }
    harena_hypogeum_medium(h, illic, &x, &z);
    ostii_x = (f32)h->solum.ostia[ostium].x - MEDIUM_X;
    ostii_z = (f32)h->solum.ostia[ostium].z - MEDIUM_Z;
    /* transitus secundum x: ostium et medium eundem z habent */
    secundum_x  = (f32)fabs((f64)(x - ostii_x)) > 1.0f;
    latus       = (f32)fabs((f64)(secundum_x ? c->z - ostii_z
        : c->x - ostii_x));
    ante        = (secundum_x ? x > ostii_x : z > ostii_z) ? DUCTUS_ANTE
        : -DUCTUS_ANTE;
    ante        = latus > DUCTUS_LATUS ? -ante : ante;
    c->ducitur  = VERUM;
    c->dux_x    = ostii_x + (secundum_x ? ante : 0.0f);
    c->dux_z    = ostii_z + (secundum_x ? 0.0f : ante);
}

interior PugnaCreatura*
_creatura (
    Pugna* p,
      i32  id)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE && id; k++)
    {
        si (p->creaturae[k].adest && p->creaturae[k].id == id)
        {
            redde &p->creaturae[k];
        }
    }
    redde NIHIL;
}

interior i32
_adsunt (
    constans Pugna* p)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (p->creaturae[k].adest)
        {
            numerus++;
        }
    }
    redde numerus;
}

interior vacuum
_incolam_dimittere (
    HarenaHypogeum* h,
               i32  id)
{
    s32 k;

    per (k = ZEPHYRUM; k < h->incolae.numerus; k++)
    {
        si (h->status[k].id == id)
        {
            h->status[k].id = ZEPHYRUM;
        }
    }
}

/* gigas in hoc solo locum habet, vivus aut victus */
interior b32
_gigas_hic (
    constans HarenaHypogeum* h)
{
    redde h->gigantis && h->solum.arena != HYPOGEUM_ABEST;
}

i32
harena_hypogeum_trucum (
    s32 profunditas)
{
    s32 arena = profunditas / (s32)HYPOGEUM_ARENAE_PERIODUS;

    redde arena < II ? ZEPHYRUM : (arena > (s32)GIGANTES_MAXIMI
        ? GIGANTES_MAXIMI : (i32)arena - I);
}

constans GigasMores*
harena_hypogeum_custodis_mores (
    constans HarenaHypogeum* h)
{
    redde h->gigantis && h->truces && harena_hypogeum_trucum(
        h->solum.profunditas) > ZEPHYRUM ? h->truces : h->gigantis;
}

interior b32
_in_aula (
    constans HarenaHypogeum* h,
                        s32  cubiculum)
{
    redde hypogeum_in_arena(&h->solum, cubiculum);
}

/* aula sine muris locus unus est: qui partem intrat, totam intrat */
interior b32
_aula_eadem (
    constans HarenaHypogeum* h,
                        s32  a,
                        s32  b)
{
    redde a == b || (h->solum.cubicula[a].magnum
        && h->solum.cubicula[b].magnum)
        || (_in_aula(h, a) && _in_aula(h, b));
}

b32
harena_hypogeum_arenae_fines (
    constans HarenaHypogeum* h,
                        f32* minimum_x,
                        f32* maximum_x,
                        f32* minimum_z,
                        f32* maximum_z)
{
    f32 latus = HARENA_HYPOGEUM_LATUS * 0.5f;
    f32 x;
    f32 z;
    s32 k;

    si (h->solum.arena == HYPOGEUM_ABEST)
    {
        redde FALSUM;
    }
    harena_hypogeum_medium(h, h->solum.arena, &x, &z);
    *minimum_x = x - latus;
    *maximum_x = x + latus;
    *minimum_z = z - latus;
    *maximum_z = z + latus;
    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
        si (!_in_aula(h, k))
        {
            perge;
        }
        harena_hypogeum_medium(h, k, &x, &z);
        *minimum_x = x - latus < *minimum_x ? x - latus : *minimum_x;
        *maximum_x = x + latus > *maximum_x ? x + latus : *maximum_x;
        *minimum_z = z - latus < *minimum_z ? z - latus : *minimum_z;
        *maximum_z = z + latus > *maximum_z ? z + latus : *maximum_z;
    }
    redde VERUM;
}

/* incolas cubiculi in pugnam, dormientes */
interior vacuum
_cubiculum_implere (
         HarenaHypogeum* h,
                  Pugna* p,
    constans PugnaMores* m,
                    s32  cubiculum)
{
    s32 k;

    si (_gigas_hic(h) && _in_aula(h, cubiculum))
    {
        redde;                          /* aula gigantis solius est */
    }
    per (k = ZEPHYRUM; k < h->incolae.numerus; k++)
    {
        constans HypogeumIncola* n = &h->incolae.incolae[k];
                   HarenaIncola* s = &h->status[k];
                            i32  nova;
                            b32  spora = n->genus == HYPOGEUM_FUNGUS;

        si (   n->cubiculum != cubiculum || s->victa || s->id
            || (n->duorum && p->athletarum < II)
            || _adsunt(p)   >= ADESSE_MAXIMAE)
        {
            perge;
        }
        nova = pugna_creaturam_addere(p, m, spora ? PUGNA_SPORA
            : PUGNA_LIMAX, spora ? PUGNA_SPORAE_SCALA : 1.0f,
            (f32)n->x - MEDIUM_X, (f32)n->z - MEDIUM_Z);
        si (nova != PUGNA_NEMO)
        {
            s->id = p->creaturae[nova].id;
            _sopire(&p->creaturae[nova]);
        }
    }
}

interior vacuum
_incolas_curare (
         HarenaHypogeum* h,
                  Pugna* p,
    constans PugnaMores* m)
{
    b32 intratum[HYPOGEUM_CUBICULA_MAXIMA];
    b32 prope[HYPOGEUM_CUBICULA_MAXIMA];
    b32 stat[HYPOGEUM_CUBICULA_MAXIMA];      /* lusor stans hic est */
    s32 j;
    s32 k;

    memset(intratum, ZEPHYRUM, magnitudo(intratum));
    memset(prope, ZEPHYRUM, magnitudo(prope));
    memset(stat, ZEPHYRUM, magnitudo(stat));
    per (k = ZEPHYRUM; k < (s32)p->athletarum; k++)
    {
        constans PugnaAthleta* a = &p->athletae[k];
                          s32  c = harena_hypogeum_cubiculum(h, a->x,
                              a->z, INTRARE);
                          s32 latius = harena_hypogeum_cubiculum(h,
                              a->x, a->z, 0.0f);

        per (j = ZEPHYRUM; c != HARENA_HYPOGEUM_NULLUM
            && j < h->solum.cubiculorum; j++)
        {
            si (_aula_eadem(h, c, j))
            {
                intratum[j]  = VERUM;
                h->visa[j]   = VERUM;
            }
        }
        si (latius != HARENA_HYPOGEUM_NULLUM)
        {
            prope[latius] = VERUM;
            si (k == ZEPHYRUM)
            {
                h->cubiculum = latius;
            }
            alioquin
            {
                h->cubiculum_socii = latius;
            }
            per (j = ZEPHYRUM; j < h->solum.cubiculorum; j++)
            {
                prope[j] = prope[j]
                    || harena_hypogeum_iuncta(h, latius, j)
                    || _aula_eadem(h, latius, j);
            }
        }
        si (a->actus != PUGNA_IACET || p->athletarum < II)
        {
            stat[k ? h->cubiculum_socii : h->cubiculum] = VERUM;
        }
    }
    per (k = ZEPHYRUM; k < h->incolae.numerus; k++)
    {
         HarenaIncola* s = &h->status[k];
        PugnaCreatura* c = _creatura(p, s->id);

        si (!s->id)
        {
            perge;
        }
        si (!c || c->motus == PUGNA_MORITUR)
        {
            s->id     = ZEPHYRUM;
            s->victa  = VERUM;
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        PugnaCreatura* c = &p->creaturae[k];
                  s32  hic;

        si (!c->adest || c->aliena || c->motus == PUGNA_MORITUR)
        {
            perge;
        }
        hic = harena_hypogeum_cubiculum(h, c->x, c->z, 0.0f);
        si (hic == HARENA_HYPOGEUM_NULLUM)
        {
            perge;
        }
        si (c->dormit)
        {
            si (c->motus != PUGNA_QUIESCIT)
            {
                c->dormit = FALSUM;       /* percussa */
            }
            alioquin si (intratum[hic])
            {
                _excitare(c);
            }
            alioquin si (!prope[hic])
            {
                /* procul: sedes aliis; incola in loco suo redibit,
                 * partita abit */
                _incolam_dimittere(h, c->id);
                c->adest = FALSUM;
            }
            perge;
        }
        si (   !prope[hic] && c->y - c->solum <= 0.001f
            && c->motus != PUGNA_PARTITUR)
        {
            _sopire(c);
            perge;
        }
        c->ducitur = FALSUM;
        per (j = ZEPHYRUM; j < h->solum.cubiculorum && !stat[hic]
            && !c->ducitur; j++)
        {
            si (stat[j])
            {
                _ducere(h, c, hic, j);
            }
        }
    }
    /* primum ubi lusores sunt, deinde vicina */
    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
        si (intratum[k])
        {
            _cubiculum_implere(h, p, m, k);
        }
    }
    per (k = ZEPHYRUM; k < h->solum.cubiculorum; k++)
    {
        si (prope[k] && !intratum[k])
        {
            _cubiculum_implere(h, p, m, k);
        }
    }
}


/* ==================================================
 * Res
 * ================================================== */

interior b32
_tangit (
    constans PugnaAthleta* a,
                      f32  x,
                      f32  z,
                      f32  distantia)
{
    f32 ad_x = a->x - x;
    f32 ad_z = a->z - z;

    redde a->actus != PUGNA_IACET
        && ad_x * ad_x + ad_z * ad_z < distantia * distantia;
}

/* soni et ornatus pugnae rebus quoque serviunt */
interior vacuum
_nuntiare (
                Pugna* p,
    PugnaEventusGenus  genus,
                  f32  x,
                  f32  z)
{
    PugnaEventus* e;

    si (p->eventuum >= PUGNA_EVENTUS)
    {
        redde;
    }
    e = &p->eventus[p->eventuum++];
    memset(e, ZEPHYRUM, magnitudo(*e));
    e->genus   = genus;
    e->x       = x;
    e->y       = 0.5f;
    e->z       = z;
    e->ante_z  = 1.0f;
}

interior vacuum
_portam_aperire (
    HarenaHypogeum* h,
             Pugna* p,
               f32  x,
               f32  z)
{
    _capsam_tollere(h, h->portae_capsa);
    h->porta          = VERUM;
    h->obstat         = FALSUM;
    h->portae_tempus  = 0.0f;
    _nuntiare(p, PUGNA_EVENTUS_IMPRIMIT, x, z);
}

interior vacuum
_res_curare (
    HarenaHypogeum* h,
             Pugna* p)
{
    constans HypogeumOstium* porta = &h->solum.ostia[h->solum.porta];
                        f32  portae_x = (f32)porta->x - MEDIUM_X;
                        f32  portae_z = (f32)porta->z - MEDIUM_Z;
                        f32  x;
                        f32  z;
                        i32  k;

    h->obstat       = FALSUM;
    h->ruderibus    = FALSUM;
    h->ad_gigantem  = FALSUM;
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        constans PugnaAthleta* a = &p->athletae[k];

        harena_hypogeum_medium(h, h->solum.clavis, &x, &z);
        si (!h->clavis && _tangit(a, x, z, TACTUS_CLAVIS))
        {
            h->clavis = VERUM;
            _nuntiare(p, PUGNA_EVENTUS_SANAT, x, z);
        }
        si (!h->porta && _tangit(a, portae_x, portae_z, TACTUS_PORTAE))
        {
            si (h->clavis)
            {
                _portam_aperire(h, p, portae_x, portae_z);
            }
            alioquin
            {
                h->obstat = VERUM;
            }
        }
        harena_hypogeum_medium(h, h->solum.trochlea, &x, &z);
        si (!h->trochlea && _tangit(a, x, z, TACTUS_TROCHLEAE))
        {
            si (_gigas_hic(h) && !h->gigas_victus)
            {
                h->ad_gigantem = VERUM;
                perge;
            }
            h->trochlea          = VERUM;
            h->trochleae_tempus  = 0.0f;
            _capsam_tollere(h, h->ruderum_capsa);
            _nuntiare(p, PUGNA_EVENTUS_IMPRIMIT, x, z);
        }
        harena_hypogeum_medium(h, h->solum.demersum, &x, &z);
        h->ruderibus = h->ruderibus
            || (!h->trochlea && _tangit(a, x, z, TACTUS_RUDERUM));
        si (   h->trochlea && h->transitus == ZEPHYRUM && a->in_solo
            && _tangit(a, x, z, TACTUS_SCALAE))
        {
            h->transitus = HARENA_HYPOGEUM_TRANSITUS;
            _nuntiare(p, PUGNA_EVENTUS_VICTORIA, x, z);
        }
    }
}

vacuum
harena_hypogeum_viaticum (
    constans HarenaHypogeum* h,
             constans Pugna* pugna,
             HarenaViaticum* exitus)
{
    i32 k;

    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    exitus->profunditas = h->solum.profunditas
        + (h->exspectat ? I : ZEPHYRUM);
    exitus->athletarum   = pugna->athletarum;
    exitus->vita_addita  = h->vita_addita;
    exitus->amuleta      = h->amuleta;
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        exitus->vita[k] = pugna->athletae[k].vita > ZEPHYRUM
            ? pugna->athletae[k].vita : ZEPHYRUM;
    }
}

vacuum
harena_hypogeum_in_cubiculo (
    HarenaHypogeum* h,
             Pugna* pugna,
               s32  cubiculum)
{
    f32 medium_x;
    f32 medium_z;
    s32 j;
    i32 k;

    /* arena ostium proprium non habet: per trochleam intratur; aula
     * magna per ostium suum primum */
    si (_in_aula(h, cubiculum))
    {
        cubiculum = h->solum.trochlea;
    }
    per (j = ZEPHYRUM; j < h->solum.ostiorum; j++)
    {
        constans HypogeumOstium* o = &h->solum.ostia[j];
                            f32  x = (f32)o->x - MEDIUM_X;
                            f32  z = (f32)o->z - MEDIUM_Z;
                            s32  intus;

        si (   o->amplum || (!_aula_eadem(h, o->a, cubiculum)
            && !_aula_eadem(h, o->b, cubiculum)))
        {
            perge;
        }
        intus = _aula_eadem(h, o->a, cubiculum) ? o->a : o->b;
        harena_hypogeum_medium(h, intus, &medium_x, &medium_z);
        per (k = ZEPHYRUM; k < pugna->athletarum; k++)
        {
            PugnaAthleta* a = &pugna->athletae[k];

            a->x = x + (medium_x - x) * 0.2f;
            a->z = z + (medium_z - z) * 0.2f;
            _tutum_ponere(h, pugna, k);
        }
        redde;
    }
}

b32
harena_hypogeum_ex_viatico (
             HarenaHypogeum* h,
                      Pugna* pugna,
        constans PugnaMores* mores,
     constans HypogeumMores* incolarum,
    constans HarenaViaticum* viaticum)
{
    i32 passus = pugna->passus;
    i32 k;

    si (!_solum_novum(h, pugna, mores, incolarum, h->semen, viaticum))
    {
        redde FALSUM;
    }
    /* tempus mundi continuum manet: ornatus eo utuntur */
    pugna->passus = passus;
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        s32 plena  = harena_hypogeum_vita(h, mores);
        s32 vita   = viaticum->vita[k] + HARENA_HYPOGEUM_REFECTIO;

        pugna->athletae[k].vita = vita > plena ? plena : vita;
    }
    redde VERUM;
}

interior vacuum
_descendere (
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum)
{
    HarenaViaticum v;

    harena_hypogeum_viaticum(h, pugna, &v);
    v.profunditas++;
    si (   h->alia_per > ZEPHYRUM
        && v.profunditas                            >= h->alia_prima
        && (v.profunditas - h->alia_prima) % (s32)h->alia_per
            == ZEPHYRUM
        && v.profunditas % HYPOGEUM_ARENAE_PERIODUS != ZEPHYRUM)
    {
        h->exspectat = VERUM;
        redde;
    }
    /* conatus deficere non solent: vide hypogeum.h */
    (vacuum)harena_hypogeum_ex_viatico(h, pugna, mores, incolarum, &v);
}


/* ==================================================
 * Cubicula addita, hiatus
 * ================================================== */

interior vacuum
_dicere (
    HarenaHypogeum* h,
     HarenaNuntius  nuntius)
{
    h->nuntius        = nuntius;
    h->nuntii_tempus  = HARENA_HYPOGEUM_NUNTIUS;
}

/* omnes stantes: @addita corda, plena si 0 */
interior vacuum
_sanare (
      HarenaHypogeum* h,
               Pugna* p,
 constans PugnaMores* m,
                 s32  addita)
{
    s32 plena = harena_hypogeum_vita(h, m);
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        PugnaAthleta* a = &p->athletae[k];

        si (a->actus != PUGNA_IACET)
        {
            a->vita = !addita || a->vita + addita > plena ? plena
                : a->vita + addita;
            _nuntiare(p, PUGNA_EVENTUS_SANAT, a->x, a->z);
        }
    }
}

interior b32
_custoditur (
    constans HarenaHypogeum* h,
             constans Pugna* p,
                        s32  cubiculum)
{
    s32 k;

    per (k = ZEPHYRUM; k < h->incolae.numerus; k++)
    {
        constans HypogeumIncola* n = &h->incolae.incolae[k];

        si (   n->cubiculum == cubiculum && !h->status[k].victa
            && !(n->duorum && p->athletarum < II))
        {
            redde VERUM;
        }
    }
    /* partitae incolae iam non sunt, sed vivunt */
    per (k = ZEPHYRUM; k < (s32)PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &p->creaturae[k];

        si (   c->adest && c->motus != PUGNA_MORITUR
            && harena_hypogeum_cubiculum(h, c->x, c->z, 0.0f)
                == cubiculum)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
harena_hypogeum_merces (
    constans HarenaHypogeum* h,
                        f32* x,
                        f32* y,
                        f32* z)
{
    HypogeumPars partes[HYPOGEUM_PARTES_MAXIMAE];
    HypogeumPars merces;
             s32 numerus;

    si (h->solum.saltus == HYPOGEUM_ABEST)
    {
        redde FALSUM;
    }
    numerus  = hypogeum_partes(&h->solum, h->solum.saltus, partes);
    merces   = partes[numerus - I];
    harena_hypogeum_medium(h, h->solum.saltus, x, z);
    *x += (f32)merces.x / (f32)HYPOGEUM_QUARTAE;
    *y = (f32)merces.summum / (f32)HYPOGEUM_QUARTAE;
    *z += (f32)merces.z / (f32)HYPOGEUM_QUARTAE;
    redde VERUM;
}

interior vacuum
_addita_curare (
         HarenaHypogeum* h,
                  Pugna* p,
    constans PugnaMores* m)
{
    f32 x;
    f32 y;
    f32 z;
    i32 k;
    i32 j;

    h->ad_sacellum  = FALSUM;
    h->custodes     = FALSUM;
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        constans PugnaAthleta* a = &p->athletae[k];

        si (h->solum.sacellum != HYPOGEUM_ABEST && !h->sacellum)
        {
            harena_hypogeum_medium(h, h->solum.sacellum, &x, &z);
            si (_tangit(a, x, z, TACTUS_ARAE))
            {
                b32 laesus = FALSUM;

                per (j = ZEPHYRUM; j < p->athletarum; j++)
                {
                    laesus = laesus || (p->athletae[j].vita
                        < harena_hypogeum_vita(h, m)
                        && p->athletae[j].actus != PUGNA_IACET);
                }
                h->ad_sacellum = !laesus;
                si (laesus)
                {
                    h->sacellum = VERUM;
                    _sanare(h, p, m, ZEPHYRUM);
                    _dicere(h, HARENA_NUNTIUS_SACELLUM);
                }
            }
        }
        si (h->solum.thesaurus != HYPOGEUM_ABEST && !h->thesaurus)
        {
            harena_hypogeum_medium(h, h->solum.thesaurus, &x, &z);
            si (_tangit(a, x, z, TACTUS_ARAE))
            {
                h->custodes = _custoditur(h, p, h->solum.thesaurus);
                si (!h->custodes)
                {
                    h->thesaurus = VERUM;
                    si (h->vita_addita < HARENA_HYPOGEUM_CORDA)
                    {
                        h->vita_addita++;
                    }
                    _sanare(h, p, m, I);
                    _dicere(h, HARENA_NUNTIUS_ARCA);
                }
            }
        }
        si (   !h->merces && harena_hypogeum_merces(h, &x, &y, &z)
            && a->y > y - 0.3f && a->y < y + 1.2f
            && _tangit(a, x, z, TACTUS_MERCEDIS))
        {
            h->merces = VERUM;
            si (h->amuleta < HARENA_HYPOGEUM_AMULETA)
            {
                h->amuleta++;
            }
            _nuntiare(p, PUGNA_EVENTUS_SANAT, x, z);
            _dicere(h, HARENA_NUNTIUS_AMULETUM);
        }
    }
}

/* qui in hiatum lapsus est redit, corde uno minus */
interior vacuum
_lapsos_curare (
         HarenaHypogeum* h,
                  Pugna* p,
    constans PugnaMores* m)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        PugnaAthleta* a = &p->athletae[k];
                 s32  vita;

        si (a->y > LAPSUS || harena_hypogeum_aquosum(h))
        {
            si (   a->in_solo && _sustinetur(h, a->x, a->y, a->z,
                TUTUM_LATUS))
            {
                _tutum_ponere(h, p, k);
            }
            perge;
        }
        vita = a->vita - I;
        si (a->actus != PUGNA_IACET)
        {
            pugna_athletam_erigere(p, m, k, TUTUM_LAPSI);
            _nuntiare(p, PUGNA_EVENTUS_LAEDITUR,
                h->tutus[k][COLLISIO_X],
                h->tutus[k][COLLISIO_Z]);
            a->vita = vita;
            si (vita <= ZEPHYRUM)
            {
                a->vita    = ZEPHYRUM;
                a->actus   = PUGNA_IACET;
                a->tempus  = 0.0f;
                _nuntiare(p, PUGNA_EVENTUS_CECIDIT,
                    h->tutus[k][COLLISIO_X], h->tutus[k][COLLISIO_Z]);
            }
        }
        a->x        = h->tutus[k][COLLISIO_X];
        a->y        = h->tutus[k][COLLISIO_Y];
        a->z        = h->tutus[k][COLLISIO_Z];
        a->vx       = 0.0f;
        a->vy       = 0.0f;
        a->vz       = 0.0f;
        a->in_solo  = VERUM;
        a->solum    = a->y;
    }
}

/* nemo iam stat: amuletum unum erigit */
interior vacuum
_amuleto_servare (
         HarenaHypogeum* h,
                  Pugna* p,
    constans PugnaMores* m)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        si (p->athletae[k].actus != PUGNA_IACET)
        {
            redde;
        }
    }
    si (h->amuleta < I)
    {
        redde;
    }
    h->amuleta--;
    p->exitus = PUGNA_PUGNATUR;
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        pugna_athletam_erigere(p, m, k, 2.0f * TUTUM_SURGENTIS);
        p->athletae[k].vita = VITA_SERVATI;
        _nuntiare(p, PUGNA_EVENTUS_SANAT, p->athletae[k].x,
            p->athletae[k].z);
    }
    _dicere(h, HARENA_NUNTIUS_SERVATUS);
}

/* custodes in arena iacent; vigilant dum lusor stans in aula est, et
 * aulam non relinquunt. Qui extra aulam sunt, eos non attingunt */
interior vacuum
_gigantem_curare (
         HarenaHypogeum* h,
                  Pugna* p,
    constans PugnaMores* m,
                    f32  dt)
{
    constans GigasMores* gm = harena_hypogeum_custodis_mores(h);
                    f32  tuti[PUGNA_ATHLETAE];
                    b32  intus[PUGNA_ATHLETAE];
                    b32  vigilat = FALSUM;
                    b32  dormiunt;
                    f32  a_x;
                    f32  a_z;
                    f32  t_x;
                    f32  t_z;
                    f32  minimum_x;
                    f32  maximum_x;
                    f32  minimum_z;
                    f32  maximum_z;
                    i32  truces;
                    i32  k;

    si (!_gigas_hic(h) || !harena_hypogeum_arenae_fines(h, &minimum_x,
        &maximum_x, &minimum_z, &maximum_z))
    {
        redde;
    }
    harena_hypogeum_medium(h, h->solum.arena, &a_x, &a_z);
    harena_hypogeum_medium(h, h->solum.trochlea, &t_x, &t_z);
    si (   gigantes_dormiunt(&h->gigantes)
        && h->gigas_athletarum != p->athletarum
        && gigantes_integri(&h->gigantes))
    {
        gigantes_tollere(&h->gigantes, p);  /* vita pro numero lusorum */
    }
    si (h->gigantes.numerus == ZEPHYRUM)
    {
        truces = harena_hypogeum_trucum(h->solum.profunditas);
        si (!gigantes_ponere(&h->gigantes, p, m, gm,
            gm->genus == GIGAS_TRUX ? truces : I, a_x, a_z,
            a_x == t_x ? 0.0f : (t_x > a_x ? 1.0f : -1.0f),
            a_x == t_x ? (t_z > a_z ? 1.0f : -1.0f) : 0.0f))
        {
            redde;
        }
        h->gigas_athletarum  = p->athletarum;
        gigantes_fines_ponere(&h->gigantes, minimum_x, maximum_x,
            minimum_z, maximum_z);
    }
    dormiunt = gigantes_dormiunt(&h->gigantes);
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        PugnaAthleta* a = &p->athletae[k];

        intus[k]  = _in_aula(h, harena_hypogeum_cubiculum(h, a->x,
            a->z, 0.0f));
        tuti[k]   = a->tutum;
        vigilat   = vigilat || (a->actus != PUGNA_IACET && _in_aula(h,
            harena_hypogeum_cubiculum(h, a->x, a->z, dormiunt
                ? INTRARE : 0.0f)));
        si (!intus[k])
        {
            a->tutum = 1.0f;
        }
    }
    gigantes_visum_ponere(&h->gigantes, vigilat ? 0.0f : 0.01f,
        vigilat ? 0.0f : 0.01f);
    gigantes_curare(&h->gigantes, p, m, gm, dt);
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        si (!intus[k])
        {
            p->athletae[k].tutum = tuti[k];
        }
    }
    per (k = ZEPHYRUM; k < h->gigantes.numerus; k++)
    {
        PugnaCreatura* c = &p->creaturae[h->gigantes.singuli[k].index];

        c->x = _cogere(c->x, minimum_x + GIGANTIS_MARGO,
            maximum_x - GIGANTIS_MARGO);
        c->z = _cogere(c->z, minimum_z + GIGANTIS_MARGO,
            maximum_z - GIGANTIS_MARGO);
    }
    si (gigantes_victi(&h->gigantes) && !h->gigas_victus)
    {
        h->gigas_victus = VERUM;
        _dicere(h, HARENA_NUNTIUS_GIGAS);
    }
}


/* ==================================================
 * Duo
 * ================================================== */

vacuum
harena_hypogeum_socium_ponere (
         HarenaHypogeum* h,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    b32  adest)
{
    hic_manens constans f32 LOCI[IV][II] = {
        { 1.2f, 0.0f }, { -1.2f, 0.0f }, { 0.0f, 1.2f }, { 0.0f, -1.2f }
    };
    constans PugnaAthleta* primus  = &pugna->athletae[ZEPHYRUM];
             PugnaAthleta* a       = &pugna->athletae[I];
                      f32  y       = primus->y;
                      s32  j;
                      i32  k;

    si (adest == (pugna->athletarum > I))
    {
        redde;
    }
    h->levatio = 0.0f;
    si (!adest)
    {
        pugna->athletarum   = I;
        h->cubiculum_socii  = HARENA_HYPOGEUM_NULLUM;
        redde;
    }
    pugna->athletarum   = II;
    h->cubiculum_socii  = h->cubiculum;
    *a                  = *primus;
    si (primus->actus != PUGNA_IACET)
    {
        memset(a, ZEPHYRUM, magnitudo(*a));
        a->x        = primus->x;
        a->y        = y;
        a->z        = primus->z;
        a->ante_x   = primus->ante_x;
        a->ante_z   = primus->ante_z;
        a->in_solo  = primus->in_solo;
        a->solum    = primus->solum;
        a->portata  = primus->portata;
        a->meta     = PUGNA_NEMO;
        pugna_athletam_erigere(pugna, mores, I, TUTUM_SURGENTIS);
        a->vita = harena_hypogeum_vita(h, mores);
        per (k = ZEPHYRUM; k < IV; k++)
        {
            f32 x = primus->x + LOCI[k][ZEPHYRUM];
            f32 z = primus->z + LOCI[k][I];

            si (_locus_liber(h, x, z))
            {
                a->x = x;
                a->z = z;
                frange;
            }
        }
    }
    _tutum_ponere(h, pugna, I);
    /* incolae duorum in cubiculis iam visis non subito nascuntur */
    per (j = ZEPHYRUM; j < h->incolae.numerus; j++)
    {
        si (   h->incolae.incolae[j].duorum
            && h->visa[h->incolae.incolae[j].cubiculum])
        {
            h->status[j].victa = VERUM;
        }
    }
}

/* stans iuxta iacentem eum levat */
interior vacuum
_levare (
         HarenaHypogeum* h,
                  Pugna* p,
    constans PugnaMores* m,
                    f32  dt)
{
    i32 iacens = p->athletae[ZEPHYRUM].actus == PUGNA_IACET ? ZEPHYRUM
        : I;
    PugnaAthleta* a = &p->athletae[iacens];

    si (   p->athletarum < II || p->exitus != PUGNA_PUGNATUR
        || a->actus != PUGNA_IACET || !_tangit(&p->athletae[I - iacens],
            a->x, a->z, TACTUS_IACENTIS))
    {
        h->levatio = 0.0f;
        redde;
    }
    h->levatio += dt;
    si (h->levatio >= HARENA_HYPOGEUM_LEVATIO)
    {
        h->levatio = 0.0f;
        pugna_athletam_erigere(p, m, iacens, TUTUM_SURGENTIS);
        a->vita = VITA_LEVATI;
        _nuntiare(p, PUGNA_EVENTUS_SANAT, a->x, a->z);
    }
}

/* qui ab altero abit ultra DISTANTIAM sistitur; per orbem ire licet */
interior vacuum
_coniungere (
                    Pugna* p,
    constans PugnaAthleta* priores)
{
    PugnaAthleta* a = &p->athletae[ZEPHYRUM];
    PugnaAthleta* b = &p->athletae[I];
             f32  x = b->x - a->x;
             f32  z = b->z - a->z;
             f32  d = (f32)sqrt((f64)(x * x + z * z));
             i32  k;

    si (p->athletarum < II || d <= HARENA_HYPOGEUM_DISTANTIA)
    {
        redde;
    }
    x /= d;
    z /= d;
    per (k = ZEPHYRUM; k < II; k++)
    {
        PugnaAthleta* c = &p->athletae[k];
                 f32  s = k ? 1.0f : -1.0f;
                 f32  foras = ((c->x - priores[k].x) * x
                     + (c->z - priores[k].z) * z) * s;

        si (foras > 0.0f)
        {
            c->x -= x * foras * s;
            c->z -= z * foras * s;
        }
    }
}

b32
harena_hypogeum_linea_patet (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z,
                        f32  ad_x,
                        f32  ad_z)
{
    f32 d_x   = ad_x - x;
    f32 d_z   = ad_z - z;
    i32 pars  = (i32)(sqrt((f64)(d_x * d_x + d_z * d_z)) * 5.0) + I;
    i32 j;
    i32 k;

    per (k = ZEPHYRUM; k < h->capsarum; k++)
    {
        constans CollisioCapsa* c = &h->capsae[k];

        si (c->maximum[COLLISIO_Y] < DOLII_SUMMUM + 0.6f)
        {
            perge;
        }
        per (j = I; j < pars; j++)
        {
            f32 t    = (f32)j / (f32)pars;
            f32 p_x  = x + d_x * t;
            f32 p_z  = z + d_z * t;

            si (   p_x > c->minimum[COLLISIO_X]
                && p_x < c->maximum[COLLISIO_X]
                && p_z > c->minimum[COLLISIO_Z]
                && p_z < c->maximum[COLLISIO_Z])
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

interior vacuum
_accendere (
    HarenaDolium* d,
           Pugna* p,
             s32  mora)
{
    si (d->status == HARENA_DOLIUM_STAT)
    {
        d->status  = HARENA_DOLIUM_ARDET;
        d->mora    = mora;
        _nuntiare(p, PUGNA_EVENTUS_ADMONET, d->x, d->z);
    }
    /* quod iam ardet celerius explodit, numquam tardius */
    alioquin si (d->status == HARENA_DOLIUM_ARDET && d->mora > mora)
    {
        d->mora = mora;
    }
}

/* ictus athletae hoc gradu lati, ut _ictum_ferre in pugna.c */
interior b32
_ictu_tangitur (
    constans HarenaDolium* d,
    constans PugnaAthleta* a,
      constans PugnaMores* m)
{
    f32 angulus  = pugna_ictus_angulus(m, a);
    f32 x        = d->x - a->x;
    f32 z        = d->z - a->z;
    f32 l        = (f32)sqrt((f64)(x * x + z * z));

    redde a->y < DOLII_SUMMUM + 0.6f && a->y > -1.0f
        && l < pugna_ictus_distantia(m, a) + DOLII_LATUS
        && (l < DOLII_IUXTA || angulus >= 180.0f
        || x * a->ante_x + z * a->ante_z
            >= l * (f32)cos((f64)(angulus * 0.01745329252f)));
}

interior vacuum
_explodere (
                   HarenaHypogeum* h,
                            Pugna* p,
              constans PugnaMores* m,
           constans HypogeumMores* n,
     constans HarenaDoliiExplosio* e)
{
    i32 k;

    si (p->eventuum < PUGNA_EVENTUS)
    {
        _nuntiare(p, PUGNA_EVENTUS_EXPLODIT, e->x, e->z);
        p->eventus[p->eventuum - I].vis = h->dolii_radius;
    }
    per (k = ZEPHYRUM; k < e->tactorum; k++)
    {
        constans ExplosioTactus* t = harena_dolia_tactus(
            h->corpora_doliorum, e->primus + k);
                            s32 damnum = t->athleta
                                ? n->dolii_damnum_athletae
                                : n->dolii_damnum;

        si (damnum <= ZEPHYRUM)
        {
            perge;
        }
        /* sursum: qui tangitur saltem I patitur */
        damnum = (s32)ceil((f64)((f32)damnum * t->vis - 0.001f));
        (vacuum)explosio_ferre(p, m, t, damnum < I ? I : damnum,
            DOLII_IMPULSUS * t->vis);
    }
}

/* cellae circa locum: dolium motum viam mutat */
interior vacuum
_cellas_circa (
    HarenaHypogeum* h,
               f32  x,
               f32  z)
{
    s32 c_x = (s32)floor((f64)(x + MEDIUM_X));
    s32 c_z = (s32)floor((f64)(z + MEDIUM_Z));
    s32 j;
    s32 k;

    per (j = c_z - II; j <= c_z + II; j++)
    {
        per (k = c_x - II; k <= c_x + II; k++)
        {
            si (   j >= ZEPHYRUM && j < CELLAE_Z && k >= ZEPHYRUM
                && k < CELLAE_X)
            {
                h->cellae[j * CELLAE_X + k] = (i8)_locus_liber(h,
                    (f32)k + 0.5f - MEDIUM_X, (f32)j + 0.5f - MEDIUM_Z);
            }
        }
    }
}

/* mora, vis, catena: harena_dolia.h; hic pugna et cellae sequuntur */
interior vacuum
_ignes_curare (
           HarenaHypogeum* h,
                    Pugna* p,
      constans PugnaMores* m,
   constans HypogeumMores* n)
{
    HarenaDolium priora[HARENA_HYPOGEUM_DOLIA];
             i32 quot;
             i32 k;

    memcpy(priora, h->dolia, magnitudo(priora));
    quot = harena_dolia_gradi(h->corpora_doliorum, h->dolia,
        h->doliorum, h->capsae, h->dolii_radius, DOLII_CATENA, p);
    per (k = ZEPHYRUM; k < quot; k++)
    {
        _explodere(h, p, m, n, harena_dolia_explosio(
            h->corpora_doliorum, k));
    }
    per (k = ZEPHYRUM; k < h->doliorum; k++)
    {
        constans HarenaDolium* d = &h->dolia[k];

        si (   d->status        == HARENA_DOLIUM_ABEST
            && priora[k].status != HARENA_DOLIUM_ABEST)
        {
            _capsam_tollere(h, d->capsa);
        }
        alioquin si (d->x != priora[k].x || d->z != priora[k].z)
        {
            _cellas_circa(h, priora[k].x, priora[k].z);
            _cellas_circa(h, d->x, d->z);
        }
        si (   d->status        == HARENA_DOLIUM_ARDET
            && priora[k].status == HARENA_DOLIUM_STAT)
        {
            _nuntiare(p, PUGNA_EVENTUS_ADMONET, d->x, d->z);
        }
    }
}

interior vacuum
_dolia_curare (
           HarenaHypogeum* h,
                    Pugna* p,
      constans PugnaMores* m,
   constans HypogeumMores* n,
    constans PugnaAthleta* priores)
{
    i32 eventuum = p->eventuum;
    i32 j;
    i32 k;

    h->dolii_radius = (f32)n->dolii_radius / (f32)HYPOGEUM_QUARTAE;
    si (!h->corpora_doliorum)
    {
        redde;
    }
    _ignes_curare(h, p, m, n);
    per (j = ZEPHYRUM; j < h->doliorum; j++)
    {
        HarenaDolium* d = &h->dolia[j];

        si (d->status != HARENA_DOLIUM_STAT)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < p->athletarum; k++)
        {
            constans PugnaAthleta* a      = &p->athletae[k];
            constans PugnaAthleta* prior  = &priores[k];

            si (   a->actus == PUGNA_FERIT && a->percussit
                && !(prior->actus == PUGNA_FERIT && prior->percussit
                    && prior->ictus == a->ictus)
                && _ictu_tangitur(d, a, m))
            {
                _accendere(d, p, n->dolii_mora);
            }
        }
        /* impressiones solae quas pugna hoc gradu dedit */
        per (k = ZEPHYRUM; k < eventuum; k++)
        {
            constans PugnaEventus* e = &p->eventus[k];
                              f32  x = e->x - d->x;
                              f32  z = e->z - d->z;
                              f32  r = DOLII_LATUS;

            si (e->genus != PUGNA_EVENTUS_IMPRIMIT)
            {
                perge;
            }
            r += pugna_impressionis_distantia(m,
                &p->athletae[e->index]);
            si (x * x + z * z < r * r)
            {
                _accendere(d, p, n->dolii_mora);
            }
        }
    }
}

b32
harena_hypogeum_dolia_dare (
    HarenaHypogeum* h,
       HarenaDolia* corpora)
{
    h->corpora_doliorum = corpora;
    redde _dolia_struere(h);
}

vacuum
harena_hypogeum_dolium_demittere (
    HarenaHypogeum* h,
               i32  index)
{
    harena_dolia_demittere(h->corpora_doliorum, h->dolia, index);
    _capsam_tollere(h, h->dolia[index].capsa);
}

b32
harena_hypogeum_dolium_reponere (
           HarenaHypogeum* h,
                      i32  index,
    constans CorporaSitus* situs)
{
    b32 bene = harena_dolia_reponere(h->corpora_doliorum, h->dolia,
        index, h->capsae, situs);

    _cellas_circa(h, h->dolia[index].x, h->dolia[index].z);
    redde bene;
}

vacuum
harena_hypogeum_dolia_accendere (
            HarenaHypogeum* h,
                     Pugna* pugna,
    constans HypogeumMores* incolarum,
                       f32  x,
                       f32  z,
                       f32  radius)
{
    f32 r = radius + DOLII_LATUS;
    i32 j;

    per (j = ZEPHYRUM; h->corpora_doliorum && j < h->doliorum; j++)
    {
        HarenaDolium* d    = &h->dolia[j];
                 f32  d_x  = d->x - x;
                 f32  d_z  = d->z - z;

        si (   d->status == HARENA_DOLIUM_STAT
            && d_x * d_x + d_z * d_z < r * r)
        {
            _accendere(d, pugna, incolarum->dolii_mora);
        }
    }
}

/* natans lente it, nec ferit nec fugit */
interior vacuum
_natantium_velle (
    constans HarenaHypogeum* h,
             constans Pugna* p,
     constans PugnaVoluntas* datae,
              PugnaVoluntas* voluntates)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        voluntates[k] = datae[k];
        si (   harena_hypogeum_aquosum(h)
            && p->athletae[k].y < ORA_LIMEN)
        {
            voluntates[k].x      *= NATANDI_PARS;
            voluntates[k].z      *= NATANDI_PARS;
            voluntates[k].ictus  = FALSUM;
            voluntates[k].fuga   = FALSUM;
        }
    }
}

interior vacuum
_natantes_notare (
    constans HarenaHypogeum* h,
                      Pugna* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        PugnaAthleta* a = &p->athletae[k];

        a->natat = harena_hypogeum_aquosum(h)
            && a->y < ORA_LIMEN;
        si (a->natat)
        {
            a->solum  = HARENA_HYPOGEUM_NATANS;
            /* ferire non potest: nec feritur */
            a->tutum  = a->tutum > TUTUM_NATANTIS ? a->tutum
                : TUTUM_NATANTIS;
        }
    }
}

vacuum
harena_hypogeum_gradi (
            HarenaHypogeum* h,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans HypogeumMores* incolarum,
    constans PugnaVoluntas* voluntates,
                       f32  dt)
{
       PugnaMores hic;
     PugnaAthleta priores[PUGNA_ATHLETAE];
    PugnaVoluntas hae[PUGNA_ATHLETAE];

    _terram_iungere(h, pugna);
    si (h->exspectat)
    {
        pugna->eventuum = ZEPHYRUM;
        redde;
    }
    si (h->transitus > ZEPHYRUM)
    {
        /* descendentes nihil laedit */
        pugna->eventuum = ZEPHYRUM;
        pugna->passus++;
        h->transitus--;
        si (h->transitus == ZEPHYRUM)
        {
            _descendere(h, pugna, mores, incolarum);
        }
        redde;
    }
    pugna->undae_mora  = SINE_UNDIS;
    hic                = _mores_aucti(h, mores);
    /* in conclavi ultima fugit; hic saepe sola in cubiculo est */
    hic.spora_timida   = FALSUM;
    _incolas_curare(h, pugna, &hic);
    memcpy(priores, pugna->athletae, magnitudo(priores));
    _natantium_velle(h, pugna, voluntates, hae);
    pugna_gradi(pugna, &hic, hae, dt);
    _natantes_notare(h, pugna);
    _dolia_curare(h, pugna, &hic, incolarum, priores);
    _gigantem_curare(h, pugna, &hic, dt);
    _coniungere(pugna, priores);
    _lapsos_curare(h, pugna, mores);
    _levare(h, pugna, mores, dt);
    _amuleto_servare(h, pugna, mores);
    si (h->porta)
    {
        h->portae_tempus += dt;
    }
    si (h->trochlea)
    {
        h->trochleae_tempus += dt;
    }
    h->nuntii_tempus = h->nuntii_tempus > dt ? h->nuntii_tempus - dt
        : 0.0f;
    _res_curare(h, pugna);
    _addita_curare(h, pugna, mores);
}


/* ==================================================
 * Automaton
 * ================================================== */

interior s32
_cella (
    f32 x,
    f32 medium,
    s32 numerus)
{
    s32 k = (s32)floor((f64)(x + medium));

    redde k < ZEPHYRUM ? ZEPHYRUM : (k >= numerus ? numerus - I : k);
}

/* cella proxima in via brevissima ab (x, z) ad metam; FALSUM: nulla via
 * aut iam ibi */
interior b32
_via (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z,
                        f32  metae_x,
                        f32  metae_z,
                        f32* per_x,
                        f32* per_z)
{
    hic_manens constans s32 VICINAE[IV] = {
        I, -I, CELLAE_X, -CELLAE_X
    };
    s16 ex[CELLAE];               /* 0: nondum; aliter cella + I */
    s16 agmen[CELLAE];
    s32 caput = ZEPHYRUM;
    s32 cauda = ZEPHYRUM;
    s32 hinc     = _cella(z, MEDIUM_Z, CELLAE_Z) * CELLAE_X
        + _cella(x, MEDIUM_X, CELLAE_X);
    s32 illuc    = _cella(metae_z, MEDIUM_Z, CELLAE_Z) * CELLAE_X
        + _cella(metae_x, MEDIUM_X, CELLAE_X);
    s32 k;

    si (hinc == illuc)
    {
        redde FALSUM;
    }
    memset(ex, ZEPHYRUM, magnitudo(ex));
    /* a meta: ita 'ex' ipsum gradum proximum dicit */
    ex[illuc]       = (s16)(illuc + I);
    agmen[cauda++]  = (s16)illuc;
    dum (caput < cauda)
    {
        s32 c = agmen[caput++];

        si (c == hinc)
        {
            s32 proxima = ex[c] - I;

            *per_x = (f32)(proxima % CELLAE_X) + 0.5f - MEDIUM_X;
            *per_z = (f32)(proxima / CELLAE_X) + 0.5f - MEDIUM_Z;
            redde VERUM;
        }
        per (k = ZEPHYRUM; k < IV; k++)
        {
            s32 n = c + VICINAE[k];

            si (   n < ZEPHYRUM || n >= CELLAE
                || (k == ZEPHYRUM && n % CELLAE_X == ZEPHYRUM)
                || (k == I && c % CELLAE_X == ZEPHYRUM)
                || ex[n] || (n != hinc && !h->cellae[n]))
            {
                perge;
            }
            ex[n]           = (s16)(c + I);
            agmen[cauda++]  = (s16)n;
        }
    }
    redde FALSUM;
}

interior vacuum
_meta (
    constans HarenaHypogeum* h,
                        f32* x,
                        f32* z)
{
    si (!h->clavis)
    {
        harena_hypogeum_medium(h, h->solum.clavis, x, z);
        redde;
    }
    si (!h->porta)
    {
        /* iuxta portam, in vestibulo */
        constans HypogeumOstium* o = &h->solum.ostia[h->solum.porta];
                            f32  medium_x;
                            f32  medium_z;

        harena_hypogeum_medium(h, h->solum.vestibulum, &medium_x,
            &medium_z);
        *x = (f32)o->x - MEDIUM_X;
        *z = (f32)o->z - MEDIUM_Z;
        *x += (medium_x - *x) * 0.25f;
        *z += (medium_z - *z) * 0.25f;
        redde;
    }
    harena_hypogeum_medium(h, h->trochlea ? h->solum.demersum
        : h->solum.trochlea, x, z);
}

/* hostis proximus post rem altam (rudera, columnam) latet? Tum circum
 * eam eundum est, ad (x, z): recta uterque haereret */
interior b32
_hostis_obtectus (
    constans HarenaHypogeum* h,
             constans Pugna* p,
      constans PugnaAthleta* a,
                        f32* x,
                        f32* z)
{
    f32 minimum = 1.0e9f;
    f32 d_x;
    f32 d_z;
    f32 l;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &p->creaturae[k];
                           f32  d = (c->x - a->x) * (c->x - a->x)
                               + (c->z - a->z) * (c->z - a->z);

        si (c->adest && c->motus != PUGNA_MORITUR && d < minimum)
        {
            minimum  = d;
            *x       = c->x;
            *z       = c->z;
        }
    }
    si (minimum >= 1.0e9f)
    {
        redde FALSUM;
    }
    /* latera ambo corporis, ne angulus haereat */
    d_x  = -(*z - a->z);
    d_z  = *x - a->x;
    l    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    l    = l > 0.001f ? AUTOMATI_RADIUS / l : 0.0f;
    d_x  *= l;
    d_z  *= l;
    redde !harena_hypogeum_linea_patet(h, a->x + d_x, a->z + d_z,
            *x + d_x, *z + d_z)
        || !harena_hypogeum_linea_patet(h, a->x - d_x, a->z - d_z,
            *x - d_x, *z - d_z);
}

/* cella libera proxima cubiculi eiusdem: quo natans exeat */
interior b32
_ripa (
    constans HarenaHypogeum* h,
                        s32  cubiculum,
                        f32  x,
                        f32  z,
                        f32* ripae_x,
                        f32* ripae_z)
{
    f32 minimum = 1.0e9f;
    s32 k;

    per (k = ZEPHYRUM; k < CELLAE; k++)
    {
        f32 c_x  = (f32)(k % CELLAE_X) + 0.5f - MEDIUM_X;
        f32 c_z  = (f32)(k / CELLAE_X) + 0.5f - MEDIUM_Z;
        f32 d    = (c_x - x) * (c_x - x) + (c_z - z) * (c_z - z);

        si (   h->cellae[k] && d < minimum
            && harena_hypogeum_cubiculum(h, c_x, c_z, 0.0f)
                == cubiculum)
        {
            minimum   = d;
            *ripae_x  = c_x;
            *ripae_z  = c_z;
        }
    }
    redde minimum < 1.0e9f;
}

PugnaVoluntas
harena_hypogeum_automaton (
    constans HarenaHypogeum* h,
             constans Pugna* pugna,
                        i32  athleta)
{
    constans PugnaAthleta* a    = &pugna->athletae[athleta];
                    Pugna  hic  = *pugna;
                      s32  c    = harena_hypogeum_cubiculum(h, a->x,
                          a->z, 0.0f);
            PugnaVoluntas v;
                      f32 x;
                      f32 z;
                      f32 l;
                      i32 k;
                      b32 hostes = FALSUM;

    si (a->natat && _ripa(h, c, a->x, a->z, &x, &z))
    {
        memset(&v, ZEPHYRUM, magnitudo(v));
        x    -= a->x;
        z    -= a->z;
        l    = (f32)sqrt((f64)(x * x + z * z)) + 0.001f;
        v.x  = x / l;
        v.z  = z / l;
        redde v;
    }
    /* solae vigiles cubiculi eiusdem */
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        PugnaCreatura* b = &hic.creaturae[k];

        si (b->adest)
        {
            s32 illic = harena_hypogeum_cubiculum(h, b->x, b->z, 0.0f);

            b->adest = !b->dormit && !b->aliena && (illic == c
                || (illic != HARENA_HYPOGEUM_NULLUM
                && c != HARENA_HYPOGEUM_NULLUM
                && h->solum.cubicula[c].magnum
                && h->solum.cubicula[illic].magnum));
        }
        hostes = hostes || (b->adest && b->motus != PUGNA_MORITUR);
    }
    si (   h->gigantes.numerus > ZEPHYRUM && !h->gigas_victus
        && !gigantes_dormiunt(&h->gigantes) && _in_aula(h, c))
    {
        redde gigantes_automaton(&h->gigantes, pugna,
            harena_hypogeum_custodis_mores(h), athleta);
    }
    si (hostes && !_hostis_obtectus(h, &hic, a, &x, &z))
    {
        redde pugna_automaton_voluntas(&hic, athleta);
    }
    memset(&v, ZEPHYRUM, magnitudo(v));
    si (!hostes)
    {
        _meta(h, &x, &z);
    }
    si (   !hostes && pugna->athletarum > I
        && pugna->athletae[I - athleta].actus == PUGNA_IACET)
    {
        /* socium levat */
        x = pugna->athletae[I - athleta].x;
        z = pugna->athletae[I - athleta].z;
        l = (x - a->x) * (x - a->x) + (z - a->z) * (z - a->z);
        si (l < 0.7f)
        {
            redde v;
        }
    }
    (vacuum)_via(h, a->x, a->z, x, z, &x, &z);
    x -= a->x;
    z -= a->z;
    l = (f32)sqrt((f64)(x * x + z * z));
    si (l > 0.05f)
    {
        f32 pars = 1.0f;

        si (a->cursus_auctus > 0.0f)
        {
            /* velox prope metam lentius it, ne semper transiliat */
            pars = (1.0f + l) / (1.0f + a->cursus_auctus);
            pars = pars > 1.0f ? 1.0f : pars;
        }
        v.x = x / l * pars;
        v.z = z / l * pars;
    }
    redde v;
}
