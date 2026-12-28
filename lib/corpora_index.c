/*
 * corpora_index.c - arbor capsarum corporum rigidorum (vide
 * corpora_index.h)
 *
 * Arbor bina: folium capsam latam et signum tenet, nodus interior
 * capsam quae duos filios continet. Insertio eo descendit ubi area
 * minime crescit. In reditu ad radicem quisque avus nepotem cum
 * patruo mutat si area sic minuitur: arbor sine altitudinibus
 * numerandis compacta manet.
 *
 * PERAMBULATIO SINE ACERVO: per indices parentum itur, ergo altitudo
 * arboris nullum finem habet et nulla memoria adhibetur.
 */

#include "corpora_index.h"

#include <math.h>
#include <string.h>

#define NULLUS             (-I)
#define FINITUM_MAXIMUM    1.0e12

/* nodus liber: parens = liber proximus, filii[I] = LIBER */
#define LIBER              (-II)

nomen structura {
    CorporaCapsa capsa;
             s32 parens;
             s32 filii[II];    /* folium: NULLUS uterque */
             i32 signum;
} Nodus;

/* nodi statim post caput iacent, in eodem frusto */
structura CorporaIndex {
    s32 radix;
    s32 liberi;        /* primus nodorum liberorum */
    i32 nodorum;       /* loci omnes: 2 * capacitas - 1 */
    i32 foliorum;      /* nunc */
    i32 capacitas;
    f32 margo;
};


/* ========================================================================
 * CAPSAE
 * ======================================================================== */

interior Nodus*
_nodi (
    CorporaIndex* index)
{
    redde (Nodus*)(vacuum*)(index + I);
}

interior constans Nodus*
_nodi_legendi (
    constans CorporaIndex* index)
{
    redde (constans Nodus*)(constans vacuum*)(index + I);
}

interior CorporaCapsa
_unio_capsarum (
    CorporaCapsa a,
    CorporaCapsa b)
{
    a.imum.x    = b.imum.x < a.imum.x ? b.imum.x : a.imum.x;
    a.imum.y    = b.imum.y < a.imum.y ? b.imum.y : a.imum.y;
    a.imum.z    = b.imum.z < a.imum.z ? b.imum.z : a.imum.z;
    a.summum.x  = b.summum.x > a.summum.x ? b.summum.x : a.summum.x;
    a.summum.y  = b.summum.y > a.summum.y ? b.summum.y : a.summum.y;
    a.summum.z  = b.summum.z > a.summum.z ? b.summum.z : a.summum.z;
    redde a;
}

/* dimidium superficiei */
interior f32
_area (
    CorporaCapsa c)
{
    f32 x = c.summum.x - c.imum.x;
    f32 y = c.summum.y - c.imum.y;
    f32 z = c.summum.z - c.imum.z;

    redde x * y + y * z + z * x;
}

interior b32
_tangunt (
    constans CorporaCapsa* a,
    constans CorporaCapsa* b)
{
    redde a->imum.x <= b->summum.x && b->imum.x <= a->summum.x
        && a->imum.y <= b->summum.y && b->imum.y <= a->summum.y
        && a->imum.z <= b->summum.z && b->imum.z <= a->summum.z;
}

interior b32
_continet (
    constans CorporaCapsa* magna,
    constans CorporaCapsa* parva)
{
    redde magna->imum.x <= parva->imum.x
        && magna->imum.y <= parva->imum.y
        && magna->imum.z <= parva->imum.z
        && magna->summum.x >= parva->summum.x
        && magna->summum.y >= parva->summum.y
        && magna->summum.z >= parva->summum.z;
}

interior b32
_capsa_valida (
    constans CorporaCapsa* c)
{
    redde fabs((f64)c->imum.x) <= FINITUM_MAXIMUM
        && fabs((f64)c->imum.y) <= FINITUM_MAXIMUM
        && fabs((f64)c->imum.z) <= FINITUM_MAXIMUM
        && fabs((f64)c->summum.x) <= FINITUM_MAXIMUM
        && fabs((f64)c->summum.y) <= FINITUM_MAXIMUM
        && fabs((f64)c->summum.z) <= FINITUM_MAXIMUM
        && c->imum.x <= c->summum.x
        && c->imum.y <= c->summum.y
        && c->imum.z <= c->summum.z;
}

