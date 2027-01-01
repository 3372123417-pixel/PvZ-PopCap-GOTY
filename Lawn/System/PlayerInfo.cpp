#include "DataSync.h"
#include "PlayerInfo.h"
#include "../LawnCommon.h"
#include "../Widget/ChallengeScreen.h"
#include "../../Sexy.TodLib/TodDebug.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../SexyAppFramework/Buffer.h"
#include "../../SexyAppFramework/SexyAppBase.h"

static int gUserVersion = 13;

PlayerInfo::PlayerInfo()
{
	Reset();
}

//0x468310
void PlayerInfo::SyncSummary(DataSync& theSync)
{
	theSync.SyncString(mName);
	theSync.SyncLong(mUseSeq);
	theSync.SyncLong(mId);
}

//0x468390
void PlayerInfo::SyncDetails(DataSync& theSync)
{
	if (theSync.GetReader())
	{
		Reset();
	}

	int aVersion = gUserVersion;
	theSync.SyncLong(aVersion);
	theSync.SetVersion(aVersion);
	if (aVersion != gUserVersion)
	{
		return;
	}

	theSync.SyncLong(mLevel);
	theSync.SyncLong(mCoins);
	theSync.SyncLong(mFinishedAdventure);
	for (int i = 0; i < 100; i++)
	{
		theSync.SyncLong(mChallengeRecords[i]);
	}
	for (int i = 0; i < 100; i++)
	{
		theSync.SyncLong(mChallengeRecordsHard[i]);
	}
	for (int i = 0; i < 80; i++)
	{
		theSync.SyncLong(mPurchases[i]);
	}
	theSync.SyncLong(mPlayTimeActivePlayer);
	theSync.SyncLong(mPlayTimeInactivePlayer);
	theSync.SyncLong(mHasUsedCheatKeys);
	theSync.SyncLong(mHasWokenStinky);
	theSync.SyncLong(mDidntPurchasePacketUpgrade);
	theSync.SyncLong(mLastStinkyChocolateTime);
	theSync.SyncLong(mStinkyPosX);
	theSync.SyncLong(mStinkyPosY);
	theSync.SyncLong(mHasUnlockedMinigames);
	theSync.SyncLong(mHasUnlockedPuzzleMode);
	theSync.SyncLong(mHasNewMiniGame);
	theSync.SyncLong(mHasNewScaryPotter);
	theSync.SyncLong(mHasNewIZombie);
	theSync.SyncLong(mHasNewSurvival);
	theSync.SyncLong(mHasUnlockedSurvivalMode);
	theSync.SyncLong(mNeedsMessageOnGameSelector);
	theSync.SyncLong(mNeedsMagicTacoReward);
	theSync.SyncLong(mHasSeenStinky);
	theSync.SyncLong(mHasSeenUpsell);
	theSync.SyncLong(mPlaceHolderPlayerStats);
	theSync.SyncLong(mNumPottedPlants);
	
	TOD_ASSERT(mNumPottedPlants <= MAX_POTTED_PLANTS);
	for (int i = 0; i < mNumPottedPlants; i++)
	{
		theSync.SyncBytes(&mPottedPlant[i], sizeof(PottedPlant));
	}

	for (int i = 0; i < MAX_ACHIEVEMENTS; i++)
	{
		unsigned short aAchievementValue = mEarnedAchievements[i] ? 1 : 0;
		theSync.SyncShort(aAchievementValue);
		if (theSync.GetReader())
		{
			mEarnedAchievements[i] = (aAchievementValue != 0);
			mShownAchievements[i] = mEarnedAchievements[i];
		}
	}
	theSync.SyncLong(mLastHardMode);
	theSync.SyncLong(mFinishedAdventureHard);
}

//0x469400
void PlayerInfo::LoadDetails()
{
	try
	{
		Buffer aBuffer;
		std::string aFileName = GetAppDataFolder() + StrFormat("userdata/user%d.dat", mId);
		if (!gSexyAppBase->ReadBufferFromFile(aFileName, &aBuffer, false))
		{
			LoadZombatar();
			return;
		}

		DataReader aReader;
		aReader.OpenMemory(aBuffer.GetDataPtr(), aBuffer.GetDataLen(), false);
		DataSync aSync(aReader);
		SyncDetails(aSync);
	}
	catch (DataReaderException&)
	{
		TodTrace("Failed to player data, resetting it\n");
		Reset();
	}
	LoadZombatar();
}

//0x4695F0
void PlayerInfo::SaveDetails()
{
	DataWriter aWriter;
	aWriter.OpenMemory();
	DataSync aSync(aWriter);
	SyncDetails(aSync);

	MkDir(GetAppDataFolder() + "userdata");
	std::string aFileName = GetAppDataFolder() + StrFormat("userdata/user%d.dat", mId);
	gSexyAppBase->WriteBytesToFile(aFileName, aWriter.GetDataPtr(), aWriter.GetDataLen());
	SaveZombatar();
}

