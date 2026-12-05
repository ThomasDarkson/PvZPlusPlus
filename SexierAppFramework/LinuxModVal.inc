#include "ModVal.h"
#include <charconv>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <limits>
#include <map>
#include <optional>
#include <string_view>
#include <variant>
#include <vector>
#include <cctype>

namespace {
using LinuxModValue = std::variant<int, double, std::string>;
struct LinuxModSite {
    std::string file;
    int line = 0;
    LinuxModValue value;
    bool changed = false;
};
std::map<std::string, LinuxModSite> linuxModSites;
std::map<std::string, int> linuxModEnums;

bool LinuxModSpace(char c) { return std::isspace(static_cast<unsigned char>(c)); }
bool LinuxModIdentifier(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; }
std::string_view LinuxModTrim(std::string_view v) {
    while (!v.empty() && LinuxModSpace(v.front())) v.remove_prefix(1);
    while (!v.empty() && LinuxModSpace(v.back())) v.remove_suffix(1);
    return v;
}
int LinuxModLine(std::string_view value) {
    int n = 0;
    auto r = std::from_chars(value.data(), value.data()+value.size(), n);
    return r.ec == std::errc{} && r.ptr == value.data()+value.size() && n > 0 ? n : 0;
}
LinuxModSite& LinuxModRegister(const char* site, LinuxModValue original) {
    auto [it, inserted] = linuxModSites.try_emplace(site, LinuxModSite{"", 0, original});
    if (inserted) {
        std::string_view id(it->first);
        constexpr std::string_view prefix = "SEXIER_SEXIERMODVAL";
        if (id.starts_with(prefix)) {
            auto last = id.rfind(',');
            if (last != std::string_view::npos && last > prefix.size()) {
                auto pos = last;
                while (pos > prefix.size() && std::isdigit(static_cast<unsigned char>(id[pos-1]))) --pos;
                if (pos < last) {
                    it->second.file = std::string(id.substr(prefix.size(), pos-prefix.size()));
                    it->second.line = LinuxModLine(id.substr(last+1));
                }
            }
        }
    }
    return it->second;
}
using LinuxModCalls = std::map<int, std::vector<std::string>>;
LinuxModCalls LinuxModScan(std::string_view source) {
    LinuxModCalls calls;
    int line = 1;
    auto quotedEnd = [&](size_t p) {
        char quote = source[p++];
        while (p < source.size()) {
            if (source[p] == '\\') { p += (p+1 < source.size() ? 2 : 1); continue; }
            if (source[p++] == quote) break;
        }
        return p;
    };
    for (size_t i=0; i<source.size();) {
        size_t next = i+1;
        if (source[i] == '/' && i+1 < source.size() && source[i+1] == '/') {
            next = source.find('\n', i+2); if (next == source.npos) next=source.size();
        } else if (source[i] == '/' && i+1 < source.size() && source[i+1] == '*') {
            next = source.find("*/", i+2); next = next == source.npos ? source.size() : next+2;
        } else if (source[i] == '"' || source[i] == '\'') {
            next = quotedEnd(i);
        } else if (source[i]=='M' && (i==0 || !LinuxModIdentifier(source[i-1]))) {
            size_t p=i+1;
            if (p<source.size() && source[p]>='1' && source[p]<='9') ++p;
            while (p<source.size() && (source[p]==' ' || source[p]=='\t')) ++p;
            if (p<source.size() && source[p]=='(') {
                size_t begin=++p;
                while (p<source.size() && source[p]!='\n' && source[p]!=')') {
                    if (source[p]=='"' || source[p]=='\'') p=quotedEnd(p);
                    else ++p;
                }
                if (p<source.size() && source[p]==')') calls[line].emplace_back(LinuxModTrim(source.substr(begin,p-begin)));
            }
        }
        for (size_t p=i; p<next; ++p) if (source[p]=='\n') ++line;
        i=next;
    }
    return calls;
}
std::optional<LinuxModValue> LinuxModParse(std::string_view token, const LinuxModValue& type) {
    if (std::holds_alternative<std::string>(type)) {
        if (token.size()<2 || token.front()!='"' || token.back()!='"') return {};
        std::string value;
        for (size_t i=1; i+1<token.size(); ++i) {
            char c=token[i];
            if (c=='"') return {};
            if (c=='\\') {
                if (++i+1>=token.size()) return {};
                switch (token[i]) {
                    case 'n': c='\n'; break; case 't': c='\t'; break;
                    case 'r': c='\r'; break; case '\\': c='\\'; break;
                    case '"': c='"'; break; default: return {};
                }
            }
            value+=c;
        }
        return LinuxModValue(std::move(value));
    }
    if (std::holds_alternative<int>(type)) {
        auto named=linuxModEnums.find(std::string(token));
        if (named!=linuxModEnums.end()) return LinuxModValue(named->second);
        std::string text(token); char* end=nullptr; errno=0;
        auto digits=token; if (!digits.empty() && (digits.front()=='-' || digits.front()=='+')) digits.remove_prefix(1);
        int base=(digits.starts_with("0x") || digits.starts_with("0X")) ? 16 : 10;
        long n=std::strtol(text.c_str(), &end, base);
        if (end==text.c_str() || *end || errno==ERANGE || n<std::numeric_limits<int>::min() || n>std::numeric_limits<int>::max()) return {};
        return LinuxModValue(static_cast<int>(n));
    }
    if (!token.empty() && (token.back()=='f' || token.back()=='F')) token.remove_suffix(1);
    std::string text(token); char* end=nullptr; errno=0;
    double n=std::strtod(text.c_str(), &end);
    if (end==text.c_str() || *end || errno==ERANGE || !std::isfinite(n)) return {};
    return LinuxModValue(n);
}
}

