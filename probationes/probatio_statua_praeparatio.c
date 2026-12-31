/* probatio_statua_praeparatio.c - statuae novae paulatim traditae:
 * visa numquam exspectat, ceterae proxima primum, intra modum */
#include "latina.h"
#include "piscina.h"
#include "fenestra.h"
#include "pictrix.h"
#include "stereometria.h"
#include "statua.h"
#include "statua_structor.h"
#include "statua_pictrix.h"
#include "statua_locatae.h"
#include "statua_praeparatio.h"
#include "credo.h"
#include <string.h>

#define LATA  160u
#define ALTA  96u

nomen structura {
         Fenestra* fenestra;
          Pictrix* pictrix;
    StatuaPictrix* sp;
    StatuaLocatae* l;
} Scaena;

interior b32
_scaenam (
    CredoContextus* c,
            Scaena* s)
{
    FenestraConfiguratio configuratio;
         PictrixOptiones optiones;

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "probatio_statua_praeparatio";
    configuratio.latitudo  = LATA;
    configuratio.altitudo  = ALTA;
    configuratio.vexilla   = FENESTRA_RETRO;
    optiones.mollis        = VERUM;
    optiones.sine_mora     = VERUM;
    s->fenestra            = fenestra_creare(c->piscina, &configuratio);
    si (s->fenestra)
    {
        s->pictrix = pictrix_creare(c->piscina, s->fenestra, &optiones);
    }
    si (!s->pictrix)
    {
        CREDO_GRADUS("pictrix hic corpus non habet");
#if defined(_WIN32) || defined(__APPLE__)
        CREDO_CULPA("pictrix in Windows et macOS creari debet");
#endif
        si (s->fenestra)
        {
            fenestra_destruere(s->fenestra);
        }
        redde FALSUM;
    }
    s->sp  = statua_pictrix_creare(c->piscina, s->pictrix, C);
    s->l   = statua_locatae_creare(c->piscina, X);
    CREDO_NECESSE(s->sp && s->l);
    redde VERUM;
}

interior vacuum
_claudere (
    Scaena* s)
{
    statua_pictrix_destruere(s->sp);
    CREDO_AEQUALIS_I32(pictrix_errores(s->pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_destruere(s->pictrix), ZEPHYRUM);
    fenestra_destruere(s->fenestra);
}

/* gleba radii circa unius: semen aliud, geometria alia */
interior Statua*
_glebam (
    CredoContextus* c,
               i32  semen)
{
    StatuaStructor* s = statua_structor_creare(c->piscina);
               s32  m = statua_structor_materia(s, 200.0f, 100.0f,
                   50.0f, FALSUM);

    statua_structor_gleba(s, m, stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_vector(1.0f, 1.0f, 1.0f), 0.2f, semen);
    redde statua_structor_finire(s);
}

interior vacuum
_addere (
      StatuaLocatae* l,
    constans Statua* statua,
                f32  x,
                f32  y,
                f32  z)
{
    StatuaLocata q;

    memset(&q, ZEPHYRUM, magnitudo(q));
    q.statua   = statua;
    q.locatio  = stereometria_translatio(stereometria_vector(x, y, z));
    CREDO_VERUM(statua_locatae_addere(l, &q));
}

/* oculus in origine, secundum -z spectat; sol supra */
interior StatuaOculus
_oculus (
    f32 gyrus)
{
    StatuaOculus o;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.gyrus        = gyrus;
    o.campus       = 60.0f;
    o.prope        = 0.1f;
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 1.0f, 0.0f);
    redde o;
}

