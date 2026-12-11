/*
- AUTHOR: Jakob Ammerer
- TASK: LBBM03b)
- TODO:
    Wie a), Matches nicht mehr einzeichnen, Bilder perspektivisch quasi-korrekt zusammenfügen: cv::findHomography (RANSAC) aus cv::KeyPoint::pt der gefilterten Matches (queryIdx, trainIdx), zweites Bild mit cv::warpPerspective verformen, beide in ein Bild zeichnen und anzeigen.

- AI USAGE: Claude Sonnet 5.5
  -[AI-0]: TODO Statement, Header creation

- SOURCES:

- NOTES:

*/

#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/features2d.hpp> // SIFT, BFMatcher
#include <opencv2/highgui.hpp> // imshow, waitKey
#include <opencv2/imgproc.hpp> // warpPerspective
#include <opencv2/calib3d.hpp> // findHomography

int main(const int argc, const char * const argv[])
{
  return 0;
}
