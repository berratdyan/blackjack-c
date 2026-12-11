# Blackjack Game in C

A console-based Blackjack (21) card game written in C, featuring dynamic Ace value adjustment, natural Blackjack detection, and automated dealer logic.

## Features

- **52-Card Deck Shuffling:** Generates a full deck of cards (`0–51`) and randomizes card order at the start of every round.
- **Dynamic Ace Valuation:** Automatically counts Aces as `11` or `1` depending on the current hand total to prevent busting.
- **Natural Blackjack Priority:** Detects initial 2-card `21` hands (`Blackjack`) for both player and dealer with proper tie-breaking rules (`Push`).
- **Automated Dealer AI:** Reveals the dealer's face-down card after the player stands and hits automatically until reaching at least `17`.
- **Interactive Menu & Rules:** Includes an in-game rules display and continuous replay loop.

## Concepts Used

- **1D Arrays:** Managed the 52-card deck, player hand, and dealer hand using single-dimensional integer arrays.
- **Modular Functions:** Separated game logic into clean, reusable functions (`printRules`, `shuffle`, `printCard`, `calculateScore`).
- **Modulo & Integer Division:** Mapped integers (`0–51`) to card ranks (`% 13`) and suits (`/ 13`).
- **`const` Array Parameters:** Protected hand arrays from unintended modification during score calculation.

## How to Compile & Run

1. Compile the source code using a C compiler (e.g., GCC):
   ```bash
   gcc blackjack.c -o blackjack
   ```
2. Run the executable:
   ```bash
   ./blackjack
   ```

## Gameplay

1. Select `1` from the main menu to start a new round (or `2` to view the rules).
2. Review your initial two cards and the dealer's visible card.
3. Choose `1` (**Hit**) to draw another card or `2` (**Stand**) to hold your total.
4. Get closer to `21` than the dealer without going over to win!
