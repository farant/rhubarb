/* pictrix_windows.c - pictrix super Direct3D XI (vide
 * include/pictrix.h; soror: pictrix_posix.c; consilium:
 * project-specs/pictura-gpu-spec.md, gradus I)
 *
 * CATENA: exemplar 'flip' (DXGI_SWAP_EFFECT_FLIP_DISCARD), duo terga.
 * Sub eo pictura GDI fenestrae (WM_PAINT in fenestra_windows.c) non
 * apparet, ergo fenestra et pictrix eandem ansam sine pugna tenent.
 * Si systema 'flip' negat, exemplar vetus (DISCARD) temptatur.
 *
 * META octetos schirmi tenet (R8G8B8A8_UNORM, sine versione sRGB):
 * tabula octetus pro octeto transit.
 *
 * TABULA: triangulum unum quod visum implet, vertices ex numero
 * verticis (nulla copia verticum); visus = rectangulum
 * windows_metam_computare; captor punctualis.
 *
 * VIGIL: stratum D3D11_CREATE_DEVICE_DEBUG partem optionalem Windows
 * ('Graphics Tools') poscit; si deest, machina sine eo creatur.
 *
 * Umbratores HLSL hic manu scripti et in initio per D3DCompile
 * versi: gradus VI consilii linguam unam afferet. */

#ifdef _WIN32
#include "systema_pictrix.h"   /* ANTE latina.h */
#undef RGB                     /* tabula_pixelorum.h suum habet */
#undef MOD_ALT                 /* eventus.h sua habet */
#undef MOD_SHIFT
#endif
/* inclusiones domus EXTRA bracchium _WIN32 (vide fenestra_windows.c) */
#include "pictrix.h"
#include "ansae.h"
#include "windows_nuntii.h"
#include "umbratores_conditi.h"
#include "pictrix_notae.h"
#include "fenestra_tempus.h"

#ifdef _WIN32
#include <stdio.h>
#include <string.h>

#pragma comment(lib, "d3d11")
#pragma comment(lib, "dxgi")
#pragma comment(lib, "dxguid")
#pragma comment(lib, "d3dcompiler")

#define MONITUM_MAXIMUM   4096
#define COPIAE_MAXIMAE    16384
#define TEXTURAE_MAXIMAE  8192
#define APPARATUS_MAXIMI  CXXVIII
#define ERROR_MAXIMUS     DXII
#define HOROLOGII_ANULUS  IV      /* quadra donec responsum venit */
#define SOLVENDAE_MAXIMAE 32768   /* res quae praesentationem
                                   * expectant */

nomen structura {
    ID3D11Buffer* res;
             i32  genus;
             i32  mensura;
             b32  mutabilis;
} Copia;

nomen structura {
             ID3D11Texture2D* res;
    ID3D11ShaderResourceView* visa;
      ID3D11RenderTargetView* meta;       /* meta coloris */
      ID3D11DepthStencilView* profundum;  /* meta profunditatis */
                         i32  latitudo;   /* metae tantum */
                         i32  altitudo;
                         i32  octeti;     /* pictrix_memoria */
} Textura;

nomen structura {
    ID3D11VertexShader* umbrator_verticum;
     ID3D11PixelShader* umbrator_pixelorum;
     ID3D11InputLayout* forma;
                   i32  gressus;
                   i32  gressus_instantiae;
                   i32  mixtio;
                   i32  profunditas;
                   i32  facies;
                   b32  sine_colore;
                   b32  sola_profunditas;
} Apparatus;

/* par signorum temporis loci unius in quadro uno */
nomen structura {
    ID3D11Query* initium;
    ID3D11Query* finis;
            i64  submissio;     /* pulsus processoris */
            b32  clausum;       /* incipere et finire facta */
} Horologium;

nomen structura {
    ID3D11Query* disiunctio;    /* frequentia et an fida */
     Horologium  loci[PICTRIX_HOROLOGIA];
            b32  pendet;        /* responsum nondum lectum */
            i32  notatum;       /* quadrum commentarii */
} HorologiiQuadrum;

structura Pictrix {
                     Piscina* piscina;
                        HWND  ansa;
                ID3D11Device* machina;
         ID3D11DeviceContext* contextus;
              IDXGISwapChain* catena;
      ID3D11RenderTargetView* meta;
             ID3D11InfoQueue* vigil;
          ID3D11VertexShader* umbrator_verticum;
           ID3D11PixelShader* umbrator_pixelorum;
     ID3D11Texture2D* profundum;
      ID3D11DepthStencilView* profundum_visum;
          ID3D11SamplerState* captores[PICTRIX_CAPTORES];
            ID3D11BlendState* mixtiones[PICTRIX_MIXTIONES];
     ID3D11DepthStencilState* profunditates[PICTRIX_PROFUNDITATES];
       ID3D11RasterizerState* facies[PICTRIX_FACIERUM];
                ID3D11Buffer* propria;        /* truncus b3 */
             ID3D11Texture2D* alba;           /* pro loco vacuo */
    ID3D11ShaderResourceView* alba_visa;
                       Ansae  ansae_copiarum;
                       Ansae  ansae_texturarum;
                       Ansae  ansae_apparatuum;
                       Copia* copiae;
                     Textura* texturae;
                   Apparatus* apparatus;
            HorologiiQuadrum  horologia[HOROLOGII_ANULUS];
                         f64  horologii_ms[PICTRIX_HOROLOGIA];
                         i32  quadrum;        /* numerus quadri */
                         s32  horologium_apertum;   /* -1 nullum */
                PictrixNotae  notae;
                         b32  in_quadro;
                         i32  visus_x;        /* pictrix_visum_ponere */
                         i32  visus_y;
                         i32  visus_latitudo; /* 0: meta tota */
                         i32  visus_altitudo;
                         i32  errores;
                   character  error[ERROR_MAXIMUS];
         constans character* umbratorum_sedes;   /* aut NIHIL */
                         i32  umbratores_versi;
             ID3D11Texture2D* textura;
    ID3D11ShaderResourceView* textura_visa;
                         i32  textura_latitudo;
                         i32  textura_altitudo;
                         i32  latitudo;       /* metae, pixela vera */
                         i32  altitudo;
                         b32  sine_mora;
      /* META FIXA (PictrixOptiones): supra 0 meta hanc magnitudinem
       * tenet et nihil praesentatur */
                         i32  fixa_latitudo;
                         i32  fixa_altitudo;
      /* meta CURRENS (pictrix_metam_ponere); fenestra post
       * quadrum_incipere */
      ID3D11RenderTargetView* meta_currens;
      ID3D11DepthStencilView* profundum_currens;
                         i32  currens_latitudo;
                         i32  currens_altitudo;
                         i32  currens_color;       /* ansa aut 0 */
                         i32  currens_profunditas; /* ansa aut 0 */
                         b32  meta_valet;
                    IUnknown** solvendae;
                         i32  solvendarum;
                         i32  amissio;             /* PictrixAmissio */
                         i32  amissio_ficta;       /* restant tot
                                                    * praesentationes;
                                                    * 0 numquam */
                         i32  amissio_post;        /* intervallum
                                                    * amissionum
                                                    * fictarum */
                         i32  amissiones_fictae;   /* restant */
                         b32  refecta;     /* semel saltem restituta */
      /* ex PictrixOptiones: restitutio machinam eandem petit */
                         b32  mollis;
                         b32  vigilans;
                         i32  charta;
};

interior b32
_amissionem_notare (
    Pictrix* p,
    HRESULT  r);

/* rem machinae dimittere: intra quadrum dilata (regula II) */
interior vacuum
_dimittere (
     Pictrix* p,
    IUnknown* res)
{
    si (!res)
    {
        redde;
    }
    si (p->in_quadro && p->solvendae
        && p->solvendarum < SOLVENDAE_MAXIMAE)
    {
        p->solvendae[p->solvendarum++] = res;
        redde;
    }
    (vacuum)IUnknown_Release(res);
}

interior vacuum
_solvendas_solvere (
    Pictrix* p)
{
    i32 k;

    per (k = ZEPHYRUM; p->solvendae && k < p->solvendarum; k++)
    {
        (vacuum)IUnknown_Release(p->solvendae[k]);
    }
    p->solvendarum = ZEPHYRUM;
}

/* meta currens = fenestra cum profunditate sua */
interior vacuum
_metam_fenestrae (
    Pictrix* p)
{
    p->meta_currens         = p->meta;
    p->profundum_currens    = p->profundum_visum;
    p->currens_latitudo     = p->latitudo;
    p->currens_altitudo     = p->altitudo;
    p->currens_color        = ZEPHYRUM;
    p->currens_profunditas  = ZEPHYRUM;
    p->meta_valet           = p->meta != NIHIL;
    p->visus_latitudo       = ZEPHYRUM;
    p->visus_altitudo       = ZEPHYRUM;
}

hic_manens constans character UMBRATORES[] =
    "struct Exitus {\n"
    "    float4 locus : SV_Position;\n"
    "    float2 uv    : TEXCOORD0;\n"
    "};\n"
    "Exitus vertices(uint k : SV_VertexID) {\n"
    "    Exitus e;\n"
    "    float2 p = float2((k << 1) & 2, k & 2);\n"
    "    e.uv    = p;\n"
    "    e.locus = float4(p.x * 2.0 - 1.0, 1.0 - p.y * 2.0,\n"
    "        0.0, 1.0);\n"
    "    return e;\n"
    "}\n"
    "Texture2D    tabula : register(t0);\n"
    "SamplerState captor : register(s0);\n"
    "float4 pixela(Exitus e) : SV_Target {\n"
    "    return tabula.Sample(captor, e.uv);\n"
    "}\n";


/* ==================================================
 * Adiutoria
 * ================================================== */

interior vacuum
_aream_legere (
    constans Pictrix* p,
                 i32* latitudo,
                 i32* altitudo)
{
    RECT area;

    si (p->fixa_latitudo > ZEPHYRUM)
    {
        /* meta fixa: area fenestrae non legitur */
        *latitudo = p->fixa_latitudo;
        *altitudo = p->fixa_altitudo;
        redde;
    }
    *latitudo = ZEPHYRUM;
    *altitudo = ZEPHYRUM;
    si (GetClientRect(p->ansa, &area))
    {
        *latitudo = (i32)(area.right - area.left);
        *altitudo = (i32)(area.bottom - area.top);
    }
}

interior b32
_metam_creare (
    Pictrix* p)
{
    D3D11_TEXTURE2D_DESC  descriptio;
         ID3D11Texture2D* tergum = NIHIL;
                 HRESULT  r;

    r = IDXGISwapChain_GetBuffer(p->catena, ZEPHYRUM,
        &IID_ID3D11Texture2D, (vacuum**)&tergum);
    si (FAILED(r) || !tergum)
    {
        redde FALSUM;
    }
    r = ID3D11Device_CreateRenderTargetView(p->machina,
        (ID3D11Resource*)tergum, NIHIL, &p->meta);
    (vacuum)ID3D11Texture2D_Release(tergum);
    si (FAILED(r) || !p->meta)
    {
        redde FALSUM;
    }
    /* profundum eiusdem magnitudinis: XXXII biti fluitantes, quod
     * profunditas inversa poscit */
    memset(&descriptio, ZEPHYRUM, magnitudo(descriptio));
    descriptio.Width             = (UINT)p->latitudo;
    descriptio.Height            = (UINT)p->altitudo;
    descriptio.MipLevels         = I;
    descriptio.ArraySize         = I;
    descriptio.Format            = DXGI_FORMAT_D32_FLOAT;
    descriptio.SampleDesc.Count  = I;
    descriptio.BindFlags         = D3D11_BIND_DEPTH_STENCIL;
    si (FAILED(ID3D11Device_CreateTexture2D(p->machina, &descriptio,
        NIHIL, &p->profundum)) || !p->profundum)
    {
        redde FALSUM;
    }
    redde SUCCEEDED(ID3D11Device_CreateDepthStencilView(p->machina,
        (ID3D11Resource*)p->profundum, NIHIL, &p->profundum_visum))
        && p->profundum_visum ? VERUM : FALSUM;
}

interior vacuum
_metam_solvere (
    Pictrix* p)
{
    ID3D11DeviceContext_OMSetRenderTargets(p->contextus, ZEPHYRUM,
        NIHIL, NIHIL);
    si (p->profundum_visum)
    {
        (vacuum)ID3D11DepthStencilView_Release(p->profundum_visum);
        p->profundum_visum = NIHIL;
    }
    si (p->profundum)
    {
        (vacuum)ID3D11Texture2D_Release(p->profundum);
        p->profundum = NIHIL;
    }
    si (p->meta)
    {
        (vacuum)ID3D11RenderTargetView_Release(p->meta);
        p->meta = NIHIL;
    }
}

/* metam ad aream fenestrae aptare; FALSUM si area vacua aut fractum */
interior b32
_metam_aptare (
    Pictrix* p)
{
        i32 latitudo;
        i32 altitudo;
    HRESULT r;

    _aream_legere(p, &latitudo, &altitudo);
    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (p->meta && latitudo == p->latitudo && altitudo == p->altitudo)
    {
        redde VERUM;
    }
    _metam_solvere(p);
    r = IDXGISwapChain_ResizeBuffers(p->catena, ZEPHYRUM,
        (UINT)latitudo, (UINT)altitudo, DXGI_FORMAT_UNKNOWN,
        ZEPHYRUM);
    si (FAILED(r))
    {
        (vacuum)_amissionem_notare(p, r);
        redde FALSUM;
    }
    p->latitudo  = latitudo;
    p->altitudo  = altitudo;
    redde _metam_creare(p);
}