interior vacuum
_sectio_ordo (
    CredoContextus* c)
{
                     Scaena  s;
     StatuaPraeparatioMores  mores;
    StatuaPraeparatioNumeri  n;
               StatuaOculus  o = _oculus(0.0f);
                     Statua* g[V];
                        i32  k;

    si (!_scaenam(c, &s))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        g[k] = _glebam(c, k + I);
        CREDO_NECESSE(g[k] != NIHIL);
    }
    CREDO_VERUM(statua_praeparatio_octeti(g[0]) > ZEPHYRUM);
    CREDO_AEQUALIS_I32(statua_praeparatio_octeti(NIHIL), ZEPHYRUM);
    _addere(s.l, g[0], 0.0f, 0.0f, 60.0f);     /* post tergum, procul */
    _addere(s.l, g[1], 0.0f, 0.0f, 20.0f);     /* post tergum, prope */
    _addere(s.l, g[2], 0.0f, 0.0f, -30.0f);    /* in visu */
    _addere(s.l, g[3], 0.0f, 0.0f, 40.0f);     /* post tergum, media */
    mores.modus               = I;             /* una per quadrum */
    mores.umbrarum_distantia  = 0.0f;

    CREDO_GRADUS("visa statim, extra modum; ceterarum proxima");
    CREDO_AEQUALIS_I32(statua_locatas_paulatim_parare(s.l, s.sp, &o,
        LATA, ALTA, &mores, &n), ZEPHYRUM);
    CREDO_AEQUALIS_I32(n.statim, I);
    CREDO_AEQUALIS_I32(n.paratae, I);
    CREDO_AEQUALIS_I32(n.dilatae, II);
    CREDO_VERUM(statua_pictrix_parata(s.sp, g[2]));
    CREDO_VERUM(statua_pictrix_parata(s.sp, g[1]));
    CREDO_FALSUM(statua_pictrix_parata(s.sp, g[3]));
    CREDO_FALSUM(statua_pictrix_parata(s.sp, g[0]));

    CREDO_GRADUS("quadrum sequens: media, deinde ultima");
    (vacuum)statua_locatas_paulatim_parare(s.l, s.sp, &o, LATA, ALTA,
        &mores, &n);
    CREDO_AEQUALIS_I32(n.statim, ZEPHYRUM);
    CREDO_AEQUALIS_I32(n.dilatae, I);
    CREDO_VERUM(statua_pictrix_parata(s.sp, g[3]));

    CREDO_GRADUS("oculus conversus: eodem quadro adest");
    o = _oculus(180.0f);
    (vacuum)statua_locatas_paulatim_parare(s.l, s.sp, &o, LATA, ALTA,
        &mores, &n);
    CREDO_AEQUALIS_I32(n.statim, I);
    CREDO_AEQUALIS_I32(n.dilatae, ZEPHYRUM);
    CREDO_VERUM(statua_pictrix_parata(s.sp, g[0]));

    CREDO_GRADUS("omnes paratae: nihil fit");
    (vacuum)statua_locatas_paulatim_parare(s.l, s.sp, &o, LATA, ALTA,
        &mores, &n);
    CREDO_VERUM(n.statim == ZEPHYRUM && n.paratae == ZEPHYRUM
        && n.octeti == ZEPHYRUM);

    CREDO_GRADUS("modus: tot quot capit, non plures");
    statua_pictrix_omnes_dimittere(s.sp);
    o = _oculus(0.0f);
    mores.modus = statua_praeparatio_octeti(g[1])
        + statua_praeparatio_octeti(g[3]);
    (vacuum)statua_locatas_paulatim_parare(s.l, s.sp, &o, LATA, ALTA,
        &mores, &n);
    CREDO_AEQUALIS_I32(n.paratae, II);
    CREDO_AEQUALIS_I32(n.dilatae, I);

    CREDO_GRADUS("sine modo, sine oculo: omnes statim");
    statua_pictrix_omnes_dimittere(s.sp);
    mores.modus = ZEPHYRUM;
    (vacuum)statua_locatas_paulatim_parare(s.l, s.sp, &o, LATA, ALTA,
        &mores, &n);
    CREDO_AEQUALIS_I32(n.statim, IV);
    statua_pictrix_omnes_dimittere(s.sp);
    CREDO_AEQUALIS_I32(statua_locatas_paulatim_parare(s.l, s.sp, NIHIL,
        LATA, ALTA, NIHIL, &n), ZEPHYRUM);
    CREDO_AEQUALIS_I32(n.statim, IV);
    CREDO_AEQUALIS_I32(statua_locatas_paulatim_parare(NIHIL, s.sp, &o,
        LATA, ALTA, &mores, NIHIL), ZEPHYRUM);
    _claudere(&s);
}

interior vacuum
_sectio_umbra (
    CredoContextus* c)
{
                     Scaena  s;
     StatuaPraeparatioMores  mores;
    StatuaPraeparatioNumeri  n;
               StatuaOculus  o = _oculus(0.0f);
                     Statua* proxima;
                     Statua* alta;
                     Statua* remota;

    si (!_scaenam(c, &s))
    {
        redde;
    }
    proxima  = _glebam(c, I);
    alta     = _glebam(c, II);
    remota   = _glebam(c, III);
    CREDO_NECESSE(proxima && alta && remota);
    _addere(s.l, proxima, 0.0f, 0.0f, 4.0f);
    _addere(s.l, alta, 0.0f, 40.0f, -10.0f);
    _addere(s.l, remota, 0.0f, 0.0f, 90.0f);
    mores.modus               = I;
    mores.umbrarum_distantia  = 20.0f;

    CREDO_GRADUS("umbra in visum cadere potest: statim");
    (vacuum)statua_locatas_paulatim_parare(s.l, s.sp, &o, LATA, ALTA,
        &mores, &n);
    CREDO_AEQUALIS_I32(n.statim, II);
    CREDO_AEQUALIS_I32(n.paratae, I);
    CREDO_AEQUALIS_I32(n.dilatae, ZEPHYRUM);

    CREDO_GRADUS("sine umbris eaedem exspectant");
    statua_pictrix_omnes_dimittere(s.sp);
    mores.umbrarum_distantia = 0.0f;
    (vacuum)statua_locatas_paulatim_parare(s.l, s.sp, &o, LATA, ALTA,
        &mores, &n);
    CREDO_AEQUALIS_I32(n.statim, ZEPHYRUM);
    CREDO_AEQUALIS_I32(n.dilatae, II);
    CREDO_VERUM(statua_pictrix_parata(s.sp, proxima));
    _claudere(&s);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ordo", _sectio_ordo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "umbra", _sectio_umbra, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua_praeparatio", SECTIONES);
}
