#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <iomanip>
#include <unistd.h>
#include <sstream>
#include <limits>
#include <emscripten.h>

using namespace std;

EM_ASYNC_JS(char*, js_get_input, (), {
    return await window.getConsoleLine();
});

int web_getchar() {
    cout.flush();
    char* str = js_get_input();
    free(str);
    return '\n';
}

struct WebCin {
    istringstream line_stream;
    bool fail_flag = false;

    void clear() {
        fail_flag = false;
        line_stream.clear();
    }

    void ignore(streamsize count = 1, int delim = '\n') {
        line_stream.clear();
        line_stream.str("");
    }

    explicit operator bool() const {
        return !fail_flag;
    }

    bool operator!() const {
        return fail_flag;
    }

    template <typename T>
    WebCin& operator>>(T& val) {
        fail_flag = false;
        if (!(line_stream >> val)) {
            cout.flush();
            char* str = js_get_input();
            string s(str);
            free(str);
            line_stream.clear();
            line_stream.str(s);
            if (!(line_stream >> val)) {
                fail_flag = true;
            }
        }
        return *this;
    }
};

istream& web_getline(WebCin& wc, string& str) {
    cout.flush();
    char* s = js_get_input();
    str = string(s);
    free(s);
    return wc.line_stream;
}
#define getline(in, str) web_getline(in, str)

WebCin web_cin;
#define cin web_cin

#define HANDLE int
#define STD_OUTPUT_HANDLE 0
#define GetStdHandle(x) 0

#define SetConsoleCursorPosition(h, c) ([&](){ cout.flush(); EM_ASM({ if (window.setCursor) window.setCursor($0, $1); }, (c).X, (c).Y); return 1; }())

#define kbhit() 0
#define _kbhit() 0
#define clrscr() cout << "\033[2J\033[1;1H" << flush
#define _sleep(ms) emscripten_sleep(ms)
#define Sleep(ms) emscripten_sleep(ms)
#define getch() web_getchar()
#define _getch() web_getchar()
#define getchar() web_getchar()
#define system(cmd) cout << "\033[2J\033[1;1H" << flush

struct COORD { int X; int Y; };

// for gamecode
const string ALPHABET = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
string input_code, result;
long long decoded_value = 0, decrypted_value, final_value;

//for menu
string menu, session;
long long money = 360;
int bet_amount = 10, menu_type = 6, ID = 0;

//for code: Beta0, admin_name_thelagone, sus
string input;

//for slot machine
string going;
unsigned long long value1, value2, value3;
unsigned int amount_rolls;

//for roulette
string color, bet_color, bet;
int number, bet_number;

//for rule
string rule_game_name;

//for guess the number
int guess, times = 0;
bool in_game = true;

//for crate
float mult, bet_up;

//for paper scissor rock
string option, m_option;

//patch
int page = 0, total_page = 2;
char change_page;

// plinko
int height = 0, column = 68;

//int direction;
struct COORD toado = {0, 0};

