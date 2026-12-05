#ifndef __ATTACHMENT_H__
#define __ATTACHMENT_H__

#include "DataArray.h"
#include "../ConstEnums.h"
#include "../SexierAppFramework/SexierMatrix.h"

namespace Sexier
{
    class Graphics;
}
using namespace Sexier;

#define MAX_EFFECTS_PER_ATTACHMENT 16

class Trail;
class Reanimation;
class TodParticleSystem;

class AttachEffect
{
public:
    unsigned int            mEffectID;
    EffectType              mEffectType;
    SexierTransform2D         mOffset;
    bool                    mDontDrawIfParentHidden;
    bool                    mDontPropogateColor;
};

class AttacherInfo
{
public:
    SexierString              mReanimName;
    SexierString              mTrackName;
    float                   mAnimRate;
    ReanimLoopType          mLoopType;

public:
    ~AttacherInfo() { ; }
};

class Attachment
{
public:
    AttachEffect            mEffectArray[MAX_EFFECTS_PER_ATTACHMENT];
    int                     mNumEffects;
    bool                    mDead;
    float                   mShakeOffsetX;
    float                   mShakeOffsetY;

public:
    Attachment();
    ~Attachment();

    void                    Update();
    void                    SetPosition(const SexierVector2& thePosition);
    void                    SetMatrix(const SexierTransform2D& theMatrix);
    void                    OverrideColor(const Color& theColor);
    void                    OverrideScale(float theScale);
    void                    Draw(Graphics* g, bool theParentHidden);
    void                    AttachmentDie();
    void                    Detach();
    void                    CrossFade(const char* theCrossFadeName);
    void                    PropogateColor(const Color& theColor, bool theEnableAdditiveColor, const Color& theAdditiveColor, bool theEnableOverlayColor, const Color& theOverlayColor);
};

AttachEffect*               AttachReanim(AttachmentID& theAttachmentID, Reanimation* theReanimation, float theOffsetX, float theOffsetY);
AttachEffect*               AttachParticle(AttachmentID& theAttachmentID, TodParticleSystem* theParticleSystem, float theOffsetX, float theOffsetY);
AttachEffect*               AttachTrail(AttachmentID& theAttachmentID, Trail* theTrail, float theOffsetX, float theOffsetY);
           void             AttachmentPropogateColor(AttachmentID& theAttachmentID, const Color& theColor, bool theEnableAdditiveColor, const Color& theAdditiveColor, bool theEnableOverlayColor, const Color& theOverlayColor);
           void             AttachmentOverrideColor(AttachmentID& theAttachmentID, const Color& theColor);
           void             AttachmentOverrideScale(AttachmentID& theAttachmentID, float theScale);
           void             AttachmentUpdateAndMove(AttachmentID& theAttachmentID, float theX, float theY);
           void             AttachmentUpdateAndSetMatrix(AttachmentID& theAttachmentID, SexierTransform2D& theMatrix);
           void             AttachmentDraw(AttachmentID& theAttachmentID, Graphics* g, bool theParentHidden);
           void             AttachmentDetach(AttachmentID& theAttachmentID);
           void             AttachmentDetachCrossFadeParticleType(AttachmentID& theAttachmentID, ParticleEffect theParticleEffect, const char* theCrossFadeName);
           void             AttachmentReanimTypeDie(AttachmentID& theAttachmentID, ReanimationType theReanimType);
           void             AttachmentDie(AttachmentID& theAttachmentID);
           void             AttachmentCrossFade(AttachmentID& theAttachmentID, const char* theCrossFadeName);
AttachEffect*               FindFirstAttachment(AttachmentID& theAttachmentID);
Reanimation*                FindReanimAttachment(AttachmentID& theAttachmentID);
AttachEffect*               CreateEffectAttachment(AttachmentID& theAttachmentID, EffectType theEffectType, unsigned int theDataID, float theOffsetX, float theOffsetY);
           bool             IsFullOfAttachments(AttachmentID& theAttachmentID);

class AttachmentHolder
{
public:
    DataArray<Attachment>   mAttachments;

public:
    AttachmentHolder();
    ~AttachmentHolder();

    void                    InitializeHolder();
    void                    DisposeHolder();
    Attachment*             AllocAttachment();
};

#endif