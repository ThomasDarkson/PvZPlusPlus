#ifndef __REANIMATION_H__
#define __REANIMATION_H__

#include "DataArray.h"
#include "FilterEffect.h"
#include "../SexierAppFramework/SexierMatrix.h"
                      
using namespace Sexier;

class Reanimation;
class ReanimAtlas;
class AttacherInfo;
class AttachEffect;
class TodTriangleGroup;
class TodParticleSystem;
class ReanimatorTransform;
class ReanimatorDefinition;
namespace Sexier
{
    class Font;
    class Image;
    class Graphics;
    class MemoryImage;
};

                                                                                                                                                         
                                                                                                                                                                    
                                                                                                                                                         

constexpr const float DEFAULT_FIELD_PLACEHOLDER = -10000.0f;
constexpr const double SECONDS_PER_UPDATE = 0.01f;

enum ReanimFlags
{
    REANIM_NO_ATLAS,
    REANIM_FAST_DRAW_IN_SW_MODE
};

struct ReanimatorTransformArray {
    ReanimatorTransform* mTransforms;
    int count;
};

class ReanimatorTrack
{
public:
    const char* mName;                                               
    ReanimatorTransformArray        mTransforms;                                                              

public:
    ReanimatorTrack() : mName(""), mTransforms({ NULL,0 }) { }
};

struct ReanimatorTrackArray {
    ReanimatorTrack* tracks;
    int count;
};

                                                                                                       
                            
                                                                                                       
                                                                                                         
                                                                                                       
class ReanimatorDefinition
{
public:
    ReanimatorTrackArray            mTracks;
    float                           mFPS;
    ReanimAtlas* mReanimAtlas;

public:
    ReanimatorDefinition() : mTracks({ nullptr, 0 }), mFPS(12.0f), mReanimAtlas(nullptr) { }
};
extern unsigned int gReanimatorDefCount;                                 
extern ReanimatorDefinition* gReanimatorDefArray;               

                                                                                                       
                         
                                                                                                       
                                                                                                         
                                                                                                       
class ReanimationParams
{
public:
    ReanimationType                 mReanimationType;
    const char*                     mReanimFileName;
    int                             mReanimParamFlags;
};
extern unsigned int gReanimationParamArraySize;                          
extern ReanimationParams* gReanimationParamArray;               

inline void                         ReanimationFillInMissingData(float& thePrev, float& theValue);
inline void                         ReanimationFillInMissingData(void*& thePrev, void*& theValue);
bool                                ReanimationLoadDefinition(const std::string& theFileName, ReanimatorDefinition* theDefinition);
void                                ReanimationFreeDefinition(ReanimatorDefinition* theDefinition);
void _cdecl	                        ReanimatorEnsureDefinitionLoaded(ReanimationType theReanimType, bool theIsPreloading);
void                                ReanimatorLoadDefinitions(ReanimationParams* theReanimationParamArray, int theReanimationParamArraySize);
void                                ReanimatorFreeDefinitions();

extern ReanimationParams gLawnReanimationArray[(int)ReanimationType::NUM_REANIMS];            

                                                                                                                                                         
                                                                                                                                                                     
                                                                                                                                                         

enum
{
    RENDER_GROUP_HIDDEN = -1,
    RENDER_GROUP_NORMAL = 0
};

constexpr const int NO_BASE_POSE = -2;

class ReanimationHolder
{
public:
    DataArray<Reanimation>          mReanimations;

public:
    ReanimationHolder() { ; }
    ~ReanimationHolder();

    void                            InitializeHolder();
    void                            DisposeHolder();
    Reanimation* AllocReanimation(float theX, float theY, int theRenderOrder, ReanimationType theReanimationType);
};

                                                                                                       
                            
                                                                                                       
                                                         
                                                                                                       
class ReanimatorFrameTime
{
public:
    float                           mFraction;                                                             
    int                             mAnimFrameBeforeInt;                                       
    int                             mAnimFrameAfterInt;                                        
};

class ReanimatorTransform
{
public:
    float                           mTransX;
    float                           mTransY;
    float                           mSkewX;
    float                           mSkewY;
    float                           mScaleX;
    float                           mScaleY;
    float                           mFrame;
    float                           mAlpha;
    Image* mImage;
    Font* mFont;
    const char* mText;

public:
    ReanimatorTransform();
};

class ReanimatorTrackInstance
{
public:
    int                             mBlendCounter;                        
    int                             mBlendTime;                           
    ReanimatorTransform             mBlendTransform;                      
    float                           mShakeOverride;                        
    float                           mShakeX;                               
    float                           mShakeY;                               
    AttachmentID                    mAttachmentID;                         
    Image*                          mImageOverride;                        
    int                             mRenderGroup;                          
    Color                           mTrackColor;                           
    bool                            mIgnoreClipRect;                       
    bool                            mTruncateDisappearingFrames;           
    bool                            mIgnoreColorOverride;                  
    bool                            mIgnoreExtraAdditiveColor;             
    bool                            mRenderInBack;
    bool                            mForceDontRender;

public:
    ReanimatorTrackInstance();
};

