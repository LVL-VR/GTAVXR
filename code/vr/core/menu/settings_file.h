#pragma once
// The profile's settings file, written once per change set. Between open and commit every write lands in memory; commit
// writes a complete new file beside the old one and swaps them, so a power cut leaves either the old or the new settings.
// Same rules as the Windows profile functions: names ignore case, the first match wins, everything else stays as it was.
#include <windows.h>
#include <string.h>

namespace gx_settings_file
{
struct Buffer
{
    enum
    {
        CAPACITY = 256 * 1024
    };
    char text[CAPACITY], before[CAPACITY], path[600];
    unsigned size, sizeBefore;
    bool open, overflow;
    volatile LONG owner; // thread id; another thread waits for its commit
};
inline Buffer& buffer()
{
    static Buffer b; // zero: static storage
    return b;
}
inline bool mine(const char* path)
{
    const Buffer& b = buffer();
    return b.owner == LONG(GetCurrentThreadId()) && b.open && path && !_stricmp(path, b.path);
}
struct Line
{
    unsigned begin, end, next; // [begin,end) without its line break; next = start of the following line
};
inline Line lineAt(const Buffer& b, unsigned at)
{
    Line l;
    l.begin = at;
    unsigned i = at;
    while (i < b.size && b.text[i] != '\n')
        ++i;
    l.next = i < b.size ? i + 1 : i;
    l.end = i;
    while (l.end > l.begin && (b.text[l.end - 1] == '\r' || b.text[l.end - 1] == ' ' || b.text[l.end - 1] == '\t'))
        --l.end;
    while (l.begin < l.end && (b.text[l.begin] == ' ' || b.text[l.begin] == '\t'))
        ++l.begin;
    return l;
}
inline bool same(const char* a, unsigned n, const char* name)
{
    return n == strlen(name) && !_strnicmp(a, name, n);
}
inline bool replace(Buffer& b, unsigned from, unsigned to, const char* value, unsigned n)
{
    if (b.size - (to - from) + n > unsigned(Buffer::CAPACITY))
    {
        b.overflow = true;
        return false;
    }
    memmove(b.text + from + n, b.text + to, b.size - to);
    if (n)
        memcpy(b.text + from, value, n);
    b.size = b.size - (to - from) + n;
    return true;
}
// body = first line after the header; end = the next header or the end of the file; tail = after the last used line
inline bool section(const Buffer& b, const char* name, unsigned& body, unsigned& end, unsigned& tail)
{
    bool inside = false;
    for (unsigned at = 0; at < b.size;)
    {
        const Line l = lineAt(b, at);
        if (l.end > l.begin && b.text[l.begin] == '[')
        {
            if (inside)
            {
                end = at;
                return true;
            }
            unsigned close = l.begin + 1;
            while (close < l.end && b.text[close] != ']')
                ++close;
            if (same(b.text + l.begin + 1, close - l.begin - 1, name))
            {
                inside = true;
                body = tail = l.next;
            }
        }
        else if (inside && l.end > l.begin)
            tail = l.next;
        at = l.next;
    }
    end = b.size;
    return inside;
}
inline bool endsWithBreak(const Buffer& b, unsigned at)
{
    return !at || b.text[at - 1] == '\n';
}
inline bool append(Buffer& b, unsigned& at, const char* text)
{
    const unsigned n = unsigned(strlen(text));
    if (!replace(b, at, at, text, n))
        return false;
    at += n;
    return true;
}
inline bool header(Buffer& b, const char* name, unsigned& at)
{
    at = b.size;
    return (endsWithBreak(b, at) || append(b, at, "\r\n")) && append(b, at, "[") && append(b, at, name) &&
           append(b, at, "]\r\n");
}
inline bool set(Buffer& b, const char* name, const char* key, const char* value)
{
    unsigned body, end, tail;
    if (!section(b, name, body, end, tail))
    {
        if (!value)
            return true;
        if (!header(b, name, tail))
            return false;
        body = end = tail;
    }
    for (unsigned at = body; at < end;)
    {
        const Line l = lineAt(b, at);
        unsigned equal = l.begin;
        while (equal < l.end && b.text[equal] != '=')
            ++equal;
        unsigned stop = equal;
        while (stop > l.begin && (b.text[stop - 1] == ' ' || b.text[stop - 1] == '\t'))
            --stop;
        if (equal < l.end && same(b.text + l.begin, stop - l.begin, key))
        {
            if (!value)
                return replace(b, at, l.next, "", 0);
            unsigned last = l.next;
            while (last > equal + 1 && (b.text[last - 1] == '\n' || b.text[last - 1] == '\r'))
                --last;
            return replace(b, equal + 1, last, value, unsigned(strlen(value)));
        }
        at = l.next;
    }
    if (!value)
        return true;
    return (endsWithBreak(b, tail) || append(b, tail, "\r\n")) && append(b, tail, key) && append(b, tail, "=") &&
           append(b, tail, value) && append(b, tail, "\r\n");
}
inline bool setSection(Buffer& b, const char* name, const char* list)
{
    unsigned body, end, tail;
    if (!section(b, name, body, end, tail))
    {
        if (!header(b, name, tail))
            return false;
        body = tail;
    }
    if (!replace(b, body, tail, "", 0))
        return false;
    tail = body;
    if (!endsWithBreak(b, tail) && !append(b, tail, "\r\n"))
        return false;
    for (const char* row = list; row && *row; row += strlen(row) + 1)
        if (!append(b, tail, row) || !append(b, tail, "\r\n"))
            return false;
    return true;
}
inline bool write(const char* name, const char* key, const char* value, const char* path)
{
    if (mine(path) && name && key)
        return set(buffer(), name, key, value);
    return WritePrivateProfileStringA(name, key, value, path) != 0;
}
inline bool writeSection(const char* name, const char* list, const char* path)
{
    if (mine(path) && name)
        return setSection(buffer(), name, list);
    return WritePrivateProfileSectionA(name, list, path) != 0;
}
class Batch
{
    bool entered_, open_;

