#include <iostream>  
#include "bowling_frame.h" // declaration of Bowling_Frame class and methods
#include <random> // so we can use a random number generator

using namespace std; // std library

std::random_device dev_main;   // source of seed values
std::mt19937 rng_main(dev_main());  // creates and seeds a pseudorandom number generator

// function to traverse a player's linked list and sum their scores over all ten frames
int current_game_total(Bowling_Frame * first_frame)
{
	Bowling_Frame * temp = first_frame; // temp pointer to point to address of first_frame
	int game_total = 0;
	int temp_total = 0; // initilized these variables to zero
	while(temp)  // while temp != nullptr --> while there exists a next node
	{
		game_total += temp->frame_score(); // calls the frame_score() method on the current frame and adds its value to the running game total
		temp = temp->next_frame(); // calls the getter method next_frame() to obtain the address of the next frame, advances pointer to next node
	}
	return game_total;	// returns the game total
}

// program requires exactly 2 arguments, INCLUDING EXECUTABLE NAME
int main(int argc, char * argv[]) // argc -- num of command line arguments, INCLUDING EXECUTABLE NAME
								  // argv -- array of strings containing arguments


{ 
	// print error message if command line argument not provided/ provided incorrectly
	// the program requires EXACTLY 2 arguments
	// if argument count is not exactly 2 arguments, error message and terminate program
	if (argc != 2)
	{
		cout << "Usage: ./a.out <num_players>" << endl;
		return 0; 
	}

	// convert the command line argument from a string to an integer
	int num_players  = stoi(argv[1]); // takes the command line argument and converts to an integer

	// want to ensure the num of players is valid before allocating memory
	if (num_players <= 0)
	{
    	cout << "Error: Number of players must be positive." << endl;
   		 return -1;
	}
	
	// need a pointer to point at a pointer
	// dynamically allocates an array of pointers on the heap
	// the players array points to an array whose elements are pointers
	Bowling_Frame ** players = new Bowling_Frame*[num_players];

	// iterate through each player
	for (int i = 0; i < num_players; i++)
	{
    	// generates the player's first frame on the heap, calls the constructor with a frame number
		// of 1 and stores the returned address in the array
		// players[0] always retains the address of Frame 1
		players[i] = new Bowling_Frame(1); // creates a new Bowling_Frame object on the heap and stores its memory address in array at index i		
		Bowling_Frame * temp = players[i]; // temp pointer to the first frame

			// create frames 2-10
			for (int j = 2; j <= 10; j++)
				{
					 // creates a new frame object on the heap with j representing the frame #
					Bowling_Frame * new_frame = new Bowling_Frame(j); // declares a pointer to a bowling frame

					// calls the setter method to make the current frame's next pointer point to the newly created frame
					temp -> next_frame(new_frame); // method, takes in what you want it to point to

					// calls the setter method to make the new frame's prev pointer point back to the current frame
					new_frame -> prev_frame(temp); // method, takes in what you want it to point to

					// moves temp to point to most recently created frame
					temp = new_frame; // move temp to new frame
				}
		
	}

	// SET FRAME SCORES
	// iterates through each player and calls update_scores() on their first frame
	
	for (int i = 0; i < num_players; i++)
		{
			players[i] -> update_scores(); // call update scores method for the player

			cout << "\nPlayer " << i + 1 << ":" << endl; // prints player number
			
			//iterate through linked list and print values
			// create another temp pointer to traverse the linked list w/o modifying the head
			Bowling_Frame * traverse = players[i];

			// walk through list for printing
			while(traverse)
			{
				// call getter methods to print the frame number and first roll
				cout << "Frame " << traverse->frame_num() << ": " << endl
					 << " Score 1: " << traverse->score1() << endl;

				// second score only gets printed if frame is not a strike or is the tenth frame
				if (!traverse->strike() || traverse->frame_num() == 10)
				{
					 cout << " Score 2: " << traverse->score2() << endl;
				}

				// for there to even be a 3rd score, the frame must be the tenth frame AND have either a strike or a spare
				if (traverse->frame_num() == 10 && (traverse->strike() || traverse->spare()))
				{
					cout << " Score 3: " << traverse->score3() << endl;
				}

				// prints the total score for the current frame, including any bonuses, and advances to the next frame
				cout << " Frame Total: " << traverse->frame_score() << endl;
				traverse = traverse->next_frame();
			}

			// calls helper function to calculate and print the total score for the player
			cout << "Total Game Score for Player " << i + 1 << ": "
				 << current_game_total(players[i]) << endl;
		}


	// DEALLOCATING MEMORY -- prevent memory leaks 

	for (int i = 0; i < num_players; i++)
		{
		
    		Bowling_Frame * temp = players[i];

   			 while (temp)
   			 {
				// saves the address of the next frame before deleting the current frame
     		    Bowling_Frame * next = temp->next_frame();
      		    delete temp; //destroys current frame object and releases allocated memory
     		    temp = next; // move to next frame
    		 }
		}

	delete[] players; // deallocate the array of pointers after all individual frame objects have been deleted on the heap 
	
}
