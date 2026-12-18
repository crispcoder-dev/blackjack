#pragma once

#include "bjlogger.h"
#include "game/dealer.h"
#include "game/deck.h"
#include "game/hand.h"
#include "game/rule_book.h"
#include <cassert>
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

class Table {
public:
  static constexpr size_t MAX_SEATS = 5;

  Table() {
    hand_index_ = 0;
    seat_index_ = 0;
    player_hands_.resize(MAX_SEATS);
    dealer_hand_ = std::make_shared<Hand>();
    dealer_ = std::make_shared<Dealer>();
    rule_book_ = std::make_shared<RuleBook>();
    seatPlayer(0);
  }

  bool anyPlayerNatural() const {
    for (const auto &seat_hands : player_hands_) {
      for (const auto &h : seat_hands) {
        if (rule_book_->isNatural(h)) {
          return true;
        }
      }
    }
    return false;
  }

  void seatPlayer(size_t seat) {
    if (seat >= player_hands_.size()) {
      logger.LOG(bjlogger::ERROR, "Game::Table: cannot seat player at invalid seat " + std::to_string(seat));
      return;
    }
    if (!isSeatOccupied(seat)) {
      player_hands_[seat].push_back(std::make_shared<Hand>());
    }
  }

  void vacateSeat(size_t seat) {
    if (seat < player_hands_.size()) {
      player_hands_[seat].clear();
    }
  }

  void clearHands() {
    dealer_hand_->clear();
    for (auto &seat_hands : player_hands_) {
      if (!seat_hands.empty()) {
        seat_hands.clear();
        seat_hands.push_back(std::make_shared<Hand>());
      }
    }
    resetIndex();
  }

  size_t getSeatIndex() const {
    return seat_index_;
  }

  size_t getHandIndex() const {
    return hand_index_;
  }

  void resetIndex() {
    seat_index_ = 0;
    hand_index_ = 0;
    while (seat_index_ < player_hands_.size() && player_hands_[seat_index_].empty()) {
      ++seat_index_;
    }
  }

  size_t getSeatCount() const {
    return player_hands_.size();
  }

  bool isSeatOccupied(size_t seat) const {
    return seat < player_hands_.size() && !player_hands_[seat].empty();
  }

  void dealCardToSeat(size_t seat, bool face_up) {
    dealer_->dealCard(player_hands_[seat][0], deck_, face_up);
  }

  bool nextHand() {
    if (hand_index_ + 1 < player_hands_[seat_index_].size()) {
      ++hand_index_;
      return true;
    }

    for (size_t s = seat_index_ + 1; s < player_hands_.size(); ++s) {
      if (!player_hands_[s].empty()) {
        seat_index_ = s;
        hand_index_ = 0;
        return true;
      }
    }

    return false;
  }

  bool pollHands() const {
    for (const auto &seat_hands : player_hands_) {
      for (const auto &h : seat_hands) {
        if (!rule_book_->isBust(h) && !rule_book_->isSurrendered(h)) {
          return true;
        }
      }
    }
    return false;
  }

  void resolvePlayerHand() {
    player_hands_[seat_index_][hand_index_]->setResolved(true);
  }

  void surrenderPlayerHand() {
    player_hands_[seat_index_][hand_index_]->setSurrendered(true);
  }

  void setPlayerWager(uint32_t amount) {
    player_hands_[seat_index_][hand_index_]->setWager(amount);
  }

  void splitPlayerHand() {
    auto hand = player_hands_[seat_index_][hand_index_];

    if (hand->getSize() != 2) {
      logger.LOG(bjlogger::ERROR, "Game::Table: cannot split hand that isn't exactly two cards");
      assert(hand->getSize() == 2 && "cannot split a hand that isn't exactly two cards");
      return;
    }

    std::shared_ptr<Hand> new_hand = std::make_shared<Hand>();
    new_hand->setWager(hand->getWager());
    new_hand->receiveCard(hand->removeCard());
    dealer_->dealCard(hand, deck_, true);
    dealer_->dealCard(new_hand, deck_, true);
    player_hands_[seat_index_].push_back(new_hand);
  }

  uint32_t getPlayerWager() const {
    return player_hands_.at(seat_index_)[hand_index_]->getWager();
  }

  void setDealer(const std::shared_ptr<Dealer> &dealer) {
    dealer_ = dealer;
  }
  void setDeck(const std::shared_ptr<Deck> &deck) {
    deck_ = deck;
  }
  const std::shared_ptr<Deck> &getDeck() const {
    return deck_;
  }
  void setRuleBook(const std::shared_ptr<RuleBook> &rule_book) {
    rule_book_ = rule_book;
  }

