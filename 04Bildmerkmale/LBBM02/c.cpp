/*
- AUTHOR: Jakob Ammerer
- TASK: LBBM02c)
- TODO:
    Wie b), anderen Merkmalerkennungs- und -extraktionsalgorithmus verwenden (in diesem Fall ORB).

- AI USAGE: Claude Sonnet 5.5
  -[AI-0]: TODO Statement, Header creation
  -[AI-1]: Claude was used here, 2appends one element at the end of a std::vector and makes the vector one longer.

- SOURCES:
  -[0]: https://github.com/dustsigns/lecture-demos/blob/master/features/sift_keypoint_matching.cpp Andreas Unterweger, BSD 3-Clause (see more in LICENSE file)
  -[2]: https://docs.opencv.org/4.13.0/db/d39/classcv_1_1DescriptorMatcher.html DescriptorMatcher::knnMatch
  -[3]: https://docs.opencv.org/4.13.0/d4/d5d/group__features2d__draw.html drawMatches
  -[4]: https://docs.opencv.org/4.13.0/d3/da1/classcv_1_1BFMatcher.html BFMatcher, https://docs.opencv.org/4.13.0/d2/de8/group__core__array.html#ggad12cefbcb5291cf958a85b4b67b6149fa7bacbe84d400336a8f26297d8e80e3a2 norm types
  -[5]: https://docs.opencv.org/4.13.0/d7/d60/classcv_1_1SIFT.html SIFT class, compute() is inherited from Feature2D
  -[6]: https://docs.opencv.org/4.13.0/dc/dc3/tutorial_py_matcher.html Lowe 2004 copied for loop from python just rewrote it in c++ (leon angerer recommended me this in a call)
  -[7]: https://docs.opencv.org/4.9.0/db/d95/classcv_1_1ORB.html ORB
  -[8]: https://mikhail-kennerley.medium.com/a-comparison-of-sift-surf-and-orb-on-opencv-59119b9ec3d0 diffrence SIFT and ORB
- NOTES:

*/


#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/features2d.hpp> // SIFT, BFMatcher, drawMatches
#include <opencv2/highgui.hpp> // imshow, waitKey
#include <opencv2/imgproc.hpp> // getRotationMatrix2D, warpAffine

void extractFeatures(const cv::Mat &image, std::vector<cv::KeyPoint> &keypoints, cv::Mat &descriptors);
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
  // applies affine koordinaten transformation auf bild
  cv::warpAffine(image, warpedImage, transformation, image.size()); // same size as original [6,8]

  std::vector<cv::KeyPoint> keypoints, keypointsWarped;
  cv::Mat descriptors, descriptorsWarped;

  extractFeatures(image, keypoints, descriptors);
  extractFeatures(warpedImage, keypointsWarped, descriptorsWarped);

  // matches: for each descriptor of the original the best candidates in the warped image [0]
  // Brute-Force matcher is simple. It takes the descriptor of one feature in first set and is matched with all other features in second set using some distance calculation.
  // And the closest one is returned.
  cv::BFMatcher matcher; // default NORM_L2, so called euclidean distance (= which means straight line distance between two points), right for SIFT according to doc [4]
    
  std::vector<std::vector<cv::DMatch>> candidates; // one list of k candidates per keypoint (the matcher needs that as a input) DMatch = Class for matching keypoint descriptors https://docs.opencv.org/4.13.0/d4/de0/classcv_1_1DMatch.html

  // Finds the k best matches for each descriptor from a query set for b) this time we use 2
  const int k = 2;
  matcher.knnMatch(descriptors, descriptorsWarped, candidates, k);

  const double ratio = 0.8; // 80% ratio from angabe

  // [AI-1]: I did not really know how to continue from there which is why I asked AI on how to create the matches vector needed for drawMatches
  // .push_back appends one element at the end of a std::vector and makes the vector one longer.
  std::vector<cv::DMatch> matches; // needed for drawMatches.

  for(const auto &candidate : candidates){

    // the closer together the best and 2nd best hit are, the worse it is
    // so now we make sure our best ones at least 20% better then the 2nd one.
    // 0 = best, 1 = 2nd i compare
    if(candidate[0].distance < (ratio * candidate[1].distance)){
      matches.push_back(candidate[0]);
    }
  }

  cv::Mat matchImage;
  cv::drawMatches(image, keypoints, warpedImage, keypointsWarped, matches, matchImage); // [3] last 4 params are optional
  cv::imshow("Matches", matchImage);
  cv::waitKey(0); 

  return 0;
}

/// @brief detects SIFT keypoints and computes the keypoints descriptors (one row per keypoint)
/// @brief inspired by lecture demo functions DetectFeatures + ExtractDescriptors (name was copied)
/// @param image 
/// @param keypoints 
/// @param descriptors 
void extractFeatures(const cv::Mat &image, std::vector<cv::KeyPoint> &keypoints, cv::Mat &descriptors)
{
  // [7, 8] 
  const auto orb = cv::ORB::create(); // default parameters
  orb->detect(image, keypoints); // position, size, angle
  orb->compute(image, keypoints, descriptors); 
}
