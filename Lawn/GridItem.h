#ifndef __GRIDITEM_H__
#define __GRIDITEM_H__

#include "../ConstEnums.h"

#define NUM_MOTION_TRAIL_FRAMES 12

class LawnApp;
class Board;
class Zombie;
namespace Sexier
{
	class Graphics;
};

class MotionTrailFrame
{
public:
	float					mPosX;
	float					mPosY;
	float					mAnimTime;
};

class GridItem
{
public:
	LawnApp*				mApp;											      
	Board*					mBoard;											      
	GridItemType			mGridItemType;									      
	GridItemState			mGridItemState;									      
	int						mGridX;											       
	int						mGridY;											       
	int						mGridItemCounter;								       
	int						mRenderOrder;									       
	bool					mDead;											       
	float					mPosX;											       
	float					mPosY;											       
	float					mGoalX;											       
	float					mGoalY;											       
	ReanimationID			mGridItemReanimID;								       
	ParticleSystemID		mGridItemParticleID;							       
	ZombieType				mZombieType;									       
	SeedType				mSeedType;										       
	ScaryPotType			mScaryPotType;									       
	bool					mHighlighted;									       
	int						mTransparentCounter;							       
	int						mSunCount;										       
	MotionTrailFrame		mMotionTrailFrames[NUM_MOTION_TRAIL_FRAMES];	       
	int						mMotionTrailCount;								       

public:
	GridItem();

	void					DrawLadder(Sexier::Graphics* g);
	void					DrawCrater(Sexier::Graphics* g);
	void					DrawGraveStone(Sexier::Graphics* g);
	void					GridItemDie();
	void					AddGraveStoneParticles();
	void					DrawGridItem(Sexier::Graphics* g);
	void					DrawGridItemOverlay(Sexier::Graphics* g);
	void					OpenPortal();
	void					Update();
	void					ClosePortal();
	void					DrawScaryPot(Sexier::Graphics* g);
	void					UpdateScaryPot();
	void					UpdatePortal();
	void					DrawSquirrel(Sexier::Graphics* g);
	void					UpdateRake();
	Zombie*					RakeFindZombie();
	void					DrawIZombieBrain(Sexier::Graphics* g);
	void					UpdateBrain();
	void					DrawStinky(Sexier::Graphics* g);
	           bool			IsOpenPortal();
};

#endif