interior b32
_machinam_creare (
    Pictrix* p,
        b32  mollis,
        b32  vigil,
        i32  charta)
{
           IDXGIFactory* officina   = NIHIL;
           IDXGIAdapter* adaptator  = NIHIL;
    D3D_FEATURE_LEVEL gradus    = D3D_FEATURE_LEVEL_11_0;
    D3D_FEATURE_LEVEL obtentus;
      D3D_DRIVER_TYPE genus     = mollis ? D3D_DRIVER_TYPE_WARP
                                         : D3D_DRIVER_TYPE_HARDWARE;
              HRESULT r         = E_FAIL;

    si (charta > ZEPHYRUM && !mollis)
    {
        /* charta electa: genus tum ignotum esse debet */
        si (SUCCEEDED(CreateDXGIFactory(&IID_IDXGIFactory,
            (vacuum**)&officina)) && officina)
        {
            (vacuum)IDXGIFactory_EnumAdapters(officina,
                (UINT)(charta - I), &adaptator);
            (vacuum)IDXGIFactory_Release(officina);
        }
        si (!adaptator)
        {
            redde FALSUM;
        }
        genus = D3D_DRIVER_TYPE_UNKNOWN;
    }
    si (vigil)
    {
        r = D3D11CreateDevice(adaptator, genus, NIHIL,
            D3D11_CREATE_DEVICE_DEBUG, &gradus, I, D3D11_SDK_VERSION,
            &p->machina, &obtentus, &p->contextus);
        si (SUCCEEDED(r))
        {
            (vacuum)ID3D11Device_QueryInterface(p->machina,
                &IID_ID3D11InfoQueue, (vacuum**)&p->vigil);
        }
    }
    si (FAILED(r))
    {
        r = D3D11CreateDevice(adaptator, genus, NIHIL, ZEPHYRUM,
            &gradus,
            I, D3D11_SDK_VERSION, &p->machina, &obtentus,
            &p->contextus);
    }
    si (adaptator)
    {
        (vacuum)IDXGIAdapter_Release(adaptator);
    }
    redde SUCCEEDED(r) && p->machina && p->contextus ? VERUM : FALSUM;
}

interior b32
_catenam_creare (
    Pictrix* p)
{
    DXGI_SWAP_CHAIN_DESC  descriptio;
             IDXGIDevice* machina_dxgi = NIHIL;
            IDXGIAdapter* adaptator    = NIHIL;
            IDXGIFactory* officina     = NIHIL;
                 HRESULT  r;

    _aream_legere(p, &p->latitudo, &p->altitudo);
    si (p->latitudo == ZEPHYRUM || p->altitudo == ZEPHYRUM)
    {
        /* fenestra minuta: catena minima, aptatur cum area redit */
        p->latitudo  = I;
        p->altitudo  = I;
    }
    si (FAILED(ID3D11Device_QueryInterface(p->machina,
            &IID_IDXGIDevice, (vacuum**)&machina_dxgi))
        || !machina_dxgi)
    {
        redde FALSUM;
    }
    r = IDXGIDevice_GetAdapter(machina_dxgi, &adaptator);
    (vacuum)IDXGIDevice_Release(machina_dxgi);
    si (FAILED(r) || !adaptator)
    {
        redde FALSUM;
    }
    r = IDXGIAdapter_GetParent(adaptator, &IID_IDXGIFactory,
        (vacuum**)&officina);
    (vacuum)IDXGIAdapter_Release(adaptator);
    si (FAILED(r) || !officina)
    {
        redde FALSUM;
    }

    memset(&descriptio, ZEPHYRUM, magnitudo(descriptio));
    descriptio.BufferDesc.Width   = (UINT)p->latitudo;
    descriptio.BufferDesc.Height  = (UINT)p->altitudo;
    descriptio.BufferDesc.Format  = DXGI_FORMAT_R8G8B8A8_UNORM;
    descriptio.SampleDesc.Count   = I;
    descriptio.BufferUsage        = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    descriptio.BufferCount        = II;
    descriptio.OutputWindow       = p->ansa;
    descriptio.Windowed           = TRUE;
    descriptio.SwapEffect         = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    r = IDXGIFactory_CreateSwapChain(officina,
        (IUnknown*)p->machina, &descriptio, &p->catena);
    si (FAILED(r) || !p->catena)
    {
        p->catena               = NIHIL;
        descriptio.BufferCount  = I;
        descriptio.SwapEffect   = DXGI_SWAP_EFFECT_DISCARD;
        r = IDXGIFactory_CreateSwapChain(officina,
            (IUnknown*)p->machina, &descriptio, &p->catena);
    }
    si (SUCCEEDED(r))
    {
        /* Alt+Enter systematis vetamus: plena visio fenestrae est */
        (vacuum)IDXGIFactory_MakeWindowAssociation(officina, p->ansa,
            DXGI_MWA_NO_ALT_ENTER);
    }
    (vacuum)IDXGIFactory_Release(officina);
    redde SUCCEEDED(r) && p->catena ? VERUM : FALSUM;
}

interior vacuum
_errorem (
               Pictrix* p,
    constans character* nuntius,
    constans character* additum)
{
    i32 longitudo = (i32)strlen(nuntius);
    i32 reliquum;

    p->errores++;
    si (longitudo > ERROR_MAXIMUS - I)
    {
        longitudo = ERROR_MAXIMUS - I;
    }
    memcpy(p->error, nuntius, longitudo);
    p->error[longitudo] = '\0';
    si (!additum || longitudo + III >= ERROR_MAXIMUS)
    {
        redde;
    }
    memcpy(p->error + longitudo, ": ", II);
    longitudo += II;
    reliquum   = (i32)strlen(additum);
    si (reliquum > ERROR_MAXIMUS - I - longitudo)
    {
        reliquum = ERROR_MAXIMUS - I - longitudo;
    }
    memcpy(p->error + longitudo, additum, reliquum);
    p->error[longitudo + reliquum] = '\0';
}

/* ansa soluta quae nulla est. Post machinam refectam priores irritae
 * sunt: qui eam serius solvit non errat */
interior vacuum
_falsam_solutam (
               Pictrix* p,
    constans character* nuntius)
{
    si (!p->refecta)
    {
        _errorem(p, nuntius, NIHIL);
    }
}

/* @r: responsum quod defecit (aut S_OK: machina ipsa rogatur). Causa
 * prima manet. VERUM si machina amissa est */
interior b32
_amissionem_notare (
    Pictrix* p,
    HRESULT  r)
{
    character codex[XXXII];
      HRESULT causa;

    si (p->amissio != PICTRIX_AMISSIO_NULLA)
    {
        redde VERUM;
    }
    causa = ID3D11Device_GetDeviceRemovedReason(p->machina);
    si (causa == S_OK)
    {
        si (r != DXGI_ERROR_DEVICE_REMOVED
            && r != DXGI_ERROR_DEVICE_RESET
            && r != DXGI_ERROR_DEVICE_HUNG
            && r != DXGI_ERROR_DRIVER_INTERNAL_ERROR)
        {
            redde FALSUM;       /* aliud defecit; machina adest */
        }
        causa = r;
    }
    commutatio (causa)
    {
        casus DXGI_ERROR_DEVICE_HUNG:
            p->amissio = PICTRIX_AMISSIO_SUSPENSA;
            frange;
        casus DXGI_ERROR_DEVICE_REMOVED:
            p->amissio = PICTRIX_AMISSIO_SUBLATA;
            frange;
        casus DXGI_ERROR_DEVICE_RESET:
            p->amissio = PICTRIX_AMISSIO_RESTITUTA;
            frange;
        casus DXGI_ERROR_DRIVER_INTERNAL_ERROR:
            p->amissio = PICTRIX_AMISSIO_RECTORIS;
            frange;
        ordinarius:
            p->amissio = PICTRIX_AMISSIO_IGNOTA;
            frange;
    }
    sprintf(codex, "0x%08lX", (insignatus longus)causa);
    _errorem(p, "machina amissa", codex);
    redde VERUM;
}

/* res nova creari licet? Machina amissa: negatur, error numeratur */
interior b32
_adest (
               Pictrix* p,
    constans character* titulus)
{
    si (p->amissio == PICTRIX_AMISSIO_NULLA)
    {
        redde VERUM;
    }
    _errorem(p, "machina amissa, res non creatur", titulus);
    redde FALSUM;
}

/* titulus rei in vigile et in instrumentis (RenderDoc, PIX) */
interior vacuum
_nominare (
     ID3D11DeviceChild* res,
    constans character* titulus)
{
    si (res && titulus)
    {
        (vacuum)ID3D11DeviceChild_SetPrivateData(res,
            &WKPDID_D3DDebugObjectName, (UINT)strlen(titulus),
            titulus);
    }
}

/* codex umbratoris; si non vertitur, textus compilatoris in errorem */
interior ID3DBlob*
_umbratorem_vertere (
               Pictrix* p,
    constans character* fons,
    constans character* titulus,
    constans character* introitus,
    constans character* scopus)
{
    ID3DBlob* codex   = NIHIL;
    ID3DBlob* errores = NIHIL;

    (vacuum)D3DCompile(fons, strlen(fons), titulus, NIHIL, NIHIL,
        introitus, scopus, D3DCOMPILE_WARNINGS_ARE_ERRORS, ZEPHYRUM,
        &codex, &errores);
    si (!codex)
    {
        _errorem(p, "umbrator non vertitur", errores
            ? (constans character*)ID3D10Blob_GetBufferPointer(errores)
            : introitus);
    }
    si (errores)
    {
        (vacuum)ID3D10Blob_Release(errores);
    }
    redde codex;
}

/* COMPILATOR IPSE: signum temporis et mensura ex capite plagulae
 * d3dcompiler oneratae. Systema renovatum compilatorem mutare potest,
 * et tum omnia iterum vertuntur. Rector chartae hic nihil valet:
 * codex DXBC ab eo non pendet. FALSUM si legi non potest (tum nihil
 * conditur) */
interior b32
_compilatorem_nominare (
    character* titulus)
{
    constans IMAGE_DOS_HEADER* dos = (constans IMAGE_DOS_HEADER*)
        (constans vacuum*)GetModuleHandleA(D3DCOMPILER_DLL_A);
    constans IMAGE_NT_HEADERS* nt;

    si (!dos || dos->e_magic != IMAGE_DOS_SIGNATURE)
    {
        redde FALSUM;
    }
    nt = (constans IMAGE_NT_HEADERS*)(constans vacuum*)(
        (constans character*)dos + dos->e_lfanew);
    si (nt->Signature != IMAGE_NT_SIGNATURE)
    {
        redde FALSUM;
    }
    sprintf(titulus, "%s %08lx %08lx %08lx", D3DCOMPILER_DLL_A,
        nt->FileHeader.TimeDateStamp, nt->OptionalHeader.SizeOfImage,
        nt->OptionalHeader.CheckSum);
    redde VERUM;
}

#define CLAVIS_PARTES  VI

/* codicem umbratoris ex condito, aut verte et conde */
interior ID3DBlob*
_umbratorem_parare (
               Pictrix* p,
    constans character* fons,
    constans character* titulus,
    constans character* introitus,
    constans character* scopus)
{
    character  compilator[CXXVIII];
    character  vexilla[XXXII];
       chorda  partes[CLAVIS_PARTES];
       chorda  conditus;
     ID3DBlob* codex   = NIHIL;
      Piscina* piscina = p->umbratorum_sedes
          && _compilatorem_nominare(compilator)
          ? piscina_generare_dynamicum("pictrix_umbrator", 262144)
          : NIHIL;

    si (piscina)
    {
        sprintf(vexilla, "%08x",
            (insignatus)D3DCOMPILE_WARNINGS_ARE_ERRORS);
        partes[0]    = chorda_ex_literis("Direct3D DXBC", piscina);
        partes[I]    = chorda_ex_literis(compilator, piscina);
        partes[II]   = chorda_ex_literis(vexilla, piscina);
        partes[III]  = chorda_ex_literis(introitus, piscina);
        partes[IV]   = chorda_ex_literis(scopus, piscina);
        partes[V]    = chorda_ex_literis(fons, piscina);
        si (umbratores_conditi_legere(p->umbratorum_sedes, partes,
                CLAVIS_PARTES, piscina, &conditus)
            && SUCCEEDED(D3DCreateBlob(conditus.mensura, &codex)))
        {
            memcpy(ID3D10Blob_GetBufferPointer(codex), conditus.datum,
                conditus.mensura);
            piscina_destruere(piscina);
            redde codex;
        }
    }
    commentarius_incipere(p->notae.linea, "umbratorem vertere");
    codex = _umbratorem_vertere(p, fons, titulus, introitus, scopus);
    commentarius_finire(p->notae.linea);
    p->umbratores_versi++;
    si (piscina)
    {
        si (codex)
        {
            conditus.datum    = (i8*)ID3D10Blob_GetBufferPointer(codex);
            conditus.mensura  = (i32)ID3D10Blob_GetBufferSize(codex);
            (vacuum)umbratores_conditi_scribere(p->umbratorum_sedes,
                (i32)GetCurrentProcessId(), partes, CLAVIS_PARTES,
                conditus);
        }
        piscina_destruere(piscina);
    }
    redde codex;
}

i32
pictrix_umbratores_versi (
    constans Pictrix* p)
{
    redde p ? p->umbratores_versi : ZEPHYRUM;
}

interior b32
_captorem_creare (
    Pictrix* p,
        i32  locus,
        b32  linearis,
        b32  repetens)
{
    D3D11_SAMPLER_DESC descriptio;
                   i32 modus = repetens ? D3D11_TEXTURE_ADDRESS_WRAP
                                        : D3D11_TEXTURE_ADDRESS_CLAMP;

    memset(&descriptio, ZEPHYRUM, magnitudo(descriptio));
    descriptio.Filter          = linearis
        ? D3D11_FILTER_MIN_MAG_MIP_LINEAR
        : D3D11_FILTER_MIN_MAG_MIP_POINT;
    descriptio.AddressU        = modus;
    descriptio.AddressV        = modus;
    descriptio.AddressW        = modus;
    descriptio.ComparisonFunc  = D3D11_COMPARISON_NEVER;
    descriptio.MaxLOD          = D3D11_FLOAT32_MAX;
    redde SUCCEEDED(ID3D11Device_CreateSamplerState(p->machina,
        &descriptio, &p->captores[locus])) ? VERUM : FALSUM;
}