void plinko()
{
	column = 68;
	amount_rolls = 0;
	cout << "how many time would you like to play? " << endl;
	if (!(cin >> amount_rolls) || (amount_rolls * 10 > money || amount_rolls < 0))
	{
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "that is not a valid number, please try again!" << endl;
		_sleep(1000);
	}
	else
	{
		for (int i = 0; i < amount_rolls; i++)
		{	
			system ("cls");
			money = money - 10;
			cout << "Your balance: " << money << endl;
			cout << "                                                            .       .       ." << endl;
			cout << "                                                        .       .       .       ." << endl;
			cout << "                                                    .       .       .       .       ." << endl;
			cout << "                                                .       .       .       .       .       ." << endl;
			cout << "                                            .       .       .       .       .       .       ." << endl;
			cout << "                                        .       .       .       .       .       .       .       ." << endl;
			cout << "                                    .       .       .       .       .       .       .       .       ." << endl;
			cout << "                                .       .       .       .       .       .       .       .       .       ." << endl;
			cout << "                            .       .       .       .       .       .       .       .       .       .       ." << endl;
			cout << "                        .       .       .       .       .       .       .       .       .       .       .       ." << endl;
			cout << "                    .       .       .       .       .       .       .       .       .       .       .       .       ." << endl;
			cout << "                .       .       .       .       .       .       .       .       .       .       .       .       .       ." << endl;
			cout << "            .       .       .       .       .       .       .       .       .       .       .       .       .       .       ." << endl;
			cout << "        .       .       .       .       .       .       .       .       .       .       .       .       .       .       .       ." << endl;
			cout << "    .       .       .       .       .       .       .       .       .       .       .       .       .       .       .       .       ." << endl;
			cout << "|       |       |       |       |       |       |       |       |       |       |       |       |       |       |       |       |       |" << endl;
			cout << "|  10x  |   8x  |   6x  |   3x  |   2x  |  1.3x |   1x  |  0.8x |  0.5x |  0.8x |   1x  |  1.3x |   2x  |   3x  |   6x  |   8x  |  10x  |" << endl;
			for (int i = 1; i < 17; i++)
			{
				height = i;

				srand (time(NULL));
				number = rand () % 2;
				//number = 1;
				
				toado = {column, height - 1};	
				SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), toado);
				cout << " ";
				
				if (number == 0)
				{
					column = column - 4;	//left
				}
				if (number == 1)
				{
					column = column + 4;	//right
				}
				toado = {column, height};
				SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), toado);
				cout << "o";
				_sleep(1000);
			}
			if (column == 4 || column == 132)
				mult = 10;
			else if (column == 12 || column == 124)
				mult = 8;
			else if (column == 20 || column == 116)
				mult = 6;
			else if (column == 28 || column == 108)
				mult = 3;
			else if (column == 36 || column == 100)
				mult = 2;
			else if (column == 44 || column == 92)
				mult = 1.3;
			else if (column == 52 || column == 84)
				mult = 1;
			else if (column == 60 || column == 76)
				mult = 0.8;
			else if (column == 68)
				mult = 0.5;
			else
				cout << "OH SHIT THIS AIN GOOD BRUH";
			toado = {0, 20};
			SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), toado);
			mult = mult * 10;
			money = money + mult;
			cout << "you get back: " << mult << " money!" << endl;
			_sleep(2500);
		}
	}
	
	
}


void patch()	// major update -> new game -> quality of life -> bugfix -> mini bugfix
{
	/*
	system ("cls");
	page = 1	
	if (page <= 1)
	{
		cout << page << "/" << total_page << " >" << endl;
	}
	else if (page >= total_page)
	{
		cout << "< " << page << "/" << total_page << endl;
	}
	else
	{
		cout << "< " << page << "/" << total_page << " >" << endl;
	}
	cin >> change_page;
	system ("cls");

	*/
	_sleep (500);
	cout << "Patch 1.0.0.0: create the foundation of each game" << endl << endl;
	
	_sleep (500);
	cout << "Patch 1.1.1.0:" << endl;
	cout << "- Put it all in casino verson 1" << endl;
	cout << "- Write the rule for each game" << endl;
	cout << "- Include: roulette, guess_number, rule" << endl << endl;
	
	_sleep (500);
	cout << "patch 1.2.2.0:" << endl;
	cout << "- Add game slot_machine" << endl;
	cout << "- Write rule for slot_machine" << endl;
	cout << "- Add money" << endl;
	cout << "- Playtesting number 2" << endl << endl;
	
	_sleep (500);
	cout << "Patch 2.0.0.0:" << endl;
	cout << "- Rework the code for better bug fixes" << endl << endl;
	
	_sleep (500);
	cout << "Patch 2.1.1.1:" << endl;
	cout << "- Fix bug: solflock in all of the game" << endl;
	cout << "- Create gamecode" << endl;
	cout << "- Add game and rule for: slot_machine" << endl;
	cout << "- Add loading screen" << endl << endl;
	
	_sleep (500);
	cout << "Patch 2.2.1.1:" << endl;
	cout << "- Add game and rule for: crate, paper_scissor_rock" << endl;
	cout << "- Playtesting number 2" << endl << endl;
	
	_sleep (500);
	cout << "Patch 2.2.2.1:" << endl;
	cout << "- Improve gamecode" << endl;
	cout << "- Add Patch" << endl << endl;
	
	_sleep (500);
	cout << "Patch 2.3.3.2:" << endl;
	cout << "- Automatically put the game on full screen" << endl;
	cout << "- Add game plinko" << endl;
	cout << "- Add gamerule for plinko" << endl;
	cout << "- Fix bug solflock in slot machine" << endl;
	cout << "- Fix bug gamecode doesn't shows up when leaving" << endl << endl;
	
	_sleep (500);
	cout << "Patch 3.0.1.1:" << endl;
	cout << "- Added the game to https://dcmtho-cloud.github.io/i-made-a-game/" << endl;
	cout << "- Delete menu: leave" << endl;
	cout << "- Added current gamecode to gamecode mode" << endl;
	cout << "- Fix bug: the code 'press enter to continue' automatically got skipped" << endl;
	cout << "- fixed plinko animation" << endl << endl;

	_sleep (500);
	cout << "Patch 3.0.2.2:" << endl;
	cout << "- Fix bug: bet with negative money" << endl;
	cout << "- Fix bug: the result shows before betting in roulette" << endl;
	cout << "- Automatic lose when money is equal or below 0" << endl << endl;

	_sleep (500);
	cout << "Patch 3.0.3.3:" << endl;
	cout << "- Fix bug: doesn't shows the 'yes/no' after playing guess_number" << endl;
	cout << "- Support clicking on the menu" << endl;
	cout << "- Fix bug: ask for option before running the machine in paper_scissor_rock" << endl;
	cout << "- Fix bug not showing the answer after losing in guess_number" << endl;
	cout << "- Changing the 'above' meaning in guess_number" << endl;
	cout << "- Fix bug: can roll with others word other than the fixed word" << endl << endl;

	_sleep (500);
	cout << "Patch 3.0.4.4:" << endl;
	cout << "- Selecting is now easier" << endl;
	cout << "- Cleaning up the action in all of the menu" << endl;
	cout << "- Fix bug: guess_number say you lose after saying you won" << endl;
	cout << "- Fix bug: reward logic for crate is wrong" << endl;
	cout << "- Fix bug: roulette game is too janky" << endl;
	cout << "- Fix bug: after you don't have money, you can still play games" << endl;
	cout << "- Roulette is easier to play" << endl << endl;
		
	cout << "Press enter to continue";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	getchar();		
}

