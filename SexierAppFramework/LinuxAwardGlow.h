#pragma once
#include <SDL3/SDL.h>
#include <algorithm>
#include <vector>

namespace LinuxAwardGlow {
static inline bool Draw(SDL_Renderer* renderer, SDL_Texture* source,
                        const SDL_Vertex* vertices, int count, const SDL_Rect& clip)
{
    SDL_Texture* target = SDL_GetRenderTarget(renderer);
    int w=0,h=0;
    float sx=1,sy=1;
    SDL_Rect viewport{};
    if (!target || !SDL_GetCurrentRenderOutputSize(renderer,&w,&h) ||
        !SDL_GetRenderScale(renderer,&sx,&sy) || sx<=0 || sy<=0 ||
        !SDL_GetRenderViewport(renderer,&viewport) || viewport.x || viewport.y ||
        w<4 || h<4 || viewport.w*sx < w-1 || viewport.h*sy < h-1)
        return false;
    double area=0;
    for(int i=0;i+2<count;i+=3) {
        const auto& a=vertices[i].position; const auto& b=vertices[i+1].position; const auto& c=vertices[i+2].position;
        float x0=std::max(float(clip.x),std::min({a.x,b.x,c.x}));
        float y0=std::max(float(clip.y),std::min({a.y,b.y,c.y}));
        float x1=std::min(float(clip.x+clip.w),std::max({a.x,b.x,c.x}));
        float y1=std::min(float(clip.y+clip.h),std::max({a.y,b.y,c.y}));
        area += double(std::max(0.f,x1-x0))*std::max(0.f,y1-y0)*sx*sy;
    }
    if(area < double(w)*h*0.65) return false;
    Uint8 red,green,blue,alpha;
    SDL_BlendMode drawBlend;
    if(!SDL_GetRenderDrawColor(renderer,&red,&green,&blue,&alpha) ||
       !SDL_GetRenderDrawBlendMode(renderer,&drawBlend)) return false;
    const int lw=(w+3)/4, lh=(h+3)/4;
    SDL_Texture* light=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,lw,lh);
    if(!light) return false;
    bool ok=SDL_SetTextureBlendMode(light,SDL_BLENDMODE_ADD) && SDL_SetTextureScaleMode(light,SDL_SCALEMODE_LINEAR);
    if(ok) ok=SDL_SetRenderTarget(renderer,light);
    if(ok) {
        const float fx=float(lw)/w*sx, fy=float(lh)/h*sy;
        std::vector<SDL_Vertex> scaled(vertices,vertices+count);
        for(auto& v:scaled) { v.position.x*=fx; v.position.y*=fy; }
        SDL_Rect smallClip{int(clip.x*fx),int(clip.y*fy),int(clip.w*fx+1),int(clip.h*fy+1)};
        ok=SDL_SetRenderScale(renderer,1,1) && SDL_SetRenderClipRect(renderer,nullptr) &&
           SDL_SetRenderDrawColor(renderer,0,0,0,255) && SDL_RenderClear(renderer) &&
           SDL_SetRenderClipRect(renderer,&smallClip) && SDL_RenderGeometry(renderer,source,scaled.data(),count,nullptr,0);
    }
    const bool restored=SDL_SetRenderTarget(renderer,target);
    SDL_SetRenderDrawColor(renderer,red,green,blue,alpha);
    SDL_SetRenderDrawBlendMode(renderer,drawBlend);
    if(restored && ok) {
        SDL_FRect dest{0,0,w/sx,h/sy};
        ok=SDL_SetRenderClipRect(renderer,&clip) && SDL_RenderTexture(renderer,light,nullptr,&dest);
    }
    SDL_DestroyTexture(light);
    return restored && ok;
}
}
