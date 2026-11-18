#include "bowling_frame.h"
#include <random>

// Create random numbers for bowling rolls
std::random_device dev;
std::mt19937 rng(dev());

// Constructor
Bowling_Frame::Bowling_Frame(int fnum)
{
    // Set all scores to zero
    score1_ = 0;
    score2_ = 0;
    score3_ = 0;

    // Set strike and spare to false
    strike_ = false;
    spare_ = false;

    // Set all rolls to false
    roll_one_ = false;
    roll_two_ = false;
    roll_three_ = false;

    total_score_ = 0;
    frame_num_ = fnum;
    frame_score_ = 0;

    // Start with no connected frames
    next_frame_ = NULL;
    prev_frame_ = NULL;
}

// Destructor
Bowling_Frame::~Bowling_Frame()
{
}

// Get the next frame
Bowling_Frame* Bowling_Frame::next_frame()
{
    return next_frame_;
}

// Set the next frame
void Bowling_Frame::next_frame(Bowling_Frame * new_frame)
{
    next_frame_ = new_frame;
}

// Get the previous frame
Bowling_Frame* Bowling_Frame::prev_frame()
{
    return prev_frame_;
}

// Set the previous frame
void Bowling_Frame::prev_frame(Bowling_Frame * new_frame)
{
    prev_frame_ = new_frame;
}

// Get and set first roll
int Bowling_Frame::score1()
{
    return score1_;
}

void Bowling_Frame::score1(int score)
{
    score1_ = score;
}

// Get and set second roll
int Bowling_Frame::score2()
{
    return score2_;
}

void Bowling_Frame::score2(int score)
{
    score2_ = score;
}

// Get third roll
int Bowling_Frame::score3()
{
    return score3_;
}

// Get and set strike
bool Bowling_Frame::strike()
{
    return strike_;
}

void Bowling_Frame::strike(bool value)
{
    strike_ = value;
}

// Get and set spare
bool Bowling_Frame::spare()
{
    return spare_;
}

void Bowling_Frame::spare(bool value)
{
    spare_ = value;
}

// Get frame number
int Bowling_Frame::frame_num()
{
    return frame_num_;
}

// Get frame score
int Bowling_Frame::frame_score()
{
    return frame_score_;
}

// Generate rolls and calculate frame scores
void Bowling_Frame::update_scores()
{
    std::uniform_int_distribution<int> dist10(0, 10);

    // Generate the first roll
    if (!roll_one_)
    {
        score1_ = dist10(rng);
        roll_one_ = true;
    }

    // Check for a strike
    if (score1_ == 10)
        strike_ = true;

    // Handle the tenth frame
    if (frame_num_ == 10)
    {
        // Generate the second roll
        if (!roll_two_)
        {
            if (strike_)
                score2_ = dist10(rng);
            else
            {
                std::uniform_int_distribution<int> distX(0, 10 - score1_);
                score2_ = distX(rng);
            }

            roll_two_ = true;
        }

        // Check if an extra roll is allowed
        if (strike_ || score1_ + score2_ == 10)
        {
            if (!strike_)
                spare_ = true;

            // Generate the third roll
            if (!roll_three_)
            {
                if (strike_ && score2_ != 10)
                {
                    std::uniform_int_distribution<int> distX(0, 10 - score2_);
                    score3_ = distX(rng);
                }
                else
                    score3_ = dist10(rng);

                roll_three_ = true;
            }
        }

        // Add all rolls in the tenth frame
        frame_score_ = score1_ + score2_ + score3_;
        return;
    }

    // Generate the second roll if there was no strike
    if (!strike_ && !roll_two_)
    {
        std::uniform_int_distribution<int> distX(0, 10 - score1_);
        score2_ = distX(rng);
        roll_two_ = true;

        // Check for a spare
        if (score1_ + score2_ == 10)
            spare_ = true;
    }

    // Update the next frame before calculating bonuses
    if (next_frame_)
        next_frame_->update_scores();

    // Add the two rolls together
    frame_score_ = score1_ + score2_;

    // Add the spare bonus
    if (spare_ && next_frame_)
        frame_score_ = 10 + next_frame_->score1_;

    // Add the strike bonus
    if (strike_ && next_frame_)
    {
        frame_score_ = 10 + next_frame_->score1_;

        if (next_frame_->strike_)
        {
            if (next_frame_->frame_num_ == 10)
                frame_score_ += next_frame_->score2_;
            else if (next_frame_->next_frame_)
                frame_score_ += next_frame_->next_frame_->score1_;
        }
        else
            frame_score_ += next_frame_->score2_;
    }
}