void paper_scissor_rock()
{
	going = "yes";
	while (going == "yes" && money > 0)
	{
		system ("cls");
		cout << "you have " << fixed << setprecision(0) << money << " money" << endl;
		cout << "how much money are you willing to bet? " << endl;
		if (!(cin >> bet_amount) || (bet_amount > money || bet_amount < 0))
		{
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "that is not a valid number, please try again!" << endl;
		}
		else
		{
			system ("cls");
			money = money - bet_amount;
			srand(time(NULL));
			number = rand() % 3;
			if (number == 0)
				m_option = "paper";
			if (number == 1)
				m_option = "scissor";
			if (number == 2)
				m_option = "rock";
			cout << "the machine is thinking... ";
			_sleep (2000);
			system ("cls");
			cout << "what is your option? (paper / scissor / rock)" << endl;
			cin >> option;
			if (!(option == "paper" || option == "scissor" || option == "rock"))
			{
				cout << "that is not a valid answer, please try again!" << endl;
			}
			else
			{
				system ("cls");
				cout << "   1" << endl;
				_sleep (1000);
				system ("cls");
				cout << "   2" << endl;
				_sleep (1000);
				system ("cls");
				cout << "   3" << endl;
				_sleep (1000);
				system ("cls");
				cout << "   shoot!" << endl;
				cout << "your choice: " << option << "					machine choice: " << m_option << endl;
				if (option == m_option)
				{
					money = money + bet_amount;
					cout << "tie!, you get back your bet " << endl;
				}
				else if ((option == "paper" && m_option == "rock") || (option == "rock" && m_option == "scissor") || (option == "scissor" && m_option == "paper"))
				{
					money = money + 2 * bet_amount;
					cout << "you won!, you got " << fixed << setprecision(0) << bet_amount << " money" << endl;
				}
				else
				{
					cout << "badluck, you lose" << endl;
				}
				cout << "continue? (yes/no) ";
				cin >> going;
			}
		}
	}
}

