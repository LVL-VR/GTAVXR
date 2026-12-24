#pragma once
// GTA runs on one graphics card and the headset's program needs another. The error names both, so the Suite can offer the
// one change that helps this PC. high: which of the two Windows gives to a program that asks for high performance.
#include <dxgi1_6.h>
#include <wrl/client.h>
#include <cstdio>
#include <string>
namespace native_xr {
inline bool same_luid(const LUID& a,const LUID& b){return a.HighPart==b.HighPart&&a.LowPart==b.LowPart;}
inline std::string adapter_mismatch(const DXGI_ADAPTER_DESC& game,const DXGI_ADAPTER_DESC* headset,const LUID* high){
    char text[128];
    sprintf_s(text,"XR_ADAPTER_OR_FEATURE game=%04X:%04X headset=%04X:%04X high=%s",game.VendorId&0xffff,game.DeviceId&0xffff,
        headset?headset->VendorId&0xffff:0,headset?headset->DeviceId&0xffff:0,
        !high?"unknown":headset&&same_luid(*high,headset->AdapterLuid)?"headset":same_luid(*high,game.AdapterLuid)?"game":"other");
    return text;
}
inline std::string different_adapter(const DXGI_ADAPTER_DESC& game,const LUID& needed){
    if(same_luid(game.AdapterLuid,needed))return "XR_ADAPTER_OR_FEATURE";
    using Microsoft::WRL::ComPtr;
    ComPtr<IDXGIFactory6> factory;ComPtr<IDXGIAdapter> card,strong;DXGI_ADAPTER_DESC headset{},best{};
    // Windows before 1803 has no such list: the names are still useful there.
    ComPtr<IDXGIFactory4> older;
    if(FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&older))))return adapter_mismatch(game,nullptr,nullptr);
    const bool known=SUCCEEDED(older->EnumAdapterByLuid(needed,IID_PPV_ARGS(&card)))&&SUCCEEDED(card->GetDesc(&headset));
    const bool ranked=SUCCEEDED(older.As(&factory))&&SUCCEEDED(factory->EnumAdapterByGpuPreference(0,DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,IID_PPV_ARGS(&strong)))&&
        SUCCEEDED(strong->GetDesc(&best));
    return adapter_mismatch(game,known?&headset:nullptr,ranked?&best.AdapterLuid:nullptr);
}
}
