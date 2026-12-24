// Session only. Read swap images while acquired. Never retain runtime-owned images.
    ULONGLONG snapDue110=0;
    uint64_t snapFrame110=0;
    ComPtr<ID3D11Texture2D> snapTextures110[3];
    void clearSnap110() noexcept {
        for(auto& item:snapTextures110)item.Reset();
        snapFrame110=0;
    }
    struct Stereo114 { ComPtr<ID3D11Texture2D> views[2]; uint64_t id=0,gen=0; };
    Stereo114 shots114[3];
    bool burst114=false;
    unsigned stored114=0,drain114=0;
    void cancelBurst114() noexcept {
        clearSnap110(); snapDue110=0;burst114=false;stored114=drain114=0;
        for(auto& item:shots114)for(auto& view:item.views)view.Reset();
    }
    // Only owned staging resources survive EndFrame. Defer disk and mapping until the final pair.
    void drainBurst114() noexcept {
        if(!burst114||stored114!=3)return;
        if(state!=XR_SESSION_STATE_FOCUSED){cancelBurst114();return;}
        try{
            auto& shot=shots114[drain114];
            auto base=chainDataDir+L"\\burst-"+std::to_wstring(shot.gen)+L"-"+std::to_wstring(shot.id);
            for(int i=0;i<2;++i)snapTextures110[i].Swap(shot.views[i]);
            bool ok=saveSnap110(0,base+L"-L.bmp")&&saveSnap110(1,base+L"-R.bmp");
            clearSnap110();
            log(std::string("BURST114 frame=")+std::to_string(shot.id)+" pair="+(ok?"1":"0"));
            if(++drain114==3||!ok)cancelBurst114();
        }catch(...){cancelBurst114();}
    }
    void copySnap110(unsigned index,ID3D11Texture2D* texture) noexcept {
        if(burst114&&index==2)return;
        if(index==0){
            if(!snapDue110)return;
            const ULONGLONG now=GetTickCount64();
            if(now<snapDue110)return;
            const auto lastRequest110=snapDue110;snapDue110=0;clearSnap110();
            if(now>30000+lastRequest110||state!=XR_SESSION_STATE_FOCUSED){cancelBurst114();return;}
            snapFrame110=frame;
        }
        if(!snapFrame110||snapFrame110!=frame||index>2||!texture)return;
        D3D11_TEXTURE2D_DESC d{};texture->GetDesc(&d);
        if(!d.Width||!d.Height||d.Width>8192||d.Height>8192||d.SampleDesc.Count!=1||
           d.ArraySize!=1||d.MipLevels!=1||!swap_format(d.Format))return;
        if(burst114&&(d.Width!=width||d.Height!=height||uint64_t(d.Width)*d.Height*24>320ull*1024*1024))return;
        d.Usage=D3D11_USAGE_STAGING;d.BindFlags=0;d.CPUAccessFlags=D3D11_CPU_ACCESS_READ;d.MiscFlags=0;
        auto& dest=snapTextures110[index];dest.Reset();
        if(SUCCEEDED(device->CreateTexture2D(&d,nullptr,&dest)))context->CopyResource(dest.Get(),texture);
    }
    bool saveSnap110(unsigned index,const std::wstring& path) {
        auto* texture=snapTextures110[index].Get();if(!texture)return false;
        D3D11_TEXTURE2D_DESC d{};texture->GetDesc(&d);
        const bool rgba=d.Format==DXGI_FORMAT_R8G8B8A8_UNORM||d.Format==DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
        std::vector<unsigned char> bytes(d.Width*4);
        D3D11_MAPPED_SUBRESOURCE m{};
        if(FAILED(context->Map(texture,0,D3D11_MAP_READ,0,&m)))return false;
        HANDLE f=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
        const auto put=[&](const void* p,DWORD n){DWORD written=0;return WriteFile(f,p,n,&written,nullptr)&&written==n;};
        BITMAPFILEHEADER fh{};BITMAPINFOHEADER ih{};fh.bfType=0x4d42;fh.bfOffBits=sizeof(fh)+sizeof(ih);fh.bfSize=fh.bfOffBits+d.Width*d.Height*4;
        ih.biSize=sizeof(ih);ih.biWidth=d.Width;ih.biHeight=-LONG(d.Height);ih.biPlanes=1;ih.biBitCount=32;ih.biCompression=BI_RGB;
        bool ok=f!=INVALID_HANDLE_VALUE&&put(&fh,sizeof(fh))&&put(&ih,sizeof(ih));
        for(UINT y=0;ok&&y<d.Height;++y){
            memcpy(bytes.data(),static_cast<unsigned char*>(m.pData)+y*m.RowPitch,bytes.size());
            if(rgba)for(UINT j=0;j<d.Width*4;j+=4)std::swap(bytes[j],bytes[j+2]);
            ok=put(bytes.data(),d.Width*4);
        }
        if(f!=INVALID_HANDLE_VALUE)CloseHandle(f);
        context->Unmap(texture,0);return ok;
    }
    void finishSnap110(bool world,bool subs,unsigned layers) noexcept {
        if(!snapFrame110)return;
        if(burst114){
            if(!world||stored114>=3||frame!=snapFrame110||state!=XR_SESSION_STATE_FOCUSED||
               !snapTextures110[0]||!snapTextures110[1]){cancelBurst114();return;}
            auto& shot=shots114[stored114++];shot.id=frame;shot.gen=generation;
            for(int i=0;i<2;++i)shot.views[i].Swap(snapTextures110[i]);
            clearSnap110();
            if(stored114<3)snapDue110=GetTickCount64()+80;
            return;
        }
        try{
            if(world&&frame==snapFrame110&&state==XR_SESSION_STATE_FOCUSED){
                const auto base=chainDataDir+L"\\snapshot-"+std::to_wstring(generation)+L"-"+std::to_wstring(frame);
                const bool pair=snapTextures110[0]&&snapTextures110[1]&&saveSnap110(0,base+L"-L.bmp")&&saveSnap110(1,base+L"-R.bmp");
                const bool sub=pair&&subs&&saveSnap110(2,base+L"-subtitle.bmp");
                std::string report=std::string("SNAP110 ")+(pair?"pair=1":"pair=0")+" frame="+std::to_string(frame)+
                    " generation="+std::to_string(generation)+" layers="+std::to_string(layers)+" theatre="+std::to_string(theatre.active)+
                    " subtitles="+std::to_string(subs)+" subtitle_image="+std::to_string(sub)+" width="+std::to_string(width)+
                    " height="+std::to_string(height)+" render_w="+std::to_string(eyeChain.active()?eyeChain.render_width():width)+
                    " render_h="+std::to_string(eyeChain.active()?eyeChain.render_height():height)+" steamvr="+std::to_string(steamVrInput);
#ifdef GX_SESSION_CAPTURE110
                GxEyeChainStatus effective112{};
                eyeChain.status(effective112);
                report+=" sr="+std::to_string(effective112.upscale)+" nr="+std::to_string(effective112.neural_active)+
                    " chain="+std::to_string(effective112.state)+" filter="+std::to_string(eyeChain.detail112>>8)+
                    " strength="+std::to_string(eyeChain.detail112&255u);
#endif
                log(report);
                HANDLE meta=CreateFileW((base+L".txt").c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
                if(meta!=INVALID_HANDLE_VALUE){DWORD wrote=0;WriteFile(meta,report.c_str(),DWORD(report.size()),&wrote,nullptr);CloseHandle(meta);}
            }
        }catch(...){/* File and allocation failures must not fault the XR session. */}
        clearSnap110();
    }
