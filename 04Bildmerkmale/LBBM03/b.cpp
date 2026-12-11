/*
- AUTHOR: Jakob Ammerer
- TASK: LBBM03b)
- TODO:
    Wie a), Übereinstimmungen nicht mehr einzeichnen, beide Bilder perspektivisch quasi-korrekt zusammenfügen: Homographie mit cv::findHomography (RANSAC) aus den gefilterten Schlüsselpunktkoordinaten (cv::KeyPoint::pt, Indizes über cv::DMatch::queryIdx/trainIdx), zweites Bild mit cv::warpPerspective verformen, gemeinsames Bild in einem Fenster anzeigen.

- AI USAGE: Claude Sonnet 5.5
  -[AI-0]: TODO Statement, Header creation

- SOURCES:

- NOTES:

*/

#include <iostream>

int main(const int argc, const char * const argv[])
{
  std::cout << "Not implemented." << std::endl;
  return 0;
}
