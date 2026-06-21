# pokemon-game-c-

# C++ Console-Based Pokémon Battle Arena

## 📝 Description
This is a lightweight, turn-based console game built entirely in C++. The primary focus of this project was to master **Object-Oriented Programming (OOP)** concepts by designing a dynamic combat system from scratch. 

Players can choose a Pokémon from a roster, face off against a randomized AI opponent, and engage in tactical combat that requires managing both HP and Energy resources. The AI operates on state-based logic, and the battle loop dynamically handles math for defense mitigation, energy consumption, and damage scaling.

## 🚀 Features & OOP Concepts Demonstrated
* **Classes & Objects:** Complete blueprinting of the `Pokemon` entity with unique stats and behaviors.
* **Constructors:** Dynamic initialization of objects when instantiating the roster.
* **State Management:** Tracking variables that mutate over time (HP dropping, Energy draining and recharging).
* **Pass-by-Reference:** Ensuring methods alter the actual instances of the objects in memory rather than creating temporary copies.
* **Vector Integration:** Using `std::vector` to cleanly store, manage, and iterate through custom objects.

## 🥊 The Roster
Each Pokémon has unique base stats and customized energy recharge rates:

| Pokémon   | HP  | Max Energy | Strong Atk | Weak Atk | Defense | Charge Rate |
| :-------- | :-- | :--------- | :--------- | :------- | :------ | :---------- |
| Pikachu   | 90  | 50         | 30         | 10       | 10      | 25          |
| Charizard | 120 | 50         | 25         | 8        | 20      | 20          |
| Blastoise | 160 | 50         | 18         | 10       | 35      | 15          |
| Venusaur  | 130 | 50         | 20         | 5        | 25      | 20          |

## ⚙️ Battle Mechanics
* **Weak Attack (W):** Costs 5 Energy. Standard damage.
* **Strong Attack (S):** Costs 20 Energy. Deals heavy damage.
* **Defend (D):** Generates +5 Energy. Halves the incoming damage of the very next attack received.
* **Charge (C):** Generates custom Energy based on the Pokémon's `chargeRate`. Caps at `maxEnergy`.

*(Note: All damage calculations factor in the defender's base defense stat to mitigate damage. Damage cannot fall below 1).*

## 🎮 How to Play
1. Compile and run the executable.
2. Enter a number (1-4) to select your Pokémon.
3. The AI will randomly select a distinct opponent.
4. During your turn, input `W`, `S`, `D`, or `C` to perform an action.
5. The game ends when either Pokémon's HP reaches 0.

## 🛠️ Installation & Compilation
To compile the game, open your terminal/command prompt, navigate to the folder containing your file (e.g., `main.cpp`), and run:

```bash
g++ main.cpp -o pokemon_battle
./pokemon_battle
