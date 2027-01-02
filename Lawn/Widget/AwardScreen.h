#ifndef __AWARDSCREEN_H__
#define __AWARDSCREEN_H__

#include "../../ConstEnums.h"
#include "../../SexyAppFramework/Widget.h"
#include <vector>
using namespace Sexy;

class LawnApp;
class GameButton;

class AchievementScreenItem {
public:
	int mId;			//+0x00
	int mStartAnimTime;	//+0x04
	int mEndAnimTime;	//+0x08
	int mDestY;			//+0x0C
	int mStartY;		//+0x10
	int mY;				//+0x14
};

class AwardScreen : public Widget
{
private:
	enum
	{
		AwardScreen_Start = 100,
		AwardScreen_Menu = 101,
		AwardScreen_Almanac = 102
	};

public:
	GameButton*			mStartButton;						//+0x88
	GameButton*			mMenuButton;						//+0x8C
	LawnApp*			mApp;								//+0x90
	int					mFadeInCounter;						//+0x94
	AwardType			mAwardType;							//+0x98
	GameButton*			mAlmanacButton;						//+0x9C
	GameButton*			mContinueButton;					//+0xA8
	bool				mShowStartButtonAfterAchievements;	//+0xAC
	bool				mShowMenuButtonAfterAchievements;	//+0xAD
	bool				mShowAlmanacButtonAfterAchievements;	//+0xAE
	int					mAchievementAnimTime;				//+0xBC
	bool				mShowingAchievements;				//+0xD8
	std::vector<AchievementScreenItem>	mAchievementItems;	//+0xC0

public:
	AwardScreen(LawnApp* theApp, AwardType theAwardType, bool theShowingAchievements = false);
	virtual ~AwardScreen();

	/*inline*/ bool		IsPaperNote();
	bool				IsNewPlantScreen();
	virtual void		Resize(int theX, int theY, int theWidth, int theHeight) { Widget::Resize(theX, theY, theWidth, theHeight); }
	static void			DrawBottom(Graphics* g, const SexyString& theTitle, const SexyString& theAward, const SexyString& theMessage);
	void				DrawAwardSeed(Graphics* g);
	virtual void		Draw(Graphics* g);
	virtual void		Update();
	virtual void		AddedToManager(WidgetManager* theWidgetManager) { Widget::AddedToManager(theWidgetManager); }
	virtual void		RemovedFromManager(WidgetManager* theWidgetManager) { Widget::RemovedFromManager(theWidgetManager); }
	virtual void		KeyChar(char theChar);
	void				StartButtonPressed();
	virtual void		MouseDown(int x, int y, int theClickCount);
	virtual void		MouseUp(int x, int y, int theClickCount);
	void				DrawAchievements(Graphics* g);
	void				AchievementsContinuePressed();
};

#endif