void PlayerInfo::LoadZombatar()
{
	try
	{
		Buffer aBuffer;
		std::string aFileName = GetAppDataFolder() + StrFormat("userdata/zombatar_%d.dat", mId);
		if (!gSexyAppBase->ReadBufferFromFile(aFileName, &aBuffer, false))
		{
			return;
		}

		DataReader aReader;
		aReader.OpenMemory(aBuffer.GetDataPtr(), aBuffer.GetDataLen(), false);
		DataSync aSync(aReader);

		int aVersion = 1;
		aSync.SyncLong(aVersion);
		if (aVersion != 1)
			return;

		aSync.SyncLong(mZombatarCreatedBefore);
		aSync.SyncByte(mZombatarAccepted);

		unsigned long aHeadCount = 0;
		aSync.SyncLong(aHeadCount);
		mZombatarHeadCount = aHeadCount;

		unsigned long aDataSize = 0;
		aSync.SyncLong(aDataSize);
		if (aDataSize > 0)
		{
			mZombatarData.resize(aDataSize);
			aSync.SyncBytes(mZombatarData.data(), aDataSize);
		}
	}
	catch (DataReaderException&)
	{
	}
}

void PlayerInfo::SaveZombatar()
{
	if (mZombatarData.empty() && mZombatarHeadCount == 0 && mZombatarCreatedBefore == 0 && mZombatarAccepted == 0)
		return;

	DataWriter aWriter;
	aWriter.OpenMemory();
	DataSync aSync(aWriter);

	int aVersion = 1;
	aSync.SyncLong(aVersion);
	aSync.SyncLong(mZombatarCreatedBefore);
	aSync.SyncByte(mZombatarAccepted);

	unsigned long aHeadCount = mZombatarHeadCount;
	aSync.SyncLong(aHeadCount);

	unsigned long aDataSize = (unsigned long)mZombatarData.size();
	aSync.SyncLong(aDataSize);
	if (aDataSize > 0)
	{
		aSync.SyncBytes(mZombatarData.data(), aDataSize);
	}

	MkDir(GetAppDataFolder() + "userdata");
	std::string aFileName = GetAppDataFolder() + StrFormat("userdata/zombatar_%d.dat", mId);
	gSexyAppBase->WriteBytesToFile(aFileName, aWriter.GetDataPtr(), aWriter.GetDataLen());
}

void PlayerInfo::LoadLastPickedSeeds()
{
	try
	{
		Buffer aBuffer;
		std::string aFileName = GetAppDataFolder() + StrFormat("userdata/lastpicked_%d.dat", mId);
		if (!gSexyAppBase->ReadBufferFromFile(aFileName, &aBuffer, false))
		{
			return;
		}

		DataReader aReader;
		aReader.OpenMemory(aBuffer.GetDataPtr(), aBuffer.GetDataLen(), false);
		DataSync aSync(aReader);

		int aVersion = 1;
		aSync.SyncLong(aVersion);
		if (aVersion != 1)
			return;

		int aCount = 0;
		aSync.SyncLong(aCount);
		if (aCount < 0) aCount = 0;
		if (aCount > MAX_LAST_PICKED_SEEDS) aCount = MAX_LAST_PICKED_SEEDS;
		mLastPickedSeedCount = aCount;

		for (int i = 0; i < MAX_LAST_PICKED_SEEDS; i++)
		{
			int aSeedType = (int)mLastPickedSeeds[i];
			aSync.SyncLong(aSeedType);
			mLastPickedSeeds[i] = (SeedType)aSeedType;
		}
		for (int i = 0; i < MAX_LAST_PICKED_SEEDS; i++)
		{
			int aSeedType = (int)mLastPickedImitaterTypes[i];
			aSync.SyncLong(aSeedType);
			mLastPickedImitaterTypes[i] = (SeedType)aSeedType;
		}
	}
	catch (DataReaderException&)
	{
	}
}

void PlayerInfo::SaveLastPickedSeeds()
{
	DataWriter aWriter;
	aWriter.OpenMemory();
	DataSync aSync(aWriter);

	int aVersion = 1;
	aSync.SyncLong(aVersion);
	aSync.SyncLong(mLastPickedSeedCount);
	for (int i = 0; i < MAX_LAST_PICKED_SEEDS; i++)
	{
		int aSeedType = (int)mLastPickedSeeds[i];
		aSync.SyncLong(aSeedType);
	}
	for (int i = 0; i < MAX_LAST_PICKED_SEEDS; i++)
	{
		int aSeedType = (int)mLastPickedImitaterTypes[i];
		aSync.SyncLong(aSeedType);
	}

	MkDir(GetAppDataFolder() + "userdata");
	std::string aFileName = GetAppDataFolder() + StrFormat("userdata/lastpicked_%d.dat", mId);
	gSexyAppBase->WriteBytesToFile(aFileName, aWriter.GetDataPtr(), aWriter.GetDataLen());
}

