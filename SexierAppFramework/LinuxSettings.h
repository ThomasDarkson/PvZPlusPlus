#pragma once
#ifndef _WIN32
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <limits>
#include <cstring>
#include <unistd.h>
#include <cerrno>
#include <cstdlib>
namespace Sexier::LinuxSettings {
namespace fs = std::filesystem;
inline std::string encode(const std::string& s) {
    const char* hex="0123456789abcdef"; std::string out="k";
    for (unsigned char c:s) { if(c>='A'&&c<='Z') c+=32; out+=hex[c>>4]; out+=hex[c&15]; } return out;
}
inline std::string decode(const std::string& s) {
    if(s.empty()||s[0]!='k'||s.size()%2!=1) return {};
    std::string out; for(size_t i=1;i<s.size();i+=2) { auto a=std::strchr("0123456789abcdef",s[i]); auto b=std::strchr("0123456789abcdef",s[i+1]); if(!a||!b) return {}; auto n=[](char c){return c<='9'?c-'0':c-'a'+10;}; out+=char(n(s[i])*16+n(s[i+1])); } return out;
}
inline fs::path key(fs::path root, const std::string& name) {
    size_t pos=0; while(pos<name.size()) { auto end=name.find_first_of("\\/",pos); auto part=name.substr(pos,end==std::string::npos?end:end-pos); if(!part.empty()) root/=encode(part); if(end==std::string::npos) break; pos=end+1; } return root;
}
inline fs::path value(const fs::path& root,const std::string& name) {
    auto pos=name.find_last_of("\\/"); return key(root,pos==std::string::npos?"":name.substr(0,pos))/("v"+encode(pos==std::string::npos?name:name.substr(pos+1)));
}
inline bool write(const fs::path& root,const std::string& name,unsigned long type,const unsigned char* data,unsigned long len) {
    if(type>UINT32_MAX||len>UINT32_MAX||(!data&&len)) return false;
    auto path=value(root,name); std::error_code ec; fs::create_directories(path.parent_path(),ec); if(ec) return false;
    std::string tmp=path.string()+".XXXXXX"; int fd=mkstemp(tmp.data()); if(fd<0) return false;
    unsigned char header[8]; for(int i=0;i<4;i++){header[i]=type>>(8*i);header[i+4]=len>>(8*i);}
    auto put=[&](const unsigned char* p,size_t n){while(n){auto r=::write(fd,p,n);if(r<0&&errno==EINTR)continue;if(r<=0)return false;p+=r;n-=r;}return true;};
    bool ok=put(header,8)&&put(data,len)&&fsync(fd)==0; if(close(fd)!=0)ok=false;
    if(ok){fs::rename(tmp,path,ec);ok=!ec;} if(!ok)fs::remove(tmp,ec); return ok;
}
inline bool read(const fs::path& root,const std::string& name,unsigned long* type,unsigned char* data,unsigned long* len) {
    if(!type||!len)return false; std::ifstream in(value(root,name),std::ios::binary|std::ios::ate); if(!in)return false;
    auto size=in.tellg(); if(size<8)return false; in.seekg(0); unsigned char h[8]; if(!in.read(reinterpret_cast<char*>(h),8))return false;
    uint32_t t=0,n=0;for(int i=0;i<4;i++){t|=uint32_t(h[i])<<(8*i);n|=uint32_t(h[i+4])<<(8*i);} if(size-std::streamoff(8)!=std::streamoff(n))return false;
    auto capacity=*len;*len=n;*type=t;if(!data)return true;if(capacity<n)return false;return n==0||bool(in.read(reinterpret_cast<char*>(data),n));
}
inline bool eraseValue(const fs::path& root,const std::string& name){std::error_code ec;return fs::remove(value(root,name),ec)&&!ec;}
inline bool eraseKey(const fs::path& root,const std::string& name){auto p=key(root,name);if(p==root)return false;std::error_code ec;for(fs::directory_iterator it(p,ec),end;!ec&&it!=end;it.increment(ec)){if(it->is_directory(ec))return false;}if(ec)return false;return fs::remove_all(p,ec)>0&&!ec;}
inline bool subKeys(const fs::path& root,const std::string& name,std::vector<std::string>& out){out.clear();std::error_code ec;for(fs::directory_iterator it(key(root,name),ec),end;!ec&&it!=end;it.increment(ec)){if(it->is_directory(ec)){auto s=decode(it->path().filename().string());if(!s.empty())out.push_back(s);}}if(ec){out.clear();return false;}std::sort(out.begin(),out.end());return true;}
}
#endif