interior CorporaCapsa
_capsa_lata (
          CorporaCapsa c,
                   f32 margo,
    StereometriaVector motus)
{
    c.imum.x    = c.imum.x - margo + (motus.x < 0.0f ? motus.x : 0.0f);
    c.imum.y    = c.imum.y - margo + (motus.y < 0.0f ? motus.y : 0.0f);
    c.imum.z    = c.imum.z - margo + (motus.z < 0.0f ? motus.z : 0.0f);
    c.summum.x  = c.summum.x + margo + (motus.x > 0.0f ? motus.x
        : 0.0f);
    c.summum.y  = c.summum.y + margo + (motus.y > 0.0f ? motus.y
        : 0.0f);
    c.summum.z  = c.summum.z + margo + (motus.z > 0.0f ? motus.z
        : 0.0f);
    redde c;
}


/* ========================================================================
 * ARBOR
 * ======================================================================== */

interior b32
_est_folium (
    constans CorporaIndex* index,
                      s32  folium)
{
    redde index && folium >= ZEPHYRUM && (i32)folium < index->nodorum
        && _nodi_legendi(index)[folium].filii[ZEPHYRUM] == NULLUS
        && _nodi_legendi(index)[folium].filii[I] == NULLUS;
}

interior s32
_nodum_sumere (
    CorporaIndex* index)
{
    Nodus* n;
      s32  i;

    i = index->liberi;
    si (i == NULLUS)
    {
        redde NULLUS;
    }
    n                   = &_nodi(index)[i];
    index->liberi       = n->parens;
    n->parens           = NULLUS;
    n->filii[ZEPHYRUM]  = NULLUS;
    n->filii[I]         = NULLUS;
    redde i;
}

interior vacuum
_nodum_liberare (
    CorporaIndex* index,
             s32  i)
{
    Nodus* n = &_nodi(index)[i];

    memset(n, ZEPHYRUM, magnitudo(*n));
    n->filii[ZEPHYRUM]  = LIBER;
    n->filii[I]         = LIBER;
    n->parens           = index->liberi;
    index->liberi       = i;
}

interior vacuum
_filium_mutare (
    Nodus* nodi,
      s32  parens,
      s32  vetus,
      s32  novus)
{
    si (nodi[parens].filii[ZEPHYRUM] == vetus)
    {
        nodi[parens].filii[ZEPHYRUM] = novus;
    }
    alioquin
    {
        nodi[parens].filii[I] = novus;
    }
    nodi[novus].parens = parens;
}

/* nepotem cum patruo mutare si area patris eius sic minuitur */
interior vacuum
_rotare (
    Nodus* nodi,
      s32  avus)
{
    f32 lucrum;
    s32 patruus;
    s32 nepos;
    s32 pater;
    i32 i;
    i32 k;

    lucrum   = 0.0f;
    patruus  = NULLUS;
    nepos    = NULLUS;
    pater    = NULLUS;
    per (i = ZEPHYRUM; i < II; i++)
    {
        s32 p = nodi[avus].filii[i];
        s32 u = nodi[avus].filii[I - i];

        si (nodi[p].filii[ZEPHYRUM] == NULLUS)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < II; k++)
        {
            s32 manens = nodi[p].filii[I - k];
            f32 minus;

            minus = _area(nodi[p].capsa) - _area(_unio_capsarum(
                nodi[u].capsa, nodi[manens].capsa));
            si (minus > lucrum)
            {
                lucrum   = minus;
                patruus  = u;
                pater    = p;
                nepos    = nodi[p].filii[k];
            }
        }
    }
    si (nepos == NULLUS)
    {
        redde;
    }
    _filium_mutare(nodi, avus, patruus, nepos);
    _filium_mutare(nodi, pater, nepos, patruus);
    nodi[pater].capsa = _unio_capsarum(
        nodi[nodi[pater].filii[ZEPHYRUM]].capsa,
        nodi[nodi[pater].filii[I]].capsa);
}

/* ab @i ad radicem capsas restituere */
interior vacuum
_sursum (
    CorporaIndex* index,
             s32  i)
{
    Nodus* nodi = _nodi(index);

    dum (i != NULLUS)
    {
        nodi[i].capsa = _unio_capsarum(
            nodi[nodi[i].filii[ZEPHYRUM]].capsa,
            nodi[nodi[i].filii[I]].capsa);
        _rotare(nodi, i);
        i = nodi[i].parens;
    }
}

