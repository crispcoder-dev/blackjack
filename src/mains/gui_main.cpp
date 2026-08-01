#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Static layout pass for the single-seat blackjack table.
//
// This intentionally does NOT talk to Player/Game yet -- it's just the felt,
// card slots, chip area, balance readout, and action buttons laid out and
// drawn. Once this looks right, the next pass wires it up to receive
// table_data_message / request_choice_message style updates the same way
// player's other handlers do, and turns the buttons into real hit/stand/etc.
// ---------------------------------------------------------------------------

namespace palette {
const sf::Color felt(21, 87, 47);
const sf::Color feltShadow(14, 60, 32);
const sf::Color rail(63, 38, 23);
const sf::Color railHighlight(94, 61, 36);
const sf::Color cardSlot(255, 255, 255, 40);
const sf::Color cardSlotOutline(255, 255, 255, 90);
const sf::Color gold(212, 175, 55);
const sf::Color cream(235, 230, 215);
const sf::Color buttonFill(40, 40, 40, 210);
const sf::Color buttonOutline(212, 175, 55, 180);
const sf::Color chipRed(178, 34, 34);
const sf::Color chipRedOutline(240, 220, 220);
} // namespace palette

// A card-sized placeholder slot: a rounded-feeling outlined rectangle where
// a sf::Sprite for an actual card will eventually be drawn.
sf::RectangleShape makeCardSlot(sf::Vector2f position) {
  const sf::Vector2f size(70.f, 100.f);
  sf::RectangleShape slot(size);
  slot.setPosition(position);
  slot.setFillColor(palette::cardSlot);
  slot.setOutlineColor(palette::cardSlotOutline);
  slot.setOutlineThickness(2.f);
  return slot;
}

// A single action button (Hit / Stand / Double / Split / Surrender). Static
// for now: drawn, not wired to input.
struct Button {
  sf::RectangleShape box;
  sf::Text label;
};

Button makeButton(const sf::Font &font, const std::string &text,
                  sf::Vector2f position, sf::Vector2f size) {
  Button button{ sf::RectangleShape(size), sf::Text(font, text, 18) };

  button.box.setPosition(position);
  button.box.setFillColor(palette::buttonFill);
  button.box.setOutlineColor(palette::buttonOutline);
  button.box.setOutlineThickness(2.f);

  button.label.setFillColor(palette::cream);
  sf::FloatRect bounds = button.label.getLocalBounds();
  button.label.setOrigin({ bounds.position.x + bounds.size.x / 2.f,
                           bounds.position.y + bounds.size.y / 2.f });
  button.label.setPosition({ position.x + size.x / 2.f,
                             position.y + size.y / 2.f });

  return button;
}

sf::Text makeLabel(const sf::Font &font, const std::string &text,
                   unsigned int charSize, sf::Color color,
                   sf::Vector2f position, bool centered = false) {
  sf::Text label(font, text, charSize);
  label.setFillColor(color);

  if (centered) {
    sf::FloatRect bounds = label.getLocalBounds();
    label.setOrigin({ bounds.position.x + bounds.size.x / 2.f, bounds.position.y });
  }

  label.setPosition(position);
  return label;
}

