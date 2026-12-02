/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

TEST(WerdTest, ExactGuessMatchesSecret) {
  Werd game("Secret");
  EXPECT_TRUE(game.guess("Secret"));
}

TEST(WerdTest, WrongGuessDoesNotMatchSecret) {
  Werd game("Secret");
  EXPECT_FALSE(game.guess("Sretce"));
}

TEST(WerdTest, NewGameStartsWithNoGuesses) {
  Werd game("Secret");
  EXPECT_EQ(0u, game.guesses());
}

TEST(WerdTest, ValidLengthGuessIsCounted) {
  Werd game("Secret");
  EXPECT_FALSE(game.guess("Sertce"));
  EXPECT_EQ(1u, game.guesses());
}

TEST(WerdTest, WrongLengthGuessIsNotCounted) {
  Werd game("Secret");
  EXPECT_FALSE(game.guess("Sec"));
  EXPECT_EQ(0u, game.guesses());
}

TEST(WerdTest, GuessCountStopsAtSecretLength) {
  Werd game("cat");

  EXPECT_FALSE(game.guess("dog"));
  EXPECT_FALSE(game.guess("fox"));
  EXPECT_FALSE(game.guess("pig"));
  EXPECT_EQ(3u, game.guesses());

  EXPECT_FALSE(game.guess("cow"));
  EXPECT_EQ(3u, game.guesses());
}

TEST(WerdTest, DistanceCountsDifferentPositions) {
  Werd game("Secret");
  EXPECT_EQ(2u, game.distance("Serrit"));
}

TEST(WerdTest, DistanceIsZeroForExactGuess) {
  Werd game("Secret");
  EXPECT_EQ(0u, game.distance("Secret"));
}

TEST(WerdTest, DistanceIsCaseSensitive) {
  Werd game("Secret");
  EXPECT_EQ(1u, game.distance("secret"));
}

TEST(WerdTest, DistanceForDifferentLengthIsSecretLength) {
  Werd game("Secret");
  EXPECT_EQ(6u, game.distance("Sec"));
}

TEST(WerdTest, EmptySecret) {
  Werd game("");
  EXPECT_TRUE(game.guess(""));
  EXPECT_EQ(0u, game.guesses());
  EXPECT_EQ(0u, game.distance(""));
}