int Sexier::ModVal(int, const char* site, int value) {
    auto& entry=LinuxModRegister(site,value); auto p=std::get_if<int>(&entry.value); return p && entry.changed ? *p : value;
}
double Sexier::ModVal(int, const char* site, double value) {
    auto& entry=LinuxModRegister(site,value); auto p=std::get_if<double>(&entry.value); return p && entry.changed ? *p : value;
}
float Sexier::ModVal(int area, const char* site, float value) { return static_cast<float>(ModVal(area,site,static_cast<double>(value))); }
const char* Sexier::ModVal(int, const char* site, const char* value) {
    auto& entry=LinuxModRegister(site,std::string(value)); auto p=std::get_if<std::string>(&entry.value); return p && entry.changed ? p->c_str() : value;
}
void Sexier::AddModValEnum(const std::string& name, int value) { linuxModEnums[name]=value; }
bool Sexier::ReparseModValues() {
    std::map<std::string, LinuxModCalls> files;
    std::vector<std::pair<LinuxModSite*, LinuxModValue>> updates;
    for (auto& [id, site]:linuxModSites) {
        if (site.file.empty() || site.line<=0) continue;
        auto [it, inserted]=files.try_emplace(site.file);
        if (inserted) {
            std::ifstream file(site.file, std::ios::binary);
            if (!file) { std::fprintf(stderr,"ModVal: cannot open %s\n",site.file.c_str()); return false; }
            std::string text((std::istreambuf_iterator<char>(file)),{});
            if (file.bad()) return false;
            it->second=LinuxModScan(text);
        }
        auto found=it->second.find(site.line);
        if (found==it->second.end() || found->second.size()!=1) {
            std::fprintf(stderr,"ModVal: missing or ambiguous site %s:%d\n",site.file.c_str(),site.line); return false;
        }
        auto value=LinuxModParse(found->second.front(),site.value);
        if (!value) { std::fprintf(stderr,"ModVal: unsupported literal %s:%d\n",site.file.c_str(),site.line); return false; }
        if (!site.changed || *value!=site.value) updates.emplace_back(&site,std::move(*value));
    }
    for (auto& [site, value]:updates) { site->value=std::move(value); site->changed=true; }
    return !updates.empty();
}
