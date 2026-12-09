// SPDX-FileCopyrightText: 2026 Raphael Eismann
// SPDX-License-Identifier: GPL-3.0-or-later
#include <gtest/gtest.h>

#include "MasterChoice.h"

// From StemDeck's tests/MasterDeck.cpp, where chooseMaster lived until it moved
// here to be StemDeck's and A3 Tunes' one rule.
TEST (MasterChoice, APressedMasterWins)
{
	EXPECT_EQ (chooseMaster (1, { true, true }, 0, true), 1);
}

TEST (MasterChoice, TheMasterIsKept)
{
	EXPECT_EQ (chooseMaster (-1, { true, true }, 0, true), 0);
}

TEST (MasterChoice, TheOnlyPlayingDeckBecomesMaster)
{
	EXPECT_EQ (chooseMaster (-1, { false, true }, -1, true), 1);
}

TEST (MasterChoice, TwoPlayingAndNoneChosenIsNobody)
{
	EXPECT_EQ (chooseMaster (-1, { true, true }, -1, true), -1);
}

TEST (MasterChoice, AStoppedMasterHandsOverToThePlayingDeck)
{
	EXPECT_EQ (chooseMaster (-1, { false, true }, 0, true), 1);
	EXPECT_EQ (chooseMaster (-1, { true, false }, 1, true), 0);
	EXPECT_EQ (chooseMaster (-1, { false, true }, 0, false), 1) << "a master StemDeck holds moves between its decks, under PIO too";
}

TEST (MasterChoice, WithNothingPlayingTheMasterStays)
{
	EXPECT_EQ (chooseMaster (-1, { false, false }, 0, true), 0);
}

// Review 2026-09-29 (I3): MASTER can be turned off, and the automatic master
// only happens where it is allowed -- not under SYNC: PIO (a real CDJ may hold
// master, and two masters flip beat-analyzer's clock) and not after the DJ
// turned MASTER off.
TEST (MasterChoice, PressingTheMasterAgainTurnsItOff)
{
	EXPECT_EQ (chooseMaster (0, { true, false }, 0, true), -1);
}

TEST (MasterChoice, NoAutomaticMasterWhereItIsNotAllowed)
{
	EXPECT_EQ (chooseMaster (-1, { false, true }, -1, false), -1);
	EXPECT_EQ (chooseMaster (1, { false, true }, -1, false), 1) << "a press still works";
}

// A3 Tunes' table (its MasterState test, where the rule was a copy until it
// moved here): every case of the rule in one place.
TEST (MasterChoice, TheWholeRule)
{
	struct Row
	{
		int pressed;
		std::array<bool, 2> playing;
		int current;
		bool automatic;
		int chosen;
		const char* why;
	};
	const Row rows[] = {
		{ 0, { false, false }, -1, true, 0, "pressed wins" },
		{ 1, { true, false }, 0, true, 1, "pressed hands over" },
		{ 0, { true, true }, 0, true, -1, "pressed on the master: off" },
		{ -1, { false, true }, 0, true, 1, "the master stops, the other plays: handover" },
		{ -1, { false, false }, 0, true, 0, "neither plays: the master stays" },
		{ -1, { true, true }, 1, true, 1, "both play: the master stays" },
		{ -1, { true, false }, -1, true, 0, "none: the only one playing" },
		{ -1, { false, true }, -1, true, 1, "none: the only one playing (B)" },
		{ -1, { true, true }, -1, true, -1, "two playing, none chosen: none" },
		{ -1, { false, false }, -1, true, -1, "nobody plays: none" },
		{ -1, { true, false }, -1, false, -1, "not automatic: none" },
	};
	for (const auto& row : rows)
		EXPECT_EQ (chooseMaster (row.pressed, row.playing, row.current, row.automatic), row.chosen) << row.why;
}