interior vacuum
_folium_nectere (
    CorporaIndex* index,
             s32  folium)
{
           Nodus* nodi;
    CorporaCapsa  capsa;
             s32  frater;
             s32  novus;
             s32  parens;

    nodi  = _nodi(index);
    capsa = nodi[folium].capsa;
    si (index->radix == NULLUS)
    {
        index->radix         = folium;
        nodi[folium].parens  = NULLUS;
        redde;
    }
    frater = index->radix;
    dum (nodi[frater].filii[ZEPHYRUM] != NULLUS)
    {
        f32 hic;
        f32 hereditas;
        f32 pretia[II];
        i32 i;

        /* hic: novus nodus supra fratrem; infra: ampliatio quam omnes
         * superiores ferunt, et filii ipsius */
        hic        = _area(_unio_capsarum(nodi[frater].capsa, capsa));
        hereditas  = hic - _area(nodi[frater].capsa);
        per (i = ZEPHYRUM; i < II; i++)
        {
            constans Nodus* f = &nodi[nodi[frater].filii[i]];

            pretia[i] = hereditas + _area(_unio_capsarum(f->capsa,
                capsa));
            si (f->filii[ZEPHYRUM] != NULLUS)
            {
                pretia[i] -= _area(f->capsa);
            }
        }
        si (hic < pretia[ZEPHYRUM] && hic < pretia[I])
        {
            frange;
        }
        frater = nodi[frater].filii[pretia[I] < pretia[ZEPHYRUM] ? I
            : ZEPHYRUM];
    }
    parens  = nodi[frater].parens;
    novus   = _nodum_sumere(index);    /* 2n - 1 loci: semper adest */
    si (parens == NULLUS)
    {
        index->radix = novus;
    }
    alioquin
    {
        _filium_mutare(nodi, parens, frater, novus);
    }
    nodi[novus].filii[ZEPHYRUM]  = frater;
    nodi[novus].filii[I]         = folium;
    nodi[frater].parens          = novus;
    nodi[folium].parens          = novus;
    _sursum(index, novus);
}

interior vacuum
_folium_solvere (
    CorporaIndex* index,
             s32  folium)
{
    Nodus* nodi;
      s32  parens;
      s32  avus;
      s32  frater;

    nodi    = _nodi(index);
    parens  = nodi[folium].parens;
    si (parens == NULLUS)
    {
        index->radix = NULLUS;
        redde;
    }
    avus    = nodi[parens].parens;
    frater  = nodi[parens].filii[nodi[parens].filii[ZEPHYRUM] == folium
        ? I : ZEPHYRUM];
    si (avus == NULLUS)
    {
        index->radix         = frater;
        nodi[frater].parens  = NULLUS;
    }
    alioquin
    {
        _filium_mutare(nodi, avus, parens, frater);
    }
    _nodum_liberare(index, parens);
    nodi[folium].parens = NULLUS;
    _sursum(index, avus);
}

/* nodus proximus: @infra si filii visendi sunt */
interior s32
_proximus (
    constans Nodus* nodi,
               s32  i,
               b32  infra)
{
    si (infra && nodi[i].filii[ZEPHYRUM] != NULLUS)
    {
        redde nodi[i].filii[ZEPHYRUM];
    }
    dum (nodi[i].parens != NULLUS)
    {
        s32 parens = nodi[i].parens;

        si (nodi[parens].filii[ZEPHYRUM] == i)
        {
            redde nodi[parens].filii[I];
        }
        i = parens;
    }
    redde NULLUS;
}


/* ========================================================================
 * INTERFACIES
 * ======================================================================== */

memoriae_index
corpora_index_magnitudo (
    i32 foliorum)
{
    si (foliorum == ZEPHYRUM
        || foliorum > CORPORA_INDEX_CAPACITAS_MAXIMA)
    {
        redde ZEPHYRUM;
    }
    redde magnitudo(CorporaIndex) + magnitudo(Nodus)
        * ((memoriae_index)foliorum * II - I);
}

CorporaIndex*
corpora_index_creare (
    Piscina* piscina,
        i32  foliorum,
        f32  margo)
{
      CorporaIndex* index;
    memoriae_index  octeti;

    octeti = corpora_index_magnitudo(foliorum);
    si (!piscina || octeti == ZEPHYRUM || !(margo >= 0.0f)
        || !((f64)margo <= FINITUM_MAXIMUM))
    {
        redde NIHIL;
    }
    index = (CorporaIndex*)piscina_allocare(piscina, octeti);
    si (!index)
    {
        redde NIHIL;
    }
    memset(index, ZEPHYRUM, octeti);
    index->capacitas  = foliorum;
    index->nodorum    = foliorum * II - I;
    index->margo      = margo;
    corpora_index_vacare(index);
    redde index;
}

