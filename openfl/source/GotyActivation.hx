package;

import haxe.crypto.Sha256;
import haxe.io.Bytes;
import haxe.io.Path;
import sys.FileSystem;
import sys.io.File;

#if windows
@:cppFileCode('
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dpapi.h>
#include <cstring>
#include <string>
#ifdef _MSC_VER
#pragma comment(lib, "crypt32.lib")
#endif

namespace PvzActivation
{
    static std::wstring wide(const char* text)
    {
        int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, nullptr, 0);
        if (count <= 1) return {};
        std::wstring result(count, wchar_t{});
        if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, &result[0], count)) return {};
        result.pop_back();
        return result;
    }

    static DATA_BLOB payload(const char* value)
    {
        return {static_cast<DWORD>(std::strlen(value)), reinterpret_cast<BYTE*>(const_cast<char*>(value))};
    }

    static bool matches(const char* record, const char* expected)
    {
        const auto path = wide(record);
        if (path.empty()) return false;
        HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
            nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE) return false;
        BYTE bytes[16384];
        DWORD count = 0;
        LARGE_INTEGER size{};
        const bool read = GetFileSizeEx(file, &size) && size.QuadPart > 0 && size.QuadPart <= sizeof(bytes) &&
            ReadFile(file, bytes, static_cast<DWORD>(size.QuadPart), &count, nullptr) &&
            count == static_cast<DWORD>(size.QuadPart);
        CloseHandle(file);
        if (!read) return false;
        DATA_BLOB input{count, bytes}, clear{};
        if (!CryptUnprotectData(&input, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &clear))
            return false;
        const auto wanted = payload(expected);
        const bool valid = clear.cbData == wanted.cbData &&
            std::memcmp(clear.pbData, wanted.pbData, wanted.cbData) == 0;
        LocalFree(clear.pbData);
        return valid;
    }

    static bool save(const char* record, const char* value)
    {
        const auto path = wide(record);
        if (path.empty()) return false;
        const auto temp = path + L"." + std::to_wstring(GetCurrentProcessId()) + L".tmp";
        auto clear = payload(value);
        DATA_BLOB encrypted{};
        if (!CryptProtectData(&clear, nullptr, nullptr, nullptr, nullptr,
                CRYPTPROTECT_LOCAL_MACHINE | CRYPTPROTECT_UI_FORBIDDEN, &encrypted))
            return false;
        HANDLE file = CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
            FILE_ATTRIBUTE_NORMAL, nullptr);
        bool written = false;
        if (file != INVALID_HANDLE_VALUE)
        {
            DWORD count = 0;
            written = WriteFile(file, encrypted.pbData, encrypted.cbData, &count, nullptr) &&
                count == encrypted.cbData && FlushFileBuffers(file);
            CloseHandle(file);
        }
        LocalFree(encrypted.pbData);
        if (written && MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            return true;
        if (file != INVALID_HANDLE_VALUE) DeleteFileW(temp.c_str());
        return false;
    }
}
')
#elseif linux
@:cppFileCode('
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <string>

namespace PvzLinuxActivation
{
    static int openDirectory(const char* directory)
    {
        const int fd = open(directory, O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW);
        if (fd < 0) return -1;
        struct stat info{};
        if (fstat(fd, &info) != 0 || info.st_uid != geteuid() || (info.st_mode & 0022) != 0)
        {
            close(fd);
            return -1;
        }
        return fd;
    }

    static bool matches(const char* directory, const char* expected)
    {
        const int dir = openDirectory(directory);
        if (dir < 0) return false;
        const int fd = openat(dir, "goty-activation.dat", O_RDONLY | O_CLOEXEC | O_NOFOLLOW | O_NONBLOCK);
        close(dir);
        if (fd < 0) return false;
        struct stat info{};
        const size_t length = std::strlen(expected);
        bool valid = length > 0 && length <= 4096 && fstat(fd, &info) == 0 &&
            S_ISREG(info.st_mode) && info.st_uid == geteuid() && info.st_nlink == 1 &&
            (info.st_mode & 0077) == 0 && info.st_size == static_cast<off_t>(length);
        char bytes[4096];
        size_t done = 0;
        while (valid && done < length)
        {
            const ssize_t count = read(fd, bytes + done, length - done);
            if (count < 0 && errno == EINTR) continue;
            if (count <= 0) { valid = false; break; }
            done += static_cast<size_t>(count);
        }
        char extra;
        if (valid)
        {
            ssize_t count;
            do { count = read(fd, &extra, 1); } while (count < 0 && errno == EINTR);
            valid = count == 0 && std::memcmp(bytes, expected, length) == 0;
        }
        close(fd);
        return valid;
    }

    static bool save(const char* directory, const char* value)
    {
        const size_t length = std::strlen(value);
        if (length == 0 || length > 4096) return false;
        const int dir = openDirectory(directory);
        if (dir < 0) return false;
        int fd = -1;
        std::string temp;
        for (unsigned attempt = 0; attempt < 64; ++attempt)
        {
            temp = ".goty-activation." + std::to_string(getpid()) + "." + std::to_string(attempt) + ".tmp";
            fd = openat(dir, temp.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC | O_NOFOLLOW, 0600);
            if (fd >= 0 || errno != EEXIST) break;
        }
        if (fd < 0) { close(dir); return false; }
        size_t done = 0;
        bool valid = fchmod(fd, 0600) == 0;
        while (valid && done < length)
        {
            const ssize_t count = write(fd, value + done, length - done);
            if (count < 0 && errno == EINTR) continue;
            if (count <= 0) { valid = false; break; }
            done += static_cast<size_t>(count);
        }
        if (valid) valid = fsync(fd) == 0;
        if (close(fd) != 0) valid = false;
        if (valid) valid = renameat(dir, temp.c_str(), dir, "goty-activation.dat") == 0;
        if (valid) valid = fsync(dir) == 0;
        if (!valid) unlinkat(dir, temp.c_str(), 0);
        close(dir);
        return valid;
    }
}
')
#end
class GotyActivation
{
    static final trusted:Array<String> = GotyActivationConfig.configuredHashes();
    #if linux
    static var sessionVerified = false;
    #end

    public static function requireConfiguration():Void
    {
        if (trusted.length == 0)
            throw "This build has no trusted GOTY main.pak SHA-256 configured.";
    }

    static function recordPath():String
    {
        var appData = Sys.getEnv("LOCALAPPDATA");
        if (appData == null || appData == "") throw "Windows Local AppData is unavailable.";
        return Path.join([appData, "PVZScriptable", "goty-activation.dat"]);
    }

    static function payload(hash:String):String
    {
        return "PVZScriptable GOTY activation v1\n" + SysInfo.getArchitecture() + "\n" + hash;
    }

    #if linux
    static function linuxRecordDirectory():String
    {
        var data = Sys.getEnv("XDG_DATA_HOME");
        if (data == null || !StringTools.startsWith(data, "/"))
        {
            var home = Sys.getEnv("HOME");
            if (home == null || !StringTools.startsWith(home, "/")) throw "Linux home directory is unavailable.";
            data = Path.join([home, ".local/share"]);
        }
        return Path.join([data, "pvzplusplus", "activation"]);
    }

    static function linuxMachineBinding():String
    {
        for (path in ["/etc/machine-id", "/var/lib/dbus/machine-id"])
        {
            try
            {
                var id = StringTools.trim(File.getContent(path)).toLowerCase();
                if (~/^[0-9a-f]{32}$/.match(id) && id != "00000000000000000000000000000000")
                    return Sha256.encode("PVZScriptable GOTY Linux machine binding v1\n" + id);
            }
            catch (_:Dynamic) {}
        }
        throw "Linux machine identity is unavailable.";
    }

    static function linuxPayload(hash:String, binding:String):String
    {
        return "PVZScriptable GOTY Linux activation v1\n" + SysInfo.getArchitecture() + "\n" + hash + "\n" + binding;
    }
    #end

    public static function isActive():Bool
    {
        #if linux
        if (sessionVerified) return true;
        try
        {
            var directory:String = linuxRecordDirectory();
            var binding:String = linuxMachineBinding();
            var path = cpp.ConstCharStar.fromString(directory);
            for (hash in trusted)
            {
                var value:String = linuxPayload(hash, binding);
                var expected = cpp.ConstCharStar.fromString(value);
                if (untyped __cpp__("PvzLinuxActivation::matches({0}, {1})", path, expected)) return true;
            }
        }
        catch (_:Dynamic) {}
        #elseif windows
        var path = cpp.ConstCharStar.fromString(recordPath());
        for (hash in trusted)
        {
            var expected = cpp.ConstCharStar.fromString(payload(hash));
            if (untyped __cpp__("PvzActivation::matches({0}, {1})", path, expected)) return true;
        }
        #end
        return false;
    }

    public static function verify(path:String):{archive:Bytes, hash:String}
    {
        requireConfiguration();
        if (!FileSystem.exists(path) || FileSystem.isDirectory(path)) throw "Choose a GOTY main.pak file.";
        var archive = File.getBytes(path);
        var hash = Sha256.make(archive).toHex();
        if (!trusted.contains(hash)) throw "This main.pak does not match a trusted GOTY archive.";
        return {archive: archive, hash: hash};
    }

    public static function activate(hash:String):Void
    {
        if (!trusted.contains(hash)) throw "GOTY archive verification failed.";
        #if linux
        sessionVerified = true;
        try
        {
            var directory:String = linuxRecordDirectory();
            var value:String = linuxPayload(hash, linuxMachineBinding());
            FileSystem.createDirectory(directory);
            var path = cpp.ConstCharStar.fromString(directory);
            var record = cpp.ConstCharStar.fromString(value);
            untyped __cpp__("PvzLinuxActivation::save({0}, {1})", path, record);
        }
        catch (_:Dynamic) {}
        return;
        #elseif windows
        var record = recordPath();
        FileSystem.createDirectory(Path.directory(record));
        var path = cpp.ConstCharStar.fromString(record);
        var value = cpp.ConstCharStar.fromString(payload(hash));
        if (untyped __cpp__("PvzActivation::save({0}, {1})", path, value)) return;
        #end
        throw "Could not save the GOTY activation record.";
    }
}
