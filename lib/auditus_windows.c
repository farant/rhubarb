/* auditus_windows.c - exitus soni per WASAPI (vide include/auditus.h;
 * sorores: auditus_macos.m, auditus_posix.c)
 *
 * WASAPI modo communi, ab eventu actus: forma nostra XLVIII milia f32
 * stereo intertexta - systema ad formam instrumenti convertit
 * (AUTOCONVERTPCM). Instrumentum ordinarium in momento aperiendi
 * sumitur.
 *
 * FILUM SONI: in macOS systema filum suum possidet et nos vocat; in
 * Windows NOS filum creamus, quod dormit donec instrumentum eventum
 * signat (fere decies in centesima secundae parte). EXCEPTIO regulae
 * domus "fila solum per opifices" (Franus, 2026-12-23: "wasapi sounds
 * good to me as long as as much as reasonable its behind some kind of
 * platform layer"): filum soni opus non est - per vitam exitus vivit
 * nec post structionem terrae exspectare potest. Per stamen.h creatur,
 * in hac plagula sola.
 *
 * IN FILO SONI (ut reditus CoreAudio): iussa ex anulo in mixturam,
 * mixtura in tabulam instrumenti, nuntii in anulum, horologium
 * publicatum. Nihil allocat, nullam seram nostram tenet, nihil scribit
 * in plagulas aut stderr.
 *
 * INSTRUMENTUM AMISSUM (extractum, mutatum): filum soni desinit,
 * horologium sistit, sonus tacet usque ad auditus_claudere +
 * auditus_aperire. Vocans qui horologium exspectat terminum suum
 * habeat.
 *
 * Corpus sub _WIN32: percursus Linux et Mac eam sine capitibus
 * Windows compilant. Vide lib/auditus.worklog.md.
 */

#ifdef _WIN32
#define COBJMACROS
#include "systema_windows.h"   /* ANTE latina.h */
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <avrt.h>
#endif
/* inclusiones domus EXTRA bracchium _WIN32: aedilis clausuram per
 * expansionem sine _WIN32 legit */
#include "auditus.h"
#include "atomus.h"
#include "circulus.h"
#include "sonus.h"
#include "stamen.h"

#ifdef _WIN32
#include <string.h>

#pragma comment(lib, "ole32")
#pragma comment(lib, "avrt")

/* identitates COM: in C nulla bibliotheca eas certo praebet, ergo hic
 * nominibus propriis */
hic_manens constans GUID AUDITUS_CLSID_ENUMERATORIS = {
    0xBCDE0395, 0xE52F, 0x467C,
    { 0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E }
};
hic_manens constans GUID AUDITUS_IID_ENUMERATORIS = {
    0xA95664D2, 0x9614, 0x4F35,
    { 0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6 }
};
hic_manens constans GUID AUDITUS_IID_CLIENTIS = {
    0x1CB9AD4C, 0xDBFA, 0x4C32,
    { 0xB1, 0x78, 0xC2, 0xF5, 0x68, 0xA7, 0x03, 0xB2 }
};
hic_manens constans GUID AUDITUS_IID_REDDITORIS = {
    0xF294ACFC, 0x3146, 0x4483,
    { 0xA7, 0xBF, 0xAD, 0xDC, 0xA7, 0xC2, 0x60, 0xE2 }
};
/* KSDATAFORMAT_SUBTYPE_IEEE_FLOAT */
hic_manens constans GUID AUDITUS_FORMA_FLUITANS = {
    0x00000003, 0x0000, 0x0010,
    { 0x80, 0x00, 0x00, 0xAA, 0x00, 0x38, 0x9B, 0x71 }
};

/* filum soni tamdiu eventum exspectat antequam signum desinendi
 * iterum inspicit (ms) */
#define AUDITUS_EXSPECTATIO  CC

