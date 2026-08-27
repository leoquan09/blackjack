#include <iostream>
#include <random>
#include <string_view>

//forward declarations
char get_player_choice();
int player_turn(int player_total);
int bot_turn(int bot_total);
bool play_again();

constexpr std::string_view instructions() {
    return R"(
        =========================================
                    ♠️  BLACKJACK  ♥️
        =========================================

        [OBJECTIVE]
        You're fighting the ultimate blackjack 
        master (Sherlock Holmes)!

        Beat his hand while staying under 21. 
        You got this!


        [CONTROLS]
        Type "h"  to take another card.
        Type "s" to lock in your score.

        =========================================
    )";
}

int player_turn(int player_total) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(1, 10);

    std::cout << "\n\nYou got dealt " << player_total << ". \n";

    while (player_total < 21) {
        if (get_player_choice() == 'h') {
            player_total += distrib(gen);
            if (player_total <= 21) {
                std::cout << "You chose to hit! Your total is now at " << player_total << '\n';
            } else {
                std::cout << "You lose... you went over by " << player_total - 21 << " (" << player_total << ")" << '\n'; 
                return 0;
            }
        } else {
            std::cout << "You stayed " << "(" << player_total << "). \n \nNow it's the Sherlock's turn... ";
            return player_total;
        }
    }
    return player_total;
}

int bot_turn(int bot_total) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(1, 10);

    std::cout << "Sherlock started with a total of " << bot_total << ".\n";

    while (bot_total < 17) {
        int card = distrib(gen);
        bot_total += card;
        std::cout << "Sherlock hits and draws a " << card << ". Sherlock total: " << bot_total << "\n";
    }

    if (bot_total > 21) {
        std::cout << "Sherlock went over!\n";
        return 0;
    }
    
    std::cout << "Sherlock stays with a final score of " << bot_total << ".\n" << '\n';
    return bot_total;
}

char get_player_choice() {
    std::cout << "Would you like to hit or stay (h/s): ";
    char selection {};
    std::cin >> selection;
    return selection;
}

bool play_again() {
    std::cout << "Play again (y/n)? ";
    char x = {};
    std::cin >> x;
    bool play_again { (x == 'y') };
    return play_again;
}

void game() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(1, 10);

    int player_total {distrib(gen) + distrib(gen)};
    int bot_total {distrib(gen) + distrib(gen)};

    int player_final_score { player_turn(player_total) };
    
    if (player_final_score == 0) {
        return;
    }

    int bot_final_score { bot_turn(bot_total) };

    if (bot_final_score == 0) {
        std::cout << "You won! (Sherlock busted)\n";
    } else if (player_final_score > bot_final_score) {
        std::cout << "You won!\n";
    } else if (bot_final_score > player_final_score) {
        std::cout << "You lost!\n";
    } else {
        std::cout << "You tied!\n";
    }
}

int main() {
    std::cout << "Connecting... Welcome to blackjack online \n\n";
    std::cout << instructions() << '\n';

    do {
        game();
        std::cout << '\n';
    } while (play_again());

    std::cout << "Thanks for playing! Return to challenge Sherlock another time!\n";
    return 0;
}