interior b32
_mixtionem_creare (
    Pictrix* p,
        i32  locus)
{
    D3D11_BLEND_DESC descriptio;

    memset(&descriptio, ZEPHYRUM, magnitudo(descriptio));
    descriptio.RenderTarget[0].RenderTargetWriteMask =
        D3D11_COLOR_WRITE_ENABLE_ALL;
    descriptio.RenderTarget[0].BlendEnable =
        locus != PICTRIX_MIXTIO_NULLA;
    /* ALPHA rectum: fons * a + subiectum * (1 - a) */
    descriptio.RenderTarget[0].SrcBlend = locus == PICTRIX_MIXTIO_ALPHA
        ? D3D11_BLEND_SRC_ALPHA : D3D11_BLEND_ONE;
    descriptio.RenderTarget[0].DestBlend =
        locus == PICTRIX_MIXTIO_ALPHA ? D3D11_BLEND_INV_SRC_ALPHA
        : locus == PICTRIX_MIXTIO_ADDITA ? D3D11_BLEND_ONE
        : D3D11_BLEND_ZERO;
    descriptio.RenderTarget[0].BlendOp         = D3D11_BLEND_OP_ADD;
    descriptio.RenderTarget[0].SrcBlendAlpha   = D3D11_BLEND_ONE;
    descriptio.RenderTarget[0].DestBlendAlpha  =
        locus == PICTRIX_MIXTIO_ALPHA ? D3D11_BLEND_INV_SRC_ALPHA
        : locus == PICTRIX_MIXTIO_ADDITA ? D3D11_BLEND_ONE
        : D3D11_BLEND_ZERO;
    descriptio.RenderTarget[0].BlendOpAlpha    = D3D11_BLEND_OP_ADD;
    redde SUCCEEDED(ID3D11Device_CreateBlendState(p->machina,
        &descriptio, &p->mixtiones[locus])) ? VERUM : FALSUM;
}

/* profunditas inversa: propius = maius, ergo MAIUS; aequa non
 * vincit (prior manet, ut in pictore programmato) */
interior b32
_profunditatem_creare (
    Pictrix* p,
        i32  locus)
{
    D3D11_DEPTH_STENCIL_DESC descriptio;

    memset(&descriptio, ZEPHYRUM, magnitudo(descriptio));
    descriptio.DepthEnable     = locus != PICTRIX_PROFUNDITAS_NULLA;
    descriptio.DepthWriteMask  =
        locus == PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT
            || locus == PICTRIX_PROFUNDITAS_SCRIBIT
        ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
    descriptio.DepthFunc       = locus == PICTRIX_PROFUNDITAS_SCRIBIT
        ? D3D11_COMPARISON_ALWAYS
        : locus == PICTRIX_PROFUNDITAS_PROBAT_AEQUAM
        ? D3D11_COMPARISON_GREATER_EQUAL : D3D11_COMPARISON_GREATER;
    redde SUCCEEDED(ID3D11Device_CreateDepthStencilState(p->machina,
        &descriptio, &p->profunditates[locus])) ? VERUM : FALSUM;
}

/* facies anterior: ordo contra horas (ut glTF et stereometria) */
interior b32
_faciem_creare (
    Pictrix* p,
        i32  locus)
{
    D3D11_RASTERIZER_DESC descriptio;

    memset(&descriptio, ZEPHYRUM, magnitudo(descriptio));
    descriptio.FillMode               = D3D11_FILL_SOLID;
    descriptio.CullMode               = locus == PICTRIX_FACIES_AMBAE
        ? D3D11_CULL_NONE
        : locus == PICTRIX_FACIES_POSTERIOR ? D3D11_CULL_FRONT
        : D3D11_CULL_BACK;
    descriptio.FrontCounterClockwise  = TRUE;
    descriptio.DepthClipEnable        = TRUE;
    redde SUCCEEDED(ID3D11Device_CreateRasterizerState(p->machina,
        &descriptio, &p->facies[locus])) ? VERUM : FALSUM;
}

interior b32
_horologia_creare (
    Pictrix* p)
{
    D3D11_QUERY_DESC descriptio;
                 i32 q;
                 i32 k;

    memset(&descriptio, ZEPHYRUM, magnitudo(descriptio));
    per (q = ZEPHYRUM; q < HOROLOGII_ANULUS; q++)
    {
        descriptio.Query = D3D11_QUERY_TIMESTAMP_DISJOINT;
        si (FAILED(ID3D11Device_CreateQuery(p->machina, &descriptio,
            &p->horologia[q].disiunctio)))
        {
            redde FALSUM;
        }
        descriptio.Query = D3D11_QUERY_TIMESTAMP;
        per (k = ZEPHYRUM; k < PICTRIX_HOROLOGIA; k++)
        {
            si (FAILED(ID3D11Device_CreateQuery(p->machina,
                    &descriptio, &p->horologia[q].loci[k].initium))
                || FAILED(ID3D11Device_CreateQuery(p->machina,
                    &descriptio, &p->horologia[q].loci[k].finis)))
            {
                redde FALSUM;
            }
        }
    }
    per (k = ZEPHYRUM; k < PICTRIX_HOROLOGIA; k++)
    {
        p->horologii_ms[k] = -1.0;
    }
    p->horologium_apertum = -1;
    redde VERUM;
}

/* res fixae: umbratores tabulae, captores, mixtiones, profunditates,
 * facies, truncus proprius, horologia, tabulae ansarum (regula X:
 * nihil horum in ludo creatur) */
interior b32
_res_creare (
    Pictrix* p)
{
         D3D11_BUFFER_DESC  truncus;
      D3D11_TEXTURE2D_DESC  alba;
    D3D11_SUBRESOURCE_DATA  initium;
                  ID3DBlob* codex;
                   HRESULT  r;
                       i32  pixelum_album = 0xFFFFFFFFu;
                       i32  k;

    codex = _umbratorem_parare(p, UMBRATORES, "pictrix", "vertices",
        "vs_4_0");
    si (!codex)
    {
        redde FALSUM;
    }
    r = ID3D11Device_CreateVertexShader(p->machina,
        ID3D10Blob_GetBufferPointer(codex),
        ID3D10Blob_GetBufferSize(codex), NIHIL,
        &p->umbrator_verticum);
    (vacuum)ID3D10Blob_Release(codex);
    si (FAILED(r))
    {
        redde FALSUM;
    }
    codex = _umbratorem_parare(p, UMBRATORES, "pictrix", "pixela",
        "ps_4_0");
    si (!codex)
    {
        redde FALSUM;
    }
    r = ID3D11Device_CreatePixelShader(p->machina,
        ID3D10Blob_GetBufferPointer(codex),
        ID3D10Blob_GetBufferSize(codex), NIHIL,
        &p->umbrator_pixelorum);
    (vacuum)ID3D10Blob_Release(codex);
    si (FAILED(r))
    {
        redde FALSUM;
    }

    per (k = ZEPHYRUM; k < PICTRIX_CAPTORES; k++)
    {
        si (!_captorem_creare(p, k,
            k == PICTRIX_CAPTOR_LINEARIS
                || k == PICTRIX_CAPTOR_LINEARIS_REPETENS,
            k == PICTRIX_CAPTOR_PUNCTUM_REPETENS
                || k == PICTRIX_CAPTOR_LINEARIS_REPETENS))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < PICTRIX_MIXTIONES; k++)
    {
        si (!_mixtionem_creare(p, k))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < PICTRIX_PROFUNDITATES; k++)
    {
        si (!_profunditatem_creare(p, k))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < PICTRIX_FACIERUM; k++)
    {
        si (!_faciem_creare(p, k))
        {
            redde FALSUM;
        }
    }

    memset(&truncus, ZEPHYRUM, magnitudo(truncus));
    truncus.ByteWidth       = PICTRIX_PROPRIA_MAXIMA;
    truncus.Usage           = D3D11_USAGE_DYNAMIC;
    truncus.BindFlags       = D3D11_BIND_CONSTANT_BUFFER;
    truncus.CPUAccessFlags  = D3D11_CPU_ACCESS_WRITE;
    si (FAILED(ID3D11Device_CreateBuffer(p->machina, &truncus, NIHIL,
        &p->propria)))
    {
        redde FALSUM;
    }
    _nominare((ID3D11DeviceChild*)p->propria, "pictrix: propria");

    /* locus texturae vacuus ALBUS legitur (ut materia Statuae sine
     * textura), numquam textura pictionis prioris */
    memset(&alba, ZEPHYRUM, magnitudo(alba));
    alba.Width             = I;
    alba.Height            = I;
    alba.MipLevels         = I;
    alba.ArraySize         = I;
    alba.Format            = DXGI_FORMAT_R8G8B8A8_UNORM;
    alba.SampleDesc.Count  = I;
    alba.Usage             = D3D11_USAGE_IMMUTABLE;
    alba.BindFlags         = D3D11_BIND_SHADER_RESOURCE;
    memset(&initium, ZEPHYRUM, magnitudo(initium));
    initium.pSysMem      = &pixelum_album;
    initium.SysMemPitch  = (UINT)magnitudo(i32);
    si (FAILED(ID3D11Device_CreateTexture2D(p->machina, &alba,
            &initium, &p->alba))
        || FAILED(ID3D11Device_CreateShaderResourceView(p->machina,
            (ID3D11Resource*)p->alba, NIHIL, &p->alba_visa)))
    {
        redde FALSUM;
    }
    _nominare((ID3D11DeviceChild*)p->alba, "pictrix: alba");

    si (p->copiae)
    {
        /* restitutio: tabulae iam adsunt, et generationes ansarum
         * manere debent, ne ansa vetus rem novam nominet */
        redde _horologia_creare(p);
    }

    p->copiae = (Copia*)piscina_allocare_ordinatum(p->piscina,
        (memoriae_index)COPIAE_MAXIMAE * magnitudo(Copia), VIII);
    p->texturae = (Textura*)piscina_allocare_ordinatum(p->piscina,
        (memoriae_index)TEXTURAE_MAXIMAE * magnitudo(Textura), VIII);
    p->apparatus = (Apparatus*)piscina_allocare_ordinatum(p->piscina,
        (memoriae_index)APPARATUS_MAXIMI * magnitudo(Apparatus), VIII);
    si (!p->copiae || !p->texturae || !p->apparatus)
    {
        redde FALSUM;
    }
    /* piscina memoriam non purgat: ansa nova locum suum vacuum
     * exspectat (visae quae non creantur solvi non debent) */
    memset(p->copiae, ZEPHYRUM,
        (memoriae_index)COPIAE_MAXIMAE * magnitudo(Copia));
    memset(p->texturae, ZEPHYRUM,
        (memoriae_index)TEXTURAE_MAXIMAE * magnitudo(Textura));
    memset(p->apparatus, ZEPHYRUM,
        (memoriae_index)APPARATUS_MAXIMI * magnitudo(Apparatus));
    redde ansae_initiare(&p->ansae_copiarum, p->piscina,
            COPIAE_MAXIMAE)
        && ansae_initiare(&p->ansae_texturarum, p->piscina,
            TEXTURAE_MAXIMAE)
        && ansae_initiare(&p->ansae_apparatuum, p->piscina,
            APPARATUS_MAXIMI)
        && _horologia_creare(p);
}

interior vacuum
_texturam_solvere (
    Pictrix* p)
{
    si (p->textura_visa)
    {
        (vacuum)ID3D11ShaderResourceView_Release(p->textura_visa);
        p->textura_visa = NIHIL;
    }
    si (p->textura)
    {
        (vacuum)ID3D11Texture2D_Release(p->textura);
        p->textura = NIHIL;
    }
    p->textura_latitudo  = ZEPHYRUM;
    p->textura_altitudo  = ZEPHYRUM;
}

interior b32
_texturam_parare (
    Pictrix* p,
        i32  latitudo,
        i32  altitudo)
{
    D3D11_TEXTURE2D_DESC descriptio;

    si (p->textura && p->textura_latitudo == latitudo
        && p->textura_altitudo == altitudo)
    {
        redde VERUM;
    }
    _texturam_solvere(p);
    memset(&descriptio, ZEPHYRUM, magnitudo(descriptio));
    descriptio.Width             = (UINT)latitudo;
    descriptio.Height            = (UINT)altitudo;
    descriptio.MipLevels         = I;
    descriptio.ArraySize         = I;
    descriptio.Format            = DXGI_FORMAT_R8G8B8A8_UNORM;
    descriptio.SampleDesc.Count  = I;
    descriptio.Usage             = D3D11_USAGE_DYNAMIC;
    descriptio.BindFlags         = D3D11_BIND_SHADER_RESOURCE;
    descriptio.CPUAccessFlags    = D3D11_CPU_ACCESS_WRITE;
    si (FAILED(ID3D11Device_CreateTexture2D(p->machina, &descriptio,
        NIHIL, &p->textura)) || !p->textura)
    {
        p->textura = NIHIL;
        redde FALSUM;
    }
    si (FAILED(ID3D11Device_CreateShaderResourceView(p->machina,
        (ID3D11Resource*)p->textura, NIHIL, &p->textura_visa))
        || !p->textura_visa)
    {
        _texturam_solvere(p);
        redde FALSUM;
    }
    p->textura_latitudo  = latitudo;
    p->textura_altitudo  = altitudo;
    redde VERUM;
}

/* monitum gravitatis 'monitum' aut peioris, index inter talia;
 * copia SIZE_T ut D3D11_MESSAGE recte ordinetur */
interior constans D3D11_MESSAGE*
_monitum (
    Pictrix* p,
        i32  index,
     SIZE_T* copia,
     SIZE_T  capacitas)
{
    UINT64 numerus;
    UINT64 k;
       i32 inventa = ZEPHYRUM;

    si (!p->vigil)
    {
        redde NIHIL;
    }
    numerus = ID3D11InfoQueue_GetNumStoredMessages(p->vigil);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
               SIZE_T  longitudo = ZEPHYRUM;
        D3D11_MESSAGE* nuntius   = (D3D11_MESSAGE*)copia;

        (vacuum)ID3D11InfoQueue_GetMessage(p->vigil, k, NIHIL,
            &longitudo);
        si (longitudo == ZEPHYRUM || longitudo > capacitas)
        {
            perge;
        }
        si (FAILED(ID3D11InfoQueue_GetMessage(p->vigil, k, nuntius,
            &longitudo)))
        {
            perge;
        }
        si (nuntius->Severity > D3D11_MESSAGE_SEVERITY_WARNING)
        {
            perge;
        }
        si (inventa == index)
        {
            redde nuntius;
        }
        inventa++;
    }
    redde NIHIL;
}