    Batch(const Batch&);
    Batch& operator=(const Batch&);

  public:
    explicit Batch(const char* path) : entered_(false), open_(false)
    {
        Buffer& b = buffer();
        const LONG self = LONG(GetCurrentThreadId());
        if (b.owner == self || !path || strlen(path) >= sizeof(b.path))
            return; // nested: the outer batch commits
        while (InterlockedCompareExchange(&b.owner, self, 0) != 0)
            Sleep(1);
        entered_ = true;
        strcpy_s(b.path, path);
        b.size = 0;
        b.overflow = false;
        WritePrivateProfileStringA(NULL, NULL, NULL, path);
        HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
        if (file == INVALID_HANDLE_VALUE)
        {
            // A new profile starts empty. Anything else (in use, no permission) goes through Windows as before.
            open_ = GetLastError() == ERROR_FILE_NOT_FOUND;
        }
        else
        {
            const DWORD length = GetFileSize(file, NULL);
            DWORD got = 0;
            open_ = length != INVALID_FILE_SIZE && length < DWORD(Buffer::CAPACITY - 64 * 1024) &&
                    ReadFile(file, b.text, length, &got, NULL) && got == length;
            CloseHandle(file);
            const unsigned char* t = reinterpret_cast<const unsigned char*>(b.text);
            if (open_ && got >= 2 && ((t[0] == 0xFF && t[1] == 0xFE) || (t[0] == 0xFE && t[1] == 0xFF)))
                open_ = false; // UTF-16: Windows knows how
            b.size = open_ ? unsigned(got) : 0;
        }
        memcpy(b.before, b.text, b.size);
        b.sizeBefore = b.size;
        b.open = open_;
    }
    ~Batch()
    {
        if (!entered_)
            return;
        buffer().open = false;
        InterlockedExchange(&buffer().owner, 0);
    }
    bool commit()
    {
        Buffer& b = buffer();
        if (!entered_ || !open_)
            return true; // written directly, or by the outer batch
        if (b.overflow)
            return false;
        b.open = false;
        open_ = false;
        if (b.size == b.sizeBefore && !memcmp(b.text, b.before, b.size))
            return true;
        char next[620];
        strcpy_s(next, b.path);
        strcat_s(next, ".next");
        HANDLE file = CreateFileA(next, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (file == INVALID_HANDLE_VALUE)
            return false;
        DWORD done = 0;
        const bool written = WriteFile(file, b.text, b.size, &done, NULL) && done == b.size && FlushFileBuffers(file);
        const bool closed = CloseHandle(file) != 0;
        bool swapped = false;
        for (unsigned tries = 0; written && closed && !swapped && tries < 5; ++tries)
        {
            if (tries)
                Sleep(2); // a scanner may hold the old file for a moment
            swapped = MoveFileExA(next, b.path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
        }
        if (!swapped)
            DeleteFileA(next);
        return swapped;
    }
};
// A change waits this long for the next one, so a slider is one write, not fifty.
class Pending
{
    ULONGLONG due_;

  public:
    enum
    {
        WAIT_MS = 600
    };
    Pending() : due_(0) {}
    void change(ULONGLONG now)
    {
        due_ = now + WAIT_MS;
    }
    bool take(ULONGLONG now, bool force)
    {
        if (!due_ || (!force && now < due_))
            return false;
        due_ = 0;
        return true;
    }
    bool waiting() const
    {
        return due_ != 0;
    }
};
}
