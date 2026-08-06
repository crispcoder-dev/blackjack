#pragma once

#include "bjlogger.h"
#include "game/dealer.h"
#include "game/deck.h"
#include "game/hand.h"
#include "game/rule_book.h"
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

class Table {
public:
  Table() {
    hand_index_ = 0;
    player_hands_.push_back(std::make_shared<Hand>());
    dealer_hand_ = std::make_shared<Hand>();
    rule_book_ = std::make_shared<RuleBook>();
  }

  size_t getHandIndex() const {
    return hand_index_;
  }

  void resetIndex() {
    hand_index_ = 0;
  }

  bool pollHands() const {
    bool hand_in_play = false;
    for (const auto &h : player_hands_) {
      if (!rule_book_->isBust(h) && !rule_book_->isSurrendered(h)) {
        hand_in_play = true;
      }
    }
    return hand_in_play;
  }

  bool nextHand() {
    if (player_hands_.size() > 0 && hand_index_ < player_hands_.size() - 1) {
      hand_index_ += 1;
      return true;
    }

    return false;
  }

  void surrenderPlayerHand() {
    player_hands_[hand_index_]->setSurrendered(true);
  }

  void setPlayerWager(uint32_t amount) {
    player_hands_[hand_index_]->setWager(amount);
  }

  void splitPlayerHand() {
    auto hand = player_hands_[hand_index_];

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
    player_hands_.push_back(new_hand);
  }

  uint32_t getPlayerWager() const {
    return player_hands_[hand_index_]->getWager();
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
    return rule_book_->canHit(player_hands_[hand_index_]);
  }

  bool playerCanStand() const {
    return rule_book_->canStand(player_hands_[hand_index_]);
  }

  bool playerCanSplit() const {
    return rule_book_->canSplit(player_hands_[hand_index_]);
  }

  bool playerCanSurrender() const {
    return rule_book_->canSurrender(player_hands_[hand_index_], dealer_hand_);
  }

  bool playerCanInsure() const {
    return rule_book_->canInsure(dealer_hand_);
  }

  bool playerCanDoubleDown() const {
    return playerCanHit() && player_hands_[hand_index_]->getSize() == 2;
  }

  // Player win conditions
  bool checkPlayerSurrendered() const {
    return rule_book_->isSurrendered(player_hands_[hand_index_]);
  }

  bool checkPlayerPush() const {
    return rule_book_->isPush(player_hands_[hand_index_], dealer_hand_);
  }

  bool checkPlayerWin() const {
    return rule_book_->isWin(player_hands_[hand_index_], dealer_hand_);
  }

  bool checkPlayerNatural() const {
    return rule_book_->isNatural(player_hands_[hand_index_]);
  }

  bool checkPlayerHas21() const {
    return rule_book_->is21(player_hands_[hand_index_]);
  }

  bool checkPlayerBust() const {
    return rule_book_->isBust(player_hands_[hand_index_]);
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
    dealer_->dealCard(player_hands_[hand_index_], deck_, face_up);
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

  void clearHands() {
    dealer_hand_->clear();
    player_hands_.clear();
    hand_index_ = 0;
    player_hands_.push_back(std::make_shared<Hand>());
  }

  std::string encode() const {
    std::ostringstream os;
    int count = 0;
    for (const auto &h : player_hands_) {
      count++;
      os << "***********Player Hand " << count << "**************\n";
      for (const auto &c : h->getCards()) {
        if (c->isFaceUp()) {
          os << "Player: " << c->getSuitString() << " " << c->getRankString()
             << "\n";
        } else {
          os << "Player: ? ? \n";
        }
      }
      os << rule_book_->getValue(h) << "\n";
    }

    bool hole_card_up = true;
    os << "**************Dealer************\n";
    for (const auto &c : dealer_hand_->getCards()) {
      if (c->isFaceUp()) {
        os << "Dealer: " << c->getSuitString() << " " << c->getRankString()
           << "\n";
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
  std::vector<std::shared_ptr<Hand>> player_hands_;
  size_t hand_index_;

  std::shared_ptr<Hand> dealer_hand_;
  std::shared_ptr<Dealer> dealer_;
  std::shared_ptr<Deck> deck_;
  std::shared_ptr<RuleBook> rule_book_;
};