vacuum
corpora_index_vacare (
    CorporaIndex* index)
{
    i32 i;

    si (!index)
    {
        redde;
    }
    index->radix     = NULLUS;
    index->liberi    = NULLUS;
    index->foliorum  = ZEPHYRUM;
    per (i = index->nodorum; i > ZEPHYRUM; i--)
    {
        _nodum_liberare(index, (s32)(i - I));
    }
}

s32
corpora_index_inserere (
    CorporaIndex* index,
    CorporaCapsa  capsa,
             i32  signum)
{
    Nodus* n;
      s32  folium;

    si (!index || index->foliorum >= index->capacitas
        || !_capsa_valida(&capsa))
    {
        redde CORPORA_FOLIUM_NULLUM;
    }
    folium     = _nodum_sumere(index);
    n          = &_nodi(index)[folium];
    n->capsa   = _capsa_lata(capsa, index->margo,
        stereometria_vector(0.0f, 0.0f, 0.0f));
    n->signum  = signum;
    index->foliorum++;
    _folium_nectere(index, folium);
    redde folium;
}

b32
corpora_index_tollere (
    CorporaIndex* index,
             s32  folium)
{
    si (!_est_folium(index, folium))
    {
        redde FALSUM;
    }
    _folium_solvere(index, folium);
    _nodum_liberare(index, folium);
    index->foliorum--;
    redde VERUM;
}

b32
corpora_index_movere (
          CorporaIndex* index,
                   s32  folium,
          CorporaCapsa  capsa,
    StereometriaVector  motus)
{
           Nodus* n;
    CorporaCapsa  lata;

    si (!_est_folium(index, folium) || !_capsa_valida(&capsa))
    {
        redde FALSUM;
    }
    n = &_nodi(index)[folium];
    si (_continet(&n->capsa, &capsa))
    {
        redde FALSUM;
    }
    lata = _capsa_lata(capsa, index->margo, motus);
    si (!_capsa_valida(&lata))
    {
        redde FALSUM;
    }
    _folium_solvere(index, folium);
    n->capsa = lata;
    _folium_nectere(index, folium);
    redde VERUM;
}

CorporaCapsa
corpora_index_capsa (
    constans CorporaIndex* index,
                      s32  folium)
{
    CorporaCapsa capsa;

    si (_est_folium(index, folium))
    {
        redde _nodi_legendi(index)[folium].capsa;
    }
    memset(&capsa, ZEPHYRUM, magnitudo(capsa));
    redde capsa;
}

i32
corpora_index_numerus (
    constans CorporaIndex* index)
{
    redde index ? index->foliorum : ZEPHYRUM;
}

i32
corpora_index_altitudo (
    constans CorporaIndex* index)
{
    constans Nodus* nodi;
               i32  maxima;
               s32  i;

    maxima = ZEPHYRUM;
    si (!index)
    {
        redde ZEPHYRUM;
    }
    nodi = _nodi_legendi(index);
    per (i = index->radix; i != NULLUS; i = _proximus(nodi, i, VERUM))
    {
        i32 altitudo;
        s32 p;

        altitudo = ZEPHYRUM;
        per (p = nodi[i].parens; p != NULLUS; p = nodi[p].parens)
        {
            altitudo++;
        }
        maxima = altitudo > maxima ? altitudo : maxima;
    }
    redde maxima;
}

b32
corpora_index_sanus (
    constans CorporaIndex* index)
{
    constans Nodus* nodi;
               i32  folia;
               i32  visi;
               i32  liberi;
               s32  i;

    si (!index)
    {
        redde FALSUM;
    }
    nodi    = _nodi_legendi(index);
    folia   = ZEPHYRUM;
    visi    = ZEPHYRUM;
    liberi  = ZEPHYRUM;
    si (index->radix != NULLUS && nodi[index->radix].parens != NULLUS)
    {
        redde FALSUM;
    }
    per (i = index->radix; i != NULLUS; i = _proximus(nodi, i, VERUM))
    {
        CorporaCapsa capsa;

        si (++visi > index->nodorum)
        {
            redde FALSUM;
        }
        si (nodi[i].filii[ZEPHYRUM] == NULLUS)
        {
            folia++;
            perge;
        }
        si (nodi[nodi[i].filii[ZEPHYRUM]].parens != i
            || nodi[nodi[i].filii[I]].parens != i)
        {
            redde FALSUM;
        }
        capsa = _unio_capsarum(nodi[nodi[i].filii[ZEPHYRUM]].capsa,
            nodi[nodi[i].filii[I]].capsa);
        si (!_continet(&nodi[i].capsa, &capsa)
            || !_continet(&capsa, &nodi[i].capsa))
        {
            redde FALSUM;
        }
    }
    per (i = index->liberi; i != NULLUS; i = nodi[i].parens)
    {
        si (++liberi > index->nodorum
            || nodi[i].filii[ZEPHYRUM] != LIBER)
        {
            redde FALSUM;
        }
    }
    redde folia == index->foliorum && visi + liberi == index->nodorum;
}

