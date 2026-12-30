/* probatio_ambulator_visor.c - telum sub caelo: signum in medio, meta,
 * iactus ad metam, corpus quod spectat, manus et mutatio teli */
#include "latina.h"
#include "ambulator_pugna.h"
#include "ambulator_visor.h"
#include "ambulator_visor_pictura.h"
#include "credo.h"
#include "piscina.h"
#include "statua_pictura.h"
#include <math.h>
#include <string.h>

/* campus planus CLX x CLX unitatum, origo (-80, -80) */
#define CELLAE_LATERIS  (CLX * MUNDUS_CELLAE_PER_UNITATEM)
#define QUADRUM         (1.0f / 60.0f)

nomen structura {
             AmbulatorPugna  a;
             AmbulatorVisor  v;
        AmbulatorVisorMores  mores_visoris;
          HarenaIactusMores  iactuum;
                MundusLusor  lusor;
                MundusSolum* campus;
           MundusLusorMores  mores_lusoris;    /* ordinarii */
                 PugnaMores  mores;
     AmbulatorPugnaeQuadrum  q;
                        b32  licet;
} Ludus;

interior MundusSolum*
_campus (
    Piscina* piscina)
{
       MundusSolum* s = (MundusSolum*)piscina_allocare(piscina,
           magnitudo(MundusSolum));
    memoriae_index cellae = (memoriae_index)CELLAE_LATERIS
        * CELLAE_LATERIS;

    memset(s, ZEPHYRUM, magnitudo(MundusSolum));
    s->origo_x   = -80.0f;
    s->origo_z   = -80.0f;
    s->latitudo  = CELLAE_LATERIS;
    s->altitudo  = CELLAE_LATERIS;
    s->genera    = (i8*)piscina_allocare(piscina, cellae);
    s->altitudines  = (f32*)piscina_allocare(piscina,
        cellae * magnitudo(f32));
    memset(s->genera, MUNDUS_SOLUM_GRESSIBILE, cellae);
    memset(s->altitudines, ZEPHYRUM, cellae * magnitudo(f32));
    redde s;
}

interior b32
_nusquam (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    (vacuum)x;
    (vacuum)z;
    redde FALSUM;
}

interior vacuum
_missilia_gradui (
                 vacuum* contextus,
                  Pugna* pugna,
    constans PugnaMores* mores)
{
                    Ludus* l = (Ludus*)contextus;
    AmbulatorVisorQuadrum  q;

    memset(&q, ZEPHYRUM, magnitudo(q));
    q.mores    = &l->mores_visoris;
    q.iactuum  = &l->iactuum;
    q.pugnae   = mores;
    ambulator_visor_gradui(&l->v, &q, pugna, PUGNA_DT);
}

interior Ludus*
_incipere (
    CredoContextus* c)
{
    Ludus* l = (Ludus*)piscina_allocare(c->piscina, magnitudo(Ludus));

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->mores          = pugna_mores_ordinarii();
    l->iactuum        = harena_iactus_mores_ordinarii();
    l->mores_visoris  = ambulator_visor_mores_ordinarii();
    l->licet          = VERUM;
    mundus_lusor_initiare(&l->lusor, NIHIL);
    l->mores_lusoris         = l->lusor.mores;
    l->lusor.forma.altitudo  = 1.6f;    /* sine statua */
    l->campus                = _campus(c->piscina);
    mundus_lusor_solum_ponere(&l->lusor, l->campus);
    (vacuum)mundus_lusor_ponere(&l->lusor, 0.0f, 0.0f);
    ambulator_pugna_incipere(&l->a, &l->mores, VII);
    ambulator_visor_incipere(&l->v, &l->iactuum);
    l->a.missilia   = _missilia_gradui;
    l->a.contextus  = l;
    l->q.mores      = &l->mores;
    l->q.solum      = l->lusor.mundus.solum;
    l->q.aptus      = _nusquam;
    l->q.licet      = VERUM;
    l->q.secundae   = QUADRUM;
    redde l;
}

interior vacuum
_quadra (
    Ludus* l,
      i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        l->lusor.mores = l->mores_lusoris;
        ambulator_visor_mores_oculi(&l->v, &l->mores_visoris,
            &l->lusor.mores);
        (vacuum)ambulator_visor_curare(&l->v, &l->mores_visoris,
            &l->lusor, &l->a.pugna, l->licet, QUADRUM);
        (vacuum)ambulator_pugna_curare(&l->a, &l->lusor, &l->q);
        mundus_lusor_gradi(&l->lusor, QUADRUM);
    }
}