/* status UNUS per processum (sicut fenestra) */
hic_manens b32                  auditus_apertum = FALSUM;
hic_manens Mixtura*             auditus_mixtura = NIHIL;
hic_manens Circulus             auditus_iussa;
hic_manens Circulus             auditus_nuntii;
hic_manens IMMDeviceEnumerator* auditus_enumerator = NIHIL;
hic_manens IMMDevice*           auditus_instrumentum = NIHIL;
hic_manens IAudioClient*        auditus_cliens = NIHIL;
hic_manens IAudioRenderClient*  auditus_redditor = NIHIL;
hic_manens HANDLE               auditus_eventus = NIHIL;
hic_manens Stamen*              auditus_filum = NIHIL;
hic_manens UINT32               auditus_tabulae_quadra = ZEPHYRUM;
hic_manens b32                  auditus_com_nostrum = FALSUM;
/* scriptor: principale; lector: filum soni */
hic_manens volatilis i32        auditus_desine = ZEPHYRUM;
/* scriptor: filum soni; lector: principale */
hic_manens volatilis i32        auditus_momentum_xxxii = ZEPHYRUM;
/* principale solum: extensio circumvolutionum */
hic_manens i32                  auditus_momentum_ultimum = ZEPHYRUM;
hic_manens s64                  auditus_momentum_altum = ZEPHYRUM;
hic_manens i32                  auditus_latentia = ZEPHYRUM;


    /* ==================================================
     * FILUM SONI
     * ================================================== */

/* quadra libera tabulae instrumenti implere. FALSUM: instrumentum
 * amissum */
interior b32
_reddere (
    vacuum)
{
     MixturaIussum  iussum;
    MixturaNuntius  nuntius;
            UINT32  plena  = ZEPHYRUM;
            UINT32  quadra;
              BYTE* tabula = NIHIL;

    si (FAILED(IAudioClient_GetCurrentPadding(auditus_cliens, &plena)))
    {
        redde FALSUM;
    }
    si (plena >= auditus_tabulae_quadra)
    {
        redde VERUM;
    }
    quadra = auditus_tabulae_quadra - plena;
    si (FAILED(IAudioRenderClient_GetBuffer(auditus_redditor, quadra,
        &tabula)))
    {
        redde FALSUM;
    }
    /* iussa ante agmen: momentum suum mixtura ipsa ad quadrum exactum
     * applicat */
    dum (circulus_legere(&auditus_iussa, &iussum))
    {
        (vacuum)mixtura_iubere(auditus_mixtura, &iussum);
    }
    mixtura_reddere(auditus_mixtura, (f32*)(vacuum*)tabula,
        (i32)quadra);
    dum (mixtura_nuntium_legere(auditus_mixtura, &nuntius))
    {
        si (!circulus_scribere(&auditus_nuntii, &nuntius))
        {
            frange;   /* anulus plenus: nuntius in mixtura manet */
        }
    }
    atomus_publicare(&auditus_momentum_xxxii,
        (i32)mixtura_momentum(auditus_mixtura));
    redde SUCCEEDED(IAudioRenderClient_ReleaseBuffer(auditus_redditor,
        quadra, ZEPHYRUM));
}

interior vacuum
_filum_soni (
    vacuum* ctx)
{
    HANDLE   munus;
     DWORD   index   = ZEPHYRUM;
       b32   com     = SUCCEEDED(CoInitializeEx(NIHIL,
           COINIT_MULTITHREADED));

    (vacuum)ctx;
    /* prioritas soni (MMCSS); sine ea sonus tamen currit */
    munus = AvSetMmThreadCharacteristicsW(L"Pro Audio", &index);
    dum (!atomus_legere(&auditus_desine))
    {
        DWORD r = WaitForSingleObject(auditus_eventus,
            AUDITUS_EXSPECTATIO);

        si (r == WAIT_FAILED)
        {
            frange;
        }
        si (r != WAIT_OBJECT_0)
        {
            perge;
        }
        si (atomus_legere(&auditus_desine) || !_reddere())
        {
            frange;
        }
    }
    si (munus != NIHIL)
    {
        (vacuum)AvRevertMmThreadCharacteristics(munus);
    }
    si (com)
    {
        CoUninitialize();
    }
}


    /* ==================================================
     * INTERFACIES PUBLICA
     * ================================================== */