class Reanimation
{
public:
    ReanimationType                 mReanimationType;
    float                           mAnimTime;
    float                           mAnimRate;
    ReanimatorDefinition* mDefinition;
    ReanimLoopType                  mLoopType;
    bool                            mDead;
    int                             mFrameStart;
    int                             mFrameCount;
    int                             mFrameBasePose;
    SexierTransform2D                 mOverlayMatrix;
    Color                           mColorOverride;
    ReanimatorTrackInstance* mTrackInstances;
    int                             mLoopCount;
    ReanimationHolder* mReanimationHolder;
    bool                            mIsAttachment;
    int                             mRenderOrder;
    Color                           mExtraAdditiveColor;
    bool                            mEnableExtraAdditiveDraw;
    Color                           mExtraOverlayColor;
    bool                            mEnableExtraOverlayDraw;
    float                           mLastFrameTime;
    FilterEffect                    mFilterEffect;
    float                           mOffsetX;
    float                           mOffsetY;

public:
    Reanimation();
    ~Reanimation();

    void                            ReanimationInitialize(float theX, float theY, ReanimatorDefinition* theDefinition);
               void                 ReanimationInitializeType(float theX, float theY, ReanimationType theReanimType);
    void                            ReanimationDie();
    void                            Update();
               void                 Draw(Graphics* g);
    void                            DrawRenderGroup(Graphics* g, int theRenderGroup);
    bool                            DrawTrack(Graphics* g, int theTrackIndex, int theRenderGroup, TodTriangleGroup* theTriangleGroup, ReanimatorFrameTime* theFrameTime = nullptr);
    void                            GetCurrentTransform(int theTrackIndex, ReanimatorTransform* theTransformCurrent, ReanimatorFrameTime* theFrameTime = nullptr);
    void                            GetTransformAtTime(int theTrackIndex, ReanimatorTransform* theTransform, ReanimatorFrameTime* theFrameTime);
    void                            GetFrameTime(ReanimatorFrameTime* theFrameTime);
    int                             FindTrackIndex(const char* theTrackName);
    void                            AttachToAnotherReanimation(Reanimation* theAttachReanim, const char* theTrackName);
    void                            GetAttachmentOverlayMatrix(int theTrackIndex, SexierTransform2D& theOverlayMatrix);
               void                 SetFramesForLayer(const char* theTrackName);
    static void                     MatrixFromTransform(const ReanimatorTransform& theTransform, SexierMatrix3& theMatrix);
    bool                            TrackExists(const char* theTrackName);
    void                            StartBlend(int theBlendTime);
               void                 SetShakeOverride(const char* theTrackName, float theShakeAmount);
               void                 SetPosition(float theX, float theY);
               void                 OverrideScale(float theScaleX, float theScaleY);
    float                           GetTrackVelocity(const char* theTrackName);
               void                 SetImageOverride(const char* theTrackName, Image* theImage);
               Image* GetImageOverride(const char* theTrackName);
    void                            ShowOnlyTrack(const char* theTrackName);
    void                            GetTrackMatrix(int theTrackIndex, SexierTransform2D& theMatrix);
    void                            AssignRenderGroupToTrack(const char* theTrackName, int theRenderGroup);
    void                            AssignRenderGroupToPrefix(const char* theTrackName, int theRenderGroup);
    void                            PropogateColorToAttachments();
    bool                            ShouldTriggerTimedEvent(float theEventTime);
                                                                                                                   
    Image* GetCurrentTrackImage(const char* theTrackName);
    AttachEffect* AttachParticleToTrack(const char* theTrackName, TodParticleSystem* theParticleSystem, float thePosX, float thePosY);
    void                            GetTrackBasePoseMatrix(int theTrackIndex, SexierTransform2D& theBasePosMatrix);
    bool                            IsTrackShowing(const char* theTrackName);
               void                 SetTruncateDisappearingFrames(const char* theTrackName = nullptr, bool theTruncateDisappearingFrames = false);
               void                 PlayReanim(const char* theTrackName, ReanimLoopType theLoopType, int theBlendTime, float theAnimRate);
    void                            ReanimationDelete();
    ReanimatorTrackInstance* GetTrackInstanceByName(const char* theTrackName);
    void                            GetFramesForLayer(const char* theTrackName, int& theFrameStart, int& theFrameCount);
    void                            UpdateAttacherTrack(int theTrackIndex);
    static void                     ParseAttacherTrack(const ReanimatorTransform& theTransform, AttacherInfo& theAttacherInfo);
    void                            AttacherSynchWalkSpeed(int theTrackIndex, Reanimation* theAttachReanim, AttacherInfo& theAttacherInfo);
               bool                 IsAnimPlaying(const char* theTrackName);
    void                            SetBasePoseFromAnim(const char* theTrackName);
    void                            ReanimBltMatrix(Graphics* g, Image* theImage, SexierMatrix3& theTransform, const Rect& theClipRect, const Color& theColor, int theDrawMode, const Rect& theSrcRect);
    Reanimation* FindSubReanim(ReanimationType theReanimType);
};

void                                ReanimationCreateAtlas(ReanimatorDefinition* theDefinition, ReanimationType theReanimationType);
void                                ReanimationPreload(ReanimationType theReanimationType);
void                                BlendTransform(ReanimatorTransform* theResult, const ReanimatorTransform& theTransform1, const ReanimatorTransform& theTransform2, float theBlendFactor);

#endif
