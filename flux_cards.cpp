// flux_cards_start.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstdlib>	 // Needed for rand() and srand()
#include <ctime>	 // Needed for time()
#include <vector>	 //need for vectors
#include <algorithm> //needed for the random shuffle
#include <string>
#include <random>
#include <set>

using namespace std;

struct Card
{
	char value;
	string suit;
	bool charge;
};

bool get_charge(int counter);
string get_suit();
char get_value();
void create_deck(vector<Card *> &flux_deck);
void test_shuffle(vector<Card *> &flux_deck);
void play_game(vector<Card *> &flux_deck);
int get_card_value(char the_card_value);

// Shuffle the deck
void shuffle_cards(vector<Card *> &flux_deck)
{
	static mt19937 rng(random_device{}());
	shuffle(flux_deck.begin(), flux_deck.end(), rng);
}

int main()
{
	srand(time(0));

	vector<Card *> flux_deck;

	create_deck(flux_deck);
	cout << "Total cards: " << flux_deck.size() << endl;

	set<string> uniqueCards;

	for (Card *card : flux_deck)
	{
		string cardID = card->suit + card->value + (card->charge ? "Positive" : "Negative");

		uniqueCards.insert(cardID);
	}

	cout << "Unique cards: " << uniqueCards.size() << endl;

	if (uniqueCards.size() == flux_deck.size())
	{
		cout << "No duplicate cards found!" << endl;
	}
	else
	{
		cout << "Duplicate cards detected!" << endl;
	}

	cout << "Before Shuffle" << endl;

	test_shuffle(flux_deck);

	shuffle_cards(flux_deck);
	cout << "After Shuffle" << endl;
	test_shuffle(flux_deck);
	play_game(flux_deck);
	for (Card *card : flux_deck)
	{
		delete card;
	}

	flux_deck.clear();

	return 0;
}

void play_game(vector<Card *> &flux_deck)

{
	Card *computer_card = flux_deck[0];
	Card *human_card = flux_deck[1];

	int computer_value = get_card_value(computer_card->value);
	int human_value = get_card_value(human_card->value);
	if (computer_value > human_value)
	{
		cout << "Computer wins!";
	}
	else if (human_value > computer_value)
	{
		cout << "Human wins!";
	}
	else
	{
		cout << "A draw!";
	}

	for (Card *card : flux_deck)
	{
		delete card;
	}
	flux_deck.clear();
}

int get_card_value(char the_card_value)
{
	int int_value;
	switch (the_card_value)
	{
	case 'A':
		int_value = 1;
		break;
	case 'B':
		int_value = 2;
		break;
	case 'C':
		int_value = 3;
		break;
	case 'D':
		int_value = 4;
		break;
	case 'E':
		int_value = 5;
		break;
	}
	return int_value;
}

void create_deck(vector<Card *> &flux_deck)
{
	char values[5] = {'A', 'B', 'C', 'D', 'E'};

	string suits[5] = {
		"Mercury", "Venus", "Mars",
		"Jupiter", "Saturn"};

	for (int s = 0; s < 5; s++)
	{
		for (int v = 0; v < 5; v++)
		{
			Card *positiveCard = new Card{
				values[v], suits[s], true};
			flux_deck.push_back(positiveCard);

			Card *negativeCard = new Card{
				values[v], suits[s], false};
			flux_deck.push_back(negativeCard);
		}
	}
}

void test_shuffle(vector<Card *> &flux_deck)
{
	for (int i = 0; i < 5; i++)
	{
		cout << flux_deck[i]->value
			 << " of " << flux_deck[i]->suit
			 << " with a "
			 << (flux_deck[i]->charge ? "Positive" : "Negative")
			 << " charge" << endl;
	}
}

char get_value()
{
	char values[5] = {'A', 'B', 'C', 'D', 'E'};
	int randomNum = rand() % 5;
	return values[randomNum];
}

string get_suit()
{
	string suits[5] = {"Mercury", "Venus", "Mars", "Jupiter", "Saturn"};

	int randomNum = rand() % 5;
	return suits[randomNum];
}

bool get_charge(int counter)
{
	bool theCharge;

	if (counter % 2 == 0)
	{
		theCharge = true;
	}
	else
	{
		theCharge = false;
	}
	return theCharge;
}