void crate()
{
	going = "yes";
	while (going == "yes" && money > 0)
	{
		system ("cls");
		cout << "you have " << fixed << setprecision(0) << money << " money" << endl;
		cout << "how much money are you willing to bet? " << endl;
		if (!(cin >> bet_amount) || (bet_amount > money || bet_amount < 0))
		{
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "that is not a valid number, please try again!" << endl;
		}
		else
		{
			
			system ("cls");
			money = money - bet_amount;
			cout << "how much risk are you taking? (unit: percentage)" << endl;
			if (!(cin >> mult))
			{
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "that is not a valid number, please try again!" << endl;
			}
			else if (mult < 0 || mult > 100)
			{
				cout << "that is not a valid number, please try again!" << endl;
			}
			else
			{
				srand(time(NULL));
				number = rand() % 100 + 1;
				cout << "caculating... ";
				_sleep (200);
				for (int i = 0; i <= number; i++)
				{
					system ("cls");
					cout << "caculating... ";
					cout << i;
					_sleep (10);
				}
				system ("cls");
				cout << "the number stopped at " << number << "!" << endl;
				if (number < mult)
				{
					cout << "you take too much risk and busted" << endl;
				}
				else
				{
					bet_up = (100 - mult) / 100;
					bet_up = bet_amount * bet_up;
					money = money + bet_up + bet_amount;
					cout << "you won!, you got " << fixed << setprecision(0) << bet_up << " money" << endl;
				}
				cout << "continue? (yes/no) ";
				cin >> going;
			}
		}
	}
}

void menu_()
{
		cout << "balance: " << money << endl;
		cout << "what do you want do do?" << endl;
		cout << "gamecode / code / rule / patch / slot_machine / roulette / guess_number / crate / paper_scissor_rock / plinko" << endl;
		cin >> menu;
		if (menu == "code")
			menu_type = 0;
		else if (menu == "slot_machine")
			menu_type = 1;
		else if (menu == "roulette")
			menu_type = 2;
		/*
		else if (menu == "leave")
			menu_type = 3;
		*/
		else if (menu == "rule")
			menu_type = 4;
		else if (menu == "guess_number")
			menu_type = 5;
		else if (menu == "menu")
			menu_type = 6;
		else if (menu == "gamecode")
			menu_type = 7;
		else if (menu == "crate")
			menu_type = 8;
		else if (menu == "paper_scissor_rock")
			menu_type = 9;
		else if (menu == "patch")
			menu_type = 10;
		else if (menu == "plinko")
			menu_type = 11;
		else
			menu_type = -1;
}

void code()
{
	cout << "please enter the code: " << flush;
	cin >> input;
	if (input == "Beta0")
	{
		money = money + 360;
		cout << "code has been resister, you got 360 money" << endl;
	}
	else if (input == "sus")
	{
		system ("cls");
		cout << "never gonna give you up" << endl;
		_sleep (1000);
		cout << "never gonna let you down" << endl;
		_sleep (1000);
		cout << "never gonna run around" << endl;
		_sleep (1000);
		cout << "and desert you" << endl;
		_sleep (750);
		cout << "never gonna make you cry" << endl;
		_sleep (1000);
		cout << "never gonna say goodbye" << endl;
		_sleep (1000);
		cout << "never gonna tell a lie" << endl;
		_sleep (1000);
		cout << "and hurt you" << endl;
		_sleep (750);
	}
	else if (input == "admin_name_thelagone")
	{
		money = money + 987653961;
		cout << "code has been resister, you got 987,653,961 money" << endl;
	}
	else
		cout << "the code is INVALID, pls try again next time" << endl;
	_sleep (1500);
}