/* ==================================================
 * Horologia machinae
 * ================================================== */

/* pars integra et reliquum separatim: productum non redundat */
interior i64
_nanosecundae (
    UINT64  pulsus,
    UINT64  frequentia)
{
    redde (i64)(pulsus / frequentia * 1000000000u
        + pulsus % frequentia * 1000000000u / frequentia);
}

/* responsa quadri veteris legere, si iam adsunt; aliter valores
 * priores manent (machina nondum respondit: nihil expectamus) */
interior vacuum
_horologia_legere (
             Pictrix* p,
    HorologiiQuadrum* h)
{
    D3D11_QUERY_DATA_TIMESTAMP_DISJOINT disiunctio;
                                    i32 k;

    h->pendet = FALSUM;
    si (ID3D11DeviceContext_GetData(p->contextus,
            (ID3D11Asynchronous*)h->disiunctio, &disiunctio,
            (UINT)magnitudo(disiunctio), ZEPHYRUM) != S_OK
        || disiunctio.Disjoint || disiunctio.Frequency == ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < PICTRIX_HOROLOGIA; k++)
    {
        UINT64 initium = ZEPHYRUM;
        UINT64 finis   = ZEPHYRUM;

        si (!h->loci[k].clausum)
        {
            perge;
        }
        si (ID3D11DeviceContext_GetData(p->contextus,
                (ID3D11Asynchronous*)h->loci[k].initium, &initium,
                (UINT)magnitudo(initium), ZEPHYRUM) == S_OK
            && ID3D11DeviceContext_GetData(p->contextus,
                (ID3D11Asynchronous*)h->loci[k].finis, &finis,
                (UINT)magnitudo(finis), ZEPHYRUM) == S_OK
            && finis >= initium)
        {
            p->horologii_ms[k] = (f64)(finis - initium) * 1000.0
                / (f64)disiunctio.Frequency;
            pictrix_notae_transitum_addere(&p->notae, k,
                h->loci[k].submissio,
                _nanosecundae(initium, disiunctio.Frequency),
                _nanosecundae(finis, disiunctio.Frequency));
        }
    }
    pictrix_notae_transitus_claudere(&p->notae, h->notatum);
}

interior vacuum
_horologia_quadrum_incipere (
    Pictrix* p)
{
    HorologiiQuadrum* h;
                 i32  k;

    p->quadrum++;
    h = &p->horologia[p->quadrum % HOROLOGII_ANULUS];
    si (h->pendet)
    {
        _horologia_legere(p, h);
    }
    per (k = ZEPHYRUM; k < PICTRIX_HOROLOGIA; k++)
    {
        h->loci[k].clausum = FALSUM;
    }
    p->horologium_apertum  = -1;
    h->notatum             = commentarius_quadri_numerus(
        p->notae.commentarius);
    ID3D11DeviceContext_Begin(p->contextus,
        (ID3D11Asynchronous*)h->disiunctio);
}

interior vacuum
_horologia_quadrum_finire (
    Pictrix* p)
{
    HorologiiQuadrum* h = &p->horologia[p->quadrum % HOROLOGII_ANULUS];

    si (!p->in_quadro)
    {
        redde;
    }
    si (p->horologium_apertum >= 0)
    {
        pictrix_horologium_finire(p, (i32)p->horologium_apertum);
    }
    ID3D11DeviceContext_End(p->contextus,
        (ID3D11Asynchronous*)h->disiunctio);
    h->pendet = VERUM;
}

interior vacuum
_copiam_tollere (
    Pictrix* p,
        s32  index)
{
    _dimittere(p, (IUnknown*)p->copiae[index].res);
    memset(&p->copiae[index], ZEPHYRUM, magnitudo(Copia));
}

interior vacuum
_texturam_tollere (
    Pictrix* p,
        s32  index)
{
    _dimittere(p, (IUnknown*)p->texturae[index].meta);
    _dimittere(p, (IUnknown*)p->texturae[index].profundum);
    _dimittere(p, (IUnknown*)p->texturae[index].visa);
    _dimittere(p, (IUnknown*)p->texturae[index].res);
    memset(&p->texturae[index], ZEPHYRUM, magnitudo(Textura));
}

interior vacuum
_apparatum_tollere (
    Pictrix* p,
        s32  index)
{
    Apparatus* a = &p->apparatus[index];

    _dimittere(p, (IUnknown*)a->forma);
    _dimittere(p, (IUnknown*)a->umbrator_pixelorum);
    _dimittere(p, (IUnknown*)a->umbrator_verticum);
    memset(a, ZEPHYRUM, magnitudo(Apparatus));
}

/* res a vocante relictas solvere; reddit quot fuerint */
interior i32
_relictas_tollere (
    Pictrix* p)
{
    i32 relictae = pictrix_res_vivae(p);
    i32 ansa;

    dum ((ansa = ansae_viva(&p->ansae_copiarum, ZEPHYRUM)) != ZEPHYRUM)
    {
        _copiam_tollere(p, ansae_index(&p->ansae_copiarum, ansa));
        (vacuum)ansae_solvere(&p->ansae_copiarum, ansa);
    }
    dum ((ansa = ansae_viva(&p->ansae_texturarum, ZEPHYRUM))
        != ZEPHYRUM)
    {
        _texturam_tollere(p, ansae_index(&p->ansae_texturarum, ansa));
        (vacuum)ansae_solvere(&p->ansae_texturarum, ansa);
    }
    dum ((ansa = ansae_viva(&p->ansae_apparatuum, ZEPHYRUM))
        != ZEPHYRUM)
    {
        _apparatum_tollere(p,
            ansae_index(&p->ansae_apparatuum, ansa));
        (vacuum)ansae_solvere(&p->ansae_apparatuum, ansa);
    }
    redde relictae;
}

interior vacuum
_fixas_tollere (
    Pictrix* p)
{
    i32 q;
    i32 k;

    per (q = ZEPHYRUM; q < HOROLOGII_ANULUS; q++)
    {
        si (p->horologia[q].disiunctio)
        {
            (vacuum)ID3D11Query_Release(p->horologia[q].disiunctio);
        }
        per (k = ZEPHYRUM; k < PICTRIX_HOROLOGIA; k++)
        {
            si (p->horologia[q].loci[k].initium)
            {
                (vacuum)ID3D11Query_Release(
                    p->horologia[q].loci[k].initium);
            }
            si (p->horologia[q].loci[k].finis)
            {
                (vacuum)ID3D11Query_Release(
                    p->horologia[q].loci[k].finis);
            }
        }
    }
    si (p->alba_visa)
    {
        (vacuum)ID3D11ShaderResourceView_Release(p->alba_visa);
    }
    si (p->alba)
    {
        (vacuum)ID3D11Texture2D_Release(p->alba);
    }
    si (p->propria)
    {
        (vacuum)ID3D11Buffer_Release(p->propria);
    }
    per (k = ZEPHYRUM; k < PICTRIX_FACIERUM; k++)
    {
        si (p->facies[k])
        {
            (vacuum)ID3D11RasterizerState_Release(p->facies[k]);
        }
    }
    per (k = ZEPHYRUM; k < PICTRIX_PROFUNDITATES; k++)
    {
        si (p->profunditates[k])
        {
            (vacuum)ID3D11DepthStencilState_Release(
                p->profunditates[k]);
        }
    }
    per (k = ZEPHYRUM; k < PICTRIX_MIXTIONES; k++)
    {
        si (p->mixtiones[k])
        {
            (vacuum)ID3D11BlendState_Release(p->mixtiones[k]);
        }
    }
    per (k = ZEPHYRUM; k < PICTRIX_CAPTORES; k++)
    {
        si (p->captores[k])
        {
            (vacuum)ID3D11SamplerState_Release(p->captores[k]);
        }
    }
}


/* ==================================================
 * Creatio / Destructio
 * ================================================== */

Pictrix*
pictrix_creare (
                     Piscina* piscina,
                    Fenestra* fenestra,
    constans PictrixOptiones* optiones)
{
    PictrixOptiones  nullae;
            Pictrix* p;

    si (!piscina || !fenestra)
    {
        redde NIHIL;
    }
    memset(&nullae, ZEPHYRUM, magnitudo(nullae));
    si (!optiones)
    {
        optiones = &nullae;
    }
    si (   (   optiones->latitudo != ZEPHYRUM
            || optiones->altitudo != ZEPHYRUM)
        && (   optiones->latitudo == ZEPHYRUM
            || optiones->altitudo == ZEPHYRUM
            || optiones->latitudo > PICTRIX_META_FIXA_MAXIMA
            || optiones->altitudo > PICTRIX_META_FIXA_MAXIMA))
    {
        redde NIHIL;        /* meta fixa: magnitudo non valet */
    }
    p = (Pictrix*)piscina_allocare_ordinatum(piscina,
        magnitudo(Pictrix), VIII);
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(Pictrix));
    p->piscina    = piscina;
    p->ansa       = (HWND)fenestra_obtinere_tractationem_nativam(
        fenestra);
    p->sine_mora  = optiones->sine_mora;
    p->amissio_ficta      = optiones->amissio_ficta;
    p->amissio_post       = optiones->amissio_ficta;
    p->amissiones_fictae  = optiones->amissiones_fictae;
    p->mollis             = optiones->mollis;
    p->vigilans           = optiones->vigil;
    p->charta             = optiones->charta;
    p->fixa_latitudo  = optiones->latitudo;
    p->fixa_altitudo  = optiones->altitudo;
    si (optiones->umbratorum_sedes)
    {
        p->umbratorum_sedes = chorda_ut_cstr(chorda_ex_literis(
            optiones->umbratorum_sedes, piscina), piscina);
    }
    p->solvendae  = (IUnknown**)piscina_allocare_ordinatum(piscina,
        (memoriae_index)SOLVENDAE_MAXIMAE * magnitudo(IUnknown*),
        VIII);
    si (!p->ansa || !p->solvendae
        || !_machinam_creare(p, optiones->mollis, optiones->vigil,
               optiones->charta)
        || !_catenam_creare(p)
        || !_metam_creare(p)
        || !_res_creare(p))
    {
        (vacuum)pictrix_destruere(p);
        redde NIHIL;
    }
    redde p;
}

/* res machinae omnes et machinam ipsam solvere. Redde: res a vocante
 * relictae et quae machinam adhuc tenent */
interior i32
_omnia_tollere (
    Pictrix* p)
{
    i32 viva     = ZEPHYRUM;
    i32 relictae = ZEPHYRUM;

    si (p->contextus)
    {
        ID3D11DeviceContext_ClearState(p->contextus);
    }
    si (p->copiae && p->texturae && p->apparatus)
    {
        relictae = _relictas_tollere(p);
    }
    _solvendas_solvere(p);
    _fixas_tollere(p);
    _texturam_solvere(p);
    si (p->umbrator_pixelorum)
    {
        (vacuum)ID3D11PixelShader_Release(p->umbrator_pixelorum);
    }
    si (p->umbrator_verticum)
    {
        (vacuum)ID3D11VertexShader_Release(p->umbrator_verticum);
    }
    si (p->contextus)
    {
        _metam_solvere(p);
    }
    si (p->catena)
    {
        (vacuum)IDXGISwapChain_Release(p->catena);
    }
    si (p->vigil)
    {
        (vacuum)ID3D11InfoQueue_Release(p->vigil);
    }
    si (p->contextus)
    {
        /* solutio dilata machinae nunc fit, ne numerus fallat */
        ID3D11DeviceContext_Flush(p->contextus);
        (vacuum)ID3D11DeviceContext_Release(p->contextus);
    }
    si (p->machina)
    {
        viva = (i32)ID3D11Device_Release(p->machina);
    }
    redde viva + relictae;
}

i32
pictrix_destruere (
    Pictrix* p)
{
    i32 relictae;

    si (!p)
    {
        redde ZEPHYRUM;
    }
    relictae = _omnia_tollere(p);
    memset(p, ZEPHYRUM, magnitudo(Pictrix));
    redde relictae;
}

/* omnia solvere, sed quae machinae non sunt servare: optiones,
 * tabulae ansarum, errores, causa amissionis */
interior vacuum
_denudare (
    Pictrix* p)
{
    Pictrix vetus;

    p->in_quadro = FALSUM;      /* nihil iam differtur */
    (vacuum)_omnia_tollere(p);
    vetus = *p;
    memset(p, ZEPHYRUM, magnitudo(Pictrix));
    p->piscina            = vetus.piscina;
    p->ansa               = vetus.ansa;
    p->ansae_copiarum     = vetus.ansae_copiarum;
    p->ansae_texturarum   = vetus.ansae_texturarum;
    p->ansae_apparatuum   = vetus.ansae_apparatuum;
    p->copiae             = vetus.copiae;
    p->texturae           = vetus.texturae;
    p->apparatus          = vetus.apparatus;
    p->quadrum            = vetus.quadrum;
    p->errores            = vetus.errores;
    memcpy(p->error, vetus.error, magnitudo(p->error));
    p->umbratorum_sedes   = vetus.umbratorum_sedes;
    p->umbratores_versi   = vetus.umbratores_versi;
    p->sine_mora          = vetus.sine_mora;
    p->fixa_latitudo      = vetus.fixa_latitudo;
    p->fixa_altitudo      = vetus.fixa_altitudo;
    p->solvendae          = vetus.solvendae;
    p->amissio            = vetus.amissio;
    p->amissio_post       = vetus.amissio_post;
    p->amissiones_fictae  = vetus.amissiones_fictae;
    p->mollis             = vetus.mollis;
    p->vigilans           = vetus.vigilans;
    p->charta             = vetus.charta;
    p->refecta            = VERUM;
}

