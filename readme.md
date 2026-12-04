# Tetris on DTEK-V

Build with the RISC-V lab toolchain installed:

```sh
make
```

Load the generated `main.bin` with your usual DTEK-V board loader.

## Controls

- Toggle SW9 to move left and SW8 to move right.
- KEY0 rotates the piece.
- SW0 enables faster falling.

## Highscores

The program keeps the five highest scores in RAM, including three-letter
initials. The list survives a new game, but not a program reload or power loss.
Equal scores keep their submission order; an equal last-place score does not
replace an entry in a full list. Zero scores can occupy unused entries.

1. After game over, hold KEY0 briefly, then release it to continue.
2. If the score qualifies, select a letter using SW7--SW3 as a five-bit number:
   `00000` selects A, `00001` selects B, and `11001` selects Z. Values above 25
   also select Z. The selected letter is shown immediately on screen.
3. Hold and release KEY0 to confirm each letter. Confirming the third letter
   saves the score once and displays the list, with the new entry highlighted.
4. Hold KEY0 again to start a new game. Non-qualifying scores skip initials
   entry and go directly from the game-over screen to the list.

Menu presses and releases must be stable for two 100 ms timer ticks, so hold
and release the key for about 200 ms each. Gameplay input is unchanged.