i32
corpora_index_quaerere (
    constans CorporaIndex* index,
             CorporaCapsa  capsa,
                      i32* signa,
                      i32  capacitas)
{
    constans Nodus* nodi;
               i32  numerus;
               i32  scripta;
               s32  i;

    si (!index || (!signa && capacitas > ZEPHYRUM))
    {
        redde ZEPHYRUM;
    }
    nodi     = _nodi_legendi(index);
    numerus  = ZEPHYRUM;
    scripta  = ZEPHYRUM;
    i        = index->radix;
    dum (i != NULLUS)
    {
        b32 tangit;
        i32 k;

        tangit = _tangunt(&nodi[i].capsa, &capsa);
        si (tangit && nodi[i].filii[ZEPHYRUM] == NULLUS)
        {
            numerus++;
            /* in locum suum; maximum cadit si tabula plena */
            si (scripta < capacitas)
            {
                scripta++;
            }
            alioquin si (scripta == ZEPHYRUM
                || signa[scripta - I] < nodi[i].signum)
            {
                i = _proximus(nodi, i, FALSUM);
                perge;
            }
            per (k = scripta - I; k > ZEPHYRUM
                && signa[k - I] > nodi[i].signum; k--)
            {
                signa[k] = signa[k - I];
            }
            signa[k] = nodi[i].signum;
        }
        i = _proximus(nodi, i, tangit);
    }
    redde numerus;
}

/* segmentum cum capsa: @t introitus. Divisio per 0 vitatur: axis
 * immotus intra latera esse debet */
interior b32
_segmentum_capsam (
    constans CorporaCapsa* c,
       StereometriaVector  origo,
       StereometriaVector  directio,
                      f32* t)
{
    f32 imum[III];
    f32 summum[III];
    f32 o[III];
    f32 d[III];
    f32 initium;
    f32 finis;
    i32 i;

    imum[ZEPHYRUM]    = c->imum.x;
    imum[I]           = c->imum.y;
    imum[II]          = c->imum.z;
    summum[ZEPHYRUM]  = c->summum.x;
    summum[I]         = c->summum.y;
    summum[II]        = c->summum.z;
    o[ZEPHYRUM]       = origo.x;
    o[I]              = origo.y;
    o[II]             = origo.z;
    d[ZEPHYRUM]       = directio.x;
    d[I]              = directio.y;
    d[II]             = directio.z;
    initium           = 0.0f;
    finis             = 1.0f;
    per (i = ZEPHYRUM; i < III; i++)
    {
        f32 a;
        f32 b;

        si (d[i] > -1.0e-20f && d[i] < 1.0e-20f)
        {
            si (o[i] < imum[i] || o[i] > summum[i])
            {
                redde FALSUM;
            }
            perge;
        }
        a = (imum[i] - o[i]) / d[i];
        b = (summum[i] - o[i]) / d[i];
        si (a > b)
        {
            f32 c_a = a;

            a = b;
            b = c_a;
        }
        initium  = a > initium ? a : initium;
        finis    = b < finis ? b : finis;
        si (initium > finis)
        {
            redde FALSUM;
        }
    }
    *t = initium;
    redde VERUM;
}

/* (introitus, signum) ordine; tabula introituum NIHIL licet, ergo
 * introitus ex capsis iterum computatur cum opus est */
