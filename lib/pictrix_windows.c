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
#include "windows_nuntii.h"

#ifdef _WIN32
#include <string.h>

#pragma comment(lib, "d3d11")
#pragma comment(lib, "dxgi")
#pragma comment(lib, "dxguid")
#pragma comment(lib, "d3dcompiler")

#define MONITUM_MAXIMUM  4096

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
          ID3D11SamplerState* captor;
            ID3D11BlendState* mixtio;
       ID3D11RasterizerState* rasura;
             ID3D11Texture2D* textura;
    ID3D11ShaderResourceView* textura_visa;
                         i32  textura_latitudo;
                         i32  textura_altitudo;
                         i32  latitudo;       /* metae, pixela vera */
                         i32  altitudo;
                         b32  sine_mora;
};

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
    redde SUCCEEDED(r) && p->meta ? VERUM : FALSUM;
}

interior vacuum
_metam_solvere (
    Pictrix* p)
{
    ID3D11DeviceContext_OMSetRenderTargets(p->contextus, ZEPHYRUM,
        NIHIL, NIHIL);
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
    si (FAILED(IDXGISwapChain_ResizeBuffers(p->catena, ZEPHYRUM,
        (UINT)latitudo, (UINT)altitudo, DXGI_FORMAT_UNKNOWN,
        ZEPHYRUM)))
    {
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
        b32  vigil)
{
    D3D_FEATURE_LEVEL gradus    = D3D_FEATURE_LEVEL_11_0;
    D3D_FEATURE_LEVEL obtentus;
      D3D_DRIVER_TYPE genus     = mollis ? D3D_DRIVER_TYPE_WARP
                                         : D3D_DRIVER_TYPE_HARDWARE;
              HRESULT r         = E_FAIL;

    si (vigil)
    {
        r = D3D11CreateDevice(NIHIL, genus, NIHIL,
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
        r = D3D11CreateDevice(NIHIL, genus, NIHIL, ZEPHYRUM, &gradus,
            I, D3D11_SDK_VERSION, &p->machina, &obtentus,
            &p->contextus);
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

interior ID3DBlob*
_umbratorem_vertere (
    constans character* introitus,
    constans character* scopus)
{
    ID3DBlob* codex   = NIHIL;
    ID3DBlob* errores = NIHIL;

    (vacuum)D3DCompile(UMBRATORES, magnitudo(UMBRATORES) - I,
        "pictrix", NIHIL, NIHIL, introitus, scopus, ZEPHYRUM, ZEPHYRUM,
        &codex, &errores);
    si (errores)
    {
        (vacuum)ID3D10Blob_Release(errores);
    }
    redde codex;
}

/* res fixae: umbratores, captor, mixtio, rasura (regula X: nihil
 * horum in ludo creatur) */
interior b32
_res_creare (
    Pictrix* p)
{
    D3D11_SAMPLER_DESC     captor;
    D3D11_BLEND_DESC       mixtio;
    D3D11_RASTERIZER_DESC  rasura;
                 ID3DBlob* codex;
                  HRESULT  r;

    codex = _umbratorem_vertere("vertices", "vs_4_0");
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
    codex = _umbratorem_vertere("pixela", "ps_4_0");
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

    memset(&captor, ZEPHYRUM, magnitudo(captor));
    captor.Filter          = D3D11_FILTER_MIN_MAG_MIP_POINT;
    captor.AddressU        = D3D11_TEXTURE_ADDRESS_CLAMP;
    captor.AddressV        = D3D11_TEXTURE_ADDRESS_CLAMP;
    captor.AddressW        = D3D11_TEXTURE_ADDRESS_CLAMP;
    captor.ComparisonFunc  = D3D11_COMPARISON_NEVER;
    captor.MaxLOD          = D3D11_FLOAT32_MAX;
    si (FAILED(ID3D11Device_CreateSamplerState(p->machina, &captor,
        &p->captor)))
    {
        redde FALSUM;
    }

    /* alpha rectum: fons * a + subiectum * (1 - a) */
    memset(&mixtio, ZEPHYRUM, magnitudo(mixtio));
    mixtio.RenderTarget[0].BlendEnable            = TRUE;
    mixtio.RenderTarget[0].SrcBlend               =
        D3D11_BLEND_SRC_ALPHA;
    mixtio.RenderTarget[0].DestBlend              =
        D3D11_BLEND_INV_SRC_ALPHA;
    mixtio.RenderTarget[0].BlendOp                = D3D11_BLEND_OP_ADD;
    mixtio.RenderTarget[0].SrcBlendAlpha          = D3D11_BLEND_ONE;
    mixtio.RenderTarget[0].DestBlendAlpha         =
        D3D11_BLEND_INV_SRC_ALPHA;
    mixtio.RenderTarget[0].BlendOpAlpha           = D3D11_BLEND_OP_ADD;
    mixtio.RenderTarget[0].RenderTargetWriteMask  =
        D3D11_COLOR_WRITE_ENABLE_ALL;
    si (FAILED(ID3D11Device_CreateBlendState(p->machina, &mixtio,
        &p->mixtio)))
    {
        redde FALSUM;
    }

    memset(&rasura, ZEPHYRUM, magnitudo(rasura));
    rasura.FillMode         = D3D11_FILL_SOLID;
    rasura.CullMode         = D3D11_CULL_NONE;
    rasura.DepthClipEnable  = TRUE;
    redde SUCCEEDED(ID3D11Device_CreateRasterizerState(p->machina,
        &rasura, &p->rasura)) ? VERUM : FALSUM;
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
    si (!p->ansa
        || !_machinam_creare(p, optiones->mollis, optiones->vigil)
        || !_catenam_creare(p)
        || !_metam_creare(p)
        || !_res_creare(p))
    {
        (vacuum)pictrix_destruere(p);
        redde NIHIL;
    }
    redde p;
}

i32
pictrix_destruere (
    Pictrix* p)
{
    i32 viva = ZEPHYRUM;

    si (!p)
    {
        redde ZEPHYRUM;
    }
    si (p->contextus)
    {
        ID3D11DeviceContext_ClearState(p->contextus);
    }
    _texturam_solvere(p);
    si (p->rasura)
    {
        (vacuum)ID3D11RasterizerState_Release(p->rasura);
    }
    si (p->mixtio)
    {
        (vacuum)ID3D11BlendState_Release(p->mixtio);
    }
    si (p->captor)
    {
        (vacuum)ID3D11SamplerState_Release(p->captor);
    }
    si (p->umbrator_pixelorum)
    {
        (vacuum)ID3D11PixelShader_Release(p->umbrator_pixelorum);
    }
    si (p->umbrator_verticum)
    {
        (vacuum)ID3D11VertexShader_Release(p->umbrator_verticum);
    }
    si (p->meta)
    {
        (vacuum)ID3D11RenderTargetView_Release(p->meta);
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
    memset(p, ZEPHYRUM, magnitudo(Pictrix));
    redde viva;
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

    si (!p || !p->catena || !_metam_aptare(p))
    {
        redde FALSUM;
    }
    purgatio[0] = (FLOAT)(color & 0xFFu) / 255.0f;
    purgatio[1] = (FLOAT)((color >> VIII) & 0xFFu) / 255.0f;
    purgatio[2] = (FLOAT)((color >> XVI) & 0xFFu) / 255.0f;
    purgatio[3] = (FLOAT)((color >> XXIV) & 0xFFu) / 255.0f;
    ID3D11DeviceContext_OMSetRenderTargets(p->contextus, I, &p->meta,
        NIHIL);
    ID3D11DeviceContext_ClearRenderTargetView(p->contextus, p->meta,
        purgatio);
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

    si (!p || !p->meta || !tabula || !tabula->pixela
        || tabula->latitudo == ZEPHYRUM || tabula->altitudo == ZEPHYRUM
        || !_texturam_parare(p, tabula->latitudo, tabula->altitudo))
    {
        redde FALSUM;
    }
    si (FAILED(ID3D11DeviceContext_Map(p->contextus,
        (ID3D11Resource*)p->textura, ZEPHYRUM, D3D11_MAP_WRITE_DISCARD,
        ZEPHYRUM, &locus)))
    {
        redde FALSUM;
    }
    linea       = tabula->latitudo * (i32)magnitudo(i32);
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

    windows_metam_computare(p->latitudo, p->altitudo, tabula->latitudo,
        tabula->altitudo, &meta_latitudo, &meta_altitudo);
    memset(&visus, ZEPHYRUM, magnitudo(visus));
    visus.Width     = (FLOAT)meta_latitudo;
    visus.Height    = (FLOAT)meta_altitudo;
    visus.MaxDepth  = 1.0f;

    ID3D11DeviceContext_RSSetViewports(p->contextus, I, &visus);
    ID3D11DeviceContext_RSSetState(p->contextus, p->rasura);
    ID3D11DeviceContext_OMSetBlendState(p->contextus,
        miscere ? p->mixtio : NIHIL, NIHIL, 0xFFFFFFFFu);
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
        &p->captor);
    ID3D11DeviceContext_Draw(p->contextus, III, ZEPHYRUM);
    redde VERUM;
}

b32
pictrix_praesentare (
    Pictrix* p)
{
    si (!p || !p->catena)
    {
        redde FALSUM;
    }
    redde SUCCEEDED(IDXGISwapChain_Present(p->catena,
        p->sine_mora ? ZEPHYRUM : I, ZEPHYRUM)) ? VERUM : FALSUM;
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

    si (!p || !p->catena || !pixela || !latitudo || !altitudo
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

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
nomen integer pictrix_windows_vacuum;

#endif /* _WIN32 */