int main(int argc, char **argv) {
  const unsigned int wWidth = 1000;
  const unsigned int wHeight = 720;

  sf::RenderWindow window(sf::VideoMode({ wWidth, wHeight }), "Blackjack");
  window.setFramerateLimit(60);

  sf::Font font;
  if (!font.openFromFile("Lato/Lato-Light.ttf")) {
    return 1;
  }

  // --- Table felt: a wide rail, then a slightly smaller felt ellipse on
  // top, both built from a scaled CircleShape. ---
  sf::CircleShape rail(1.f);
  rail.setPointCount(120);
  rail.setScale({ 430.f, 300.f });
  rail.setPosition({ wWidth / 2.f, 90.f });
  rail.setOrigin({ 1.f, 1.f });
  rail.setFillColor(palette::rail);
  rail.setOutlineColor(palette::railHighlight);
  rail.setOutlineThickness(4.f);

  sf::CircleShape felt(1.f);
  felt.setPointCount(120);
  felt.setScale({ 400.f, 275.f });
  felt.setPosition({ wWidth / 2.f, 100.f });
  felt.setOrigin({ 1.f, 1.f });
  felt.setFillColor(palette::felt);
  felt.setOutlineColor(palette::feltShadow);
  felt.setOutlineThickness(3.f);

  // --- Dealer area: top-center of the felt ---
  sf::Text dealerLabel = makeLabel(font, "DEALER", 20, palette::gold,
                                   sf::Vector2f(wWidth / 2.f, 130.f), true);

  std::vector<sf::RectangleShape> dealerSlots;
  dealerSlots.push_back(makeCardSlot(sf::Vector2f(wWidth / 2.f - 80.f, 165.f)));
  dealerSlots.push_back(makeCardSlot(sf::Vector2f(wWidth / 2.f, 165.f)));

  sf::Text dealerValue = makeLabel(font, "--", 18, palette::cream,
                                   sf::Vector2f(wWidth / 2.f, 280.f), true);

  // --- Wager / chip area: center of the felt, between dealer and player ---
  sf::CircleShape chip(26.f);
  chip.setOrigin({ 26.f, 26.f });
  chip.setPosition({ wWidth / 2.f, 355.f });
  chip.setFillColor(palette::chipRed);
  chip.setOutlineColor(palette::chipRedOutline);
  chip.setOutlineThickness(3.f);

  sf::Text wagerLabel = makeLabel(font, "$0", 16, palette::cream,
                                  sf::Vector2f(wWidth / 2.f, 348.f), true);

  // --- Player area: bottom of the felt ---
  sf::Text playerLabel = makeLabel(font, "YOU", 20, palette::gold,
                                   sf::Vector2f(wWidth / 2.f, 420.f), true);

  std::vector<sf::RectangleShape> playerSlots;
  playerSlots.push_back(makeCardSlot(sf::Vector2f(wWidth / 2.f - 80.f, 455.f)));
  playerSlots.push_back(makeCardSlot(sf::Vector2f(wWidth / 2.f, 455.f)));

  sf::Text playerValue = makeLabel(font, "--", 18, palette::cream,
                                   sf::Vector2f(wWidth / 2.f, 565.f), true);

  // --- Balance readout: top-left corner, outside the felt ---
  sf::Text balanceLabel = makeLabel(font, "Balance: $1000", 20, palette::cream,
                                    sf::Vector2f(20.f, 20.f));

  // --- Action buttons: bottom row, below the felt ---
  const std::vector<std::string> buttonNames = { "Hit", "Stand", "Double", "Split", "Surrender" };
  const sf::Vector2f buttonSize(120.f, 44.f);
  const float buttonGap = 20.f;
  const float totalWidth = buttonNames.size() * buttonSize.x + (buttonNames.size() - 1) * buttonGap;
  float buttonX = (wWidth - totalWidth) / 2.f;
  const float buttonY = wHeight - buttonSize.y - 30.f;

  std::vector<Button> buttons;
  for (const auto &name : buttonNames) {
    buttons.push_back(makeButton(font, name,
                                 sf::Vector2f(buttonX, buttonY), buttonSize));
    buttonX += buttonSize.x + buttonGap;
  }

  // Main loop
  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>())
        window.close();
      if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::Escape)
          window.close();
      }
    }

    window.clear(sf::Color(10, 10, 10));

    window.draw(rail);
    window.draw(felt);

    window.draw(dealerLabel);
    for (auto &slot : dealerSlots)
      window.draw(slot);
    window.draw(dealerValue);

    window.draw(chip);
    window.draw(wagerLabel);

    window.draw(playerLabel);
    for (auto &slot : playerSlots)
      window.draw(slot);
    window.draw(playerValue);

    window.draw(balanceLabel);

    for (auto &button : buttons) {
      window.draw(button.box);
      window.draw(button.label);
    }

    window.display();
  }

  return 0;
}
