#pragma once
#include "../../../core/core/presentation_abi.h"
#include <windows.h>
#include <string.h>
namespace menyoo_vr
{
// The picture a page may show: the game's own shop photo of a vehicle.
enum PhotoState
{
    NoPhoto,
    PhotoLoading,
    PhotoReady,
    PhotoMissing
};
template <class Texture> struct PreparedFrame
{
    DrawFrame drawing;
    Texture* photo; // held only with PhotoReady
    unsigned photoState;
    bool visible;
    PreparedFrame() : photo(NULL), photoState(NoPhoto), visible(false)
    {
        memset(&drawing, 0, sizeof(drawing));
    }
    ~PreparedFrame()
    {
        clear();
    }
    void clear()
    {
        if (photo)
            photo->Release();
        photo = NULL;
        photoState = NoPhoto;
        visible = false;
    }

  private:
    PreparedFrame(const PreparedFrame&);
    PreparedFrame& operator=(const PreparedFrame&);
};
// Update publishes, render acquires. A page is never held back by its photo.
template <class Texture> class ResourceFrame
{
    CRITICAL_SECTION mutex_;
    PreparedFrame<Texture> stored_;
    ResourceFrame(const ResourceFrame&);
    ResourceFrame& operator=(const ResourceFrame&);
    struct Lock
    {
        CRITICAL_SECTION* value;
        explicit Lock(CRITICAL_SECTION& section) : value(&section)
        {
            EnterCriticalSection(value);
        }
        ~Lock()
        {
            LeaveCriticalSection(value);
        }
    };

  public:
    ResourceFrame()
    {
        InitializeCriticalSection(&mutex_);
    }
    ~ResourceFrame()
    {
        stored_.clear();
        DeleteCriticalSection(&mutex_);
    }
    // photo is borrowed: protected by the owned native script during this call.
    bool publish(const DrawFrame& drawing, Texture* photo, unsigned state)
    {
        if (!validDrawFrame(drawing) || !drawing.count)
            return false;
        PreparedFrame<Texture> previous; // released after the lock: a last Release can start engine work
        Lock lock(mutex_);
        if (stored_.visible && drawing.generation <= stored_.drawing.generation)
            return false;
        if (state == PhotoReady && !photo)
            state = PhotoMissing;
        previous.photo = stored_.photo;
        stored_.photo = state == PhotoReady ? photo : NULL;
        if (stored_.photo)
            stored_.photo->AddRef();
        stored_.photoState = state;
        stored_.drawing = drawing;
        stored_.visible = true;
        return true;
    }
    bool acquire(PreparedFrame<Texture>& out)
    {
        out.clear();
        Lock lock(mutex_);
        if (!stored_.visible)
            return false;
        out.drawing = stored_.drawing;
        out.photoState = stored_.photoState;
        out.photo = stored_.photo;
        if (out.photo)
            out.photo->AddRef();
        out.visible = true;
        return true;
    }
    void hide()
    {
        PreparedFrame<Texture> previous;
        Lock lock(mutex_);
        previous.photo = stored_.photo;
        stored_.photo = NULL;
        stored_.photoState = NoPhoto;
        stored_.visible = false;
        memset(&stored_.drawing, 0, sizeof(stored_.drawing));
    }
};
}
