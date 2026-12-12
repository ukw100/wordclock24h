/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * compat.h - ESP8266 -> ESP32 API compatibility for the network code (former ESP-uclock sketch)
 *
 *   - LittleFS: ESP8266 accepts "file.txt", ESP32 requires absolute paths "/file.txt". LittleFS.begin() formats an empty partition.
 *     Provides Dir (openDir/next/fileName) and FSInfo (info()).
 *   - names of the HTTP OTA update classes
 *
 * Must be included after <LittleFS.h>: it redefines the identifier "LittleFS" to the compatibility object.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#ifndef COMPAT_H
#define COMPAT_H

#include <Arduino.h>
#include <FS.h>
#include <LittleFS.h>
#include <HTTPUpdate.h>
#include <Update.h>

#define getFlashChipRealSize getFlashChipSize
typedef HTTPUpdateResult    t_httpUpdate_return;
#define ESPhttpUpdate       httpUpdate

typedef struct
{
    size_t  totalBytes;
    size_t  usedBytes;
    size_t  blockSize;
    size_t  pageSize;
    size_t  maxOpenFiles;
    size_t  maxPathLength;
} FSInfo;

class Dir
{
    public:
        Dir (void) { }
        Dir (File root) : _root (root) { }

        bool next (void)
        {
            _cur = _root.openNextFile ();
            return (bool) _cur;
        }

        String fileName (void)
        {
            String n = _cur.name ();
            int    i = n.lastIndexOf ('/');
            return i >= 0 ? n.substring (i + 1) : n;
        }

        File    openFile (const char * mode) { (void) mode; return _cur; }
        size_t  fileSize (void)         { return _cur.size (); }
        bool    isDirectory (void)      { return _cur.isDirectory (); }

    private:
        File    _root;
        File    _cur;
};

class LittleFsCompat
{
    public:
        bool begin (void)               { return LittleFS.begin (true); }       // true: format if mount fails (first boot)
        void end (void)                 { LittleFS.end (); }
        bool format (void)              { return LittleFS.format (); }

        File open (const char * path, const char * mode = "r")
        {
            String p = abs (path);
            return LittleFS.open (p, mode);
        }

        File open (const String & path, const char * mode = "r")    { return open (path.c_str (), mode); }

        bool exists (const char * path)                 { String p = abs (path); return LittleFS.exists (p); }
        bool remove (const char * path)                 { String p = abs (path); return LittleFS.remove (p); }
        bool rename (const char * a, const char * b)    { String pa = abs (a); String pb = abs (b); return LittleFS.rename (pa, pb); }

        Dir openDir (const char * path)
        {
            String p = abs (path);
            File   root = LittleFS.open (p);
            return Dir (root);
        }

        bool info (FSInfo & fi)
        {
            fi.totalBytes    = LittleFS.totalBytes ();
            fi.usedBytes     = LittleFS.usedBytes ();
            fi.blockSize     = 4096;
            fi.pageSize      = 256;
            fi.maxOpenFiles  = 10;
            fi.maxPathLength = 31;
            return true;
        }

    private:
        static String abs (const char * path)
        {
            String p = path ? path : "";
            return (p.length () && p[0] == '/') ? p : "/" + p;
        }
};

extern LittleFsCompat   LittleFsCompatInstance;

#define LittleFS        LittleFsCompatInstance

#endif