/* limax in axe oculi, @longe a persona, @latus unitates iuxta */
interior i32
_limacem_ante (
    Ludus* l,
      f32  longe,
      f32  latus)
{
          StatuaOculus o;
    StereometriaVector axis;
                   f32 plana;
                   f32 t;
                   i32 k;

    CREDO_VERUM (mundus_lusor_oculum_ponere(&l->lusor, &o));
    axis   = statua_oculi_axis(o.gyrus, 0.0f);
    /* oculus super umerum: axis per personam non transit */
    plana  = axis.x * (l->lusor.corpus.x - o.locus.x)
        + axis.z * (l->lusor.corpus.z - o.locus.z);
    t      = plana + longe;
    k      = pugna_creaturam_addere(&l->a.pugna, &l->mores, PUGNA_LIMAX,
        1.0f, o.locus.x + axis.x * t - axis.z * latus,
        o.locus.z + axis.z * t + axis.x * latus);
    l->a.pugna.creaturae[k].visus        = 0.5f;
    l->a.pugna.creaturae[k].visus_finis  = 0.5f;
    l->a.pugna.creaturae[k].sedes_x      = l->a.pugna.creaturae[k].x;
    l->a.pugna.creaturae[k].sedes_z      = l->a.pugna.creaturae[k].z;
    redde k;
}

/* oculus ad altitudinem limacis inclinatur */
interior vacuum
_in_limacem_spectare (
    Ludus* l,
      i32  index)
{
    constans PugnaCreatura* c = &l->a.pugna.creaturae[index];
              StatuaOculus  o;
                       f32  x;
                       f32  z;
                       i32  k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        CREDO_VERUM (mundus_lusor_oculum_ponere(&l->lusor, &o));
        x = c->x - o.locus.x;
        z = c->z - o.locus.z;
        l->lusor.oculi_inclinatio = (f32)(atan2(
            (f64)(o.locus.y - c->y - 0.5f), sqrt((f64)(x * x + z * z)))
            * 180.0 / 3.14159265);
    }
}