  // Player Turn option conditions
  bool playerCanHit() const {
    return rule_book_->canHit(player_hands_[seat_index_][hand_index_]);
  }
  bool playerCanStand() const {
    return rule_book_->canStand(player_hands_[seat_index_][hand_index_]);
  }
  bool playerCanSplit() const {
    return rule_book_->canSplit(player_hands_[seat_index_][hand_index_]);
  }
  bool playerCanSurrender() const {
    return rule_book_->canSurrender(player_hands_[seat_index_][hand_index_], dealer_hand_);
  }
  bool playerCanInsure() const {
    return rule_book_->canInsure(dealer_hand_);
  }
  bool playerCanDoubleDown() const {
    return playerCanHit() && player_hands_[seat_index_][hand_index_]->getSize() == 2;
  }
  bool checkPlayerResolved() const {
    return player_hands_[seat_index_][hand_index_]->isResolved();
  }

  // Player win conditions
  bool checkPlayerSurrendered() const {
    return rule_book_->isSurrendered(player_hands_[seat_index_][hand_index_]);
  }
  bool checkPlayerPush() const {
    return rule_book_->isPush(player_hands_[seat_index_][hand_index_], dealer_hand_);
  }
  bool checkPlayerWin() const {
    return rule_book_->isWin(player_hands_[seat_index_][hand_index_], dealer_hand_);
  }
  bool checkPlayerNatural() const {
    return rule_book_->isNatural(player_hands_[seat_index_][hand_index_]);
  }
  bool checkPlayerHas21() const {
    return rule_book_->is21(player_hands_[seat_index_][hand_index_]);
  }
  bool checkPlayerBust() const {
    return rule_book_->isBust(player_hands_[seat_index_][hand_index_]);
  }
  bool checkDealerBust() const {
    return rule_book_->isBust(dealer_hand_);
  }
  bool checkDealerNatural() const {
    return rule_book_->isNatural(dealer_hand_);
  }
  bool checkDealerHas21() const {
    return rule_book_->is21(dealer_hand_);
  }

  // Deal card logic
  bool dealerCanDraw() const {
    return rule_book_->canDraw(dealer_hand_);
  }
  void setDealerHoleCardFaceUp() {
    dealer_->setCardsFaceUp(dealer_hand_);
  }
  void dealCardToPlayer(bool face_up) {
    dealer_->dealCard(player_hands_[seat_index_][hand_index_], deck_, face_up);
  }
  void dealCardToDealer(bool face_up) {
    dealer_->dealCard(dealer_hand_, deck_, face_up);
  }
  bool isTimeToShuffle() const {
    return rule_book_->isTimeToShuffle(deck_);
  }

  void reset() {
    clearHands();
    deck_->reset();
  }

  void shuffleDeck() {
    deck_->reset();
    deck_->shuffleFisherYatesCSPRNG();
  }

  std::string encode() const {
    std::ostringstream os;
    for (size_t seat = 0; seat < player_hands_.size(); ++seat) {
      size_t count = 1;
      for (const auto &h : player_hands_[seat]) {
        os << "***********Player " << (seat + 1) << " Hand " << count << "**************\n";
        for (const auto &c : h->getCards()) {
          if (c->isFaceUp()) {
            os << "Player: " << c->getSuitString() << " " << c->getRankString() << "\n";
          } else {
            os << "Player: ? ? \n";
          }
        }
        os << rule_book_->getValue(h) << "\n";
        count++;
      }
    }

    bool hole_card_up = true;
    os << "**************Dealer************\n";
    for (const auto &c : dealer_hand_->getCards()) {
      if (c->isFaceUp()) {
        os << "Dealer: " << c->getSuitString() << " " << c->getRankString() << "\n";
      } else {
        os << "Dealer: Hole Card\n";
        hole_card_up = false;
      }
    }

    if (hole_card_up) {
      os << rule_book_->getValue(dealer_hand_) << "\n";
    }

    return os.str();
  }

private:
  std::vector<std::vector<std::shared_ptr<Hand>>> player_hands_;
  size_t hand_index_;
  size_t seat_index_;

  std::shared_ptr<Hand> dealer_hand_;
  std::shared_ptr<Dealer> dealer_;
  std::shared_ptr<Deck> deck_;
  std::shared_ptr<RuleBook> rule_book_;
};