/* res COM et eventum solvere (filum iam iunctum aut numquam inceptum) */
interior vacuum
_solvere (
    vacuum)
{
    si (auditus_redditor != NIHIL)
    {
        (vacuum)IAudioRenderClient_Release(auditus_redditor);
        auditus_redditor = NIHIL;
    }
    si (auditus_cliens != NIHIL)
    {
        (vacuum)IAudioClient_Release(auditus_cliens);
        auditus_cliens = NIHIL;
    }
    si (auditus_instrumentum != NIHIL)
    {
        (vacuum)IMMDevice_Release(auditus_instrumentum);
        auditus_instrumentum = NIHIL;
    }
    si (auditus_enumerator != NIHIL)
    {
        (vacuum)IMMDeviceEnumerator_Release(auditus_enumerator);
        auditus_enumerator = NIHIL;
    }
    si (auditus_eventus != NIHIL)
    {
        (vacuum)CloseHandle(auditus_eventus);
        auditus_eventus = NIHIL;
    }
    si (auditus_com_nostrum)
    {
        CoUninitialize();
        auditus_com_nostrum = FALSUM;
    }
    auditus_mixtura         = NIHIL;
    auditus_tabulae_quadra  = ZEPHYRUM;
    auditus_latentia        = ZEPHYRUM;
}

/* instrumentum ordinarium in forma nostra parare. FALSUM: nullum, aut
 * systema recusat */
interior b32
_instrumentum_parare (
    vacuum)
{
    WAVEFORMATEXTENSIBLE  forma;
          REFERENCE_TIME  latentia = ZEPHYRUM;
                 HRESULT  hr;

    hr = CoInitializeEx(NIHIL, COINIT_MULTITHREADED);
    /* RPC_E_CHANGED_MODE: COM iam alio modo paratum - utimur, non
     * solvimus */
    auditus_com_nostrum = SUCCEEDED(hr);
    si (FAILED(hr) && hr != RPC_E_CHANGED_MODE)
    {
        redde FALSUM;
    }
    si (FAILED(CoCreateInstance(&AUDITUS_CLSID_ENUMERATORIS, NIHIL,
        CLSCTX_ALL, &AUDITUS_IID_ENUMERATORIS,
        (vacuum**)&auditus_enumerator)))
    {
        redde FALSUM;
    }
    si (FAILED(IMMDeviceEnumerator_GetDefaultAudioEndpoint(
        auditus_enumerator, eRender, eConsole, &auditus_instrumentum)))
    {
        redde FALSUM;
    }
    si (FAILED(IMMDevice_Activate(auditus_instrumentum,
        &AUDITUS_IID_CLIENTIS, CLSCTX_ALL, NIHIL,
        (vacuum**)&auditus_cliens)))
    {
        redde FALSUM;
    }
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.Format.wFormatTag            = WAVE_FORMAT_EXTENSIBLE;
    forma.Format.nChannels             = II;
    forma.Format.nSamplesPerSec        = (DWORD)SONUS_FREQUENTIA;
    forma.Format.wBitsPerSample        = XXXII;
    forma.Format.nBlockAlign           = II * IV;
    forma.Format.nAvgBytesPerSec       =
        (DWORD)SONUS_FREQUENTIA * II * IV;
    forma.Format.cbSize                = (WORD)(magnitudo(forma)
        - magnitudo(WAVEFORMATEX));
    forma.Samples.wValidBitsPerSample  = XXXII;
    forma.dwChannelMask                = SPEAKER_FRONT_LEFT
        | SPEAKER_FRONT_RIGHT;
    forma.SubFormat                    = AUDITUS_FORMA_FLUITANS;
    si (FAILED(IAudioClient_Initialize(auditus_cliens,
        AUDCLNT_SHAREMODE_SHARED,
        AUDCLNT_STREAMFLAGS_EVENTCALLBACK
            | AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM
            | AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY,
        ZEPHYRUM, ZEPHYRUM, (WAVEFORMATEX*)(vacuum*)&forma, NIHIL)))
    {
        redde FALSUM;
    }
    auditus_eventus = CreateEventW(NIHIL, FALSE, FALSE, NIHIL);
    si (   auditus_eventus == NIHIL
        || FAILED(IAudioClient_SetEventHandle(auditus_cliens,
               auditus_eventus))
        || FAILED(IAudioClient_GetBufferSize(auditus_cliens,
               &auditus_tabulae_quadra))
        || FAILED(IAudioClient_GetService(auditus_cliens,
               &AUDITUS_IID_REDDITORIS, (vacuum**)&auditus_redditor)))
    {
        redde FALSUM;
    }
    /* latentia: tabula communis + latentia fluminis relata (centenae
     * nanosecundae) */
    (vacuum)IAudioClient_GetStreamLatency(auditus_cliens, &latentia);
    auditus_latentia = (i32)auditus_tabulae_quadra
        + (i32)((f64)latentia * (f64)SONUS_FREQUENTIA / 10000000.0
            + 0.5);
    redde VERUM;
}

