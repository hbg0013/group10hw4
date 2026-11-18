#include "bowling_frame.h"
#include <random>

std::random_device dev;
std::mt19937 rng(dev());

Bowling_Frame::Bowling_Frame(int fnum)
{
    score1_ = 0;
    score2_ = 0;
    score3_ = 0;

    strike_ = false;
    spare_ = false;

    roll_one_ = false;
    roll_two_ = false;
    roll_three_ = false;

    total_score_ = 0;
    frame_num_ = fnum;
    frame_score_ = 0;

    next_frame_ = NULL;
    prev_frame_ = NULL;
}

Bowling_Frame::~Bowling_Frame()
{
}

Bowling_Frame* Bowling_Frame::next_frame()
{
    return next_frame_;
}

void Bowling_Frame::next_frame(Bowling_Frame * new_frame)
{
    next_frame_ = new_frame;
}

Bowling_Frame* Bowling_Frame::prev_frame()
{
    return prev_frame_;
}

void Bowling_Frame::prev_frame(Bowling_Frame * new_frame)
{
    prev_frame_ = new_frame;
}

int Bowling_Frame::score1()
{
    return score1_;
}

void Bowling_Frame::score1(int score)
{
    score1_ = score;
}

int Bowling_Frame::score2()
{
    return score2_;
}

void Bowling_Frame::score2(int score)
{
    score2_ = score;
}

int Bowling_Frame::score3()
{
    return score3_;
}

bool Bowling_Frame::strike()
{
    return strike_;
}

void Bowling_Frame::strike(bool value)
{
    strike_ = value;
}

bool Bowling_Frame::spare()
{
    return spare_;
}

void Bowling_Frame::spare(bool value)
{
    spare_ = value;
}

int Bowling_Frame::frame_num()
{
    return frame_num_;
}

int Bowling_Frame::frame_score()
{
    return frame_score_;
}

void Bowling_Frame::update_scores()
{
    std::uniform_int_distribution<int> dist10(0, 10);

    // First roll
    if (!roll_one_)
    {
        score1_ = dist10(rng);
        roll_one_ = true;
    }

    if (score1_ == 10)
        strike_ = true;

    // Last frame
    if (frame_num_ == 10)
    {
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

        if (strike_ || score1_ + score2_ == 10)
        {
            if (!strike_)
                spare_ = true;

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

        frame_score_ = score1_ + score2_ + score3_;
        return;
    }

    // Second roll
    if (!strike_ && !roll_two_)
    {
        std::uniform_int_distribution<int> distX(0, 10 - score1_);
        score2_ = distX(rng);
        roll_two_ = true;

        if (score1_ + score2_ == 10)
            spare_ = true;
    }

    // Update next frame
    if (next_frame_)
        next_frame_->update_scores();

    // Calculate frame score
    frame_score_ = score1_ + score2_;

    // Spare bonus
    if (spare_ && next_frame_)
        frame_score_ = 10 + next_frame_->score1_;

    // Strike bonus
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