void rule()
{
	cout << "What game do you want to search for? (slot_machine / roulette / guess_number / crate / paper_scissor_rock / plinko)" << endl;
	cin >> rule_game_name;
	system ("cls");
	if (rule_game_name == "slot_machine")
	{
		cout << "This is the rule for: Slot machine" << endl;
		_sleep (500);
		cout << "- Cost: 10 money per roll" << endl;
		_sleep (500);
		cout << "- If all of the number is the same, you get 10K money" << endl;
		_sleep (500);
		cout << "- If your number is 777, you get 100K money" << endl;
		_sleep (500);
		cout << "- If your number is 369, you get 1M money" << endl;
		_sleep (500);
		cout << "- But if you lose, you lose 10 money" << endl;
		_sleep (500);
	}
	else if (rule_game_name == "roulette")
	{	cout << "This is the rule for: Roulette" << endl;
		_sleep (500);
		cout << "- Cost: your bet" << endl;
		_sleep (500);
		cout << "- If you manage to guess the right color, your bet money will DOUBLED" << endl;
		_sleep (500);
		cout << "- Even BETTER, if you manage to guess the right number, your bet money will be 37 TIMES MORE!" << endl;
		_sleep (500);
		cout << "- But if you lose, you lose all of your bet" << endl;
		_sleep (500);
	}
	else if (rule_game_name == "guess_number")
	{
		cout << "This is the rule for: Guess the number" << endl;
		_sleep (500);
		cout << "- Cost: your bet" << endl;
		_sleep (500);
		cout << "- When you guess a number, the program will told you if you number is ABOVE or BELOW the targeted number" << endl;
		_sleep (500);
		cout << "- If you manage to guess the correct number the first try, you get 13 TIMES your original bet" << endl;
		_sleep (500);
		cout << "- If you guess it on the second try, 8 times; third try, 5 times; forth try, 3 times; at the fifth try, 2 times" << endl;
		_sleep (500);
		cout << "- But if you lose, you all of your bet" << endl;
		_sleep (500);
	}
	else if (rule_game_name == "crate")
	{
		cout << "This is the rule for: crate" << endl;
		_sleep (500);
		cout << "- Cost: your bet" << endl;
		_sleep (500);
		cout << "- You will chose how much risk - which is how often do you lose - unit: percent" << endl;
		_sleep (500);
		cout << "- If you win, you will get back your money with the amount depends on how much risk you are taking" << endl;
		_sleep (500);
		cout << "- For example: if your risk is 90(%), you will have only 10% of winning. Thus, will give you x10 of your bet" << endl;
		_sleep (500);
		cout << "- But if you lose, you all of your bet" << endl;
		_sleep (500);
	}
	else if (rule_game_name == "paper_scissor_rock")
	{
		cout << "This is the rule for: paper scissor rock" << endl;
		_sleep (500);
		cout << "- Cost: your bet" << endl;
		_sleep (500);
		cout << "- Paper beat rock, rock beat scissor, scissor beat paper" << endl;
		_sleep (500);
		cout << "- If the choices is the same, it's tie'" << endl;
		_sleep (500);
		cout << "- If you win, you will earn double your bet" << endl;
		_sleep (500);
		cout << "- If you tie, you will earn back your bet" << endl;
		_sleep (500);
		cout << "- But if you lose, you all of your bet" << endl;
		_sleep (500);
	}
	else if (rule_game_name == "plinko")
	{
		cout << "This is the rule for: Plinko" << endl;
		_sleep (500);
		cout << "- Cost: 10 money per roll" << endl;
		_sleep (500);
		cout << "- Each row there is a 50% that the ball will fall either in the left or the right" << endl;
		_sleep (500);
		cout << "- Wherever your ball lands, you get that amount of money times 10 (your bet)" << endl;
		_sleep (500);
		cout << "- For example: if your ball land on 5x, you will get 40 money (50 - 10 = 40 money)" << endl;
		_sleep (500);
		cout << "- But if your ball land on 0.5x, you lose 5 money" << endl;
		_sleep (500);
	}
	else
		cout << "That gamemode does not exist yet!" << endl;
	cout << "Press enter to continue";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	getchar();		
}

void slot_machine()
{
	amount_rolls = 0;
	cout << "how many time would you like to roll? " << endl;
	if (!(cin >> amount_rolls))
	{
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "that is not a valid number, please try again!" << endl;
		_sleep(3000);
	}
	else
	{
		for (int i = 0; i < amount_rolls; i++)
		{	
			system ("cls");
			money = money - 10;
			srand (time(NULL));
			value1 = rand() % 10;
			srand (time(NULL) * 359);
			value2 = rand() % 10;
			srand (time(NULL) * 142857);
			value3 = rand() % 10;
			cout << "you got: ";
			_sleep (1000);
			cout << value1 << " ";
			_sleep (300);
			cout <<value2 << " ";
			_sleep (300);
			cout << value3 <<endl;
				if (value1 == 3 && value2 == 6 && value3 == 7)
			{
				money = money + 1000010;
				cout << "yey you just got a spectial number - 367 !, you have " << fixed << setprecision(0) << money << " money" << endl;
			}
			
			else if (value1 == 7 && value2 == 7 && value3 == 7)
			{
				money = money + 100010;
				cout << "yey you just got jackpot, you have " << fixed << setprecision(0) << money << " money" << endl;
			}
			
			else if (value1 == value2 && value2 == value3)
			{
				money = money + 10010;
				cout << "yey you just got 3 in a row, you have " << fixed << setprecision(0) << money << " money" << endl;	
			}
			else
				cout << "haiz you lose, you have " << fixed << setprecision(0) << money << " money" << endl;
			_sleep (1000);
		}
			cout << "Press enter to continue";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			getchar();
		}	
	}