b32
auditus_aperire (
                  Mixtura* mixtura,
    constans AuditusForma* forma,
                  Piscina* piscina)
{
    vacuum* memoria_iussorum;
    vacuum* memoria_nuntiorum;

    si (auditus_apertum || mixtura == NIHIL || forma == NIHIL)
    {
        redde FALSUM;
    }
    memoria_iussorum = piscina_allocare(piscina,
        (memoriae_index)forma->iussa * magnitudo(MixturaIussum));
    memoria_nuntiorum = piscina_allocare(piscina,
        (memoriae_index)forma->nuntii * magnitudo(MixturaNuntius));
    si (   !circulus_parare(&auditus_iussa, memoria_iussorum,
               forma->iussa, (i32)magnitudo(MixturaIussum))
        || !circulus_parare(&auditus_nuntii, memoria_nuntiorum,
               forma->nuntii, (i32)magnitudo(MixturaNuntius)))
    {
        redde FALSUM;
    }
    si (!_instrumentum_parare())
    {
        _solvere();
        redde FALSUM;
    }
    auditus_mixtura           = mixtura;
    auditus_momentum_xxxii    = (i32)mixtura_momentum(mixtura);
    auditus_momentum_ultimum  = auditus_momentum_xxxii;
    auditus_momentum_altum    = mixtura_momentum(mixtura)
        - (s64)auditus_momentum_xxxii;
    auditus_desine            = ZEPHYRUM;
    auditus_filum             = stamen_incipere(_filum_soni, NIHIL);
    si (auditus_filum == NIHIL)
    {
        _solvere();
        redde FALSUM;
    }
    si (FAILED(IAudioClient_Start(auditus_cliens)))
    {
        atomus_publicare(&auditus_desine, I);
        (vacuum)SetEvent(auditus_eventus);
        stamen_iungere(auditus_filum);
        auditus_filum = NIHIL;
        _solvere();
        redde FALSUM;
    }
    auditus_apertum = VERUM;
    redde VERUM;
}

vacuum
auditus_claudere (
    vacuum)
{
    si (!auditus_apertum)
    {
        redde;
    }
    /* filum soni iungitur ANTE quam quidquam solvitur: post hoc
     * mixtura iterum vocantis */
    atomus_publicare(&auditus_desine, I);
    (vacuum)SetEvent(auditus_eventus);
    stamen_iungere(auditus_filum);
    auditus_filum = NIHIL;
    (vacuum)IAudioClient_Stop(auditus_cliens);
    _solvere();
    auditus_apertum = FALSUM;
}

b32
auditus_iubere (
    constans MixturaIussum* iussum)
{
    si (!auditus_apertum)
    {
        redde FALSUM;
    }
    redde circulus_scribere(&auditus_iussa, iussum);
}

b32
auditus_nuntium_legere (
    MixturaNuntius* nuntius)
{
    si (!auditus_apertum)
    {
        redde FALSUM;
    }
    redde circulus_legere(&auditus_nuntii, nuntius);
}

s64
auditus_momentum (
    vacuum)
{
    i32 nunc = atomus_legere(&auditus_momentum_xxxii);

    /* circumvolutio XXXII bitorum (XXIV.VIII horae): pars alta crescit */
    si (nunc < auditus_momentum_ultimum)
    {
        auditus_momentum_altum += (s64)0x10000 * (s64)0x10000;
    }
    auditus_momentum_ultimum = nunc;
    redde auditus_momentum_altum + (s64)nunc;
}

i32
auditus_mora (
    vacuum)
{
    redde auditus_apertum ? auditus_latentia : ZEPHYRUM;
}

#endif /* _WIN32 */
