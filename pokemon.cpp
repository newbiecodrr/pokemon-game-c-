#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define sz size()
#define rep(i, a, b) for (int i = (a); i < (b); i++)

class Pokemon {
public:
  // --- Variables (Properties of each Pokemon) ---
  string name;   // The name of the Pokemon (e.g., "Pikachu")
  int hp, maxHp; // Current Health Points (hp) and the Maximum Health it can
                 // have (maxHp)
  int energy, maxEnergy; // Current Energy and Maximum Energy (could be used for
                         // special attacks)
  int Sattack, Wattack, defense; // Stats: Strong Attack power, Weak Attack
                                 // power, and Defense power
  bool defending; // A flag (true/false) to check if the Pokemon is currently
                  // defending

  // --- Constructor: Used to create a new Pokemon with specific starting stats
  // ---
  Pokemon(string n, int h, int e, int Satk, int Watk, int def) {
    name = n;
    hp = maxHp = h;         // Sets current HP to max HP when created
    energy = maxEnergy = e; // Sets current Energy to max Energy when created
    Sattack = Satk;
    Wattack = Watk;
    defense = def;
    defending = false; // Pokemon is not defending by default
  }

  // Function to print out the Pokemon's full details on the screen
  void showInfo() {
    cout << "\n====================\n";
    cout << "Pokemon : " << name << endl;
    cout << "HP      : " << hp << "/" << maxHp << endl;
    cout << "Energy  : " << energy << "/" << maxEnergy << endl;
    cout << "Strog Attack  : " << Sattack << endl;
    cout << "weak attack : " << Wattack << endl;
    cout << "Defense : " << defense << endl;
    cout << "====================\n";
  }

  void showBattleStats() {
    cout << name << " -> HP: " << hp << "/" << maxHp << " | Energy: " << energy
         << "/" << maxEnergy << endl;
  }

  // Function that checks if the Pokemon is still alive (HP greater than 0)
  bool isAlive() { return hp > 0; }

  // Function to handle taking damage from an attack
  void takeDamage(int damage) {
    // If the Pokemon chose to defend on its turn, it takes half damage
    if (defending) {
      damage /= 2;
      cout << name << " defended!\n";
      defending = false; // Reset the defending status after taking a hit
    }

    hp -= damage; // Subtract the damage from HP

    // HP cannot drop below 0
    if (hp < 0)
      hp = 0;
  }

  void attack(pokemon &target, char atkType) {
    if (atkType == 's') {
      target.takeDamage(Sattack);
      cout << name << " uses strong attack on " << target.name << " dealing "
           << Sattack << " damage.\n";
    } else if (atkType == 'w') {
      target.takeDamage(Wattack);
      cout << name << " uses weak attack on " << target.name << " dealing "
           << Wattack << " damage.\n";
    }
  }
  void defend() {
    defending = true;
    pokemon.target += (Sattack - Wattack) / 2 + rand() % 10 + 1;
    cout << name << " is now defending.\n";
  }
  void charge() {
    energy = max(energy + 20 + rand() % 11, maxEnergy);
    cout << name << " charged its energy.\n";
    cout << name << "Energy: " << energy << "\n";
  }
};

void showMoveMenu() {
  cout << "\nEnter Move:\n";
  cout << "W = Weak Attack\n";
  cout << "S = Strong Attack\n";
  cout << "D = Defend\n";
  cout << "C = Charge\n";
}

char getValidComputerMove(Pokemon &computer, int &c, int &p) {
  char moves[4] = {'W', 'S', 'D', 'C'};
  int choice = rand() % 4;

  c = 0;
  p = 1;

  return moves[choice];
}

void playerTurn(Pokemon &computer, int comp, Pokemon &player, int p) {
  char move;
  if (comp == 1) {
    move = getValidComputerMove(computer);
  } else {
    cin >> move;
    p = 0;
    c = 1;
    // move = getValidPlayerMove(move);
  }
  switch (move) {
  case 'W':
    computer.weakAttack(player);
    break;
  case 'S':
    computer.strongAttack(player);
    break;
  case 'D':
    computer.defend();
    break;
  case 'C':
    computer.charge();
    break;
  }
}

// Function that runs the main battle loop between the player and the computer
// Currently empty, but this is where the combat turns would happen
void runBattle(Pokemon &player, Pokemon &enemy) {
  cout << "\n========== BATTLE START ==========\n";
  showBattleStats(player, enemy);

  showMoveMenu();
  cin >> choice;
  char playerMove = getValidPlayerMove(choice);

  while (player.isAlive() && enemy.isAlive()) {

    if (player.isAlive() && enemy.isAlive()) {
      computerTurn(enemy, player);
    }
    showBattleStats(player, enemy);
    if (player.isAlive() && enemy.isAlive()) {
      showMoveMenu();
      cin >> choice;
      char playerMove = getValidPlayerMove(choice);
    }
  }
  if (!enemy.isAlive()) {
    cout << enemy.name << " fainted!\n";
    cout << player.name << " wins!\n";
  } else {
    cout << player.name << " fainted!\n";
    cout << enemy.name << " wins!\n";
  }

  cout << "\n========== BATTLE END ==========\n";
}

int main() {
  // Initialize the random number generator so random choices are different
  // every time
  srand(time(0));

  // A list (vector) to hold all available Pokemon in the game
  vector<Pokemon> pokemons;

  // Add (push_back) newly created Pokemon to the list
  pokemons.pb(Pokemon("Pikachu", 90, 50, 30, 10, 10));
  pokemons.pb(Pokemon("Charizard", 120, 50, 25, 8, 20));
  pokemons.pb(Pokemon("Blastoise", 160, 50, 18, 10, 35));
  pokemons.pb(Pokemon("Venusaur", 130, 50, 20, 5, 25));

  cout << "========== POKEMON ROSTER ==========\n";

  rep(i, 0, pokemons.sz) {
    cout << i + 1 << ".";
    pokemons[i].showInfo();
  }

  int choice;
  cout << "Choose Your Pokemon (1-4): ";
  cin >> choice;

  while (choice < 1 || choice > 4) {
    cout << "Invalid choice! Enter 1-4: ";
    cin >> choice;
  }

  int playerIdx = choice - 1;
  Pokemon player = pokemons[playerIdx];

  vector<int> remaining;
  rep(i, 0, pokemons.sz) {
    if (i != playerIdx)
      remaining.pb(i);
  }

  int enemyIdx = remaining[rand() % remaining.sz];
  Pokemon enemy = pokemons[enemyIdx];

  cout << "\n========== TEAM SELECTED ==========\n";
  cout << "You chose: ";
  player.showInfo();
  cout << "Computer chose: ";
  enemy.showInfo();

  runBattle(player, enemy);

  return 0;
}
