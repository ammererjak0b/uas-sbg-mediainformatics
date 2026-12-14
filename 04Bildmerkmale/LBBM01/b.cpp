/*
- AUTHOR: Jakob Ammerer
- TASK: LBBM01a)
- TODO:
    Wie a), zusätzlich Bild verzerren (30 Grad Drehung um Bildmittelpunkt, Faktor 3, gleiche Dimensionen) 
    mit cv::getRotationMatrix2D und cv::warpAffine. Schlüsselpunkte neu berechnen, einzeichnen,
    in weiterem Fenster klar zuordenbar anzeigen.

- AI USAGE: Claude Sonnet 5.5
  -[AI-0]: TODO Statement, Header creation
  -[AI-1]: 
    - cv::SIFT::create() returns a cv::Ptr<cv::SIFT> which seemed weird to me. (shared pointer, macht garbage collection für mich)
      Discussed this with Claude, because I could not figure out the reason why its a pointr to a class.
      Claude said, this class was abstract, which I could verify after looking at the doc. of a newer version [3] 
      like C# Interface, except it can also contain method code (like here the detect() which is inherited by Feature2d)
  
- SOURCES:
  -[0]: https://docs.opencv.org/4.5.1/d7/d60/classcv_1_1SIFT.html SIFT docs class definition
  -[1]: https://docs.opencv.org/4.13.0/da/df5/tutorial_py_sift_intro.html SIFT tutorial (only python code)
  -[2]: https://stackoverflow.com/questions/22722772/how-to-use-sift-in-opencv code snippet reused.
  -[3]: https://docs.opencv.org/5.0.0-alpha/d7/d60/classcv_1_1SIFT.html SIFT docs class definition (newer Version)
  -[4]: https://docs.opencv.org/4.13.0/d4/d5d/group__features2d__draw.html#ga5d2bafe8c1c45289bc3403a40fb88920 drawKeypoints
  -[5]: https://github.com/dustsigns/lecture-demos/blob/master/features/sift_keypoints.cpp Andreas Unterweger, BSD 3-Clause (see more in LICENSE file)
    - Structure for this was partially inspired by the lecture-demos
  -[6]: https://opencv.org/image-rotation-and-translation-using-opencv/ for rotation translation
  -[7]: https://docs.opencv.org/4.13.0/da/d54/group__imgproc__transform.html#gafbbc470ce83812914a70abfb604f4326 getRotationMatrix2d
  -[8]: https://docs.opencv.org/3.0.0/da/d54/group__imgproc__transform.html#ga0203d9ee5fcd28d40dbc4a1ea4451983 warpAffine
- NOTES:

*/

#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/features2d.hpp> // SIFT, drawKeypoints
#include <opencv2/highgui.hpp> // imshow, waitKey
#include <opencv2/imgproc.hpp> // getRotationMatrix2D, warpAffine

cv::Mat visualizeKeypoints(const cv::Mat &image);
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
    
  //[4] used code snippet from this source. 
  // this is needed cause getRotation only takes point2f not point
  const cv::Point2f center(image.cols / 2.0f, image.rows / 2.0f); // [6]
  
  // degrees (counter-clockwise), scale factor (zoom in 3x) 
  // (I messed up. in the original abgabe which i submitted:
  // now with 3 the whole picture is lenght * 3 and the width * 3 so the picture is 9times the size.
  // Thats why we need to use sqrt(3))
  const double scaleFactor = std::sqrt(3.0);
  const cv::Mat transformation = cv::getRotationMatrix2D(center, 30, scaleFactor);
  
  cv::Mat warpedImage;
  cv::warpAffine(image, warpedImage, transformation, image.size()); // same size as original [6,8]

  auto originalImageWithKeypoints = visualizeKeypoints(image);
  auto warpedImageWithKeypoints = visualizeKeypoints(warpedImage);

  cv::imshow("Original", originalImageWithKeypoints);
  cv::imshow("Warped", warpedImageWithKeypoints);
  cv::waitKey(0); 

  return 0;
}

/// @brief detects SIFT keypoints, returns copy of image with keypoints drawn
/// @brief inspo to outsource that into a function from lecture demo sift_keypoints.cpp [4
/// @param image 
/// @return cv::Mat
cv::Mat visualizeKeypoints(const cv::Mat &image)
{
  const auto sift = cv::SIFT::create(); // default parameters
  
  std::vector<cv::KeyPoint> keypoints; // position, size, angle 
  sift->detect(image, keypoints); 

  cv::Mat imageWithKeypoints;   
  cv::drawKeypoints(image, keypoints, imageWithKeypoints); // copy of image + circles
  
  return imageWithKeypoints; 
}