void roulette()
{
	going = "yes";
	while (going == "yes" && money > 0)
	{
		system ("cls");
		cout << "you have " << money << " money" << endl;
		cout << "how much money are you willing to bet? " << endl;
		if (!(cin >> bet_amount) || (bet_amount > money || bet_amount < 0))
		{
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "that is not a valid wager amount, please try again!" << endl;
		}
		else
		{
			system ("cls");
			money = money - bet_amount;
			srand(time(NULL));
			number = rand() % 38;
			if (number < 11 || (number < 29 && number > 18))
			{
				if (number == 0 || number == 37)
					color = "yellow";
				else
				{
					if (number % 2 == 0)
						color = "red";
					else
						color = "black";
				}					
			}	
			if ((number > 10 && number < 19) || number > 28)
			{
				if (number == 37 || number == 0)
					color = "yellow";
				else
					{
						if (number % 2 == 0)
							color = "black";
						else
							color = "red";
					}
			}
			//cout << number << color << endl;
			bet_color = "";
			cout << "what is your bet? (number / color)" << endl;
			cin >> bet;
			system ("cls");
			if (bet == "color")
			{
				cout << "then what is your bet color? (black / red / yellow)" << endl;
				cin >> bet_color;
				system ("cls");
				if (bet_color == "black" || bet_color == "red" || bet_color == "yellow")
				{
					cout << "the ball is rolling... ";
					_sleep (5000);
					cout << "the ball landed in " << number << " " << color << "!" << endl;
					if (bet_color == color)
					{
						cout << "you won!!!, you got " << bet_amount << " money" << endl;
						if (color == "yellow")
							money = money + bet_amount * 16;
						else
							money = money + bet_amount * 2;
					}
					else
						cout << "badluck, you lose" << endl;
				}
				else
				{
					cout << "that is not a valid bet, money return" << endl;
					money = money + bet_amount;
				}
			}
			else if (bet == "number")
			{
				cout << "then what is your bet number?" << endl;
				cout << "0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10" << endl; //'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '10'
				cout << "11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19" << endl; //'11', '12', '13', '14', '15', '16', '17', '18', '19'
				cout << "20 | 21 | 22 | 23 | 24 | 25 | 26 | 27 | 28" << endl; //'20', '21', '22', '23', '24', '25', '26', '27', '28'
				cout << "29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37" << endl; //'29', '30', '31', '32', '33', '34', '35', '36', '37' 
				cin >> bet_number;
				if (bet_number >= 0 && bet_number <= 37)
				{
					cout << "the ball is rolling... ";
					_sleep (5000);
					cout << "the ball landed in " << number << " " << color << "!" << endl;
					if (bet_number == number)
					{
						cout << "you won!!!" << endl;
						money = money + bet_amount * 37;
					}							
					else
						cout << "badluck, you lose" << endl;
				}
				else
				{
					cout << "that is not a valid bet, money return" << endl;
					money = money + bet_amount;
				}
			}
			else
			{
				cout << "that is not a valid bet, money return" << endl;
				money = money + bet_amount;
			}

			cout << "continue? (yes/no) ";
			cin >> going;
		}
	}
}

