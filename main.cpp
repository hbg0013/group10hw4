#include <iostream>
#include "bowling_frame.h"
#include <random>

using namespace std;

std::random_device dev_main;
std::mt19937 rng_main(dev_main());

int current_game_total(Bowling_Frame * first_frame)
{
	Bowling_Frame * temp = first_frame;
	int game_total = 0;
	int temp_total = 0;
	while(temp)
	{
		game_total += temp->frame_score();
		temp = temp->next_frame();
	}
	return game_total;	
}

int main(int argc, char * argv[]) // receive number of players from the command line
// two params 
//--> argument count -- argc, 
// how many command line arguments were provided 
//--> argument vector -- argv

{ 
	// print error message if command line argument not provided/ provided incorrectly
	if (argc != 2)
	{
		cout << "Error: Please provide the number of players." << endl;
		return 0;
	}

	int num_players  = stoi(argv[1]); // takes the command line argument and converts to an integer

	if (num_players <= 0)
	{
    	cout << "Error: Number of players must be positive." << endl;
   		 return -1;
	}

	cout << "Player count is: " << num_players << endl;
	
	// need a pointer to point at a pointer
	Bowling_Frame ** players = new Bowling_Frame*[num_players];
	
	for (int i = 0; i < num_players; i++)
	{
    	players[i] = new Bowling_Frame(1);
		cout << "\nPlayer " << i + 1 << ":" << endl;
		
		Bowling_Frame * temp = players[i]; // points to previous frame
	
			for (int j = 2; j <= 10; j++)
				{
					
					Bowling_Frame * new_frame = new Bowling_Frame(j); // declares a pointer to a bowling frame
																	 // creates a new frame on the heap with j representing the frame #
					temp -> next_frame(new_frame); // method, takes in what you want it to point to
					new_frame -> prev_frame(temp); // method, takes in what you want it to point to
					
					temp = new_frame; // move temp to new frame
				}
		
	}

	// SET FRAME SCORES
	for (int i = 0; i < num_players; i++)
		{
			players[i] -> update_scores(); // call update scores method for the player
			
			//iterate through linked list and print values
			Bowling_Frame * traverse = players[i];

			while(traverse)
			{
				cout << "Frame " << traverse->frame_num() << ": " << endl
					 << " Score 1: " << traverse->score1() << endl;

				if (!traverse->strike() || traverse->frame_num() == 10)
				{
					 cout << " Score 2: " << traverse->score2() << endl;
				}

					if (traverse->frame_num() == 10 && (traverse->strike() || traverse->spare()))
				{
					cout << " Score 3: " << traverse->score3() << endl;
				}

				cout << " Frame Total: " << traverse->frame_score() << endl;
				traverse = traverse->next_frame();
			}
			
			cout << "Player " << i + 1 << " Total: "
				 << current_game_total(players[i]) << endl;
		}

	for (int i = 0; i < num_players; i++)
		{
    		Bowling_Frame * temp = players[i];

   			 while (temp)
   			 {
     		   Bowling_Frame * next = temp->next_frame();
      		  delete temp;
     		   temp = next;
    		 }
		}

	delete[] players; // deallocate memory on the heap 
	
}