i32
corpora_index_radius (
    constans CorporaIndex* index,
       StereometriaVector  origo,
       StereometriaVector  directio,
                      i32* signa,
                      f32* introitus,
                      i32  capacitas)
{
    constans Nodus* nodi;
               f32  prior_t;
               i32  prior_signum;
               i32  numerus;
               i32  scripta;
               s32  i;

    si (!index || (!signa && capacitas > ZEPHYRUM))
    {
        redde ZEPHYRUM;
    }
    nodi          = _nodi_legendi(index);
    numerus       = ZEPHYRUM;
    prior_t       = -1.0f;
    prior_signum  = ZEPHYRUM;
    /* quoque circuitu proximum post prius: pauca exspectantur, et
     * nulla memoria extra tabulas vocantis opus est */
    per (scripta = ZEPHYRUM; ; scripta++)
    {
        f32 minimum;
        i32 signum;
        b32 inventum;

        minimum   = 2.0f;
        signum    = ZEPHYRUM;
        inventum  = FALSUM;
        i         = index->radix;
        dum (i != NULLUS)
        {
            f32 t;
            b32 tangit;

            tangit = _segmentum_capsam(&nodi[i].capsa, origo, directio,
                &t);
            si (tangit && nodi[i].filii[ZEPHYRUM] == NULLUS)
            {
                i32 s = nodi[i].signum;

                si (scripta == ZEPHYRUM)
                {
                    numerus++;
                }
                si ((scripta == ZEPHYRUM || t > prior_t
                    || (t >= prior_t && s > prior_signum))
                    && (!inventum || t < minimum
                    || (t <= minimum && s < signum)))
                {
                    minimum   = t;
                    signum    = s;
                    inventum  = VERUM;
                }
            }
            /* ramus post minimum iam inventum nihil propius habet */
            i = _proximus(nodi, i, tangit && (scripta == ZEPHYRUM
                || t <= minimum));
        }
        si (!inventum || scripta >= capacitas)
        {
            redde numerus;
        }
        signa[scripta] = signum;
        si (introitus)
        {
            introitus[scripta] = minimum;
        }
        prior_t       = minimum;
        prior_signum  = signum;
    }
}

interior b32
_par_prius (
    CorporaPar a,
    CorporaPar b)
{
    redde a.minor < b.minor
        || (a.minor == b.minor && a.maior < b.maior);
}

/* ordinatio per acervum: in loco, sine recursione */
interior vacuum
_paria_ordinare (
    CorporaPar* p,
           i32  n)
{
    i32 initium;
    i32 finis;

    si (n < II)
    {
        redde;
    }
    initium  = n / II;
    finis    = n;
    per (;;)
    {
        CorporaPar x;
               i32 parens;
               i32 filius;

        si (initium > ZEPHYRUM)
        {
            x = p[--initium];
        }
        alioquin
        {
            finis--;
            x         = p[finis];
            p[finis]  = p[ZEPHYRUM];
            si (finis == I)
            {
                p[ZEPHYRUM] = x;
                redde;
            }
        }
        parens = initium;
        per (filius = parens * II + I; filius < finis;
            filius = parens * II + I)
        {
            si (filius + I < finis && _par_prius(p[filius],
                p[filius + I]))
            {
                filius++;
            }
            si (!_par_prius(x, p[filius]))
            {
                frange;
            }
            p[parens]  = p[filius];
            parens     = filius;
        }
        p[parens] = x;
    }
}

i32
corpora_index_paria (
    constans CorporaIndex* index,
               CorporaPar* paria,
                      i32  capacitas)
{
    constans Nodus* nodi;
               i32  numerus;
               s32  a;
               s32  b;

    si (!index || (!paria && capacitas > ZEPHYRUM))
    {
        redde ZEPHYRUM;
    }
    nodi     = _nodi_legendi(index);
    numerus  = ZEPHYRUM;
    /* folium quodque cum omnibus quae in perambulatione SEQUUNTUR:
     * par quodque semel */
    per (a = index->radix; a != NULLUS; a = _proximus(nodi, a, VERUM))
    {
        si (nodi[a].filii[ZEPHYRUM] != NULLUS)
        {
            perge;
        }
        b = _proximus(nodi, a, FALSUM);
        dum (b != NULLUS)
        {
            b32 tangit;

            tangit = _tangunt(&nodi[a].capsa, &nodi[b].capsa);
            si (tangit && nodi[b].filii[ZEPHYRUM] == NULLUS)
            {
                si (numerus < capacitas)
                {
                    i32 s = nodi[a].signum;
                    i32 r = nodi[b].signum;

                    paria[numerus].minor = s < r ? s : r;
                    paria[numerus].maior = s < r ? r : s;
                }
                numerus++;
            }
            b = _proximus(nodi, b, tangit);
        }
    }
    _paria_ordinare(paria, numerus < capacitas ? numerus : capacitas);
    redde numerus;
}