b32
pictrix_restituere (
    Pictrix* p)
{
    si (!p || !p->copiae)
    {
        redde FALSUM;
    }
    si (p->amissio == PICTRIX_AMISSIO_NULLA)
    {
        redde VERUM;
    }
    /* catena vetus ante novam solvi debet: fenestra unam accipit */
    _denudare(p);
    si (   !_machinam_creare(p, p->mollis, p->vigilans, p->charta)
        || !_catenam_creare(p) || !_metam_creare(p) || !_res_creare(p)
        || ID3D11Device_GetDeviceRemovedReason(p->machina) != S_OK)
    {
        _denudare(p);
        redde FALSUM;
    }
    p->amissio = PICTRIX_AMISSIO_NULLA;
    si (p->amissiones_fictae > I)
    {
        p->amissiones_fictae--;
        p->amissio_ficta = p->amissio_post;
    }
    redde VERUM;
}

b32
pictrix_vigilat (
    constans Pictrix* p)
{
    redde p && p->vigil ? VERUM : FALSUM;
}

i32
pictrix_monita (
    Pictrix* p)
{
    SIZE_T copia[MONITUM_MAXIMUM / magnitudo(SIZE_T)];
       i32 numerus = ZEPHYRUM;

    si (!p)
    {
        redde ZEPHYRUM;
    }
    dum (_monitum(p, numerus, copia, magnitudo(copia)))
    {
        numerus++;
    }
    redde numerus;
}