//0x469810
void PlayerInfo::DeleteUserFiles()
{
	std::string aFilename = GetAppDataFolder() + StrFormat("userdata/user%d.dat", mId);
	gSexyAppBase->EraseFile(aFilename);

	std::string aZombatarFile = GetAppDataFolder() + StrFormat("userdata/zombatar_%d.dat", mId);
	gSexyAppBase->EraseFile(aZombatarFile);

	std::string aLastPickedFile = GetAppDataFolder() + StrFormat("userdata/lastpicked_%d.dat", mId);
	gSexyAppBase->EraseFile(aLastPickedFile);

	std::string aHardModeFile = GetAppDataFolder() + StrFormat("userdata/hardmode_%d.dat", mId);
	gSexyAppBase->EraseFile(aHardModeFile);

	for (int i = 0; i < (int)GameMode::NUM_GAME_MODES; i++)
	{
		std::string aFileName = GetSavedGameName((GameMode)i, mId);
		gSexyAppBase->EraseFile(aFileName);
	}
}

//0x469940
void PlayerInfo::Reset()
{
	mLevel = 1;
	mCoins = 0;
	mFinishedAdventure = 0;
	memset(mChallengeRecords, 0, sizeof(mChallengeRecords));
	memset(mChallengeRecordsHard, 0, sizeof(mChallengeRecordsHard));
	memset(mPurchases, 0, sizeof(mPurchases));
	mPlayTimeActivePlayer = 0;
	mPlayTimeInactivePlayer = 0;
	mHasUsedCheatKeys = 0;
	mHasWokenStinky = 0;
	mDidntPurchasePacketUpgrade = 0;
	mLastStinkyChocolateTime = 0;
	mStinkyPosX = 0;
	mStinkyPosY = 0;
	mHasUnlockedMinigames = 0;
	mHasUnlockedPuzzleMode = 0;
	mHasNewMiniGame = 0;
	mHasNewScaryPotter = 0;
	mHasNewIZombie = 0;
	mHasNewSurvival = 0;
	mHasUnlockedSurvivalMode = 0;
	mNeedsMessageOnGameSelector = 0;
	mNeedsMagicTacoReward = 0;
	mHasSeenStinky = 0;
	mHasSeenUpsell = 0;
	mPlaceHolderPlayerStats = 0;
	memset(mPottedPlant, 0, sizeof(mPottedPlant));
	mNumPottedPlants = 0;
	memset(mEarnedAchievements, 0, sizeof(mEarnedAchievements));
	memset(mShownAchievements, 0, sizeof(mShownAchievements));
	mZombatarAccepted = 0;
	mZombatarHeadCount = 0;
	mZombatarData.clear();
	mZombatarCreatedBefore = 0;
	memset(mLastPickedSeeds, 0, sizeof(mLastPickedSeeds));
	memset(mLastPickedImitaterTypes, 0, sizeof(mLastPickedImitaterTypes));
	mLastPickedSeedCount = 0;
	mLastHardMode = 0;
	mFinishedAdventureHard = 0;
}

void PlayerInfo::AddCoins(int theAmount)
{
	mCoins += theAmount;
	if (mCoins > 99999)
	{
		mCoins = 99999;
	}
	else if (mCoins < 0)
	{
		mCoins = 0;
	}
}

void PlayerInfo::ResetChallengeRecord(GameMode theGameMode)
{
	int aGameMode = (int)theGameMode - (int)GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_1;
	TOD_ASSERT(aGameMode >= 0 && aGameMode <= NUM_CHALLENGE_MODES);
	mChallengeRecords[aGameMode] = 0;
	mChallengeRecordsHard[aGameMode] = 0;
}

//0x469A00
void PottedPlant::InitializePottedPlant(SeedType theSeedType)
{
	memset(this, 0, sizeof(PottedPlant));
	mSeedType = theSeedType;
	mDrawVariation = DrawVariation::VARIATION_NORMAL;
	mLastWateredTime = 0i64;
	mFacing = (FacingDirection)RandRangeInt((int)FacingDirection::FACING_RIGHT, (int)FacingDirection::FACING_LEFT);
	mPlantAge = PottedPlantAge::PLANTAGE_SPROUT;
	mTimesFed = 0;
	mWhichZenGarden = GardenType::GARDEN_MAIN;
	mFeedingsPerGrow = RandRangeInt(3, 5);
	mPlantNeed = PottedPlantNeed::PLANTNEED_NONE;
	mLastNeedFulfilledTime = 0i64;
	mLastFertilizedTime = 0i64;
	mLastChocolateTime = 0i64;
}