interior vacuum
_sectio_status (
    CredoContextus* c)
{
    Ludus* l = _incipere(c);
      f32  distantia;

    CREDO_GRADUS("telum conditum: nihil petitur, oculus idem manet");
    l->v.tenet = VERUM;
    _quadra(l, XXX);
    distantia = l->lusor.mores.oculi_distantia;
    CREDO_FALSUM (l->v.agitur);
    CREDO_FALSUM (l->lusor.corpus.spectat);
    CREDO_FALSUM (ambulator_visor_vivit(&l->v));
    CREDO_F32_PROXIMUS (distantia, l->mores_lusoris.oculi_distantia,
        0.0001f);
    CREDO_F32_PROXIMUS (l->lusor.mores.oculi_umerus, 0.0f, 0.0001f);

    CREDO_GRADUS("promptum: oculus propior et super umerum");
    l->v.tenet = FALSUM;
    ambulator_visor_commutare(&l->v);
    _quadra(l, XXX);
    CREDO_VERUM (l->v.agitur);
    CREDO_VERUM (l->v.meta.valet);
    CREDO_F32_PROXIMUS (l->lusor.mores.oculi_distantia, distantia
        * l->mores_visoris.distantia, 0.001f);
    CREDO_F32_PROXIMUS (l->lusor.mores.oculi_umerus,
        l->mores_visoris.umerus, 0.001f);

    CREDO_GRADUS("adductum: propior, campus artior, corpus spectat");
    l->v.adducit = VERUM;
    _quadra(l, XXX);
    CREDO_F32_PROXIMUS (l->lusor.mores.oculi_distantia, distantia
        * l->mores_visoris.adducta, 0.001f);
    CREDO_VERUM (l->lusor.mores.oculi_campus
        < l->mores_lusoris.oculi_campus);
    CREDO_VERUM (l->lusor.corpus.spectat);
    l->v.adducit = FALSUM;

    CREDO_GRADUS("non licet: quiescit, sed promptum manet");
    l->licet    = FALSUM;
    l->v.tenet  = VERUM;
    _quadra(l, X);
    CREDO_FALSUM (l->v.agitur);
    CREDO_VERUM (l->v.promptum);
    CREDO_FALSUM (ambulator_visor_vivit(&l->v));
    l->licet = VERUM;

    CREDO_GRADUS("in unda: oculus ab umero recedit, telum manet");
    l->licet      = FALSUM;
    l->v.vehitur  = VERUM;
    l->v.adducit  = VERUM;
    telum_mutare(&l->v.manus, TELUM_ARCUS);
    _quadra(l, LX);
    CREDO_VERUM (l->v.promptum);
    CREDO_VERUM (l->v.manus.telum == TELUM_ARCUS);
    CREDO_FALSUM (l->lusor.corpus.spectat);
    CREDO_F32_PROXIMUS (l->lusor.mores.oculi_distantia, distantia,
        0.0001f);
    CREDO_F32_PROXIMUS (l->lusor.mores.oculi_umerus, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (l->lusor.mores.oculi_campus,
        l->mores_lusoris.oculi_campus, 0.0001f);

    CREDO_GRADUS("post undam: oculus gradatim ad umerum redit");
    l->licet      = VERUM;
    l->v.vehitur  = FALSUM;
    l->v.adducit  = FALSUM;
    l->v.tenet    = FALSUM;
    _quadra(l, VI);
    CREDO_VERUM (l->lusor.mores.oculi_umerus > 0.0f);
    CREDO_VERUM (l->lusor.mores.oculi_umerus
        < l->mores_visoris.umerus * 0.9f);
    _quadra(l, XXX);
    CREDO_F32_PROXIMUS (l->lusor.mores.oculi_umerus,
        l->mores_visoris.umerus, 0.001f);
    CREDO_VERUM (l->v.manus.telum == TELUM_ARCUS);

    CREDO_GRADUS("conditum: oculus redit");
    l->v.tenet = FALSUM;
    ambulator_visor_commutare(&l->v);
    _quadra(l, LX);
    CREDO_F32_PROXIMUS (l->lusor.mores.oculi_distantia, distantia,
        0.0001f);
}

/* cellae proxime ante personam, quo oculus spectat (gyrus XLV) */
interior vacuum
_saxum_ponere (
    Ludus* l,
      f32  altitudo)
{
    MundusSolum* s = l->campus;
            i32  k;

    per (k = ZEPHYRUM; k < s->latitudo * s->altitudo; k++)
    {
        f32 x = s->origo_x + ((f32)(k % s->latitudo) + 0.5f)
            / (f32)MUNDUS_CELLAE_PER_UNITATEM - l->lusor.corpus.x;
        f32 z = s->origo_z + ((f32)(k / s->latitudo) + 0.5f)
            / (f32)MUNDUS_CELLAE_PER_UNITATEM - l->lusor.corpus.z;

        si (x > 0.1f && x < 1.0f && z < -0.1f && z > -1.0f)
        {
            s->altitudines[k] = altitudo;
        }
    }
}

interior vacuum
_sectio_meta (
    CredoContextus* c)
{
    Ludus* l = _incipere(c);
      i32  k;

    CREDO_GRADUS("solum: meta in campo, ante personam");
    ambulator_visor_commutare(&l->v);
    _quadra(l, XXX);
    l->lusor.oculi_inclinatio = 20.0f;
    _quadra(l, X);
    CREDO_VERUM (l->v.meta.valet);
    CREDO_VERUM (l->v.meta.creatura == PUGNA_NEMO);
    CREDO_F32_PROXIMUS (l->v.meta.y, 0.0f, 0.1f);
    CREDO_VERUM (l->v.iactus.lusores[ZEPHYRUM].viarum == I);

    CREDO_GRADUS("limax sub signo petitur, iuxta quoque paulum");
    k = _limacem_ante(l, 14.0f, 0.0f);
    _in_limacem_spectare(l, k);
    _quadra(l, II);
    CREDO_VERUM (l->v.meta.creatura == k);
    CREDO_VERUM (l->v.meta.attingitur);
    CREDO_VERUM (l->v.iactus.lusores[ZEPHYRUM].viarum == ZEPHYRUM);
    l->lusor.oculi_gyrus += 4.0f;
    _quadra(l, II);
    CREDO_VERUM (l->v.meta.creatura == k);
    l->lusor.oculi_gyrus += 12.0f;
    _quadra(l, II);
    CREDO_VERUM (l->v.meta.creatura == PUGNA_NEMO);

    CREDO_GRADUS("saxum ante manum iactum tegit, oculus super id videt");
    l->lusor.oculi_gyrus -= 16.0f;
    _saxum_ponere(l, 1.15f);
    per (k = ZEPHYRUM; k < (i32)TELA; k++)
    {
        telum_mutare(&l->v.manus, (Telum)k);
        _quadra(l, II);
        CREDO_VERUM (l->v.meta.creatura != PUGNA_NEMO);
        CREDO_FALSUM (l->v.meta.attingitur);
    }
    _saxum_ponere(l, 0.0f);
    _quadra(l, II);
    CREDO_VERUM (l->v.meta.attingitur);
    telum_mutare(&l->v.manus, TELUM_GLANS);
    l->lusor.oculi_gyrus += 16.0f;

    CREDO_GRADUS("sine adiutorio solum quod tangitur");
    l->lusor.oculi_gyrus         -= 11.0f;
    l->mores_visoris.adiutorium  = 0.0f;
    _quadra(l, II);
    CREDO_VERUM (l->v.meta.creatura == PUGNA_NEMO);
}

interior vacuum
_sectio_iactus (
    CredoContextus* c)
{
    hic_manens constans Telum TELORUM[TELA] = {
        TELUM_GLANS, TELUM_ARCUS };
    i32 j;

    per (j = ZEPHYRUM; j < (i32)TELA; j++)
    {
        Ludus* l = _incipere(c);
          s32  prior;
          i32  k;
          i32  n;

        CREDO_GRADUS(telum_titulus(TELORUM[j]));
        telum_mutare(&l->v.manus, TELORUM[j]);
        ambulator_visor_commutare(&l->v);
        _quadra(l, XXX);
        k = _limacem_ante(l, 16.0f, 0.0f);
        _in_limacem_spectare(l, k);
        prior = l->a.pugna.creaturae[k].vita;
        per (n = ZEPHYRUM; n < CC && l->a.pugna.creaturae[k].vita
            == prior; n++)
        {
            /* arcus solvendus est ut mittat */
            l->v.tenet = n % LX < L;
            _quadra(l, I);
        }
        CREDO_VERUM (l->a.pugna.creaturae[k].vita < prior);
        /* procul icta percussorem iam videt */
        CREDO_VERUM (l->a.pugna.creaturae[k].visus > 16.0f);
        l->v.tenet = FALSUM;
        _quadra(l, CC);
        CREDO_VERUM (!(l->v.vultus > 0.0f));
        CREDO_VERUM (l->v.manus.glandes == l->iactuum.manus.copia);
    }
}

interior vacuum
_sectio_telum (
    CredoContextus* c)
{
    Ludus* l = _incipere(c);
      s32  glandes;

    CREDO_GRADUS("telum mutatum arcum tensum remittit, nihil volat");
    telum_mutare(&l->v.manus, TELUM_ARCUS);
    ambulator_visor_commutare(&l->v);
    _quadra(l, XXX);
    l->v.tenet = VERUM;
    _quadra(l, X);
    CREDO_VERUM (l->v.manus.tensio > 0.0f);
    glandes     = l->v.manus.glandes;
    l->v.tenet  = FALSUM;
    telum_mutare(&l->v.manus, TELUM_GLANS);
    CREDO_VERUM (l->v.manus.tensio == 0.0f);
    _quadra(l, XXX);
    CREDO_VERUM (l->v.manus.glandes >= glandes);
    CREDO_VERUM (l->v.manus.telum == TELUM_GLANS);
}

interior vacuum
_sectio_latus (
    CredoContextus* c)
{
    Ludus* l = _incipere(c);
      f32  x;

    CREDO_GRADUS("spectans a latere it, facies ad metam manet");
    l->lusor.corpus.spectat     = VERUM;
    l->lusor.corpus.spectandum  = 0.0f;
    l->lusor.corpus.intendit    = VERUM;
    l->lusor.corpus.intentum_x  = 1.0f;
    l->lusor.corpus.intentum_z  = 0.0f;
    x                           = l->lusor.corpus.x;
    mundus_gradi(&l->lusor.mundus, 0.05f);
    mundus_gradi(&l->lusor.mundus, 0.05f);
    CREDO_VERUM (l->lusor.corpus.x > x + 0.1f);
    CREDO_F32_PROXIMUS (l->lusor.corpus.z, 0.0f, 0.01f);
    CREDO_F32_PROXIMUS (l->lusor.corpus.facies, 0.0f, 0.01f);
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    /* dextrorsum, sursum: oculus versus -z spectat */
    hic_manens constans f32 VIAE[IV][II] = {
        { 0.0f, 1.0f }, { 0.0f, -1.0f }, { 1.0f, 0.0f }, { -1.0f, 0.0f }
    };
    i32 k;

    CREDO_GRADUS("baculus quietus paulum errat: non currit");
    CREDO_FALSUM (ambulator_visor_currit(0, 0));
    CREDO_FALSUM (ambulator_visor_currit(-900, 1200));
    CREDO_FALSUM (ambulator_visor_currit(4096, 0));
    CREDO_VERUM (ambulator_visor_currit(0, -20000));
    CREDO_VERUM (ambulator_visor_currit(-32768, 32767));
    CREDO_VERUM (ambulator_visor_currit(-32768, -32768));

    per (k = ZEPHYRUM; k < IV; k++)
    {
        Ludus* l = _incipere(c);
          f32  x;
          f32  z;

        l->lusor.oculus_liber  = VERUM;
        l->lusor.oculi_gyrus   = 0.0f;
        l->lusor.cursus_manus  = VERUM;
        ambulator_visor_commutare(&l->v);

        CREDO_GRADUS("telo prompto sine baculo stat, currere iussum");
        x = l->lusor.corpus.x;
        z = l->lusor.corpus.z;
        _quadra(l, LX);
        CREDO_F32_PROXIMUS (l->lusor.corpus.x, x, 0.001f);
        CREDO_F32_PROXIMUS (l->lusor.corpus.z, z, 0.001f);

        CREDO_GRADUS("quo baculus iubet recta currit, retro quoque");
        l->lusor.manus_dextrorsum  = VIAE[k][ZEPHYRUM];
        l->lusor.manus_sursum      = VIAE[k][I];
        _quadra(l, LX);
        CREDO_F32_PROXIMUS (l->lusor.corpus.celeritas,
            MUNDUS_CELERITAS_CURSUS, 0.01f);
        CREDO_VERUM ((l->lusor.corpus.x - x) * VIAE[k][ZEPHYRUM]
            - (l->lusor.corpus.z - z) * VIAE[k][I] > 6.0f);
        CREDO_F32_PROXIMUS ((l->lusor.corpus.x - x) * VIAE[k][I]
            + (l->lusor.corpus.z - z) * VIAE[k][ZEPHYRUM], 0.0f, 0.05f);

        CREDO_GRADUS("baculo dimisso statim sistit");
        l->lusor.manus_dextrorsum  = 0.0f;
        l->lusor.manus_sursum      = 0.0f;
        _quadra(l, II);
        x = l->lusor.corpus.x;
        z = l->lusor.corpus.z;
        _quadra(l, XXX);
        CREDO_F32_PROXIMUS (l->lusor.corpus.x, x, 0.001f);
        CREDO_F32_PROXIMUS (l->lusor.corpus.z, z, 0.001f);
    }
}

interior vacuum
_sectio_corporis (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_GRADUS("telo condito et procul corpus verum");
    CREDO_F32_PROXIMUS (ambulator_visor_corpus(0.8f, 2.0f, 0.0f), 0.8f,
        0.0001f);
    CREDO_F32_PROXIMUS (ambulator_visor_corpus(0.8f, 14.0f, 1.0f), 0.8f,
        0.0001f);

    CREDO_GRADUS("glans nuda apud personam integra, magna cogitur");
    CREDO_F32_PROXIMUS (ambulator_visor_corpus(0.2f, 3.0f, 1.0f), 0.2f,
        0.0001f);
    CREDO_VERUM (ambulator_visor_corpus(0.8f, 3.0f, 1.0f) < 0.25f);
    CREDO_VERUM (ambulator_visor_corpus(0.8f, 0.0f, 1.0f) < 0.0001f);
    CREDO_VERUM (ambulator_visor_corpus(0.8f, 3.0f, 0.5f) > 0.25f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "statum", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursum", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "corpus", _sectio_corporis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "metam", _sectio_meta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iactum", _sectio_iactus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "telum", _sectio_telum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "latus", _sectio_latus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_visor", SECTIONES);
}