void guess_number()
{
	going = "yes";
	while (going == "yes" && money > 0)
	{
		system ("cls");
		_sleep (500); 
		cout << "you have " << money << " money" << endl;
		cout << "how much money are you willing to bet? " << endl;
		if (!(cin >> bet_amount) || (bet_amount > money || bet_amount < 0))
		{
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "that is not a valid number, please try again!" << endl;
		}
		else
		{
			system ("cls");
			money = money - bet_amount;
			srand (time(NULL));
			number = rand () % 100 + 1;
			cout << "the number is being chosen... " << endl;
			_sleep (2000);
			in_game = true;
			times = 0;
			while (in_game)
			{
				system ("cls");
				cout << "guess your number: ";
				cin >> guess;
				cout << endl;
				times = times + 1;
				if (guess == number && times < 6)
				{
					if (times == 1)
						mult = 13;
					if (times == 2)
						mult = 8;
					if (times == 3)
						mult = 5;
					if (times == 4)
						mult = 3;
					if (times == 5)
						mult = 2;
					bet_amount = bet_amount * mult;
					money = money + bet_amount;
					cout << "congrat!!!, you got the number after " << times <<" guess" << endl;
					cout << "you got " << fixed << setprecision(0) << bet_amount << " money" << endl;
					in_game = false;
					cout << "continue? (yes/no)";
					cin >> going;
				}
				if (guess != number && times < 6)
				{
					cout << "you are wrong, the answer is ";
					if (guess > number)
						cout << "below your number" << endl;
					if (guess < number)
						cout << "above your number" << endl;
					cout << "you have guessed " << times <<" times" << endl;
				}
				if (times >= 5 && in_game == true)
				{
					cout << "you lose, the number is: " << number << ". try again? (yes/no)";
					cin >> going;
					cout << endl;
					in_game = false;
				}
			}
		}	
	}
}

string my_to_string(long long num) 
{
    stringstream ss;
    ss << num;
    return ss.str();
}

string code_encrypt(long long num) 
{
	if (num == 0) 
		return "0";

	result = "";

    while (num > 0) 
    {
        result += ALPHABET[num % 62];
        num /= 62;
    }
    reverse(result.begin(), result.end());
    return result;
}

long long code_decrypt(string str_data) 
{
    decoded_value = 0;
	for (size_t i = 0; i < str_data.length(); i++) 
    {
        char c = str_data[i];
        decoded_value = decoded_value * 62 + ALPHABET.find(c);
    }
    return decoded_value;
}

void game_code_enter()
{
	final_value = money * 15485863;
    string final_code = code_encrypt(final_value);
	cout << "Your gamecode is: " << final_code << endl << endl;
	
	cout << "enter the code here: ";
    cin >> input_code;
	decrypted_value = code_decrypt(input_code);
    if (decrypted_value % 15485863 == 0)
	{
		money = decrypted_value / 15485863;
		cout << "your code has been registered, you have " << fixed << setprecision(0) << money << " money" << endl;
	}
	else
		cout << "your code is wrong, try again" << endl;
    cout << "Press enter to continue";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	getchar();
}

int main()
{
	cout << unitbuf;
	while (money > 0)
	{
		system ("cls");
		switch (menu_type)
		{
			case 0:
				code();
				menu_type = 6;
				break;
			case 1:
				slot_machine();
				menu_type = 6;
				break;
			case 2:
				roulette();
				menu_type = 6;
				break;

			case 3:
				cout << "hmm, seems like the code is broken, this should not get printed";
				break;

			case 4:
				rule();
				menu_type = 6;
				break;
			case 5: 
				guess_number();
				menu_type = 6;
				break;
			case 6:
				menu_();
				break;
			case 7:
				game_code_enter();
				menu_type = 6;
    			break;
    		case 8:
    			crate();
    			menu_type = 6;
    			break;
    		case 9:
    			paper_scissor_rock();
    			menu_type = 6;
    			break;
    		case 10:
    			patch();
    			menu_type = 6;
    			break;
    		case 11:
    			plinko();
    			menu_type = 6;
    			break;
			default:
				cout << "That mode does not exist, try again" << endl;
				menu_type = 6;
				cout << "Press enter to continue";
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				getchar();
				break;
		}
		for (int i = 0; i < 2; i++)
		{
			system ("cls");
			cout << "loading";
			_sleep (300);
			cout << ".";
			_sleep (300);
			cout << ".";
			_sleep (300);
			cout << ".";
			_sleep (300);
		}
	}
	system ("cls");
	cout << "You broke, you lose" << endl;
	return 0;
}