i32
pictrix_monitum_legere (
      Pictrix* p,
          i32  index,
    character* meta,
          i32  capacitas)
{
                  SIZE_T  copia[MONITUM_MAXIMUM / magnitudo(SIZE_T)];
    constans D3D11_MESSAGE* nuntius;
                     i32  longitudo;

    si (!p || !meta || capacitas == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    meta[0] = '\0';
    nuntius = _monitum(p, index, copia, magnitudo(copia));
    si (!nuntius || !nuntius->pDescription)
    {
        redde ZEPHYRUM;
    }
    longitudo = (i32)strlen(nuntius->pDescription);
    si (longitudo > capacitas - I)
    {
        longitudo = capacitas - I;
    }
    memcpy(meta, nuntius->pDescription, longitudo);
    meta[longitudo] = '\0';
    redde longitudo;
}


/* ==================================================
 * Quadrum
 * ================================================== */

b32
pictrix_quadrum_incipere (
    Pictrix* p,
        i32  color)
{
    FLOAT purgatio[IV];

    si (   !p || !p->catena || _amissionem_notare(p, S_OK)
        || !_metam_aptare(p))
    {
        redde FALSUM;
    }
    purgatio[0] = (FLOAT)(color & 0xFFu) / 255.0f;
    purgatio[1] = (FLOAT)((color >> VIII) & 0xFFu) / 255.0f;
    purgatio[2] = (FLOAT)((color >> XVI) & 0xFFu) / 255.0f;
    purgatio[3] = (FLOAT)((color >> XXIV) & 0xFFu) / 255.0f;
    ID3D11DeviceContext_OMSetRenderTargets(p->contextus, I, &p->meta,
        p->profundum_visum);
    ID3D11DeviceContext_ClearRenderTargetView(p->contextus, p->meta,
        purgatio);
    /* profunditas inversa: procul = ZEPHYRUM */
    ID3D11DeviceContext_ClearDepthStencilView(p->contextus,
        p->profundum_visum, D3D11_CLEAR_DEPTH, 0.0f, ZEPHYRUM);
    _horologia_quadrum_incipere(p);
    p->in_quadro = VERUM;
    _metam_fenestrae(p);
    redde VERUM;
}

b32
pictrix_tabulam_pingere (
                    Pictrix* p,
    constans TabulaPixelorum* tabula,
                        b32  miscere)
{
    D3D11_MAPPED_SUBRESOURCE  locus;
              D3D11_VIEWPORT  visus;
                constans i8* fons;
                         i8* destinatio;
                        i32  meta_latitudo;
                        i32  meta_altitudo;
                        i32  linea;
                        i32  y;
                    HRESULT  r;

    si (!p || !p->meta || p->amissio != PICTRIX_AMISSIO_NULLA
        || !tabula || !tabula->pixela
        || tabula->latitudo == ZEPHYRUM || tabula->altitudo == ZEPHYRUM
        || !_texturam_parare(p, tabula->latitudo, tabula->altitudo))
    {
        redde FALSUM;
    }
    r = ID3D11DeviceContext_Map(p->contextus,
        (ID3D11Resource*)p->textura, ZEPHYRUM, D3D11_MAP_WRITE_DISCARD,
        ZEPHYRUM, &locus);
    si (FAILED(r))
    {
        (vacuum)_amissionem_notare(p, r);
        redde FALSUM;
    }
    linea       = tabula->latitudo * (i32)magnitudo(i32);
    pictrix_notae_mittere(&p->notae, "mittere: tabula",
        linea * tabula->altitudo);
    fons        = (constans i8*)tabula->pixela;
    destinatio  = (i8*)locus.pData;
    per (y = ZEPHYRUM; y < tabula->altitudo; y++)
    {
        memcpy(destinatio, fons, linea);
        fons       += linea;
        destinatio += locus.RowPitch;
    }
    ID3D11DeviceContext_Unmap(p->contextus,
        (ID3D11Resource*)p->textura, ZEPHYRUM);
    pictrix_notae_missum(&p->notae, linea * tabula->altitudo);

    windows_metam_computare(p->latitudo, p->altitudo, tabula->latitudo,
        tabula->altitudo, &meta_latitudo, &meta_altitudo);
    _metam_fenestrae(p);
    memset(&visus, ZEPHYRUM, magnitudo(visus));
    visus.Width     = (FLOAT)meta_latitudo;
    visus.Height    = (FLOAT)meta_altitudo;
    visus.MaxDepth  = 1.0f;

    /* status PLENUS ponitur: pictiones priores profundum et status
     * suos reliquerunt, et status ordinarius machinae profunditatem
     * probat */
    ID3D11DeviceContext_OMSetRenderTargets(p->contextus, I, &p->meta,
        NIHIL);
    ID3D11DeviceContext_OMSetDepthStencilState(p->contextus,
        p->profunditates[PICTRIX_PROFUNDITAS_NULLA], ZEPHYRUM);
    ID3D11DeviceContext_RSSetViewports(p->contextus, I, &visus);
    ID3D11DeviceContext_RSSetState(p->contextus,
        p->facies[PICTRIX_FACIES_AMBAE]);
    ID3D11DeviceContext_OMSetBlendState(p->contextus,
        p->mixtiones[miscere ? PICTRIX_MIXTIO_ALPHA
            : PICTRIX_MIXTIO_NULLA], NIHIL, 0xFFFFFFFFu);
    ID3D11DeviceContext_IASetInputLayout(p->contextus, NIHIL);
    ID3D11DeviceContext_IASetPrimitiveTopology(p->contextus,
        D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D11DeviceContext_VSSetShader(p->contextus,
        p->umbrator_verticum, NIHIL, ZEPHYRUM);
    ID3D11DeviceContext_PSSetShader(p->contextus,
        p->umbrator_pixelorum, NIHIL, ZEPHYRUM);
    ID3D11DeviceContext_PSSetShaderResources(p->contextus, ZEPHYRUM,
        I, &p->textura_visa);
    ID3D11DeviceContext_PSSetSamplers(p->contextus, ZEPHYRUM, I,
        &p->captores[PICTRIX_CAPTOR_PUNCTUM]);
    ID3D11DeviceContext_Draw(p->contextus, III, ZEPHYRUM);
    redde VERUM;
}

b32
pictrix_praesentare (
    Pictrix* p)
{
    HRESULT r;

    si (!p || !p->catena)
    {
        redde FALSUM;
    }
    _horologia_quadrum_finire(p);
    p->in_quadro   = FALSUM;
    p->meta_valet  = FALSUM;
    pictrix_notae_quadrum_finire(&p->notae);
    commentarius_exspectare(p->notae.linea, "schirmum exspectat");
    /* meta fixa: quadrum relegitur, in fenestram nihil it */
    r              = p->fixa_latitudo > ZEPHYRUM ? S_OK
        : IDXGISwapChain_Present(p->catena,
              p->sine_mora ? ZEPHYRUM : I, ZEPHYRUM);
    commentarius_finire(p->notae.linea);
    /* S_OK quoque machinam rogat: meta fixa nihil praesentat */
    (vacuum)_amissionem_notare(p, r);
    si (p->amissio_ficta > ZEPHYRUM && --p->amissio_ficta == ZEPHYRUM
        && p->amissio == PICTRIX_AMISSIO_NULLA)
    {
        p->amissio = PICTRIX_AMISSIO_FICTA;
    }
    /* quadrum datum est: res intra id solutae nunc dimittuntur */
    _solvendas_solvere(p);
    redde SUCCEEDED(r) && p->amissio == PICTRIX_AMISSIO_NULLA;
}

i32
pictrix_amissa (
    constans Pictrix* p)
{
    redde p ? p->amissio : PICTRIX_AMISSIO_NULLA;
}

vacuum
pictrix_magnitudo (
    constans Pictrix* p,
                 i32* latitudo,
                 i32* altitudo)
{
    si (latitudo)
    {
        *latitudo = p ? p->latitudo : ZEPHYRUM;
    }
    si (altitudo)
    {
        *altitudo = p ? p->altitudo : ZEPHYRUM;
    }
}

b32
pictrix_quadrum_legere (
    Pictrix* p,
        i32* pixela,
        i32  capacitas,
        i32* latitudo,
        i32* altitudo)
{
        D3D11_TEXTURE2D_DESC  descriptio;
    D3D11_MAPPED_SUBRESOURCE  locus;
             ID3D11Texture2D* tergum = NIHIL;
             ID3D11Texture2D* copia  = NIHIL;
                constans i8* fons;
                         i8* destinatio;
                        i32  linea;
                        i32  y;
                        b32  bene   = FALSUM;

    si (!p || !p->catena || p->amissio != PICTRIX_AMISSIO_NULLA
        || !pixela || !latitudo || !altitudo
        || p->latitudo * p->altitudo > capacitas)
    {
        redde FALSUM;
    }
    si (FAILED(IDXGISwapChain_GetBuffer(p->catena, ZEPHYRUM,
        &IID_ID3D11Texture2D, (vacuum**)&tergum)) || !tergum)
    {
        redde FALSUM;
    }
    ID3D11Texture2D_GetDesc(tergum, &descriptio);
    descriptio.Usage           = D3D11_USAGE_STAGING;
    descriptio.BindFlags       = ZEPHYRUM;
    descriptio.CPUAccessFlags  = D3D11_CPU_ACCESS_READ;
    descriptio.MiscFlags       = ZEPHYRUM;
    si (SUCCEEDED(ID3D11Device_CreateTexture2D(p->machina,
        &descriptio, NIHIL, &copia)) && copia)
    {
        ID3D11DeviceContext_CopyResource(p->contextus,
            (ID3D11Resource*)copia, (ID3D11Resource*)tergum);
        si (SUCCEEDED(ID3D11DeviceContext_Map(p->contextus,
            (ID3D11Resource*)copia, ZEPHYRUM, D3D11_MAP_READ,
            ZEPHYRUM, &locus)))
        {
            linea       = p->latitudo * (i32)magnitudo(i32);
            fons        = (constans i8*)locus.pData;
            destinatio  = (i8*)pixela;
            per (y = ZEPHYRUM; y < p->altitudo; y++)
            {
                memcpy(destinatio, fons, linea);
                fons       += locus.RowPitch;
                destinatio += linea;
            }
            ID3D11DeviceContext_Unmap(p->contextus,
                (ID3D11Resource*)copia, ZEPHYRUM);
            *latitudo  = p->latitudo;
            *altitudo  = p->altitudo;
            bene       = VERUM;
        }
        (vacuum)ID3D11Texture2D_Release(copia);
    }
    (vacuum)ID3D11Texture2D_Release(tergum);
    redde bene;
}


/* ==================================================
 * Res vocantis
 * ================================================== */

PictrixCopia
pictrix_copiam_creare (
               Pictrix* p,
    constans character* titulus,
                   i32  genus,
       constans vacuum* octeti,
                   i32  mensura,
                   b32  mutabilis)
{
         D3D11_BUFFER_DESC  descriptio;
    D3D11_SUBRESOURCE_DATA  initium;
              PictrixCopia  copia;
                     Copia* c;
                   HRESULT  r;
                       s32  index;

    copia.ansa = ZEPHYRUM;
    si (!p || !p->copiae || !_adest(p, titulus))
    {
        redde copia;
    }
    si (genus < PICTRIX_COPIA_VERTICUM
        || genus > PICTRIX_COPIA_PARAMETRORUM
        || mensura == ZEPHYRUM || (!octeti && !mutabilis))
    {
        _errorem(p, "copia prava", titulus);
        redde copia;
    }
    si (genus == PICTRIX_COPIA_PARAMETRORUM && (mensura & 0xFu))
    {
        _errorem(p, "mensura trunci multiplum XVI esse debet",
            titulus);
        redde copia;
    }
    copia.ansa = ansae_capere(&p->ansae_copiarum, titulus);
    index      = ansae_index(&p->ansae_copiarum, copia.ansa);
    si (index < 0)
    {
        _errorem(p, "tabula copiarum plena", titulus);
        copia.ansa = ZEPHYRUM;
        redde copia;
    }
    memset(&descriptio, ZEPHYRUM, magnitudo(descriptio));
    descriptio.ByteWidth       = (UINT)mensura;
    descriptio.Usage           = mutabilis ? D3D11_USAGE_DYNAMIC
                                           : D3D11_USAGE_IMMUTABLE;
    descriptio.BindFlags       = genus == PICTRIX_COPIA_VERTICUM
        ? D3D11_BIND_VERTEX_BUFFER
        : genus == PICTRIX_COPIA_INDICUM ? D3D11_BIND_INDEX_BUFFER
        : D3D11_BIND_CONSTANT_BUFFER;
    descriptio.CPUAccessFlags  = mutabilis ? D3D11_CPU_ACCESS_WRITE
                                           : ZEPHYRUM;
    memset(&initium, ZEPHYRUM, magnitudo(initium));
    initium.pSysMem = octeti;
    c = &p->copiae[index];
    pictrix_notae_mittere(&p->notae, "mittere: copia nova", mensura);
    r = ID3D11Device_CreateBuffer(p->machina, &descriptio,
        octeti ? &initium : NIHIL, &c->res);
    pictrix_notae_missum(&p->notae, mensura);
    si (FAILED(r) || !c->res)
    {
        c->res = NIHIL;
        (vacuum)ansae_solvere(&p->ansae_copiarum, copia.ansa);
        si (!_amissionem_notare(p, r))
        {
            _errorem(p, "copia creari non potest", titulus);
        }
        copia.ansa = ZEPHYRUM;
        redde copia;
    }
    c->genus      = genus;
    c->mensura    = mensura;
    c->mutabilis  = mutabilis;
    _nominare((ID3D11DeviceChild*)c->res, titulus);
    redde copia;
}

b32
pictrix_copiam_renovare (
            Pictrix* p,
       PictrixCopia  copia,
    constans vacuum* octeti,
                i32  mensura)
{
    D3D11_MAPPED_SUBRESOURCE  locus;
                       Copia* c;
                     HRESULT  r;
                         s32  index;

    si (!p || !p->copiae || p->amissio != PICTRIX_AMISSIO_NULLA)
    {
        redde FALSUM;
    }
    index = ansae_index(&p->ansae_copiarum, copia.ansa);
    si (index < 0)
    {
        _errorem(p, "copia renovanda non vivit", NIHIL);
        redde FALSUM;
    }
    c = &p->copiae[index];
    si (!c->mutabilis || !octeti || mensura == ZEPHYRUM
        || mensura > c->mensura)
    {
        _errorem(p, "copia renovari non potest",
            ansae_titulus(&p->ansae_copiarum, copia.ansa));
        redde FALSUM;
    }
    pictrix_notae_mittere(&p->notae, "mittere: copia renovata",
        mensura);
    r = ID3D11DeviceContext_Map(p->contextus, (ID3D11Resource*)c->res,
        ZEPHYRUM, D3D11_MAP_WRITE_DISCARD, ZEPHYRUM, &locus);
    si (FAILED(r))
    {
        pictrix_notae_missum(&p->notae, mensura);
        (vacuum)_amissionem_notare(p, r);
        redde FALSUM;
    }
    memcpy(locus.pData, octeti, mensura);
    ID3D11DeviceContext_Unmap(p->contextus, (ID3D11Resource*)c->res,
        ZEPHYRUM);
    pictrix_notae_missum(&p->notae, mensura);
    redde VERUM;
}

vacuum
pictrix_copiam_solvere (
         Pictrix* p,
    PictrixCopia  copia)
{
    s32 index;

    si (!p || !p->copiae || copia.ansa == ZEPHYRUM)
    {
        redde;
    }
    index = ansae_index(&p->ansae_copiarum, copia.ansa);
    si (index < 0)
    {
        _falsam_solutam(p, "copia bis soluta aut falsa");
        redde;
    }
    _copiam_tollere(p, index);
    (vacuum)ansae_solvere(&p->ansae_copiarum, copia.ansa);
}

/* octeti texturae RGBA8, cum gradibus minoribus si petuntur */
interior i32
_octeti_texturae (
    i32 latitudo,
    i32 altitudo,
    b32 gradus)
{
    i32 summa = latitudo * altitudo * IV;

    dum (gradus && (latitudo > I || altitudo > I))
    {
        latitudo  = latitudo > I ? latitudo / II : I;
        altitudo  = altitudo > I ? altitudo / II : I;
        summa     += latitudo * altitudo * IV;
    }
    redde summa;
}

vacuum
pictrix_memoria (
    constans Pictrix* p,
      PictrixMemoria* m)
{
    i32 k;

    si (!m)
    {
        redde;
    }
    memset(m, ZEPHYRUM, magnitudo(*m));
    si (!p || !p->copiae || !p->texturae)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < COPIAE_MAXIMAE; k++)
    {
        constans Copia* c = &p->copiae[k];

        si (!c->res)
        {
            perge;
        }
        si (c->mutabilis || c->genus == PICTRIX_COPIA_PARAMETRORUM)
        {
            m->mutabiles += c->mensura;
        }
        alioquin si (c->genus == PICTRIX_COPIA_INDICUM)
        {
            m->indices += c->mensura;
        }
        alioquin
        {
            m->vertices += c->mensura;
        }
    }
    per (k = ZEPHYRUM; k < TEXTURAE_MAXIMAE; k++)
    {
        constans Textura* t = &p->texturae[k];

        si (t->latitudo > ZEPHYRUM)
        {
            m->metae += t->octeti;
        }
        alioquin
        {
            m->texturae += t->octeti;
        }
    }
    m->fenestrae = p->latitudo * p->altitudo * XII;
}

PictrixTextura
pictrix_texturam_creare (
               Pictrix* p,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   i32  forma,
                   b32  gradus,
          constans i32* pixela)
{
      D3D11_TEXTURE2D_DESC  descriptio;
    D3D11_SUBRESOURCE_DATA  initium;
            PictrixTextura  textura;
                   Textura* t;
                       s32  index;
                       i32  octeti;
                   HRESULT  r;

    textura.ansa = ZEPHYRUM;
    si (!p || !p->texturae || !_adest(p, titulus))
    {
        redde textura;
    }
    si (!pixela || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || latitudo > D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION
        || altitudo > D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION
        || (forma != PICTRIX_TEXTURA_RGBA8
            && forma != PICTRIX_TEXTURA_RGBA8_SRGB))
    {
        _errorem(p, "textura prava", titulus);
        redde textura;
    }
    textura.ansa = ansae_capere(&p->ansae_texturarum, titulus);
    index        = ansae_index(&p->ansae_texturarum, textura.ansa);
    si (index < 0)
    {
        _errorem(p, "tabula texturarum plena", titulus);
        textura.ansa = ZEPHYRUM;
        redde textura;
    }
    t = &p->texturae[index];
    memset(&descriptio, ZEPHYRUM, magnitudo(descriptio));
    descriptio.Width             = (UINT)latitudo;
    descriptio.Height            = (UINT)altitudo;
    descriptio.ArraySize         = I;
    descriptio.Format            = forma == PICTRIX_TEXTURA_RGBA8_SRGB
        ? DXGI_FORMAT_R8G8B8A8_UNORM_SRGB
        : DXGI_FORMAT_R8G8B8A8_UNORM;
    descriptio.SampleDesc.Count  = I;
    memset(&initium, ZEPHYRUM, magnitudo(initium));
    initium.pSysMem      = pixela;
    initium.SysMemPitch  = (UINT)(latitudo * (i32)magnitudo(i32));
    octeti = _octeti_texturae(latitudo, altitudo, gradus);
    pictrix_notae_mittere(&p->notae, "mittere: textura", octeti);
    si (gradus)
    {
        /* gradus minores machina facit: textura meta esse debet */
        descriptio.MipLevels  = ZEPHYRUM;
        descriptio.BindFlags  = D3D11_BIND_SHADER_RESOURCE
                              | D3D11_BIND_RENDER_TARGET;
        descriptio.MiscFlags  = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        r = ID3D11Device_CreateTexture2D(p->machina, &descriptio,
            NIHIL, &t->res);
    }
    alioquin
    {
        descriptio.MipLevels  = I;
        descriptio.Usage      = D3D11_USAGE_IMMUTABLE;
        descriptio.BindFlags  = D3D11_BIND_SHADER_RESOURCE;
        r = ID3D11Device_CreateTexture2D(p->machina, &descriptio,
            &initium, &t->res);
    }
    si (SUCCEEDED(r) && t->res)
    {
        r = ID3D11Device_CreateShaderResourceView(p->machina,
            (ID3D11Resource*)t->res, NIHIL, &t->visa);
    }
    si (FAILED(r) || !t->res || !t->visa)
    {
        pictrix_notae_missum(&p->notae, octeti);
        _texturam_tollere(p, index);
        (vacuum)ansae_solvere(&p->ansae_texturarum, textura.ansa);
        si (!_amissionem_notare(p, r))
        {
            _errorem(p, "textura creari non potest", titulus);
        }
        textura.ansa = ZEPHYRUM;
        redde textura;
    }
    si (gradus)
    {
        ID3D11DeviceContext_UpdateSubresource(p->contextus,
            (ID3D11Resource*)t->res, ZEPHYRUM, NIHIL, pixela,
            initium.SysMemPitch, ZEPHYRUM);
        ID3D11DeviceContext_GenerateMips(p->contextus, t->visa);
    }
    _nominare((ID3D11DeviceChild*)t->res, titulus);
    pictrix_notae_missum(&p->notae, octeti);
    t->octeti = octeti;
    redde textura;
}

vacuum
pictrix_texturam_solvere (
           Pictrix* p,
    PictrixTextura  textura)
{
    s32 index;

    si (!p || !p->texturae || textura.ansa == ZEPHYRUM)
    {
        redde;
    }
    index = ansae_index(&p->ansae_texturarum, textura.ansa);
    si (index < 0)
    {
        _falsam_solutam(p, "textura bis soluta aut falsa");
        redde;
    }
    _texturam_tollere(p, index);
    (vacuum)ansae_solvere(&p->ansae_texturarum, textura.ansa);
}

interior DXGI_FORMAT
_forma_attributi (
    i32 forma)
{
    commutatio (forma)
    {
        casus PICTRIX_FORMA_F32_II:
            redde DXGI_FORMAT_R32G32_FLOAT;
        casus PICTRIX_FORMA_F32_III:
            redde DXGI_FORMAT_R32G32B32_FLOAT;
        casus PICTRIX_FORMA_F32_IV:
            redde DXGI_FORMAT_R32G32B32A32_FLOAT;
        casus PICTRIX_FORMA_I8_IV_NORMA:
            redde DXGI_FORMAT_R8G8B8A8_UNORM;
        ordinarius:
            redde DXGI_FORMAT_UNKNOWN;
    }
}

interior b32
_descriptio_valet (
    constans PictrixApparatusDescriptio* d)
{
    i32 k;

    si (!d || !d->fons_hlsl
        || d->attributorum > PICTRIX_ATTRIBUTA_MAXIMA
        || (d->attributorum > ZEPHYRUM && d->gressus == ZEPHYRUM)
        || d->mixtio >= PICTRIX_MIXTIONES
        || d->profunditas >= PICTRIX_PROFUNDITATES
        || d->facies >= PICTRIX_FACIERUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < d->attributorum; k++)
    {
        si (_forma_attributi(d->attributa[k].forma)
                == DXGI_FORMAT_UNKNOWN
            || d->attributa[k].offset >= (d->attributa[k].instantiae
                ? d->gressus_instantiae : d->gressus))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

PictrixApparatus
pictrix_apparatum_creare (
                               Pictrix* p,
    constans PictrixApparatusDescriptio* d)
{
    D3D11_INPUT_ELEMENT_DESC  elementa[PICTRIX_ATTRIBUTA_MAXIMA];
            PictrixApparatus  apparatus;
                   Apparatus* a;
                    ID3DBlob* codex_verticum;
                    ID3DBlob* codex_pixelorum;
                     HRESULT  r;
                         s32  index;
                         i32  k;

    apparatus.ansa = ZEPHYRUM;
    si (!p || !p->apparatus || !_adest(p, d ? d->titulus : NIHIL))
    {
        redde apparatus;
    }
    si (!_descriptio_valet(d))
    {
        _errorem(p, "descriptio apparatus prava",
            d ? d->titulus : NIHIL);
        redde apparatus;
    }
    codex_verticum = _umbratorem_parare(p, d->fons_hlsl, d->titulus,
        "vertices", "vs_4_0");
    si (!codex_verticum)
    {
        redde apparatus;
    }
    codex_pixelorum = _umbratorem_parare(p, d->fons_hlsl, d->titulus,
        "pixela", "ps_4_0");
    si (!codex_pixelorum)
    {
        (vacuum)ID3D10Blob_Release(codex_verticum);
        redde apparatus;
    }
    apparatus.ansa = ansae_capere(&p->ansae_apparatuum, d->titulus);
    index          = ansae_index(&p->ansae_apparatuum, apparatus.ansa);
    si (index < 0)
    {
        (vacuum)ID3D10Blob_Release(codex_verticum);
        (vacuum)ID3D10Blob_Release(codex_pixelorum);
        _errorem(p, "tabula apparatuum plena", d->titulus);
        apparatus.ansa = ZEPHYRUM;
        redde apparatus;
    }
    a = &p->apparatus[index];
    memset(elementa, ZEPHYRUM, magnitudo(elementa));
    per (k = ZEPHYRUM; k < d->attributorum; k++)
    {
        elementa[k].SemanticName       = "ATTR";
        elementa[k].SemanticIndex      = (UINT)k;
        elementa[k].Format             =
            _forma_attributi(d->attributa[k].forma);
        elementa[k].AlignedByteOffset  = (UINT)d->attributa[k].offset;
        elementa[k].InputSlotClass     = D3D11_INPUT_PER_VERTEX_DATA;
        si (d->attributa[k].instantiae)
        {
            elementa[k].InputSlot             = I;
            elementa[k].InputSlotClass        =
                D3D11_INPUT_PER_INSTANCE_DATA;
            elementa[k].InstanceDataStepRate  = I;
        }
    }
    r = ID3D11Device_CreateVertexShader(p->machina,
        ID3D10Blob_GetBufferPointer(codex_verticum),
        ID3D10Blob_GetBufferSize(codex_verticum), NIHIL,
        &a->umbrator_verticum);
    si (SUCCEEDED(r))
    {
        r = ID3D11Device_CreatePixelShader(p->machina,
            ID3D10Blob_GetBufferPointer(codex_pixelorum),
            ID3D10Blob_GetBufferSize(codex_pixelorum), NIHIL,
            &a->umbrator_pixelorum);
    }
    si (SUCCEEDED(r) && d->attributorum > ZEPHYRUM)
    {
        r = ID3D11Device_CreateInputLayout(p->machina, elementa,
            (UINT)d->attributorum,
            ID3D10Blob_GetBufferPointer(codex_verticum),
            ID3D10Blob_GetBufferSize(codex_verticum), &a->forma);
    }
    (vacuum)ID3D10Blob_Release(codex_verticum);
    (vacuum)ID3D10Blob_Release(codex_pixelorum);
    si (FAILED(r))
    {
        _apparatum_tollere(p, index);
        (vacuum)ansae_solvere(&p->ansae_apparatuum, apparatus.ansa);
        si (!_amissionem_notare(p, r))
        {
            _errorem(p, "apparatus creari non potest (attributa"
                " umbratori non congruunt?)", d->titulus);
        }
        apparatus.ansa = ZEPHYRUM;
        redde apparatus;
    }
    a->gressus      = d->gressus;
    a->gressus_instantiae  = d->gressus_instantiae;
    a->mixtio       = d->mixtio;
    a->profunditas  = d->profunditas;
    a->facies       = d->facies;
    a->sine_colore  = d->sine_colore;
    a->sola_profunditas  = d->sola_profunditas;
    _nominare((ID3D11DeviceChild*)a->umbrator_verticum, d->titulus);
    _nominare((ID3D11DeviceChild*)a->umbrator_pixelorum, d->titulus);
    redde apparatus;
}

vacuum
pictrix_apparatum_solvere (
             Pictrix* p,
    PictrixApparatus  apparatus)
{
    s32 index;

    si (!p || !p->apparatus || apparatus.ansa == ZEPHYRUM)
    {
        redde;
    }
    index = ansae_index(&p->ansae_apparatuum, apparatus.ansa);
    si (index < 0)
    {
        _falsam_solutam(p, "apparatus bis solutus aut falsus");
        redde;
    }
    _apparatum_tollere(p, index);
    (vacuum)ansae_solvere(&p->ansae_apparatuum, apparatus.ansa);
}


/* ==================================================
 * Pictiones
 * ================================================== */

/* copia generis dati, aut NIHIL cum errore; ansa ZEPHYRA: NIHIL sine
 * errore si licet */
interior b32
_copiam_quaerere (
          Pictrix* p,
     PictrixCopia  copia,
              i32  genus,
              b32  necessaria,
    ID3D11Buffer** res)
{
    s32 index;

    *res = NIHIL;
    si (copia.ansa == ZEPHYRUM && !necessaria)
    {
        redde VERUM;
    }
    index = ansae_index(&p->ansae_copiarum, copia.ansa);
    si (index < 0)
    {
        _errorem(p, "pictio: copia non vivit", NIHIL);
        redde FALSUM;
    }
    si (p->copiae[index].genus != genus)
    {
        _errorem(p, "pictio: copia generis alieni",
            ansae_titulus(&p->ansae_copiarum, copia.ansa));
        redde FALSUM;
    }
    *res = p->copiae[index].res;
    redde VERUM;
}

/* quid pictio PRIOR EIUSDEM pictrix_pingere ligaverit: idem iterum non
 * ligatur. Inter vocationes nihil fidendum est (metae mutatae texturas
 * solvunt), ergo quaeque vocatio a vacuo incipit */
nomen structura {
             constans Apparatus* apparatus;   /* NIHIL: nihil ligatum */
                   ID3D11Buffer* vertices[II];
                   ID3D11Buffer* indices;
                   ID3D11Buffer* trunci[PICTRIX_TRUNCI + I];
       ID3D11ShaderResourceView* visae[PICTRIX_TEXTURAE_MAXIMAE];
             ID3D11SamplerState* captores[PICTRIX_TEXTURAE_MAXIMAE];
} Ligatura;

interior b32
_pictionem_pingere (
                   Pictrix* p,
    constans PictrixPictio* pictio,
                  Ligatura* prior)
{
    D3D11_MAPPED_SUBRESOURCE  locus;
    ID3D11ShaderResourceView* visae[PICTRIX_TEXTURAE_MAXIMAE];
          ID3D11SamplerState* captores[PICTRIX_TEXTURAE_MAXIMAE];
                ID3D11Buffer* trunci[PICTRIX_TRUNCI + I];
                ID3D11Buffer* vertices[II];
                ID3D11Buffer* indices;
                   Apparatus* a;
                        UINT  gressus[II];
                        UINT  offset[II];
                         i32  instantiarum;
                         b32  nova;
                         s32  index;
                         i32  k;

    index = ansae_index(&p->ansae_apparatuum, pictio->apparatus.ansa);
    si (index < 0)
    {
        _errorem(p, "pictio: apparatus non vivit", NIHIL);
        redde FALSUM;
    }
    a = &p->apparatus[index];
    si (pictio->numerus == ZEPHYRUM
        || pictio->propria_mensura > PICTRIX_PROPRIA_MAXIMA
        || (pictio->propria_mensura > ZEPHYRUM && !pictio->propria))
    {
        _errorem(p, "pictio prava",
            ansae_titulus(&p->ansae_apparatuum,
                pictio->apparatus.ansa));
        redde FALSUM;
    }
    si (!_copiam_quaerere(p, pictio->vertices, PICTRIX_COPIA_VERTICUM,
            a->forma != NIHIL, &vertices[ZEPHYRUM])
        || !_copiam_quaerere(p, pictio->indices,
            PICTRIX_COPIA_INDICUM, FALSUM, &indices)
        || !_copiam_quaerere(p, pictio->instantiae,
            PICTRIX_COPIA_VERTICUM, a->gressus_instantiae > ZEPHYRUM,
            &vertices[I]))
    {
        redde FALSUM;
    }
    instantiarum = pictio->instantiarum > ZEPHYRUM
        ? pictio->instantiarum : I;
    per (k = ZEPHYRUM; k < PICTRIX_TRUNCI; k++)
    {
        si (!_copiam_quaerere(p, pictio->trunci[k],
            PICTRIX_COPIA_PARAMETRORUM, FALSUM, &trunci[k]))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < PICTRIX_TEXTURAE_MAXIMAE; k++)
    {
        visae[k]    = p->alba_visa;
        captores[k] = p->captores[PICTRIX_CAPTOR_PUNCTUM];
        si (pictio->captores[k] >= PICTRIX_CAPTORES)
        {
            _errorem(p, "pictio: captor ignotus", NIHIL);
            redde FALSUM;
        }
        captores[k] = p->captores[pictio->captores[k]];
        si (pictio->texturae[k].ansa == ZEPHYRUM)
        {
            perge;
        }
        index = ansae_index(&p->ansae_texturarum,
            pictio->texturae[k].ansa);
        si (index < 0)
        {
            _errorem(p, "pictio: textura non vivit", NIHIL);
            redde FALSUM;
        }
        si (   pictio->texturae[k].ansa == p->currens_color
            || pictio->texturae[k].ansa == p->currens_profunditas)
        {
            _errorem(p, "pictio: metam currentem legit",
                ansae_titulus(&p->ansae_texturarum,
                    pictio->texturae[k].ansa));
            redde FALSUM;
        }
        visae[k] = p->texturae[index].visa;
    }
    trunci[PICTRIX_TRUNCI] = NIHIL;
    si (pictio->propria_mensura > ZEPHYRUM)
    {
        HRESULT r = ID3D11DeviceContext_Map(p->contextus,
            (ID3D11Resource*)p->propria, ZEPHYRUM,
            D3D11_MAP_WRITE_DISCARD, ZEPHYRUM, &locus);

        si (FAILED(r))
        {
            (vacuum)_amissionem_notare(p, r);
            redde FALSUM;
        }
        memcpy(locus.pData, pictio->propria, pictio->propria_mensura);
        ID3D11DeviceContext_Unmap(p->contextus,
            (ID3D11Resource*)p->propria, ZEPHYRUM);
        trunci[PICTRIX_TRUNCI] = p->propria;
    }

    /* status TOTUS valet, loci vacui quoque (regula III): quod prior
     * idem ligavit manet */
    nova = prior->apparatus != a;
    si (nova)
    {
        ID3D11DeviceContext_IASetInputLayout(p->contextus, a->forma);
        ID3D11DeviceContext_IASetPrimitiveTopology(p->contextus,
            D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ID3D11DeviceContext_VSSetShader(p->contextus,
            a->umbrator_verticum, NIHIL, ZEPHYRUM);
        /* profunditas sola: nullus color scribitur, umbrator pixelorum
         * non currit - nisi apparatus sine colore est (umbrator eius
         * nihil reddit et tantum excidit) */
        ID3D11DeviceContext_PSSetShader(p->contextus,
            !a->sola_profunditas && (p->meta_currens || a->sine_colore)
                ? a->umbrator_pixelorum : NIHIL, NIHIL, ZEPHYRUM);
        ID3D11DeviceContext_RSSetState(p->contextus,
            p->facies[a->facies]);
        ID3D11DeviceContext_OMSetBlendState(p->contextus,
            p->mixtiones[a->mixtio], NIHIL, 0xFFFFFFFFu);
        ID3D11DeviceContext_OMSetDepthStencilState(p->contextus,
            p->profunditates[a->profunditas], ZEPHYRUM);
    }
    si (nova || vertices[ZEPHYRUM] != prior->vertices[ZEPHYRUM]
        || vertices[I] != prior->vertices[I])
    {
        gressus[ZEPHYRUM]  = (UINT)a->gressus;
        gressus[I]         = (UINT)a->gressus_instantiae;
        offset[ZEPHYRUM]   = ZEPHYRUM;
        offset[I]          = ZEPHYRUM;
        ID3D11DeviceContext_IASetVertexBuffers(p->contextus, ZEPHYRUM,
            II, vertices, gressus, offset);
    }
    si (nova || indices != prior->indices)
    {
        ID3D11DeviceContext_IASetIndexBuffer(p->contextus, indices,
            DXGI_FORMAT_R32_UINT, ZEPHYRUM);
    }
    si (nova || memcmp(trunci, prior->trunci, magnitudo(trunci))
        != ZEPHYRUM)
    {
        ID3D11DeviceContext_VSSetConstantBuffers(p->contextus,
            ZEPHYRUM, PICTRIX_TRUNCI + I, trunci);
        ID3D11DeviceContext_PSSetConstantBuffers(p->contextus,
            ZEPHYRUM, PICTRIX_TRUNCI + I, trunci);
    }
    si (nova || memcmp(visae, prior->visae, magnitudo(visae))
        != ZEPHYRUM)
    {
        ID3D11DeviceContext_PSSetShaderResources(p->contextus,
            ZEPHYRUM, PICTRIX_TEXTURAE_MAXIMAE, visae);
    }
    si (nova || memcmp(captores, prior->captores, magnitudo(captores))
        != ZEPHYRUM)
    {
        ID3D11DeviceContext_PSSetSamplers(p->contextus, ZEPHYRUM,
            PICTRIX_TEXTURAE_MAXIMAE, captores);
    }
    prior->apparatus           = a;
    prior->vertices[ZEPHYRUM]  = vertices[ZEPHYRUM];
    prior->vertices[I]         = vertices[I];
    prior->indices             = indices;
    memcpy(prior->trunci, trunci, magnitudo(trunci));
    memcpy(prior->visae, visae, magnitudo(visae));
    memcpy(prior->captores, captores, magnitudo(captores));
    si (indices)
    {
        ID3D11DeviceContext_DrawIndexedInstanced(p->contextus,
            (UINT)pictio->numerus, (UINT)instantiarum,
            (UINT)pictio->primus, (INT)pictio->basis,
            (UINT)pictio->instantia_prima);
    }
    alioquin
    {
        ID3D11DeviceContext_DrawInstanced(p->contextus,
            (UINT)pictio->numerus, (UINT)instantiarum,
            (UINT)pictio->primus, (UINT)pictio->instantia_prima);
    }
    redde VERUM;
}

i32
pictrix_pingere (
                   Pictrix* p,
    constans PictrixPictio* pictiones,
                       i32  numerus)
{
    D3D11_VIEWPORT visus;
          Ligatura prior;
               i32 pictae = ZEPHYRUM;
               i32 k;

    si (   !p || !p->meta || !pictiones || numerus == ZEPHYRUM
        || p->amissio != PICTRIX_AMISSIO_NULLA)
    {
        redde ZEPHYRUM;
    }
    si (!p->in_quadro)
    {
        _errorem(p, "pingere extra quadrum", NIHIL);
        redde ZEPHYRUM;
    }
    si (!p->meta_valet)
    {
        _errorem(p, "pingere sine meta valida", NIHIL);
        redde ZEPHYRUM;
    }
    memset(&visus, ZEPHYRUM, magnitudo(visus));
    memset(&prior, ZEPHYRUM, magnitudo(prior));
    visus.Width     = (FLOAT)p->currens_latitudo;
    visus.Height    = (FLOAT)p->currens_altitudo;
    visus.MaxDepth  = 1.0f;
    si (p->visus_latitudo > ZEPHYRUM && p->visus_altitudo > ZEPHYRUM)
    {
        visus.TopLeftX  = (FLOAT)p->visus_x;
        visus.TopLeftY  = (FLOAT)p->visus_y;
        visus.Width     = (FLOAT)p->visus_latitudo;
        visus.Height    = (FLOAT)p->visus_altitudo;
    }
    ID3D11DeviceContext_OMSetRenderTargets(p->contextus,
        p->meta_currens ? I : ZEPHYRUM,
        p->meta_currens ? &p->meta_currens : NIHIL,
        p->profundum_currens);
    ID3D11DeviceContext_RSSetViewports(p->contextus, I, &visus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (_pictionem_pingere(p, &pictiones[k], &prior))
        {
            pictae++;
        }
    }
    redde pictae;
}

vacuum
pictrix_visum_ponere (
    Pictrix* p,
        i32  x,
        i32  y,
        i32  latitudo,
        i32  altitudo)
{
    si (!p)
    {
        redde;
    }
    p->visus_latitudo  = ZEPHYRUM;
    p->visus_altitudo  = ZEPHYRUM;
    si (   latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || x >= p->currens_latitudo || y >= p->currens_altitudo)
    {
        redde;
    }
    p->visus_x         = x;
    p->visus_y         = y;
    p->visus_latitudo  = latitudo > p->currens_latitudo - x
        ? p->currens_latitudo - x : latitudo;
    p->visus_altitudo  = altitudo > p->currens_altitudo - y
        ? p->currens_altitudo - y : altitudo;
}

PictrixTextura
pictrix_metam_creare (
               Pictrix* p,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   i32  forma)
{
               D3D11_TEXTURE2D_DESC  descriptio;
    D3D11_SHADER_RESOURCE_VIEW_DESC  visa;
      D3D11_DEPTH_STENCIL_VIEW_DESC  profundum;
                     PictrixTextura  textura;
                            Textura* t;
                                s32  index;
                            HRESULT  r;

    textura.ansa = ZEPHYRUM;
    si (!p || !p->texturae || !_adest(p, titulus))
    {
        redde textura;
    }
    si (   latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || latitudo > D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION
        || altitudo > D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION
        || (   forma != PICTRIX_META_RGBA8
            && forma != PICTRIX_META_RGBA16F
            && forma != PICTRIX_META_PROFUNDITAS))
    {
        _errorem(p, "meta prava", titulus);
        redde textura;
    }
    textura.ansa = ansae_capere(&p->ansae_texturarum, titulus);
    index        = ansae_index(&p->ansae_texturarum, textura.ansa);
    si (index < 0)
    {
        _errorem(p, "tabula texturarum plena", titulus);
        textura.ansa = ZEPHYRUM;
        redde textura;
    }
    t = &p->texturae[index];
    memset(&descriptio, ZEPHYRUM, magnitudo(descriptio));
    descriptio.Width             = (UINT)latitudo;
    descriptio.Height            = (UINT)altitudo;
    descriptio.MipLevels         = I;
    descriptio.ArraySize         = I;
    descriptio.SampleDesc.Count  = I;
    si (forma == PICTRIX_META_PROFUNDITAS)
    {
        /* sine typo: ut profunditas scribitur, ut r32 legitur */
        descriptio.Format     = DXGI_FORMAT_R32_TYPELESS;
        descriptio.BindFlags  = D3D11_BIND_DEPTH_STENCIL
                              | D3D11_BIND_SHADER_RESOURCE;
        memset(&visa, ZEPHYRUM, magnitudo(visa));
        visa.Format               = DXGI_FORMAT_R32_FLOAT;
        visa.ViewDimension        = D3D11_SRV_DIMENSION_TEXTURE2D;
        visa.Texture2D.MipLevels  = I;
        memset(&profundum, ZEPHYRUM, magnitudo(profundum));
        profundum.Format         = DXGI_FORMAT_D32_FLOAT;
        profundum.ViewDimension  = D3D11_DSV_DIMENSION_TEXTURE2D;
        r = ID3D11Device_CreateTexture2D(p->machina, &descriptio,
            NIHIL, &t->res);
        si (SUCCEEDED(r) && t->res)
        {
            r = ID3D11Device_CreateShaderResourceView(p->machina,
                (ID3D11Resource*)t->res, &visa, &t->visa);
        }
        si (SUCCEEDED(r) && t->res)
        {
            r = ID3D11Device_CreateDepthStencilView(p->machina,
                (ID3D11Resource*)t->res, &profundum, &t->profundum);
        }
    }
    alioquin
    {
        descriptio.Format     = forma == PICTRIX_META_RGBA16F
            ? DXGI_FORMAT_R16G16B16A16_FLOAT
            : DXGI_FORMAT_R8G8B8A8_UNORM;
        descriptio.BindFlags  = D3D11_BIND_RENDER_TARGET
                              | D3D11_BIND_SHADER_RESOURCE;
        r = ID3D11Device_CreateTexture2D(p->machina, &descriptio,
            NIHIL, &t->res);
        si (SUCCEEDED(r) && t->res)
        {
            r = ID3D11Device_CreateShaderResourceView(p->machina,
                (ID3D11Resource*)t->res, NIHIL, &t->visa);
        }
        si (SUCCEEDED(r) && t->res)
        {
            r = ID3D11Device_CreateRenderTargetView(p->machina,
                (ID3D11Resource*)t->res, NIHIL, &t->meta);
        }
    }
    si (FAILED(r) || !t->res || !t->visa
        || (!t->meta && !t->profundum))
    {
        _texturam_tollere(p, index);
        (vacuum)ansae_solvere(&p->ansae_texturarum, textura.ansa);
        si (!_amissionem_notare(p, r))
        {
            _errorem(p, "meta creari non potest", titulus);
        }
        textura.ansa = ZEPHYRUM;
        redde textura;
    }
    t->latitudo  = latitudo;
    t->altitudo  = altitudo;
    t->octeti    = latitudo * altitudo
        * (forma == PICTRIX_META_RGBA16F ? VIII : IV);
    _nominare((ID3D11DeviceChild*)t->res, titulus);
    redde textura;
}

b32
pictrix_metam_ponere (
           Pictrix* p,
    PictrixTextura  color,
    PictrixTextura  profunditas,
      constans f32* purgatio,
               b32  profunditatem_purgare)
{
    ID3D11ShaderResourceView* nullae[PICTRIX_TEXTURAE_MAXIMAE];
                     Textura* tc = NIHIL;
                     Textura* tp = NIHIL;
                       FLOAT  colores[IV];
                         s32  index;

    si (!p || !p->texturae)
    {
        redde FALSUM;
    }
    p->meta_valet = FALSUM;
    si (!p->in_quadro)
    {
        _errorem(p, "meta extra quadrum ponitur", NIHIL);
        redde FALSUM;
    }
    si (color.ansa != ZEPHYRUM)
    {
        index = ansae_index(&p->ansae_texturarum, color.ansa);
        si (index < 0 || !p->texturae[index].meta)
        {
            _errorem(p, "meta coloris non vivit aut meta non est",
                NIHIL);
            redde FALSUM;
        }
        tc = &p->texturae[index];
    }
    si (profunditas.ansa != ZEPHYRUM)
    {
        index = ansae_index(&p->ansae_texturarum, profunditas.ansa);
        si (index < 0 || !p->texturae[index].profundum)
        {
            _errorem(p, "meta profunditatis non vivit aut"
                " profunditas non est", NIHIL);
            redde FALSUM;
        }
        tp = &p->texturae[index];
    }
    si (tc && tp && (   tc->latitudo != tp->latitudo
                     || tc->altitudo != tp->altitudo))
    {
        _errorem(p, "metae magnitudine differunt", NIHIL);
        redde FALSUM;
    }
    /* textura quae meta fit in loco legendi manere non debet */
    memset(nullae, ZEPHYRUM, magnitudo(nullae));
    ID3D11DeviceContext_PSSetShaderResources(p->contextus, ZEPHYRUM,
        PICTRIX_TEXTURAE_MAXIMAE, nullae);
    si (!tc && !tp)
    {
        _metam_fenestrae(p);
    }
    alioquin
    {
        p->meta_currens         = tc ? tc->meta : NIHIL;
        p->profundum_currens    = tp ? tp->profundum : NIHIL;
        p->currens_latitudo     = tc ? tc->latitudo : tp->latitudo;
        p->currens_altitudo     = tc ? tc->altitudo : tp->altitudo;
        p->currens_color        = color.ansa;
        p->currens_profunditas  = profunditas.ansa;
        p->meta_valet           = VERUM;
        p->visus_latitudo       = ZEPHYRUM;
        p->visus_altitudo       = ZEPHYRUM;
    }
    si (!p->meta_valet)
    {
        redde FALSUM;
    }
    ID3D11DeviceContext_OMSetRenderTargets(p->contextus,
        p->meta_currens ? I : ZEPHYRUM,
        p->meta_currens ? &p->meta_currens : NIHIL,
        p->profundum_currens);
    si (purgatio && p->meta_currens)
    {
        colores[0] = purgatio[0];
        colores[1] = purgatio[1];
        colores[2] = purgatio[2];
        colores[3] = purgatio[3];
        ID3D11DeviceContext_ClearRenderTargetView(p->contextus,
            p->meta_currens, colores);
    }
    si (profunditatem_purgare && p->profundum_currens)
    {
        ID3D11DeviceContext_ClearDepthStencilView(p->contextus,
            p->profundum_currens, D3D11_CLEAR_DEPTH, 0.0f, ZEPHYRUM);
    }
    redde VERUM;
}

i32
pictrix_solvendae (
    constans Pictrix* p)
{
    redde p ? p->solvendarum : ZEPHYRUM;
}

b32
pictrix_tabulae_locus (
           constans Pictrix* p,
    constans TabulaPixelorum* tabula,
                        i32  x,
                        i32  y,
                        i32  latitudo,
                        i32  altitudo,
                        i32* metae_x,
                        i32* metae_y,
                        i32* metae_latitudo,
                        i32* metae_altitudo)
{
    i32 lata;
    i32 alta;
    i32 dexter;
    i32 imus_margo;

    si (   !p || !tabula || !metae_x || !metae_y || !metae_latitudo
        || !metae_altitudo || p->latitudo == ZEPHYRUM
        || p->altitudo == ZEPHYRUM || tabula->latitudo == ZEPHYRUM
        || tabula->altitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    windows_metam_computare(p->latitudo, p->altitudo, tabula->latitudo,
        tabula->altitudo, &lata, &alta);
    /* margines singuli feruntur, ne rectangula vicina hient */
    dexter           = (x + latitudo) * lata / tabula->latitudo;
    imus_margo       = (y + altitudo) * alta / tabula->altitudo;
    *metae_x         = x * lata / tabula->latitudo;
    *metae_y         = y * alta / tabula->altitudo;
    *metae_latitudo  = dexter - *metae_x;
    *metae_altitudo  = imus_margo - *metae_y;
    redde VERUM;
}

i32
pictrix_errores (
    constans Pictrix* p)
{
    redde p ? p->errores : ZEPHYRUM;
}

constans character*
pictrix_error_ultimus (
    constans Pictrix* p)
{
    redde p ? p->error : "";
}

i32
pictrix_res_vivae (
    constans Pictrix* p)
{
    si (!p || !p->copiae)
    {
        redde ZEPHYRUM;
    }
    redde ansae_vivae(&p->ansae_copiarum)
        + ansae_vivae(&p->ansae_texturarum)
        + ansae_vivae(&p->ansae_apparatuum);
}

i32
pictrix_rem_vivam_legere (
    constans Pictrix* p,
                 i32  numerus,
           character* meta,
                 i32  capacitas)
{
    constans character* genus    = "copia: ";
    constans character* titulus;
        constans Ansae* ansae;
                   i32  longitudo;
                   i32  reliquum;

    si (!p || !p->copiae || !meta || capacitas == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    meta[0] = '\0';
    ansae = &p->ansae_copiarum;
    si (numerus >= ansae_vivae(ansae))
    {
        numerus -= ansae_vivae(ansae);
        ansae    = &p->ansae_texturarum;
        genus    = "textura: ";
        si (numerus >= ansae_vivae(ansae))
        {
            numerus -= ansae_vivae(ansae);
            ansae    = &p->ansae_apparatuum;
            genus    = "apparatus: ";
        }
    }
    si (numerus >= ansae_vivae(ansae))
    {
        redde ZEPHYRUM;
    }
    titulus    = ansae_titulus(ansae, ansae_viva(ansae, numerus));
    longitudo  = (i32)strlen(genus);
    si (longitudo > capacitas - I)
    {
        longitudo = capacitas - I;
    }
    memcpy(meta, genus, longitudo);
    reliquum = (i32)strlen(titulus);
    si (reliquum > capacitas - I - longitudo)
    {
        reliquum = capacitas - I - longitudo;
    }
    memcpy(meta + longitudo, titulus, reliquum);
    meta[longitudo + reliquum] = '\0';
    redde longitudo + reliquum;
}

vacuum
pictrix_horologium_incipere (
    Pictrix* p,
        i32  locus)
{
    Horologium* h;

    si (!p || !p->in_quadro || locus >= PICTRIX_HOROLOGIA
        || p->horologium_apertum >= 0)
    {
        redde;
    }
    h = &p->horologia[p->quadrum % HOROLOGII_ANULUS].loci[locus];
    si (h->clausum)
    {
        redde;      /* locus semel per quadrum */
    }
    ID3D11DeviceContext_End(p->contextus,
        (ID3D11Asynchronous*)h->initium);
    h->submissio           = fenestra_tempus_obtinere_pulsus();
    p->horologium_apertum  = (s32)locus;
    commentarius_incipere(p->notae.linea,
        pictrix_notae_titulus(&p->notae, locus));
}

vacuum
pictrix_horologium_finire (
    Pictrix* p,
        i32  locus)
{
    Horologium* h;

    si (!p || !p->in_quadro || p->horologium_apertum != (s32)locus)
    {
        redde;
    }
    h = &p->horologia[p->quadrum % HOROLOGII_ANULUS].loci[locus];
    ID3D11DeviceContext_End(p->contextus,
        (ID3D11Asynchronous*)h->finis);
    h->clausum             = VERUM;
    commentarius_finire(p->notae.linea);
    p->horologium_apertum  = -1;
}

vacuum
pictrix_horologium_nominare (
               Pictrix* p,
                   i32  locus,
    constans character* titulus)
{
    si (p)
    {
        pictrix_notae_nominare(&p->notae, locus, titulus);
    }
}

vacuum
pictrix_commentarium_ponere (
         Pictrix* p,
    Commentarius* commentarius)
{
    si (p)
    {
        pictrix_notae_ponere(&p->notae, commentarius);
    }
}

CommentariiLinea*
pictrix_commentarii_linea (
    constans Pictrix* p)
{
    redde p ? commentarius_linea_domini(p->notae.commentarius) : NIHIL;
}

f64
pictrix_horologium_ms (
    constans Pictrix* p,
                 i32  locus)
{
    redde p && locus < PICTRIX_HOROLOGIA ? p->horologii_ms[locus]
                                        : -1.0;
}

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
nomen integer pictrix_windows_vacuum;

#endif /* _WIN32 */
