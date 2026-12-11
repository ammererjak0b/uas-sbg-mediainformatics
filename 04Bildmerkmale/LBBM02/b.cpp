/*
- AUTHOR: Jakob Ammerer
- TASK: LBBM02b)
- TODO:
    Wie a), Filter nach Lowe (2004): k = 2, Übereinstimmung entfernen, wenn Distanz (cv::DMatch::distance) des besten Kandidaten > 80% der Distanz des zweitbesten.

- AI USAGE: Claude Sonnet 5.5
  -[AI-0]: TODO Statement, Header creation, skeleton (includes, empty main)

- SOURCES:

- NOTES:

*/

#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/features2d.hpp> // SIFT, BFMatcher, drawMatches
#include <opencv2/highgui.hpp> // imshow, waitKey
#include <opencv2/imgproc.hpp> // getRotationMatrix2D, warpAffine

int main(const int argc, const char * const argv[])
{
  return 0;
}
