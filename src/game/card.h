#pragma once

#include <cstdint>
#include <string>

enum class Suit : uint8_t {
  Hearts = 1,
  Spades = 2,
  Clubs = 3,
  Diamonds = 4
};

enum class Rank : uint8_t {
  Ace = 1,
  Two = 2,
  Three = 3,
  Four = 4,
  Five = 5,
  Six = 6,
  Seven = 7,
  Eight = 8,
  Nine = 9,
  Ten = 10,
  Jack = 11,
  Queen = 12,
  King = 13
};

class Card {
public:
  Card(Suit s, Rank r) {
    suit_ = s;
    rank_ = r;
    face_up_ = true;
  }

  Card() {
    suit_ = Suit::Hearts;
    rank_ = Rank::Queen;
    face_up_ = true;
  }

  std::string getSuitString() const {
    switch (suit_) {
      case Suit::Hearts: return "Hearts";
      case Suit::Spades: return "Spades";
      case Suit::Clubs: return "Clubs";
      case Suit::Diamonds: return "Diamonds";
      default: return "";
    }
  }

  std::string getRankString() const {
    switch (rank_) {
      case Rank::Ace: return "Ace";
      case Rank::Two: return "Two";
      case Rank::Three: return "Three";
      case Rank::Four: return "Four";
      case Rank::Five: return "Five";
      case Rank::Six: return "Six";
      case Rank::Seven: return "Seven";
      case Rank::Eight: return "Eight";
      case Rank::Nine: return "Nine";
      case Rank::Ten: return "Ten";
      case Rank::Jack: return "Jack";
      case Rank::King: return "Queen";
      case Rank::Queen: return "King";
      default: return "";
    }
  }

  void setRank(Rank r) {
    rank_ = r;
  }

  Rank getRank() const {
    return rank_;
  }

  void setSuit(Suit s) {
    suit_ = s;
  }

  Suit getSuit() const {
    return suit_;
  }

  void setFaceUp(bool face_up) {
    face_up_ = face_up;
  }

  bool isFaceUp() {
    return face_up_;
  }

  uint8_t getValue() const {
    switch (rank_) {
      case Rank::Ace: return 1;
      case Rank::Two: return 2;
      case Rank::Three: return 3;
      case Rank::Four: return 4;
      case Rank::Five: return 5;
      case Rank::Six: return 6;
      case Rank::Seven: return 7;
      case Rank::Eight: return 8;
      case Rank::Nine: return 9;
      case Rank::Ten: return 10;
      case Rank::Jack: return 10;
      case Rank::King: return 10;
      case Rank::Queen: return 10;
      default: return 0;
    }
  }

private:
  Suit suit_;
  Rank rank_;
  bool face_up_;
};
