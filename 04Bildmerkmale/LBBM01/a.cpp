/*
- AUTHOR: Jakob Ammerer
- TASK: LBBM01a)
- TODO:
    SIFT-Schlüsselpunkte eines Bildes (einziges Argument: Pfad) mit cv::SIFT::detect ermitteln, 
    mit cv::drawKeypoints einzeichnen und in einem Fenster anzeigen.

- AI USAGE: Claude Sonnet 5.5
  -[AI-0]: TODO Statement, Header creation
  -[AI-1]: 
    - cv::SIFT::create() returns a cv::Ptr<cv::SIFT> which seemed weird to me. 
      Discussed this with Claude, because I could not figure out the reason why its a pointr to a class.
      Claude said, this class was abstract, which I could verify after looking at the doc. of a newer version [3] 
      like C# Interface, except it can also contain method code (like here the detect() which is inherited by Feature2d)
  
- SOURCES:
  -[0]: https://docs.opencv.org/4.5.1/d7/d60/classcv_1_1SIFT.html SIFT docs class definition
  -[1]: https://docs.opencv.org/4.13.0/da/df5/tutorial_py_sift_intro.html SIFT tutorial (only python code)
  -[2]: https://stackoverflow.com/questions/22722772/how-to-use-sift-in-opencv code snippet reused.
  -[3]: https://docs.opencv.org/5.0.0-alpha/d7/d60/classcv_1_1SIFT.html SIFT docs class definition (newer Version)
  -[4]: https://docs.opencv.org/4.13.0/d4/d5d/group__features2d__draw.html#ga5d2bafe8c1c45289bc3403a40fb88920 drawKeypoints

- NOTES:

*/

#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/features2d.hpp> // SIFT, drawKeypoints
#include <opencv2/highgui.hpp> // imshow, waitKey

int main(const int argc, const char * const argv[])
{
   if(argc != 2){
    std::cerr << "Usage: " << argv[0] << " <path_to_image>" << std::endl;
    return 1;
  }

  const cv::Mat image = cv::imread(argv[1], cv::IMREAD_GRAYSCALE); // color in image not needed for sift
  if(image.empty()){ 
    std::cerr << "Error: Could not open image" << std::endl;
    return 2;
  }

  // schau in 01doku für mehr details / screenshots.    
  const auto sift = cv::SIFT::create(); // using default params 
  std::vector<cv::KeyPoint> keypoints; // position, size, angle
  sift->detect(image, keypoints); 

  cv::Mat imageWithKeypoints;

  // [4]
  cv::drawKeypoints(image, keypoints, imageWithKeypoints); // copy of image + circles

  cv::imshow("SIFT keypoints", imageWithKeypoints);
  cv::waitKey(0); 

  return 0;
}


